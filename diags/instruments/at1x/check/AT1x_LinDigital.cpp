///////////////////////////////////////////////////////////////////////////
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
///////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////
//
// Author : Anthony Thongkham
// Module : AT1x_LinDigital.cpp
// Created: 09/08/2017
// Purpose: Implementation of AT1x_LinDigital Check task.
//              
// History:
//           08/28/2017   -athongkh- Created.
//
///////////////////////////////////////////////////////////////////////////

#include <math.h>
#include "support_lib/at1x_config_support/cal_data/AT1xCalData.h"
#include "manager/ThreadInfo.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "AT1x_LinDigital.h"
#include "check/AT1x_Check_TestID_Registry.h"
#include "common/AT1x_Cal_Vrf_TestID_Registry.h"    // for AT1x_Cal_Vrf Registry
#include "testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/InstrumentTable.h" // for InstrumentTable
#include "testerbus/resource/RsrcItemIter.h"         // for RsrcItemIter
#include "testerbus/resource/SegmentRsrcIter.h"      // for SegmentRsrcIter
#include "UnisonDlog.h"

using namespace LTXC;
using namespace Core;
using namespace DCVAPI;
using namespace DCV;
using namespace LTXC::AT1x;
using namespace LTXC::PHX_AT1x;
using namespace LTXC::PHX_AT1x::SEG1::CHEZ;

AT1x_LinDigital::AT1x_LinDigital()
{
  lowLevelDlogId = 1;
  highLevelDlogId = lowLevelDlogId + 10;
  linReceiveVohDlogId = highLevelDlogId + 10;
  linLoadedVohDlogId = linReceiveVohDlogId + 10;
  linLoadedDeltaVohDlogId = linLoadedVohDlogId + 10;
  linLdrOpenVohDlogId = linLoadedDeltaVohDlogId + 10;
  linLdrOpenDeltaVohDlogId = linLdrOpenVohDlogId + 10;
  linDigOpenVohDlogId = linLdrOpenDeltaVohDlogId + 10;
  linDigOpenDeltaVohDlogId = linDigOpenVohDlogId + 10;
  linReceiveVolDlogId = linDigOpenDeltaVohDlogId + 10;
  slmsLvOpenRiseFallDlogId = linReceiveVolDlogId + 10;
  slmsLvClosedRiseFallDlogId = slmsLvOpenRiseFallDlogId + 10;
  slmsLvClosedOpenRiseFallDlogId = slmsLvClosedRiseFallDlogId + 10;
  openMeasCountDlogId = slmsLvClosedOpenRiseFallDlogId + 10;
  openSkipCountDlogId = openMeasCountDlogId + 10;
  closeMeasCountDlogId = openSkipCountDlogId + 10;
  closeSkipCountDlogId = closeMeasCountDlogId + 10;

  highLevelDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", loop chk, high level";
  lowLevelDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", loop chk, low level";

  linReceiveVohDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", LIN Receive Voh";
  linLoadedVohDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", LIN loaded Voh";
  linLoadedDeltaVohDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", LIN Receive source R chk";
  linLdrOpenVohDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", LIN LDR open Voh";
  linLdrOpenDeltaVohDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", LDR open chk";
  linDigOpenVohDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", LIN DIG open Voh";
  linDigOpenDeltaVohDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", DIG open chk";

  linReceiveVolDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", LIN Receive Vol";
  slmsLvOpenRiseFallDlogStr = ", SLMS_LV sw chk, open rise/fall";
  slmsLvClosedRiseFallDlogStr = ", SLMS_LV sw chk, closed rise/fall";
  slmsLvClosedOpenRiseFallDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", SLMS_LV sw chk, closed-open rise/fall";
  openMeasCountDlogStr = ", open meas count";
  openSkipCountDlogStr = ", open skip count";
  closeMeasCountDlogStr = ", close meas count";
  closeSkipCountDlogStr = ", close skip count";
}

bool AT1x_LinDigital::doWfmsMeasure(
  const utl_IPinML& iPins,
  std::map<int, double> & measMap,
  double measExpect,
  double loLimit,
  double hiLimit,
  int dlogId,
  const std::stringstream & dlogMsg,
  bool needToLog)
{
  bool status(true);

  MeasDataMap measDataMap;
  dcvUtil->MeasureVSamples(
    iPins,
    measDataMap,
    measExpect,
    wfmsAvgCount);

  int pinIdx(0);
  for (utl_IPinMLIter pinItr = iPins.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
    int const slot(pinItr->GetBoardSlot());
    int const chan(pinItr->GetBoardChannel());
    PinM pinM(UTL_GetPinMFromPgid((*pinItr).GetPgid()));
    utl_IPinML iPin = UTL_GetInternalPinML(pinM);
    MeasData & wfmsMeass(measDataMap[pinIdx]);

    double wfmsMeasSum(0.0);
    for (int measIdx(0); measIdx < wfmsAvgCount; ++measIdx) {
      double wfmsMeas(wfmsMeass[measIdx]);
      if (TesterBusIf::isSimMode())
        wfmsMeas = measExpect;
      wfmsMeasSum += wfmsMeas;
      if (verbose & AVG_DATA_SAMPLES)
        status &= GenericDlog::DLog(
          /* testID   */ dlogId,
          /* slot     */ slot,
          /* chan     */ chan+1,
          /* value    */ wfmsMeas,
          /* expected */ measExpect,
          /* loLim    */ loLimit,
          /* hiLim    */ hiLimit,
          /* scaling  */ DCV::DLOG_SCALE_AUTO,
          /* units    */ DCV::DLOG_UNIT_VOLT,
          /* comment  */ dlogMsg.str().c_str(),
          /* numDigits*/ DCV::DlogDefaultPrecision,
          /*          */ DCV::STDF_RATIO_LINEAR);
    }
    double const wfmsAvgMeas(wfmsMeasSum / wfmsAvgCount);
    measMap[chan] = wfmsAvgMeas;
    if (needToLog || (verbose & SUPPORT_INFO))
      status &= GenericDlog::DLog(
        /* testID   */ dlogId,
        /* slot     */ slot,
        /* chan     */ chan+1,
        /* value    */ wfmsAvgMeas,
        /* expected */ measExpect,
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

bool AT1x_LinDigital::logDeltaMeasure(
  const utl_IPinML& iPins,
  std::map<int, double> & measRefMap1,
  std::map<int, double> & measRefMap2,
  std::map<int, double> & measMap,
  double measExpect,
  double loLimit,
  double hiLimit,
  int dlogId,
  const std::stringstream & dlogMsg)
{
  bool status(true);
  for (utl_IPinMLIter pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
    int const slot(pinItr->GetBoardSlot());
    int const chan(pinItr->GetBoardChannel());
    double const wfmsDeltaMeas(measRefMap2[chan] - measRefMap1[chan]);
    measMap[chan] = wfmsDeltaMeas;
    status &= GenericDlog::DLog(
      /* testID   */ dlogId,
      /* slot     */ slot,
      /* chan     */ chan+1,
      /* value    */ wfmsDeltaMeas,
      /* expected */ measExpect,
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

bool AT1x_LinDigital::writeReceiveLevel(const utl_IPinML& iPins, int value)
{
  using namespace LTXC::PHX_AT1x;
  bool status(true);
  const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
  
  // Define HWContext and register once, before writing to registers.
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  //loop per segment and then per pin and write to HW
  for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr) {
    for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
      int const chan(rItr.getInstrRelativeId());
      // Push resource into the hardware context for access.Node
      Core::HWContext::ResourcePusher slotPush(hwc, *rItr);
      reg.setResource(hwc.getResource()); 
      // set LDR Receive output
      reg.write(SEG1::CHEZ::LDR_RECEIVE_CSR, SEG1::CHEZ::LDR_RECEIVE_CSR_RECEIVE_MODE_WE | value);
      // set LDR drive mode to PATTERN (set LDR_DRIVE_CSR [1:0] to 0x1)
      reg.write(SEG1::CHEZ::LDR_DRIVE_CSR, LDR_DRIVE_CSR_DRIVE_MODE_WE | 0x1);
    }
  }
  return status;
}

bool AT1x_LinDigital::readReceiveLevel(
  const utl_IPinML& iPins,
  int slot,
  double expect,
  double loLimit,
  double hiLimit,
  int dlogId,
  const std::stringstream & dlogMsg)
{
  using namespace LTXC::PHX_AT1x;
  bool status(true);
  const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
  
  // Define HWContext and register once, before writing to registers.
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  //loop per segment and then per pin and write to HW
  for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr) {
    Core::HWContext::ResourcePusher slotPush(hwc, *segItr);
    reg.setResource(hwc.getResource()); 
    int const segLevel(reg.read(DBG_LDR_CURRENT_DRIVE_LVL));

    for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
      int const chan(rItr.getInstrRelativeId());
      int const shiftCount(chan % MAX_RESOURCES_PER_SEGMENT);
      int const mask(1 << shiftCount);
      int level((segLevel & mask) >> shiftCount);
      if (TesterBusIf::isSimMode())
        level = expect;
      status &= GenericDlog::DLog(
        /* testID   */ dlogId,
        /* slot     */ slot,
        /* chan     */ chan+1,
        /* value    */ level,
        /* expected */ expect,
        /* loLim    */ loLimit,
        /* hiLim    */ hiLimit,
        /* scaling  */ DCV::DLOG_SCALE_NONE,
        /* units    */ DCV::DLOG_UNIT_INT,
        /* comment  */ dlogMsg.str().c_str());
    }
  }
  return status;
}

/* *************************************************************************
     Implementation of class member functions
 *****************************************************************************
******************************************************************************
Check LDR high and low levels:
1. set LDR Receive output to low (set LDR_RECEIVE_CSR [1:0] to 0x3)
2. set LDR drive mode to PATTERN (set LDR_DRIVE_CSR [1:0] to 0x1) (wait 10us before step 3).
3. check state of LDR drive input level (DBG_LDR_CURRENT_DRIVE_LVL)
4. set LDR Receive output to high (set LDR_RECEIVE_CSR [1:0] to 0x2) (wait 10us before step 3).
5. check state of LDR drive input level (DBG_LDR_CURRENT_DRIVE_LVL)
*******************************************************************************/
bool AT1x_LinDigital::checkLdrLevels(const utl_IPinML& iPins, int slot, LTXC::Core::RegisterBus &regBus)
{
  using namespace LTXC::PHX_AT1x;
  bool status(true);
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  // S1. set LDR Receive output to low (set LDR_RECEIVE_CSR [1:0] to 0x3)
  // S2. set LDR drive mode to PATTERN (set LDR_DRIVE_CSR [1:0] to 0x1) (wait 10us before step 3).
  status &= writeReceiveLevel(iPins, 0x3);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(LIN_LDR_SWITCH_DELAY * 1e6)).get());

  // S3. check state of LDR drive input level (DBG_LDR_CURRENT_DRIVE_LVL)
  status &= readReceiveLevel(
    iPins,
    slot,
    lowLevelExpect,
    lowLevelLoLimit,
    lowLevelHiLimit,
    lowLevelDlogId,
    lowLevelDlogMsg);

  // S4. set LDR Receive output to high (set LDR_RECEIVE_CSR [1:0] to 0x2) (wait 10us before step 3).
  status &= writeReceiveLevel(iPins, 0x2);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(LIN_LDR_SWITCH_DELAY * 1e6)).get());

  // S5. check state of LDR drive input level (DBG_LDR_CURRENT_DRIVE_LVL)
  status &= readReceiveLevel(
    iPins,
    slot,
    highLevelExpect,
    highLevelLoLimit,
    highLevelHiLimit,
    highLevelDlogId,
    highLevelDlogMsg);
  
  return status;
}

/* *************************************************************************
     Implementation of class member functions
 *****************************************************************************
******************************************************************************
Measure LIN LDR Voh:
6.  Set all channel LIN Drive Vhigh=7V and Vlow=0V (wait 1ms before step 9).
7.  Set all channel LIN driver mode to Force Low (wait 0.65ms before step 9).
8.  Close WFMS, LDR, and DIG switches (wait 0.65ms before step 9).
9.  MV on WFMS for all channels in parallel (avg=32). This measures Voh from
    LIN-Receive digital output as reference, before loading.
10. Close HV_Term and HV_Term_500 (wait 0.65ms before step 11).
11. MV on WFMS for all channels in parallel (avg=32), ?V from step 9 should 
    be ~-Voh/2.  This measures Voh from LIN-Receive digital output loaded by LIN.
12. Open LDR (wait 0.65ms before step 13).
13. MV on WFMS for all channels in parallel (avg=32), ?V from step 11 should be 
    ~ Voh/2.  This checks that LIN 0V is no longer driven up with LDR switch open.
14. Open DIG and close LDR (wait 0.65ms before step 15).
15. MV on WFMS for all channels in parallel (avg=32), ?V from step 11 should be
    ~ Voh/2. This checks that LIN 0V is no longer driven up with DIG switch open.
*******************************************************************************/
bool AT1x_LinDigital::measLinDdrVoh(
  const utl_IPinML& iPins,
  int slot,
  LTXC::Core::RegisterBus &regBus, 
  std::map<int, double> & vohMeasMap)
{
  bool status(true);
  PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  // S6. Set all channel LIN Drive Vhigh=7V and Vlow=0V (wait 1ms before step 9).
  // S7. Set all channel LIN driver mode to Force Low (wait 0.65ms before step 9).
  DIGITAL.SetRlv(pins, 1000.0); // 1000 ohms
  DIGITAL.SetClv(pins, 1e-9);
  DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RCLOAD);
  DIGITAL.SetVih(pins, linVHigh);
  DIGITAL.SetVil(pins, linVLow);
  DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_LOW);

  dcvUtil->connectPhotoRly(iPins,
    CHSW_TRANSIENT | CHSW_HV_TERM,
    DISCONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  // S8. Close WFMS, LDR, and DIG switches (wait 0.65ms before step 9).
  dcvUtil->connectPhotoRly(iPins,
    CHSW_WFMS | CHSW_DIG | CHSW_LDR,
    CONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  if (verbose & SWITCH_STATE_INFO)
    dcvUtil->displayAllRly(iPins, "LinDigitalSwitches: before linReceiveVoh");

  // S9. MV on WFMS for all channels in parallel (avg=32). This measures Voh from LIN-Receive 
  //     digital output as reference, before loading.
  status &= doWfmsMeasure(
    iPins,
    vohMeasMap,
    linReceiveVohExpect,
    linReceiveVohLoLimit,
    linReceiveVohHiLimit,
    linReceiveVohDlogId,
    linReceiveVohDlogMsg);

  // S10. Close HV_Term and HV_Term_500 (wait 0.65ms before step 11).
  dcvUtil->connectPhotoRly(iPins,
    CHSW_HV_TERM | CHSW_HV_TERM_500,
    CONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  if (verbose & SWITCH_STATE_INFO)
    dcvUtil->displayAllRly(iPins, "LinDigitalSwitches: before linLoadedVoh");

  // S11. MV on WFMS for all channels in parallel (avg=32), ?V from step 9 should be ~-Voh/2.
  //      This measures Voh from LIN-Receive digital output loaded by LIN.
  std::map<int, double> linLoadedVohMeasMap;
  status &= doWfmsMeasure(
    iPins,
    linLoadedVohMeasMap,
    linLoadedVohExpect,
    linLoadedVohLoLimit,
    linLoadedVohHiLimit,
    linLoadedVohDlogId,
    linLoadedVohDlogMsg,
    false);

  std::map<int, double> linLoadedDeltaVohMeasMap;
  status &= logDeltaMeasure(
    iPins,
    vohMeasMap,
    linLoadedVohMeasMap,
    linLoadedDeltaVohMeasMap,
    linLoadedDeltaVohExpect,
    linLoadedDeltaVohLoLimit,
    linLoadedDeltaVohHiLimit,
    linLoadedDeltaVohDlogId,
    linLoadedDeltaVohDlogMsg);

  // S12. Open LDR (wait 0.65ms before step 13).
  dcvUtil->connectPhotoRly(iPins, CHSW_LDR, DISCONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  if (verbose & SWITCH_STATE_INFO)
    dcvUtil->displayAllRly(iPins, "LinDigitalSwitches: before linLdrOpenVoh");

  // S13. MV on WFMS for all channels in parallel (avg=32), ?V from step 11 should be ~ Voh/2.
  //      This checks that LIN 0V is no longer driven up with LDR switch open.
  std::map<int, double> linLdrOpenVohMeasMap;
  status &= doWfmsMeasure(
    iPins,
    linLdrOpenVohMeasMap,
    linLdrOpenVohExpect,
    linLdrOpenVohLoLimit,
    linLdrOpenVohHiLimit,
    linLdrOpenVohDlogId,
    linLdrOpenVohDlogMsg,
    false);

  std::map<int, double> linLdrOpenDeltaVohMeasMap;
  status &= logDeltaMeasure(
    iPins,
    linLdrOpenVohMeasMap,
    linLoadedVohMeasMap,
    linLdrOpenDeltaVohMeasMap,
    linLdrOpenDeltaVohExpect,
    linLdrOpenDeltaVohLoLimit,
    linLdrOpenDeltaVohHiLimit,
    linLdrOpenDeltaVohDlogId,
    linLdrOpenDeltaVohDlogMsg);

  // S14. Open DIG and close LDR (wait 0.65ms before step 15).
  dcvUtil->connectPhotoRly(iPins, CHSW_DIG, DISCONNECT);
  dcvUtil->connectPhotoRly(iPins, CHSW_LDR, CONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  if (verbose & SWITCH_STATE_INFO)
    dcvUtil->displayAllRly(iPins, "LinDigitalSwitches: before linDigOpenVoh");

  // S15. MV on WFMS for all channels in parallel (avg=32), ?V from step 11 should be ~ Voh/2.
  //      This checks that LIN 0V is no longer driven up with DIG switch open.
  std::map<int, double> linDigOpenVohMeasMap;
  status &= doWfmsMeasure(
    iPins,
    linDigOpenVohMeasMap,
    linDigOpenVohExpect,
    linDigOpenVohLoLimit,
    linDigOpenVohHiLimit,
    linDigOpenVohDlogId,
    linDigOpenVohDlogMsg,
    false);

  std::map<int, double> linDigOpenDeltaVohMeasMap;
  status &= logDeltaMeasure(
    iPins,
    linDigOpenVohMeasMap,
    linLoadedVohMeasMap,
    linDigOpenDeltaVohMeasMap,
    linDigOpenDeltaVohExpect,
    linDigOpenDeltaVohLoLimit,
    linDigOpenDeltaVohHiLimit,
    linDigOpenDeltaVohDlogId,
    linDigOpenDeltaVohDlogMsg);

  return status;
}

/* *************************************************************************
     Implementation of class member functions
 *****************************************************************************
******************************************************************************
Check LIN LDR Rise/Fall:
16. set LDR Receive output to low (set LDR_RECEIVE_CSR [1:0] to 0x3)
17. Set all SLMS FV=10mV for positive range (wait 2.3ms before step 22)
18. open HV_Term, close K_AC on all channels (wait 0.65ms before step 19)
19. MV on WFMS for all channels in parallel (avg=32).  This measures Vol from
    LIN-Receive digital output.
20. set odd channel LDR Receive output to high (set LDR_RECEIVE_CSR [1:0] to 0x2)
21. Set WFMS thresholds to 20%/50%/80% of Voh measured in step 9 and Vol measured in step 19.
22. set odd ch LDR outputs low and even ch LDR output high.
23. use WFMS to capture 8000 samples at 20ns resolution, which is 160us total (wait
    160us before step 24)
24. measure 20%/80% rise time for even channels and 20%/80% fall time for odd channels.
25. close SLMS_LV (not on 8ch board) and repeat steps 20 to 24.
26. calculate rise/fall time delta between SLMS_LV settings
*******************************************************************************/
bool AT1x_LinDigital::measLinDdrRiseFall(
  const utl_IPinML& iPins,
  int slot,
  LTXC::Core::RegisterBus &regBus,
  std::map<int, double> & vohMeasMap)
{
  using namespace LTXC::PHX_AT1x;
  bool status(true);
  PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
  PinGroupFilter filtByEvenPins(iPins, 2, 0);
  PinGroupFilter filtByOddPins(iPins, 2, 1);
  utl_IPinML iOddPins(filtByEvenPins.PinMLGroup());
  utl_IPinML iEvenPins(filtByOddPins.PinMLGroup());
  PinML oddPins(UTL_GetPinMLFromPgid(iOddPins.GetPgid()));
  PinML evenPins(UTL_GetPinMLFromPgid(iEvenPins.GetPgid()));

  // Define HWContext and register once, before writing to registers.
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  // S16. set LDR Receive output to low (set LDR_RECEIVE_CSR [1:0] to 0x3)
  status &= writeReceiveLevel(iPins, 0x3);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(LIN_LDR_SWITCH_DELAY * 1e6)).get());

  // S17. Set all SLMS FV=10mV for positive range (wait 2.3ms before step 22)
  VI.ForceV(pins, 0.0);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(SLMS_FV_RANGE_DELAY * 1e6)).get());

  VI.SetRailsV(pins, UTL_VOID, UTL_VOID, VI_RAILS_POSITIVE);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(SLMS_FV_RANGE_DELAY * 1e6)).get());

  if (verbose & SWITCH_STATE_INFO)
    dcvUtil->displayAllRly(iPins, "LinDigitalSwitches: before linReceiveVol");

  // S19. MV on WFMS for all channels in parallel (avg=32). This measures Vol from LIN-Receive digital output.
  std::map<int, double> volMeasMap;
  status &= doWfmsMeasure(
    iPins,
    volMeasMap,
    linReceiveVolExpect,
    linReceiveVolLoLimit,
    linReceiveVolHiLimit,
    linReceiveVolDlogId,
    linReceiveVolDlogMsg);

  const double invalidMeasure = 9999.0;
  TMU.Initialize(pins);
  TMU.SetInvalidMeasureValue(pins, invalidMeasure);

  // S18. open HV_Term, close DIG on all channels (wait 0.65ms before step 19)
  dcvUtil->connectPhotoRly(iPins, CHSW_HV_TERM, DISCONNECT);
  dcvUtil->connectPhotoRly(iPins, CHSW_DIG, CONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());
  
  std::map<int, std::map<int, double>> loHiRiseAvgMapMap;
  std::map<int, std::map<int, double>> hiLoFallAvgMapMap;
  utl_IPinML iGoodOddPins;
  utl_IPinML iGoodEvenPins;
  for (int loopIdx(0); loopIdx < 2; ++loopIdx) {
    std::map<int, double> & loHiRiseAvgMap(loHiRiseAvgMapMap[loopIdx]);
    std::map<int, double> & hiLoFallAvgMap(hiLoFallAvgMapMap[loopIdx]);

    double const slmsLvRiseFallExpect(loopIdx == 0 ? slmsLvOpenRiseFallExpect : slmsLvClosedRiseFallExpect);
    double const slmsLvRiseFallLoLimit(loopIdx == 0 ? slmsLvOpenRiseFallLoLimit : slmsLvClosedRiseFallLoLimit);
    double const slmsLvRiseFallHiLimit(loopIdx == 0 ? slmsLvOpenRiseFallHiLimit : slmsLvClosedRiseFallHiLimit);
    int const slmsLvRiseFallDlogId(loopIdx == 0 ? slmsLvOpenRiseFallDlogId : slmsLvClosedRiseFallDlogId);
    int const measCountDlogId(loopIdx == 0 ? openMeasCountDlogId : closeMeasCountDlogId);
    int const skipCountDlogId(loopIdx == 0 ? openSkipCountDlogId : closeSkipCountDlogId);
    std::string const slmsLvRiseFallDlogStr(loopIdx == 0 ? slmsLvOpenRiseFallDlogStr : slmsLvClosedRiseFallDlogStr);
    std::stringstream slmsLvRiseFallDlogMsg;
    slmsLvRiseFallDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << slmsLvRiseFallDlogStr.c_str();
    std::string const measCountDlogStr(loopIdx == 0 ? openMeasCountDlogStr : closeMeasCountDlogStr);
    std::stringstream measCountDlogMsg;
    measCountDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", SLMS_LV sw chk" << measCountDlogStr.c_str();
    std::string const skipCountDlogStr(loopIdx == 0 ? openSkipCountDlogStr : closeSkipCountDlogStr);
    std::stringstream skipCountDlogMsg;
    skipCountDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", SLMS_LV sw chk" << skipCountDlogStr.c_str();

    // S21. Set WFMS thresholds to 20%/50%/80% of Voh measured in step 9 and Vol measured in step 19.
    //      map <chan, thresholdPercent>
    UTL::PinML goodPins;
    for (utl_IPinMLIter pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
      int const chan(pinItr->GetBoardChannel());
      PinM pinM(UTL_GetPinMFromPgid((*pinItr).GetPgid()));
      double const vhigh(vohMeasMap[chan]);
      double const vlow(volMeasMap[chan]);
      double const v20Pct(vlow + 0.2*(vhigh - vlow)); // 20% point
      double const v50Pct(vlow + 0.5*(vhigh - vlow)); // 50% point
      double const v80Pct(vlow + 0.8*(vhigh - vlow)); // 80% point
      if (v80Pct > v50Pct && v50Pct > v20Pct) {
        TMULevelStruct riseFallLevels(1, v80Pct, v50Pct, v20Pct);
        double const period(resolution*samples);
        TMU.SetupWaveformMeasure(
          pinM,
          TMU_MEASURE_SE,
          riseFallLevels,
          riseFallLevels,
          period,
          resolution,
          TMU_WAVEFORM_REPETITIVE,
          1);
        goodPins += pinM;
      } else {
        std::cout << "Warning: skip " << (loopIdx == 0 ? "open" : "close")
          << " rise/fall measurement and related tests on channel (" << (chan+1)
          << ") on slot (" << slot << ") because the amplitude is too low."
          << std::endl;
      }
    }
    utl_IPinML iGoodPins(UTL_GetInternalPinML(goodPins));
    PinGroupFilter filtByGoodEvenPins(iGoodPins, 2, 0);
    PinGroupFilter filtByGoodOddPins(iGoodPins, 2, 1);
    iGoodOddPins = filtByGoodEvenPins.PinMLGroup();
    iGoodEvenPins = filtByGoodOddPins.PinMLGroup();
    PinML goodOddPins(UTL_GetPinMLFromPgid(iGoodOddPins.GetPgid()));
    PinML goodEvenPins(UTL_GetPinMLFromPgid(iGoodEvenPins.GetPgid()));

    std::map <int, double> riseTimeMeasSumMap;
    std::map <int, double> fallTimeMeasSumMap;
    std::map <int, int>    riseSkipMeasCountMap;
    std::map <int, int>    fallSkipMeasCountMap;
    std::map <int, int>    riseGoodMeasCountMap;
    std::map <int, int>    fallGoodMeasCountMap;
    std::map <int, bool>   isRiseDoneMap;
    std::map <int, bool>   isFallDoneMap;
    bool isRiseDone(false);
    bool isFallDone(false);
    while (!isRiseDone || !isFallDone) {
      // S20. Set WFMS thresholds to 20%/50%/80% of Voh measured in step 9 and Vol measured in step 19.
      // set odd channel LDR Receive output to high (set LDR_RECEIVE_CSR [1:0] to 0x2)
      status &= writeReceiveLevel(iGoodOddPins, 0x2);
      // set even channel LDR Receive output to low (set LDR_RECEIVE_CSR [1:0] to 0x3)
      status &= writeReceiveLevel(iGoodEvenPins, 0x3);
      reg.setRegisterBus( regBus );
      hwc.usDelay().wait(reg.getTag((int)(LIN_LDR_SWITCH_DELAY * 1e6)).get());

      // S22. use WFMS to capture 8000 samples at 20ns resolution, which is 160us total (wait 160us before step 24)
      TMU.Start(goodPins); // To read rise/fall time measurement average result

      // S23. set odd ch LDR outputs low and even ch LDR output high (wait 160us before step 24).
      // set odd channel LDR Receive output to low (set LDR_RECEIVE_CSR [1:0] to 0x3)
      status &= writeReceiveLevel(iGoodOddPins, 0x3);
      // set even channel LDR Receive output to high (set LDR_RECEIVE_CSR [1:0] to 0x2)
      status &= writeReceiveLevel(iGoodEvenPins, 0x2);

      TMU.Wait(goodPins);

      if (verbose & SWITCH_STATE_INFO)
        dcvUtil->displayAllRly(iPins, "LinDigitalSwitches: before ReadMeasureRise/FallTimeAverage");

      // S24. measure 20%/80% rise time for even channels and 20%/80% fall time for odd channels.
      FloatM1D loHiRiseM1D;
      TMU.ReadMeasureRiseTimeAverage(goodEvenPins, TMU_CMP_LOW, TMU_CMP_HIGH, loHiRiseM1D, UTL_VOID);
      FloatM1D hiLoFallM1D;
      TMU.ReadMeasureFallTimeAverage(goodOddPins, TMU_CMP_HIGH, TMU_CMP_LOW, hiLoFallM1D, UTL_VOID);

      int pinIdx(0);
      isFallDone = true;
      for (utl_IPinMLIter pinItr = iGoodOddPins.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
        int const chan(pinItr->GetBoardChannel());
        double hiLoFall(hiLoFallM1D[SITE_1][pinIdx]);

        if (TesterBusIf::isSimMode()) {
          hiLoFall = slmsLvRiseFallExpect;
        }
        if (hiLoFall == invalidMeasure) {
          ++fallSkipMeasCountMap[chan];
        } else {
          if (fallGoodMeasCountMap[chan] < requiredMeasCount) {
            fallTimeMeasSumMap[chan] += hiLoFall;
            ++fallGoodMeasCountMap[chan];
            if (verbose & AVG_DATA_SAMPLES)
              GenericDlog::DLog(
                /* testID   */ slmsLvRiseFallDlogId,
                /* slot     */ slot,
                /* chan     */ chan+1,
                /* value    */ hiLoFall,
                /* expected */ slmsLvRiseFallExpect,
                /* loLim    */ slmsLvRiseFallLoLimit,
                /* hiLim    */ slmsLvRiseFallHiLimit,
                /* scaling  */ DCV::DLOG_SCALE_NANO,
                /* units    */ DCV::DLOG_UNIT_SEC,
                /* comment  */ slmsLvRiseFallDlogMsg.str().c_str(),
                /* numDigits*/ 10, //DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);
          }
        }
        if (fallGoodMeasCountMap[chan] >= requiredMeasCount || fallSkipMeasCountMap[chan] > maxSkipMeasCount) {
          isFallDoneMap[chan] = true;
        } else {
          isFallDoneMap[chan] = false;
          isFallDone = false;
        }
      }

      pinIdx = 0;
      isRiseDone = true;
      for (utl_IPinMLIter pinItr = iGoodEvenPins.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
        int const chan(pinItr->GetBoardChannel());
        double loHiRise(loHiRiseM1D[SITE_1][pinIdx]);

        if (TesterBusIf::isSimMode()) {
          loHiRise = slmsLvRiseFallExpect;
        }
        if (loHiRise == invalidMeasure) {
          ++riseSkipMeasCountMap[chan];
        } else {
          if (riseGoodMeasCountMap[chan] < requiredMeasCount) {
            riseTimeMeasSumMap[chan] += loHiRise;
            ++riseGoodMeasCountMap[chan];
            if (verbose & AVG_DATA_SAMPLES)
              GenericDlog::DLog(
                /* testID   */ slmsLvRiseFallDlogId,
                /* slot     */ slot,
                /* chan     */ chan+1,
                /* value    */ loHiRise,
                /* expected */ slmsLvRiseFallExpect,
                /* loLim    */ slmsLvRiseFallLoLimit,
                /* hiLim    */ slmsLvRiseFallHiLimit,
                /* scaling  */ DCV::DLOG_SCALE_NANO,
                /* units    */ DCV::DLOG_UNIT_SEC,
                /* comment  */ slmsLvRiseFallDlogMsg.str().c_str(),
                /* numDigits*/ 10, //DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);
          }
        }
        if (riseGoodMeasCountMap[chan] >= requiredMeasCount || riseSkipMeasCountMap[chan] > maxSkipMeasCount) {
          isRiseDoneMap[chan] = true;
        } else {
          isRiseDoneMap[chan] = false;
          isRiseDone = false;
        }
      }
    }

    for (int idx(0); idx < 2; ++idx) {
      for (utl_IPinMLIter pinItr = (idx == 0 ? iGoodOddPins.Begin() : iGoodEvenPins.Begin()); !pinItr.End(); ++pinItr) {
        int const chan(pinItr->GetBoardChannel());
        std::map <int, double> & timeMeasSumMap(idx == 0 ? fallTimeMeasSumMap : riseTimeMeasSumMap);
        std::map <int, int> & skipMeasCountMap(idx == 0 ? fallSkipMeasCountMap : riseSkipMeasCountMap);
        std::map <int, int> & goodMeasCountMap(idx == 0 ? fallGoodMeasCountMap : riseGoodMeasCountMap);

        if (goodMeasCountMap[chan]) { // at least one good measurement
          double const measAvg(timeMeasSumMap[chan] / goodMeasCountMap[chan]);
          if (idx == 0)
            hiLoFallAvgMap[chan] = measAvg;
          else
            loHiRiseAvgMap[chan] = measAvg;
          if (verbose & SUPPORT_INFO)
            status &= GenericDlog::DLog(
              /* testID   */ slmsLvRiseFallDlogId,
              /* slot     */ slot,
              /* chan     */ chan+1,
              /* value    */ measAvg,
              /* expected */ slmsLvRiseFallExpect,
              /* loLim    */ slmsLvRiseFallLoLimit,
              /* hiLim    */ slmsLvRiseFallHiLimit,
              /* scaling  */ DCV::DLOG_SCALE_NANO,
              /* units    */ DCV::DLOG_UNIT_SEC,
              /* comment  */ slmsLvRiseFallDlogMsg.str().c_str(),
              /* numDigits*/ 10, //DCV::DlogDefaultPrecision,
              /*          */ DCV::STDF_RATIO_LINEAR);

          status &= GenericDlog::DLog(
            /* testID   */ measCountDlogId,
            /* slot     */ slot,
            /* chan     */ chan+1,
            /* value    */ goodMeasCountMap[chan],
            /* expected */ requiredMeasCount,
            /* loLim    */ requiredMeasCount - 0.5,
            /* hiLim    */ requiredMeasCount + 0.5,
            /* scaling  */ DCV::DLOG_SCALE_NONE,
            /* units    */ DCV::DLOG_UNIT_NONE,
            /* comment  */ measCountDlogMsg.str().c_str(),
            /* numDigits*/ 10, //DCV::DlogDefaultPrecision,
            /*          */ DCV::STDF_RATIO_LINEAR);
          if (verbose & SUPPORT_INFO) { // some good measurements and some skip count
            status &= GenericDlog::DLog(
              /* testID   */ skipCountDlogId,
              /* slot     */ slot,
              /* chan     */ chan+1,
              /* value    */ skipMeasCountMap[chan],
              /* expected */ 0,
              /* loLim    */ -maxSkipMeasCount,
              /* hiLim    */ maxSkipMeasCount,
              /* scaling  */ DCV::DLOG_SCALE_NONE,
              /* units    */ DCV::DLOG_UNIT_NONE,
              /* comment  */ skipCountDlogMsg.str().c_str(),
              /* numDigits*/ 10, //DCV::DlogDefaultPrecision,
              /*          */ DCV::STDF_RATIO_LINEAR);
          }
        } else { // none of measurement is good
          if (verbose & SUPPORT_INFO)
            status &= GenericDlog::DLog(
              /* testID   */ slmsLvRiseFallDlogId,
              /* slot     */ slot,
              /* chan     */ chan+1,
              /* value    */ 0.0, // log 0.0 for any invalid measurement
              /* expected */ slmsLvRiseFallExpect,
              /* loLim    */ slmsLvRiseFallLoLimit,
              /* hiLim    */ slmsLvRiseFallHiLimit,
              /* scaling  */ DCV::DLOG_SCALE_NANO,
              /* units    */ DCV::DLOG_UNIT_SEC,
              /* comment  */ slmsLvRiseFallDlogMsg.str().c_str(),
              /* numDigits*/ 10, //DCV::DlogDefaultPrecision,
              /*          */ DCV::STDF_RATIO_LINEAR);
          if (verbose & SUPPORT_INFO) {
            status &= GenericDlog::DLog(
              /* testID   */ skipCountDlogId,
              /* slot     */ slot,
              /* chan     */ chan+1,
              /* value    */ skipMeasCountMap[chan],
              /* expected */ 0,
              /* loLim    */ -maxSkipMeasCount,
              /* hiLim    */ maxSkipMeasCount,
              /* scaling  */ DCV::DLOG_SCALE_NONE,
              /* units    */ DCV::DLOG_UNIT_NONE,
              /* comment  */ skipCountDlogMsg.str().c_str(),
              /* numDigits*/ 10, //DCV::DlogDefaultPrecision,
              /*          */ DCV::STDF_RATIO_LINEAR);
          }
        }
      }
    }

    // S25. close SLMS_LV (not on 8ch board) and repeat steps 20 to 24.
    dcvUtil->connectSlmsRly(iPins, SLMS_LV, CONNECT);
    reg.setRegisterBus( regBus );
    hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());
  }

  // S26. calculate rise/fall time delta between SLMS_LV settings
  for (utl_IPinMLIter pinItr = iGoodOddPins.Begin(); !pinItr.End(); ++pinItr) {
    int const chan(pinItr->GetBoardChannel());
    double const hiLoFallDiff(hiLoFallAvgMapMap[1][chan] - hiLoFallAvgMapMap[0][chan]);

    status &= GenericDlog::DLog(
      /* testID   */ slmsLvClosedOpenRiseFallDlogId,
      /* slot     */ slot,
      /* chan     */ chan+1,
      /* value    */ hiLoFallDiff,
      /* expected */ slmsLvClosedOpenRiseFallExpect,
      /* loLim    */ slmsLvClosedOpenRiseFallLoLimit,
      /* hiLim    */ slmsLvClosedOpenRiseFallHiLimit,
      /* scaling  */ DCV::DLOG_SCALE_NANO,
      /* units    */ DCV::DLOG_UNIT_SEC,
      /* comment  */ slmsLvClosedOpenRiseFallDlogMsg.str().c_str(),
      /* numDigits*/ 10, //DCV::DlogDefaultPrecision,
      /*          */ DCV::STDF_RATIO_LINEAR);
  }

  for (utl_IPinMLIter pinItr = iGoodEvenPins.Begin(); !pinItr.End(); ++pinItr) {
    int const chan(pinItr->GetBoardChannel());
    double const loHiRiseDiff(loHiRiseAvgMapMap[1][chan] - loHiRiseAvgMapMap[0][chan]);

    status &= GenericDlog::DLog(
      /* testID   */ slmsLvClosedOpenRiseFallDlogId,
      /* slot     */ slot,
      /* chan     */ chan+1,
      /* value    */ loHiRiseDiff,
      /* expected */ slmsLvClosedOpenRiseFallExpect,
      /* loLim    */ slmsLvClosedOpenRiseFallLoLimit,
      /* hiLim    */ slmsLvClosedOpenRiseFallHiLimit,
      /* scaling  */ DCV::DLOG_SCALE_NANO,
      /* units    */ DCV::DLOG_UNIT_SEC,
      /* comment  */ slmsLvClosedOpenRiseFallDlogMsg.str().c_str(),
      /* numDigits*/ 10, //DCV::DlogDefaultPrecision,
      /*          */ DCV::STDF_RATIO_LINEAR);
  }

  return status;
}

bool AT1x_LinDigital::runtest(const utl_IPinML& iPins, DcvMode dcvMode)
{
  bool status(true);
  PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));

  // generic parameters
  DiagSupportLib::GetCharParameter("Verbose", verbose);
  DiagSupportLib::GetCharParameter("WfmsAvgCount", wfmsAvgCount);
  DiagSupportLib::GetCharParameter("TimingAvgCount", timingAvgCount);
  DiagSupportLib::GetCharParameter("LinVHigh", linVHigh);
  DiagSupportLib::GetCharParameter("LinVLow", linVLow);
  DiagSupportLib::GetCharParameter("Samples", samples);
  DiagSupportLib::GetCharParameter("Resolution", resolution);
  DiagSupportLib::GetCharParameter("RequiredMeasCount", requiredMeasCount);
  DiagSupportLib::GetCharParameter("MaxSkipMeasCount", maxSkipMeasCount);

  DiagSupportLib::GetTaskLimits("HighLevel", highLevelExpect, highLevelLoLimit, highLevelHiLimit, 0, 0, 0);
  DiagSupportLib::GetTaskLimits("LowLevel", lowLevelExpect, lowLevelLoLimit, lowLevelHiLimit, 0, 0, 0);
  DiagSupportLib::GetTaskLimits("LinReceiveVoh", linReceiveVohExpect, linReceiveVohLoLimit, linReceiveVohHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("LinLoadedVoh", linLoadedVohExpect, linLoadedVohLoLimit, linLoadedVohHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("LinLoadedDeltaVoh", linLoadedDeltaVohExpect, linLoadedDeltaVohLoLimit, linLoadedDeltaVohHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("LinLdrOpenVoh", linLdrOpenVohExpect, linLdrOpenVohLoLimit, linLdrOpenVohHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("LinLdrOpenDeltaVoh", linLdrOpenDeltaVohExpect, linLdrOpenDeltaVohLoLimit, linLdrOpenDeltaVohHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("LinDigOpenVoh", linDigOpenVohExpect, linDigOpenVohLoLimit, linDigOpenVohHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("LinDigOpenDeltaVoh", linDigOpenDeltaVohExpect, linDigOpenDeltaVohLoLimit, linDigOpenDeltaVohHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("LinReceiveVol", linReceiveVolExpect, linReceiveVolLoLimit, linReceiveVolHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("SlmsLvOpenRiseFall", slmsLvOpenRiseFallExpect, slmsLvOpenRiseFallLoLimit, slmsLvOpenRiseFallHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("SlmsLvClosedRiseFall", slmsLvClosedRiseFallExpect, slmsLvClosedRiseFallLoLimit, slmsLvClosedRiseFallHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("SlmsLvClosedOpenRiseFall", slmsLvClosedOpenRiseFallExpect, slmsLvClosedOpenRiseFallLoLimit, slmsLvClosedOpenRiseFallHiLimit, 0.0, 0.0, 0.0);

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().enableLog();

  dcvUtil = AT1xDcvUtil::getInstance();

  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  dcvUtil->disconnectAll (iPins); // disconnect all relays.

  // iterate per cage. S2S aligns the slots within a cage to each others.
  PinGroupFilter filtGrpBy1(iPins, 1 );
  CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
  for (CageIPinMLMap::iterator cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++ ) {
    int const cageNum((*cageItr).first);
    const utl_IPinML ThisCagePinML = ((*cageItr).second); // this contains all the selected pins for this cage
    // get per slot PinML 
    PinGroupFilter filtPinsPerSlot(ThisCagePinML, 1); // use pin filter to get all pins per slot for testing.

    SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());
    SlotIPinMLMap::iterator slotItr;
    
    thctlSlotNum = FIRST_THCTL_SLOT;
    if (cageNum==1)
      thctlSlotNum = SECOND_THCTL_SLOT;

    // Iterate over slots
    for (slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr) {
      utl_IPinML iPinsPerSlot = ((*slotItr).second); // this contains all the pins for this slot 
      PinML pinsPerSlot = UTL_GetPinMLFromPgid(iPinsPerSlot.GetPgid());
      int const slot((*iPinsPerSlot.Begin()).GetBoardSlot());
      int const firstChan((*iPinsPerSlot.Begin()).GetBoardChannel());
      PinM firstPinM(UTL_GetPinMFromPgid((*iPinsPerSlot.Begin()).GetPgid()));
      utl_IPinML firstIPin(UTL_GetInternalPinML(firstPinM));

      Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
       const unsigned int segment = 2;  // THC FPGA is in bus seg 2
      Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segment)); // need to get the regBus for the current slot

      std::map <int, utl_IPinML> iPinsAcrossSlmsMap;
      std::map <int, PinML> pinsAcrosSlmsMap;
      dcvUtil->getPinsAcrossSlmsMap(iPinsPerSlot, iPinsAcrossSlmsMap, pinsAcrosSlmsMap);

      for (std::map < int, utl_IPinML >::iterator itr(iPinsAcrossSlmsMap.begin()); itr != iPinsAcrossSlmsMap.end(); ++itr) {
        utl_IPinML iPinsAcrossSlms((*itr).second);
        PinML pinsAcrossSlms(pinsAcrosSlmsMap[(*itr).first]);

        VI.Connect(pinsAcrossSlms, VI_TO_DUT, VI_MODE_LOCAL);
        reg.setRegisterBus( regBus );
        hwc.usDelay().wait(reg.getTag((int)(SLMS_DELAY * 1e6)).get());
 
        // Since VI.Connect connects SLMS_LV and SLMS, need to undo it here
        dcvUtil->connectSlmsRly(iPins, SLMS_LV, DISCONNECT);
        reg.setRegisterBus( regBus );
        hwc.usDelay().wait(reg.getTag((int)(SLMS_DELAY * 1e6)).get());

        // S0. close all ch K_AC (wait 0.65ms before step 19)
        if (!dcvUtil->connectMechaRly(iPinsAcrossSlms, CHSW_K_AC, CONNECT))
          return false;
        reg.setRegisterBus( regBus );
        hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

        status &= checkLdrLevels(iPinsAcrossSlms, slot, regBus);
        std::map<int, double> vohMeasMap;
        status &= measLinDdrVoh(iPinsAcrossSlms, slot, regBus, vohMeasMap);
        status &= measLinDdrRiseFall(iPinsAcrossSlms, slot, regBus, vohMeasMap);

        // Clean up:
        // S27. open photo relays (WFMS, LDR, DIG, and HV_Term_500) (wait 0.65ms before step 28).
        // S28. open K_AC and SLMS_LV (wait 0.65ms before exiting).
        dcvUtil->connectPhotoRly(iPinsAcrossSlms,
          CHSW_WFMS    |
          CHSW_LDR     |
          CHSW_DIG     |
          CHSW_HV_TERM |
          CHSW_HV_TERM_500,
          DISCONNECT);
        reg.setRegisterBus( regBus );
        hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

        dcvUtil->connectSlmsRly(iPinsAcrossSlms, SLMS_LV, DISCONNECT);

        if (!dcvUtil->connectMechaRly(iPinsAcrossSlms, CHSW_K_AC, DISCONNECT))
          return false;
        reg.setRegisterBus( regBus );
        hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

        VI.Disconnect(pinsAcrossSlms);
        reg.setRegisterBus( regBus );
        hwc.usDelay().wait(reg.getTag((int)(SLMS_DELAY * 1e6)).get());
      }
    } //for (slotItr = 
  } //for (CageIPinMLMap::iterator cageItr

  dcvUtil->disconnectAll(iPins); // disconnect all relays.

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().disableLog();

  return status;
}

/* *************************************************************************
     Implementation of class member functions
 *****************************************************************************
******************************************************************************
Execute method for LIN Digital Signaling and switches checker:
Use FPGA registers to check LDR drive and Receive pins via a loopback configuration.
Then it checks the LIN Receive digital output resistor value and functionality of
associated switches.  This is done by loading the Receive output with LIN. Then SLMS_LV
switch is checked for stuck in closed position by using LIN Receive digital output
edge to check the DUT node capacitance. All channels should be done in parallel.

Since it is a long sequence of test, it is divided into 3 sections:
1. checkLdrLevels:     check LDR high and low levels
2. measLinDdrVoh:      measure LIN LDR Voh
3. measLinDdrRiseFall: measure LIN LDR Rise/Fall

Detailed steps:
0. close all ch K_AC (wait 0.65ms before step 19)
0a (from step 17). Set all SLMS FV=10mV for positive range (wait 6ms before step 22)
1. set LDR Receive output to low (set LDR_RECEIVE_CSR [1:0] to 0x3)
2. set LDR drive mode to PATTERN (set LDR_DRIVE_CSR [1:0] to 0x1) (wait 10us before step 3).
3. check state of LDR drive input level (DBG_LDR_CURRENT_DRIVE_LVL)
4. set LDR Receive output to high (set LDR_RECEIVE_CSR [1:0] to 0x2) (wait 10us before step 3).
5. check state of LDR drive input level (DBG_LDR_CURRENT_DRIVE_LVL)

6. Set all channel LIN Drive Vhigh=7V and Vlow=0V (wait 1ms before step 9).
7. Set all channel LIN driver mode to Force Low (wait 0.65ms before step 9).
8. Close WFMS, LDR, and DIG switches (wait 0.65ms before step 9).
9. MV on WFMS for all channels in parallel (avg=32). This measures Voh from LIN-Receive digital
   output as reference, before loading.
10. Close HV_Term and HV_Term_500 (wait 0.65ms before step 11).
11. MV on WFMS for all channels in parallel (avg=32), ?V from step 9 should be ~-Voh/2.
    This measures Voh from LIN-Receive digital output loaded by LIN.
12. Open LDR (wait 0.65ms before step 13).
13. MV on WFMS for all channels in parallel (avg=32), ?V from step 11 should be ~ Voh/2.
    This checks that LIN 0V is no longer driven up with LDR switch open.
14. Open DIG and close LDR (wait 0.65ms before step 15).
15. MV on WFMS for all channels in parallel (avg=32), ?V from step 11 should be ~ Voh/2.
    This checks that LIN 0V is no longer driven up with DIG switch open.

16. set LDR Receive output to low (set LDR_RECEIVE_CSR [1:0] to 0x3)
17. Set all SLMS FV=10mV for positive range (wait 2.3ms before step 22)
18. open HV_Term, close DIG on all channels (wait 0.65ms before step 19)
19. MV on WFMS for all channels in parallel (avg=32).  This measures Vol from LIN-Receive
    digital output.
20. Set WFMS thresholds to 20%/50%/80% of Voh measured in step 9 and Vol measured in step 19.
21. set odd channel LDR Receive output to high (set LDR_RECEIVE_CSR [1:0] to 0x2)
22. use WFMS to capture 8000 samples at 20ns resolution, which is 160us total.
23. set odd ch LDR outputs low and even ch LDR output high (wait 160us before step 24).
24. measure 20%/80% rise time for even channels and 20%/80% fall time for odd channels.
24a. repeat steps 21 to 24 to calculate average of 10 measurements for rise/fall times,
    skip if measurement is not valid (no edge detected) but limit the number of skipped
    measurements to 20 (data log all in verbose)
25. close SLMS_LV (no switch on 8ch board) and repeat steps 21 to 24a.
26. calculate rise/fall time delta between SLMS_LV settings
Clean up:
27. open photo relays except SLMS_LV (WFMS, LDR, DIG, and HV_Term_500) (wait 0.65ms before step 28).
28. open K_AC and SLMS_LV (wait 0.65ms before exiting).

LTXC::DCVAPI::DiagStatus AT1x_LinDigital::Execute(const utl_IPinML& iPins)
returns DiagStatus
input : full pin list
*******************************************************************************/
LTXC::DCVAPI::DiagStatus AT1x_LinDigital::Execute(const utl_IPinML& iPins)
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

void AT1x_LinDigital::TaskCleanup(const utl_IPinML& iPins)
{
  AT1xDcvUtil::getInstance()->disconnectAll (iPins);
}
