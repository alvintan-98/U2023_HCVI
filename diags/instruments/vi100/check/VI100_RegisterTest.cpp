
///////////////////////////////////////////////////////////////////////////
//                                                                       //
//    Confidential and Proprietary.                                      //
//    Copyright 2021- by LTX-Credence, Milpitas, California.             //
//                                                                       //
//    All Rights Reserved Under Copyright Laws Of The United States.     //
//                                                                       //
//    LTX-Credence reserves all rights, title and interest with respect  //
//    to copying, modification or the distribution of such software      //
//    programs and associated documentation.                             //
//                                                                       //
///////////////////////////////////////////////////////////////////////////
//
// Module : VI100_RegisterTest.cpp
// Created: 05/04/2021
// Description:
//              Register Test 
// History:
//           05/04/2021   -Wayne- Created.
//
///////////////////////////////////////////////////////////////////////////
#include "VI100_RegTest.h"                         // Structures that show registers to test
#include "VI100_RegisterTest.h"
#include "VI100_Check_TestID_Registry.h"           // for VI100_ck_Registry
#include "config/phx_vi100/VI100Globals.h"
#include "support_lib/vi100/config/vi100ConfigSupport.h"
#include "dev/PinGroupFilter.h"
#include "genericDlog.h"                          // for GenericDlog::
#include "UDSDiagSupport.h"                       // DiagSupportLib::GetTaskParameter
#include "core/testerbus/hwaccess/HWContext.h"    // LTXC::Core::HWContext
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "../common/VI100_DiagUtil.h"
#include "support_lib/vi100/config/vi100ConfigSupport.h"

using namespace LTXC;
using namespace DCV;        //for DLOG
using namespace DCVAPI;
using namespace DCV;        // for GenericDlog::
using namespace LTXC::PHX_VI100::SEG1::VIC;
using namespace LTXC::VI100_SUP_LIB;
//------------------------------------------------------------------------
// Support functions/variables
//------------------------------------------------------------------------

int VI100_RegisterTest::m_verbose(0);

namespace {
    bool  isDataBus(false);
}

//------------------------------------------------------------------------
// The following function recovers the SegBus after a "deadbad1" (= BUS OFF)
// Returns true if a Bus error was detected (and recovered)
bool VI100_dcvReg::recoverReg(int /*slot*/, LTXC::Core::Register &reg, Core::HWContext &hwc)
{
    // A register error occurred. Check for bus shutdown (0xdeadbad1) and reset it
    int resetWaitDly(1); // Wait 1us after issuing an SBUS reset
    int errBits = reg.read(PHX_VI100::SEG2::CPIN::SBUS_STAT) & PHX_VI100::SEG2::CPIN::SBUS_STAT_SB_OFF;
    if (errBits != 0) {
        reg.write(PHX_VI100::SEG2::CPIN::SBUS_CTL, PHX_VI100::SEG2::CPIN::SBUS_CTL_RST);
        hwc.usDelay().wait(reg.getTag(resetWaitDly).get());
        return true;
    }
    return false;
}

// The following function converts the instrRelId (used by the reg test engine
// by default) into a user channel (1-8)
int VI100_dcvReg::getChannelToLog(int instrumentRelativeId)
{
    return (VI100_SUP_LIB::VI100ConfigSupport::getRelChannelId(instrumentRelativeId));
}

//------------------------------------------------------------------------
LTXC::DCVAPI::DiagStatus VI100_RegisterTest::Execute(const utl_IPinML& iPins)
{
    GenericDlog::useRegistry(VI100_ck_Registry);

    std::string taskName = DCVAPI::DiagSupportAPI::GetExternalName();

    if(taskName.compare("Register Chk") == 0) {
        GenericDlog::DLogTestTitle("Register Chk");
        isDataBus=false;
    }
    else {
        GenericDlog::DLogTestTitle("Databus Chk");
        isDataBus=true;
    }

    int max_channels_per_section = PHX_VI100::MAX_RESOURCES_PER_SEGMENT;

    const struct phxRegInfo *phxInfo = &(PHX_VI100_REGTEST[0]);

    using namespace UTL;
    bool dlogPassed(true);
    char strMsg[256] = "";
    VI100_dcvReg testDcvReg;
    int testCrossTalk = 0;
    int totalRegAdded = 0;

    DiagSupportLib::GetCharParameter("Verbose", m_verbose);
    DiagSupportLib::GetCharParameter("TestCrossTalkMethod", testCrossTalk);

    std::map<int, PinGroupFilter *> formatFilterMap;    // Pin filter map
    std::map<int, utl_IPinML *> pinInfoGrpMap;          // IPinML map

    PinML viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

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
        for(utl_IPinMLIter pinItr = viAiPins.Begin(); !pinItr.End(); ++pinItr) {
            int slot = (*pinItr).GetBoardSlot();
            if(VI100ConfigSupport::getBoardTypeBySlotId(slot) == BoardType::VI100_16_BOARD && phxInfo->segNum == 2) {
                //std::cout << "VI100_16_BOARD" << std::endl;
                continue;
            }
            else
                testPins += UTL_GetPinMLFromPgid((*pinItr).GetPgid());
        }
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

    if (m_verbose) {
        std::cout << "\n";
        struct phxRegInfo *phxInfo = &(PHX_VI100_REGTEST[0]);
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

    std::map<int, utl_IPinML *>     ::iterator PinInfoIter(pinInfoGrpMap.begin());
    while (PinInfoIter != pinInfoGrpMap.end()) {
        delete (*PinInfoIter).second;
        ++PinInfoIter;
    }

    // Reset registers to non-zero reset states
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());    
    Core::Register &reg(hwc.getRegister());    
    for (Core::SegmentRsrcIter segItr(viAiPins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
      reg.setResource(*segItr);
      // VI_ADC_CSR
      reg.write(VI_ADC_CSR, 
          VI_ADC_CSR_EN_CH_ADC_CVT_WE | (VI_ADC_CSR_EN_CH_ADC_CVT_RESET << VI_ADC_CSR_EN_CH_ADC_CVT_OFFSET));
      
      // MVD_SAMPLE_INT
      reg.write(MVD_SAMPLE_INT,
          MVD_SAMPLE_INT_VAL_WE | (MVD_SAMPLE_INT_VAL_RESET << MVD_SAMPLE_INT_VAL_OFFSET));
      
      // DBG_ADC_IDLY
      reg.write(DBG_ADC_IDLY,
          (DBG_ADC_IDLY_DLY16_RESET << DBG_ADC_IDLY_DLY16_OFFSET) |
          (DBG_ADC_IDLY_DLY15_RESET << DBG_ADC_IDLY_DLY15_OFFSET) |
          (DBG_ADC_IDLY_DLY14_RESET << DBG_ADC_IDLY_DLY14_OFFSET) |
          (DBG_ADC_IDLY_DLY13_RESET << DBG_ADC_IDLY_DLY13_OFFSET) |
          (DBG_ADC_IDLY_DLY12_RESET << DBG_ADC_IDLY_DLY12_OFFSET) |
          (DBG_ADC_IDLY_DLY11_RESET << DBG_ADC_IDLY_DLY11_OFFSET) |
          (DBG_ADC_IDLY_DLY10_RESET << DBG_ADC_IDLY_DLY10_OFFSET) |
          (DBG_ADC_IDLY_DLY9_RESET  << DBG_ADC_IDLY_DLY9_OFFSET ) |
          (DBG_ADC_IDLY_DLY8_RESET  << DBG_ADC_IDLY_DLY8_OFFSET ) |
          (DBG_ADC_IDLY_DLY7_RESET  << DBG_ADC_IDLY_DLY7_OFFSET ) |
          (DBG_ADC_IDLY_DLY6_RESET  << DBG_ADC_IDLY_DLY6_OFFSET ) |
          (DBG_ADC_IDLY_DLY5_RESET  << DBG_ADC_IDLY_DLY5_OFFSET ) |
          (DBG_ADC_IDLY_DLY4_RESET  << DBG_ADC_IDLY_DLY4_OFFSET ) |
          (DBG_ADC_IDLY_DLY3_RESET  << DBG_ADC_IDLY_DLY3_OFFSET ) |
          (DBG_ADC_IDLY_DLY2_RESET  << DBG_ADC_IDLY_DLY2_OFFSET ) |
          (DBG_ADC_IDLY_DLY1_RESET  << DBG_ADC_IDLY_DLY1_OFFSET));
      
      // DDR_CH_OFFSET
      int ddrResetVal(DDR_CH_OFFSET_OFFSET_RESET);
      if (VI100_DcvUtil::isSim())
        ddrResetVal = 0x2000;
      reg.write(DDR_CH_OFFSET,
          ddrResetVal << DDR_CH_OFFSET_OFFSET_OFFSET);
    }

    // Clear any OVF/UNF flags
    VI.ClearMeasurements(viAPins);


    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
