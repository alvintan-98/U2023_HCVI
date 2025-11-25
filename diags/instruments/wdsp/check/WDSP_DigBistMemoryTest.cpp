/****************************************************************************\
* (c) Copyright 2019-2020, Cohu, Inc.                                        *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of Cohu. Unless otherwise agreed to in writing         *
*   by Cohu, you have no license to use or exploit this program, and         *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of Cohu. All Rights Reserved.                   *
\****************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: WDSP_DigBistMemoryTest.cpp
//
// Purpose: Use BIST to exhaustively test DIG pattern memory. 
//
// History:
//          02/08/2019 Eric Lau  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "WDSP_DigBistMemoryTest.h"
#include "support_lib/wdsp_dig/WDSPConfigSupport.h"
#include "dev/PinGroupFilter.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "UDSDiagSupport.h"                                       // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                          // for GenericDlog::
#include "XDB/Phoenix/derived/registers/WDSP_DIG.h"                   // WDSP registers
#include "WDSP_Check_TestID_Registry.h"                           // for WDSP_ck_Registry
#include "../common/WDSP_DiagUtil.h"

using namespace LTXC;
using namespace Core;
using namespace DCV;
using namespace DCVAPI;
using namespace WDSP_DIG;
using namespace WDSP_DIG::SEG1::SAIL;

namespace
{
    // return true if on simulator
    bool isSim()
    {
        static bool isSim = Core::TesterBusIf::isSimMode();
        return isSim;
    }
  
}

LTXC::DCVAPI::DiagStatus WDSP_DigBistMemoryTest::Execute(const utl_IPinML& iPins)
{
    bool testPassed = true;
    int testID = 0;
    char    message[128];
    unsigned int memDepth = 0x7ffffff0;
    char errorMessage[128];

    DiagSupportLib::GetCharParameter("MemDepth", memDepth);
    struct ddrBistDatSel
    {
        UTL::StringS  name;
        const int  mode; 
    }
    ddrBistDatSel [] =
    {
        { "DDR BIST All ones",                        0x6},
        { "DDR BIST All zeros",                       0x4},
        { "DDR BIST LFSR32 - random shift register",  0x2},
        { "DDR BIST Alternating Ones and Zeros",      0x0},
    };
    
    GenericDlog::useRegistry(WDSP_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // Pick one resource per segment
    PinGroupFilter oneRsrcPerSegment(iPins, MAX_RESOURCES_PER_SEGMENT);
    utl_IPinML iPinsPerSegment(oneRsrcPerSegment.PinMLGroup());

    const Core::Resource gRsrc(iPinsPerSegment.GetFilteredTesterBusResource());

    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register &reg(hwc.getRegister());
    
    for (unsigned int bistIdx = 0; bistIdx < sizeof(ddrBistDatSel)/sizeof(ddrBistDatSel[0]); ++bistIdx )
    {
        for (SegmentRsrcIter segItr(gRsrc); !segItr.atEnd(); ++segItr)
        {
            RegisterBus &regBus(segItr.getRegisterBus());
            reg.setRegisterBus(regBus);
            reg.write(DIG_DDR_BIST_DPTH, memDepth); // DDR_BIST_DPTH_DEPTH_RESET);
            reg.write(DIG_DDR_BIST_CSR, DIG_DDR_BIST_CSR_DAT_SEL_WE | ddrBistDatSel[bistIdx].mode | DIG_DDR_BIST_CSR_START); // Start SDRAM BIST
        }

        //Poll to see if BIST is done.
        bool bistDone;
        bool bistErr;

        for (SegmentRsrcIter segItr(gRsrc); !segItr.atEnd(); ++segItr)
        {
            sprintf(message, ddrBistDatSel[bistIdx].name); 
            const Resource &rsrc(*segItr);
            int slot = segItr.getSlotId();
            int chan = rsrc.getFirstResourceItem().getInstrRelativeId();
            RegisterBus &regBus(segItr.getRegisterBus());
            reg.setRegisterBus(regBus);

            for(int counter = 0; counter < 10000; ++counter)
            {
                bistDone = !(reg.read(DIG_DDR_BIST_CSR) & DIG_DDR_BIST_CSR_START); //Bit 0 will auto clear to zero upon completion
                if ((bistDone) || isSim()) 
                    break;
                UTL::TIME.Wait(1e-3);
            }
            if (!bistDone && (!isSim()))
            {
                std::stringstream errMessage;
                errMessage << "BIST Failed to Complete " << message;
                GenericDlog::DLogFailMessage(slot, WDSPConfigSupport::getDspRelChannelId(chan), testID+10, "", errMessage.str().c_str());
                testPassed = false;
                continue;
            }
            
            bistErr = (reg.read(DIG_DDR_BIST_CSR) & DIG_DDR_BIST_CSR_ERR) >> DIG_DDR_BIST_CSR_ERR_OFFSET;
            int bistResult = bistErr ? 1 : 0;
            testPassed &= GenericDlog::DLog(testID, slot, WDSPConfigSupport::getDspRelChannelId(chan), bistResult, 0, 0, 0, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT, message );

            if(bistResult)
            {
                int edatRd(0);
                int errAddr = reg.read(DIG_DDR_BIST_EADR);
                reg.write(DIG_DDR_BIST_CSR, DIG_DDR_BIST_CSR_EDAT_PTR_WE); // set DIG_DDR_BIST_CSR_EDAT_PTR=0;
                for(int i=0; i<16; ++i)
                {
                    edatRd = reg.read(DIG_DDR_BIST_EDAT);
                    std::stringstream errAddrSS;
                    errAddrSS << std::hex << "0x" << errAddr + i;
                    strcpy(errorMessage, "Compare result for address ");
                    strcat(errorMessage, errAddrSS.str().c_str());
                    testPassed &= GenericDlog::DLog(testID+100+(10*i), slot, WDSPConfigSupport::getDspRelChannelId(chan), edatRd, 0, 0, 0, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32, errorMessage );
                } // for(int i=0; i<16; ++i)
            } // if(bistResult)
        } // for (SegmentRsrcIter segItr(gRsrc); !segItr.atEnd(); ++segItr)

        testID += 1000;
    } // for (int bistIdx = 0; bistIdx < sizeof(ddrBistDatSel)/sizeof(ddrBistDatSel[0]); ++bistIdx )
    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;

}; // end WDSP_DigBistMemoryTest::Execute 
