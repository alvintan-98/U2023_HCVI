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
// Module: HCVI_RelayTests.cpp
//
// Purpose: Check all internal relays/switches/resistors on the HCVI board
//
//////////////////////////////////////////////////////////////////////////

#include "HCVI_RelayTests.h" // class definition
#include "../common/HCVI_DiagUtil.h"
#include "cosmlib/numeric/EngValue.h"
#include "dev/PinGroupFilter.h"
#include "DCVBase.h"
#include "DcvPmu.h"
#include "genericDlog.h" // for GenericDlog::
#include "HCVI_CheckTestIdRegistry.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "UDSDiagSupport.h" // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "vi/support/hcvi/idriver/calConnect.h"
#include <iomanip>

using namespace UTL;
using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;    // for DLOG
using namespace LTXC::PHX_HCVI;
using namespace std;

namespace {
    std::vector<HCVI_RelayTests::rlyTestInfo> slotRlyInfoVec1 = {
        // TestName            testId   Irange    Iforce ExpClMeasV ExpOpMeasV HiLimClMeasV LoLimClMeasV HiLimOpMeasV LoLimOpMeasV RloadRlyVal
        {"BLF_SLF,RLY_GND",    10000,   1.0e-3,   1.0e-3,      0.0,       5.5,     20.3e-3,       -0.02,         6.5,         4.5,        0.5},
    };
    std::vector<HCVI_RelayTests::rlyTestInfo> slotRlyInfoVec2 = {
        // TestName            testId   Irange    Iforce ExpClMeasV ExpOpMeasV HiLimClMeasV LoLimClMeasV HiLimOpMeasV LoLimOpMeasV RloadRlyVal
        {"RLY_LS_CAL_30A",     20000,   1.0e-3,   1.0e-3,     0.16,       5.5,        0.32,         0.0,         6.5,         4.5,     0.0167},
        {"RLY_LS_CAL_5A",      20100,   1.0e-3,   1.0e-3,     0.16,       5.5,        0.32,         0.0,         6.5,         4.5,        0.1},
        {"RLY_LS_CAL_500mA",   20200,   1.0e-3,   1.0e-3,     0.16,       5.5,        0.32,         0.0,         6.5,         4.5,          1},
        {"RLY_LS_CAL_50mA",    20300,   1.0e-3,   1.0e-3,     0.16,       5.5,        0.32,         0.0,         6.5,         4.5,         10},
        {"BLS_SLS",            20400,   1.0e-3,   1.0e-3,     0.16,       5.5,        0.32,         0.0,         6.5,         4.5,         10},
    };
    std::vector<HCVI_RelayTests::rlyTestInfo> slotRlyInfoVec3 = {
        // TestName            testId   Irange    Iforce ExpClMeasV ExpOpMeasV HiLimClMeasV LoLimClMeasV HiLimOpMeasV LoLimOpMeasV RloadRlyVal
        {"HF_CAL_30A",         30000, 100.0e-3, 100.0e-3,  1.67e-3,       5.5,         0.160,      -0.018,         6.5,         4.5,     0.0167},
        {"HF_CAL_5A",          30100, 100.0e-3, 100.0e-3,     0.01,       5.5,         0.168,      -0.010,         6.5,         4.5,        0.1},
        {"HF_CAL_500MA",       30200, 100.0e-3, 100.0e-3,      0.1,       5.5,        0.2625,        0.08,         6.5,         4.5,        1.0},
        {"HF_CAL_50MA",        30300, 100.0e-3, 100.0e-3,      1.0,       5.5,         1.208,        0.98,         6.5,         4.5,       10.0},
        {"HF_CAL_5MA",         30400,   2.0e-3,   2.0e-3,      0.2,       5.5,        0.2132,        0.18,         6.5,         4.5,      100.0},
        {"HF_CAL_500UA",       30500,   2.0e-3,   2.0e-3,      2.0,       5.5,         2.103,        1.98,         6.5,         4.5,     1.0e+3},
        {"HF_CAL_50UA",        30600,  30.0e-6,  30.0e-6,      0.3,       5.5,         0.315,        0.28,         6.5,         4.5,    10.0e+3},
        {"HF_CAL_5UA",         30700,  30.0e-6,  30.0e-6,      3.0,       5.5,         3.150,        2.98,         6.5,         4.5,   100.0e+3},
        {"BHF_SHF",            30800,   1.0e-3,   1.0e-3,      0.0,       5.5,         0.000,        0.00,         6.5,         4.5,   100.0e+3},
    };
    std::vector<HCVI_RelayTests::rlyTestInfo> slotRlyInfoVec4 = {
        // TestName            testId   Irange    Iforce ExpClMeasV ExpOpMeasV HiLimClMeasV LoLimClMeasV HiLimOpMeasV LoLimOpMeasV RloadRlyVal
        {"HS_CAL_30A",         40000,  10.0e-3,  10.0e-3,    1.860,       5.5,       2.33,        1.40,          6.5,        4.5,      0.0167},
        {"HS_CAL_5A",          40100,  10.0e-3,  10.0e-3,    1.861,       5.5,       2.33,        1.40,          6.5,        4.5,         0.1},
        {"HS_CAL_500MA",       40200,  10.0e-3,  10.0e-3,    1.870,       5.5,       2.34,        1.40,          6.5,        4.5,         1.0},
        {"HS_CAL_50MA",        40300,  10.0e-3,  10.0e-3,    1.960,       5.5,       2.45,        1.47,          6.5,        4.5,        10.0},
        {"HS_CAL_5MA",         40400,   2.0e-3,   2.0e-3,    0.572,       5.5,       0.72,        0.43,          6.5,        4.5,       100.0},
        {"HS_CAL_500UA",       40500,   2.0e-3,   2.0e-3,    2.372,       5.5,       2.97,        1.78,          6.5,        4.5,      1.0e+3},
        {"HS_CAL_50UA",        40600,  30.0e-6,  30.0e-6,    0.306,       5.5,       0.38,        0.23,          6.5,        4.5,     10.0e+3},
        {"HS_CAL_5UA",         40700,  30.0e-6,  30.0e-6,    3.006,       5.5,       3.76,        2.25,          6.5,        4.5,    100.0e+3},
        {"BHS_SHS",            40900,   1.0e-3,   1.0e-3,    0.000,       5.5,       0.00,        0.00,          6.5,        4.5,    100.0e+3},
    };
    std::vector<HCVI_RelayTests::rlyTestInfo> chanRlyInfoVec1 = {
        // TestName            testId   Irange    Iforce ExpClMeasV ExpOpMeasV HiLimClMeasV LoLimClMeasV HiLimOpMeasV LoLimOpMeasV RloadRlyVal
        {"HS_CAL, HF_CAL",      50000,   4.0e-6,   4.0e-6,      4.0,       5.5,         4.2,         3.8,         6.5,         4.5,     0.0167},
        {"LOCAL_HS",            50300,  40.0e-6,  40.0e-6,    1.542,       5.5,        1.62,        1.46,         6.5,         4.5,     0.0167},
    };
   std::vector<HCVI_RelayTests::rlyTestInfo> chanRlyInfoVec2 = {
        // TestName            testId   Irange    Iforce ExpClMeasV ExpOpMeasV HiLimClMeasV LoLimClMeasV HiLimOpMeasV LoLimOpMeasV RloadRlyVal
        {"LS_CAL,HS_LS",       60000,  40.0e-6,  40.0e-6,      2.34,       5.5,        2.46,       2.226,         6.5,         4.5,   0.0167},
    };
    std::vector<HCVI_RelayTests::rlyTestInfo> chanRlyInfoVec3 = {
        // TestName            testId   Irange    Iforce ExpClMeasV ExpOpMeasV HiLimClMeasV LoLimClMeasV HiLimOpMeasV LoLimOpMeasV RloadRlyVal
        {"LOCAL_LS, LF_CAL",   70000,  40.0e-6,  40.0e-6,      3.88,       5.5,        4.08,        3.68,         6.5,         4.5,      -1.0},
    };
    std::vector<HCVI_RelayTests::rlyTestInfo> chanRlyInfoVecHfCal = {
        // TestName            testId   Irange      Iforce   ExpClMeasV ExpOpMeasV HiLimClMeasV LoLimClMeasV HiLimOpMeasV LoLimOpMeasV RloadRlyVal
        {"HF_CAL",              80000,  100.0e-3, 100.0e-3,      0.1075,       5.5,       0.355,      -0.355,         6.5,         4.5,      -1.0},
    };

    void connectThctlResistor(int thctlSlotNum, bool connect) {
      if (connect) {
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "R_RHF_BHF", true);     // K20
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "S_RES_VMTR_N", true);          
      }
      else {
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "R_RHF_BHF", false);     // K20
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "S_RES_VMTR_N", false);          
      }
    };
}
LTXC::DCVAPI::DiagStatus HCVI_RelayTests::Execute(const utl_IPinML& iPins)
{
    GenericDlog::useRegistry(HCVI_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
    bool testPassed(true);
    bool runPerSlotRelaysTest = true;
    bool runPerChanRelaysTest = true;
    // Get the task parameters
    DCVAPI::DiagSupportAPI::GetCharParameter("RunPerSlotRelaysTest", runPerSlotRelaysTest);
    DCVAPI::DiagSupportAPI::GetCharParameter("RunPerChanRelaysTest", runPerChanRelaysTest);

    PinML viAPins;
    utl_IPinML viAiPins;
    HCVI_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    HCVI_DcvUtil::disconnectAllRelays(viAiPins, true); // Disconnect all relays for the given pins
#ifdef USE_FPVI_POWERBOX
    HCVI_DcvUtil::setRailsV(viAPins, 25, -25);
#else
    VI.SetRailsV(viAPins, 25, -25); // Balance Rails
#endif
    if (runPerSlotRelaysTest)
    {
        GenericDlog::DLogSubtitle("Test BLF_SLF and RLY_GND");
        testPassed &= TestPerSlotCalbusRelays1(viAiPins);
        GenericDlog::DLogSubtitle("Test BLS_SLS and RLY_LS_CAL_xxA");
        testPassed &= TestPerSlotCalbusRelays2(viAiPins);
        GenericDlog::DLogSubtitle("Test BHF_SHF and RLY_HF_CAL_xxA");
        testPassed &= TestPerSlotCalbusRelays3(viAiPins);
        GenericDlog::DLogSubtitle("Test BHS_SHS and RLY_HS_CAL_xxA");
        testPassed &= TestPerSlotCalbusRelays4(viAiPins);
    }

    if (runPerChanRelaysTest) {
        // Set all channels to HiZ
        VI.Force(viAPins, VI_FORCE_I, 0.0, HCVI_DcvUtil::r5mA, HCVI_DcvUtil::r10V, 5.5, 0, UTL_VOID);
        VI.Gate(viAPins,VI_GATE_OFF_HIZ); 

        GenericDlog::DLogSubtitle("Test HF_CAL, HS_CAL and LOCAL_HS");
        testPassed &= TestPerChanRelays1(viAiPins);
        GenericDlog::DLogSubtitle("Test LS_CAL and HS_LS");
        testPassed &= TestPerChanRelays2(viAiPins);
        GenericDlog::DLogSubtitle("Test LF_CAL and LOCAL_LS");
        testPassed &= TestPerChanRelays3(viAiPins);
        GenericDlog::DLogSubtitle("Test HF_CAL");
        testPassed &= TestPerChanRelaysHfCal(viAiPins);
        GenericDlog::DLogSubtitle("Test Kelvin Rlys");
        testPassed &= TestKelvinRly(viAiPins);
    }

    return testPassed ? DCVAPI::DiagStatus::DIAGSTATUS_PASS : DCVAPI::DiagStatus::DIAGSTATUS_FAIL;
}

void HCVI_RelayTests::DlogThctlFIMV(bool rlyStatus, int slot, int chan, rlyTestInfo dLogInfo, const char* comment, int testId)
{
    // 500uS delay added to avoid hot-switching in current too soon 
    Cosmos::MicroSecDelay::wait(500);
    #if 0    
    // SPR 192985 - Do min(1mA,FIVal) for open case    
    if(!rlyStatus)
    {
        if(dLogInfo.iForce>1.0e-3)
        {
          g_pmu->force( // Exceute g_pmu forceI in advance. Because same iForce value
              /*slot*/      slot,
              /*channel*/   1,
              /*voltage*/   dLogInfo.expOpMeasV,
              /*vrange*/    HCVI_DcvUtil::r10V,
              /*current*/   1.0e-3,
              /*irange*/    1.0e-3,
              /*ForceMode*/ DcvPmu::ForceCurrent);
         } 
    }
    #endif
    // FI THCTL gate_on
    g_pmu->gate_on(slot, 1);
    // Wait for settle
    Cosmos::MicroSecDelay::wait(10000); //TODO: Only need 3mS for non-1Mohm connections    

    double measVoltageVal(0.0);
    double expVal(0.0);
    double loLimVal(0.0);
    double hiLimVal(0.0);
    if (rlyStatus) {
        expVal   = dLogInfo.expClMeasV;
        loLimVal = dLogInfo.loLimClMeasV;
        hiLimVal = dLogInfo.hiLimClMeasV;
    }
    else {
        expVal   = dLogInfo.expOpMeasV;
        loLimVal = dLogInfo.loLimOpMeasV;
        hiLimVal = dLogInfo.hiLimOpMeasV;
    }
    // MV with THCTL and datalog
    g_pmu->measure(slot, 1, &measVoltageVal); // Measure with THCTL Voltmeter
    if (HCVI_DcvUtil::isSim())
        measVoltageVal = expVal;

    GenericDlog::DLog(
        /* testID   */ testId,
        /* slot     */ slot,
        /* chan     */ chan,
        /* value    */ measVoltageVal,
        /* expected */ expVal,
        /* loLim    */ loLimVal,
        /* hiLim    */ hiLimVal,
        /* scaling  */ DCV::DLOG_SCALE_NONE,
        /* units    */ DCV::DLOG_UNIT_VOLT,
        /* comment  */ comment );
    if(testId == chanRlyInfoVecHfCal[0].testId) {
        double forceI = chanRlyInfoVecHfCal[0].iForce;
        double pathR(measVoltageVal/forceI);
        expVal /= forceI;
        loLimVal = expVal - expVal * 1;
        hiLimVal = expVal + expVal * 1;
        if(testId == chanRlyInfoVecHfCal[0].testId) {
            loLimVal = -6;
            hiLimVal = 6;
        }
        testId += 1;
        GenericDlog::DLog(
            /* testID   */ testId,
            /* slot     */ slot,
            /* chan     */ chan,
            /* value    */ pathR,
            /* expected */ expVal,
            /* loLim    */ loLimVal,
            /* hiLim    */ hiLimVal,
            /* scaling  */ DCV::DLOG_SCALE_NONE,
            /* units    */ DCV::DLOG_UNIT_OHM,
            /* comment  */ "Path Resistance" );
    }

    // FI THCTL gate_off
    g_pmu->gate_off(slot, 1);
    #if 0
    if(!rlyStatus)
    {
        if(dLogInfo.iForce>1.0e-3)
        {
          g_pmu->force( // Exceute g_pmu forceI in advance. Because same iForce value
              /*slot*/      slot,
              /*channel*/   1,
              /*voltage*/   dLogInfo.expOpMeasV,
              /*vrange*/    HCVI_DcvUtil::r10V,
              /*current*/   dLogInfo.iForce,
              /*irange*/    dLogInfo.iRange,
              /*ForceMode*/ DcvPmu::ForceCurrent);
         } 
    }
    #endif
    Cosmos::MicroSecDelay::wait(10000); //TODO: Only need 3mS for non-1Mohm connections    
#if 0
    double zeroVoltage(0);
    g_pmu->measure(slot, 1, &zeroVoltage); // Measure with THCTL Voltmeter
    if ((zeroVoltage > 500e-3) || (zeroVoltage < -500e-3)) {
      // Voltage did not reach 0V (+/- threshold)
      // Throw an exception
      std::ostringstream msg;
      msg << "ERROR: Voltage for Slot " << slot << " Chan " << chan << " did not reach 0V (" << zeroVoltage << "V). Aborting Test";
      COSMOS_THROW(Cosmos::RuntimeError, msg.str(), "");
    }
#endif
}

bool HCVI_RelayTests::TestPerSlotCalbusRelays1(const utl_IPinML& iPins)
{
    bool testPassed(true);
    std::stringstream dLogMsg;

    // Iterate over cages
    PinGroupFilter filtGrpBy1(iPins, 1); // Grap every channel
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
    for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr != cagePinGrpBy1Map.end(); cageItr++)
    {
        utl_IPinML iPinsPerCage = ((*cageItr).second); // This contains all the selected pins for this cage
        int thctlSlotNum = FIRST_THCTL_SLOT;
        int const cageNum((*cageItr).first);
        if (cageNum == 1)
            thctlSlotNum = SECOND_THCTL_SLOT;

        // 1. Open all resistors switches, segment switches, and channel switches before running any of the tests.
        //VI100_DcvUtil::DisconnectAllTestSwitches(iPinsPerCage, thctlSlotNum);

        g_pmu->init(thctlSlotNum); // Initialize
        if (!g_pmu->is_pmu_calibrated(thctlSlotNum))
            std::cout << "WARNING: THCTL PMU is not calibrated! results may be inaccurate" << std::endl;

        // 2. Close all switches of PathConnect and MeasureConnection
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MHF_BHF_N", true); // K5. THCTL MeasureConnection(MHF_BHF, MLF_GND)
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MLF_GND_N", true); // K8
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "IHF_BHF", true);     // K17. THCTL PathConnect(IHF_BHF, BHF_BLF)
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "R_BHF_BLF", true);   // K23

        g_pmu->force( // Exceute g_pmu forceI in advance. Because same iForce value
            /*slot*/ thctlSlotNum,
            /*channel*/ 1,
            /*voltage*/ slotRlyInfoVec1[0].expOpMeasV,
            /*vrange*/ HCVI_DcvUtil::r10V,
            /*current*/ slotRlyInfoVec1[0].iForce,
            /*irange*/ slotRlyInfoVec1[0].iRange,
            /*ForceMode*/ DcvPmu::ForceCurrent);

        // Iterate over slots
        PinGroupFilter filtPinsPerSlot(iPinsPerCage, 1); // Get per slot PinML
        SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());
        for (SlotIPinMLMap::iterator slotItr = slotPinsGrpBySlotMap.begin(); slotItr != slotPinsGrpBySlotMap.end(); ++slotItr)
        {
            utl_IPinML iPinsPerSlot = ((*slotItr).second); // this contains all the pins for this slot
            PinML pinsPerSlot = UTL_GetPinMLFromPgid(iPinsPerSlot.GetPgid());

            // Close switches RLY_GND and BLF_SLF.
            CalConnect::connectBoardGndCalRelay(iPinsPerSlot);
            CalConnect::connectBoardCalBusToBackplane(iPinsPerSlot, CalConnect::CAL_LF);

            int slot = (*slotItr).first;;
            int chan = 0; // Not associated with any channel, so use 0

            // THCTL FIMV and datalog close-loop
            int testId = slotRlyInfoVec1[0].testId;
            dLogMsg.str("");
            dLogMsg << "Close Loop : " << slotRlyInfoVec1[0].testName << std::endl;
            DlogThctlFIMV(/*rlyStatus*/ true, slot, chan, slotRlyInfoVec1[0], dLogMsg.str().c_str(), testId);

            // 8. Open BLF_SLF
            CalConnect::disconnectBoardCalBusToBackplane(iPinsPerSlot, CalConnect::CAL_LF);
            testId = slotRlyInfoVec1[0].testId + 100,
            dLogMsg.str("");
            dLogMsg << "Open BLF_SLF" << std::endl;
            DlogThctlFIMV(/*rlyStatus*/ false, slot, chan, slotRlyInfoVec1[0], dLogMsg.str().c_str(), testId);

            // 11. Close BLF_SLF and open RLY_GND
            CalConnect::connectBoardCalBusToBackplane(iPinsPerSlot, CalConnect::CAL_LF);
            CalConnect::disconnectBoardGndCalRelay(iPinsPerSlot);

            // 12-13. THCTL FIMV and datalog HF_LF_CAL open
            testId = slotRlyInfoVec1[0].testId + 200,
            dLogMsg.str("");
            dLogMsg << "Open RLY_GND" << std::endl;
            DlogThctlFIMV(/*rlyStatus*/ false, slot, chan, slotRlyInfoVec1[0], dLogMsg.str().c_str(), testId);

            // Slot level initialize: BLF_SLF
            CalConnect::disconnectBoardCalBusToBackplane(iPinsPerSlot, CalConnect::CAL_LF);
        } // Slot iterator
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MHF_BHF_N", false); // K5. THCTL MeasureConnection(MHF_BHF, MLF_GND)
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MLF_GND_N", false); // K8
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "IHF_BHF", false);     // K17. THCTL PathConnect(IHF_BHF, BHF_BLF)
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "R_BHF_BLF", false);   // K23
    } // Cage iterator
    return testPassed;
}

bool HCVI_RelayTests::TestPerSlotCalbusRelays2(const utl_IPinML &iPins)
{
    bool testPassed(true);
    std::stringstream dLogMsg;

    // Iterate over cages
    PinGroupFilter filtGrpBy1(iPins, 1); // Grap every channel
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
    for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr != cagePinGrpBy1Map.end(); cageItr++)
    {
        utl_IPinML iPinsPerCage = ((*cageItr).second); // This contains all the selected pins for this cage
        int thctlSlotNum = FIRST_THCTL_SLOT;
        int const cageNum((*cageItr).first);
        if (cageNum == 1)
            thctlSlotNum = SECOND_THCTL_SLOT;

        g_pmu->init(thctlSlotNum); // Initialize
        if (!g_pmu->is_pmu_calibrated(thctlSlotNum))
            std::cout << "WARNING: THCTL PMU is not calibrated! results may be inaccurate" << std::endl;

        // Close all switches of PathConnect and MeasureConnection
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MHF_BHF_N", true); // K5. THCTL MeasureConnection(MHF_BHF, MLF_GND)
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MLF_GND_N", true); // K8
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "IHF_BHF", true);     // K17. THCTL PathConnect(IHF_BHF, BHF_BLF)
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "R_BLS_BLF", true);   // K26
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "R_BHF_BLF", true); // K23

        g_pmu->force( // Exceute g_pmu forceI in advance. Because same iForce value
            /*slot*/ thctlSlotNum,
            /*channel*/ 1,
            /*voltage*/ slotRlyInfoVec2[0].expOpMeasV,
            /*vrange*/ HCVI_DcvUtil::r10V,
            /*current*/ slotRlyInfoVec2[0].iForce,
            /*irange*/ slotRlyInfoVec2[0].iRange,
            /*ForceMode*/ DcvPmu::ForceCurrent);

        // Iterate over slots
        PinGroupFilter filtPinsPerSlot(iPinsPerCage, 1); // Get per slot PinML
        SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());
        for (SlotIPinMLMap::iterator slotItr = slotPinsGrpBySlotMap.begin(); slotItr != slotPinsGrpBySlotMap.end(); ++slotItr)
        {
            utl_IPinML iPinsPerSlot = ((*slotItr).second); // this contains all the pins for this slot
            PinML pinsPerSlot = UTL_GetPinMLFromPgid(iPinsPerSlot.GetPgid());

            // Close switches RLY_GND and BLF_SLF.
            CalConnect::connectBoardGndCalRelay(iPinsPerSlot);
            CalConnect::connectBoardCalBusToBackplane(iPinsPerSlot, CalConnect::CAL_LS);

            int slot = (*slotItr).first;
            int chan = 0; // Not associated with any channel, so use 0

            for (int tp(0); tp < 4; ++tp) {
                // Close RLY_LS_CAL_30A, RLY_LS_CAL_5A, RLY_LS_CAL_500mA, RLY_LS_CAL_50mA
                HCVI_DcvUtil::connectBoardCalResistorLs(iPinsPerSlot, slotRlyInfoVec2[tp].rLoadRlyVal);
                int testId = slotRlyInfoVec2[tp].testId;
                dLogMsg.str("");
                dLogMsg << "Close Loop : " << slotRlyInfoVec2[tp].testName << std::endl;
                DlogThctlFIMV(/*rlyStatus*/ true, slot, chan, slotRlyInfoVec2[tp], dLogMsg.str().c_str(), testId);
                if (tp != 3) // leave the last one connected for next test
                    HCVI_DcvUtil::disconnectBoardCalResistorLs(iPinsPerSlot, slotRlyInfoVec2[tp].rLoadRlyVal);
            }

            // Test BLS_SLS
            CalConnect::disconnectBoardCalBusToBackplane(iPinsPerSlot, CalConnect::CAL_LS);
            int testId = slotRlyInfoVec2[4].testId;
            dLogMsg.str("");
            dLogMsg << "Open " << slotRlyInfoVec2[4].testName << std::endl;
            DlogThctlFIMV(/*rlyStatus*/ false, slot, chan, slotRlyInfoVec2[4], dLogMsg.str().c_str(), testId);

            // Slot level initialize: BLS_SLS
            CalConnect::disconnectBoardCalBusToBackplane(iPinsPerSlot, CalConnect::CAL_LS);
            HCVI_DcvUtil::disconnectBoardCalResistorLs(iPinsPerSlot, slotRlyInfoVec2[3].rLoadRlyVal);
        } // Slot iterator
        
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MHF_BHF_N", false); // K5. THCTL MeasureConnection(MHF_BHF, MLF_GND)
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MLF_GND_N", false); // K8
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "IHF_BHF", false);     // K17. THCTL PathConnect(IHF_BHF, BHF_BLF)
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "R_BLS_BLF", false);   // K26
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "R_BHF_BLF", false); // K23
    } // Cage iterator
    return testPassed;
}

bool HCVI_RelayTests::TestPerSlotCalbusRelays3(const utl_IPinML &iPins)
{
    bool testPassed(true);
    std::stringstream dLogMsg;

    // Iterate over cages
    PinGroupFilter filtGrpBy1(iPins, 1); // Grap every channel
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
    for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr != cagePinGrpBy1Map.end(); cageItr++)
    {
        utl_IPinML iPinsPerCage = ((*cageItr).second); // This contains all the selected pins for this cage
        int thctlSlotNum = FIRST_THCTL_SLOT;
        int const cageNum((*cageItr).first);
        if (cageNum == 1)
            thctlSlotNum = SECOND_THCTL_SLOT;

        g_pmu->init(thctlSlotNum); // Initialize
        if (!g_pmu->is_pmu_calibrated(thctlSlotNum))
            std::cout << "WARNING: THCTL PMU is not calibrated! results may be inaccurate" << std::endl;

        // Close all switches of PathConnect and MeasureConnection
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MHF_BHF_N", true); // K5. THCTL MeasureConnection(MHF_BHF, MLF_GND)
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MLF_GND_N", true); // K8
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "IHF_BHF", true);     // K17. THCTL PathConnect(IHF_BHF, BHF_BLF)

        // Iterate over slots
        PinGroupFilter filtPinsPerSlot(iPinsPerCage, 1); // Get per slot PinML
        SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());
        for (SlotIPinMLMap::iterator slotItr = slotPinsGrpBySlotMap.begin(); slotItr != slotPinsGrpBySlotMap.end(); ++slotItr)
        {
            utl_IPinML iPinsPerSlot = ((*slotItr).second); // this contains all the pins for this slot
            PinML pinsPerSlot = UTL_GetPinMLFromPgid(iPinsPerSlot.GetPgid());

            // Close switches RLY_GND and BLF_SLF.
            CalConnect::connectBoardGndCalRelay(iPinsPerSlot);
            CalConnect::connectBoardCalBusToBackplane(iPinsPerSlot, CalConnect::CAL_HF);

            int slot = (*slotItr).first;
            int chan = 0; // Not associated with any channel, so use 0

            // RLY_HF_30A has 4 switches to test so we need to iterate over them
            g_pmu->force( // Program THCTL, but it is still Gated Off
                /*slot*/ thctlSlotNum,
                /*channel*/ 1,
                /*voltage*/ slotRlyInfoVec3[0].expOpMeasV,
                /*vrange*/ HCVI_DcvUtil::r10V,
                /*current*/ slotRlyInfoVec3[0].iForce,
                /*irange*/ slotRlyInfoVec3[0].iRange,
                /*ForceMode*/ DcvPmu::ForceCurrent);
            for (int i(0); i < 4; ++i)
            {
                HCVI_DcvUtil::connectBoardCalResistorHf(iPinsPerSlot, slotRlyInfoVec3[0].rLoadRlyVal, (1 << i));
                int testId = slotRlyInfoVec3[0].testId + (i * 10);
                dLogMsg.str("");
                dLogMsg << "Close Loop : " << slotRlyInfoVec3[0].testName << " Switch " << i + 1 << std::endl;
                DlogThctlFIMV(/*rlyStatus*/ true, slot, chan, slotRlyInfoVec3[0], dLogMsg.str().c_str(), testId);
                HCVI_DcvUtil::disconnectBoardCalResistorHf(iPinsPerSlot, slotRlyInfoVec3[0].rLoadRlyVal);
            }

            for (int tp(1); tp <= 7; ++tp)
            {
                g_pmu->force( // Program THCTL, but it is still Gated Off
                    /*slot*/ thctlSlotNum,
                    /*channel*/ 1,
                    /*voltage*/ slotRlyInfoVec3[tp].expOpMeasV,
                    /*vrange*/ HCVI_DcvUtil::r10V,
                    /*current*/ slotRlyInfoVec3[tp].iForce,
                    /*irange*/ slotRlyInfoVec3[tp].iRange,
                    /*ForceMode*/ DcvPmu::ForceCurrent);

                HCVI_DcvUtil::connectBoardCalResistorHf(iPinsPerSlot, slotRlyInfoVec3[tp].rLoadRlyVal);
                int testId = slotRlyInfoVec3[tp].testId;
                dLogMsg.str("");
                dLogMsg << "Close Loop : " << slotRlyInfoVec3[tp].testName << std::endl;
                DlogThctlFIMV(/*rlyStatus*/ true, slot, chan, slotRlyInfoVec3[tp], dLogMsg.str().c_str(), testId);
                HCVI_DcvUtil::disconnectBoardCalResistorHf(iPinsPerSlot, slotRlyInfoVec3[tp].rLoadRlyVal);
            }

            // Test BHF_SHF
            HCVI_DcvUtil::connectBoardCalResistorHf(iPinsPerSlot, slotRlyInfoVec3[8].rLoadRlyVal);
            CalConnect::disconnectBoardCalBusToBackplane(iPinsPerSlot, CalConnect::CAL_HF);
            int testId = slotRlyInfoVec3[8].testId;
            dLogMsg.str("");
            dLogMsg << "Open " << slotRlyInfoVec3[8].testName << std::endl;
            DlogThctlFIMV(/*rlyStatus*/ false, slot, chan, slotRlyInfoVec3[8], dLogMsg.str().c_str(), testId);
            HCVI_DcvUtil::disconnectBoardCalResistorHf(iPinsPerSlot, slotRlyInfoVec3[8].rLoadRlyVal);
        } // Slot iterator

        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MHF_BHF_N", false); // K5. THCTL MeasureConnection(MHF_BHF, MLF_GND)
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MLF_GND_N", false); // K8
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "IHF_BHF", false);     // K17. THCTL PathConnect(IHF_BHF, BHF_BLF)
    } // Cage iterator
    return testPassed;
}

bool HCVI_RelayTests::TestPerSlotCalbusRelays4(const utl_IPinML &iPins)
{
    bool testPassed(true);
    std::stringstream dLogMsg;

    // Iterate over cages
    PinGroupFilter filtGrpBy1(iPins, 1); // Grap every channel
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
    for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr != cagePinGrpBy1Map.end(); cageItr++)
    {
        utl_IPinML iPinsPerCage = ((*cageItr).second); // This contains all the selected pins for this cage
        int thctlSlotNum = FIRST_THCTL_SLOT;
        int const cageNum((*cageItr).first);
        if (cageNum == 1)
            thctlSlotNum = SECOND_THCTL_SLOT;

        g_pmu->init(thctlSlotNum); // Initialize
        if (!g_pmu->is_pmu_calibrated(thctlSlotNum))
            std::cout << "WARNING: THCTL PMU is not calibrated! results may be inaccurate" << std::endl;

        // Close all switches of PathConnect and MeasureConnection
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MHF_BHF_N", true); // K5. THCTL MeasureConnection(MHF_BHF, MLF_GND)
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MLF_GND_N", true); // K8
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "IHF_BHF", true);     // K17. THCTL PathConnect(IHF_BHF, BHF_BLF)
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "R_BHS_BHF", true);   // K22.

        // Iterate over slots
        PinGroupFilter filtPinsPerSlot(iPinsPerCage, 1); // Get per slot PinML
        SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());
        for (SlotIPinMLMap::iterator slotItr = slotPinsGrpBySlotMap.begin(); slotItr != slotPinsGrpBySlotMap.end(); ++slotItr)
        {
            utl_IPinML iPinsPerSlot = ((*slotItr).second); // this contains all the pins for this slot
            PinML pinsPerSlot = UTL_GetPinMLFromPgid(iPinsPerSlot.GetPgid());

            // Close switches RLY_GND and BLF_SLF.
            CalConnect::connectBoardGndCalRelay(iPinsPerSlot);
            CalConnect::connectBoardCalBusToBackplane(iPinsPerSlot, CalConnect::CAL_HS);

            int slot = (*slotItr).first;
            int chan = 0; // Not associated with any channel, so use 0

            for (int tp(0); tp < 8; ++tp)
            {
                g_pmu->force( // Program THCTL, but it is still Gated Off
                    /*slot*/ thctlSlotNum,
                    /*channel*/ 1,
                    /*voltage*/ slotRlyInfoVec4[tp].expOpMeasV,
                    /*vrange*/ HCVI_DcvUtil::r10V,
                    /*current*/ slotRlyInfoVec4[tp].iForce,
                    /*irange*/ slotRlyInfoVec4[tp].iRange,
                    /*ForceMode*/ DcvPmu::ForceCurrent);

                HCVI_DcvUtil::connectBoardCalResistorHs(iPinsPerSlot, slotRlyInfoVec4[tp].rLoadRlyVal);
                int testId = slotRlyInfoVec4[tp].testId;
                dLogMsg.str("");
                dLogMsg << "Close Loop : " << slotRlyInfoVec4[tp].testName << std::endl;
                DlogThctlFIMV(/*rlyStatus*/ true, slot, chan, slotRlyInfoVec4[tp], dLogMsg.str().c_str(), testId);
                HCVI_DcvUtil::disconnectBoardCalResistorHs(iPinsPerSlot, slotRlyInfoVec4[tp].rLoadRlyVal);
            }

            // Test BHS_SHS
            HCVI_DcvUtil::connectBoardCalResistorHs(iPinsPerSlot, slotRlyInfoVec4[8].rLoadRlyVal);
            CalConnect::disconnectBoardCalBusToBackplane(iPinsPerSlot, CalConnect::CAL_HS);
            int testId = slotRlyInfoVec4[8].testId;
            dLogMsg.str("");
            dLogMsg << "Open " << slotRlyInfoVec4[8].testName << std::endl;
            DlogThctlFIMV(/*rlyStatus*/ false, slot, chan, slotRlyInfoVec4[8], dLogMsg.str().c_str(), testId);
            HCVI_DcvUtil::disconnectBoardCalResistorHs(iPinsPerSlot, slotRlyInfoVec4[8].rLoadRlyVal);
        } // Slot iterator

        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MHF_BHF_N", false); // K5. THCTL MeasureConnection(MHF_BHF, MLF_GND)
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MLF_GND_N", false); // K8
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "IHF_BHF", false);     // K17. THCTL PathConnect(IHF_BHF, BHF_BLF)
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "R_BHS_BHF", false);    // K22.

    } // Cage iterator
    return testPassed;
}

bool HCVI_RelayTests::TestPerChanRelays1(const utl_IPinML &iPins)
{
    bool testPassed(true);
    std::stringstream dLogMsg;

    // Iterate over cages
    PinGroupFilter filtGrpBy1(iPins, 1); // Grap every channel
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
    for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr != cagePinGrpBy1Map.end(); cageItr++)
    {
        utl_IPinML iPinsPerCage = ((*cageItr).second); // This contains all the selected pins for this cage
        int thctlSlotNum = FIRST_THCTL_SLOT;
        int const cageNum((*cageItr).first);
        if (cageNum == 1)
            thctlSlotNum = SECOND_THCTL_SLOT;

        g_pmu->init(thctlSlotNum); // Initialize
        if (!g_pmu->is_pmu_calibrated(thctlSlotNum))
            std::cout << "WARNING: THCTL PMU is not calibrated! results may be inaccurate" << std::endl;

        // Close all switches of PathConnect and MeasureConnection
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MHF_BHF_N", true); // K5. THCTL MeasureConnection(MHF_BHF, MLF_GND)
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MLF_GND_N", true); // K8
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "IHF_BHF", true);     // K17. THCTL PathConnect(IHF_BHF, BHF_BLF)

        // Iterate over slots
        PinGroupFilter filtPinsPerSlot(iPinsPerCage, 1); // Get per slot PinML
        SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());
        for (SlotIPinMLMap::iterator slotItr = slotPinsGrpBySlotMap.begin(); slotItr != slotPinsGrpBySlotMap.end(); ++slotItr)
        {
            utl_IPinML iPinsPerSlot = ((*slotItr).second); // this contains all the pins for this slot
            //PinML pinsPerSlot = UTL_GetPinMLFromPgid(iPinsPerSlot.GetPgid());
            // Close switches RLY_GND and BLF_SLF.
            CalConnect::connectBoardGndCalRelay(iPinsPerSlot);
            CalConnect::connectBoardCalBusToBackplane(iPinsPerSlot, CalConnect::CAL_HF);
            HCVI_DcvUtil::connectBoardCalResistorHs(iPinsPerSlot, chanRlyInfoVec1[0].rLoadRlyVal);
            int pinIdx = 0;
            for (utl_IPinMLIter pinItr = iPinsPerSlot.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel();
                PinML testPin = UTL_GetPinMFromPgid((*pinItr).GetPgid());
                utl_IPinML testiPin(UTL_GetInternalPinML(testPin));
                g_pmu->force( // Program THCTL, but it is still Gated Off
                    /*slot*/ thctlSlotNum,
                    /*channel*/ 1,
                    /*voltage*/ chanRlyInfoVec1[0].expOpMeasV,
                    /*vrange*/ HCVI_DcvUtil::r10V,
                    /*current*/ chanRlyInfoVec1[0].iForce,
                    /*irange*/ chanRlyInfoVec1[0].iRange,
                    /*ForceMode*/ DcvPmu::ForceCurrent);
                
                CalConnect::connectChanHsLsRelays(testiPin, CalConnect::HS_CAL);
                // Iterate over all 6 HF_CAL relays and clode one at a time
                for (int i(0); i < 6; ++i)
                {
                    HCVI_DcvUtil::connectHfCalRelays(testiPin, (1 << i));
                    int testId = chanRlyInfoVec1[0].testId + (i * 10);
                    dLogMsg.str("");
                    dLogMsg << "Close Loop : " << chanRlyInfoVec1[0].testName << " Switch " << i + 1 << std::endl;
                    DlogThctlFIMV(/*rlyStatus*/ true, slot, chan, chanRlyInfoVec1[0], dLogMsg.str().c_str(), testId);
                    HCVI_DcvUtil::disconnectHfCalRelays(testiPin, 0x3F); // 0x3F = 00111111b, open all 6 HF_CAL relays
                }

                // Test all HF_CAL relays open
                int testId = chanRlyInfoVec1[0].testId + 100;
                dLogMsg.str("");
                dLogMsg << "Open HF_CAL" << std::endl;
                DlogThctlFIMV(/*rlyStatus*/ false, slot, chan, chanRlyInfoVec1[0], dLogMsg.str().c_str(), testId);

                // Close all 6 HF_CAL relays and open HS_CAL
                HCVI_DcvUtil::connectHfCalRelays(testiPin, 0x3F); // 0x3F = 00111111b
                CalConnect::disconnectChanHsLsRelays(testiPin, CalConnect::HS_CAL);
                testId = chanRlyInfoVec1[0].testId + 200;
                dLogMsg.str("");
                dLogMsg << "Open HS_CAL" << std::endl;
                DlogThctlFIMV(/*rlyStatus*/ false, slot, chan, chanRlyInfoVec1[0], dLogMsg.str().c_str(), testId);

                // Close HS_CAL and close LOCAL_HS
                CalConnect::connectChanHsLsRelays(testiPin, CalConnect::HS_CAL);
                CalConnect::connectChanHsLsRelays(testiPin, CalConnect::LOCAL_HS);
                testId = chanRlyInfoVec1[1].testId;
                dLogMsg.str("");
                dLogMsg << "Close LOCAL_HS" << std::endl;
                DlogThctlFIMV(/*rlyStatus*/ true, slot, chan, chanRlyInfoVec1[1], dLogMsg.str().c_str(), testId);

                // Disconnect all relays for this channel
                CalConnect::disconnectChanHsLsRelays(testiPin, CalConnect::LOCAL_HS);
                CalConnect::disconnectChanHsLsRelays(testiPin, CalConnect::HS_CAL);
                HCVI_DcvUtil::disconnectHfCalRelays(testiPin, 0x3F); // 0x3F = 00111111b
            }

            // Disconnect slot relays
            HCVI_DcvUtil::disconnectBoardCalResistorHs(iPinsPerSlot, chanRlyInfoVec1[0].rLoadRlyVal);
            CalConnect::disconnectBoardCalBusToBackplane(iPinsPerSlot, CalConnect::CAL_HF);
        } // Slot iterator 

        // Disconnect cage relays
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MHF_BHF_N", false); // K5. THCTL MeasureConnection(MHF_BHF, MLF_GND)
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MLF_GND_N", false); // K8
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "IHF_BHF", false);     // K17. THCTL PathConnect(IHF_BHF, BHF_BLF)
    } // Cage iterator
    return testPassed;
}

bool HCVI_RelayTests::TestPerChanRelays2(const utl_IPinML &iPins)
{
    bool testPassed(true);
    std::stringstream dLogMsg;

    // Iterate over cages
    PinGroupFilter filtGrpBy1(iPins, 1); // Grap every channel
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
    for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr != cagePinGrpBy1Map.end(); cageItr++)
    {
        utl_IPinML iPinsPerCage = ((*cageItr).second); // This contains all the selected pins for this cage
        int thctlSlotNum = FIRST_THCTL_SLOT;
        int const cageNum((*cageItr).first);
        if (cageNum == 1)
            thctlSlotNum = SECOND_THCTL_SLOT;

        g_pmu->init(thctlSlotNum); // Initialize
        if (!g_pmu->is_pmu_calibrated(thctlSlotNum))
            std::cout << "WARNING: THCTL PMU is not calibrated! results may be inaccurate" << std::endl;

        // Close all switches of PathConnect and MeasureConnection
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MHF_BHF_N", true); // K5. THCTL MeasureConnection(MHF_BHF, MLF_GND)
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MLF_GND_N", true); // K8
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "IHF_BHF", true);     // K17. THCTL PathConnect(IHF_BHF, BHF_BLF)

        // Iterate over slots
        PinGroupFilter filtPinsPerSlot(iPinsPerCage, 1); // Get per slot PinML
        SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());
        for (SlotIPinMLMap::iterator slotItr = slotPinsGrpBySlotMap.begin(); slotItr != slotPinsGrpBySlotMap.end(); ++slotItr)
        {
            utl_IPinML iPinsPerSlot = ((*slotItr).second); // this contains all the pins for this slot
            //PinML pinsPerSlot = UTL_GetPinMLFromPgid(iPinsPerSlot.GetPgid());
            // Close switches RLY_GND and BLF_SLF.
            CalConnect::connectBoardGndCalRelay(iPinsPerSlot);
            CalConnect::connectBoardCalBusToBackplane(iPinsPerSlot, CalConnect::CAL_HF);
            HCVI_DcvUtil::connectBoardCalResistorLs(iPinsPerSlot, chanRlyInfoVec2[0].rLoadRlyVal);
            int pinIdx = 0;
            for (utl_IPinMLIter pinItr = iPinsPerSlot.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel();
                PinML testPin = UTL_GetPinMFromPgid((*pinItr).GetPgid());
                utl_IPinML testiPin(UTL_GetInternalPinML(testPin));
                g_pmu->force( // Program THCTL, but it is still Gated Off
                    /*slot*/ thctlSlotNum,
                    /*channel*/ 1,
                    /*voltage*/ chanRlyInfoVec2[0].expOpMeasV,
                    /*vrange*/ HCVI_DcvUtil::r10V,
                    /*current*/ chanRlyInfoVec2[0].iForce,
                    /*irange*/ chanRlyInfoVec2[0].iRange,
                    /*ForceMode*/ DcvPmu::ForceCurrent);
                
                CalConnect::connectChanHsLsRelays(testiPin, CalConnect::LS_CAL | CalConnect::GND_COMM | CalConnect::HS_LS | CalConnect::LOCAL_HS);
                CalConnect::connectChanHfLfRelays(testiPin , CalConnect::HF_CAL);

                // Test all HF_CAL relays open
                int testId = chanRlyInfoVec2[0].testId;
                dLogMsg.str("");
                dLogMsg << "Close Loop : " << chanRlyInfoVec2[0].testName << std::endl;
                DlogThctlFIMV(/*rlyStatus*/ true, slot, chan, chanRlyInfoVec2[0], dLogMsg.str().c_str(), testId);

                // Close all 6 HF_CAL relays and open HS_CAL
                CalConnect::disconnectChanHsLsRelays(testiPin, CalConnect::LS_CAL);
                testId = chanRlyInfoVec2[0].testId + 100;
                dLogMsg.str("");
                dLogMsg << "Open LS_CAL" << std::endl;
                DlogThctlFIMV(/*rlyStatus*/ false, slot, chan, chanRlyInfoVec2[0], dLogMsg.str().c_str(), testId);

                // Close LS_CAL and open HS_LS
                CalConnect::connectChanHsLsRelays(testiPin, CalConnect::LS_CAL);
                CalConnect::disconnectChanHsLsRelays(testiPin, CalConnect::HS_LS);
                testId = chanRlyInfoVec2[0].testId + 200;
                dLogMsg.str("");
                dLogMsg << "Open HS_LS" << std::endl;
                DlogThctlFIMV(/*rlyStatus*/ false, slot, chan, chanRlyInfoVec2[0], dLogMsg.str().c_str(), testId);

                // Disconnect all relays for this channel
                CalConnect::disconnectChanHfLfRelays(testiPin, CalConnect::HF_CAL);
                CalConnect::disconnectChanHsLsRelays(testiPin, CalConnect::LOCAL_HS | CalConnect::HS_LS | CalConnect::LS_CAL | CalConnect::GND_COMM);
            }

            // Disconnect slot relays
            HCVI_DcvUtil::disconnectBoardCalResistorLs(iPinsPerSlot, chanRlyInfoVec2[0].rLoadRlyVal);
            CalConnect::disconnectBoardCalBusToBackplane(iPinsPerSlot, CalConnect::CAL_HF);
        } // Slot iterator 

        // Disconnect cage relays
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MHF_BHF_N", false); // K5. THCTL MeasureConnection(MHF_BHF, MLF_GND)
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MLF_GND_N", false); // K8
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "IHF_BHF", false);     // K17. THCTL PathConnect(IHF_BHF, BHF_BLF)
    } // Cage iterator
    return testPassed;
}

bool HCVI_RelayTests::TestPerChanRelays3(const utl_IPinML &iPins)
{
    bool testPassed(true);
    std::stringstream dLogMsg;

    // Iterate over cages
    PinGroupFilter filtGrpBy1(iPins, 1); // Grap every channel
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
    for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr != cagePinGrpBy1Map.end(); cageItr++)
    {
        utl_IPinML iPinsPerCage = ((*cageItr).second); // This contains all the selected pins for this cage
        int thctlSlotNum = FIRST_THCTL_SLOT;
        int const cageNum((*cageItr).first);
        if (cageNum == 1)
            thctlSlotNum = SECOND_THCTL_SLOT;

        g_pmu->init(thctlSlotNum); // Initialize
        if (!g_pmu->is_pmu_calibrated(thctlSlotNum))
            std::cout << "WARNING: THCTL PMU is not calibrated! results may be inaccurate" << std::endl;

        // Close all switches of PathConnect and MeasureConnection
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MHF_BHF_N", true); // K5. THCTL MeasureConnection(MHF_BHF, MLF_GND)
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MLF_GND_N", true); // K8
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "IHF_BHF", true);     // K17. THCTL PathConnect(IHF_BHF, BHF_BLF)

        // Iterate over slots
        PinGroupFilter filtPinsPerSlot(iPinsPerCage, 1); // Get per slot PinML
        SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());
        for (SlotIPinMLMap::iterator slotItr = slotPinsGrpBySlotMap.begin(); slotItr != slotPinsGrpBySlotMap.end(); ++slotItr)
        {
            utl_IPinML iPinsPerSlot = ((*slotItr).second); // this contains all the pins for this slot
            // PinML pinsPerSlot = UTL_GetPinMLFromPgid(iPinsPerSlot.GetPgid());
            //  Close switches RLY_GND and BLF_SLF.
            CalConnect::connectBoardGndCalRelay(iPinsPerSlot);
            CalConnect::connectBoardCalBusToBackplane(iPinsPerSlot, CalConnect::CAL_HF);
            int pinIdx = 0;
            for (utl_IPinMLIter pinItr = iPinsPerSlot.Begin(); !pinItr.End(); ++pinItr, ++pinIdx)
            {
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel();
                PinML testPin = UTL_GetPinMFromPgid((*pinItr).GetPgid());
                utl_IPinML testiPin(UTL_GetInternalPinML(testPin));
                g_pmu->force( // Program THCTL, but it is still Gated Off
                    /*slot*/ thctlSlotNum,
                    /*channel*/ 1,
                    /*voltage*/ chanRlyInfoVec3[0].expOpMeasV,
                    /*vrange*/ HCVI_DcvUtil::r10V,
                    /*current*/ chanRlyInfoVec3[0].iForce,
                    /*irange*/ chanRlyInfoVec3[0].iRange,
                    /*ForceMode*/ DcvPmu::ForceCurrent);

                CalConnect::connectChanHsLsRelays(testiPin, CalConnect::LOCAL_LS | CalConnect::LOCAL_HS | CalConnect::HS_LS);
                CalConnect::connectChanHfLfRelays(testiPin, CalConnect::HF_CAL);

                // Iterate over all 6 LF_CAL relays and close one at a time
                for (int i(0); i < 6; ++i)
                {
                    HCVI_DcvUtil::connectLfCalRelays(testiPin, (1 << i));
                    int testId = chanRlyInfoVec3[0].testId + (i * 10);
                    dLogMsg.str("");
                    dLogMsg << "Close Loop : " << chanRlyInfoVec3[0].testName << " Switch " << i + 1 << std::endl;
                    DlogThctlFIMV(/*rlyStatus*/ true, slot, chan, chanRlyInfoVec3[0], dLogMsg.str().c_str(), testId);
                    HCVI_DcvUtil::disconnectLfCalRelays(testiPin, 0x3F); // 0x3F = 00111111b, open all 6 LF_CAL relays
                }

                // Test all LF_CAL relays open
                int testId = chanRlyInfoVec3[0].testId + 100;
                dLogMsg.str("");
                dLogMsg << "Open LF_CAL" << std::endl;
                DlogThctlFIMV(/*rlyStatus*/ false, slot, chan, chanRlyInfoVec3[0], dLogMsg.str().c_str(), testId);

                // Close all 6 LF_CAL relays and open LOCAL_LS
                HCVI_DcvUtil::connectLfCalRelays(testiPin, 0x3F); // 0x3F = 00111111b
                CalConnect::disconnectChanHsLsRelays(testiPin, CalConnect::LOCAL_LS);
                testId = chanRlyInfoVec1[0].testId + 200;
                dLogMsg.str("");
                dLogMsg << "Open LOCAL_LS" << std::endl;
                // TODO: This might not be open condition, but lower resistance
                DlogThctlFIMV(/*rlyStatus*/ false, slot, chan, chanRlyInfoVec1[0], dLogMsg.str().c_str(), testId);

                // Disconnect all relays for this channel
                CalConnect::disconnectChanHfLfRelays(testiPin, CalConnect::HF_CAL | CalConnect::LF_CAL);
                CalConnect::disconnectChanHsLsRelays(testiPin, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS | CalConnect::HS_LS);
            }

            // Disconnect slot relays
            CalConnect::disconnectBoardCalBusToBackplane(iPinsPerSlot, CalConnect::CAL_HF);
        } // Slot iterator

        // Disconnect cage relays
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MHF_BHF_N", false); // K5. THCTL MeasureConnection(MHF_BHF, MLF_GND)
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MLF_GND_N", false); // K8
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "IHF_BHF", false);     // K17. THCTL PathConnect(IHF_BHF, BHF_BLF)
    } // Cage iterator
    return testPassed;
}

bool HCVI_RelayTests::TestPerChanRelaysHfCal(const utl_IPinML &iPins)
{
    bool testPassed(true);
    std::stringstream dLogMsg;

    // Iterate over cages
    PinGroupFilter filtGrpBy1(iPins, 1); // Grap every channel
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
    for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr != cagePinGrpBy1Map.end(); cageItr++)
    {
        utl_IPinML iPinsPerCage = ((*cageItr).second); // This contains all the selected pins for this cage
        int thctlSlotNum = FIRST_THCTL_SLOT;
        int const cageNum((*cageItr).first);
        if (cageNum == 1)
            thctlSlotNum = SECOND_THCTL_SLOT;

        g_pmu->init(thctlSlotNum); // Initialize
        if (!g_pmu->is_pmu_calibrated(thctlSlotNum))
            std::cout << "WARNING: THCTL PMU is not calibrated! results may be inaccurate" << std::endl;

        // Close all switches of PathConnect and MeasureConnection
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MHF_BHF_N", true); // K5. THCTL MeasureConnection(MHF_BHF, MLF_GND)
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MLF_GND_N", true); // K8
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "IHF_BHF", true);     // K17. THCTL PathConnect(IHF_BHF, BHF_BLF)
        connectThctlResistor(thctlSlotNum, true); // connect THCTL Ref Resistor to GND

        // Iterate over slots
        PinGroupFilter filtPinsPerSlot(iPinsPerCage, 1); // Get per slot PinML
        SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());
        for (SlotIPinMLMap::iterator slotItr = slotPinsGrpBySlotMap.begin(); slotItr != slotPinsGrpBySlotMap.end(); ++slotItr)
        {
            utl_IPinML iPinsPerSlot = ((*slotItr).second); // this contains all the pins for this slot
            // PinML pinsPerSlot = UTL_GetPinMLFromPgid(iPinsPerSlot.GetPgid());
            //  Close switches RLY_GND and BLF_SLF.
            CalConnect::connectBoardGndCalRelay(iPinsPerSlot);
            CalConnect::connectBoardCalBusToBackplane(iPinsPerSlot, CalConnect::CAL_HF);
            connectThctlResistor(thctlSlotNum, false);
            int pinIdx = 0;
            for (utl_IPinMLIter pinItr = iPinsPerSlot.Begin(); !pinItr.End(); ++pinItr, ++pinIdx)
            {
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel();
                PinML testPin = UTL_GetPinMFromPgid((*pinItr).GetPgid());
                utl_IPinML testiPin(UTL_GetInternalPinML(testPin));
                g_pmu->force( // Program THCTL, but it is still Gated Off
                    /*slot*/ thctlSlotNum,
                    /*channel*/ 1,
                    /*voltage*/ chanRlyInfoVecHfCal[0].expOpMeasV,
                    /*vrange*/ HCVI_DcvUtil::r10V,
                    /*current*/ chanRlyInfoVecHfCal[0].iForce,
                    /*irange*/ chanRlyInfoVecHfCal[0].iRange,
                    /*ForceMode*/ DcvPmu::ForceCurrent);

                // Iterate over all 6 LF_CAL relays and close one at a time
                for (int i(0); i < 6; ++i)
                {
                    HCVI_DcvUtil::connectHfCalRelays(testiPin, (1 << i));
                    int testId = chanRlyInfoVecHfCal[0].testId + (i * 10);
                    dLogMsg.str("");
                    dLogMsg << "Close Loop : " << chanRlyInfoVecHfCal[0].testName << " Switch " << i + 1 << std::endl;
                    DlogThctlFIMV(/*rlyStatus*/ true, slot, chan, chanRlyInfoVecHfCal[0], dLogMsg.str().c_str(), testId);
                    HCVI_DcvUtil::disconnectHfCalRelays(testiPin, 0x3F); // 0x3F = 00111111b, open all 6 HF_CAL relays
                }

                // Test all HF_CAL relays open
                int testId = chanRlyInfoVecHfCal[0].testId + 100;
                dLogMsg.str("");
                dLogMsg << "Open HF_CAL" << std::endl;
                DlogThctlFIMV(/*rlyStatus*/ false, slot, chan, chanRlyInfoVecHfCal[0], dLogMsg.str().c_str(), testId);

                // Disconnect all relays for this channel
                CalConnect::disconnectChanHfLfRelays(testiPin, CalConnect::HF_CAL);
            }

            // Disconnect slot relays
            connectThctlResistor(thctlSlotNum, true);
            CalConnect::disconnectBoardCalBusToBackplane(iPinsPerSlot, CalConnect::CAL_HF);
        } // Slot iterator

        // Disconnect cage relays
        connectThctlResistor(thctlSlotNum, false); // disconnect THCTL Ref Resistor from GND
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MHF_BHF_N", false); // K5. THCTL MeasureConnection(MHF_BHF, MLF_GND)
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MLF_GND_N", false); // K8
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "IHF_BHF", false);     // K17. THCTL PathConnect(IHF_BHF, BHF_BLF)
    } // Cage iterator
    return testPassed;
}

bool HCVI_RelayTests::TestKelvinRly(const utl_IPinML &iPins)
{
    bool testPassed(true);
    int testId(90000);
    std::stringstream dLogMsg;
    int verbose(0);

    DiagSupportLib::GetCharParameter("Verbose", verbose);

    // Iterate over cages
    PinGroupFilter filtGrpBy1(iPins, 1); // Grap every channel
    CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
    for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr != cagePinGrpBy1Map.end(); cageItr++)
    {
        utl_IPinML iPinsPerCage = ((*cageItr).second); // This contains all the selected pins for this cage
        PinML pinsPerCage = UTL_GetPinMLFromPgid(iPinsPerCage.GetPgid());

        int thctlSlotNum = FIRST_THCTL_SLOT;
        int const cageNum((*cageItr).first);
        if (cageNum == 1)
            thctlSlotNum = SECOND_THCTL_SLOT;

        g_pmu->init(thctlSlotNum); // Initialize
        if (!g_pmu->is_pmu_calibrated(thctlSlotNum))
            std::cout << "WARNING: THCTL PMU is not calibrated! results may be inaccurate" << std::endl;

        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MHF_BHF_N", true); // K5. MeasureConnection(MHF_BHF, MLF_GND)
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MLF_GND_N", true); // K8

        VI.Force(pinsPerCage, VI_FORCE_V, 0.0, HCVI_DcvUtil::r2p5V, HCVI_DcvUtil::r5mA, HCVI_DcvUtil::r5mA, -HCVI_DcvUtil::r5mA, UTL_VOID);
        VI.SetMeasureSamples(pinsPerCage, 2048);

        // Iterate over slots
        PinGroupFilter filtPinsPerSlot(iPinsPerCage, 1);
        SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());
        for (SlotIPinMLMap::iterator slotItr = slotPinsGrpBySlotMap.begin(); slotItr != slotPinsGrpBySlotMap.end(); ++slotItr)
        {
            utl_IPinML iPinsPerSlot = ((*slotItr).second); // this contains all the pins for this slot
            PinML pinsPerSlot = UTL_GetPinMLFromPgid(iPinsPerSlot.GetPgid());

            CalConnect::connectBoardGndCalRelay(iPinsPerSlot);
            CalConnect::connectBoardCalBusToBackplane(iPinsPerSlot, CalConnect::CAL_HF);
            CalConnect::disconnectChanHsLsRelays(iPinsPerSlot, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS);
            CalConnect::connectBoardCalResistor(iPinsPerSlot, 100e3); // Connect 100k resistor to calbus

            for (utl_IPinMLIter iPinsChanIter = iPinsPerSlot.Begin(); !iPinsChanIter.End(); ++iPinsChanIter)
            {
                int slot = (*iPinsChanIter).GetBoardSlot();
                int chan = (*iPinsChanIter).GetBoardChannel();

                PinML pinSeg = UTL_GetPinMLFromPgid((*iPinsChanIter).GetPgid());
                utl_IPinML iPinSeg = UTL_GetInternalPinML(pinSeg);

                // Set IClamps and IRange to 5uA to avoid triggering hot-switches on the connect to calbus
                VI.SetClampsI(pinSeg, HCVI_DcvUtil::r5uA, -HCVI_DcvUtil::r5uA);
                VI.SetMeasureIRange(pinSeg, HCVI_DcvUtil::r5uA);

                //VI100_DcvUtil::ConnectChannelSwitches(iPinSeg, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
                CalConnect::connectChanHsLsRelays(iPinSeg, CalConnect::HS_CAL | CalConnect::LS_CAL);
                CalConnect::connectChanHfLfRelays(iPinSeg, CalConnect::HF_CAL);

                FloatM1D measureV1(pinSeg.GetNumPins());
                FloatM1D measureV2(pinSeg.GetNumPins());
                FloatM1D measureI1(pinSeg.GetNumPins());
                FloatM1D measureI2(pinSeg.GetNumPins());
                FloatM simM = (float)0.0;
                double measV1Thctl(0.0);
                double measV2Thctl(0.0);
                double expVal(0.0);
                double loLim(0.0);
                double hiLim(0.0);
                double forceV(0.925);

                VI.SetMeasureVRange(pinSeg, HCVI_DcvUtil::r2p5V);
                VI.SetMeasureIRange(pinSeg, HCVI_DcvUtil::r50uA);
                VI.SetClampsI(pinSeg, HCVI_DcvUtil::r50uA, -HCVI_DcvUtil::r50uA);
                VI.SetBandwidth(pinSeg, HCVI_DcvUtil::BW5k);
                VI.ForceV(pinSeg, forceV);
                VI.Gate(pinSeg, VI_GATE_ON);
                Cosmos::MicroSecDelay::wait(3000); // 3ms delay

                VI.MeasureVAverage(pinSeg, measureV1, simM);
                VI.MeasureIAverage(pinSeg, measureI1, simM);
                g_pmu->measure(slot, 1, &measV1Thctl);

                if (verbose)
                {
                    dLogMsg.str("");
                    dLogMsg << "ADC MI / Close 1M Resistance";
                    expVal = 1e-6;
                    loLim = expVal - expVal * 0.1;
                    hiLim = expVal + expVal * 0.1;
                    testId = testId + 1;
                    if (HCVI_DcvUtil::isSim())
                        measureI1[SITE_1][0] = expVal;
                    testPassed &= GenericDlog::DLog(
                        /* testID   */ testId,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ measureI1[SITE_1][0],
                        /* expected */ expVal,
                        /* loLim    */ loLim,
                        /* hiLim    */ hiLim,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_AMP,
                        /* comment  */ dLogMsg.str().c_str());

                    dLogMsg.str("");
                    dLogMsg << "ADC MV / Close 1M Resistance";
                    expVal = forceV;
                    loLim = expVal - expVal * 0.02;
                    hiLim = expVal + expVal * 0.02;
                    testId = testId + 2;
                    if (HCVI_DcvUtil::isSim())
                        measureV1[SITE_1][0] = expVal;
                    testPassed &= GenericDlog::DLog(
                        /* testID   */ testId,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ measureV1[SITE_1][0],
                        /* expected */ expVal,
                        /* loLim    */ loLim,
                        /* hiLim    */ hiLim,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_VOLT,
                        /* comment  */ dLogMsg.str().c_str());

                    dLogMsg.str("");
                    dLogMsg << "THCTL MV / Close 1M Resistance";
                    expVal = forceV;
                    loLim = expVal - expVal * 0.02;
                    hiLim = expVal + expVal * 0.02;
                    testId = testId + 3;
                    if (HCVI_DcvUtil::isSim())
                        measV1Thctl = expVal;
                    testPassed &= GenericDlog::DLog(
                        /* testID   */ testId,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ measV1Thctl,
                        /* expected */ expVal,
                        /* loLim    */ loLim,
                        /* hiLim    */ hiLim,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_VOLT,
                        /* comment  */ dLogMsg.str().c_str());
                }

                VI.Gate(pinSeg, VI_GATE_OFF_LOZ);
                Cosmos::MicroSecDelay::wait(3000); // 3ms delay
                CalConnect::connectChanHsLsRelays(iPinSeg, CalConnect::HS_LS);
                VI.Gate(pinSeg, VI_GATE_ON);
                Cosmos::MicroSecDelay::wait(3000); // 3ms delay

                VI.MeasureVAverage(pinSeg, measureV2, simM);
                VI.MeasureIAverage(pinSeg, measureI2, simM);
                g_pmu->measure(slot, 1, &measV2Thctl);

                if (verbose)
                {
                    dLogMsg.str("");
                    dLogMsg << "ADC MI / Close 1M Resistance and HS_LS";
                    expVal = 50e-6;
                    loLim = expVal - expVal * 0.1;
                    hiLim = expVal + expVal * 0.1;
                    testId = testId + 4;
                    if (HCVI_DcvUtil::isSim())
                        measureI2[SITE_1][0] = expVal;
                    testPassed &= GenericDlog::DLog(
                        /* testID   */ testId,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ measureI2[SITE_1][0],
                        /* expected */ expVal,
                        /* loLim    */ loLim,
                        /* hiLim    */ hiLim,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_AMP,
                        /* comment  */ dLogMsg.str().c_str());

                    dLogMsg.str("");
                    dLogMsg << "ADC MV / Close 1M Resistance and HS_LS";
                    expVal = forceV;
                    loLim = expVal - expVal * 0.02;
                    hiLim = expVal + expVal * 0.02;
                    testId = testId + 5;
                    if (HCVI_DcvUtil::isSim())
                        measureV2[SITE_1][0] = expVal;
                    testPassed &= GenericDlog::DLog(
                        /* testID   */ testId,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ measureV2[SITE_1][0],
                        /* expected */ expVal,
                        /* loLim    */ loLim,
                        /* hiLim    */ hiLim,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_VOLT,
                        /* comment  */ dLogMsg.str().c_str());

                    dLogMsg.str("");
                    dLogMsg << "THCTL MV / Close 1M Resistance and HS_LS";
                    expVal = forceV;
                    loLim = expVal - expVal * 0.02;
                    hiLim = expVal + expVal * 0.02;
                    testId = testId + 6;
                    if (HCVI_DcvUtil::isSim())
                        measV2Thctl = expVal;
                    testPassed &= GenericDlog::DLog(
                        /* testID   */ testId,
                        /* slot     */ slot,
                        /* chan     */ chan,
                        /* value    */ measV2Thctl,
                        /* expected */ expVal,
                        /* loLim    */ loLim,
                        /* hiLim    */ hiLim,
                        /* scaling  */ DCV::DLOG_SCALE_AUTO,
                        /* units    */ DCV::DLOG_UNIT_VOLT,
                        /* comment  */ dLogMsg.str().c_str());
                }

                double resSW = ((measV1Thctl - measV2Thctl) - (measureV1[SITE_1][0] - measureV2[SITE_1][0])) / (measureI1[SITE_1][0] - measureI2[SITE_1][0]);
                dLogMsg.str("");
                dLogMsg << "Switch Resistance";
                expVal = 120;
                loLim = expVal - expVal * 0.50;
                hiLim = expVal + expVal * 0.50;
                if (HCVI_DcvUtil::isSim())
                    resSW = expVal;
                testPassed &= GenericDlog::DLog(
                    /* testID   */ testId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ resSW,
                    /* expected */ expVal,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_OHM,
                    /* comment  */ dLogMsg.str().c_str());

                double res20K = (((1e6 * resSW) - (measV1Thctl / measureI2[SITE_1][0]) * (1e6 + resSW)) / (measV2Thctl / measureI2[SITE_1][0] - 1e6) - resSW / 4);
                dLogMsg.str("");
                dLogMsg << "HS_LS 20K Resistance";
                expVal = 20e3;
                loLim = expVal - expVal * 0.03;
                hiLim = expVal + expVal * 0.03;
                testId += 100;
                if (HCVI_DcvUtil::isSim())
                    res20K = expVal;
                testPassed &= GenericDlog::DLog(
                    /* testID   */ testId,
                    /* slot     */ slot,
                    /* chan     */ chan,
                    /* value    */ res20K,
                    /* expected */ expVal,
                    /* loLim    */ loLim,
                    /* hiLim    */ hiLim,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_OHM,
                    /* comment  */ dLogMsg.str().c_str());

                VI.ForceV(pinSeg, 0.0);
                VI.Gate(pinSeg, VI_GATE_OFF_LOZ);
                CalConnect::disconnectChanHsLsRelays(iPinSeg, CalConnect::HS_CAL | CalConnect::LS_CAL | CalConnect::HS_LS);
                CalConnect::disconnectChanHfLfRelays(iPinSeg, CalConnect::HF_CAL);
            }
            CalConnect::disconnectBoardCalResistor(iPinsPerSlot, 100e3); // Connect 100k resistor to calbus
            CalConnect::disconnectBoardCalBusToBackplane(iPinsPerSlot, CalConnect::CAL_HF);
        }
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MHF_BHF_N", false); // K5. MeasureConnection(MHF_BHF, MLF_GND)
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MLF_GND_N", false); // K8
    }
    return testPassed;
}
