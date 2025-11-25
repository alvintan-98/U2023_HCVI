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
// Module : AT1x_ResistanceLeakage.cpp
// Created: 09/14/2017
// Purpose: Implementation of AT1x_ResistanceLeakage Check task.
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
#include "AT1x_ResistanceLeakage.h"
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

AT1x_ResistanceLeakage::AT1x_ResistanceLeakage()
{
  AT1xDcvUtil::getInstance()->getPerBoardFirstSegRsrcMap(perBoardFirstSegRsrcMap);
  slmsLeak100VDlogId = 1;
  dutTraceLeak100VRawDlogId = slmsLeak100VDlogId + 10;
  dutTraceLeak100VDlogId = dutTraceLeak100VRawDlogId + 10;
  tdCurrent100VDlogId = dutTraceLeak100VDlogId + 10;
  tdRes100VDlogId = tdCurrent100VDlogId + 10;
  calLoadCurrent100VDlogId = tdRes100VDlogId + 10;
  calLoadRes100VDlogId = calLoadCurrent100VDlogId + 10;
  wfmsInputCurrent28VDlogId = calLoadRes100VDlogId + 10;
  wfmsInputCurrent14VDlogId = wfmsInputCurrent28VDlogId + 10;
  wfmsInputCurrent0VDlogId = wfmsInputCurrent14VDlogId + 10;
  ldrReceiveVolOpenDlogId = wfmsInputCurrent0VDlogId + 10;
  ldrReceiveVolLoadedDlogId = ldrReceiveVolOpenDlogId + 10;
  ldrReceiveLoadedCurrentDlogId = ldrReceiveVolLoadedDlogId + 10;
  ldrReceiveRoutDlogId = ldrReceiveLoadedCurrentDlogId + 10;
  slmsRoutDlogId = ldrReceiveRoutDlogId + 10;

  slmsLeak100VDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", SLMS Leakage 100V";
  dutTraceLeak100VRawDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", DUT Trace Leakage 100V raw";
  dutTraceLeak100VDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", DUT Trace Leakage 100V";
  tdCurrent100VDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Transient Current 100V";
  tdRes100VDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Transient R 100V";

  calLoadCurrent100VDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", CAL Load Current 100V";
  calLoadRes100VDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", CAL Load R 100V";
  wfmsInputCurrent28VDlogStr = ", WFMS Input Current 28V";
  wfmsInputCurrent14VDlogStr = ", WFMS Input Current 14V";
  wfmsInputCurrent0VDlogStr  = ", WFMS Input Current 0V";
  ldrReceiveVolOpenDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", LDR Receive Vol open";
  ldrReceiveVolLoadedDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", LDR Receive Vol loaded";
  ldrReceiveLoadedCurrentDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", LDR Receive Iload";
  ldrReceiveRoutDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", LDR Receive Rout";
  slmsRoutDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", SLMS Rout";
}

bool AT1x_ResistanceLeakage::doWfmsVMeasure(
  const utl_IPinML& iPins,
  std::map<int, double> & measMap,
  double measExpect,
  double loLimit,
  double hiLimit,
  int dlogId,
  const std::stringstream & dlogMsg)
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
      double const wfmsMeas(wfmsMeass[measIdx]);
      wfmsMeasSum += wfmsMeas;
      if (verbose & AVG_DATA_SAMPLES) {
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
    }
    double const wfmsAvgMeas(wfmsMeasSum / wfmsAvgCount);
    measMap[chan] = wfmsAvgMeas;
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

bool AT1x_ResistanceLeakage::doSlmsIMeasure(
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
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  for (utl_IPinMLIter pinItr(iPins.Begin()); !pinItr.End(); ++pinItr) {
    int const slot(pinItr->GetBoardSlot());
    int const chan(pinItr->GetBoardChannel());
    PinM pinM(UTL_GetPinMFromPgid((*pinItr).GetPgid()));

    double iAvgMeas(0.0);
    FloatM utlVoidM(1);
    utlVoidM = UTL_VOID;
    FloatM iMeasM;
    if (verbose & AVG_DATA_SAMPLES) {
      double iMeasSum(0.0);
      for (int measIdx(0); measIdx < slmsAvgCount; ++measIdx) {
        // wait 20 us between two measure samples
        hwc.usDelay().wait(reg.getTag((int)(MI_MEAS_SAMPLE_DELAY * 1e6)).get());

        VI.MeasureIAverage(pinM, iMeasM, utlVoidM);

        double iMeas(iMeasM[SITE_1]);
        if (TesterBusIf::isSimMode()) // should be close to zero with open connection
          iMeas = measExpect;
        iMeasSum += iMeas;

        status &= GenericDlog::DLog(
          /* testID   */ dlogId,
          /* slot     */ slot,
          /* chan     */ chan+1,
          /* value    */ iMeas,
          /* expected */ measExpect,
          /* loLim    */ loLimit,
          /* hiLim    */ hiLimit,
          /* scaling  */ DCV::DLOG_SCALE_MICRO,
          /* units    */ DCV::DLOG_UNIT_AMP,
          /* comment  */ dlogMsg.str().c_str(),
          /* numDigits*/ 10, //DCV::DlogDefaultPrecision,
          /*          */ DCV::STDF_RATIO_LINEAR);
      }
      iAvgMeas = iMeasSum / slmsAvgCount;
    } else {
      VI.MeasureIAverage(pinM, iMeasM, utlVoidM);
      iAvgMeas = iMeasM[SITE_1];
      if (TesterBusIf::isSimMode()) // should be close to zero with open connection
        iAvgMeas = measExpect;
    }

    measMap[chan] = iAvgMeas;

    if (needToLog || (verbose & SUPPORT_INFO))
      status &= GenericDlog::DLog(
        /* testID   */ dlogId,
        /* slot     */ slot,
        /* chan     */ chan+1,
        /* value    */ iAvgMeas,
        /* expected */ measExpect,
        /* loLim    */ loLimit,
        /* hiLim    */ hiLimit,
        /* scaling  */ DCV::DLOG_SCALE_MICRO,
        /* units    */ DCV::DLOG_UNIT_AMP,
        /* comment  */ dlogMsg.str().c_str(),
        /* numDigits*/ 10, //DCV::DlogDefaultPrecision,
        /*          */ DCV::STDF_RATIO_LINEAR);
  }
  return status;
}

/* *************************************************************************
     Implementation of class member functions
 *****************************************************************************
******************************************************************************
Measure current using SLMS:
1.  Set SLMS FV=100V (wait 2.3ms before step 3).
2.  Connect K_DC, VI, and Transient for all channels (wait 0.65ms before step 5).
    Also checks leakage to VI pogo.
3.  SLMS MI measure SLMS leakage (avg=32) all channels in parallel. Since each SLMS
    buffer drives 4 channels, each 4 channels will have the same measurement, the total
    leakage for all 4 channels.
4.  Connect SLMS_LV for all channels, and disconnect all Transient (wait 0.65ms before step 4a).
4a. Connect SLMS for all channels (wait 1.75ms before step 5).
5.  SLMS MI measure DUT trace leakage (avg=32) all channels in parallel. Since each SLMS
    buffer drives 4 channels, each 4 channels will have the same measurement, the total leakage
    for all 4 channels.  This measured current will also be in all of the following measurements.
6.  Connect Transient for 1st measurement group (ch1-4, 17-20, 33-36, 49-52) (wait 0.65ms before step 7).
7.  SLMS MI measure transient detect current in 4 passes (avg=32, using Transient switch to
    select measurement channels), and calculate Resistance (R=100/Imeas).

8.  Disconnect all ch Transient, and connect all ch K_AC (wait 0.65ms before step 8a).
    OK to connect K_AC even though SLMS is connected because nothing passed K_AC is connected.
8a. connect ch1 CAL, ch1-16 SEG_CAL, and CAL_100uA_LOAD (wait 0.65ms before step 9).
9.  Ch1 SLMS MI measure CAL load current (avg=32), and calculate Resistance (R=100/Imeas).
10. Disconnect ch1 CAL, ch1-16 SEG_CAL, and CAL_100uA_LOAD, and connect WFMS for 1st measurement
    group (wait 0.65ms before step 11).
11. SLMS MI measure WFMS input current in 4 passes (avg=32, using WFMS switch to select measurement channels).
12. Set SLMS FV=14 (wait 0.16ms) and repeat step 11.
13. Repeat step 12 for SLMS FV=0V.
*******************************************************************************/
bool AT1x_ResistanceLeakage::measCurrentUsingSlms(const utl_IPinML& iPins, int slot, Core::RegisterBus &regBus)
{
  bool status(true);
  PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(SLMS_DELAY * 1e6)).get());

  // Since connectDutRly connect SLMS_LV and SLMS, need to undo it here
  dcvUtil->connectSlmsRly(iPins, SLMS_LV, DISCONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(SLMS_DELAY * 1e6)).get());

  // 1. Connect K_DC, and Transient for all channels (K_AC) (wait 0.65ms before step 5).
  if (!dcvUtil->connectMechaRly(iPins, CHSW_K_DC, CONNECT))
    return false;

  VI.ForceV(pins, 0.0);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(SLMS_FV_RANGE_DELAY * 1e6)).get());

  VI.SetRailsV(pins, UTL_VOID, UTL_VOID, VI_RAILS_POSITIVE);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(SLMS_FV_RANGE_DELAY * 1e6)).get());

  // Vrf:
  // S1. Set SLMS FV=100V (wait 2.3ms before step 3).
  VI.ForceV(pins, slmsVForce100V);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(SLMS_FV_RANGE_DELAY * 1e6)).get());

  // Vrf:
  // S2. connect VI and Transient for all channels
  dcvUtil->connectPhotoRly(iPins, CHSW_VI | CHSW_TRANSIENT, CONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  // Vrf:
  // S3. SLMS MI measure SLMS leakage (avg=32) all channels in parallel. Since each SLMS
  //     buffer drives 4 channels, each 4 channels will have the same measurement, the total
  //     leakage for all 4 channels.
  if (verbose & SWITCH_STATE_INFO)
    dcvUtil->displayAllRly(iPins, "ResistanceLeakage: before slmsLeak100VMeas");

  std::map<int, double> slmsLeak100VMeasMap; 
  status &= doSlmsIMeasure(
    iPins,
    slmsLeak100VMeasMap,
    slmsLeak100VExpect,
    slmsLeak100VLoLimit,
    slmsLeak100VHiLimit,
    slmsLeak100VDlogId,
    slmsLeak100VDlogMsg);
    
  // Vrf:
  // S4.  Connect SLMS_LV for all channels, and disconnect all Transient (wait 0.65ms before step 4a).
  // S4a. Connect SLMS for all channels (wait 1.75ms before step 5).
  dcvUtil->connectSlmsRly(iPins, SLMS_HV, CONNECT);

  dcvUtil->connectPhotoRly(iPins, CHSW_TRANSIENT, DISCONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(SLMS_DELAY * 1e6)).get());

  // Vrf:
  // S5. SLMS MI measure DUT trace leakage (avg=32) all channels in parallel. Since each SLMS
  //     buffer drives 4 channels, each 4 channels will have the same measurement, the total
  //     leakage for all 4 channels.  This measured current will also be in all of the following measurements.
  if (verbose & SWITCH_STATE_INFO)
    dcvUtil->displayAllRly(iPins, "ResistanceLeakage: before slmsTraceLeakMeas");

  std::map<int, double> slmsTraceLeakMeasMap; 
  status &= doSlmsIMeasure(
    iPins,
    slmsTraceLeakMeasMap,
    dutTraceLeak100VRawExpect,
    dutTraceLeak100VRawLoLimit,
    dutTraceLeak100VRawHiLimit,
    dutTraceLeak100VRawDlogId,
    dutTraceLeak100VRawDlogMsg,
    false);

  for (utl_IPinMLIter pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
    int const chan(pinItr->GetBoardChannel());
    double dutTraceLeak(slmsTraceLeakMeasMap[chan] - slmsLeak100VMeasMap[chan]);
    if (TesterBusIf::isSimMode())
      dutTraceLeak = dutTraceLeak100VExpect;

    status &= GenericDlog::DLog(
      /* testID   */ dutTraceLeak100VDlogId,
      /* slot     */ slot,
      /* chan     */ chan+1,
      /* value    */ dutTraceLeak,
      /* expected */ dutTraceLeak100VExpect,
      /* loLim    */ dutTraceLeak100VLoLimit,
      /* hiLim    */ dutTraceLeak100VHiLimit,
      /* scaling  */ DCV::DLOG_SCALE_MICRO,
      /* units    */ DCV::DLOG_UNIT_AMP,
      /* comment  */ dutTraceLeak100VDlogMsg.str().c_str(),
      /* numDigits*/ 10, //DCV::DlogDefaultPrecision,
      /*          */ DCV::STDF_RATIO_LINEAR);
  }

  // Vrf:
  // S6. Connect Transient for 1st measurement group (wait 0.65ms before step 7)
  dcvUtil->connectPhotoRly(iPins, CHSW_TRANSIENT, CONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  // Vrf:
  // S7. SLMS MI measure transient detect current in 4 passes (avg=32, using Transient
  //    switch to select measurement channels), and calculate Resistance (R=28/Imeas).

  if (verbose & SWITCH_STATE_INFO)
    dcvUtil->displayAllRly(iPins, "ResistanceLeakage: before slmsTdMeas");

  std::map<int, double> slmsTdMeasMap; 
  status &= doSlmsIMeasure(
    iPins,
    slmsTdMeasMap,
    tdCurrent100VExpect,
    tdCurrent100VLoLimit,
    tdCurrent100VHiLimit,
    tdCurrent100VDlogId,
    tdCurrent100VDlogMsg);

  for (utl_IPinMLIter pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
    int const chan(pinItr->GetBoardChannel());

    double const tdRes(slmsVForce100V/slmsTdMeasMap[chan]);
    status &= GenericDlog::DLog(
      /* testID   */ tdRes100VDlogId,
      /* slot     */ slot,
      /* chan     */ chan+1,
      /* value    */ tdRes,
      /* expected */ tdRes100VExpect,
      /* loLim    */ tdRes100VLoLimit,
      /* hiLim    */ tdRes100VHiLimit,
      /* scaling  */ DCV::DLOG_SCALE_AUTO,
      /* units    */ DCV::DLOG_UNIT_OHM,
      /* comment  */ tdRes100VDlogMsg.str().c_str(),
      /* numDigits*/ DCV::DlogDefaultPrecision,
      /*          */ DCV::STDF_RATIO_LINEAR);
  }
  // Vrf:
  // S8. Disconnect all ch Transient, and connect all ch K_AC (wait 0.65ms before step 8a).
  dcvUtil->connectPhotoRly(iPins, CHSW_TRANSIENT, DISCONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  // Vrf:
  // S8a. connect ch1 CAL, ch1-16 SEG_CAL, and CAL_100uA_LOAD (wait 0.65ms before step 9).
  PinM firstPinM(UTL_GetPinMFromPgid((*iPins.Begin()).GetPgid()));
  utl_IPinML firstIPin(UTL_GetInternalPinML(firstPinM));
  int const firstChan((*iPins.Begin()).GetBoardChannel());

  // per board
  dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrcMap[slot],
    CALSW_CAL_100UA_LOAD,
    CONNECT);
  // per channel and segment
  dcvUtil->connectPhotoRly(firstIPin,
    CHSW_CAL      |
    CALSW_SEG_CAL,
    CONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());
  
  // Vrf:
  // S9. Ch1 SLMS MI measure CAL load current (avg=32), and calculate Resistance (R=100/Imeas).
  if (verbose & SWITCH_STATE_INFO)
    dcvUtil->displayAllRly(firstIPin, "ResistanceLeakage: before calLoadMeas");
  std::map<int, double> calLoadMeasMap; 
  status &= doSlmsIMeasure(
    firstIPin,
    calLoadMeasMap,
    calLoadCurrent100VExpect,
    calLoadCurrent100VLoLimit,
    calLoadCurrent100VHiLimit,
    calLoadCurrent100VDlogId,
    calLoadCurrent100VDlogMsg);

  double const calLoadRes(slmsVForce100V/calLoadMeasMap[firstChan]);
  status &= GenericDlog::DLog(
    /* testID   */ calLoadRes100VDlogId,
    /* slot     */ slot,
    /* chan     */ firstChan+1,
    /* value    */ calLoadRes,
    /* expected */ calLoadRes100VExpect,
    /* loLim    */ calLoadRes100VLoLimit,
    /* hiLim    */ calLoadRes100VHiLimit,
    /* scaling  */ DCV::DLOG_SCALE_AUTO,
    /* units    */ DCV::DLOG_UNIT_OHM,
    /* comment  */ calLoadRes100VDlogMsg.str().c_str(),
    /* numDigits*/ DCV::DlogDefaultPrecision,
    /*          */ DCV::STDF_RATIO_LINEAR);

  // Vrf:
  // S10 Disconnect ch1 CAL, ch1-16 SEG_CAL, and CAL_100uA_LOAD
  // per channel and segment
  dcvUtil->connectPhotoRly(firstIPin,
    CHSW_CAL      |
    CALSW_SEG_CAL,
    DISCONNECT);
  // per board
  dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrcMap[slot],
    CALSW_CAL_100UA_LOAD,
    DISCONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  // It is OK to connect K_AC even though SLMS is connected because nothing passed K_AC is connected.
  if (!dcvUtil->connectMechaRly(iPins, CHSW_K_AC, CONNECT, true))
    return false;
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  std::vector<double> slmsFvs;
  slmsFvs.push_back(slmsVForce28V);
  slmsFvs.push_back(slmsVForce14V);
  slmsFvs.push_back(slmsVForce0V);
  
  std::vector<double> wfmsInputCurrentExpects;
  wfmsInputCurrentExpects.push_back(wfmsInputCurrent28VExpect);
  wfmsInputCurrentExpects.push_back(wfmsInputCurrent14VExpect);
  wfmsInputCurrentExpects.push_back(wfmsInputCurrent0VExpect);

  std::vector<double> wfmsInputCurrentLoLimits;
  wfmsInputCurrentLoLimits.push_back(wfmsInputCurrent28VLoLimit);
  wfmsInputCurrentLoLimits.push_back(wfmsInputCurrent14VLoLimit);
  wfmsInputCurrentLoLimits.push_back(wfmsInputCurrent0VLoLimit);

  std::vector<double> wfmsInputCurrentHiLimits;
  wfmsInputCurrentHiLimits.push_back(wfmsInputCurrent28VHiLimit);
  wfmsInputCurrentHiLimits.push_back(wfmsInputCurrent14VHiLimit);
  wfmsInputCurrentHiLimits.push_back(wfmsInputCurrent0VHiLimit);

  std::vector<int> wfmsInputCurrentDlogIds;
  wfmsInputCurrentDlogIds.push_back(wfmsInputCurrent28VDlogId);
  wfmsInputCurrentDlogIds.push_back(wfmsInputCurrent14VDlogId);
  wfmsInputCurrentDlogIds.push_back(wfmsInputCurrent0VDlogId);

  std::vector<std::string> wfmsInputCurrenDlogStrs;
  wfmsInputCurrenDlogStrs.push_back(wfmsInputCurrent28VDlogStr);
  wfmsInputCurrenDlogStrs.push_back(wfmsInputCurrent14VDlogStr);
  wfmsInputCurrenDlogStrs.push_back(wfmsInputCurrent0VDlogStr);

  for (int tpIdx(0); tpIdx < 3; ++tpIdx) {
    double const slmsFv(slmsFvs[tpIdx]);
    double const wfmsInputCurrentExpect(wfmsInputCurrentExpects[tpIdx]);
    double const wfmsInputCurrentLoLimit(wfmsInputCurrentLoLimits[tpIdx]);
    double const wfmsInputCurrentHiLimit(wfmsInputCurrentHiLimits[tpIdx]);
    int const wfmsInputCurrentDlogId(wfmsInputCurrentDlogIds[tpIdx]);
    std::string const wfmsInputCurrenDlogStr(wfmsInputCurrenDlogStrs[tpIdx]);
    std::stringstream wfmsInputCurrenDlogMsg;
    wfmsInputCurrenDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << wfmsInputCurrenDlogStr.c_str();
    
    // Vrf:
    // S9a. Set SLMS FV=28 (wait 0.16ms).
    // S12. Set SLMS FV=14 (wait 0.16ms) and repeat step 11.
    // S13. Repeat step 12 for SLMS FV=0V.
    VI.ForceV(pins, slmsFv);

    // Vrf:
    // S10. connect WFMS for 1st measurement group (wait 0.65ms before step 11).
    dcvUtil->connectPhotoRly(iPins, CHSW_WFMS, CONNECT);
    reg.setRegisterBus( regBus );
    hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

    // Vrf:
    // S11. SLMS MI measure WFMS input current in 4 passes (avg=32, using WFMS switch to select measurement channels).
    if (verbose & SWITCH_STATE_INFO)
      dcvUtil->displayAllRly(iPins, "ResistanceLeakage: before wfmsInputMeas");

    std::map<int, double> wfmsInputMeasMap; 
    status &= doSlmsIMeasure(
      iPins,
      wfmsInputMeasMap,
      wfmsInputCurrentExpect,
      wfmsInputCurrentLoLimit,
      wfmsInputCurrentHiLimit,
      wfmsInputCurrentDlogId,
      wfmsInputCurrenDlogMsg);
 
    // Vrf:
    // S10. Disconnect WFMS for all channels, 
    dcvUtil->connectPhotoRly(iPins, CHSW_WFMS, DISCONNECT);
    reg.setRegisterBus( regBus );
    hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());
  }

  return status;
}
  
/* *************************************************************************
     Implementation of class member functions
 *****************************************************************************
******************************************************************************
Measure voltage using WFMS:
14. Disconnect all SLMS, and connect all WFMS, DIG, and LDR switches (wait 1.75ms before step 14a).
14a. Disconnect all SLMS_LV (wait 0.65ms before step 16).
15. set LDR receive output to low (set LDR_RECEIVE_CSR [1:0] to 0x3)
16. Use WFMS MV to measure Vol for LDR receive output all channels in parallel (avg=32).
17. Set SLMS FV=1.5V (wait 0.16ms before step 19).
18. Connect SLMS for 1st measurement group (wait 0.65ms before step 19).
19. Use WFMS MV to measure loaded Vol (avg=32) and SLMS MI to measure Iload (avg=32), both for 1st measurement group.
20. Repeat steps 18 and 19 for other 3 measurement groups.
21. Calculate LDR receive Rout = (Vloaded - Vopen)/Iload.
22. Calculate SLMS Rout = (1.5-Vloaded)/Iload.
Clean up:
25. open photo relays (WFMS, DIG, and LDR) (wait 0.65ms before step 26).
26. open K_DC and K_AC (wait 0.65ms before exiting).
*******************************************************************************/
bool AT1x_ResistanceLeakage::measVoltageUsingWfms(const utl_IPinML& iPins, int slot, Core::RegisterBus &regBus)
{
  bool status(true);
  PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  // Vrf:
  // S14. Disconnect all SLMS, and connect all WFMS, DIG, and LDR switches (wait 0.65ms before step 16).
  // S14a. Disconnect all SLMS_LV (wait 0.65ms before step 16).
  dcvUtil->connectSlmsRly(iPins, SLMS_LV, DISCONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(SLMS_DELAY * 1e6)).get());

  dcvUtil->connectPhotoRly(iPins,
    CHSW_DIG |
    CHSW_LDR |
    CHSW_WFMS,
    CONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
  for (Core::SegmentRsrcIter segItr(groupRsrc); !segItr.atEnd(); ++segItr) {
    for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
      int const chan(rItr.getInstrRelativeId());
      // Push resource into the hardware context for access.Node
      Core::HWContext::ResourcePusher slotPush(hwc, *rItr);
      reg.setResource(hwc.getResource()); 
      // Vrf:
      // S15. set LDR receive output to low (set LDR_RECEIVE_CSR [1:0] to 0x3)
      reg.write(SEG1::CHEZ::LDR_RECEIVE_CSR, SEG1::CHEZ::LDR_RECEIVE_CSR_RECEIVE_MODE_WE | 0x3);
    }
  }
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  // Vrf:
  // S16. Use WFMS MV to measure Vol for LDR receive output all channels in parallel (avg=32).
  std::map<int, double> volOpenMap;
  std::map<int, double> volLoadedMap;
  std::map<int, double> iLoadedMap;
  if (verbose & SWITCH_STATE_INFO)
    dcvUtil->displayAllRly(iPins, "ResistanceLeakage: before ldrReceiveVolOpen");
  status &= doWfmsVMeasure(
    iPins,
    volOpenMap,
    ldrReceiveVolOpenExpect,
    ldrReceiveVolOpenLoLimit,
    ldrReceiveVolOpenHiLimit,
    ldrReceiveVolOpenDlogId,
    ldrReceiveVolOpenDlogMsg);

  // Vrf:
  // S17. Set SLMS FV=1.5V (wait 0.16ms before step 19).
  VI.ForceV(pins, slmsVForce1p5V);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(SLMS_FV_VOLTAGE_DELAY * 1e6)).get());

  // Vrf:
  // S18. Connect SLMS for 1st measurement group (wait 0.65ms before step 19).
  dcvUtil->connectSlmsRly(iPins, SLMS_HV, CONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(SLMS_DELAY * 1e6)).get());

  // Vrf:
  // S19. Use WFMS MV to measure loaded Vol (avg=32) and SLMS MI to measure Iload (avg=32), both
  //     for 1st measurement group.
    
  if (verbose & SWITCH_STATE_INFO)
    dcvUtil->displayAllRly(iPins, "ResistanceLeakage: before ldrReceiveVolLoaded");
  status &= doWfmsVMeasure(
    iPins,
    volLoadedMap,
    ldrReceiveVolLoadedExpect,
    ldrReceiveVolLoadedLoLimit,
    ldrReceiveVolLoadedHiLimit,
    ldrReceiveVolLoadedDlogId,
    ldrReceiveVolLoadedDlogMsg);

  if (verbose & SWITCH_STATE_INFO)
    dcvUtil->displayAllRly(iPins, "ResistanceLeakage: before ldrReceiveLoadedCurrent");
  status &= doSlmsIMeasure(
    iPins,
    iLoadedMap,
    ldrReceiveLoadedCurrentExpect,
    ldrReceiveLoadedCurrentLoLimit,
    ldrReceiveLoadedCurrentHiLimit,
    ldrReceiveLoadedCurrentDlogId,
    ldrReceiveLoadedCurrentDlogMsg);

  dcvUtil->connectSlmsRly(iPins, SLMS_LV, DISCONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(SLMS_DELAY * 1e6)).get());

  // Vrf:
  // S21. Calculate LDR receive Rout = (Vloaded - Vopen)/Iload.
  // S22. Calculate SLMS Rout = (1.5-Vloaded)/Iload.
  for (utl_IPinMLIter pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
    int const chan(pinItr->GetBoardChannel());
    double const vopen(volOpenMap[chan]);
    double const vloaded(volLoadedMap[chan]);
    double const iload(iLoadedMap[chan]);
    double const receiveRout((vloaded - vopen) / iload);
    double const slmsRout((slmsVForce1p5V - vloaded) / iload);

    status &= GenericDlog::DLog(
      /* testID   */ ldrReceiveRoutDlogId,
      /* slot     */ slot,
      /* chan     */ chan+1,
      /* value    */ receiveRout,
      /* expected */ ldrReceiveRoutExpect,
      /* loLim    */ ldrReceiveRoutLoLimit,
      /* hiLim    */ ldrReceiveRoutHiLimit,
      /* scaling  */ DCV::DLOG_SCALE_AUTO,
      /* units    */ DCV::DLOG_UNIT_OHM,
      /* comment  */ ldrReceiveRoutDlogMsg.str().c_str(),
      /* numDigits*/ DCV::DlogDefaultPrecision,
      /*          */ DCV::STDF_RATIO_LINEAR);

    status &= GenericDlog::DLog(
      /* testID   */ slmsRoutDlogId,
      /* slot     */ slot,
      /* chan     */ chan+1,
      /* value    */ slmsRout,
      /* expected */ slmsRoutExpect,
      /* loLim    */ slmsRoutLoLimit,
      /* hiLim    */ slmsRoutHiLimit,
      /* scaling  */ DCV::DLOG_SCALE_AUTO,
      /* units    */ DCV::DLOG_UNIT_OHM,
      /* comment  */ slmsRoutDlogMsg.str().c_str(),
      /* numDigits*/ DCV::DlogDefaultPrecision,
      /*          */ DCV::STDF_RATIO_LINEAR);
  }

  // Vrf:
  // S23. open photo relays (WFMS, DIG, and LDR) (wait 0.65ms before step 26).
  dcvUtil->connectPhotoRly(iPins,
    CHSW_VI  |
    CHSW_DIG |
    CHSW_LDR |
    CHSW_WFMS,
    DISCONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  // Vrf:
  // S24. Connect K_AC, K_DC, and Transient for all channels (K_AC) (wait 0.65ms before step 5).
  if (!dcvUtil->connectMechaRly(iPins, CHSW_K_AC | CHSW_K_DC, DISCONNECT))
    return false;
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  VI.Disconnect(pins);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(SLMS_DELAY * 1e6)).get());

  return status;
}

bool AT1x_ResistanceLeakage::runtest(const utl_IPinML& iPins, DcvMode dcvMode)
{
  bool status(true);
  PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));

  // generic parameters
  DiagSupportLib::GetCharParameter("Verbose", verbose);
  DiagSupportLib::GetCharParameter("SlmsAvgCount", slmsAvgCount);
  DiagSupportLib::GetCharParameter("WfmsAvgCount", wfmsAvgCount);
  DiagSupportLib::GetCharParameter("SlmsVForce100V", slmsVForce100V);
  DiagSupportLib::GetCharParameter("SlmsVForce28V", slmsVForce28V);
  DiagSupportLib::GetCharParameter("SlmsVForce14V", slmsVForce14V);
  DiagSupportLib::GetCharParameter("SlmsVForce1p5V", slmsVForce1p5V);

  // cal and seg_cal switch section
  DiagSupportLib::GetTaskLimits("SlmsLeak100V", slmsLeak100VExpect, slmsLeak100VLoLimit, slmsLeak100VHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("DutTraceLeak100VRaw", dutTraceLeak100VRawExpect, dutTraceLeak100VRawLoLimit, dutTraceLeak100VRawHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("DutTraceLeak100V", dutTraceLeak100VExpect, dutTraceLeak100VLoLimit, dutTraceLeak100VHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("TdCurrent100V", tdCurrent100VExpect, tdCurrent100VLoLimit, tdCurrent100VHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("TdRes100V", tdRes100VExpect, tdRes100VLoLimit, tdRes100VHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("CalLoadCurrent100V", calLoadCurrent100VExpect, calLoadCurrent100VLoLimit, calLoadCurrent100VHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("CalLoadRes100V", calLoadRes100VExpect, calLoadRes100VLoLimit, calLoadRes100VHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("WfmsInputCurrent28V", wfmsInputCurrent28VExpect, wfmsInputCurrent28VLoLimit, wfmsInputCurrent28VHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("WfmsInputCurrent14V", wfmsInputCurrent14VExpect, wfmsInputCurrent14VLoLimit, wfmsInputCurrent14VHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("WfmsInputCurrent0V", wfmsInputCurrent0VExpect, wfmsInputCurrent0VLoLimit, wfmsInputCurrent0VHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("LdrReceiveVolOpen", ldrReceiveVolOpenExpect, ldrReceiveVolOpenLoLimit, ldrReceiveVolOpenHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("LdrReceiveVolLoaded", ldrReceiveVolLoadedExpect, ldrReceiveVolLoadedLoLimit, ldrReceiveVolLoadedHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("LdrReceiveLoadedCurrent", ldrReceiveLoadedCurrentExpect, ldrReceiveLoadedCurrentLoLimit, ldrReceiveLoadedCurrentHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("LdrReceiveRout", ldrReceiveRoutExpect, ldrReceiveRoutLoLimit, ldrReceiveRoutHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("SlmsRout", slmsRoutExpect, slmsRoutLoLimit, slmsRoutHiLimit, 0.0, 0.0, 0.0);

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().enableLog();

  dcvUtil = AT1xDcvUtil::getInstance();

  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  // initialize SLMS PPMU
  if (verbose & AVG_DATA_SAMPLES)
    VI.SetMeasureSamples(pins, 1);
  else
    VI.SetMeasureSamples(pins, slmsAvgCount);
  VI.SetMeasureDelay(pins, MI_MEAS_SAMPLE_DELAY);
  VI.SetMeasureIRange(pins, 5e-3);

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

        status &= measCurrentUsingSlms(iPinsAcrossSlms, slot, regBus);
        status &= measVoltageUsingWfms(iPinsAcrossSlms, slot, regBus);

        // Vrf:
        // S20. Repeat steps 18 and 19 for other 3 measurement groups.
      }
    } //for (slotItr = 
  } //for (CageIPinMLMap::iterator cageItr
  dcvUtil->disconnectAll (iPins); // disconnect all relays.

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().disableLog();
  
  return status;
}

/* *************************************************************************
     Implementation of class member functions
 *****************************************************************************
******************************************************************************
Execute method for the resistance and leakage verify:
Use SLMS MI to check resistance and leakage of transient detect, WFMS input, and LIN
receive digital output. Since each SLMS buffer drives 4 channels, some measurements
have to be done in 4 passes to cover all the channels.
1. Set SLMS FV=100V (wait 6ms before step 3).
2. Connect K_DC, VI, and Transient for all channels (wait 0.65ms before step 5).
   Also checks leakage to VI pogo.
3. SLMS MI measure SLMS leakage (avg=64) all channels in parallel.
4. Connect SLMS_LV for all channels, and disconnect all Transient (wait 0.65ms before step 4a).
4a. Connect SLMS for all channels (wait 1.75ms before step 5).
5. SLMS MI measure DUT trace leakage (avg=64) all channels in parallel. Log delta to measurement
   in step 3.  This measured current will also be in all of the following measurements.
6. Connect Transient for 1st measurement group (ch1-4, 17-20, 33-36, 49-52) (wait 0.65ms before step 7).
7. SLMS MI measure transient detect current in 4 passes (avg=64, using Transient switch to select
   measurement channels), and calculate Resistance (R=100/Imeas).
8. Disconnect all ch Transient (wait 0.65ms before step 9).
8a. connect ch1 CAL, ch1-16 SEG_CAL, and CAL_100uA_LOAD (wait 0.65ms before step 9).
9. Ch1 SLMS MI measure CAL load current (avg=64), and calculate Resistance (R=100/Imeas).
9a. Set SLMS FV=28V (wait 0.16ms before step 10).
10. Disconnect ch1 CAL, ch1-16 SEG_CAL, and CAL_100uA_LOAD, and connect all ch K_AC and WFMS for
    1st measurement group (wait 0.65ms before step 11).
11. SLMS MI measure WFMS input current in 4 passes (avg=64, using WFMS switch to select measurement
    channels).
12. Set SLMS FV=14 (wait 0.16ms) and repeat step 11.
13. Repeat step 12 for SLMS FV=0V.

14. Disconnect all SLMS, and connect all WFMS, DIG, and LDR switches (wait 1.75ms before step 14a).
14a. Disconnect all SLMS_LV (wait 0.65ms before step 16).
15. set LDR receive output to low (set LDR_RECEIVE_CSR [1:0] to 0x3)
16. Use WFMS MV to measure Vol for LDR receive output all channels in parallel (avg=64).
17. Set SLMS FV=1.5V (wait 0.16ms before step 19).
18. Connect SLMS for 1st measurement group (wait 0.65ms before step 19).
19. Use WFMS MV to measure loaded Vol (avg=64) and SLMS MI to measure Iload (avg=64), both for 1st
    measurement group.
20. Repeat steps 18 and 19 for other 3 measurement groups.
21. Calculate LDR receive Rout = (Vloaded - Vopen)/Iload.
22. Calculate SLMS Rout = (1.5-Vloaded)/Iload.
Clean up:
23. open photo relays (WFMS, DIG, and LDR) (wait 0.65ms before step 26).
24. open K_DC and K_AC (wait 0.65ms before exiting).

Since it is a long sequence of test, it is divided into 2 sections:
1.  measure current using SLMS MI
2.  measure voltage using WFMS MV

LTXC::DCVAPI::DiagStatus AT1x_ResistanceLeakage::Execute(const utl_IPinML& iPins)
returns DiagStatus
input : full pin list
*******************************************************************************/
LTXC::DCVAPI::DiagStatus AT1x_ResistanceLeakage::Execute(const utl_IPinML& iPins)
{
  int dcvModeInt(0);
  DiagSupportLib::GetTaskParameter("DcvMode", dcvModeInt, 0 /*default*/);
  DcvMode dcvMode((DcvMode)dcvModeInt);
  switch (dcvMode) {
  case verify:
    GenericDlog::useRegistry(AT1x_cal_vrf_Registry);
    break;
  }

  GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  runtest(iPins, dcvMode);   // pass the full pin list
	
  // Return status does not really matter:  the DCV datalogger controls the
  // status displayed in the diag summary, and stored in the PDB.
  return DCVAPI::DIAGSTATUS_PASS;
}

void AT1x_ResistanceLeakage::TaskCleanup(const utl_IPinML& iPins)
{
  AT1xDcvUtil::getInstance()->disconnectAll(iPins);
}
