 ///////////////////////////////////////////////////////////////////
//                                                                       //
//    Confidential and Proprietary.                                      //
//    Copyright 2017 by LTX-Credence, Milpitas, California.              //
//                                                                       //
//    All Rights Reserved Under Copyright Laws Of The United States.     //
//                                                                       //
//    LTX-Credence reserves all rights, title and interest with respect  //
//    to copying, modification or the distribution of such software      //
//    programs and associated documentation.                             //
//                                                                       //
///////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////

// Author : Hossein Moghadam
// Module : AT1x_CanResistorSwitches.cpp
// Created: 09/15/2017
// Purpose: Implementation of AT1x_CanResistorSwitches Check task.
//              
// History:
//           09/15/2017   -hmoghada- Created.

///////////////////////////////////////////////////////////////////

#include <math.h>
#include "support_lib/at1x_config_support/cal_data/AT1xCalData.h"
#include "manager/ThreadInfo.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "AT1x_CanResistorSwitches.h"
#include "check/AT1x_Check_TestID_Registry.h"
#include "common/AT1x_Cal_Vrf_TestID_Registry.h"    // for AT1x_Cal_Vrf Registry
#include "testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/InstrumentTable.h" // for InstrumentTable
#include "UnisonDlog.h"

using namespace LTXC;
using namespace Core;
using namespace DCVAPI;
using namespace DCV;
using namespace LTXC::AT1x;
using namespace LTXC::PHX_AT1x::SEG1::CHEZ;

AT1x_CanResistorSwitches::AT1x_CanResistorSwitches()
{
  AT1xDcvUtil::getInstance()->getPerBoardRsrcMap(perBoardRsrcMap);
  oddLinMvDlogId = 10;
  canR60VoltageDiffDlogId = oddLinMvDlogId + 100;
  canR180VoltageDiffDlogId = oddLinMvDlogId + 200;
  canR60MvDlogId = canR60VoltageDiffDlogId + 1;
  canR180MvDlogId = canR180VoltageDiffDlogId + 1;
  
  oddLinMvDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Odd ch Vunloaded";
  canR60MvDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", 60R_DIFF sw chk, V60ohm";
  canR60VoltageDiffDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", 60R_DIFF sw chk, 60-ohm Vdelta";
  canR180MvDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", 180R_DIFF sw chk, V180ohm";
  canR180VoltageDiffDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", 180R_DIFF sw chk, 180-ohm Vdelta";
}

bool AT1x_CanResistorSwitches::checkWfmsMV(
  const utl_IPinML& iPins,
  int slot,
  double expect,
  double loLimit,
  double hiLimit,
  int dlogId,
  std::stringstream &dlogMsg,
  std::map <int, double> & vMap)
{
  bool status(true);
  std::stringstream verboseDlogMsg;
  int verboseDlogId;
  
  MeasDataMap vMeasMap;
  dcvUtil->MeasureVSamples(
    iPins,
    vMeasMap,
    expect,
    avgCount);
    
  if (verbose & AVG_DATA_SAMPLES) {
    verboseDlogMsg << dlogMsg.str() << " verbose";
    verboseDlogId = dlogId + 1000;
  }

  int pinIdx(0);
  for (utl_IPinMLIter pinItr = iPins.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
    int const chan(pinItr->GetBoardChannel());
    MeasData & vMeass(vMeasMap[pinIdx]);
    double vMeasSum(0.0);
    for (int measIdx(0); measIdx < avgCount; ++measIdx) {
      double vMeas(vMeass[measIdx]);
      if (TesterBusIf::isSimMode())
        vMeas = expect;
      vMeasSum += vMeas;
      if (verbose & AVG_DATA_SAMPLES) {
        status &= GenericDlog::DLog(
          /* testID   */ verboseDlogId,
          /* slot     */ slot,
          /* chan     */ chan+1,
          /* value    */ vMeas,
          /* expected */ expect,
          /* loLim    */ loLimit,
          /* hiLim    */ hiLimit,
          /* scaling  */ DCV::DLOG_SCALE_AUTO,
          /* units    */ DCV::DLOG_UNIT_VOLT,
          /* comment  */ verboseDlogMsg.str().c_str(),
          /* numDigits*/ DCV::DlogDefaultPrecision,
          /*          */ DCV::STDF_RATIO_LINEAR);
      }
    }
    double const vAvgMeas(vMeasSum / avgCount);
    vMap[chan] = vAvgMeas;

    if (verbose & SUPPORT_INFO)
      status &= GenericDlog::DLog(
        /* testID   */ dlogId,
        /* slot     */ slot,
        /* chan     */ chan+1,
        /* value    */ vAvgMeas,
        /* expected */ expect,
        /* loLim    */ loLimit,
        /* hiLim    */ hiLimit,
        /* scaling  */ DCV::DLOG_SCALE_AUTO,
        /* units    */ DCV::DLOG_UNIT_VOLT,
        /* comment  */ dlogMsg.str().c_str(),
        /* numDigits*/ DCV::DlogDefaultPrecision,
        /*          */ DCV::STDF_RATIO_LINEAR);
  }
  
  return status;
}

bool AT1x_CanResistorSwitches::checkVoltageDiff(
  const utl_IPinML& iPins,
  int slot,
  double expect,
  double loLimit,
  double hiLimit,
  int dlogId,
  std::stringstream &dlogMsg,
  std::map <int, double> & initialV,
  std::map <int, double> & finalV)
{
  bool status(true);

  for (utl_IPinMLIter pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
    int const chan(pinItr->GetBoardChannel());
    
    double vDiffMeas(initialV[chan] - finalV[chan]);
    
    if (TesterBusIf::isSimMode())
      vDiffMeas = expect;
           
    status &= GenericDlog::DLog(
      /* testID   */ dlogId,
      /* slot     */ slot,
      /* chan     */ chan+1,
      /* value    */ vDiffMeas,
      /* expected */ expect,
      /* loLim    */ loLimit,
      /* hiLim    */ hiLimit,
      /* scaling  */ DCV::DLOG_SCALE_AUTO,
      /* units    */ DCV::DLOG_UNIT_VOLT,
      /* comment  */ dlogMsg.str().c_str(),
      /* numDigits*/ DCV::DlogDefaultPrecision,
      /*          */ DCV::STDF_RATIO_LINEAR);
  }
  
  return status;
}


bool AT1x_CanResistorSwitches::runtest(const utl_IPinML& iPins, DcvMode dcvMode)
{
  bool status(true);  

  // generic parameters
  DiagSupportLib::GetCharParameter("Verbose", verbose);
  DiagSupportLib::GetCharParameter("FvDelay", fvDelay);
  DiagSupportLib::GetCharParameter("RangeSwitchDelay", rangeSwitchDelay);
  DiagSupportLib::GetCharParameter("ConnectDelay", connectDelay);
  DiagSupportLib::GetCharParameter("LinDrvChangeDelay", linDrvChangeDelay);
  DiagSupportLib::GetCharParameter("LinDrvLow", linDrvLow);
  DiagSupportLib::GetCharParameter("LinDrvHigh", linDrvHigh);
  DiagSupportLib::GetCharParameter("AvgCount", avgCount);
  
  DiagSupportLib::GetTaskLimits("OddLinMeasVoltage", oddLinMvExpect, oddLinMvLoLimit, oddLinMvHiLimit, 0, 0, 0);
  DiagSupportLib::GetTaskLimits("Can60RVoltageDiff", canR60VoltageDiffExpect, canR60VoltageDiffLoLimit, canR60VoltageDiffHiLimit, 0, 0, 0);
  DiagSupportLib::GetTaskLimits("Can180RVoltageDiff", canR180VoltageDiffExpect, canR180VoltageDiffLoLimit, canR180VoltageDiffHiLimit, 0, 0, 0);
  DiagSupportLib::GetTaskLimits("Can60RMeasVoltage", canR60MvExpect, canR60MvLoLimit, canR60MvHiLimit, 0, 0, 0);
  DiagSupportLib::GetTaskLimits("Can180RMeasVoltage", canR180MvExpect, canR180MvLoLimit, canR180MvHiLimit, 0, 0, 0);

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().enableLog();

  dcvUtil = AT1xDcvUtil::getInstance();

  // iterate per cage. S2S aligns the slots within a cage to each others.
  PinGroupFilter filtGrpBy1(iPins, 1 );
  CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());

  PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++ ) {
    int const cageNum((*cageItr).first);
    const utl_IPinML ThisCagePinML = ((*cageItr).second); // this contains all the selected pins for this cage
    // get per slot PinML 
    PinGroupFilter filtPinsPerSlot(ThisCagePinML, 1); // use pin filter to get all pins per slot for testing.

    SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());
    SlotIPinMLMap::iterator slotItr;

    // Iterate over slots
    for (slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr) {
      //utl_IPinML iPinsPerSlot = ((*slotItr).second); // this contains all the pins for this slot 
      utl_IPinML iPinML((*slotItr).second);
      int const slot((*iPinML.Begin()).GetBoardSlot());
      utl_IPinML iPinsPerSlot;
      PinML pinsPerSlot;
      dcvUtil->ensureOddEvenPinPairs(iPinML, perBoardRsrcMap[slot], slot, iPinsPerSlot, pinsPerSlot, "CAN"); 

      Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
      const unsigned int segment = 2;  // THC FPGA is in bus seg 2
      Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segment)); // need to get the regBus for the current slot

      PinGroupFilter filtByEvenPins(iPinsPerSlot, 2, 0);
      PinGroupFilter filtByOddPins(iPinsPerSlot, 2, 1);
      utl_IPinML iOddPins(filtByEvenPins.PinMLGroup());
      utl_IPinML iEvenPins(filtByOddPins.PinMLGroup());
      PinML oddPins(UTL_GetPinMLFromPgid(iOddPins.GetPgid()));
      PinML evenPins(UTL_GetPinMLFromPgid(iEvenPins.GetPgid()));

      dcvUtil->disconnectAll(iPinsPerSlot); // disconnect all relays.

      DIGITAL.SetRlv(pinsPerSlot, 1000.0); // 1000 ohms
      DIGITAL.SetClv(pinsPerSlot, 1e-9);
      DIGITAL.SetLoadMode(pinsPerSlot, DIGITAL_LD_MODE_RCLOAD);
      // S1. Set all channel LIN Drive Vhigh=7V and Vlow=0V (wait 1ms before step 4).
      DIGITAL.SetVih(pinsPerSlot, linDrvHigh);
      DIGITAL.SetVil(pinsPerSlot, linDrvLow);

      // work-around for the hardware-cache issue
      DIGITAL.SetDriveMode(pinsPerSlot, DIGITAL_DRV_MODE_LOW);
      DIGITAL.SetDriveMode(pinsPerSlot, DIGITAL_DRV_MODE_HIGH);

#if 0
      std::cout << "Odd pin cache: " << DIGITAL.GetDriveMode(oddPins) << std::endl;
      std::cout << "Even pin cache: " << DIGITAL.GetDriveMode(evenPins) << std::endl;
#endif

      // S2. Set odd channel LIN driver modes to Force High and even channels Low (wait 0.65ms before step 4).
      DIGITAL.SetDriveMode(oddPins, DIGITAL_DRV_MODE_HIGH);
#if 0
      std::cout << "Odd pins:";
      for (utl_IPinMLIter pinIter(iOddPins.Begin()); !pinIter.End(); ++pinIter)
        std::cout << " " << (pinIter->GetBoardChannel() + 1);
      std::cout << std::endl;
      std::cout << "Odd pin cache: " << DIGITAL.GetDriveMode(oddPins) << std::endl;
#endif

      DIGITAL.SetDriveMode(evenPins, DIGITAL_DRV_MODE_LOW);
#if 0
      std::cout << "Even pins:";
      for (utl_IPinMLIter pinIter(iEvenPins.Begin()); !pinIter.End(); ++pinIter)
        std::cout << " " << (pinIter->GetBoardChannel() + 1);
      std::cout << std::endl;
      std::cout << "Even pin cache: " << DIGITAL.GetDriveMode(evenPins) << std::endl;
#endif

      // S3. Close WFMS, HV_Term, and HV_Term_500 (wait 0.65ms before step 4).
      dcvUtil->connectPhotoRly(iPinsPerSlot,
        CHSW_WFMS | CHSW_HV_TERM | CHSW_HV_TERM_500,
        CONNECT);
      reg.setRegisterBus( regBus );
      hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

      //Measure voltage and display
      if (verbose & SWITCH_STATE_INFO)
        dcvUtil->displayAllRly(iPinsPerSlot, "CanResistorTermSwitches: before measure voltage with HV_TERM_500");

      // S4. MV on WFMS on odd channels in parallel (avg=32), should be ~7V. 
      //     This sets the reference voltage for the next measurement.
      status &= checkWfmsMV(
        iOddPins,
        slot,
        oddLinMvExpect,
        oddLinMvLoLimit,
        oddLinMvHiLimit,
        oddLinMvDlogId,
        oddLinMvDlogMsg,
        oddLinMvMeasured);

      // S5. Close 60R_DIFF (wait 0.65ms before step 6).
      dcvUtil->connectPhotoRly(iPinsPerSlot, CHSW_60R_DIFF, CONNECT);
      reg.setRegisterBus( regBus );
      hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

      //Measure voltage and calculate difference
      if (verbose & SWITCH_STATE_INFO)
        dcvUtil->displayAllRly(iPinsPerSlot, "CanResistorTermSwitches: before measure voltage with 60R_DIFF");

      // S6. MV on WFMS on odd channels in parallel (avg=32), ?V from step 4 should be ~3.3V. 
      //     This checks that the even channels can load down odd channels through 60R_DIFF.
      status &= checkWfmsMV(
        iOddPins,
        slot,
        canR60MvExpect,
        canR60MvLoLimit,
        canR60MvHiLimit,
        canR60MvDlogId,
        canR60MvDlogMsg,
        canR60MvMeasured);

      status &= checkVoltageDiff(
        iOddPins,
        slot,
        canR60VoltageDiffExpect,
        canR60VoltageDiffLoLimit,
        canR60VoltageDiffHiLimit,
        canR60VoltageDiffDlogId, 
        canR60VoltageDiffDlogMsg,
        oddLinMvMeasured, 
        canR60MvMeasured);     

      // S7. Open 60R_DIFF and close 180R_DIFF (wait 0.65ms before step 8).
      dcvUtil->connectPhotoRly(iPinsPerSlot, CHSW_60R_DIFF, DISCONNECT);
      dcvUtil->connectPhotoRly(iPinsPerSlot, CHSW_180R_DIFF, CONNECT);
      reg.setRegisterBus( regBus );
      hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

      // Measure voltage and calculate difference
      if (verbose & SWITCH_STATE_INFO)
        dcvUtil->displayAllRly(iPinsPerSlot, "CanResistorTermSwitches: before measure voltage with 180R_DIFF");

      // S8. MV on WFMS on odd channels in parallel (avg=32), ?V from step 6 should be ~0.34V. 
      //     This checks that the even channels can load down odd channels through 180R_DIFF and
      //     that the resistance is different from 60R_DIFF.
      status &= checkWfmsMV(
        iOddPins,
        slot,
        canR180MvExpect,
        canR180MvLoLimit,
        canR180MvHiLimit,
        canR180MvDlogId,
        canR180MvDlogMsg,
        canR180MvMeasured);
      status &= checkVoltageDiff(
        iOddPins,
        slot,
        canR180VoltageDiffExpect,
        canR180VoltageDiffLoLimit,
        canR180VoltageDiffHiLimit,
        canR180VoltageDiffDlogId, 
        canR180VoltageDiffDlogMsg, 
        canR180MvMeasured, 
        canR60MvMeasured);

      dcvUtil->connectPhotoRly(iPinsPerSlot,
        CHSW_WFMS        |
        CHSW_HV_TERM     |
        CHSW_HV_TERM_500 |
        CHSW_180R_DIFF,
        DISCONNECT);
      reg.setRegisterBus( regBus );
      hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

      DIGITAL.SetVih(pinsPerSlot, 0.0);
      DIGITAL.SetVil(pinsPerSlot, 0.0);
      //DIGITAL.SetDriveMode(pinsPerSlot, DIGITAL_DRV_MODE_OFF);

      dcvUtil->disconnectAll(iPinsPerSlot); // disconnect all relays.
    } //for (slotItr = 
  } //for (CageIPinMLMap::iterator cageItr
  
  if (verbose & SIM_TRACE)
    Core::TesterBusIf().disableLog();
  
  return status;
} 

/* *************************************************************************
     Implementation of class member functions
 *****************************************************************************
******************************************************************************
Execute method for CAN Resistor Term Switches task
1. Set all channel LIN Drive Vhigh=7V and Vlow=0V (wait 1ms before step 4).
2. Set odd channel LIN driver modes to Force High and even channels Low (wait 0.65ms before step 4).
3. Close WFMS, HV_Term, and HV_Term_500 (wait 0.65ms before step 4).
4. MV on WFMS on odd channels in parallel (avg=32), should be ~7V.  This sets the reference voltage for the next measurement.
5. Close 60R_DIFF (wait 0.65ms before step 6).
6. MV on WFMS on odd channels in parallel (avg=32), deltaV from step 4 should be ~3.3V.
   This checks that the even channels can load down odd channels through 60R_DIFF.
7. Open 60R_DIFF and close 180R_DIFF (wait 0.65ms before step 8).
8. MV on WFMS on odd channels in parallel (avg=32), deltaV from step 6 should be ~0.34V.
   This checks that the even channels can load down odd channels through 180R_DIFF and that the resistance is different from 60R_DIFF.
 

LTXC::DCVAPI::DiagStatus AT1x_CanResistorSwitches::Execute(const utl_IPinML& iPins)
returns DiagStatus
input : full pin list
*******************************************************************************/
LTXC::DCVAPI::DiagStatus AT1x_CanResistorSwitches::Execute(const utl_IPinML& iPins)
{
  int dcvModeInt(0);
  DiagSupportLib::GetTaskParameter("DcvMode", dcvModeInt, 0 /*default*/);
  DcvMode dcvMode((DcvMode)dcvModeInt);
  switch (dcvMode) {
  case checker:
  GenericDlog::useRegistry(AT1x_ck_Registry);
    break;
  }

  GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  runtest(iPins, dcvMode);   // pass the full pin list

  // Return status does not really matter:  the DCV datalogger controls the
  // status displayed in the diag summary, and stored in the PDB.
  return DCVAPI::DIAGSTATUS_PASS;
}

void AT1x_CanResistorSwitches::TaskCleanup(const utl_IPinML& iPins)
{
  AT1xDcvUtil *dcvUtil(AT1xDcvUtil::getInstance());

  // iterate per cage. S2S aligns the slots within a cage to each others.
  PinGroupFilter filtGrpBy1(iPins, 1 );
  CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
  
  CageIPinMLMap::iterator cageItr;
  int slotIdx = 0;
  for (cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {
    int const cageNum((*cageItr).first);
    const utl_IPinML ThisCagePinML =((*cageItr).second); // this contains all the pins for this cage

    // get per slot PinML 
    PinGroupFilter filtPinsPerSlot(ThisCagePinML, 1); // use pin filter to get all pins per slot for testing.

    SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());
    SlotIPinMLMap::iterator slotItr;

    // Iterate over slots
    for (slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr, ++slotIdx) {
      utl_IPinML iPinML((*slotItr).second);
      int const slot((*iPinML.Begin()).GetBoardSlot());
      utl_IPinML iPinsPerSlot;
      PinML pinsPerSlot;
      dcvUtil->ensureOddEvenPinPairs(iPinML, perBoardRsrcMap[slot], slot, iPinsPerSlot, pinsPerSlot, "CAN", false);

      dcvUtil->disconnectAll(iPinsPerSlot);
    }
  }
}
