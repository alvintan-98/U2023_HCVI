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
// Module : AT1x_CalSwitches.cpp
// Created: 08/28/2017
// Purpose: Implementation of AT1x_CalSwitches Check task.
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
#include "AT1x_CalSwitches.h"
#include "check/AT1x_Check_TestID_Registry.h"
#include "common/AT1x_Cal_Vrf_TestID_Registry.h"    // for AT1x_Cal_Vrf Registry
#include "testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/InstrumentTable.h" // for InstrumentTable
#include "DcvPmu.h"
#include "UnisonDlog.h"

using namespace LTXC;
using namespace Core;
using namespace DCVAPI;
using namespace DCV;
using namespace LTXC::AT1x;
using namespace LTXC::PHX_AT1x;
using namespace LTXC::PHX_AT1x::SEG1::CHEZ;

AT1x_CalSwitches::AT1x_CalSwitches()
{
  AT1xDcvUtil::getInstance()->getPerBoardFirstSegRsrcMap(perBoardFirstSegRsrcMap);
  transientOpenDlogId = 1;
  kdcCalSegCalOpenDlogId = transientOpenDlogId + 10;
  calOpenDlogId = kdcCalSegCalOpenDlogId + 10;
  segCalOpenDlogId = calOpenDlogId + 10;
  kdcOpenDlogId = segCalOpenDlogId + 10;
  thctlFiVopenDlogId = kdcOpenDlogId + 10;
  blfClosedDlogId = thctlFiVopenDlogId + 10;
  blsClosedDlogId = blfClosedDlogId + 10;
  bhfCalHfClosedDlogId = blsClosedDlogId + 10;
  bhfOpenDlogId = bhfCalHfClosedDlogId + 10;
  calHfOpenDlogId = bhfOpenDlogId + 10;
  bhsCalHsClosedDlogId = calHfOpenDlogId + 10;
  bhsOpenDlogId = bhsCalHsClosedDlogId + 10;
  calHsOpenDlogId = bhsOpenDlogId + 10;
  calAttenHsAttenHfClosedDlogId = calHsOpenDlogId + 10;
  calAttenHsOpenDlogId = calAttenHsAttenHfClosedDlogId + 10;
  attenHfOpenDlogId = calAttenHsOpenDlogId + 10;
  cmLoadClosedDlogId = attenHfOpenDlogId + 10;
  cmLoadOpenDlogId = cmLoadClosedDlogId + 10;
  vopen2SwDlogId = cmLoadOpenDlogId + 10;
  vopen1SwDlogId = vopen2SwDlogId + 10;
  vopenDeltaDlogId = vopen1SwDlogId + 10;
  vclosedDlogId = vopenDeltaDlogId + 10;
  vclosedDeltaDlogId = vclosedDlogId + 10;
  vclampDlogId = vclosedDeltaDlogId + 10;

  transientOpenDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Transient open check";
  kdcCalSegCalOpenDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", K_DC, CAL, SEG_CAL close check";
  calOpenDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", CAL open check";
  segCalOpenDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", SEG_CAL open check";
  kdcOpenDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", K_DC open check";
  thctlFiVopenDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", THCTL FI Vopen";
  blfClosedDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", BLF closed check";
  blsClosedDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", BLS closed check";
  bhfCalHfClosedDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", BHF and CAL_HF closed check";
  bhfOpenDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", BHF open check";
  calHfOpenDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", CAL_HF open check";
  bhsCalHsClosedDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", BHS and CAL_HS close check";
  bhsOpenDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", BHS open check";
  calHsOpenDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", CAL_HS open check";
  calAttenHsAttenHfClosedDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", CAL_ATTEN_HS and ATTEN_HF close check";
  calAttenHsOpenDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", CAL_ATTEN_HS open check";
  attenHfOpenDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", ATTEN_HF open check";
  cmLoadClosedDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", CM_load close check";
  cmLoadOpenDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", CM_load open check";
  vopen2SwDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Vopen2Sw with both CAL_SEG and CAL_ATTEN_ENA open";
  vopen1SwDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Vopen1Sw with CAL_ATTEN_ENA open";
  vopenDeltaDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", CAL_ATTEN_ENA open check, Vopen delta";
  vclosedDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Vclosed with CAL_ATTEN_ENA closed";
  vclosedDeltaDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", VclosedD (Vclosed-Vopen2sw)";
  vclampDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", CAL_ATTEN_ENA close check, Vclamp";
}

bool AT1x_CalSwitches::checkTd(
  const utl_IPinML& iPins,
  int expect,
  int loLimit,
  int hiLimit,
  int dlogId,
  std::stringstream &dlogMsg)
{
  bool status(true);
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  for (utl_IPinMLIter pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
    int const slot(pinItr->GetBoardSlot());
    int const chan(pinItr->GetBoardChannel());
    utl_PinSRec const & pinRec(*pinItr);
    Core::Resource rsrc(pinRec.GetTesterBusResourceItem());
    Core::HWContext::ResourcePusher pushit(hwc, rsrc);
    Core::Register &reg(hwc.getRegister());
    reg.setResource(hwc.getResource()); 
    int const tdTransient(reg.read(TD_TRANSIENT) & TD_TRANSIENT_DBG_DAC_GT_DUT_CURRENT);
    int tripStatus(tdTransient == 0 ? 0 : 1);
    if (TesterBusIf::isSimMode())
      tripStatus = expect;
    status &= GenericDlog::DLog(
      /* testID   */ dlogId,
      /* slot     */ slot,
      /* chan     */ chan+1,
      /* value    */ tripStatus,
      /* expected */ expect,
      /* loLim    */ loLimit,
      /* hiLim    */ hiLimit,
      /* scaling  */ DCV::DLOG_SCALE_NONE,
      /* units    */ DCV::DLOG_UNIT_INT,
      /* comment  */ dlogMsg.str().c_str());
  } //  for (utl_IPinMLIter pinItr

  return status;
}

bool AT1x_CalSwitches::doWfmsMeasure(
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
    if (verbose & SUPPORT_INFO) {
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
  }
  return status;
}

/* *************************************************************************
     Implementation of class member functions
 *****************************************************************************
******************************************************************************
Test the cal and seg_cal switches:
1. Set SLMS FV=10mV for positive range (wait 2.3ms before step 26).
2. Set transient detect threshold Vth to 2.5V for all channels (wait 0.11ms before step 5)
3. Connect K_DC for all channels.  (wait 0.65ms before step 7). Do first for safe closing of K_DC.
4. Set THCTL voltage source to 5V (wait 0.22ms before step 7)
5. Check that all channel transient detect see < 2.5V. This checks transient detect detects
   a low voltage with no input.
6. Connect all ch transient detect to cal node and THCTL voltage source. (Transient, CAL,
   SEG_CAL, CAL_HF, CAL_HS, BHF, BHS, BLF, BLS) and THCTL Vsource (K11 VHF_BHF, K9 VHS_BHS,
   K48 VLS_BLS, K14 VLF_BLF) (wait 0.65ms before step 7)
7. Check that all channel transient detect see > 2.5V.  This checks all K_DC, CAL, and SEG_CAL can close.
8. Disconnect CAL switch for all channels (wait 0.65ms before step 9).
9. Check that all channel transient detect see < 2.5V.  This checks CAL switches can open.
10. Reconnect all CAL switches, and disconnect all SEG_CAL switches (wait 0.65ms before step 11).
11. Check that all channel transient detect see < 2.5V.  This checks SEG_CAL switches can open.
12. Disconnect K_DC (wait 0.65ms before step 13).  Safe opening of K_DC with SEG_CAL open.
13. Reconnect all SEG_CAL switches (wait 0.65ms before step 14).
14. Check that all channel transient detect see < 2.5V.  This checks K_DC can open.
*******************************************************************************/
bool AT1x_CalSwitches::testCalAndSegCalSwitches(const utl_IPinML& iPins, int slot, Core::RegisterBus &regBus)
{
  bool status(true);
  PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  // S1. Set BDMS FV=10mV for positive range (wait 2.3ms before step 26).
  VI.ForceV(pins, 0.0);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(SLMS_FV_RANGE_DELAY * 1e6)).get());

  VI.SetRailsV(pins, UTL_VOID, UTL_VOID, VI_RAILS_POSITIVE);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(SLMS_FV_RANGE_DELAY * 1e6)).get());

  // S2. Set transient detect threshold Vth to 2.5V for all channels (wait 0.11ms before step 5)
  VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_HIGH, tdThreshold, tdThreshold);

  // S3. Connect K_DC for all channels.  (wait 0.65ms before step 7).  Do first for safe closing of K_DC.
  if (!dcvUtil->connectMechaRly(iPins, CHSW_K_DC, CONNECT))
    return false;
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  // read alarm to make sure to clear any previous alarm
  VI.ReadAlarms(pins);

  // S4. Set THCTL voltage source to 5V (wait 0.22ms before step 7)
  g_pmu->force(slot, 1, thctlVSource, 16.0, 10.0e-3, 10.0e-3, DcvPmu::ForceVoltage);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(THCTL_SMALL_FORCE_DELAY * 1e6)).get());

  if (verbose & SWITCH_STATE_INFO)
    dcvUtil->displayAllRly(iPins, "CalSwitches: before transientOpen");

  // S5. Check that all channel transient detect see < 2.5V. This checks transient detect
  // detects a low voltage with no input.
  status &= checkTd(
    iPins,
    transientOpenExpect,
    transientOpenLoLimit,
    transientOpenHiLimit,
    transientOpenDlogId,
    transientOpenDlogMsg);
  // read alarm to make sure to clear any previous alarm
  VI.ReadAlarms(pins);

  // S6. Connect all ch transient detect to cal node and THCTL voltage source. 
  // (Transient, CAL, SEG_CAL, CAL_HF, CAL_HS, BHS, BLS, BLF) and THCTL Vsource 
  // (K11 VHF_BHF, K9 VHS_BHS, K48 VLS_BLS, K14 VLF_BLF) (wait 0.65ms before step 7)

  if (!dcvUtil->connectMechaRly(iPins, CALBUS_BHF, CONNECT))
    return false;
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrcMap[slot],
    CALSW_CAL_HF   |
    CALSW_CAL_HS,
    CONNECT);
  dcvUtil->connectPhotoRly(iPins,
    CHSW_TRANSIENT |
    CHSW_CAL       |
    CALSW_SEG_CAL  |
    CALBUS_BHS     |
    CALBUS_BLS     |
    CALBUS_BLF,
    CONNECT);
  UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "VHF_BHF", true);
  UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "VHS_BHS_N", true);
  UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_VLS_BLS_N", true);
  UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "R_VLF_BLF", true);

  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  if (verbose & SWITCH_STATE_INFO)
    dcvUtil->displayAllRly(iPins, "CalSwitches: before kdcCalSegCalOpen");
  
  // S7. Check that all channel transient detect see > 2.5V.  This checks all K_DC, CAL, and SEG_CAL can close.
  status &= checkTd(
    iPins,
    kdcCalSegCalOpenExpect,
    kdcCalSegCalOpenLoLimit,
    kdcCalSegCalOpenHiLimit,
    kdcCalSegCalOpenDlogId,
    kdcCalSegCalOpenDlogMsg);
  // read alarm to make sure to clear any previous alarm
  VI.ReadAlarms(pins);

  // S8. Disconnect CAL switch for all channels (wait 0.65ms before step 9).
  dcvUtil->connectPhotoRly(iPins, CHSW_CAL, DISCONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  if (verbose & SWITCH_STATE_INFO)
    dcvUtil->displayAllRly(iPins, "CalSwitches: before calOpen");

  // S9. Check that all channel transient detect see < 2.5V.  This checks CAL switches can open.
  status &= checkTd(
    iPins,
    calOpenExpect,
    calOpenLoLimit,
    calOpenHiLimit,
    calOpenDlogId,
    calOpenDlogMsg);
  // read alarm to make sure to clear any previous alarm
  VI.ReadAlarms(pins);

  // S10. Reconnect all CAL switches, and disconnect all SEG_CAL switches (wait 0.65ms before step 11).
  dcvUtil->connectPhotoRly(iPins, CHSW_CAL, CONNECT);
  dcvUtil->connectPhotoRly(iPins, CALSW_SEG_CAL, DISCONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  if (verbose & SWITCH_STATE_INFO)
    dcvUtil->displayAllRly(iPins, "CalSwitches: before segCalOpen");

  // S11. Check that all channel transient detect see < 2.5V.  This checks SEG_CAL switches can open.
  status &= checkTd(
    iPins,
    segCalOpenExpect,
    segCalOpenLoLimit,
    segCalOpenHiLimit,
    segCalOpenDlogId,
    segCalOpenDlogMsg);
  // read alarm to make sure to clear any previous alarm
  VI.ReadAlarms(pins);

  // S12. Disconnect K_DC (wait 0.65ms before step 13). Safe opening of K_DC with SEG_CAL open.
  if (!dcvUtil->connectMechaRly(iPins, CHSW_K_DC, DISCONNECT, true))
    return false;
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());
  // S13. Reconnect all SEG_CAL switches (wait 0.65ms before step 14).
  dcvUtil->connectPhotoRly(iPins, CALSW_SEG_CAL, CONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  if (verbose & SWITCH_STATE_INFO)
    dcvUtil->displayAllRly(iPins, "CalSwitches: before kdcOpen");

  // S14. Check that all channel transient detect see < 2.5V.  This checks K_DC can open.
  status &= checkTd(
    iPins,
    kdcOpenExpect,
    kdcOpenLoLimit,
    kdcOpenHiLimit,
    kdcOpenDlogId,
    kdcOpenDlogMsg);
  // read alarm to make sure to clear any previous alarm
  VI.ReadAlarms(pins);

  return status;
}
  
/* *************************************************************************
     Implementation of class member functions
 *****************************************************************************
******************************************************************************
Test the back plane switches:
15. Disconnect CAL, SEG_CAL, BHF, BHS, BLF, BLS, and THCTL voltage source (open K11 VHF_BHF,
    K9 VHS_BHS, K48 VLS_BLS, K14 VLF_BLF) (wait 0.65ms before step 18).
16. Set THCTL current source to 1mA and connect to HF, HS, LF, and LS (K22 BHS_BHF,
    K17 IHF_BHF, K19 BHF_BLF, K26 BLS_BLF) (wait 0.65ms before step 18).
17. Connect THCTL VM HF, use GND for LF (K5 MHF_BHF, K8 MLF_GND) (wait 0.65ms before step 18).
18. MV with THCTL and check that it is ~5.5V (open circuit). This checks that all switch paths can open.
19.  Connect BLF (wait 0.65ms before step 20).
20. MV with THCTL and check that it is ~50mV. This checks BLF can close.
21. Disconnect BLF but connect BLS (wait 0.65ms before step 22).
22. MV with THCTL and check that it is ~50mV. This checks BLS can close.
23. Set SLMS FV=0V (wait 0.16ms before step 26)
24. Connect K_DC  (wait 0.65ms before step 25.) Safe since CAL and SEG_CAL are open.
25. Disconnect BLS, and connect BHF, ch1 CAL, ch1-16 SEG_CAL, and ch1 SLMS switches
    (wait 0.65ms before step 26).  This sets the node after the SEG_CAL switches to 0V.
26. MV with THCTL and check that it is ~50mV.  This checks BHFand CAL_HF can close.
27. Disconnect BHF (wait 0.65ms before step 28).
28. MV with THCTL and check that it is ~5.5V (open circuit).  This checks BHF can open.
29. Reconnect BHF but disconnect CAL_HF (wait 0.65ms before step 30).
30. MV with THCTL and check that it is ~5.5V (open circuit).  This checks CAL_HF can open.
31. Disconnect BHF, but connect BHS (wait 0.65ms before step 32).
32. MV with THCTL and check that it is ~50mV.  This checks BHS and CAL_HS can close.
33. Disconnect BHS (wait 0.65ms before step 34).
34. MV with THCTL and check that it is ~5.5V (open circuit).  This checks BHS can open.
35. Reconnect BHS but disconnect CAL_HS (wait 0.65ms before step 36).
36. MV with THCTL and check that it is ~5.5V (open circuit).  This checks CAL_HS can open.
*******************************************************************************/
bool AT1x_CalSwitches::testBackplaneSwitches(const utl_IPinML& iPins, int slot, Core::RegisterBus &regBus)
{
  bool status(true);
  PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());
  int const chan(iPins.Begin()->GetBoardChannel());

  // S15. Disconnect CAL, SEG_CAL, BHS, BLS, BLF, and THCTL voltage source (open K11 VHF_BHF,
  // K9 VHS_BHS, K48 VLS_BLS, K14 VLF_BLF) (wait 0.65ms before step 15a).
  UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "VHF_BHF", false);
  UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "VHS_BHS_N", false);
  UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_VLS_BLS_N", false);
  UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "R_VLF_BLF", false);

  dcvUtil->connectPhotoRly(iPins,
    CHSW_CAL       |
    CALSW_SEG_CAL  |
    CALBUS_BHS     |
    CALBUS_BLS     |
    CALBUS_BLF,
    DISCONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  // S15. Disconnect BHF (wait 0.65ms before step 18).
  if (!dcvUtil->connectMechaRly(iPins, CALBUS_BHF, DISCONNECT, true))
    return false;
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  // S16. Set THCTL current source to 1mA and connect to HF, HS, LF, and LS 
  // (K22 BHS_BHF, K17 IHF_BHF, K19, K26 BLS_BLF) (wait 0.65ms before step 18).
  g_pmu->set_measure_mode_voltage(slot, 1, 10.0);
  g_pmu->force(slot, 1, 5.0, 5.0, thctlBigISource, thctlBigISource, DcvPmu::ForceCurrent);

  // 17. Connect THCTL VM HF, use GND for LF (K5 MHF_BHF, K8 MLF_GND) (wait 0.65ms before step 18).
  UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MLF_BLF_N", false);
  UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "R_BHS_BHF", true);
  UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "IHF_BHF", true);
  UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "R_BLS_BLF", true);
  UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MHF_BHF_N", true);
  UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MLF_GND_N", true);
  UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_BHF_BLF_N", true);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  if (verbose & SWITCH_STATE_INFO)
    dcvUtil->displayAllRly(iPins, "CalSwitches: before thctlFiVopen");

  // S18. MV with THCTL and check that it is ~4V (open circuit).  This checks that all switch paths can open.
  double thctlMeas;
  g_pmu->measure(slot, 1, &thctlMeas);
  if (TesterBusIf::isSimMode())
    thctlMeas = thctlFiVopenExpect;

  status &= GenericDlog::DLog(
    /* testID   */ thctlFiVopenDlogId,
    /* slot     */ slot,
    /* chan     */ chan+1,
    /* value    */ thctlMeas,
    /* expected */ thctlFiVopenExpect,
    /* loLim    */ thctlFiVopenLoLimit,
    /* hiLim    */ thctlFiVopenHiLimit,
    /* scaling  */ DCV::DLOG_SCALE_AUTO,
    /* units    */ DCV::DLOG_UNIT_VOLT,
    /* comment  */ thctlFiVopenDlogMsg.str().c_str(),
    /* numDigits*/ DCV::DlogDefaultPrecision,
    /*          */ DCV::STDF_RATIO_LINEAR);

  // S19.  Connect BLF (wait 0.65ms before step 20).
  dcvUtil->connectPhotoRly(iPins, CALBUS_BLF, CONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  if (verbose & SWITCH_STATE_INFO)
    dcvUtil->displayAllRly(iPins, "CalSwitches: before blfClosed");

  // S20. MV with THCTL and check that it is ~50mV.  This checks BLF can close.
  g_pmu->measure(slot, 1, &thctlMeas);
  if (TesterBusIf::isSimMode())
    thctlMeas = blfClosedExpect;

  status &= GenericDlog::DLog(
    /* testID   */ blfClosedDlogId,
    /* slot     */ slot,
    /* chan     */ chan+1,
    /* value    */ thctlMeas,
    /* expected */ blfClosedExpect,
    /* loLim    */ blfClosedLoLimit,
    /* hiLim    */ blfClosedHiLimit,
    /* scaling  */ DCV::DLOG_SCALE_AUTO,
    /* units    */ DCV::DLOG_UNIT_VOLT,
    /* comment  */ blfClosedDlogMsg.str().c_str(),
    /* numDigits*/ DCV::DlogDefaultPrecision,
    /*          */ DCV::STDF_RATIO_LINEAR);

  // S21. Disconnect BLF but connect BLS (wait 0.65ms before step 22).
  dcvUtil->connectPhotoRly(iPins, CALBUS_BLF, DISCONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());
  dcvUtil->connectPhotoRly(iPins, CALBUS_BLS, CONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  if (verbose & SWITCH_STATE_INFO)
    dcvUtil->displayAllRly(iPins, "CalSwitches: before blsClosed");

  // S22. MV with THCTL and check that it is ~50mV.  This checks BLS can close.
  g_pmu->measure(slot, 1, &thctlMeas);
  if (TesterBusIf::isSimMode())
    thctlMeas = blsClosedExpect;

  status &= GenericDlog::DLog(
    /* testID   */ blsClosedDlogId,
    /* slot     */ slot,
    /* chan     */ chan+1,
    /* value    */ thctlMeas,
    /* expected */ blsClosedExpect,
    /* loLim    */ blsClosedLoLimit,
    /* hiLim    */ blsClosedHiLimit,
    /* scaling  */ DCV::DLOG_SCALE_AUTO,
    /* units    */ DCV::DLOG_UNIT_VOLT,
    /* comment  */ blsClosedDlogMsg.str().c_str(),
    /* numDigits*/ DCV::DlogDefaultPrecision,
    /*          */ DCV::STDF_RATIO_LINEAR);

  // S23. Set BDMS FV=0V (wait 0.16ms before step 26)
  VI.ForceV(pins, 0.0);

  // S24. Connect K_DC, ch1 BDMS_LV, and BHF (wait 0.65ms before step 25). Safe since CAL and SEG_CAL are open.
  if (!dcvUtil->connectMechaRly(iPins, CHSW_K_DC, CONNECT))
    return false;
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  // S25. Disconnect BLS, and connect ch1 CAL, ch1-16 SEG_CAL, and ch1 BDMS switches 
  // (wait 1.75ms before step 26).  This sets the node after the SEG_CAL switches to 0V.
  dcvUtil->connectPhotoRly(iPins, CALBUS_BLS, DISCONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  if (!dcvUtil->connectMechaRly(iPins, CALBUS_BHF, CONNECT, true))
    return false;
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  dcvUtil->connectPhotoRly(iPins,
    CHSW_CAL | CALSW_SEG_CAL,
    CONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  dcvUtil->connectSlmsRly(iPins, SLMS_HV, CONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(SLMS_DELAY * 1e6)).get());

  if (verbose & SWITCH_STATE_INFO)
    dcvUtil->displayAllRly(iPins, "CalSwitches: before bhfCalHfClosed");

  // S26. MV with THCTL and check that it is ~50mV.  This checks BHF and CAL_HF can close.
  g_pmu->measure(slot, 1, &thctlMeas);
  if (TesterBusIf::isSimMode())
    thctlMeas = bhfCalHfClosedExpect;

  status &= GenericDlog::DLog(
    /* testID   */ bhfCalHfClosedDlogId,
    /* slot     */ slot,
    /* chan     */ chan+1,
    /* value    */ thctlMeas,
    /* expected */ bhfCalHfClosedExpect,
    /* loLim    */ bhfCalHfClosedLoLimit,
    /* hiLim    */ bhfCalHfClosedHiLimit,
    /* scaling  */ DCV::DLOG_SCALE_AUTO,
    /* units    */ DCV::DLOG_UNIT_VOLT,
    /* comment  */ bhfCalHfClosedDlogMsg.str().c_str(),
    /* numDigits*/ DCV::DlogDefaultPrecision,
    /*          */ DCV::STDF_RATIO_LINEAR);

  // S27. Disconnect BHF (wait 0.65ms before step 28).
  if (!dcvUtil->connectMechaRly(iPins, CALBUS_BHF, DISCONNECT, true))
    return false;
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  if (verbose & SWITCH_STATE_INFO)
    dcvUtil->displayAllRly(iPins, "CalSwitches: before bhfOpen");

  // S28. MV with THCTL and check that it is ~4V (open circuit).  This checks BHF can open.
  g_pmu->measure(slot, 1, &thctlMeas);
  if (TesterBusIf::isSimMode())
    thctlMeas = bhfOpenExpect;

  status &= GenericDlog::DLog(
    /* testID   */ bhfOpenDlogId,
    /* slot     */ slot,
    /* chan     */ chan+1,
    /* value    */ thctlMeas,
    /* expected */ bhfOpenExpect,
    /* loLim    */ bhfOpenLoLimit,
    /* hiLim    */ bhfOpenHiLimit,
    /* scaling  */ DCV::DLOG_SCALE_AUTO,
    /* units    */ DCV::DLOG_UNIT_VOLT,
    /* comment  */ bhfOpenDlogMsg.str().c_str(),
    /* numDigits*/ DCV::DlogDefaultPrecision,
    /*          */ DCV::STDF_RATIO_LINEAR);

  // S29. Reconnect BHF but disconnect CAL_HF (wait 0.65ms before step 30).
  if (!dcvUtil->connectMechaRly(iPins, CALBUS_BHF, CONNECT, true))
    return false;
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());
  dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrcMap[slot],
    CALSW_CAL_HF,
    DISCONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  if (verbose & SWITCH_STATE_INFO)
    dcvUtil->displayAllRly(iPins, "CalSwitches: before calHfOpen");

  // S30. MV with THCTL and check that it is ~4V (open circuit).  This checks CAL_HF can open.
  g_pmu->measure(slot, 1, &thctlMeas);
  if (TesterBusIf::isSimMode())
    thctlMeas = calHfOpenExpect;

  status &= GenericDlog::DLog(
    /* testID   */ calHfOpenDlogId,
    /* slot     */ slot,
    /* chan     */ chan+1,
    /* value    */ thctlMeas,
    /* expected */ calHfOpenExpect,
    /* loLim    */ calHfOpenLoLimit,
    /* hiLim    */ calHfOpenHiLimit,
    /* scaling  */ DCV::DLOG_SCALE_AUTO,
    /* units    */ DCV::DLOG_UNIT_VOLT,
    /* comment  */ calHfOpenDlogMsg.str().c_str(),
    /* numDigits*/ DCV::DlogDefaultPrecision,
    /*          */ DCV::STDF_RATIO_LINEAR);

  // S31. Disconnect BHF, but connect BHS (wait 0.65ms before step 32). 
  if (!dcvUtil->connectMechaRly(iPins, CALBUS_BHF, DISCONNECT))
    return false;
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());
  dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrcMap[slot],
    CALSW_CAL_HS,
    CONNECT);
  dcvUtil->connectPhotoRly(iPins, CALBUS_BHS, CONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  if (verbose & SWITCH_STATE_INFO)
    dcvUtil->displayAllRly(iPins, "CalSwitches: before bhsCalHsClosed");

  // S32. MV with THCTL and check that it is ~50mV.  This checks BHS and CAL_HS can close.
  g_pmu->measure(slot, 1, &thctlMeas);
  if (TesterBusIf::isSimMode())
    thctlMeas = bhsCalHsClosedExpect;

  status &= GenericDlog::DLog(
    /* testID   */ bhsCalHsClosedDlogId,
    /* slot     */ slot,
    /* chan     */ chan+1,
    /* value    */ thctlMeas,
    /* expected */ bhsCalHsClosedExpect,
    /* loLim    */ bhsCalHsClosedLoLimit,
    /* hiLim    */ bhsCalHsClosedHiLimit,
    /* scaling  */ DCV::DLOG_SCALE_AUTO,
    /* units    */ DCV::DLOG_UNIT_VOLT,
    /* comment  */ bhsCalHsClosedDlogMsg.str().c_str(),
    /* numDigits*/ DCV::DlogDefaultPrecision,
    /*          */ DCV::STDF_RATIO_LINEAR);

  // S33. Disconnect BHS (wait 0.65ms before step 34).
  dcvUtil->connectPhotoRly(iPins, CALBUS_BHS, DISCONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  if (verbose & SWITCH_STATE_INFO)
    dcvUtil->displayAllRly(iPins, "CalSwitches: before bhsOpen");

  // S34. MV with THCTL and check that it is ~4V (open circuit).  This checks BHS can open.
  g_pmu->measure(slot, 1, &thctlMeas);
  if (TesterBusIf::isSimMode())
    thctlMeas = bhsOpenExpect;

  status &= GenericDlog::DLog(
    /* testID   */ bhsOpenDlogId,
    /* slot     */ slot,
    /* chan     */ chan+1,
    /* value    */ thctlMeas,
    /* expected */ bhsOpenExpect,
    /* loLim    */ bhsOpenLoLimit,
    /* hiLim    */ bhsOpenHiLimit,
    /* scaling  */ DCV::DLOG_SCALE_AUTO,
    /* units    */ DCV::DLOG_UNIT_VOLT,
    /* comment  */ bhsOpenDlogMsg.str().c_str(),
    /* numDigits*/ DCV::DlogDefaultPrecision,
    /*          */ DCV::STDF_RATIO_LINEAR);

  // S35. Reconnect BHS but disconnect CAL_HS (wait 0.65ms before step 36).
  dcvUtil->connectPhotoRly(iPins, CALBUS_BHS, CONNECT);
  dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrcMap[slot],
    CALSW_CAL_HS,
    DISCONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  if (verbose & SWITCH_STATE_INFO)
    dcvUtil->displayAllRly(iPins, "CalSwitches: before calHsOpen");

  // S36. MV with THCTL and check that it is ~4V (open circuit).  This checks CAL_HS can open.
  g_pmu->measure(slot, 1, &thctlMeas);
  if (TesterBusIf::isSimMode())
    thctlMeas = calHsOpenExpect;

  status &= GenericDlog::DLog(
    /* testID   */ calHsOpenDlogId,
    /* slot     */ slot,
    /* chan     */ chan+1,
    /* value    */ thctlMeas,
    /* expected */ calHsOpenExpect,
    /* loLim    */ calHsOpenLoLimit,
    /* hiLim    */ calHsOpenHiLimit,
    /* scaling  */ DCV::DLOG_SCALE_AUTO,
    /* units    */ DCV::DLOG_UNIT_VOLT,
    /* comment  */ calHsOpenDlogMsg.str().c_str(),
    /* numDigits*/ DCV::DlogDefaultPrecision,
    /*          */ DCV::STDF_RATIO_LINEAR);

  return status;
}

/* *************************************************************************
     Implementation of class member functions
 *****************************************************************************
******************************************************************************
Test the attenuator and load switches:
37. Disconnect THCTL current source from HS, LF, and LS (open K22 BHS_BHF, K19 BHF_BLF, and
    K26 BLS_BLF) (wait 0.65ms before step 39). It is still connected to HF.
38. Disconnect BHS, and connect CAL_HS, BHF, CAL_ATTEN_ENA, CAL_ATTEN_HS, and
    ATTEN_HF (wait 0.65ms before step 39).
39. MV with THCTL and check that it is ~50mV. This checks CAL_ATTEN_HS and ATTEN_HF can close.
40. Disconnect CAL_ATTEN_HS (wait 0.65ms before step 41).
41. MV with THCTL and check that it is ~5.5V (open circuit). This checks CAL_ATTEN_HS can open.
42. Reconnect CAL_ATTEN_HS but disconnect ATTEN_HF (wait 0.65ms before step 43).
43. MV with THCTL and check that it is ~5.5V (open circuit). This checks ATTEN_HF can open.
44. Disconnect SEG_CAL, CAL_ATTEN_ENA, CAL_HS, and CAL_ATTEN_HS, but connect CAL_HF and CAL_100uA_LOAD
    (wait 1.5ms before step 46).  Longer wait time because of large resistance and small currents.
45. Set THCTL current source to 1uA (wait 1.5ms before step 46).
46. MV with THCTL and check that it is ~1V. This checks CAL_100uA_LOAD can close.
47. Disconnect CAL_100uA_LOAD (wait 1.5ms before step 48).
48. MV with THCTL and check that it is ~5.5V (open circuit). This checks CAL_100uA_LOAD can open.
*******************************************************************************/
bool AT1x_CalSwitches::testAttenAndLoadSwitches(const utl_IPinML& iPins, int slot, Core::RegisterBus &regBus)
{
  bool status(true);
  PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());
  int const chan(iPins.Begin()->GetBoardChannel());

  // S37. Connect BHF, and disconnect THCTL current source from HS, LF, and LS
  // (open K22 BHS_BHF, K19, and K26 BLS_BLF) (wait 0.65ms before step 38).
  // The THCTL current source is still connected to HF.
  g_pmu->force(slot, 1, 5.0, 5.0, 0.0, 10.0, DcvPmu::ForceCurrent);

  // test CAL_ATTEN_HS and ATTEN_HF closed
  UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "R_BHS_BHF", false);
  UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "R_BLS_BLF", false);
  UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_BHF_BLF_N", false);

  // S38. Disconnect BHS, and connect CAL_HS, CAL_ATTEN_ENA, CAL_ATTEN_HS, and ATTEN_HF (wait 0.65ms before step 39).
  dcvUtil->connectPhotoRly(iPins, CALBUS_BHS, DISCONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());
  if (!dcvUtil->connectMechaRly(iPins, CALBUS_BHF, CONNECT))
    return false;
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());
  dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrcMap[slot],
    CALSW_CAL_HS        |
    CALSW_CAL_ATTEN_ENA |
    CALSW_CAL_ATTEN_HS  |
    CALSW_ATTEN_HF,
    CONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  if (verbose & SWITCH_STATE_INFO)
    dcvUtil->displayAllRly(iPins, "CalSwitches: before calAttenHsAttenHfClosed");
  
  // S39. MV with THCTL and check that it is ~50mV.  This checks CAL_ATTEN_HS and ATTEN_HF can close.
  double thctlMeas(0.0);
  g_pmu->measure(slot, 1, &thctlMeas);
  if (TesterBusIf::isSimMode())
    thctlMeas = calAttenHsAttenHfClosedExpect;

  status &= GenericDlog::DLog(
    /* testID   */ calAttenHsAttenHfClosedDlogId,
    /* slot     */ slot,
    /* chan     */ chan+1,
    /* value    */ thctlMeas,
    /* expected */ calAttenHsAttenHfClosedExpect,
    /* loLim    */ calAttenHsAttenHfClosedLoLimit,
    /* hiLim    */ calAttenHsAttenHfClosedHiLimit,
    /* scaling  */ DCV::DLOG_SCALE_AUTO,
    /* units    */ DCV::DLOG_UNIT_VOLT,
    /* comment  */ calAttenHsAttenHfClosedDlogMsg.str().c_str(),
    /* numDigits*/ DCV::DlogDefaultPrecision,
    /*          */ DCV::STDF_RATIO_LINEAR);

  // S40. Disconnect CAL_ATTEN_HS (wait 0.65ms before step 41).
  dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrcMap[slot],
    CALSW_CAL_ATTEN_HS, 
    DISCONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  if (verbose & SWITCH_STATE_INFO)
    dcvUtil->displayAllRly(iPins, "CalSwitches: before calAttenHsOpen");
  
  // S41. MV with THCTL and check that it is ~4V (open circuit).  This checks CAL_ATTEN_HS can open.
  g_pmu->measure(slot, 1, &thctlMeas);
  if (TesterBusIf::isSimMode())
    thctlMeas = calAttenHsOpenExpect;

  status &= GenericDlog::DLog(
    /* testID   */ calAttenHsOpenDlogId,
    /* slot     */ slot,
    /* chan     */ chan+1,
    /* value    */ thctlMeas,
    /* expected */ calAttenHsOpenExpect,
    /* loLim    */ calAttenHsOpenLoLimit,
    /* hiLim    */ calAttenHsOpenHiLimit,
    /* scaling  */ DCV::DLOG_SCALE_AUTO,
    /* units    */ DCV::DLOG_UNIT_VOLT,
    /* comment  */ calAttenHsOpenDlogMsg.str().c_str(),
    /* numDigits*/ DCV::DlogDefaultPrecision,
    /*          */ DCV::STDF_RATIO_LINEAR);

  // S42. Reconnect CAL_ATTEN_HS but disconnect ATTEN_HF (wait 0.65ms before step 43).
  dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrcMap[slot],
    CALSW_CAL_ATTEN_HS, 
    CONNECT);
  dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrcMap[slot],
    CALSW_ATTEN_HF, 
    DISCONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  if (verbose & SWITCH_STATE_INFO)
    dcvUtil->displayAllRly(iPins, "CalSwitches: before attenHfOpenLo");
  
  // S43. MV with THCTL and check that it is ~4V (open circuit).  This checks ATTEN_HF can open.
  g_pmu->measure(slot, 1, &thctlMeas);
  if (TesterBusIf::isSimMode())
    thctlMeas = attenHfOpenExpect;

  status &= GenericDlog::DLog(
    /* testID   */ attenHfOpenDlogId,
    /* slot     */ slot,
    /* chan     */ chan+1,
    /* value    */ thctlMeas,
    /* expected */ attenHfOpenLoLimit,
    /* loLim    */ attenHfOpenLoLimit,
    /* hiLim    */ attenHfOpenHiLimit,
    /* scaling  */ DCV::DLOG_SCALE_AUTO,
    /* units    */ DCV::DLOG_UNIT_VOLT,
    /* comment  */ attenHfOpenDlogMsg.str().c_str(),
    /* numDigits*/ DCV::DlogDefaultPrecision,
    /*          */ DCV::STDF_RATIO_LINEAR);

  // S44. Disconnect SEG_CAL, CAL_ATTEN_ENA, CAL_HS, and CAL_ATTEN_HS, but connect 
  // CAL_HF and CAL_100uA_LOAD (wait 5ms before step 46).  Longer wait time because of
  // large resistance and small currents. 
  dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrcMap[slot],
    CALSW_CAL_ATTEN_ENA |
    CALSW_CAL_ATTEN_HS  |
    CALSW_CAL_HS,
    DISCONNECT);
  dcvUtil->connectPhotoRly(iPins,
    CALSW_SEG_CAL, 
    DISCONNECT);
  dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrcMap[slot],
    CALSW_CAL_HF | CALSW_CAL_100UA_LOAD,
    CONNECT);
  // S45. Set THCTL current source to 10 mA (wait 10ms before step 46).
  g_pmu->force(slot, 1, 5.0, 5.0, thctlSmallISource, thctlSmallISource, DcvPmu::ForceCurrent);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(THCTL_BIG_FORCE_DELAY * 1e6)).get());

  if (verbose & SWITCH_STATE_INFO)
    dcvUtil->displayAllRly(iPins, "CalSwitches: before cmLoadClosed");
  
  // S46. MV with THCTL and check that it is ~1V.  This checks CAL_100uA_LOAD can close.
  g_pmu->measure(slot, 1, &thctlMeas);
  if (TesterBusIf::isSimMode())
    thctlMeas = cmLoadClosedExpect;

  status &= GenericDlog::DLog(
    /* testID   */ cmLoadClosedDlogId,
    /* slot     */ slot,
    /* chan     */ chan+1,
    /* value    */ thctlMeas,
    /* expected */ cmLoadClosedExpect,
    /* loLim    */ cmLoadClosedLoLimit,
    /* hiLim    */ cmLoadClosedHiLimit,
    /* scaling  */ DCV::DLOG_SCALE_AUTO,
    /* units    */ DCV::DLOG_UNIT_VOLT,
    /* comment  */ cmLoadClosedDlogMsg.str().c_str(),
    /* numDigits*/ DCV::DlogDefaultPrecision,
    /*          */ DCV::STDF_RATIO_LINEAR);

  // S47. Disconnect CAL_100uA_LOAD (wait 10ms before step 48).
  dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrcMap[slot],
    CALSW_CAL_100UA_LOAD,
    DISCONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(THCTL_BIG_FORCE_DELAY * 1e6)).get());

  if (verbose & SWITCH_STATE_INFO)
    dcvUtil->displayAllRly(iPins, "CalSwitches: before cmLoadOpen");
  
  // S48. MV with THCTL and check that it is ~4V (open circuit).  This checks CAL_100uA_LOAD can open.
  g_pmu->measure(slot, 1, &thctlMeas);
  if (TesterBusIf::isSimMode())
    thctlMeas = cmLoadOpenExpect;

  status &= GenericDlog::DLog(
    /* testID   */ cmLoadOpenDlogId,
    /* slot     */ slot,
    /* chan     */ chan+1,
    /* value    */ thctlMeas,
    /* expected */ cmLoadOpenExpect,
    /* loLim    */ cmLoadOpenLoLimit,
    /* hiLim    */ cmLoadOpenHiLimit,
    /* scaling  */ DCV::DLOG_SCALE_AUTO,
    /* units    */ DCV::DLOG_UNIT_VOLT,
    /* comment  */ cmLoadOpenDlogMsg.str().c_str(),
    /* numDigits*/ DCV::DlogDefaultPrecision,
    /*          */ DCV::STDF_RATIO_LINEAR);

  return status;
}

/* *************************************************************************
     Implementation of class member functions
 *****************************************************************************
******************************************************************************
Test attenuator enable switches:
Sweep LIN voltage and check that CAL_ATTEN_ENA switch can open and close. Vopen 
and Vclose is measured by WFMS, and look for voltage being clamped by op-amp ESD 
diode when switch is closed and not clamped when switch is open.
49. set LIN driver Vhigh=14.6V, Vlow=14.5V, and mode=Force Low (wait 1ms before step 53)
50. Turn off THCTL current source and disconnect also THCTL VM (open K17 IHF_BHF, K5 MHF_BHF,
    and K8 MLF_GND) (wait 0.65ms before step 53).
51. Disconnect Transient, ch1 BDMS, and CAL_HF, and connect WFMS and K_AC (wait 1.75ms before step 52).
52. Connect HV_Term and disconnect BHF and ch1 BDMS_LV (wait 0.65ms before step 53).
53. MV Vopen2 with WFMS (avg=32). Measure Vopen2 with both CAL_SEG and CAL_ATTEN_ENA switches open.
54. close ch1-16 SEG_CAL (wait 0.65ms before step 55).
55. MV Vopen with WFMS (avg=32).  Check that delta from step 53 is small. Measure Vopen with CAL_ATTEN_ENA open.
56. close CAL_ATTEN_ENA (wait 0.65ms before step 57).
57. MV Vclosed with WFMS (avg=32). If delta from step 53 is > 50mV, report Vset as Vclamp and exit loop.
   Show all averaged values with verbose=1 and all measurements with verbose=2.
58. Set LIN driver mode=Force High (alternate between High and Low) (wait 0.65ms before step 53)
59. set LIN driver Vlow=14.7V (alternate Vlow and Vhigh to set next 100mV step) (wait 1ms before
    step 53 the next time around)
60. go to step 53
Clean Up:
61. Open all switches before K_DC, K_AC,  BDMS_LV, BHF, and BLF.
*******************************************************************************/
bool AT1x_CalSwitches::testAttenEnableSwitches(const utl_IPinML& iPins, int slot, Core::RegisterBus &regBus)
{
  bool status(true);
  PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());
  int const chan(iPins.Begin()->GetBoardChannel());

  // S48a. Set SLMS FV=-10mV for negative range (wait 2.3ms before step 53).
  VI.ForceV(pins, 0.0);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(SLMS_FV_RANGE_DELAY * 1e6)).get());

  VI.SetRailsV(pins, UTL_VOID, UTL_VOID, VI_RAILS_NEGATIVE);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(SLMS_FV_RANGE_DELAY * 1e6)).get());

  // S50. Turn off THCTL current source and disconnect also THCTL VM (open K17 IHF_BHF,
  // K5 MHF_BHF, and K8 MLF_GND) (wait 0.65ms before step 53).
  g_pmu->force(slot, 1, 5.0, 5.0, 0.0, 10.0, DcvPmu::ForceCurrent);
  UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "IHF_BHF", false);
  UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MHF_BHF_N", false);
  UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MLF_GND_N", false);

  // S51. Disconnect Transient, ch1 SLMS, and CAL_HF, and connect WFMS and K_AC (wait 1.75ms before step 52).
  dcvUtil->connectSlmsRly(iPins, SLMS_HV, DISCONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(SLMS_DELAY * 1e6)).get());

  dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrcMap[slot],
    CALSW_CAL_HF,
    DISCONNECT);
  dcvUtil->connectPhotoRly(iPins,
    CHSW_TRANSIENT,
    DISCONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  dcvUtil->connectMechaRly(iPins, CHSW_K_AC, CONNECT, true);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  dcvUtil->connectPhotoRly(iPins, CHSW_WFMS, CONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  // S52. Connect HV_Term and disconnect BHF and ch1 BDMS_LV (wait 0.65ms before step 53).
  dcvUtil->connectPhotoRly(iPins, CHSW_HV_TERM, CONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  dcvUtil->connectSlmsRly(iPins, SLMS_LV, DISCONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(SLMS_DELAY * 1e6)).get());

  dcvUtil->connectMechaRly(iPins, CALBUS_BHF, DISCONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  for (int tpIdx(0); tpIdx < numTestPoints; ++tpIdx) {
    double const vLin(vLins[tpIdx]);
    double const vopen2SwExpect(vopen2SwExpects[tpIdx]);
    double const vopen2SwLoLimit(vopen2SwLoLimits[tpIdx]);
    double const vopen2SwHiLimit(vopen2SwHiLimits[tpIdx]);
    double const vopen1SwExpect(vopen1SwExpects[tpIdx]);
    double const vopen1SwLoLimit(vopen1SwLoLimits[tpIdx]);
    double const vopen1SwHiLimit(vopen1SwHiLimits[tpIdx]);
    double const vclosedExpect(vclosedExpects[tpIdx]);
    double const vclosedLoLimit(vclosedLoLimits[tpIdx]);
    double const vclosedHiLimit(vclosedHiLimits[tpIdx]);

    // S49. set LIN driver VLin: 14.5V, 14.6V, 14.7V, ... 17.0V, and mode=Force Low (wait 1ms before step 53)
    DIGITAL.SetVil(pins, vLin);
    reg.setRegisterBus( regBus );
    hwc.usDelay().wait(reg.getTag((int)(LIN_VOLTAGE_DELAY * 1e6)).get());

    if (verbose & SWITCH_STATE_INFO)
      dcvUtil->displayAllRly(iPins, "CalSwitches: before vopen2Sw");

    // S53. MV Vopen2Sw with WFMS (avg=32). Measure Vopen2Sw with both SEG_CAL and CAL_ATTEN_ENA switches open.
    std::map<int, double> vopen2SwMeasMap;
    status &= doWfmsMeasure(
      iPins,
      vopen2SwMeasMap,
      vopen2SwExpect,
      vopen2SwLoLimit,
      vopen2SwHiLimit,
      vopen2SwDlogId,
      vopen2SwDlogMsg);

    // S54. close ch1-16 SEG_CAL (wait 0.65ms before step 55).
    dcvUtil->connectPhotoRly(iPins, CALSW_SEG_CAL, CONNECT);
    reg.setRegisterBus( regBus );
    hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

    if (verbose & SWITCH_STATE_INFO)
      dcvUtil->displayAllRly(iPins, "CalSwitches: before vopen1Sw");

    // S55. MV Vopen with WFMS (avg=32). Check that delta from step 53 is small.
    // Measure Vopen with CAL_ATTEN_ENA open.
    std::map<int, double> vopen1SwMeasMap;
    status &= doWfmsMeasure(
      iPins,
      vopen1SwMeasMap,
      vopen1SwExpect,
      vopen1SwLoLimit,
      vopen1SwHiLimit,
      vopen1SwDlogId,
      vopen1SwDlogMsg);

    double const vopenDelta(vopen1SwMeasMap[chan] - vopen2SwMeasMap[chan]);
    status &= GenericDlog::DLog(
      /* testID   */ vopenDeltaDlogId,
      /* slot     */ slot,
      /* chan     */ chan+1,
      /* value    */ vopenDelta,
      /* expected */ vopenDeltaExpect,
      /* loLim    */ vopenDeltaLoLimit,
      /* hiLim    */ vopenDeltaHiLimit,
      /* scaling  */ DCV::DLOG_SCALE_AUTO,
      /* units    */ DCV::DLOG_UNIT_VOLT,
      /* comment  */ vopenDeltaDlogMsg.str().c_str(),
      /* numDigits*/ DCV::DlogDefaultPrecision,
      /*          */ DCV::STDF_RATIO_LINEAR);

    // S56. close CAL_ATTEN_ENA (wait 0.65ms before step 57).
    dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrcMap[slot],
      CALSW_CAL_ATTEN_ENA,
      CONNECT);
    reg.setRegisterBus( regBus );
    hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

    if (verbose & SWITCH_STATE_INFO)
      dcvUtil->displayAllRly(iPins, "CalSwitches: before vclosed");

    // S57. MV Vclosed with WFMS (avg=32). If delta from step 53 is > 50mV or already measured 17V,
    // report Vset as Vclamp and exit loop. Show all averaged values with verbose=1 and all measurements with verbose=2.
    std::map<int, double> vclosedMeasMap;
    status &= doWfmsMeasure(
      iPins,
      vclosedMeasMap,
      vclosedExpect,
      vclosedLoLimit,
      vclosedHiLimit,
      vclosedDlogId,
      vclosedDlogMsg);

    double const vclosedDelta(vclosedMeasMap[chan] - vopen2SwMeasMap[chan]);
    if (verbose & SUPPORT_INFO)
      status &= GenericDlog::DLog(
        /* testID   */ vclosedDeltaDlogId,
        /* slot     */ slot,
        /* chan     */ chan+1,
        /* value    */ vclosedDelta,
        /* expected */ vclosedDeltaExpect,
        /* loLim    */ vclosedDeltaLoLimit,
        /* hiLim    */ vclosedDeltaHiLimit,
        /* scaling  */ DCV::DLOG_SCALE_AUTO,
        /* units    */ DCV::DLOG_UNIT_VOLT,
        /* comment  */ vclosedDeltaDlogMsg.str().c_str(),
        /* numDigits*/ DCV::DlogDefaultPrecision,
        /*          */ DCV::STDF_RATIO_LINEAR);

    if (fabs(vclosedDelta) > vclosedDeltaMax || vLin >= vLinHigh) {
      double vclamp(vLin);
      if (TesterBusIf::isSimMode())
        vclamp = vclampExpect;
       
      status &= GenericDlog::DLog(
        /* testID   */ vclampDlogId,
        /* slot     */ slot,
        /* chan     */ chan+1,
        /* value    */ vclamp,
        /* expected */ vclampExpect,
        /* loLim    */ vclampLoLimit,
        /* hiLim    */ vclampHiLimit,
        /* scaling  */ DCV::DLOG_SCALE_AUTO,
        /* units    */ DCV::DLOG_UNIT_VOLT,
        /* comment  */ vclampDlogMsg.str().c_str(),
        /* numDigits*/ DCV::DlogDefaultPrecision,
        /*          */ DCV::STDF_RATIO_LINEAR);
      break;
    }

    dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrcMap[slot],
      CALSW_CAL_ATTEN_ENA,
      DISCONNECT);
    dcvUtil->connectPhotoRly(iPins, CALSW_SEG_CAL, DISCONNECT);
    reg.setRegisterBus( regBus );
    hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

    // S58. Set LIN driver mode=Force High (alternate between High and Low) (wait 0.65ms before step 53)
    // S59. set LIN driver Vlow=14.7V (alternate Vlow and Vhigh to set next 100mV step) (wait 1ms before step 53 the next time around)
    // 60. go to step 53
  }

  // S61. Open all switches before K_DC, K_AC,  SLMS_LV, BHF, and BLF.
  UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "VHF_BHF", false);
  UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "VHS_BHS_N", false);
  UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_VLS_BLS_N", false);
  UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "R_VLF_BLF", false);

  dcvUtil->connectSlmsRly(iPins, SLMS_LV, DISCONNECT);
  dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrcMap[slot],
    CALSW_CAL_HF         |
    CALSW_CAL_HS         |
    CALSW_CAL_100UA_LOAD |
    CALSW_CAL_ATTEN_ENA  |
    CALSW_CAL_ATTEN_HS   |
    CALSW_ATTEN_HF, 
    DISCONNECT);
  dcvUtil->connectPhotoRly(iPins,
    CHSW_TRANSIENT       |
    CHSW_CAL             |
    CALSW_SEG_CAL        |
    CALBUS_BHS           |
    CALBUS_BLS           |
    CALBUS_BLF,
    DISCONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(SLMS_DELAY * 1e6)).get());

  if (!dcvUtil->connectMechaRly(iPins,
    CHSW_K_AC    |
    CHSW_K_DC    |
    CALBUS_BHF,
    DISCONNECT, true))
    return false;
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  VI.ForceV(pins, 0.0);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(SLMS_FV_RANGE_DELAY * 1e6)).get());

  VI.SetRailsV(pins, UTL_VOID, UTL_VOID, VI_RAILS_POSITIVE);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(SLMS_FV_RANGE_DELAY * 1e6)).get());
  
  return status;
}

bool AT1x_CalSwitches::runtest(const utl_IPinML& iPins, DcvMode dcvMode)
{
  bool status(true);

  // generic parameters
  DiagSupportLib::GetCharParameter("Verbose", verbose);
  DiagSupportLib::GetCharParameter("ThctlAvgCount", thctlAvgCount);
  DiagSupportLib::GetCharParameter("TdThreshold", tdThreshold);
  DiagSupportLib::GetCharParameter("ThctlVSource", thctlVSource);
  DiagSupportLib::GetCharParameter("SlmsVForce", slmsVForce);
  DiagSupportLib::GetCharParameter("ThctlBigISource", thctlBigISource);
  DiagSupportLib::GetCharParameter("ThctlSmallISource", thctlSmallISource);

  // cal and seg_cal switch section
  DiagSupportLib::GetTaskLimits("TransientOpen", transientOpenExpect, transientOpenLoLimit, transientOpenHiLimit, 0, 0, 0);
  DiagSupportLib::GetTaskLimits("KdcCalSegCalOpen", kdcCalSegCalOpenExpect, kdcCalSegCalOpenLoLimit, kdcCalSegCalOpenHiLimit, 0, 0, 0);
  DiagSupportLib::GetTaskLimits("CalOpen", calOpenExpect, calOpenLoLimit, calOpenHiLimit, 0, 0, 0);
  DiagSupportLib::GetTaskLimits("SegCalOpen", segCalOpenExpect, segCalOpenLoLimit, segCalOpenHiLimit, 0, 0, 0);
  DiagSupportLib::GetTaskLimits("KdcOpen", kdcOpenExpect, kdcOpenLoLimit, kdcOpenHiLimit, 0, 0, 0);
  // back plane section
  DiagSupportLib::GetTaskLimits("ThctlFiVopen", thctlFiVopenExpect, thctlFiVopenLoLimit, thctlFiVopenHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("BlfClosed", blfClosedExpect, blfClosedLoLimit, blfClosedHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("BlsClosed", blsClosedExpect, blsClosedLoLimit, blsClosedHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("BhfCalHfClosed", bhfCalHfClosedExpect, bhfCalHfClosedLoLimit, bhfCalHfClosedHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("BhfOpen", bhfOpenExpect, bhfOpenLoLimit, bhfOpenHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("CalHfOpen", calHfOpenExpect, calHfOpenLoLimit, calHfOpenHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("BhsCalHsClosed", bhsCalHsClosedExpect, bhsCalHsClosedLoLimit, bhsCalHsClosedHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("BhsOpen", bhsOpenExpect, bhsOpenLoLimit, bhsOpenHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("CalHsOpen", calHsOpenExpect, calHsOpenLoLimit, calHsOpenHiLimit, 0.0, 0.0, 0.0);
  // attenuator and load section
  DiagSupportLib::GetTaskLimits("CalAttenHsAttenHfClosed", calAttenHsAttenHfClosedExpect, calAttenHsAttenHfClosedLoLimit, calAttenHsAttenHfClosedHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("CalAttenHsOpen", calAttenHsOpenExpect, calAttenHsOpenLoLimit, calAttenHsOpenHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("AttenHfOpen", attenHfOpenExpect, attenHfOpenLoLimit, attenHfOpenHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("CmLoadClosed", cmLoadClosedExpect, cmLoadClosedLoLimit, cmLoadClosedHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("CmLoadOpen", cmLoadOpenExpect, cmLoadOpenLoLimit, cmLoadOpenHiLimit, 0.0, 0.0, 0.0);
  // attenuator enable section
  DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);
  DiagSupportLib::GetCharParameter("WfmsAvgCount", wfmsAvgCount);
  DiagSupportLib::GetCharParameter("VLinLow", vLinLow);
  DiagSupportLib::GetCharParameter("VLinHigh", vLinHigh);
  DiagSupportLib::GetCharParameter("VclosedDeltaMax", vclosedDeltaMax);
  DiagSupportLib::GetCharParameter("VopenBaseLimit", vopenBaseLimit);
  DiagSupportLib::GetCharParameter("VclosedBaseLimit", vclosedBaseLimit);
  DiagSupportLib::GetTaskLimits("VopenDelta", vopenDeltaExpect, vopenDeltaLoLimit, vopenDeltaHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("VclosedDelta", vclosedDeltaExpect, vclosedDeltaLoLimit, vclosedDeltaHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("Vclamp", vclampExpect, vclampLoLimit, vclampHiLimit, 0.0, 0.0, 0.0);

  double const step((vLinHigh - vLinLow) / (numTestPoints-1));
  for (int idx = 0; idx < numTestPoints; ++idx) {
    double vLin(vLinLow + idx * step);
    vLins.push_back(vLin);
    vopen2SwExpects.push_back(vLin);
    vopen2SwLoLimits.push_back(vLin - vopenBaseLimit);
    vopen2SwHiLimits.push_back(vLin + vopenBaseLimit);
    vopen1SwExpects.push_back(vLin);
    vopen1SwLoLimits.push_back(vLin - vopenBaseLimit);
    vopen1SwHiLimits.push_back(vLin + vopenBaseLimit);
    vclosedExpects.push_back(vLin);
    vclosedLoLimits.push_back(vLin - vclosedBaseLimit);
    vclosedHiLimits.push_back(vLin + vclosedBaseLimit);
  }

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().enableLog();

  dcvUtil = AT1xDcvUtil::getInstance();
  PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));

  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  dcvUtil->disconnectAll (iPins); // disconnect all relays.

  DIGITAL.SetRlv(pins, 1000.0); // 1000 ohms
  DIGITAL.SetClv(pins, 1e-9);
  DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RCLOAD);
  DIGITAL.SetVih(pins, 0.0);
  DIGITAL.SetVil(pins, 0.0);
  DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_LOW);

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
    
    int const firstSlot((*((*slotPinsGrpBySlotMap.begin()).second).Begin()).GetBoardSlot());
    g_pmu->init(firstSlot);
    thctlSlotNum = FIRST_THCTL_SLOT;
    if (cageNum==1)
      thctlSlotNum = SECOND_THCTL_SLOT;
    g_pmu->init(thctlSlotNum);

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
     
      g_pmu->gate_off(slot, 1);
      g_pmu->close_relay_cal_bus(slot, 1);
      g_pmu->gate_on(slot, 1);
      // need to force a positive current to initialize the meter
      g_pmu->force(slot, 1, 5.0, 5.0,
        0.001,
        10.0e-3,
        DcvPmu::ForceCurrent);
      g_pmu->force(slot, 1, 5.0, 5.0,
        0.000,
        10.0e-3,
        DcvPmu::ForceCurrent);
      reg.setRegisterBus( regBus );
      hwc.usDelay().wait(reg.getTag(2000).get());
           
      status &= testCalAndSegCalSwitches(iPinsPerSlot, slot, regBus);
      status &= testBackplaneSwitches(firstIPin, slot, regBus);
      status &= testAttenAndLoadSwitches(firstIPin, slot, regBus);
      status &= testAttenEnableSwitches(firstIPin, slot, regBus);

      g_pmu->gate_off(slot, 1);
      g_pmu->open_relay_cal_bus(slot, 1);
    } //for (slotItr = 
  } //for (CageIPinMLMap::iterator cageItr
  g_pmu->init(thctlSlotNum);
  dcvUtil->disconnectAll(iPins); // disconnect all relays.

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().disableLog();
  
  return status;
}

/* *************************************************************************
     Implementation of class member functions
 *****************************************************************************
******************************************************************************
Execute method for CAL switches checker:
Uses THCTL voltage and current sources to check opening and closing of CAL switches.
Since it is a long sequence of test, it is divided into 4 sections:
1.  testCalAndSegCalSwitches: test the cal and seg_cal switches
2.  testBackplaneSwitches:    test the back plane switches
3.  testAttenAndLoadSwitches: test the attenuator and load switches
4.  testAttenEnableSwitches:  test attenuator enable switches

More Detailed Steps:
Uses THCTL voltage and current sources to check opening and closing of CAL switches.
1. Set SLMS FV=10mV for positive range (wait 6ms before step 26).
2. Set transient detect threshold Vth to 2.5V for all channels (wait 0.11ms before step 5)
3. Connect K_DC for all channels. (wait 0.65ms before step 7).  Do first for safe closing of K_DC.
4. Set THCTL voltage source to 5V (wait 0.22ms before step 7)
5. Check that all channel transient detect see < 2.5V. This checks transient detect detects a low voltage with no input.
6. Connect BHF and BLF (wait 0.65ms before step 6a)
6a. Connect all ch transient detect to cal node and THCTL voltage source. (Transient, CAL, SEG_CAL,
    CAL_HF, CAL_HS, BHS, BLS) and THCTL Vsource (K11 VHF_BHF, K9 VHS_BHS, K48 VLS_BLS, K14 VLF_BLF)
    (wait 0.65ms before step 7)
7. Check that all channel transient detect see > 2.5V.  This checks all K_DC, CAL, and SEG_CAL can close.
8. Disconnect CAL switch for all channels (wait 0.65ms before step 9).
9. Check that all channel transient detect see < 2.5V.  This checks CAL switches can open.
10. Reconnect all CAL switches, and disconnect all SEG_CAL switches (wait 0.65ms before step 11).
11. Check that all channel transient detect see < 2.5V.  This checks SEG_CAL switches can open.
12. Disconnect K_DC (wait 0.65ms before step 13).  Safe opening of K_DC with SEG_CAL open.
13. Reconnect all SEG_CAL switches (wait 0.65ms before step 14).
14. Check that all channel transient detect see < 2.5V.  This checks K_DC can open.

step	connected AT1x switches                                            connected THCTL switches
3	K_DC	
6	K_DC, Transient, CAL, SEG_CAL, CAL_HF, CAL_HS, BHF, BHS, BLF, BLS	K11 VHF_BHF, K9 VHS_BHS, K48 VLS_BLS, K14 VLF_BLF
8	K_DC, Transient, SEG_CAL, CAL_HF, CAL_HS, BHF, BHS, BLF, BLS	K11 VHF_BHF, K9 VHS_BHS, K48 VLS_BLS, K14 VLF_BLF
10	K_DC, Transient, CAL, CAL_HF, CAL_HS, BHF, BHS, BLF, BLS	K11 VHF_BHF, K9 VHS_BHS, K48 VLS_BLS, K14 VLF_BLF
12	Transient, CAL, CAL_HF, CAL_HS, BHF, BHS, BLF, BLS	K11 VHF_BHF, K9 VHS_BHS, K48 VLS_BLS, K14 VLF_BLF
13	Transient, CAL, SEG_CAL, CAL_HF, CAL_HS, BHF, BHS, BLF, BLS	K11 VHF_BHF, K9 VHS_BHS, K48 VLS_BLS, K14 VLF_BLF

15. Disconnect CAL, SEG_CAL, BHS, BLS, and THCTL voltage source (open K11 VHF_BHF, K9 VHS_BHS,
    K48 VLS_BLS, K14 VLF_BLF) (wait 0.65ms before step 15a).
15a. Disconnect BHF and BLF (wait 0.65ms before step 18).
16. Set THCTL current source to 1mA and connect to HF, HS, LF, and LS (K22 BHS_BHF, K17 IHF_BHF,
    K19, K26 BLS_BLF) (wait 0.65ms before step 18).
17. Connect THCTL VM HF, use GND for LF (K5 MHF_BHF, K8 MLF_GND) (wait 0.65ms before step 18).
18. MV with THCTL and check that it is ~4V (open circuit).  This checks that all switch paths can open.
19.  Connect BLF (wait 0.65ms before step 20).
20. MV with THCTL and check that it is ~50mV.  This checks BLF can close.
21. Disconnect BLF but connect BLS (wait 0.65ms before step 22).
22. MV with THCTL and check that it is ~50mV.  This checks BLS can close.
23. Set SLMS FV=0V (wait 0.16ms before step 26)
24. Connect K_DC, ch1 SLMS_LV, and BHF (wait 0.65ms before step 25.) Safe since CAL and SEG_CAL are open.
25. Disconnect BLS, and connect ch1 CAL, ch1-16 SEG_CAL, and ch1 SLMS switches (wait 1.75ms before step 26).
    This sets the node after the SEG_CAL switches to 0V.
26. MV with THCTL and check that it is ~50mV.  This checks BHF and CAL_HF can close.
27. Disconnect BHF (wait 0.65ms before step 28).
28. MV with THCTL and check that it is ~4V (open circuit).  This checks BHF can open.
29. Reconnect BHF but disconnect CAL_HF (wait 0.65ms before step 30).
30. MV with THCTL and check that it is ~4V (open circuit).  This checks CAL_HF can open.
31. Disconnect BHF, but connect BHS (wait 0.65ms before step 32).
32. MV with THCTL and check that it is ~50mV.  This checks BHS and CAL_HS can close.
33. Disconnect BHS (wait 0.65ms before step 34).
34. MV with THCTL and check that it is ~4V (open circuit).  This checks BHS can open.
35. Reconnect BHS but disconnect CAL_HS (wait 0.65ms before step 36).
36. MV with THCTL and check that it is ~4V (open circuit).  This checks CAL_HS can open.

step	connected AT1x switches	                        connected THCTL switches
15	Transient, CAL_HF, CAL_HS, BHF, BHS, BLF, BLS	
16	Transient, CAL_HF, CAL_HS, BHF, BHS, BLF, BLS	K22 BHS_BHF, K17 IHF_BHF, K19, K26 BLS_BLF
17	Transient, CAL_HF, CAL_HS, BHF, BHS, BLF, BLS	K22 BHS_BHF, K17 IHF_BHF, K19, K26 BLS_BLF K5 MHF_BHF, K8 MLF_GND
19	Transient, CAL_HF, CAL_HS, BLF	K22 BHS_BHF, K17 IHF_BHF, K19, K26 BLS_BLF K5 MHF_BHF, K8 MLF_GND
21	Transient, CAL_HF, CAL_HS, BLS	K22 BHS_BHF, K17 IHF_BHF, K19, K26 BLS_BLF K5 MHF_BHF, K8 MLF_GND
24	Transient, CAL_HF, CAL_HS, BLS, K_DC, BHF ch1 SLMS_LV	K22 BHS_BHF, K17 IHF_BHF, K19, K26 BLS_BLF K5 MHF_BHF, K8 MLF_GND
25	Transient, CAL_HF, CAL_HS, K_DC, BHF ch1 CAL, ch1-16 SEG_CAL, ch1 SLMS & SLMS_LV	K22 BHS_BHF, K17 IHF_BHF, K19, K26 BLS_BLF K5 MHF_BHF, K8 MLF_GND
27	Transient, CAL_HF, CAL_HS, K_DC
ch1 CAL, ch1-16 SEG_CAL, ch1 SLMS & SLMS_LV	K22 BHS_BHF, K17 IHF_BHF, K19, K26 BLS_BLF K5 MHF_BHF, K8 MLF_GND
29	Transient, CAL_HS, K_DC, BHF
ch1 CAL, ch1-16 SEG_CAL, ch1 SLMS & SLMS_LV	K22 BHS_BHF, K17 IHF_BHF, K19, K26 BLS_BLF K5 MHF_BHF, K8 MLF_GND
31	Transient, CAL_HS, K_DC, BHS
ch1 CAL, ch1-16 SEG_CAL, ch1 SLMS & SLMS_LV	K22 BHS_BHF, K17 IHF_BHF, K19, K26 BLS_BLF K5 MHF_BHF, K8 MLF_GND
33	Transient, CAL_HS, K_DC
ch1 CAL, ch1-16 SEG_CAL, ch1 SLMS & SLMS_LV	K22 BHS_BHF, K17 IHF_BHF, K19, K26 BLS_BLF K5 MHF_BHF, K8 MLF_GND
35	Transient, K_DC, BHS
ch1 CAL, ch1-16 SEG_CAL, ch1 SLMS & SLMS_LV	K22 BHS_BHF, K17 IHF_BHF, K19, K26 BLS_BLF K5 MHF_BHF, K8 MLF_GND

37. Connect BHF, and disconnect THCTL current source from HS, LF, and LS (open K22 BHS_BHF, K19, and
    K26 BLS_BLF) (wait 0.65ms before step 38).  The THCTL current source is still connected to HF.
38. Disconnect BHS, and connect CAL_HS, CAL_ATTEN_ENA, CAL_ATTEN_HS, and ATTEN_HF (wait 0.65ms before step 39).
39. MV with THCTL and check that it is ~50mV.  This checks CAL_ATTEN_HS and ATTEN_HF can close.
40. Disconnect CAL_ATTEN_HS (wait 0.65ms before step 41).
41. MV with THCTL and check that it is ~4V (open circuit).  This checks CAL_ATTEN_HS can open.
42. Reconnect CAL_ATTEN_HS but disconnect ATTEN_HF (wait 0.65ms before step 43).
43. MV with THCTL and check that it is ~4V (open circuit).  This checks ATTEN_HF can open.
44. Disconnect SEG_CAL, CAL_ATTEN_ENA, CAL_HS, and CAL_ATTEN_HS, but connect CAL_HF and CAL_100uA_LOAD
    (wait 5ms before step 46).  Longer wait time because of large resistance and small currents.
45. Set THCTL current source to 1uA (wait 10ms before step 46).
46. MV with THCTL and check that it is ~1V.  This checks CAL_100uA_LOAD can close.
47. Disconnect CAL_100uA_LOAD (wait 10ms before step 48).
48. MV with THCTL and check that it is ~4V (open circuit).  This checks CAL_100uA_LOAD can open.

step	connected AT1x switches	                connected THCTL switches
37	Transient, K_DC, BHS, BHF
ch1 CAL, ch1-16 SEG_CAL, ch1 SLMS & SLMS_LV	K17 IHF_BHF, K5 MHF_BHF, K8 MLF_GND
38	Transient, K_DC, CAL_HS, BHF, CAL_ATTEN_ENA, CAL_ATTEN_HS, ATTEN_HF
ch1 CAL, ch1-16 SEG_CAL, ch1 SLMS & SLMS_LV	K17 IHF_BHF, K5 MHF_BHF, K8 MLF_GND
40	Transient, K_DC, CAL_HS, BHF, CAL_ATTEN_ENA, ATTEN_HF
ch1 CAL, ch1-16 SEG_CAL, ch1 SLMS & SLMS_LV	K17 IHF_BHF, K5 MHF_BHF, K8 MLF_GND
42	Transient, K_DC, CAL_HS, BHF, CAL_ATTEN_ENA, CAL_ATTEN_HS
ch1 CAL, ch1-16 SEG_CAL, ch1 SLMS & SLMS_LV	K17 IHF_BHF, K5 MHF_BHF, K8 MLF_GND
44	Transient, K_DC, BHF, CAL_HF, CAL_100uA_LOAD
ch1 CAL, ch1 SLMS & SLMS_LV	K17 IHF_BHF, K5 MHF_BHF, K8 MLF_GND
47	Transient, K_DC, BHF, CAL_HF
ch1 CAL, ch1 SLMS & SLMS_LV	K17 IHF_BHF, K5 MHF_BHF, K8 MLF_GND

Sweep LIN voltage and check that CAL_ATTEN_ENA switch can open and close. Vopen1sw and Vclose
is measured by WFMS, and look for voltage being clamped by op-amp ESD diode when switch is closed
and not clamped when switch is open.
48a. Set SLMS FV=-10mV for negative range (wait 6ms before step 53).
49. set LIN driver Vhigh=20V, Vlow=14.5V, and mode=Force Low (wait 1ms before step 53)
50. Turn off THCTL current source and disconnect also THCTL VM (open K17 IHF_BHF, K5 MHF_BHF, and
    K8 MLF_GND) (wait 0.65ms before step 53).
51. Disconnect Transient, ch1 SLMS, and CAL_HF, and connect WFMS and K_AC (wait 1.75ms before step 52).
52. Connect HV_Term and disconnect BHF and ch1 SLMS_LV (wait 0.65ms before step 53).
53. MV Vopen2sw with WFMS (avg=32).  Measure Vopen2sw with both CAL_SEG and CAL_ATTEN_ENA switches open.
54. close ch1-16 SEG_CAL (wait 0.65ms before step 55).
55. MV Vopen1sw with WFMS (avg=32).  Check that delta from step 53 is small. Measure Vopen1sw with
    CAL_ATTEN_ENA open.
56. close CAL_ATTEN_ENA (wait 0.65ms before step 57).
57. MV Vclosed with WFMS (avg=32).  If delta from step 53 is > 50mV or already measured 20V, report
    Vset as Vclamp and exit loop.  Show all averaged values with verbose=1 and all measurements with verbose=2.
58. set LIN driver Vlow=14.7V (next 100mV step) (wait 1ms before step 53)
59. open SEG_CAL and CAL_ATTEN_ENA (wait 0.65ms before step 53).
60. go to step 53
Clean Up:
61. Open all switches before K_DC, K_AC,  SLMS_LV, BHF, and BLF.

step	connected AT1x switches	                   connected THCTL switches
50	Transient, K_DC, BHF, CAL_HF
ch1 CAL, ch1 SLMS & SLMS_LV	
51	K_DC, K_AC, WFMS, ch1 CAL, ch1 SLMS_LV, BHF	
52	K_DC, K_AC, WFMS, ch1 CAL, HV_Term	
54	K_DC, K_AC, WFMS, ch1 CAL, HV_Term
ch1-16 SEG_CAL	
56	K_DC, K_AC, WFMS, ch1 CAL, HV_Term
ch1-16 SEG_CAL, CAL_ATTEN_ENA	

LTXC::DCVAPI::DiagStatus AT1x_CalSwitches::Execute(const utl_IPinML& iPins)
returns DiagStatus
input : full pin list
*******************************************************************************/
LTXC::DCVAPI::DiagStatus AT1x_CalSwitches::Execute(const utl_IPinML& iPins)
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

void AT1x_CalSwitches::TaskCleanup(const utl_IPinML& iPins)
{
  AT1xDcvUtil::getInstance()->disconnectAll (iPins);
}
