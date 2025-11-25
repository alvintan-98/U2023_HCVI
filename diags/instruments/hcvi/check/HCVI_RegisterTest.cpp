/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: HCVI_RegisterTest.cpp
//
// Purpose: Tests the instance of every register of the board.
//
//////////////////////////////////////////////////////////////////////////
#include "HCVI_RegTest.h"                  // Structures that show registers to test
#include "HCVI_RegisterTest.h"
#include "../common/HCVI_DiagUtil.h"
#include "config/phx_hcvi/HCVIGlobals.h"
#include "core/testerbus/hwaccess/HWContext.h"    // LTXC::Core::HWContext
#include "dev/PinGroupFilter.h"
#include "genericDlog.h"                   // for GenericDlog::
#include "HCVI_CheckTestIdRegistry.h"      // for HCVI_ck_Registry
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "UDSDiagSupport.h"                // DiagSupportLib::GetTaskParameter

using namespace UTL;
using namespace LTXC;
using namespace DCVAPI;    // for PinGroupFilter
using namespace DCV;       // for DLOG
using namespace LTXC::PHX_HCVI;
using namespace LTXC::PHX_HCVI::SEG1::CPIN;
using namespace LTXC::PHX_HCVI::SEG1::HCVI;

//------------------------------------------------------------------------
// The following function recovers the SegBus after a "deadbad1" (= BUS OFF)
// Returns true if a Bus error was detected (and recovered)
bool HCVI_dcvReg::recoverReg(int slot, LTXC::Core::Register &reg, Core::HWContext &hwc)
{
    // A register error occurred. Check for bus shutdown (0xdeadbad1) and reset it
    int resetWaitDly(1); // Wait 1us after issuing an SBUS reset
    int errBits = reg.read(PHX_HCVI::SEG2::CPIN::SBUS_STAT) & PHX_HCVI::SEG2::CPIN::SBUS_STAT_SB_OFF;
    if (errBits != 0) {
        reg.write(PHX_HCVI::SEG2::CPIN::SBUS_CTL, PHX_HCVI::SEG2::CPIN::SBUS_CTL_RST);
        hwc.usDelay().wait(reg.getTag(resetWaitDly).get());
        return true;
    }
    return false;
}

// The following function converts the instrRelId (used by the reg test engine
// by default) into a user channel (1-4)
int HCVI_dcvReg::getChannelToLog(int instrumentRelativeId)
{
    // Resources and channels correspondence
    // channel 1: resource 0, channel 2: resource 2, channel 3: resource 8, channel 4: resource 10
    return ((instrumentRelativeId > 2) ? ((instrumentRelativeId - RESOURCES_SPACE_SIZE_PER_SEGMENT_HCVI) / PHX_HCVI::NUM_CHANNELS_PER_SEGMENT_HCVI + 3) : (instrumentRelativeId / PHX_HCVI::NUM_CHANNELS_PER_SEGMENT_HCVI + 1));
}
//------------------------------------------------------------------------
LTXC::DCVAPI::DiagStatus HCVI_RegisterTest::Execute(const utl_IPinML& iPins)
{
    GenericDlog::useRegistry(HCVI_ck_Registry);
    std::string taskName = DCVAPI::DiagSupportAPI::GetExternalName();
    bool isDataBus(false);
    if(taskName.compare("Register Chk") == 0) {
        GenericDlog::DLogTestTitle("Register Chk");
        isDataBus = false;
    }
    else {
        GenericDlog::DLogTestTitle("Databus Chk");
        isDataBus = true;
    }

    int max_channels_per_section = PHX_HCVI::NUM_CHANNELS_PER_BOARD_HCVI;

    const struct phxRegInfo *phxInfo = &(PHX_HCVI_REGTEST[0]);

    using namespace UTL;
    bool dlogPassed(true);
    char strMsg[256] = "";
    HCVI_dcvReg testDcvReg;
    int verbose(0);
    int testCrossTalk(0);
    int totalRegAdded(0);

    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("TestCrossTalkMethod", testCrossTalk);

    std::map<int, PinGroupFilter *> formatFilterMap;    // Pin filter map
    std::map<int, utl_IPinML *> pinInfoGrpMap;          // IPinML map

    PinML viAPins;
    utl_IPinML viAiPins;
    HCVI_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    for (int regCnt=0; strcmp(phxInfo->regName, "LAST_REG"); ++regCnt, ++phxInfo) {
        if (phxInfo->wrMask == 0) {
            continue; // No bits to test
        }
        // Test selected registers for the DataBus test. The full register test will be done by Register test in Engineering mode..
        if (isDataBus) {
            if ((strcmp(phxInfo->regName,"FPGA_DIAG" )!=0) && (strcmp(phxInfo->regName,"COEFF_CAL_P")!=0)) { // strcmp: If equal, return 0.
                continue;
            }
        }
        
        PinML testPins;
        utl_IPinML testiPins;
        for(utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr)
            testPins += UTL_GetPinMLFromPgid((*pinItr).GetPgid());
        testiPins = UTL_GetInternalPinML(testPins);

        if (testPins.GetNumPins() == 0)
            continue;

        int testID = phxInfo->regNum;
        int regFmt = phxInfo->regFmt;
        int numChan = regFmt ? regFmt : max_channels_per_section; // One register per segment

        // Bus registers include all of Segment 0 plus Page 0 of all other segments
        if ((phxInfo->segNum == 0) || (phxInfo->regNum < 0x100)) {
            regFmt = 0;                          // 0 = Bus register
        }
        else if (regFmt == 0) {
            // Promote others from per-slot (regFmt 0) to per-segment (regFmt 64)
            regFmt = max_channels_per_section;  // Non-zero = resourced register
        }

        if (formatFilterMap.count(regFmt) == 0) {
            formatFilterMap[regFmt] = new PinGroupFilter(testiPins, numChan);
        }

        PinGroupFilter *filtGrp = formatFilterMap[regFmt];

        if (pinInfoGrpMap.count(regFmt) == 0) {
            pinInfoGrpMap[regFmt] = new utl_IPinML(filtGrp->PinMLGroup());
        }
        utl_IPinML *pinInfoGrp = pinInfoGrpMap[regFmt];

        dcvRegInfo regInfo = {
            /*pinsToTest*/     pinInfoGrp,
            /*regName*/        phxInfo->regName,
            /*regAddress*/     static_cast<int>(phxInfo->regNum),
            /*reg_Msk*/        static_cast<int>(phxInfo->wrMask),
            /*reg_Wprtct*/     static_cast<int>(phxInfo->weMask),
            /*segNum*/         static_cast<int>(phxInfo->segNum),
            /*regFmt*/         regFmt,
            /*testID*/         testID,
            /*patternsToTest*/ {true,true,true}};

        testDcvReg.addReg(regInfo);
        totalRegAdded++;
    }

    if (verbose) {
        std::cout << "\n";
        struct phxRegInfo *phxInfo = &(PHX_HCVI_REGTEST[0]);
        for (int cnt=0; cnt < totalRegAdded; cnt++) {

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
    dlogPassed = testDcvReg.doRegTest((LTXC::DCVAPI::testMethodEnum)testCrossTalk);

    // clean up the pgid's
    std::map<int, PinGroupFilter *> ::iterator FilterIter(formatFilterMap.begin());
    while (FilterIter != formatFilterMap.end()) {
        delete (*FilterIter).second;
        ++FilterIter;
    }

    std::map<int, utl_IPinML *> ::iterator PinInfoIter(pinInfoGrpMap.begin());
    while (PinInfoIter != pinInfoGrpMap.end()) {
        delete (*PinInfoIter).second;
        ++PinInfoIter;
    }

    // Reset registers to non-zero reset states
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());    
    for (Core::SegmentRsrcIter segItr(viAiPins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
        reg.setResource(*segItr);
        // AWG_END
        reg.write(AWG_END, AWG_END_VAL_RESET << AWG_END_VAL_OFFSET);
        
        // RLY_LFC_DELAY
        reg.write(RLY_LFC_DELAY, RLY_LFC_DELAY_VAL_RESET << RLY_LFC_DELAY_VAL_OFFSET);

        // DDR_CH_OFFSET
        int ddrResetVal(DDR_CH_OFFSET_OFFSET_RESET);
        if (HCVI_DcvUtil::isSim())
            ddrResetVal = 0x2000;
        reg.write(DDR_CH_OFFSET, ddrResetVal << DDR_CH_OFFSET_OFFSET_OFFSET);

        // XADC_CSR
        reg.write(XADC_CSR, XADC_CSR_AVG_WE | (XADC_CSR_AVG_RESET << XADC_CSR_AVG_OFFSET));
    }

    // Clear any OVF/UNF flags
    VI.ClearMeasurements(viAPins);

    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}