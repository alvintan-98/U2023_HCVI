
/*************************************************************************\
 * (c) Copyright 2021-2024, Cohu, Inc.                                     *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_InternalSwitchChk.cpp
//
// Purpose: This test checks the switches and relays on each channels a subset of Cal Bus switches
//
// History:
//          06/30/2021  -Wayne Wang  -Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////
//The internal switch checks the spreadsheet file and Visio file paths as follows.
//https://cohuinc.sharepoint.com/:x:/r/sites/ProjNG-VI/Shared%20Documents/General/Phase%204%20-%20Design-Verify/DCV/ConceptDrafts/Interconnect%20Chk/InterconnectChk.xlsx?d=waa64f162d5fb48c0a8f5a5f6e8cd045a&csf=1&web=1&e=UyOkHu
//https://cohuinc.sharepoint.com/:u:/r/sites/ProjNG-VI/Shared%20Documents/General/Phase%204%20-%20Design-Verify/DCV/ConceptDrafts/Interconnect%20Chk/InternalSwitchChk_new.vsd?d=w7cd5b51309a04764b6354a3c998c5b5e&csf=1&web=1&e=dcXY5W

//#include <math.h>
#include "VI100_InternalSwitchChk.h"
#include "VI100_Check_TestID_Registry.h"
#include "../common/VI100_DiagUtil.h"
#include "dev/PinGroupFilter.h"
#include "DcvPmu.h"
#include "UDSDiagSupport.h"                          // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "DCVBase.h"
#include "support_lib/vi100/config/vi100ConfigSupport.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/manager/InstrumentTable.h"
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"             // VI100 registers

using namespace LTXC;
using namespace Core;
using namespace DCVAPI;
using namespace DCV;
using namespace LTXC::PHX_VI100::SEG1::VIC;
using namespace LTXC::PHX_VI100;
using namespace LTXC::VI100_SUP_LIB;

namespace {
    std::vector<VI100_InternalSwitchChk::rlyTestInfo> slotRlyInfoVec = {
        // RloadIdx            testId   Irange    Iforce ExpClMeasV ExpOpMeasV HiLimClMeasV LoLimClMeasV HiLimOpMeasV LoLimOpMeasV RloadRlyVal
        {"BLF_SLF, HF_LF_CAL", 10000,   1.0e-3,   1.0e-3,      0.0,       5.5,     20.3e-3,       -0.02,         6.5,         4.5,          0.5},
        {"BLS_SLS, HS_LS_CAL", 20000,   250e-6,   250e-6,      2.5,       5.5,       2.625,       2.375,         6.5,         4.5,          0.5},
        {"BLS_SLS, HS_LS_CAL", 20000,   1.0e-3,   1.0e-3,     0.16,       5.5,        0.32,         0.0,         6.5,         4.5,          0.5}
    };
    std::vector<VI100_InternalSwitchChk::rlyTestInfo> hfCalRlyInfoVec = {
        // RloadIdx            testId   Irange    Iforce ExpClMeasV ExpOpMeasV HiLimClMeasV LoLimClMeasV HiLimOpMeasV LoLimOpMeasV RloadRlyVal
        {    "HF_CAL_GANGING", 30000, 100.0e-3, 100.0e-3,     0.05,       5.5,         0.210,        0.03,         6.5,         4.5,        0.5},
        {      "HF_CAL_500MA", 40000, 100.0e-3, 100.0e-3,      0.1,       5.5,        0.2625,        0.08,         6.5,         4.5,        1.0},
        {       "HF_CAL_50MA", 50000, 100.0e-3, 100.0e-3,      1.0,       5.5,         1.208,        0.98,         6.5,         4.5,       10.0},
        {        "HF_CAL_5MA", 60000,   2.0e-3,   2.0e-3,      0.2,       5.5,        0.2132,        0.18,         6.5,         4.5,      100.0},
        {      "HF_CAL_500UA", 70000,   2.0e-3,   2.0e-3,      2.0,       5.5,         2.103,        1.98,         6.5,         4.5,     1.0e+3},
        {       "HF_CAL_50UA", 80000,  30.0e-6,  30.0e-6,      0.3,       5.5,         0.315,        0.28,         6.5,         4.5,    10.0e+3},
        {        "HF_CAL_5UA", 90000,  30.0e-6,  30.0e-6,      3.0,       5.5,         3.150,        2.98,         6.5,         4.5,   100.0e+3},
        {      "HF_CAL_500NA",100000,   1.0e-6,   1.0e-6,      1.0,       5.5,          1.05,        0.98,         6.5,         4.5,     1.0e+6}
    };
    std::vector<VI100_InternalSwitchChk::rlyTestInfo> hsCalRlyInfoVec = {
        //            RloadIdx testId    Irange    Iforce ExpClMeasV ExpOpMeasV HiLimClMeasV LoLimClMeasV HiLimOpMeasV LoLimOpMeasV RloadRlyVal
        {    "HS_CAL_GANGING",110000,  10.0e-3,  10.0e-3,      1.865,       5.5,       2.33,        1.40,          6.5,        4.5,         0.5},
        {      "HS_CAL_500MA",120000,  10.0e-3,  10.0e-3,      1.870,       5.5,       2.34,        1.40,          6.5,        4.5,         1.0},
        {       "HS_CAL_50MA",130000,  10.0e-3,  10.0e-3,      1.960,       5.5,       2.45,        1.47,          6.5,        4.5,        10.0},
        {        "HS_CAL_5MA",140000,   2.0e-3,   2.0e-3,      0.572,       5.5,       0.72,        0.43,          6.5,        4.5,       100.0},
        {      "HS_CAL_500UA",150000,   2.0e-3,   2.0e-3,      2.372,       5.5,       2.97,        1.78,          6.5,        4.5,      1.0e+3},
        {       "HS_CAL_50UA",160000,  30.0e-6,  30.0e-6,      0.306,       5.5,       0.38,        0.23,          6.5,        4.5,     10.0e+3},
        {        "HS_CAL_5UA",170000,  30.0e-6,  30.0e-6,      3.006,       5.5,       3.76,        2.25,          6.5,        4.5,    100.0e+3},
        {      "HS_CAL_500NA",180000,   1.0e-6,   1.0e-6,      1.000,       5.5,       1.25,        0.75,          6.5,        4.5,      1.0e+6}
    };
    std::vector<VI100_InternalSwitchChk::rlyTestInfo> chanRlyInfoVec = {
        // RloadIdx                   testId    Irange    Iforce ExpClMeasV ExpOpMeasV HiLimClMeasV LoLimClMeasV HiLimOpMeasV LoLimOpMeasV  RloadRlyVal
        {"HF_CAL,HS_CAL"             ,190000,   4.0e-6,   4.0e-6,       4.0,       5.5,        4.20,        3.80,         6.5,         4.5,         0.5},
        {"HF_CAL,HS_CAL,HS_LCL"      ,200000,  40.0e-6,  40.0e-6,     1.542,       5.5,       1.619,       1.465,         6.5,         4.5,         0.5},
        {"HF_CAL,LS_CAL,HS_LCL,HS_LS",210000,  40.0e-6,  40.0e-6,      2.34,       5.5,        2.46,       2.226,         6.5,         4.5,        -1.0},
        {"HF_CAL,LS_CAL,HS_LCL,HS_LS",210000,  40.0e-6,  40.0e-6,     2.342,       5.5,        2.46,       2.226,         6.5,         4.5,        -1.0},
        {"HF_CAL,HS_LCL,HS_LS,LS_GND",220000,  40.0e-6,  40.0e-6,      3.88,       5.5,       4.074,       3.686,         6.5,         4.5,        -1.0},
        {"HS_CLS,HS_LCL,HF_CAL"      ,230000,  40.0e-6,  40.0e-6,     1.548,       5.5,       1.659,       1.442,         6.5,         4.5,         0.5},
        {"HS_CLS,HS_LCL,HF_CAL"      ,230000,  40.0e-6,  40.0e-6,     1.542,       5.5,       1.651,       1.435,         6.5,         4.5,         0.5},
        {"Rail Relay (U129)"         ,240000, 100.0e-6,  50.0e-6,    1.0115,       5.5,        1.06,        0.96,         6.5,         4.5,        -1.0},
        {"HF_CAL"                    ,250000, 100.0e-3, 100.0e-3,    0.1075,       5.5,       0.355,      -0.355,         6.5,         4.5,        -1.0},
        {"HS_CAL, HS_CLS, CLS (U54)" ,260000, 100.0e-3,   1.0e-3,      0.28,       5.5,         0.5,        -0.5,         6.5,         4.5,        -1.0},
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
} //namespace

// -----------------------------------------------------------------------

void VI100_InternalSwitchChk::DlogThctlFIMV(bool rlyStatus, int slot, int chan, rlyTestInfo dLogInfo, const char* comment, int testId)
{
    // 500uS delay added to avoid hot-switching in current too soon 
    Cosmos::MicroSecDelay::wait(500);    
    // SPR 192985 - Do min(1mA,FIVal) for open case    
    if(!rlyStatus)
    {
        if(dLogInfo.iForce>1.0e-3)
        {
          g_pmu->force( // Exceute g_pmu forceI in advance. Because same iForce value
              /*slot*/      slot,
              /*channel*/   1,
              /*voltage*/   dLogInfo.expOpMeasV,
              /*vrange*/    VI100_DcvUtil::r10V,
              /*current*/   1.0e-3,
              /*irange*/    1.0e-3,
              /*ForceMode*/ DcvPmu::ForceCurrent);
         } 
    }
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
    if (VI100_DcvUtil::isSim())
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
    if(testId == chanRlyInfoVec[8].testId || testId == chanRlyInfoVec[9].testId) {
        double forceI = (testId == chanRlyInfoVec[8].testId) ? chanRlyInfoVec[8].iForce : chanRlyInfoVec[9].iForce;
        double pathR(measVoltageVal/forceI);
        expVal /= forceI;
        loLimVal = expVal - expVal * 1;
        hiLimVal = expVal + expVal * 1;
        if(testId == chanRlyInfoVec[8].testId) {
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
    if(!rlyStatus)
    {
        if(dLogInfo.iForce>1.0e-3)
        {
          g_pmu->force( // Exceute g_pmu forceI in advance. Because same iForce value
              /*slot*/      slot,
              /*channel*/   1,
              /*voltage*/   dLogInfo.expOpMeasV,
              /*vrange*/    VI100_DcvUtil::r10V,
              /*current*/   dLogInfo.iForce,
              /*irange*/    dLogInfo.iRange,
              /*ForceMode*/ DcvPmu::ForceCurrent);
         } 
    }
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
// -----------------------------------------------------------------------

// Per slot resource (backplane switches and and LS_MUX switches):
// Close all switches, wait 500uS, force 1mA, wait 50uS, measure V (0V), 
// open BLF_SLF, wait 500uS, measure V (5.5V), open HF_LF_CAL, Close BLF_SLF, wait 500us, measure V (5.5V), reset all switches

bool VI100_InternalSwitchChk::TestSlotRlyForm1(const utl_IPinML& iPins)
{
    PinML      viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    bool testPassed(true);
    int  testId(0);
    std::stringstream dLogMsg;

    // Iterate over cages
    PinGroupFilter filtGrpBy1(viAiPins, 1); // Grap every channel
    CageIPinMLMap  cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
    for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {

        utl_IPinML iPinsPerCage = ((*cageItr).second); // This contains all the selected pins for this cage

        int thctlSlotNum = FIRST_THCTL_SLOT;
        int const cageNum((*cageItr).first);
        if (cageNum==1)
            thctlSlotNum = SECOND_THCTL_SLOT;

        // 1. Open all resistors switches, segment switches, and channel switches before running any of the tests.
        VI100_DcvUtil::DisconnectAllTestSwitches(iPinsPerCage, thctlSlotNum);

        g_pmu->init(thctlSlotNum); // Initialize
        if(!g_pmu->is_pmu_calibrated(thctlSlotNum))
            std::cout << "WARNING: THCTL PMU is not calibrated! results may be inaccurate" << std::endl;

        // 2. Close all switches of PathConnect and MeasureConnection
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MHF_BHF_N", true); // K5. THCTL MeasureConnection(MHF_BHF, MLF_GND)
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MLF_GND_N", true); // K8
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "IHF_BHF", true);     // K17. THCTL PathConnect(IHF_BHF, BHF_BLF)
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "R_BHF_BLF", true); // K23

        g_pmu->force( // Exceute g_pmu forceI in advance. Because same iForce value
            /*slot*/      thctlSlotNum,
            /*channel*/   1,
            /*voltage*/   slotRlyInfoVec[0].expOpMeasV,
            /*vrange*/    VI100_DcvUtil::r10V,
            /*current*/   slotRlyInfoVec[0].iForce,
            /*irange*/    slotRlyInfoVec[0].iRange,
            /*ForceMode*/ DcvPmu::ForceCurrent);

        // Iterate over slots
        PinGroupFilter filtPinsPerSlot(iPinsPerCage, 1); // Get per slot PinML
        SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());
        for (SlotIPinMLMap::iterator slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr) {

            utl_IPinML iPinsPerSlot = ((*slotItr).second); // this contains all the pins for this slot
            PinML      pinsPerSlot  = UTL_GetPinMLFromPgid(iPinsPerSlot.GetPgid());

            // 3. Close switches HF_LF_CAL and BLF_SLF.
            VI100_DcvUtil::ConnectCalBusToBackplane(iPinsPerSlot, VI100_DcvUtil::LF, VI100_DcvUtil::CONNECT); // Close slot relay: BLF_SLF

            // Iterate over segments: one pin per segment
            PinML      onePinPerSeg;
            utl_IPinML oneIPinPerSeg;
            VI100_DcvUtil::getOnePinPerSegment(iPinsPerSlot, onePinPerSeg, oneIPinPerSeg);
            for (utl_IPinMLIter iPinsSegIter = oneIPinPerSeg.Begin(); !iPinsSegIter.End(); ++iPinsSegIter) {

                int slot = (*iPinsSegIter).GetBoardSlot();
                int chan = (*iPinsSegIter).GetBoardChannel() + 1; // VI100 start from 1

                PinML      pinSeg  = UTL_GetPinMLFromPgid((*iPinsSegIter).GetPgid());
                utl_IPinML iPinSeg = UTL_GetInternalPinML(pinSeg);

                // Close segment relay: HF_LF_CAL (step3)
                VI100_DcvUtil::ConnectSegmentCalSwitches(iPinSeg, VI100_DcvUtil::SW_HF_LF, VI100_DcvUtil::CONNECT);

                // 4-7. THCTL FIMV and datalog close-loop
                testId = slotRlyInfoVec[0].testId;
                dLogMsg.str("");
                dLogMsg << "Close Loop : " << slotRlyInfoVec[0].rlyIdx << std::endl;
                DlogThctlFIMV(/*rlyStatus*/true, slot, chan, slotRlyInfoVec[0], dLogMsg.str().c_str(), testId);

                // 8. Open BLF_SLF
                VI100_DcvUtil::ConnectCalBusToBackplane(iPinSeg, VI100_DcvUtil::LF, VI100_DcvUtil::DISCONNECT);

                // 9-10. THCTL FIMV and datalog BLF_SLF open
                testId = slotRlyInfoVec[0].testId + 1000,
                dLogMsg.str("");
                dLogMsg << "Open BLF_SLF" << std::endl;
                DlogThctlFIMV(/*rlyStatus*/false, slot, chan, slotRlyInfoVec[0], dLogMsg.str().c_str(), testId);

                // 11. Open HF_LF_CAL and close BLF_SLF.
                VI100_DcvUtil::ConnectSegmentCalSwitches(iPinSeg, VI100_DcvUtil::SW_HF_LF, VI100_DcvUtil::DISCONNECT);
                VI100_DcvUtil::ConnectCalBusToBackplane(iPinSeg, VI100_DcvUtil::LF, VI100_DcvUtil::CONNECT);

                // 12-13. THCTL FIMV and datalog HF_LF_CAL open
                testId = slotRlyInfoVec[0].testId + 2000,
                dLogMsg.str("");
                dLogMsg << "Open HF_LF_CAL" << std::endl;
                DlogThctlFIMV(/*rlyStatus*/false, slot, chan, slotRlyInfoVec[0], dLogMsg.str().c_str(), testId);

                // Segment level initialize: SW_HF_LF is opened.
            } // Segment iterator

            // Slot level initialize: BLF_SLF
            VI100_DcvUtil::ConnectCalBusToBackplane(iPinsPerSlot, VI100_DcvUtil::LF, VI100_DcvUtil::DISCONNECT);
        } // Slot iterator

        g_pmu->force( // g_pmu initialize
            /*slot*/      thctlSlotNum,
            /*channel*/   1,
            /*voltage*/   0.0,
            /*vrange*/    VI100_DcvUtil::r1p25V,
            /*current*/   0.0,
            /*irange*/    VI100_DcvUtil::r500nA,
            /*ForceMode*/ DcvPmu::ForceCurrent);
    } // Cage iterator
    return testPassed;
}
// -----------------------------------------------------------------------

// Start Loop 1:8, Close BLS_SLS, HS_LS_CAL & SW "X" switches, wait 500uS, force 1mA, wait 50uS, measure V (0V),
// Loop on SW "X" 1 to 8, Close SW "8", open HS_LS_CAL, wait 50uS, measure V (5.5V),
// Close HS_LS_CAL, open BLS_SLS, wait 50uS, measure V (5.5V), reset all switches
bool VI100_InternalSwitchChk::TestSlotRlyForm2(const utl_IPinML& iPins)
{
    PinML      viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    bool testPassed(true);
    int  testId(0);
    std::stringstream dLogMsg;

    // Iterate over cages
    PinGroupFilter filtGrpBy1(viAiPins, 1); // Grap every channel
    CageIPinMLMap  cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
    for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++ ) {

        utl_IPinML iPinsPerCage = ((*cageItr).second); // This contains all the selected pins for this cage

        int thctlSlotNum = FIRST_THCTL_SLOT;
        int const cageNum((*cageItr).first);
        if (cageNum==1)
            thctlSlotNum = SECOND_THCTL_SLOT;
        
        // 1. Open all resistors switches, segment switches, and channel switches before running any of the tests.
        VI100_DcvUtil::DisconnectAllTestSwitches(iPinsPerCage, thctlSlotNum);

        g_pmu->init(thctlSlotNum); // Initialize
        if(!g_pmu->is_pmu_calibrated(thctlSlotNum))
            std::cout << "WARNING: THCTL PMU is not calibrated! results may be inaccurate" << std::endl;

        // 2. Close all switches of PathConnect and MeasureConnection
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MHF_BHF_N", true); // K5. THCTL MeasureConnection(MHF_BHF, MLF_GND)
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MLF_GND_N", true); // K8
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "IHF_BHF", true);     // K17. THCTL PathConnect(IHF_BHF, BHF_BLF, BLS_BLF)
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "R_BHF_BLF", true); // K23
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "R_BLS_BLF", true);   // K26. TestSlotRlyForm2

        // Iterate over slots
        PinGroupFilter filtPinsPerSlot(iPinsPerCage, 1); // Get per slot PinML
        SlotIPinMLMap  slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());
        int cageFlag(0);
        for (SlotIPinMLMap::iterator slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr) {
            int vecIdx(2);
            if(cageFlag == 0) {
                g_pmu->force( // Exceute g_pmu forceI in advance. Because same iForce value
                /*slot*/      thctlSlotNum,
                /*channel*/   1,
                /*voltage*/   slotRlyInfoVec[vecIdx].expOpMeasV,
                /*vrange*/    VI100_DcvUtil::r10V,
                /*current*/   slotRlyInfoVec[vecIdx].iForce,
                /*irange*/    slotRlyInfoVec[vecIdx].iRange,
                /*ForceMode*/ DcvPmu::ForceCurrent);
                cageFlag++;
            }
            
            utl_IPinML iPinsPerSlot = ((*slotItr).second); // this contains all the pins for this slot
            PinML      pinsPerSlot  = UTL_GetPinMLFromPgid(iPinsPerSlot.GetPgid());

            // 3. Close switches HS_LS_CAL and BLS_SLS.
            VI100_DcvUtil::ConnectCalBusToBackplane(iPinsPerSlot, VI100_DcvUtil::LS, VI100_DcvUtil::CONNECT); // Close slot relay: BLS_SLS

            // Iterate over segments: one pin per segment
            PinML      onePinPerSeg;
            utl_IPinML oneIPinPerSeg;
            VI100_DcvUtil::getOnePinPerSegment(iPinsPerSlot, onePinPerSeg, oneIPinPerSeg);
            for (utl_IPinMLIter iPinsSegIter = oneIPinPerSeg.Begin(); !iPinsSegIter.End(); ++iPinsSegIter) {

                int slot = (*iPinsSegIter).GetBoardSlot();
                int chan = (*iPinsSegIter).GetBoardChannel() + 1; // VI100 start from 1

                PinML      pinPerSeg  = UTL_GetPinMLFromPgid((*iPinsSegIter).GetPgid());
                utl_IPinML iPinPerSeg = UTL_GetInternalPinML(pinPerSeg);

                // Close segment relay: HS_LS_CAL (step 3)
                VI100_DcvUtil::ConnectSegmentCalSwitches(iPinPerSeg, VI100_DcvUtil::SW_HS_LS, VI100_DcvUtil::CONNECT);

                // 4. Close one of the LS_MUX switches (Gang 1A, 500mA, 50mA, 5mA, 500uA, 50uA, 5uA, 500nA).
                double rloadRlyArr[8] = { 0.5, 1.0, 10.0, 100.0, 1.0e+3, 10.0e+3, 100.0e+3, 1.0e+6};
                const char* rloadRlyArrIdx[8] = {"LS_MUX_GANGING","LS_MUX_500MA","LS_MUX_50MA","LS_MUX_5MA","LS_MUX_500UA","LS_MUX_50UA","LS_MUX_5UA","LS_MUX_500NA"};
                int arrSize = sizeof(rloadRlyArr) / sizeof(rloadRlyArr[0]);
                for (int i = 0; i < arrSize; ++i) {

                    // Close the Rload relay (step 4)
                    VI100_DcvUtil::ConnectVI100CalResistor(iPinPerSeg, rloadRlyArr[i], VI100_DcvUtil::CONNECT, VI100_DcvUtil::HS_LS_MUX);

                    // 5-8. THCTL FIMV and datalog close loop
                    testId = slotRlyInfoVec[vecIdx].testId + i*100;
                    dLogMsg.str("");
                    dLogMsg << "Close Loop : "<< slotRlyInfoVec[vecIdx].rlyIdx << ", " << rloadRlyArrIdx[i] << "(Rload=" << rloadRlyArr[i] << ")"  << std::endl;
                    DlogThctlFIMV(/*rlyStatus*/true, slot, chan, slotRlyInfoVec[vecIdx], dLogMsg.str().c_str(), testId);

                    // Rload switches initialize
                    VI100_DcvUtil::ConnectVI100CalResistor(iPinPerSeg, -1.0, VI100_DcvUtil::CONNECT, VI100_DcvUtil::HS_LS_MUX);
                } // Rload arrSize
                // 16. Repeat 2-8 for all LS_MUX switches on each segment.

                // 12. Close HS_LS_CAL. Open BLS_SLS (Chanege sequence to align with TestSlotRlyForm1)
                VI100_DcvUtil::ConnectCalBusToBackplane(iPinsPerSlot, VI100_DcvUtil::LS, VI100_DcvUtil::DISCONNECT);

                // 13-14. THCTL FIMV and datalog BLS_SLS open
                testId = slotRlyInfoVec[vecIdx].testId + 2000;
                dLogMsg.str("");
                dLogMsg << "Open BLS_SLS" << std::endl;
                DlogThctlFIMV(/*rlyStatus*/false, slot, chan, slotRlyInfoVec[vecIdx], dLogMsg.str().c_str(), testId);

                // 9. Open HS_LS_CAL (close BLS_SLS)
                VI100_DcvUtil::ConnectSegmentCalSwitches(iPinPerSeg, VI100_DcvUtil::SW_HS_LS, VI100_DcvUtil::DISCONNECT);
                VI100_DcvUtil::ConnectCalBusToBackplane(iPinsPerSlot, VI100_DcvUtil::LS, VI100_DcvUtil::CONNECT);

                // 10-11. THCTL FIMV and datalog HS_LS_CAL open
                testId = slotRlyInfoVec[vecIdx].testId + 1000;
                dLogMsg.str("");
                dLogMsg << "Open HS_LS_CAL" << std::endl;
                DlogThctlFIMV(/*rlyStatus*/false, slot, chan, slotRlyInfoVec[vecIdx], dLogMsg.str().c_str(), testId);

                // Segment relay initialize: HS_LS_CAL
                VI100_DcvUtil::ConnectSegmentCalSwitches(iPinPerSeg, VI100_DcvUtil::SW_HS_LS, VI100_DcvUtil::DISCONNECT);
            } // Segment iterator

            // Slot level initialize: BLS_SLS
            VI100_DcvUtil::ConnectCalBusToBackplane(iPinsPerSlot, VI100_DcvUtil::LS, VI100_DcvUtil::DISCONNECT);
        } // Slot iterator

        g_pmu->force( // g_pmu initialize
            /*slot*/      thctlSlotNum,
            /*channel*/   1,
            /*voltage*/   0.0,
            /*vrange*/    VI100_DcvUtil::r1p25V,
            /*current*/   0.0,
            /*irange*/    VI100_DcvUtil::r500nA,
            /*ForceMode*/ DcvPmu::ForceCurrent);
    } // Cage iterator
    return testPassed;
}
// -----------------------------------------------------------------------

bool VI100_InternalSwitchChk::TestSegRloadRlyForm1(const utl_IPinML& iPins)
{
    PinML      viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    bool testPassed(true);
    int  testId(0);
    std::stringstream dLogMsg;

    // Iterate over cages
    PinGroupFilter filtGrpBy1(viAiPins, 1); // Grap every channel
    CageIPinMLMap  cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
    for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {

        utl_IPinML iPinsPerCage = ((*cageItr).second); // This contains all the selected pins for this cage

        int thctlSlotNum = FIRST_THCTL_SLOT;
        int const cageNum((*cageItr).first);
        if (cageNum==1)
            thctlSlotNum = SECOND_THCTL_SLOT;

        // 1. Open all resistors switches, segment switches, and channel switches before running any of the tests.
        VI100_DcvUtil::DisconnectAllTestSwitches(iPinsPerCage, thctlSlotNum);

        g_pmu->init(thctlSlotNum); // Initialize
        if(!g_pmu->is_pmu_calibrated(thctlSlotNum))
            std::cout << "WARNING: THCTL PMU is not calibrated! results may be inaccurate" << std::endl;

        // 2. Close all switches of PathConnect and MeasureConnection
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MHF_BHF_N", true); // K5. MeasureConnection(MHF_BHF, MLF_GND)
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MLF_GND_N", true); // K8
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "IHF_BHF", true);     // K17. PathConnect

        // Iterate over slots
        PinGroupFilter filtPinsPerSlot(iPinsPerCage, 1); // Get per slot PinML
        SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());
        for (SlotIPinMLMap::iterator slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr) {

            utl_IPinML iPinsPerSlot = ((*slotItr).second); // this contains all the pins for this slot
            PinML      pinsPerSlot  = UTL_GetPinMLFromPgid(iPinsPerSlot.GetPgid());

            // Close PathConnect in Slot-leval (step2)
            VI100_DcvUtil::ConnectCalBusToBackplane(iPinsPerSlot, VI100_DcvUtil::HF, VI100_DcvUtil::CONNECT);

            // Iterate over segments: one pin per segment
            PinML      onePinPerSeg;
            utl_IPinML oneIPinPerSeg;
            VI100_DcvUtil::getOnePinPerSegment(iPinsPerSlot, onePinPerSeg, oneIPinPerSeg);
            for (utl_IPinMLIter iPinsSegIter = oneIPinPerSeg.Begin(); !iPinsSegIter.End(); ++iPinsSegIter) {

                int slot = (*iPinsSegIter).GetBoardSlot();
                int chan = (*iPinsSegIter).GetBoardChannel() + 1; // VI100 start from 1

                PinML      pinPerSeg = UTL_GetPinMLFromPgid((*iPinsSegIter).GetPgid());
                utl_IPinML iPinPerSeg = UTL_GetInternalPinML(pinPerSeg);

                // Close PathConnect in segment level: HF_LF_CAL (step2)
                VI100_DcvUtil::ConnectSegmentCalSwitches(iPinPerSeg, VI100_DcvUtil::SW_HF_LF, VI100_DcvUtil::CONNECT);

                int cnt(0);
                for (const auto &hfCalRlyIdx : hfCalRlyInfoVec) {
                    ++cnt;
                    
                    g_pmu->force( // FI THCTL value for all Rload relay close
                    /*slot*/      slot,
                    /*channel*/   1,
                    /*voltage*/   hfCalRlyIdx.expOpMeasV,
                    /*vrange*/    VI100_DcvUtil::r10V,
                    /*current*/   hfCalRlyIdx.iForce,
                    /*irange*/    hfCalRlyIdx.iRange,
                    /*ForceMode*/ DcvPmu::ForceCurrent );

                    // 3. Close the Rload relay
                    VI100_DcvUtil::ConnectVI100CalResistor(iPinPerSeg, hfCalRlyIdx.rLoadRlyVal, VI100_DcvUtil::CONNECT, VI100_DcvUtil::HF_CAL_RLOAD);

                    // 4-7. THCTL FIMV and datalog close loop
                    testId = hfCalRlyIdx.testId + cnt*100;
                    dLogMsg.str("");
                    dLogMsg << "Close Loop : " << hfCalRlyIdx.rlyIdx << "(Rload=" << hfCalRlyIdx.rLoadRlyVal << ")" << std::endl;
                    DlogThctlFIMV(/*rlyStatus*/true, slot, chan, hfCalRlyIdx, dLogMsg.str().c_str(), testId);

                    // 8. Open the rload switches
                    VI100_DcvUtil::ConnectVI100CalResistor(iPinPerSeg, hfCalRlyIdx.rLoadRlyVal, VI100_DcvUtil::DISCONNECT, VI100_DcvUtil::HF_CAL_RLOAD);

                    // 9-10. THCTL FIMV and datalog Rload Relay open
                    testId = hfCalRlyIdx.testId + cnt*100 + 50;
                    dLogMsg.str("");
                    dLogMsg << "Open " << hfCalRlyIdx.rlyIdx << std::endl;
                    DlogThctlFIMV(/*rlyStatus*/false, slot, chan, hfCalRlyIdx, dLogMsg.str().c_str(), testId);

                    // Rload relay initialize
                    VI100_DcvUtil::ConnectVI100CalResistor(iPinPerSeg, hfCalRlyIdx.rLoadRlyVal, VI100_DcvUtil::DISCONNECT, VI100_DcvUtil::HF_CAL_RLOAD);
                } // hfCalRlyVec
                // 18. Repeat 3 to 10 for all Rload switches

                g_pmu->force( // FI THCTL value for all Rload relay close
                    /*slot*/      slot,
                    /*channel*/   1,
                    /*voltage*/   hfCalRlyInfoVec[0].expOpMeasV,
                    /*vrange*/    VI100_DcvUtil::r10V,
                    /*current*/   hfCalRlyInfoVec[0].iForce,
                    /*irange*/    hfCalRlyInfoVec[0].iRange,
                    /*ForceMode*/ DcvPmu::ForceCurrent );

                // 11. Close 'all' the Rload switches and Open BHF_SHF.
                VI100_DcvUtil::ConnectCalBusToBackplane(iPinPerSeg, VI100_DcvUtil::HF, VI100_DcvUtil::DISCONNECT);
                for (const auto &hfCalRlyIdx : hfCalRlyInfoVec) // Close all Rlaod relay
                    VI100_DcvUtil::ConnectVI100CalResistor(iPinPerSeg, hfCalRlyIdx.rLoadRlyVal, VI100_DcvUtil::CONNECT, VI100_DcvUtil::HF_CAL_RLOAD);
               
                // 12-13. THCTL FIMV and datalog BHF_SHF open
                testId = hfCalRlyInfoVec[7].testId + 2000;
                dLogMsg.str("");
                dLogMsg << "Open BHF_SHF" << std::endl;
                DlogThctlFIMV(/*rlyStatus*/false, slot, chan, slotRlyInfoVec[1], dLogMsg.str().c_str(), testId);

                //14. Open HF_LF_CAL and close BHF_SHF.
                VI100_DcvUtil::ConnectSegmentCalSwitches(iPinPerSeg, VI100_DcvUtil::SW_HF_LF, VI100_DcvUtil::DISCONNECT);
                VI100_DcvUtil::ConnectCalBusToBackplane(iPinPerSeg, VI100_DcvUtil::HF, VI100_DcvUtil::CONNECT);

                // 15-16. THCTL FIMV and datalog SW_HF_LF open
                testId = hfCalRlyInfoVec[7].testId + 3000;
                dLogMsg.str(""); // dlogMsg for backplane relay
                dLogMsg << "Open SW_HF_LF" << std::endl;
                DlogThctlFIMV(/*rlyStatus*/false, slot, chan, slotRlyInfoVec[1], dLogMsg.str().c_str(), testId);

                // Segment level initialize: Oepn HF_LF_CAL, Open HF_CAL_RLOAD.
                VI100_DcvUtil::ConnectSegmentCalSwitches(iPinPerSeg, VI100_DcvUtil::SW_HF_LF, VI100_DcvUtil::DISCONNECT); // 17. Open HF_LF_CAL.
                VI100_DcvUtil::ConnectVI100CalResistor(iPinPerSeg, -1, VI100_DcvUtil::DISCONNECT, VI100_DcvUtil::HF_CAL_RLOAD);
               
                g_pmu->force( // g_pmu initialize
                    /*slot*/      slot,
                    /*channel*/   1,
                    /*voltage*/   0.0,
                    /*vrange*/    VI100_DcvUtil::r10V,
                    /*current*/   0.0,
                    /*irange*/    VI100_DcvUtil::r500nA,
                    /*ForceMode*/ DcvPmu::ForceCurrent );
            } // Segment Iterate
            //19. Repeat 1-18 for all segments.

            // Slot level initialize: Open BHF_SHF
            VI100_DcvUtil::ConnectCalBusToBackplane(iPinsPerSlot, VI100_DcvUtil::HF, VI100_DcvUtil::DISCONNECT);
        } // SlotIPinMLMap

    } // CageIPonMLMap

    return testPassed;
}
// -----------------------------------------------------------------------

bool VI100_InternalSwitchChk::TestSegRloadRlyForm2(const utl_IPinML& iPins)
{
    PinML      viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    bool testPassed(true);
    int  testId(0);
    std::stringstream dLogMsg;

    // Iterate over cages
    PinGroupFilter filtGrpBy1(viAiPins, 1); // Grap every channel
    CageIPinMLMap  cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
    for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {

        utl_IPinML iPinsPerCage = ((*cageItr).second); // This contains all the selected pins for this cage

        int thctlSlotNum = FIRST_THCTL_SLOT;
        int const cageNum((*cageItr).first);
        if (cageNum==1)
            thctlSlotNum = SECOND_THCTL_SLOT;

        // 1. Open all resistors switches, segment switches, and channel switches before running any of the tests.
        VI100_DcvUtil::DisconnectAllTestSwitches(iPinsPerCage, thctlSlotNum);
 
        g_pmu->init(thctlSlotNum); // Initialize
        if(!g_pmu->is_pmu_calibrated(thctlSlotNum))
            std::cout << "WARNING: THCTL PMU is not calibrated! results may be inaccurate" << std::endl;

        // 2. Close all switches of PathConnect and MeasureConnection
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MHF_BHF_N", true); // K5. MeasureConnection(MHF_BHF, MLF_GND)
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MLF_GND_N", true); // K8
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "IHF_BHF", true);     // K17. PathConnect(IHF_BHF, BHS_BHF)
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "R_BHS_BHF", true);   // K22. TestSegRloadForm2

        // Iterate over slots
        PinGroupFilter filtPinsPerSlot(iPinsPerCage, 1); // Get per slot PinML
        SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());
        for (SlotIPinMLMap::iterator slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr) {

            utl_IPinML iPinsPerSlot = ((*slotItr).second); // this contains all the pins for this slot
            PinML      pinsPerSlot  = UTL_GetPinMLFromPgid(iPinsPerSlot.GetPgid());

            // Close PathConnect in Slot-leval (step2): Close BHF_SHF
            VI100_DcvUtil::ConnectCalBusToBackplane(iPinsPerSlot, VI100_DcvUtil::HS, VI100_DcvUtil::CONNECT);

            // Iterate over segments: one pin per segment
            PinML      onePinPerSeg;
            utl_IPinML oneIPinPerSeg;
            VI100_DcvUtil::getOnePinPerSegment(iPinsPerSlot, onePinPerSeg, oneIPinPerSeg);
            for (utl_IPinMLIter iPinsSegIter = oneIPinPerSeg.Begin(); !iPinsSegIter.End(); ++iPinsSegIter) {

                int slot = (*iPinsSegIter).GetBoardSlot();
                int chan = (*iPinsSegIter).GetBoardChannel() + 1; // VI100 start from 1

                PinML      pinPerSeg = UTL_GetPinMLFromPgid((*iPinsSegIter).GetPgid());
                utl_IPinML iPinPerSeg = UTL_GetInternalPinML(pinPerSeg);

                // Close PathConnect in segment level (step2)
                VI100_DcvUtil::ConnectSegmentCalSwitches(iPinPerSeg, VI100_DcvUtil::SW_HS_LS, VI100_DcvUtil::CONNECT);

                int cnt(0);
                for (const auto &hsCalRlyIdx : hsCalRlyInfoVec) {
                    ++cnt;
                    
                    g_pmu->force( // FI THCTL value for all Rload relay close
                    /*slot*/      slot,
                    /*channel*/   1,
                    /*voltage*/   hsCalRlyIdx.expOpMeasV,
                    /*vrange*/    VI100_DcvUtil::r10V,
                    /*current*/   hsCalRlyIdx.iForce,
                    /*irange*/    hsCalRlyIdx.iRange,
                    /*ForceMode*/ DcvPmu::ForceCurrent );

                    // 3. Close the Rload relay(HS_CAL)
                    VI100_DcvUtil::ConnectVI100CalResistor(iPinPerSeg, hsCalRlyIdx.rLoadRlyVal, VI100_DcvUtil::CONNECT, VI100_DcvUtil::HS_CAL_RLOAD);

                    // 4-7. THCTL FIMV and datalog close loop
                    testId = hsCalRlyIdx.testId + cnt*100;
                    dLogMsg.str("");
                    dLogMsg << "Close Loop : " << hsCalRlyIdx.rlyIdx << "(Rload=" << hsCalRlyIdx.rLoadRlyVal << ")" << std::endl;
                    DlogThctlFIMV(/*rlyStatus*/true, slot, chan, hsCalRlyIdx, dLogMsg.str().c_str(), testId);

                    // 8. Open the rload switches(HS_CAL)
                    VI100_DcvUtil::ConnectVI100CalResistor(iPinPerSeg, hsCalRlyIdx.rLoadRlyVal, VI100_DcvUtil::DISCONNECT, VI100_DcvUtil::HS_CAL_RLOAD);

                    // 9-10. THCTL FIMV and datalog Rload relay open
                    testId = hsCalRlyIdx.testId + cnt*100 + 50;
                    dLogMsg.str("");
                    dLogMsg << "Open " <<hsCalRlyIdx.rlyIdx << std::endl;
                    DlogThctlFIMV(/*rlyStatus*/false, slot, chan, hsCalRlyIdx, dLogMsg.str().c_str(), testId);

                    // HS_CAL Rload relay initialize
                    VI100_DcvUtil::ConnectVI100CalResistor(iPinPerSeg, hsCalRlyIdx.rLoadRlyVal, VI100_DcvUtil::DISCONNECT, VI100_DcvUtil::HS_CAL_RLOAD);
                } // hfCalRlyVec
                // 18. Repeat 3 to 10 for all Rload switches

                g_pmu->force( // FI THCTL value for all Rload relay close
                    /*slot*/      slot,
                    /*channel*/   1,
                    /*voltage*/   hsCalRlyInfoVec[0].expOpMeasV,
                    /*vrange*/    VI100_DcvUtil::r10V,
                    /*current*/   hsCalRlyInfoVec[0].iForce,
                    /*irange*/    hsCalRlyInfoVec[0].iRange,
                    /*ForceMode*/ DcvPmu::ForceCurrent );

                // 11. Close 'all' the Rload switches and Open BHS_SHS.
                VI100_DcvUtil::ConnectCalBusToBackplane(iPinPerSeg, VI100_DcvUtil::HS, VI100_DcvUtil::DISCONNECT);
                for (const auto &hsCalRlyIdx : hsCalRlyInfoVec) // Close all Rlaod relay
                    VI100_DcvUtil::ConnectVI100CalResistor(iPinPerSeg, hsCalRlyIdx.rLoadRlyVal, VI100_DcvUtil::CONNECT, VI100_DcvUtil::HS_CAL_RLOAD);
               
                // 12-13. THCTL FIMV and datalog BHS_SHS open
                testId = hsCalRlyInfoVec[7].testId + 2000;
                dLogMsg.str("");
                dLogMsg << "Open BHS_SHS" << std::endl;
                DlogThctlFIMV(/*rlyStatus*/false, slot, chan, slotRlyInfoVec[1], dLogMsg.str().c_str(), testId);

                //14. Open HS_LS_CAL and close BHS_SHS.
                VI100_DcvUtil::ConnectSegmentCalSwitches(iPinPerSeg, VI100_DcvUtil::SW_HS_LS, VI100_DcvUtil::DISCONNECT);
                VI100_DcvUtil::ConnectCalBusToBackplane(iPinPerSeg, VI100_DcvUtil::HS, VI100_DcvUtil::CONNECT);

                // 15-16. THCTL FIMV and datalog SW_HS_LS open
                testId = hsCalRlyInfoVec[7].testId + 3000;
                dLogMsg.str(""); // dlogMsg for backplane relay
                dLogMsg << "Open SW_HS_LS" << std::endl;
                DlogThctlFIMV(/*rlyStatus*/false, slot, chan, slotRlyInfoVec[1], dLogMsg.str().c_str(), testId);

                // Segment level initialize: Oepn HS_LS_CAL, Open HS_CAL_RLOAD.
                VI100_DcvUtil::ConnectSegmentCalSwitches(iPinPerSeg, VI100_DcvUtil::SW_HS_LS, VI100_DcvUtil::DISCONNECT); // 17. Open HF_LF_CAL.
                VI100_DcvUtil::ConnectVI100CalResistor(iPinPerSeg, -1, VI100_DcvUtil::DISCONNECT, VI100_DcvUtil::HS_CAL_RLOAD);
               
                g_pmu->force( // g_pmu initialize
                    /*slot*/      slot,
                    /*channel*/   1,
                    /*voltage*/   0.0,
                    /*vrange*/    VI100_DcvUtil::r10V,
                    /*current*/   0.0,
                    /*irange*/    VI100_DcvUtil::r500nA,
                    /*ForceMode*/ DcvPmu::ForceCurrent );
            } // Segment Iterate
            //19. Repeat 1-18 for all segments.

            // Slot level initialize: Open BHF_SHF
            VI100_DcvUtil::ConnectCalBusToBackplane(iPinsPerSlot, VI100_DcvUtil::HS, VI100_DcvUtil::DISCONNECT);
        } // SlotIPinMLMap
    } // CageIPonMLMap

    return testPassed;
}
// -----------------------------------------------------------------------
// Per Channel to Cal Resource:
// Close all switches, wait 500uS, force 40uA, wait 50uS, measure V (4V),
// open HS_CAL, wait 500us, measure V (5.5V),
// close HS_CAL, open HF_CAL, wait 500us, measure V (5.5V), reset all switches
bool VI100_InternalSwitchChk::TestChannelRlyForm1(const utl_IPinML& iPins)
{
    PinML      viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    VI.EnableAutomaticRails(viAPins);//TODO temporarily, it will remove later

    bool testPassed(true);
    int  testId(0);
    std::stringstream dLogMsg;

    // Iterate over cages
    PinGroupFilter filtGrpBy1(viAiPins, 1); // Grap every channel
    CageIPinMLMap  cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
    for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {

        utl_IPinML iPinsPerCage = ((*cageItr).second); // This contains all the selected pins for this cage
        PinML      pinsPerCage  = UTL_GetPinMLFromPgid(iPinsPerCage.GetPgid());

        int thctlSlotNum = FIRST_THCTL_SLOT;
        int const cageNum((*cageItr).first);
        if (cageNum==1)
            thctlSlotNum = SECOND_THCTL_SLOT;

        // 1. Open all resistors switches, segment switches, and channel switches before running any of the tests.
        VI100_DcvUtil::DisconnectAllTestSwitches(iPinsPerCage, thctlSlotNum);

        g_pmu->init(thctlSlotNum); // Initialize
        if(!g_pmu->is_pmu_calibrated(thctlSlotNum))
            std::cout << "WARNING: THCTL PMU is not calibrated! results may be inaccurate" << std::endl;

        g_pmu->force( // Exceute g_pmu forceI in advance. Because same iForce value
            /*slot*/      thctlSlotNum,
            /*channel*/   1,
            /*voltage*/   chanRlyInfoVec[0].expOpMeasV,
            /*vrange*/    VI100_DcvUtil::r10V,
            /*current*/   chanRlyInfoVec[0].iForce,
            /*irange*/    chanRlyInfoVec[0].iRange,
            /*ForceMode*/ DcvPmu::ForceCurrent);

        // 2. Set all channels to FI 0A, MV to 5.5V, and Vclamp to 5.5V.
        VI.SetMeasureVRange(pinsPerCage, 5.5);
        VI.SetClampsV(pinsPerCage, 5.5, 0.0);
        VI.ForceI(pinsPerCage, 0.0);
        VI.Gate(pinsPerCage,VI_GATE_OFF_HIZ); 

        // 3.  Close all switches of PathConnect and MeasureConnection
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MHF_BHF_N", true); // K5. MeasureConnection(MHF_BHF, MLF_GND)
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MLF_GND_N", true); // K8
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "IHF_BHF", true);     // K17. PathConnect(IHF_BHF)
        connectThctlResistor(thctlSlotNum, true); // connect THCTL Ref Resistor to GND
        
        // Iterate over slots
        PinGroupFilter filtPinsPerSlot(iPinsPerCage, 1);
        SlotIPinMLMap  slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());
        for (SlotIPinMLMap::iterator slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr) {

            utl_IPinML iPinsPerSlot = ((*slotItr).second); // this contains all the pins for this slot
            PinML      pinsPerSlot  = UTL_GetPinMLFromPgid(iPinsPerSlot.GetPgid());

            // Close PathConnect: BHF_SHF in Slot-leval (step3)
            VI100_DcvUtil::ConnectCalBusToBackplane(iPinsPerSlot, VI100_DcvUtil::HF, VI100_DcvUtil::CONNECT);

            // Iterate over segments: one pin per segment
            PinML      onePinPerSeg;
            utl_IPinML oneIPinPerSeg;
            VI100_DcvUtil::getOnePinPerSegment(iPinsPerSlot, onePinPerSeg, oneIPinPerSeg);
            for (utl_IPinMLIter iPinsSegIter = oneIPinPerSeg.Begin(); !iPinsSegIter.End(); ++iPinsSegIter) {
                
                int chan = (*iPinsSegIter).GetBoardChannel() + 1; // VI100 start from 1

                PinML      onePinSeg = UTL_GetPinMLFromPgid((*iPinsSegIter).GetPgid());
                utl_IPinML oneIPinSeg = UTL_GetInternalPinML(onePinSeg);

                // Close PathConnect:HF_LF_CAL and Rload HS_CAL Gang 1A in segment level (step3)
                VI100_DcvUtil::ConnectSegmentCalSwitches(oneIPinSeg, VI100_DcvUtil::SW_HF_LF, VI100_DcvUtil::CONNECT);
                VI100_DcvUtil::ConnectVI100CalResistor(oneIPinSeg, 0.5, VI100_DcvUtil::CONNECT, VI100_DcvUtil::HS_CAL_RLOAD);

                // Iterator over channel
                PinML      pinsPerSeg;
                utl_IPinML iPinsPerSeg;
                VI100_DcvUtil::GetAPinsSegment(iPinsPerSlot, pinsPerSeg, iPinsPerSeg, chan);

                utl_IPinMLIter iPinsChanIter = iPinsPerSeg.Begin();
                for ( ; !iPinsChanIter.End(); ++iPinsChanIter) {

                    int slot = (*iPinsChanIter).GetBoardSlot();
                    int chan = (*iPinsChanIter).GetBoardChannel() + 1; // VI100 start from 1

                    PinML      pinSeg = UTL_GetPinMLFromPgid((*iPinsChanIter).GetPgid());
                    utl_IPinML iPinSeg = UTL_GetInternalPinML(pinSeg);

                    // 4. Close switches HF_CAL, HS_CAL
                    // Close HS_LCL before HF_CAL to avoid glitches (then re-open it)
                    VI100_DcvUtil::ConnectKelvinSwitches(iPinSeg, VI100_DcvUtil::HS_LCL, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectChannelSwitches(iPinSeg, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectKelvinSwitches(iPinSeg, VI100_DcvUtil::HS_LCL, VI100_DcvUtil::DISCONNECT);
                    connectThctlResistor(thctlSlotNum, false); // disconnect THCTL Ref Resistor to GND
                    
                    // 5-8. THCTL FIMV and datalog close loop
                    testId = chanRlyInfoVec[0].testId;
                    VI.Gate(pinSeg,VI_GATE_ON);                    
                    dLogMsg.str("");
                    dLogMsg << "Close Loop : " << chanRlyInfoVec[0].rlyIdx << std::endl;
                    DlogThctlFIMV(/*rlyStatus*/true, slot, chan, chanRlyInfoVec[0], dLogMsg.str().c_str(), testId);

                    // 9. Open HS_CAL, Close HS_LCL
                    VI100_DcvUtil::ConnectChannelSwitches(iPinSeg,VI100_DcvUtil::HS_CAL, VI100_DcvUtil::DISCONNECT);
                    VI100_DcvUtil::ConnectKelvinSwitches(iPinSeg, VI100_DcvUtil::HS_LCL, VI100_DcvUtil::CONNECT);                    
                    
                    // TODO: Temp increase FI to 60uA for "Open HS_CAL" test
                    g_pmu->force( // Exceute g_pmu forceI in advance. Because same iForce value
                        /*slot*/      thctlSlotNum,
                        /*channel*/   1,
                        /*voltage*/   chanRlyInfoVec[0].expOpMeasV,
                        /*vrange*/    VI100_DcvUtil::r10V,
                        /*current*/   60e-6,
                        /*irange*/    60e-6,
                        /*ForceMode*/ DcvPmu::ForceCurrent);

                    // 10-11  THCTL FIMV and datalog HS_CAL open
                    testId = chanRlyInfoVec[0].testId + 1000;
                    dLogMsg.str("");
                    dLogMsg << "Open HS_CAL" << std::endl;
                    DlogThctlFIMV(/*rlyStatus*/false, slot, chan, chanRlyInfoVec[0], dLogMsg.str().c_str(), testId);
                    connectThctlResistor(thctlSlotNum, true);

                    // 12. Open HF_CAL and close HS_CAL.
                    VI100_DcvUtil::ConnectKelvinSwitches(iPinSeg, VI100_DcvUtil::HS_LCL, VI100_DcvUtil::DISCONNECT);                    
                    VI100_DcvUtil::ConnectChannelSwitches(iPinSeg, VI100_DcvUtil::HF_CAL, VI100_DcvUtil::DISCONNECT);
                    VI100_DcvUtil::ConnectChannelSwitches(iPinSeg, VI100_DcvUtil::HS_CAL, VI100_DcvUtil::CONNECT);
                    connectThctlResistor(thctlSlotNum, false);
                    
                    // Revert THCTL settings for FI and FI Range
                    g_pmu->force( // Exceute g_pmu forceI in advance. Because same iForce value
                        /*slot*/      thctlSlotNum,
                        /*channel*/   1,
                        /*voltage*/   chanRlyInfoVec[0].expOpMeasV,
                        /*vrange*/    VI100_DcvUtil::r10V,
                        /*current*/   chanRlyInfoVec[0].iForce,
                        /*irange*/    chanRlyInfoVec[0].iRange,
                        /*ForceMode*/ DcvPmu::ForceCurrent);

                    // 13-14. THCTL FIMV and datalog HF_CAL open
                    testId = chanRlyInfoVec[0].testId + 2000;
                    dLogMsg.str("");
                    dLogMsg << "Open HF_CAL" << std::endl;
                    DlogThctlFIMV(/*rlyStatus*/false, slot, chan, chanRlyInfoVec[0], dLogMsg.str().c_str(), testId);
                    VI.Gate(pinSeg,VI_GATE_OFF_LOZ);                    
                    connectThctlResistor(thctlSlotNum, true);

                    // Channel level initialize: Open HS_CAL (HF_CAL is opened)
                    VI100_DcvUtil::ConnectChannelSwitches(iPinSeg, VI100_DcvUtil::HS_CAL, VI100_DcvUtil::DISCONNECT);
                    // Establish Local Kelvin (reset)
                    VI100_DcvUtil::ConnectKelvinSwitches(iPinSeg, VI100_DcvUtil::HS_LS, VI100_DcvUtil::DISCONNECT);                    
                    VI100_DcvUtil::ConnectKelvinSwitches(iPinSeg, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
                } // Channel iterator
                //15. Repeat 4-14 for all channels.
                
                // Segment level initialize: Open HF_LF_CAL. Open Rload HS_CAL Gang 1A 
                VI100_DcvUtil::ConnectSegmentCalSwitches(oneIPinSeg, VI100_DcvUtil::SW_HF_LF, VI100_DcvUtil::DISCONNECT);
                VI100_DcvUtil::ConnectVI100CalResistor(oneIPinSeg, 0.5, VI100_DcvUtil::DISCONNECT, VI100_DcvUtil::HS_CAL_RLOAD);
            } // Segment iterator
            // Slot level initialize: Open BHF_SHF
            VI100_DcvUtil::ConnectCalBusToBackplane(iPinsPerSlot, VI100_DcvUtil::HF, VI100_DcvUtil::DISCONNECT);
        } // Slot iterator
        connectThctlResistor(thctlSlotNum, false);

        g_pmu->force( // g_pmu initialize
            /*slot*/      thctlSlotNum,
            /*channel*/   1,
            /*voltage*/   0.0,
            /*vrange*/    VI100_DcvUtil::r10V,
            /*current*/   0.0,
            /*irange*/    VI100_DcvUtil::r500nA,
            /*ForceMode*/ DcvPmu::ForceCurrent );
    } // Cage iterator
    return testPassed;
}
// -----------------------------------------------------------------------

// Per Channel to Cal Resource:
// Close all switches, wait 500uS, force 40uA, wait 50uS, measure V (0.67V), reset all switches
bool VI100_InternalSwitchChk::TestChannelRlyForm2(const utl_IPinML& iPins)
{
    PinML      viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    bool testPassed(true);
    int  testId(0);
    std::stringstream dLogMsg;

    // Iterate over cages
    PinGroupFilter filtGrpBy1(viAiPins, 1); // Grap every channel
    CageIPinMLMap  cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
    for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {

        utl_IPinML iPinsPerCage = ((*cageItr).second); // This contains all the selected pins for this cage
        PinML      pinsPerCage  = UTL_GetPinMLFromPgid(iPinsPerCage.GetPgid());

        int thctlSlotNum = FIRST_THCTL_SLOT;
        int const cageNum((*cageItr).first);
        if (cageNum==1)
            thctlSlotNum = SECOND_THCTL_SLOT;

        // 1. Open all resistors switches, segment switches, and channel switches before running any of the tests.
        VI100_DcvUtil::DisconnectAllTestSwitches(iPinsPerCage, thctlSlotNum);

        g_pmu->init(thctlSlotNum); // Initialize
        if(!g_pmu->is_pmu_calibrated(thctlSlotNum))
            std::cout << "WARNING: THCTL PMU is not calibrated! results may be inaccurate" << std::endl;

        g_pmu->force( // Exceute g_pmu forceI in advance. Because same iForce value$
            /*slot*/      thctlSlotNum,
            /*channel*/   1,
            /*voltage*/   chanRlyInfoVec[1].expOpMeasV,
            /*vrange*/    VI100_DcvUtil::r10V,
            /*current*/   chanRlyInfoVec[1].iForce,
            /*irange*/    chanRlyInfoVec[1].iRange,
            /*ForceMode*/ DcvPmu::ForceCurrent);

        // 2. Set all channels to FI 0A and Vclamp to 5.5V.
        VI.ForceI(pinsPerCage, 0.0);
        VI.Gate(pinsPerCage,VI_GATE_OFF_HIZ); 
        VI.SetClampsV(pinsPerCage, 5.5, 0.0);

        // 3.  Close all switches of PathConnect and MeasureConnection
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MHF_BHF_N", true); // K5. MeasureConnection(MHF_BHF, MLF_GND)
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MLF_GND_N", true); // K8
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "IHF_BHF", true);     // K17. PathConnect(IHF_BHF)
        connectThctlResistor(thctlSlotNum, true);
        
        // Iterate over slots
        PinGroupFilter filtPinsPerSlot(iPinsPerCage, 1);
        SlotIPinMLMap  slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());
        for (SlotIPinMLMap::iterator slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr) {

            utl_IPinML iPinsPerSlot = ((*slotItr).second); // this contains all the pins for this slot
            PinML      pinsPerSlot  = UTL_GetPinMLFromPgid(iPinsPerSlot.GetPgid());

            // Close PathConnect: BHF_SHF in Slot-leval (step3)
            VI100_DcvUtil::ConnectCalBusToBackplane(iPinsPerSlot, VI100_DcvUtil::HF, VI100_DcvUtil::CONNECT);

            // Iterate over segments: one pin per segment
            PinML      onePinPerSeg;
            utl_IPinML oneIPinPerSeg;
            VI100_DcvUtil::getOnePinPerSegment(iPinsPerSlot, onePinPerSeg, oneIPinPerSeg);
            for (utl_IPinMLIter iPinsSegIter = oneIPinPerSeg.Begin(); !iPinsSegIter.End(); ++iPinsSegIter) {
                
                int chan = (*iPinsSegIter).GetBoardChannel() + 1; // VI100 start from 1

                PinML      onePinSeg = UTL_GetPinMLFromPgid((*iPinsSegIter).GetPgid());
                utl_IPinML oneIPinSeg = UTL_GetInternalPinML(onePinSeg);

                // Close PathConnect:HF_LF_CAL and Rload HS_CAL Gang 1A in segment level (step3)
                VI100_DcvUtil::ConnectSegmentCalSwitches(oneIPinSeg, VI100_DcvUtil::SW_HF_LF, VI100_DcvUtil::CONNECT);
                VI100_DcvUtil::ConnectVI100CalResistor(oneIPinSeg, 0.5, VI100_DcvUtil::CONNECT, VI100_DcvUtil::HS_CAL_RLOAD);

                // Iterator over channel
                PinML      pinsPerSeg;
                utl_IPinML iPinsPerSeg;
                VI100_DcvUtil::GetAPinsSegment(iPinsPerSlot, pinsPerSeg, iPinsPerSeg, chan);

                utl_IPinMLIter iPinsChanIter = iPinsPerSeg.Begin();
                for ( ; !iPinsChanIter.End(); ++iPinsChanIter) {

                    int slot = (*iPinsChanIter).GetBoardSlot();
                    int chan = (*iPinsChanIter).GetBoardChannel() + 1; // VI100 start from 1

                    PinML      pinSeg = UTL_GetPinMLFromPgid((*iPinsChanIter).GetPgid());
                    utl_IPinML iPinSeg = UTL_GetInternalPinML(pinSeg);

                    // 4. Close switches HF_CAL, HS_CAL, HS_LCL
                    VI100_DcvUtil::ConnectKelvinSwitches(iPinSeg, VI100_DcvUtil::HS_LCL, VI100_DcvUtil::CONNECT);                    
                    VI100_DcvUtil::ConnectChannelSwitches(iPinSeg, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL, VI100_DcvUtil::CONNECT);
                    connectThctlResistor(thctlSlotNum, false);

                    // 5-8. THCTL FIMV and datalog close loop
                    testId = chanRlyInfoVec[1].testId;
                    dLogMsg.str("");
                    dLogMsg << "Close Loop : " << chanRlyInfoVec[1].rlyIdx << std::endl;
                    DlogThctlFIMV(/*rlyStatus*/true, slot, chan, chanRlyInfoVec[1], dLogMsg.str().c_str(), testId);
                    connectThctlResistor(thctlSlotNum, true);

                    // Channel level initialize: Open HF_CAL, HS_CAL, HS_LCL
                    VI100_DcvUtil::ConnectChannelSwitches(iPinSeg, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL, VI100_DcvUtil::DISCONNECT);
                    VI100_DcvUtil::ConnectKelvinSwitches(iPinSeg, VI100_DcvUtil::HS_LCL, VI100_DcvUtil::DISCONNECT);
                } // Channel iterator
                // 9. Repeat 4-8 for all channels.
                
                // Segment level initialize
                VI100_DcvUtil::ConnectSegmentCalSwitches(oneIPinSeg, VI100_DcvUtil::SW_HF_LF, VI100_DcvUtil::DISCONNECT);
                VI100_DcvUtil::ConnectVI100CalResistor(oneIPinSeg, 0.5, VI100_DcvUtil::DISCONNECT, VI100_DcvUtil::HS_CAL_RLOAD);
            } // Segment iterator
            // Slot level initialize
            VI100_DcvUtil::ConnectCalBusToBackplane(iPinsPerSlot, VI100_DcvUtil::HF, VI100_DcvUtil::DISCONNECT);
        } // Slot iterator
        connectThctlResistor(thctlSlotNum, false);

        g_pmu->force( // g_pmu initialize
            /*slot*/      thctlSlotNum,
            /*channel*/   1,
            /*voltage*/   0.0,
            /*vrange*/    VI100_DcvUtil::r10V,
            /*current*/   0.0,
            /*irange*/    VI100_DcvUtil::r500nA,
            /*ForceMode*/ DcvPmu::ForceCurrent );
    } // Cage iterator
    return testPassed;
}
// -----------------------------------------------------------------------

// Close all switches, wait 500uS, force 40uA, wait 50uS, measure V (1.47V), 
// open LS_CAL, wait 500us, measure V (5.5V), 
// close LS_CAL, open HS_LS, wait 500us, measure V (5.5V), reset all switches
bool VI100_InternalSwitchChk::TestChannelRlyForm3(const utl_IPinML& iPins)
{
    PinML      viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    bool testPassed(true);
    int  testId(0);
    std::stringstream dLogMsg;

    // Iterate over cages
    PinGroupFilter filtGrpBy1(viAiPins, 1); // Grap every channel
    CageIPinMLMap  cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
    for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {

        utl_IPinML iPinsPerCage = ((*cageItr).second); // This contains all the selected pins for this cage
        PinML      pinsPerCage  = UTL_GetPinMLFromPgid(iPinsPerCage.GetPgid());

        int thctlSlotNum = FIRST_THCTL_SLOT;
        int const cageNum((*cageItr).first);
        if (cageNum==1)
            thctlSlotNum = SECOND_THCTL_SLOT;
        
        // 1. Open all resistors switches, segment switches, and channel switches before running any of the tests.
        VI100_DcvUtil::DisconnectAllTestSwitches(iPinsPerCage, thctlSlotNum);

        g_pmu->init(thctlSlotNum); // Initialize
        if(!g_pmu->is_pmu_calibrated(thctlSlotNum))
            std::cout << "WARNING: THCTL PMU is not calibrated! results may be inaccurate" << std::endl;

        // 2. Set all channels to FI 0A and Vclamp to 5.5V.
        VI.ForceI(pinsPerCage, 0.0);
        VI.Gate(pinsPerCage,VI_GATE_OFF_HIZ); 
        VI.SetClampsV(pinsPerCage, 5.5, 0.0);

        // 3.  Close all switches of PathConnect and MeasureConnection
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MHF_BHF_N", true); // K5. MeasureConnection(MHF_BHF, MLF_GND)
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MLF_GND_N", true); // K8
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "IHF_BHF", true);     // K17. PathConnect(IHF_BHF)
        connectThctlResistor(thctlSlotNum, true);
        
        // Iterate over slots
        PinGroupFilter filtPinsPerSlot(iPinsPerCage, 1);
        SlotIPinMLMap  slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());
        int cageFlag(0);
        for (SlotIPinMLMap::iterator slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr) {
            int vecIdx(3);
            if(cageFlag == 0) {
                g_pmu->force( // Exceute g_pmu forceI in advance. Because same iForce value$
                /*slot*/      thctlSlotNum,
                /*channel*/   1,
                /*voltage*/   chanRlyInfoVec[vecIdx].expOpMeasV,
                /*vrange*/    VI100_DcvUtil::r10V,
                /*current*/   chanRlyInfoVec[vecIdx].iForce,
                /*irange*/    chanRlyInfoVec[vecIdx].iRange,
                /*ForceMode*/ DcvPmu::ForceCurrent);
                cageFlag++;
            }
            utl_IPinML iPinsPerSlot = ((*slotItr).second); // this contains all the pins for this slot
            PinML      pinsPerSlot  = UTL_GetPinMLFromPgid(iPinsPerSlot.GetPgid());

            // Close PathConnect: BHF_SHF in Slot-leval (step3)
            VI100_DcvUtil::ConnectCalBusToBackplane(iPinsPerSlot, VI100_DcvUtil::HF, VI100_DcvUtil::CONNECT);

            // Iterate over segments: one pin per segment
            PinML      onePinPerSeg;
            utl_IPinML oneIPinPerSeg;
            VI100_DcvUtil::getOnePinPerSegment(iPinsPerSlot, onePinPerSeg, oneIPinPerSeg);
            for (utl_IPinMLIter iPinsSegIter = oneIPinPerSeg.Begin(); !iPinsSegIter.End(); ++iPinsSegIter) {
                
                int chan = (*iPinsSegIter).GetBoardChannel() + 1; // VI100 start from 1

                PinML      onePinSeg = UTL_GetPinMLFromPgid((*iPinsSegIter).GetPgid());
                utl_IPinML oneIPinSeg = UTL_GetInternalPinML(onePinSeg);

                // Close PathConnect: HF_LF_CAL and Rload LS_CAL Gang 1A in segment level (step3)
                VI100_DcvUtil::ConnectSegmentCalSwitches(oneIPinSeg, VI100_DcvUtil::SW_HF_LF, VI100_DcvUtil::CONNECT);
                VI100_DcvUtil::ConnectVI100CalResistor(oneIPinSeg, 0.5, VI100_DcvUtil::CONNECT, VI100_DcvUtil::HS_LS_MUX);

                // Iterator over channel
                PinML      pinsPerSeg;
                utl_IPinML iPinsPerSeg;
                VI100_DcvUtil::GetAPinsSegment(iPinsPerSlot, pinsPerSeg, iPinsPerSeg, chan);

                utl_IPinMLIter iPinsChanIter = iPinsPerSeg.Begin();
                for ( ; !iPinsChanIter.End(); ++iPinsChanIter) {

                    int slot = (*iPinsChanIter).GetBoardSlot();
                    int chan = (*iPinsChanIter).GetBoardChannel() + 1; // VI100 start from 1

                    PinML      pinSeg = UTL_GetPinMLFromPgid((*iPinsChanIter).GetPgid());
                    utl_IPinML iPinSeg = UTL_GetInternalPinML(pinSeg);

                    // 4. Close channel switches HF_CAL, LS_CAL. Close Kelvin switches HS_LCL, HS_LS
                    int KelvinRly = VI100_DcvUtil::HS_LCL | VI100_DcvUtil::HS_LS;
                    VI100_DcvUtil::ConnectKelvinSwitches(iPinSeg, KelvinRly, VI100_DcvUtil::CONNECT);
                    int chanRly = VI100_DcvUtil::HF_CAL | VI100_DcvUtil::LS_CAL;
                    VI100_DcvUtil::ConnectChannelSwitches(iPinSeg, chanRly, VI100_DcvUtil::CONNECT);
                    connectThctlResistor(thctlSlotNum, false);

                    // 5-8. THCTL FIMV and datalog close loop
                    testId = chanRlyInfoVec[vecIdx].testId;
                    dLogMsg.str("");
                    dLogMsg << "Close Loop : " << chanRlyInfoVec[vecIdx].rlyIdx << std::endl;
                    DlogThctlFIMV(/*rlyStatus*/true, slot, chan, chanRlyInfoVec[vecIdx], dLogMsg.str().c_str(), testId);

                    // 9. Open LS_CAL.
                    VI100_DcvUtil::ConnectChannelSwitches(iPinSeg,VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);

                    // 10-11  THCTL FIMV and datalog HS_CAL open
                    testId = chanRlyInfoVec[vecIdx].testId + 1000;
                    dLogMsg.str("");
                    dLogMsg << "Open LS_CAL" << std::endl;
                    DlogThctlFIMV(/*rlyStatus*/false, slot, chan, chanRlyInfoVec[vecIdx], dLogMsg.str().c_str(), testId);

                    //12. Open HS_LS and close LS_CAL.
                    VI100_DcvUtil::ConnectKelvinSwitches(iPinSeg, VI100_DcvUtil::HS_LS, VI100_DcvUtil::DISCONNECT);
                    VI100_DcvUtil::ConnectChannelSwitches(iPinSeg, VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);

                    // 13-14. THCTL FIMV and datalog HF_CAL open
                    testId = chanRlyInfoVec[vecIdx].testId + 2000;
                    dLogMsg.str("");
                    dLogMsg << "Open HS_LS" << std::endl;
                    DlogThctlFIMV(/*rlyStatus*/false, slot, chan, chanRlyInfoVec[vecIdx], dLogMsg.str().c_str(), testId);
                    connectThctlResistor(thctlSlotNum, true);
                    
                    // Channel level initialize
                    VI100_DcvUtil::ConnectChannelSwitches(iPinSeg, chanRly, VI100_DcvUtil::DISCONNECT);
                    VI100_DcvUtil::ConnectKelvinSwitches(iPinSeg, KelvinRly, VI100_DcvUtil::DISCONNECT);
                } // Channel iterator
                //15. Repeat 4-14 for all channels.
                
                // Segment level initialize: Open HF_LF_CAL, Rload LS_CAL Gang 1A
                VI100_DcvUtil::ConnectSegmentCalSwitches(oneIPinSeg, VI100_DcvUtil::SW_HF_LF, VI100_DcvUtil::DISCONNECT);
                VI100_DcvUtil::ConnectVI100CalResistor(oneIPinSeg, 0.5, VI100_DcvUtil::DISCONNECT, VI100_DcvUtil::HS_LS_MUX);
            } // Segment iterator
            // Slot level initialize
            VI100_DcvUtil::ConnectCalBusToBackplane(iPinsPerSlot, VI100_DcvUtil::HF, VI100_DcvUtil::DISCONNECT);
        } // Slot iterator
        connectThctlResistor(thctlSlotNum, false);

        g_pmu->force( // g_pmu initialize
            /*slot*/      thctlSlotNum,
            /*channel*/   1,
            /*voltage*/   0.0,
            /*vrange*/    VI100_DcvUtil::r10V,
            /*current*/   0.0,
            /*irange*/    VI100_DcvUtil::r500nA,
            /*ForceMode*/ DcvPmu::ForceCurrent );
    } // Cage iterator
    return testPassed;
}
// -----------------------------------------------------------------------

// Close all switches, wait 500uS, force 40uA, wait 50uS, measure V (2.27V), 
// open LS_GND, wait 50us, measure V (5.5V), reset all switches
bool VI100_InternalSwitchChk::TestChannelRlyForm4(const utl_IPinML& iPins)
{
    PinML      viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    bool testPassed(true);
    int  testId(0);
    std::stringstream dLogMsg;

    // Iterate over cages
    PinGroupFilter filtGrpBy1(viAiPins, 1); // Grap every channel
    CageIPinMLMap  cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
    for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {

        utl_IPinML iPinsPerCage = ((*cageItr).second); // This contains all the selected pins for this cage
        PinML      pinsPerCage  = UTL_GetPinMLFromPgid(iPinsPerCage.GetPgid());

        int thctlSlotNum = FIRST_THCTL_SLOT;
        int const cageNum((*cageItr).first);
        if (cageNum==1)
            thctlSlotNum = SECOND_THCTL_SLOT;

        // 1. Open all resistors switches, segment switches, and channel switches before running any of the tests.
        VI100_DcvUtil::DisconnectAllTestSwitches(iPinsPerCage, thctlSlotNum);

        g_pmu->init(thctlSlotNum); // Initialize
        if(!g_pmu->is_pmu_calibrated(thctlSlotNum))
            std::cout << "WARNING: THCTL PMU is not calibrated! results may be inaccurate" << std::endl;

        g_pmu->force( // Exceute g_pmu forceI in advance. Because same iForce value$
            /*slot*/      thctlSlotNum,
            /*channel*/   1,
            /*voltage*/   chanRlyInfoVec[4].expOpMeasV,
            /*vrange*/    VI100_DcvUtil::r10V,
            /*current*/   chanRlyInfoVec[4].iForce,
            /*irange*/    chanRlyInfoVec[4].iRange,
            /*ForceMode*/ DcvPmu::ForceCurrent);

        // 2. Set all channels to FI 0A and Vclamp to 5.5V.
        VI.ForceI(pinsPerCage, 0.0);
        VI.Gate(pinsPerCage,VI_GATE_OFF_HIZ); 
        VI.SetClampsV(pinsPerCage, 5.5, 0.0);

        // 3.  Close all switches of PathConnect and MeasureConnection
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MHF_BHF_N", true); // K5. MeasureConnection(MHF_BHF, MLF_GND)
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MLF_GND_N", true); // K8
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "IHF_BHF", true);     // K17. PathConnect(IHF_BHF)
        connectThctlResistor(thctlSlotNum, true);
        
        // Iterate over slots
        PinGroupFilter filtPinsPerSlot(iPinsPerCage, 1);
        SlotIPinMLMap  slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());
        for (SlotIPinMLMap::iterator slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr) {

            utl_IPinML iPinsPerSlot = ((*slotItr).second); // this contains all the pins for this slot
            PinML      pinsPerSlot  = UTL_GetPinMLFromPgid(iPinsPerSlot.GetPgid());

            // Close PathConnect: BHF_SHF in Slot-leval (step3)
            VI100_DcvUtil::ConnectCalBusToBackplane(iPinsPerSlot, VI100_DcvUtil::HF, VI100_DcvUtil::CONNECT);

            // Iterate over segments: one pin per segment
            PinML      onePinPerSeg;
            utl_IPinML oneIPinPerSeg;
            VI100_DcvUtil::getOnePinPerSegment(iPinsPerSlot, onePinPerSeg, oneIPinPerSeg);
            for (utl_IPinMLIter iPinsSegIter = oneIPinPerSeg.Begin(); !iPinsSegIter.End(); ++iPinsSegIter) {
                
                int chan = (*iPinsSegIter).GetBoardChannel() + 1; // VI100 start from 1

                PinML      onePinSeg = UTL_GetPinMLFromPgid((*iPinsSegIter).GetPgid());
                utl_IPinML oneIPinSeg = UTL_GetInternalPinML(onePinSeg);

                // Close PathConnect: HF_LF_CAL in segment level (step3)
                VI100_DcvUtil::ConnectSegmentCalSwitches(oneIPinSeg, VI100_DcvUtil::SW_HF_LF, VI100_DcvUtil::CONNECT);

                // Iterator over channel
                PinML      pinsPerSeg;
                utl_IPinML iPinsPerSeg;
                VI100_DcvUtil::GetAPinsSegment(iPinsPerSlot, pinsPerSeg, iPinsPerSeg, chan);

                utl_IPinMLIter iPinsChanIter = iPinsPerSeg.Begin();
                for ( ; !iPinsChanIter.End(); ++iPinsChanIter) {

                    int slot = (*iPinsChanIter).GetBoardSlot();
                    int chan = (*iPinsChanIter).GetBoardChannel() + 1; // VI100 start from 1

                    PinML      pinSeg = UTL_GetPinMLFromPgid((*iPinsChanIter).GetPgid());
                    utl_IPinML iPinSeg = UTL_GetInternalPinML(pinSeg);

                    // 4. Close channel switches HF_CAL. Close Kelvin switches HS_LCL, HS_LS, LS_GND
                    VI100_DcvUtil::ConnectKelvinSwitches(iPinSeg, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::HS_LS | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
                    VI100_DcvUtil::ConnectChannelSwitches(iPinSeg, VI100_DcvUtil::HF_CAL, VI100_DcvUtil::CONNECT);
                    connectThctlResistor(thctlSlotNum, false);

                    // 5-8. THCTL FIMV and datalog close loop
                    testId = chanRlyInfoVec[4].testId;
                    dLogMsg.str("");
                    dLogMsg << "Close Loop : " << chanRlyInfoVec[4].rlyIdx << std::endl;
                    DlogThctlFIMV(/*rlyStatus*/true, slot, chan, chanRlyInfoVec[4], dLogMsg.str().c_str(), testId);

                    // 9. Open LS_GND.
                    VI100_DcvUtil::ConnectKelvinSwitches(iPinSeg,VI100_DcvUtil::LS_GND, VI100_DcvUtil::DISCONNECT);

                    // 10-11  THCTL FIMV and datalog LS_GND open
                    testId = chanRlyInfoVec[4].testId + 1000;
                    dLogMsg.str("");
                    dLogMsg << "Open LS_GND" << std::endl;
                    DlogThctlFIMV(/*rlyStatus*/false, slot, chan, chanRlyInfoVec[4], dLogMsg.str().c_str(), testId);
                    connectThctlResistor(thctlSlotNum, true);

                    // Channel level initialize: Open HF_CAL, HS_LCL, HS_LS, LS_GND
                    VI100_DcvUtil::ConnectChannelSwitches(iPinSeg, VI100_DcvUtil::HF_CAL, VI100_DcvUtil::DISCONNECT);
                    VI100_DcvUtil::ConnectKelvinSwitches(iPinSeg, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::HS_LS | VI100_DcvUtil::LS_GND, VI100_DcvUtil::DISCONNECT);
                } // Channel iterator
                //15. Repeat 4-14 for all channels.
                
                // Segment level initialize: Open HF_LF_CAL
                VI100_DcvUtil::ConnectSegmentCalSwitches(oneIPinSeg, VI100_DcvUtil::SW_HF_LF, VI100_DcvUtil::DISCONNECT);
            } // Segment iterator
            // Slot level initialize: Open BHF_SHF
            VI100_DcvUtil::ConnectCalBusToBackplane(iPinsPerSlot, VI100_DcvUtil::HF, VI100_DcvUtil::DISCONNECT);
        } // Slot iterator
        connectThctlResistor(thctlSlotNum, false);

        g_pmu->force( // g_pmu initialize
            /*slot*/      thctlSlotNum,
            /*channel*/   1,
            /*voltage*/   0.0,
            /*vrange*/    VI100_DcvUtil::r10V,
            /*current*/   0.0,
            /*irange*/    VI100_DcvUtil::r500nA,
            /*ForceMode*/ DcvPmu::ForceCurrent );
    } // Cage iterator
    return testPassed;
}

// -----------------------------------------------------------------------
// Per Channel to Cal Resource:
// Close all switches, wait 500uS, force 40uA, wait 1mS, measure V (1.548V),
// open HS_CLS, wait 500us, measure V (5.5V),
// reset all switches
bool VI100_InternalSwitchChk::TestChannelRlyForm5(const utl_IPinML& iPins)
{
    PinML      viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    VI.EnableAutomaticRails(viAPins);//TODO temporarily, it will remove later

    bool testPassed(true);
    int  testId(0);
    std::stringstream dLogMsg;

    // Iterate over cages
    PinGroupFilter filtGrpBy1(viAiPins, 1); // Grap every channel
    CageIPinMLMap  cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
    for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {

        utl_IPinML iPinsPerCage = ((*cageItr).second); // This contains all the selected pins for this cage
        PinML      pinsPerCage  = UTL_GetPinMLFromPgid(iPinsPerCage.GetPgid());

        int thctlSlotNum = FIRST_THCTL_SLOT;
        int const cageNum((*cageItr).first);
        if (cageNum==1)
            thctlSlotNum = SECOND_THCTL_SLOT;

        // 1. Open all resistors switches, segment switches, and channel switches before running any of the tests.
        VI100_DcvUtil::DisconnectAllTestSwitches(iPinsPerCage, thctlSlotNum);

        g_pmu->init(thctlSlotNum); // Initialize
        if(!g_pmu->is_pmu_calibrated(thctlSlotNum))
            std::cout << "WARNING: THCTL PMU is not calibrated! results may be inaccurate" << std::endl;
        
        // 2. Set all channels to FI 0A and Vclamp to 5.5V.
        VI.ForceI(pinsPerCage, 0.0);
        VI.Gate(pinsPerCage,VI_GATE_OFF_HIZ); 
        VI.SetClampsV(pinsPerCage, 5.5, 0.0);

        // 3.  Close all switches of PathConnect and MeasureConnection
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MHF_BHF_N", true); // K5. MeasureConnection(MHF_BHF, MLF_GND)
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MLF_GND_N", true); // K8
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "IHF_BHF", true);     // K17. PathConnect(IHF_BHF)
        connectThctlResistor(thctlSlotNum, true);
        
        // Iterate over slots
        PinGroupFilter filtPinsPerSlot(iPinsPerCage, 1);
        SlotIPinMLMap  slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());
        int cageFlag(0);
        for (SlotIPinMLMap::iterator slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr) {
            int vecIdx(6);
            if(cageFlag == 0) {
                g_pmu->force( // Exceute g_pmu forceI in advance. Because same iForce value
                /*slot*/      thctlSlotNum,
                /*channel*/   1,
                /*voltage*/   chanRlyInfoVec[vecIdx].expOpMeasV,
                /*vrange*/    VI100_DcvUtil::r10V,
                /*current*/   chanRlyInfoVec[vecIdx].iForce,
                /*irange*/    chanRlyInfoVec[vecIdx].iRange,
                /*ForceMode*/ DcvPmu::ForceCurrent);
                cageFlag++;
            }
            utl_IPinML iPinsPerSlot = ((*slotItr).second); // this contains all the pins for this slot
            PinML      pinsPerSlot  = UTL_GetPinMLFromPgid(iPinsPerSlot.GetPgid());

            // Close PathConnect: BHF_SHF in Slot-leval (step3)
            VI100_DcvUtil::ConnectCalBusToBackplane(iPinsPerSlot, VI100_DcvUtil::HF, VI100_DcvUtil::CONNECT);

            // Iterate over segments: one pin per segment
            PinML      onePinPerSeg;
            utl_IPinML oneIPinPerSeg;
            VI100_DcvUtil::getOnePinPerSegment(iPinsPerSlot, onePinPerSeg, oneIPinPerSeg);
            for (utl_IPinMLIter iPinsSegIter = oneIPinPerSeg.Begin(); !iPinsSegIter.End(); ++iPinsSegIter) {
                
                int chan = (*iPinsSegIter).GetBoardChannel() + 1; // VI100 start from 1

                PinML      onePinSeg = UTL_GetPinMLFromPgid((*iPinsSegIter).GetPgid());
                utl_IPinML oneIPinSeg = UTL_GetInternalPinML(onePinSeg);

                // Close PathConnect:HF_LF_CAL and Rload HS_CAL Gang 1A in segment level (step3)
                VI100_DcvUtil::ConnectSegmentCalSwitches(oneIPinSeg, VI100_DcvUtil::SW_HF_LF, VI100_DcvUtil::CONNECT);
                VI100_DcvUtil::ConnectVI100CalResistor(oneIPinSeg, 0.5, VI100_DcvUtil::CONNECT, VI100_DcvUtil::HS_CAL_RLOAD);

                // Iterator over channel
                PinML      pinsPerSeg;
                utl_IPinML iPinsPerSeg;
                VI100_DcvUtil::GetAPinsSegment(iPinsPerSlot, pinsPerSeg, iPinsPerSeg, chan);

                utl_IPinMLIter iPinsChanIter = iPinsPerSeg.Begin();
                for ( ; !iPinsChanIter.End(); ++iPinsChanIter) {

                    int slot = (*iPinsChanIter).GetBoardSlot();
                    int chan = (*iPinsChanIter).GetBoardChannel() + 1; // VI100 start from 1

                    PinML      pinSeg = UTL_GetPinMLFromPgid((*iPinsChanIter).GetPgid());
                    utl_IPinML iPinSeg = UTL_GetInternalPinML(pinSeg);

                    // 4. Close switches HF_CAL, HS_CAL
                    VI100_DcvUtil::ConnectKelvinSwitches(iPinSeg, VI100_DcvUtil::HS_LCL, VI100_DcvUtil::CONNECT);                    
                    VI100_DcvUtil::ConnectChannelSwitches(iPinSeg, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CLS, VI100_DcvUtil::CONNECT);
                    connectThctlResistor(thctlSlotNum, false);
                    
                    // 5-8. THCTL FIMV and datalog close loop
                    testId = chanRlyInfoVec[vecIdx].testId;
                    dLogMsg.str("");
                    dLogMsg << "Close Loop : " << chanRlyInfoVec[vecIdx].rlyIdx << std::endl;
                    DlogThctlFIMV(/*rlyStatus*/true, slot, chan, chanRlyInfoVec[vecIdx], dLogMsg.str().c_str(), testId);

                    // 9. Open HS_CLS.
                    VI100_DcvUtil::ConnectChannelSwitches(iPinSeg,VI100_DcvUtil::HS_CLS, VI100_DcvUtil::DISCONNECT);

                    // 10-11  THCTL FIMV and datalog HS_CAL open
                    testId = chanRlyInfoVec[vecIdx].testId + 1000;
                    dLogMsg.str("");
                    dLogMsg << "Open HS_CLS" << std::endl;
                    DlogThctlFIMV(/*rlyStatus*/false, slot, chan, chanRlyInfoVec[vecIdx], dLogMsg.str().c_str(), testId);
                    connectThctlResistor(thctlSlotNum, true);

                    // Channel level initialize: Open HF_CAL (HS_CAL is opened)
                    VI100_DcvUtil::ConnectChannelSwitches(iPinSeg, VI100_DcvUtil::HF_CAL, VI100_DcvUtil::DISCONNECT);
                    VI100_DcvUtil::ConnectKelvinSwitches(iPinSeg, VI100_DcvUtil::HS_LCL, VI100_DcvUtil::DISCONNECT);                  
                } // Channel iterator
                //15. Repeat 4-14 for all channels.
                
                // Segment level initialize: Open HF_LF_CAL. Open Rload HS_CAL Gang 1A 
                VI100_DcvUtil::ConnectSegmentCalSwitches(oneIPinSeg, VI100_DcvUtil::SW_HF_LF, VI100_DcvUtil::DISCONNECT);
                VI100_DcvUtil::ConnectVI100CalResistor(oneIPinSeg, 0.5, VI100_DcvUtil::DISCONNECT, VI100_DcvUtil::HS_CAL_RLOAD);
            } // Segment iterator
            // Slot level initialize: Open BHF_SHF
            VI100_DcvUtil::ConnectCalBusToBackplane(iPinsPerSlot, VI100_DcvUtil::HF, VI100_DcvUtil::DISCONNECT);
        } // Slot iterator
        connectThctlResistor(thctlSlotNum, false);

        g_pmu->force( // g_pmu initialize
            /*slot*/      thctlSlotNum,
            /*channel*/   1,
            /*voltage*/   0.0,
            /*vrange*/    VI100_DcvUtil::r10V,
            /*current*/   0.0,
            /*irange*/    VI100_DcvUtil::r500nA,
            /*ForceMode*/ DcvPmu::ForceCurrent );
    } // Cage iterator
    return testPassed;
}

// -----------------------------------------------------------------------

// Close all switches, wait 500uS, force 40uA, wait 1mS, measure V (4.142V), 
// open U129(CHS), wait 500us, measure V (5.5V), reset all switches, Return Vs+ to default(+1.5V)
bool VI100_InternalSwitchChk::TestChannelRlyForm6(const utl_IPinML& iPins)
{
    PinML      viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);

    bool testPassed(true);
    int  testId(0);
    std::stringstream dLogMsg;

    // Iterate over cages
    PinGroupFilter filtGrpBy1(viAiPins, 1); // Grap every channel
    CageIPinMLMap  cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
    for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {

        utl_IPinML iPinsPerCage = ((*cageItr).second); // This contains all the selected pins for this cage
        PinML      pinsPerCage  = UTL_GetPinMLFromPgid(iPinsPerCage.GetPgid());

        int thctlSlotNum = FIRST_THCTL_SLOT;
        int const cageNum((*cageItr).first);
        if (cageNum==1)
            thctlSlotNum = SECOND_THCTL_SLOT;

        // 1. Open all resistors switches, segment switches, and channel switches before running any of the tests.
        VI100_DcvUtil::DisconnectAllTestSwitches(iPinsPerCage, thctlSlotNum);

        g_pmu->init(thctlSlotNum); // Initialize
        if(!g_pmu->is_pmu_calibrated(thctlSlotNum))
            std::cout << "WARNING: THCTL PMU is not calibrated! results may be inaccurate" << std::endl;

        g_pmu->force( // Exceute g_pmu forceI in advance. Because same iForce value$
            /*slot*/      thctlSlotNum,
            /*channel*/   1,
            /*voltage*/   chanRlyInfoVec[7].expOpMeasV,
            /*vrange*/    VI100_DcvUtil::r10V,
            /*current*/   chanRlyInfoVec[7].iForce,
            /*irange*/    chanRlyInfoVec[7].iRange,
            /*ForceMode*/ DcvPmu::ForceCurrent);

        // 2. Set all channels to FI 0A and Vclamp to +/-1.5V (for rail setting).
        VI.ForceI(pinsPerCage, 0.0);
        VI.Gate(pinsPerCage,VI_GATE_OFF_HIZ); 
        VI.SetClampsV(pinsPerCage, 0.0, 0.0);

        // 3.  Close all switches of PathConnect and MeasureConnection
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MHF_BHF_N", true); // K5. MeasureConnection(MHF_BHF, MLF_GND)
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MLF_GND_N", true); // K8
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "IHF_BHF", true);     // K17. PathConnect(IHF_BHF)
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "R_BHS_BHF", true);   // K22. TestSegRloadForm2
        
        // Iterate over slots
        PinGroupFilter filtPinsPerSlot(iPinsPerCage, 1);
        SlotIPinMLMap  slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());
        for (SlotIPinMLMap::iterator slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr) {

            utl_IPinML iPinsPerSlot = ((*slotItr).second); // this contains all the pins for this slot
            PinML      pinsPerSlot  = UTL_GetPinMLFromPgid(iPinsPerSlot.GetPgid());

            // Close PathConnect: BHS_SHS in Slot-leval (step3)
            VI100_DcvUtil::ConnectCalBusToBackplane(iPinsPerSlot, VI100_DcvUtil::HS, VI100_DcvUtil::CONNECT);

            // Iterate over segments: one pin per segment
            PinML      onePinPerSeg;
            utl_IPinML oneIPinPerSeg;
            VI100_DcvUtil::getOnePinPerSegment(iPinsPerSlot, onePinPerSeg, oneIPinPerSeg);
            for (utl_IPinMLIter iPinsSegIter = oneIPinPerSeg.Begin(); !iPinsSegIter.End(); ++iPinsSegIter) {
                
                int chan = (*iPinsSegIter).GetBoardChannel() + 1; // VI100 start from 1

                PinML      onePinSeg = UTL_GetPinMLFromPgid((*iPinsSegIter).GetPgid());
                utl_IPinML oneIPinSeg = UTL_GetInternalPinML(onePinSeg);

                // Close PathConnect: HS_LS_CAL in segment level (step3)
                VI100_DcvUtil::ConnectSegmentCalSwitches(oneIPinSeg, VI100_DcvUtil::SW_HS_LS, VI100_DcvUtil::CONNECT);

                // Iterator over channel
                PinML      pinsPerSeg;
                utl_IPinML iPinsPerSeg;
                VI100_DcvUtil::GetAPinsSegment(iPinsPerSlot, pinsPerSeg, iPinsPerSeg, chan);

                utl_IPinMLIter iPinsChanIter = iPinsPerSeg.Begin();
                for ( ; !iPinsChanIter.End(); ++iPinsChanIter) {

                    int slot = (*iPinsChanIter).GetBoardSlot();
                    int chan = (*iPinsChanIter).GetBoardChannel() + 1; // VI100 start from 1

                    PinML      pinSeg = UTL_GetPinMLFromPgid((*iPinsChanIter).GetPgid());
                    utl_IPinML iPinSeg = UTL_GetInternalPinML(pinSeg);

                    // 4. Open Kelvin switches HS_LCL, LS_GND
                    VI100_DcvUtil::ConnectKelvinSwitches(iPinSeg, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
                    VI100_DcvUtil::ConnectVI100CalResistor(oneIPinSeg, 0.5, VI100_DcvUtil::CONNECT, VI100_DcvUtil::HS_LS_MUX);
                    VI100_DcvUtil::ConnectVI100CalResistor(oneIPinSeg, 0.5, VI100_DcvUtil::DISCONNECT, VI100_DcvUtil::HF_CAL_RLOAD);
                    VI100_DcvUtil::ConnectVI100CalResistor(oneIPinSeg, 0.5, VI100_DcvUtil::DISCONNECT, VI100_DcvUtil::HS_CAL_RLOAD);
                    // rail relay
                    int wData(0);
                    for (Core::SegmentRsrcIter segItr(oneIPinSeg.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
                        reg.setResource(*segItr);
                        wData = RAIL_CSR_RAIL_CAL_EN_WE | RAIL_CSR_RAIL_CAL_EN;
                        reg.write(RAIL_CSR, wData);
                        wData = XADC_CSR_DBG_AMUX_WE | XADC_CSR_DBG_AMUX_EN | (4 << XADC_CSR_DBG_AMUX_OFFSET);
                        reg.write(XADC_CSR, wData);
                    }
                    VI.SetClampsV(onePinSeg, 5.5, 0.0);

                    // 5-8. THCTL FIMV and datalog close loop
                    testId = chanRlyInfoVec[7].testId;
                    dLogMsg.str("");
                    dLogMsg << "Close Loop : " << chanRlyInfoVec[7].rlyIdx << std::endl;
                    DlogThctlFIMV(/*rlyStatus*/true, slot, chan, chanRlyInfoVec[7], dLogMsg.str().c_str(), testId);

                    // 9. Open rail relay (U129).
                    //Open rail relay
                    for (Core::SegmentRsrcIter segItr(oneIPinSeg.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
                        reg.setResource(*segItr);
                        wData = RAIL_CSR_RAIL_CAL_EN_WE;
                        reg.write(RAIL_CSR, wData);
                    }

                    // 10-11  THCTL FIMV and datalog rail relay (U129) open
                    testId = chanRlyInfoVec[7].testId + 1000;
                    dLogMsg.str("");
                    dLogMsg << "Open " << chanRlyInfoVec[7].rlyIdx << std::endl;
                    DlogThctlFIMV(/*rlyStatus*/false, slot, chan, chanRlyInfoVec[7], dLogMsg.str().c_str(), testId);

                    // Channel level initialize
                    for (Core::SegmentRsrcIter segItr(oneIPinSeg.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
                        reg.setResource(*segItr);
                        wData = RAIL_CSR_RAIL_CAL_EN_WE;
                        reg.write(RAIL_CSR, wData);
                        // Reset Mux override
                        wData = XADC_CSR_DBG_AMUX_WE;
                        reg.write(XADC_CSR, wData);
                    }
                    VI100_DcvUtil::ConnectVI100CalResistor(oneIPinSeg, 0.5, VI100_DcvUtil::DISCONNECT, VI100_DcvUtil::HF_CAL_RLOAD);
                    VI100_DcvUtil::ConnectVI100CalResistor(oneIPinSeg, 0.5, VI100_DcvUtil::DISCONNECT, VI100_DcvUtil::HS_CAL_RLOAD);
                    VI100_DcvUtil::ConnectVI100CalResistor(oneIPinSeg, 0.5, VI100_DcvUtil::CONNECT, VI100_DcvUtil::HS_LS_MUX);
                } // Channel iterator
                //15. Repeat 4-14 for all channels.
                
                // Segment level initialize: Open HS_LS_CAL
                VI100_DcvUtil::ConnectSegmentCalSwitches(oneIPinSeg, VI100_DcvUtil::SW_HS_LS, VI100_DcvUtil::DISCONNECT);
            } // Segment iterator
            // Slot level initialize: Open BHS_SHS
            VI100_DcvUtil::ConnectCalBusToBackplane(iPinsPerSlot, VI100_DcvUtil::HS, VI100_DcvUtil::DISCONNECT);
        } // Slot iterator
        VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "R_BHS_BHF", false);   // K22. TestSegRloadForm2

        g_pmu->force( // g_pmu initialize
            /*slot*/      thctlSlotNum,
            /*channel*/   1,
            /*voltage*/   0.0,
            /*vrange*/    VI100_DcvUtil::r10V,
            /*current*/   0.0,
            /*irange*/    VI100_DcvUtil::r500nA,
            /*ForceMode*/ DcvPmu::ForceCurrent );
    } // Cage iterator
    return testPassed;
}
// -----------------------------------------------------------------------

// Close all switches, wait 500uS, force 100mA, wait 1mS, measure V (<100mV), 
// Force:0A, open HF_CAL, wait 500mS, Force 100mA, measure V(5.5V), Force:0A, reset switches
bool VI100_InternalSwitchChk::TestHFCalRly(const utl_IPinML& iPins)
{
    PinML      viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    bool testPassed(true);
    int  testId(0);
    std::stringstream dLogMsg;

    // Iterate over cages
    PinGroupFilter filtGrpBy1(viAiPins, 1); // Grap every channel
    CageIPinMLMap  cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
    for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {

        utl_IPinML iPinsPerCage = ((*cageItr).second); // This contains all the selected pins for this cage
        PinML      pinsPerCage  = UTL_GetPinMLFromPgid(iPinsPerCage.GetPgid());

        int thctlSlotNum = FIRST_THCTL_SLOT;
        int const cageNum((*cageItr).first);
        if (cageNum==1)
            thctlSlotNum = SECOND_THCTL_SLOT;

        // Open all resistors switches, segment switches, and channel switches before running any of the tests.
        VI100_DcvUtil::DisconnectAllTestSwitches(iPinsPerCage, thctlSlotNum);

        g_pmu->init(thctlSlotNum); // Initialize
        if(!g_pmu->is_pmu_calibrated(thctlSlotNum))
            std::cout << "WARNING: THCTL PMU is not calibrated! results may be inaccurate" << std::endl;

        g_pmu->force( // Exceute g_pmu forceI in advance. Because same iForce value$
            /*slot*/      thctlSlotNum,
            /*channel*/   1,
            /*voltage*/   chanRlyInfoVec[8].expOpMeasV,
            /*vrange*/    VI100_DcvUtil::r10V,
            /*current*/   chanRlyInfoVec[8].iForce,
            /*irange*/    chanRlyInfoVec[8].iRange,
            /*ForceMode*/ DcvPmu::ForceCurrent);

        // Set all channels to FI 0A and Vclamp to 5.5V.
        VI.SetClampsV(pinsPerCage, VI100_DcvUtil::r1p25V, -VI100_DcvUtil::r1p25V);
        VI.ForceV(pinsPerCage, 0.0);
        VI.Gate(pinsPerCage, VI_GATE_OFF_LOZ);
        VI.SetMeasureIRange(pinsPerCage, VI100_DcvUtil::r500mA);
        VI.SetClampsI(pinsPerCage, VI100_DcvUtil::r500mA, -VI100_DcvUtil::r500mA);

        // Close all switches of PathConnect and MeasureConnection
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MHF_BHF_N", true); // K5. MeasureConnection(MHF_BHF, MLF_GND)
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MLF_GND_N", true); // K8
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "IHF_BHF", true);     // K17. PathConnect(IHF_BHF)
        connectThctlResistor(thctlSlotNum, true);
        
        // Iterate over slots
        PinGroupFilter filtPinsPerSlot(iPinsPerCage, 1);
        SlotIPinMLMap  slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());
        for (SlotIPinMLMap::iterator slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr) {

            utl_IPinML iPinsPerSlot = ((*slotItr).second); // this contains all the pins for this slot
            PinML      pinsPerSlot  = UTL_GetPinMLFromPgid(iPinsPerSlot.GetPgid());

            // Close PathConnect: BHF_SHF in Slot-leval
            VI100_DcvUtil::ConnectCalBusToBackplane(iPinsPerSlot, VI100_DcvUtil::HF, VI100_DcvUtil::CONNECT);

            // Iterate over segments: one pin per segment
            PinML      onePinPerSeg;
            utl_IPinML oneIPinPerSeg;
            VI100_DcvUtil::getOnePinPerSegment(iPinsPerSlot, onePinPerSeg, oneIPinPerSeg);
            for (utl_IPinMLIter iPinsSegIter = oneIPinPerSeg.Begin(); !iPinsSegIter.End(); ++iPinsSegIter) {
                
                int chan = (*iPinsSegIter).GetBoardChannel() + 1; // VI100 start from 1

                PinML      onePinSeg = UTL_GetPinMLFromPgid((*iPinsSegIter).GetPgid());
                utl_IPinML oneIPinSeg = UTL_GetInternalPinML(onePinSeg);

                // Close PathConnect: HF_LF_CAL in segment level
                VI100_DcvUtil::ConnectSegmentCalSwitches(oneIPinSeg, VI100_DcvUtil::SW_HF_LF, VI100_DcvUtil::CONNECT);

                // Iterator over channel
                PinML      pinsPerSeg;
                utl_IPinML iPinsPerSeg;
                VI100_DcvUtil::GetAPinsSegment(iPinsPerSlot, pinsPerSeg, iPinsPerSeg, chan);

                utl_IPinMLIter iPinsChanIter = iPinsPerSeg.Begin();
                for ( ; !iPinsChanIter.End(); ++iPinsChanIter) {

                    int slot = (*iPinsChanIter).GetBoardSlot();
                    int chan = (*iPinsChanIter).GetBoardChannel() + 1; // VI100 start from 1

                    PinML      pinSeg = UTL_GetPinMLFromPgid((*iPinsChanIter).GetPgid());
                    utl_IPinML iPinSeg = UTL_GetInternalPinML(pinSeg);

                    // Set IClamps and IRange to 500nA to avoid triggering hot-switches on the connect to calbus
                    VI.SetClampsI(pinsPerCage, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                    VI.SetMeasureIRange(pinsPerCage, VI100_DcvUtil::r500nA);
;                    
                    VI100_DcvUtil::ConnectChannelSwitches(iPinSeg, VI100_DcvUtil::HF_CAL, VI100_DcvUtil::CONNECT);
                    connectThctlResistor(thctlSlotNum, false);
                    VI.SetMeasureIRange(pinsPerCage, VI100_DcvUtil::r500mA);
                    VI.SetClampsI(pinsPerCage, VI100_DcvUtil::r500mA, -VI100_DcvUtil::r500mA);       
                    VI.Gate(pinsPerCage, VI_GATE_ON);

                    // THCTL FIMV and datalog close loop
                    testId = chanRlyInfoVec[8].testId;
                    dLogMsg.str("");
                    dLogMsg << "Close Loop : " << chanRlyInfoVec[8].rlyIdx << std::endl;
                    DlogThctlFIMV(/*rlyStatus*/true, slot, chan, chanRlyInfoVec[8], dLogMsg.str().c_str(), testId);
                    g_pmu->force( // Set Thctl FI range to 10uA and FI value to 0uA. The subsequent DlogThctlFIMV will revert/update the THCTL settings.
                        /*slot*/      slot,
                        /*channel*/   1,
                        /*voltage*/   2.0,
                        /*vrange*/    VI100_DcvUtil::r10V,
                        /*current*/   0.0e-6,
                        /*irange*/    10.0e-6,
                        /*ForceMode*/ DcvPmu::ForceCurrent);

                    // Set IClamps and IRange to 500nA to avoid triggering hot-switches on the connect to calbus
                    VI.SetClampsI(pinsPerCage, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                    VI.SetMeasureIRange(pinsPerCage, VI100_DcvUtil::r500nA);
                    VI.Wait(pinSeg);
                    // Open HF_CAL.
                    VI100_DcvUtil::ConnectChannelSwitches(iPinSeg, VI100_DcvUtil::HF_CAL, VI100_DcvUtil::DISCONNECT);

                    // THCTL FIMV and datalog HF_CAL open
                    testId = chanRlyInfoVec[8].testId + 1000;
                    dLogMsg.str("");
                    dLogMsg << "Open HF_CAL" << std::endl;
                    DlogThctlFIMV(/*rlyStatus*/false, slot, chan, chanRlyInfoVec[8], dLogMsg.str().c_str(), testId);
                    connectThctlResistor(thctlSlotNum, true);
                    VI.Gate(pinsPerCage, VI_GATE_OFF_LOZ);

                    // Channel level initialize: Open HF_CAL, HS_LCL, HS_LS, LS_GND
                    VI100_DcvUtil::ConnectChannelSwitches(iPinSeg, VI100_DcvUtil::HF_CAL, VI100_DcvUtil::DISCONNECT);
                } // Channel iterator
                // Repeat all channels.
                
                // Segment level initialize: Open HF_LF_CAL
                VI100_DcvUtil::ConnectSegmentCalSwitches(oneIPinSeg, VI100_DcvUtil::SW_HF_LF, VI100_DcvUtil::DISCONNECT);
            } // Segment iterator
            // Slot level initialize: Open BHF_SHF
            VI100_DcvUtil::ConnectCalBusToBackplane(iPinsPerSlot, VI100_DcvUtil::HF, VI100_DcvUtil::DISCONNECT);
        } // Slot iterator
        connectThctlResistor(thctlSlotNum, false);
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MHF_BHF_N", false); // K5. MeasureConnection(MHF_BHF, MLF_GND)
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MLF_GND_N", false); // K8
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "IHF_BHF", false);     // K17. PathConnect(IHF_BHF)
        VI.SetMeasureIRange(pinsPerCage, VI100_DcvUtil::r5mA);
        VI.SetClampsI(pinsPerCage, VI100_DcvUtil::r5mA, -VI100_DcvUtil::r5mA);

        g_pmu->force( // g_pmu initialize
            /*slot*/      thctlSlotNum,
            /*channel*/   1,
            /*voltage*/   0.0,
            /*vrange*/    VI100_DcvUtil::r10V,
            /*current*/   0.0,
            /*irange*/    VI100_DcvUtil::r500nA,
            /*ForceMode*/ DcvPmu::ForceCurrent );
    } // Cage iterator
    return testPassed;
}
// -----------------------------------------------------------------------

// Close all switches, wait 500uS, force 1mA, wait 1mS, measure V (180mV), 
// Force:0A, open HS_CAL, wait 500mS, Force 1mA, measure V(5.5V), Force:0A, reset switches
bool VI100_InternalSwitchChk::TestHSCalRly(const utl_IPinML& iPins)
{
    PinML      viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    bool testPassed(true);
    int  testId(0);
    std::stringstream dLogMsg;

    // Iterate over cages
    PinGroupFilter filtGrpBy1(viAiPins, 1); // Grap every channel
    CageIPinMLMap  cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
    for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {

        utl_IPinML iPinsPerCage = ((*cageItr).second); // This contains all the selected pins for this cage
        PinML      pinsPerCage  = UTL_GetPinMLFromPgid(iPinsPerCage.GetPgid());

        int thctlSlotNum = FIRST_THCTL_SLOT;
        int const cageNum((*cageItr).first);
        if (cageNum==1)
            thctlSlotNum = SECOND_THCTL_SLOT;

        // Open all resistors switches, segment switches, and channel switches before running any of the tests.
        VI100_DcvUtil::DisconnectAllTestSwitches(iPinsPerCage, thctlSlotNum);

        g_pmu->init(thctlSlotNum); // Initialize
        if(!g_pmu->is_pmu_calibrated(thctlSlotNum))
            std::cout << "WARNING: THCTL PMU is not calibrated! results may be inaccurate" << std::endl;

        g_pmu->force( // Exceute g_pmu forceI in advance. Because same iForce value$
            /*slot*/      thctlSlotNum,
            /*channel*/   1,
            /*voltage*/   chanRlyInfoVec[9].expOpMeasV,
            /*vrange*/    VI100_DcvUtil::r10V,
            /*current*/   chanRlyInfoVec[9].iForce,
            /*irange*/    chanRlyInfoVec[9].iRange,
            /*ForceMode*/ DcvPmu::ForceCurrent);

        // Set all channels to FI 0A and Vclamp to 5.5V.
        VI.SetClampsV(pinsPerCage, 0.0, 0.0);
        VI.ForceI(pinsPerCage, 0.0);
        VI.Gate(pinsPerCage,VI_GATE_OFF_HIZ);

        // Close all switches of PathConnect and MeasureConnection
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MHF_BHF_N", true); // K5. MeasureConnection(MHF_BHF, MLF_GND)
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MLF_GND_N", true); // K8
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "IHF_BHF", true);     // K17. PathConnect(IHF_BHF)
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "R_BHS_BHF", true);   // K22. TestSegRloadForm2
        connectThctlResistor(thctlSlotNum, true);
        
        // Iterate over slots
        PinGroupFilter filtPinsPerSlot(iPinsPerCage, 1);
        SlotIPinMLMap  slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());
        for (SlotIPinMLMap::iterator slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr) {

            utl_IPinML iPinsPerSlot = ((*slotItr).second); // this contains all the pins for this slot
            PinML      pinsPerSlot  = UTL_GetPinMLFromPgid(iPinsPerSlot.GetPgid());

            // Close PathConnect: BHS_SHS in Slot-leval
            VI100_DcvUtil::ConnectCalBusToBackplane(iPinsPerSlot, VI100_DcvUtil::HS, VI100_DcvUtil::CONNECT);

            // Iterate over segments: one pin per segment
            PinML      onePinPerSeg;
            utl_IPinML oneIPinPerSeg;
            VI100_DcvUtil::getOnePinPerSegment(iPinsPerSlot, onePinPerSeg, oneIPinPerSeg);
            for (utl_IPinMLIter iPinsSegIter = oneIPinPerSeg.Begin(); !iPinsSegIter.End(); ++iPinsSegIter) {
                
                int chan = (*iPinsSegIter).GetBoardChannel() + 1; // VI100 start from 1

                PinML      onePinSeg = UTL_GetPinMLFromPgid((*iPinsSegIter).GetPgid());
                utl_IPinML oneIPinSeg = UTL_GetInternalPinML(onePinSeg);

                // Close PathConnect: SW_HS_LS in segment level
                VI100_DcvUtil::ConnectSegmentCalSwitches(oneIPinSeg, VI100_DcvUtil::SW_HS_LS, VI100_DcvUtil::CONNECT);

                // Iterator over channel
                PinML      pinsPerSeg;
                utl_IPinML iPinsPerSeg;
                VI100_DcvUtil::GetAPinsSegment(iPinsPerSlot, pinsPerSeg, iPinsPerSeg, chan);

                utl_IPinMLIter iPinsChanIter = iPinsPerSeg.Begin();
                for ( ; !iPinsChanIter.End(); ++iPinsChanIter) {

                    int slot = (*iPinsChanIter).GetBoardSlot();
                    int chan = (*iPinsChanIter).GetBoardChannel() + 1; // VI100 start from 1

                    PinML      pinSeg = UTL_GetPinMLFromPgid((*iPinsChanIter).GetPgid());
                    utl_IPinML iPinSeg = UTL_GetInternalPinML(pinSeg);

                    VI100_DcvUtil::ConnectChannelSwitches(iPinSeg, VI100_DcvUtil::HS_CAL | VI100_DcvUtil::HS_CLS, VI100_DcvUtil::CONNECT);
                    connectThctlResistor(thctlSlotNum, false);

                    // THCTL FIMV and datalog close loop
                    testId = chanRlyInfoVec[9].testId;
                    dLogMsg.str("");
                    dLogMsg << "Close Loop : " << chanRlyInfoVec[9].rlyIdx << std::endl;
                    DlogThctlFIMV(/*rlyStatus*/true, slot, chan, chanRlyInfoVec[9], dLogMsg.str().c_str(), testId);

                    // Open HS_CAL.
                    VI100_DcvUtil::ConnectChannelSwitches(iPinSeg, VI100_DcvUtil::HS_CAL, VI100_DcvUtil::DISCONNECT);

                    // THCTL FIMV and datalog HS_CAL open
                    testId = chanRlyInfoVec[9].testId + 1000;
                    dLogMsg.str("");
                    dLogMsg << "Open HS_CAL" << std::endl;
                    DlogThctlFIMV(/*rlyStatus*/false, slot, chan, chanRlyInfoVec[9], dLogMsg.str().c_str(), testId);
                    connectThctlResistor(thctlSlotNum, true);

                    // Channel level initialize: Open HS_CAL
                    VI100_DcvUtil::ConnectChannelSwitches(iPinSeg, VI100_DcvUtil::HS_CAL | VI100_DcvUtil::HS_CLS, VI100_DcvUtil::DISCONNECT);
                } // Channel iterator
                // Repeat all channels.
                
                // Segment level initialize: Open SW_HS_LS
                VI100_DcvUtil::ConnectSegmentCalSwitches(oneIPinSeg, VI100_DcvUtil::SW_HS_LS, VI100_DcvUtil::DISCONNECT);
            } // Segment iterator
            // Slot level initialize: Open BHS_SHS
            VI100_DcvUtil::ConnectCalBusToBackplane(iPinsPerSlot, VI100_DcvUtil::HS, VI100_DcvUtil::DISCONNECT);
        } // Slot iterator
        connectThctlResistor(thctlSlotNum, false);
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MHF_BHF_N", false); // K5. MeasureConnection(MHF_BHF, MLF_GND)
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MLF_GND_N", false); // K8
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "IHF_BHF", false);     // K17. PathConnect(IHF_BHF)
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "R_BHS_BHF", false);   // K22. TestSegRloadForm2

        g_pmu->force( // g_pmu initialize
            /*slot*/      thctlSlotNum,
            /*channel*/   1,
            /*voltage*/   0.0,
            /*vrange*/    VI100_DcvUtil::r10V,
            /*current*/   0.0,
            /*irange*/    VI100_DcvUtil::r500nA,
            /*ForceMode*/ DcvPmu::ForceCurrent );
    } // Cage iterator
    return testPassed;
}
// -----------------------------------------------------------------------


bool VI100_InternalSwitchChk::TestKelvinRly(const utl_IPinML& iPins)
{
    PinML      viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

    bool testPassed(true);
    int  testId(0);
    std::stringstream dLogMsg;
    int verbose(0);

    DiagSupportLib::GetCharParameter("Verbose", verbose);

    // Iterate over cages
    PinGroupFilter filtGrpBy1(viAiPins, 1); // Grap every channel
    CageIPinMLMap  cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
    for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {

        utl_IPinML iPinsPerCage = ((*cageItr).second); // This contains all the selected pins for this cage
        PinML      pinsPerCage  = UTL_GetPinMLFromPgid(iPinsPerCage.GetPgid());

        int thctlSlotNum = FIRST_THCTL_SLOT;
        int const cageNum((*cageItr).first);
        if (cageNum==1)
            thctlSlotNum = SECOND_THCTL_SLOT;

        g_pmu->init(thctlSlotNum); // Initialize
        if(!g_pmu->is_pmu_calibrated(thctlSlotNum))
            std::cout << "WARNING: THCTL PMU is not calibrated! results may be inaccurate" << std::endl;

        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MHF_BHF_N", true); // K5. MeasureConnection(MHF_BHF, MLF_GND)
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MLF_GND_N", true); // K8

        VI.SetClampsV(pinsPerCage, VI100_DcvUtil::r1p25V, -VI100_DcvUtil::r1p25V);
        VI.ForceV(pinsPerCage, 0.0);
        VI.SetMeasureSamples(pinsPerCage, 2048);
        VI100_DcvUtil::SafeMode(iPinsPerCage);

        // Iterate over slots
        PinGroupFilter filtPinsPerSlot(iPinsPerCage, 1);
        SlotIPinMLMap  slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());
        for (SlotIPinMLMap::iterator slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr) {
            utl_IPinML iPinsPerSlot = ((*slotItr).second); // this contains all the pins for this slot
            PinML      pinsPerSlot  = UTL_GetPinMLFromPgid(iPinsPerSlot.GetPgid());

            VI100_DcvUtil::ConnectCalBusToBackplane(iPinsPerSlot, VI100_DcvUtil::HF, VI100_DcvUtil::CONNECT);
            VI100_DcvUtil::ConnectKelvinSwitches(iPinsPerSlot, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);

            // Iterate over segments: one pin per segment
            PinML      onePinPerSeg;
            utl_IPinML oneIPinPerSeg;
            VI100_DcvUtil::getOnePinPerSegment(iPinsPerSlot, onePinPerSeg, oneIPinPerSeg);
            for (utl_IPinMLIter iPinsSegIter = oneIPinPerSeg.Begin(); !iPinsSegIter.End(); ++iPinsSegIter) {
                
                int chan = (*iPinsSegIter).GetBoardChannel() + 1; // VI100 start from 1
                PinML      onePinSeg = UTL_GetPinMLFromPgid((*iPinsSegIter).GetPgid());
                utl_IPinML oneIPinSeg = UTL_GetInternalPinML(onePinSeg);
                VI100_DcvUtil::ConnectSegmentCalSwitches(oneIPinSeg, VI100_DcvUtil::SW_HF_LF, VI100_DcvUtil::CONNECT);
                VI100_DcvUtil::ConnectVI100CalResistor(oneIPinSeg, 1e6, VI100_DcvUtil::CONNECT);

                // Iterator over channel
                PinML      pinsPerSeg;
                utl_IPinML iPinsPerSeg;
                VI100_DcvUtil::GetAPinsSegment(iPinsPerSlot, pinsPerSeg, iPinsPerSeg, chan);

                utl_IPinMLIter iPinsChanIter = iPinsPerSeg.Begin();
                for ( ; !iPinsChanIter.End(); ++iPinsChanIter) {

                    int slot = (*iPinsChanIter).GetBoardSlot();
                    int chan = (*iPinsChanIter).GetBoardChannel() + 1;

                    PinML      pinSeg = UTL_GetPinMLFromPgid((*iPinsChanIter).GetPgid());
                    utl_IPinML iPinSeg = UTL_GetInternalPinML(pinSeg);

                    // Set IClamps and IRange to 500nA to avoid triggering hot-switches on the connect to calbus
                    VI.SetClampsI(pinSeg, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                    VI.SetMeasureIRange(pinSeg, VI100_DcvUtil::r500nA);

                    VI100_DcvUtil::ConnectChannelSwitches(iPinSeg, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);

                    FloatM1D measureV1(pinSeg.GetNumPins());
                    FloatM1D measureV2(pinSeg.GetNumPins());
                    FloatM1D measureI1(pinSeg.GetNumPins());
                    FloatM1D measureI2(pinSeg.GetNumPins());
                    FloatM simM = (float) 0.0;
                    double measV1Thctl(0.0);
                    double measV2Thctl(0.0);
                    double expVal(0.0);
                    double loLim(0.0);
                    double hiLim(0.0);
                    double forceV(0.925);

                    VI.SetMeasureVRange(pinSeg, VI100_DcvUtil::r1p25V);
                    VI.SetMeasureIRange(pinSeg, VI100_DcvUtil::r50uA);
                    VI.SetClampsI(pinSeg, VI100_DcvUtil::r50uA, -VI100_DcvUtil::r50uA);
                    VI.SetBandwidth(pinSeg, VI100_DcvUtil::BW5k);
                    VI.ForceV(pinSeg, forceV);
                    VI.Gate(pinSeg, VI_GATE_ON);
                    Cosmos::MicroSecDelay::wait(3000);//3ms delay
                    
                    VI.MeasureVAverage(pinSeg, measureV1, simM);
                    VI.MeasureIAverage(pinSeg, measureI1, simM);
                    g_pmu->measure(slot, 1, &measV1Thctl);

                    if(verbose) {
                        dLogMsg.str("");
                        dLogMsg << "ADC MI / Close 1M Resistance";
                        expVal = 1e-6;
                        loLim = expVal - expVal * 0.1;
                        hiLim = expVal + expVal * 0.1;
                        testId = 270000 + 1;
                        if(VI100_DcvUtil::isSim())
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
                        testId += 1;
                        if(VI100_DcvUtil::isSim())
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
                        testId += 1;
                        if(VI100_DcvUtil::isSim())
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
                    Cosmos::MicroSecDelay::wait(3000);//3ms delay
                    VI100_DcvUtil::ConnectKelvinSwitches(iPinSeg, VI100_DcvUtil::HS_LS, VI100_DcvUtil::CONNECT);
                    VI.Gate(pinSeg, VI_GATE_ON);
                    Cosmos::MicroSecDelay::wait(3000);//3ms delay
                    
                    VI.MeasureVAverage(pinSeg, measureV2, simM);
                    VI.MeasureIAverage(pinSeg, measureI2, simM);
                    g_pmu->measure(slot, 1, &measV2Thctl);

                    if(verbose) {
                        dLogMsg.str("");
                        dLogMsg << "ADC MI / Close 1M Resistance and HS_LS";
                        expVal = 50e-6;
                        loLim = expVal - expVal * 0.1;
                        hiLim = expVal + expVal * 0.1;
                        testId += 1;
                        if(VI100_DcvUtil::isSim())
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
                        testId += 1;
                        if(VI100_DcvUtil::isSim())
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
                        testId += 1;
                        if(VI100_DcvUtil::isSim())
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
                    testId = 280000 + 1;
                    if(VI100_DcvUtil::isSim())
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

                    double res20K = (((1e6*resSW) - (measV1Thctl/measureI2[SITE_1][0]) * (1e6+resSW)) / (measV2Thctl/measureI2[SITE_1][0] - 1e6) - resSW/4);
                    dLogMsg.str("");
                    dLogMsg << "HS_LS 20K Resistance";
                    expVal = 20e3;
                    loLim = expVal - expVal * 0.03;
                    hiLim = expVal + expVal * 0.03;
                    testId += 1;
                    if(VI100_DcvUtil::isSim())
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
                    VI100_DcvUtil::SafeMode(iPinSeg);
                    VI100_DcvUtil::ConnectKelvinSwitches(iPinSeg, VI100_DcvUtil::HS_LS, VI100_DcvUtil::DISCONNECT);
                    VI100_DcvUtil::ConnectChannelSwitches(iPinSeg, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
                }
                VI100_DcvUtil::ConnectVI100CalResistor(oneIPinSeg, 1e6, VI100_DcvUtil::DISCONNECT);
                VI100_DcvUtil::ConnectSegmentCalSwitches(oneIPinSeg, VI100_DcvUtil::SW_HF_LF, VI100_DcvUtil::DISCONNECT);
            }
            VI100_DcvUtil::ConnectCalBusToBackplane(iPinsPerSlot, VI100_DcvUtil::HF, VI100_DcvUtil::DISCONNECT);
        }
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MHF_BHF_N", false); // K5. MeasureConnection(MHF_BHF, MLF_GND)
        UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MLF_GND_N", false); // K8
    }
    VI100_DcvUtil::ConnectKelvinSwitches(viAiPins, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
    return testPassed;
}
// -----------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus VI100_InternalSwitchChk::Execute(const utl_IPinML& iPins)
{
    GenericDlog::useRegistry(VI100_ck_Registry);
    GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());
    VI100_DcvUtil::SafeMode(iPins);    

    const char *slotRsrcRlyTitle = "Test Slot Resource Relay";
    GenericDlog::DLogSubtitle(slotRsrcRlyTitle);
    TestSlotRlyForm1(iPins);
    TestSlotRlyForm2(iPins);

    const char *segRlyTitle = "Test Segment Rload Relay";
    GenericDlog::DLogSubtitle(segRlyTitle);
    TestSegRloadRlyForm1(iPins);
    TestSegRloadRlyForm2(iPins);

    const char *chanRlyTitle = "Test Channel Relay";
    GenericDlog::DLogSubtitle(chanRlyTitle);
    TestChannelRlyForm1(iPins);
    TestChannelRlyForm2(iPins);
    TestChannelRlyForm3(iPins);
    TestChannelRlyForm4(iPins);
    TestChannelRlyForm5(iPins);
    TestChannelRlyForm6(iPins);
    TestHFCalRly(iPins); // HF_CAL
    TestHSCalRly(iPins); // HS_CAL
    TestKelvinRly(iPins); // HS_LS

    return DCVAPI::DIAGSTATUS_PASS;
}
// -----------------------------------------------------------------------

void VI100_InternalSwitchChk::TaskCleanup(const utl_IPinML& iPins)
{
    //if (showDebug)
    //    cout << __PRETTY_FUNCTION__ << endl;
    PinML      viAPins;
    utl_IPinML viAiPins;
    VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);
    VI.Initialize(viAPins);
}
