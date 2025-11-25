
/*************************************************************************\
* (c) Copyright 2018-2019, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: PRISM_DigMemory.cpp
//
// Purpose: Use BIST to exhaustively test DIG pattern memory.
//
// History:
//          09/19/2018 Sukhjot Bassi  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "PRISM_DigMemory.h"
#include "config/phx_prism/PRISMGlobals.h"                          // for MAX_CHANNELS_PER_SEGMENT
#include "support_lib/prism/config/prismConfigSupport.h"
#include "dev/PinGroupFilter.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                        // for GenericDlog::
#include "XDB/Phoenix/derived/registers/PHX_PRISM.h"              // PRISM registers
#include "PRISM_Check_TestID_Registry.h"                          // for PRISM_ck_Registry

using namespace LTXC;
using namespace Core;
using namespace DCV;
using namespace DCVAPI;
using namespace PHX_PRISM;
using namespace LTXC::PHX_PRISM::SEG1::PRISM;

// ---------------------------------------------------------------------------

namespace
{
    // return true if on simulator
    bool isSim()
    {
        static bool isSim = Core::TesterBusIf::isSimMode();
        return isSim;
    }
}

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus PRISM_DigMemoryTest::Execute(const utl_IPinML& iPins)
{
    bool testPassed = true;
    int testID = 0;
    char    message[128];
    unsigned int memDepth = 0x3ffffff0;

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

    GenericDlog::useRegistry(PRISM_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    // Pick one resource per segment
    PinGroupFilter oneRsrcPerSegment(iPins, 16);//MAX_RESOURCES_PER_SEGMENT);
    utl_IPinML iPinsPerSegment(oneRsrcPerSegment.PinMLGroup());

    const Core::Resource gRsrc(iPinsPerSegment.GetFilteredTesterBusResource());

    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register &reg(hwc.getRegister());

    for (SegmentRsrcIter segItr(gRsrc); !segItr.atEnd(); ++segItr)
    {
        const Resource &rsrc(*segItr);
        int slot = segItr.getSlotId();
        // int chan = rsrc.getFirstResourceItem().getInstrRelativeId();
        RegisterBus &regBus(segItr.getRegisterBus());
        reg.setRegisterBus(regBus);
        unsigned data = reg.read(STAT) & STAT_DDR_BUSY;
        testPassed &= GenericDlog::DLog(testID, slot,
            PrismConfigSupport::getDspRelChannelId(rsrc.getFirstResourceItem()) + 1,
            data, 0, 0, 0, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT,
            "DDR memory status" );
        // Abort the test if any memory failed.  This is needed to avoid
        // locking up the segbus.
        if (!testPassed) {
             DCV::GenericDlog::DLogAbortMessage(slot,0,0, "Aborting due to Memory Busy Error", "");
             return DCVAPI::DIAGSTATUS_FAIL;
        }
    }
    testID += 10;

    for (unsigned int bistIdx = 0; bistIdx < sizeof(ddrBistDatSel)/sizeof(ddrBistDatSel[0]); ++bistIdx )
    {
        for (SegmentRsrcIter segItr(gRsrc); !segItr.atEnd(); ++segItr)
        {
            RegisterBus &regBus(segItr.getRegisterBus());
            reg.setRegisterBus(regBus);
            reg.write(DDR_BIST_DPTH, memDepth); //DDR_BIST_DPTH_DEPTH_RESET);
            reg.write(DDR_BIST_CSR, DDR_BIST_CSR_DAT_SEL_WE | ddrBistDatSel[bistIdx].mode | DDR_BIST_CSR_START); //Start SDRAM BIST
        }

        //Poll to see if BIST is done.
        std::map<int, bool> bistDone;
        std::map<int, bool> bistErr;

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
                bistDone[chan] = !(reg.read(DDR_BIST_CSR) & DDR_BIST_CSR_START); // Bit 0 will auto clear to zero upon completion
                if ((bistDone[chan]) || isSim())
                    break;
                UTL::TIME.Wait(1e-3);
            }
            if (!bistDone[chan] && (!isSim()))
            {
                std::stringstream errMessage;
                errMessage << "BIST Failed to Complete " << message;
                GenericDlog::DLogFailMessage(slot, PrismConfigSupport::getDspRelChannelId(chan), testID, "", errMessage.str().c_str());
                continue;
            }

            bistErr[chan] = reg.read(DDR_BIST_CSR) & DDR_BIST_CSR_ERR ;
            int bistResult = bistErr[chan] ? 1 : 0;
            if(bistResult)
            {
                char failMessage[128];
                int errAddr = reg.read(DDR_BIST_EADR);
                sprintf(failMessage, " Err Addr: 0x%08x", errAddr);
                strcat (message, failMessage);
            }
            testPassed &= GenericDlog::DLog(testID, slot, PrismConfigSupport::getDspRelChannelId(rsrc.getFirstResourceItem()) + 1, bistResult, 0, 0, 0, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT, message );
        }
        testID += 10;
    }

    for (SegmentRsrcIter segItr(gRsrc); !segItr.atEnd(); ++segItr)
    {
        const Resource &rsrc(*segItr);
        int slot = segItr.getSlotId();
        // int chan = rsrc.getFirstResourceItem().getInstrRelativeId();

        Cosmos::ArrayOfInt rawData;
        rawData.resize(16384);
        try {
            RegisterBus &regBus(segItr.getRegisterBus());
            reg.setRegisterBus(regBus);
            reg.write(MEMDAT_P, 0);
            reg.dmaRead(MEMDAT, rawData);
            // It does not matter what data was returned by dmaRead, only
            // whether it completed.
            GenericDlog::DLogPassMessage(slot,
                PrismConfigSupport::getDspRelChannelId(rsrc.getFirstResourceItem()) + 1, testID,
                "DMA read pass", "" );
        }
        catch (Cosmos::BaseException const&) {
            GenericDlog::DLogFailMessage(slot,
                PrismConfigSupport::getDspRelChannelId(rsrc.getFirstResourceItem()) + 1, testID,
                "DMA read FAIL", "" );
            testPassed = false;
        }
    }
    testID += 10;

    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;

} // end PRISM_DigMemoryTest::Execute

// ---------------------------------------------------------------------------
