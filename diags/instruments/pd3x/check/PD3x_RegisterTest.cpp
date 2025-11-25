/*************************************************************************\
 * (c) Copyright 2020, Cohu, Inc.                                          *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/
///////////////////////////////////////////////////////////////////////////
//
// Author : Hossein Moghadam
// Module : PD3x_RegisterTest.cpp
// Created: 02/11/2020
// Description:
//              Register Test 
// History:
//           02/11/2020   -hmoghadam- Created.
//
///////////////////////////////////////////////////////////////////////////

#include "PD3x_RegisterTest.h"             //class definition
#include "PHX_PD3x_RegTest.h"              //Structures that show registers
#include "PD3x_Chk_TestID_Registry.h"   //for PD3x_ck_Registry
#include "dev/DcvReg.h"
#include "dev/PinGroupFilter.h"
#include "genericDlog.h"                                        // for GenericDlog::
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "system/diag/SYSTEMDiag.h"                             // for UTL_SYSTEMDIAG access
#include "core/testerbus/hwaccess/HWContext.h"                  // LTXC::Core::HWContext
#include "core/testerbus/hwaccess/Register.h"                   // LTXC::Core::Register
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/generic/Instrument.h"         // Core::Instrument
#include "libdiags/DcvUtils/DcvUtils.h"                         // for DmaRead
#include "config/phx_pd3x/PD3xGlobals.h"                      // for MAX_RESOURCES_PER_SEGMENT
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"
#include "../common/PD3x_DiagUtil.h"

using namespace UTL;
using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;    // for DLOG
using namespace Core;
using namespace LTXC::PHX_PD3x;


int PD3x_RegisterTest::m_verbose(0);


namespace {
    bool  isDataBus(false);

}


// The following function recovers the SegBus after a "deadbad1" (= BUS OFF)
// Returns true if a Bus error was detected (and recovered)
bool PD3x_dcvReg::recoverReg(int /*slot*/, LTXC::Core::Register &reg, Core::HWContext &hwc)
{
    // A register error occurred. Check for bus shutdown (0xdeadbad1) and reset it
    int resetWaitDly(1); // Wait 1us after issuing an SBUS reset
    int errBits = reg.read(PHX_PD3x::SEG2::CPIN::SBUS_STAT) & PHX_PD3x::SEG2::CPIN::SBUS_STAT_SB_OFF;
    if (errBits != 0) {
        reg.write(PHX_PD3x::SEG2::CPIN::SBUS_CTL, PHX_PD3x::SEG2::CPIN::SBUS_CTL_RST);
        hwc.usDelay().wait(reg.getTag(resetWaitDly).get());
        return true;
    }
    return false;
}


LTXC::DCVAPI::DiagStatus PD3x_RegisterTest::PD3xRegisterTest(const utl_IPinML& iPins,
        int   max_channels_per_segment,
        const struct phxRegInfo *phxInfo)
{
    using namespace UTL;
    bool dlogPassed(true);
    char strMsg[256];
    PD3x_dcvReg testDcvReg;
    int testCrossTalk;
    int totalRegAdded = 0;

    DiagSupportLib::GetCharParameter("Verbose", m_verbose);
    DiagSupportLib::GetCharParameter("TestCrossTalkMethod", testCrossTalk);

    std::map<int, PinGroupFilter *> formatFilterMap;    // Pin filter map
    std::map<int, utl_IPinML *> pinInfoGrpMap;              // IPinML map

    for (int regCnt=0; strcmp(phxInfo->regName, "LAST_REG"); ++regCnt, ++phxInfo)
    {
        if (phxInfo->segNum > NUM_SEGMENTS) {
            continue;
        }

        if (phxInfo->wrMask == 0) {
            continue; // No bits to test
        }
        // Test selected registers for the DataBus test. The full register test will be done by Register test in Engineering mode..
        if (isDataBus){
            if ((strcmp(phxInfo->regName,"FPGA_DIAG" )!=0) && (strcmp(phxInfo->regName,"SEG_DIAG" )!=0)){
                continue;
            }
        }
        int testID = phxInfo->regNum;
        int regFmt = phxInfo->regFmt;
        int numChan = regFmt ? regFmt : max_channels_per_segment; // One register per segment
        // Bus registers include all of Segment 0 plus Page 0 of all other segments.
        if ((phxInfo->segNum == 0) || (phxInfo->regNum < 0x100))
        {
            regFmt = 0;                          // 0 = Bus register
        }
        else if (regFmt == 0)
        {
            // Promote others from per-slot (regFmt 0) to per-segment (regFmt 64)
            regFmt = max_channels_per_segment;  // Non-zero = resourced register
        }

        if (formatFilterMap.count(regFmt) == 0) {
            formatFilterMap[regFmt] = new PinGroupFilter(iPins, numChan);
        }
        PinGroupFilter *filtGrp = formatFilterMap[regFmt];

        if (pinInfoGrpMap.count(regFmt) == 0) {
            pinInfoGrpMap[regFmt] = new utl_IPinML(filtGrp->PinMLGroup());
        }
        utl_IPinML *pinInfoGrp = pinInfoGrpMap[regFmt];

        dcvRegInfo regInfo = {
            pinInfoGrp,
            phxInfo->regName,
            static_cast<int>(phxInfo->regNum),
            static_cast<int>(phxInfo->wrMask),
            static_cast<int>(phxInfo->weMask),
            static_cast<int>(phxInfo->segNum),
            regFmt,
            testID,
            {true,true,true}};
        testDcvReg.addReg(regInfo);
        totalRegAdded++;
    }
    if (m_verbose) {
        std::cout << "\n";
        struct phxRegInfo *phxInfo = &(PHX_PD3x_REGTEST[0]);
        for (int cnt=0; cnt < totalRegAdded; cnt++)
        {
            if (phxInfo->wrMask == 0) {
                continue; // No bits to test
            }

            dcvRegInfo tmp = testDcvReg.getReg(cnt);

            snprintf(strMsg, sizeof(strMsg),
                    "RegId %3d: Pgid=%d, NumPins=%2d, Seg=%d, Fmt=%2d, Reg: %s",
                    cnt,
                    tmp.pinsToTest->GetPgid(),
                    tmp.pinsToTest->GetNumPins(),
                    tmp.segNum,
                    tmp.regFmt,
                    tmp.regName.c_str());
            std::cout << strMsg << std::endl;
        }
    }

    // run register test
    testDcvReg.doRegTest((LTXC::DCVAPI::testMethodEnum)testCrossTalk);

    // clean up the pgid's.
    std::map<int, PinGroupFilter *> ::iterator FilterIter(formatFilterMap.begin());
    while (FilterIter != formatFilterMap.end()) {
        delete (*FilterIter).second;
        ++FilterIter;
    }
    std::map<int, utl_IPinML *>     ::iterator PinInfoIter(pinInfoGrpMap.begin());
    while (PinInfoIter != pinInfoGrpMap.end()) {
        delete (*PinInfoIter).second;
        ++PinInfoIter;
    }

    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;

} // end PD3xRegisterTest()


LTXC::DCVAPI::DiagStatus PD3x_RegisterTest::Execute(const utl_IPinML& iPins)
{
    GenericDlog::useRegistry(PD3x_ck_Registry);
    std::string taskName = DCVAPI::DiagSupportAPI::GetExternalName();
    if(taskName.find("Register Chk") != std::string::npos)
        isDataBus=false;
    else
        isDataBus=true;

    GenericDlog::DLogTestTitle(taskName.c_str());

    return PD3xRegisterTest(iPins, MAX_RESOURCES_PER_SEGMENT, &(PHX_PD3x_REGTEST[0]));
}
