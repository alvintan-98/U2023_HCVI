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
// Module : AT1x_ClampVoltage.cpp
// Created: 09/01/2017
// Purpose: Implementation of AT1x_ClampVoltage Check task.
//              
// History:
//           08/28/2017   -athongkh- Created.
//
///////////////////////////////////////////////////////////////////////////

#include <math.h>
#include "support_lib/at1x_config_support/cal_data/AT1xCalData.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "AT1x_ClampVoltage.h"
#include "check/AT1x_Check_TestID_Registry.h"
#include "common/AT1x_Cal_Vrf_TestID_Registry.h"    // for AT1x_Cal_Vrf Registry
#include "testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/InstrumentTable.h" // for InstrumentTable
#include "testerbus/resource/SlotRsrcIter.h"         // for SlotRsrcIter
#include "DcvPmu.h"
#include "UnisonDlog.h"

using namespace LTXC;
using namespace Core;
using namespace DCVAPI;
using namespace DCV;
using namespace LTXC::AT1x;
using namespace LTXC::PHX_AT1x;
using namespace LTXC::PHX_AT1x::SEG1::CHEZ;

AT1x_ClampVoltage::AT1x_ClampVoltage()
{
  dcvUtil = AT1xDcvUtil::getInstance();
  dcvUtil->getPerBoardFirstSegRsrcMap(perBoardFirstSegRsrcMap);

  clampAt29VDlogId = 1;
  clampAtNeg1p8VDlogId = clampAt29VDlogId + 10;
  clampAt12p5VDlogId = clampAtNeg1p8VDlogId + 10;
  clampAt6p8VDlogId = clampAt12p5VDlogId + 10;

  clampAt29VDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Clamp at 29V";
  clampAtNeg1p8VDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Clamp at -1.8V";
  clampAt12p5VDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Clamp at 12.5V";
  clampAt6p8VDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Clamp at 6.8V";
}

bool AT1x_ClampVoltage::doWfmsMeasure(
  const utl_IPinML& iPins,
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

/* *************************************************************************
     Implementation of class member functions
 *****************************************************************************
******************************************************************************
Measure clamp voltage using transient detect and SLMS VForce:
1. Set all SLMS FV=35V (wait 6ms before step 4)  8-ch board may not have enough voltage for this measurement.
2. Connect K_AC for all channels (wait 0.65ms before step 3).
2a. Connect SLMS_LV for 1st channel group (i.e. ch 1-4, 17-20, 33-36, 49-52). (wait 0.65ms before step 3)
3. Connect transient detects for all channels and SLMS for 1st channel group (i.e. ch 1-4, 17-20, 33-36, 49-52).
   (wait 1.75ms before step 4)
4. Search transient detect threshold for 1st channel group (wait 0.11ms for each Vth setting)
5. repeat steps 2a to 4 for other 3 channel groups
6. open SLMS for all channels and close all ch K_DC and BHF (wait 1.75ms before step 7)
*******************************************************************************/
bool AT1x_ClampVoltage::measVClampUsingTdAndSlmsVForce(const utl_IPinML& iPins, int slot, Core::RegisterBus &regBus)
{
  bool status(true);
  PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  // initialize the range to correct polarity
  VI.ForceV(pins, 0.0);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(SLMS_FV_RANGE_DELAY * 1e6)).get());

  VI.SetRailsV(pins, UTL_VOID, UTL_VOID, VI_RAILS_POSITIVE);
  // S1. Set all SLMS FV=35V (wait 6ms before step 4)  8-ch board may not have enough voltage for this measurement.
  // force voltage from SLMS
  VI.ForceV(pins, slmsVForce);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(SLMS_FV_RANGE_DELAY * 1e6)).get());

  // S2. Connect K_AC for all channels (wait 0.65ms before step 3).
  if (!dcvUtil->connectMechaRly(iPins, CHSW_K_AC, CONNECT, true))
    return false;
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  // S3. Connect transient detects for all channels and SLMS for 1st channel group (i.e. ch 1-4, 17-20, 33-36, 49-52).
  //     (wait 1.75ms before step 4)
  // S5. repeat steps 2a to 4 for other 3 channel groups
  dcvUtil->connectPhotoRly(iPins, CHSW_TRANSIENT, CONNECT);
  
  std::map <int, utl_IPinML> iPinsAcrossSlmsMap;
  std::map <int, PinML> pinsAcrosSlmsMap;
  dcvUtil->getPinsAcrossSlmsMap(iPins, iPinsAcrossSlmsMap, pinsAcrosSlmsMap);
  for (std::map < int, utl_IPinML >::iterator itr(iPinsAcrossSlmsMap.begin()); itr != iPinsAcrossSlmsMap.end(); ++itr) {
    utl_IPinML iPinsAcrossSlms((*itr).second);
    PinML pinsAcrossSlms(pinsAcrosSlmsMap[(*itr).first]);

    // S2a. Connect SLMS_LV for 1st channel group (i.e. ch 1-4, 17-20, 33-36, 49-52). (wait 0.65ms before step 3)
    // S5. repeat steps 2a to 4 for other 3 channel groups
    dcvUtil->connectSlmsRly(iPinsAcrossSlms, SLMS_HV, CONNECT);
    reg.setRegisterBus( regBus );
    hwc.usDelay().wait(reg.getTag((int)(SLMS_DELAY * 1e6)).get());

    ThresholdStep searchStep(
      iPinsAcrossSlms,
      HOT_ZONE_TESTING,
      SEARCH_SAMPLE_COUNT,
      NUM_OF_LSB * TD_DAC_REF_VAL_LSB);

    searchStep.SetVerbose(verbose);
    searchStep.SetTripTarget(0); // trip target
    searchStep.SetTdReadAvgCount(tdReadAvgCount);
    searchStep.SetIsVclampTestSlms(true);
    int const searchStart(clampAt29VHiLimit / (NUM_OF_LSB * TD_DAC_REF_VAL_LSB) + 0.5);
    int const searchStop (clampAt29VLoLimit / (NUM_OF_LSB * TD_DAC_REF_VAL_LSB) + 0.5);

    UTL::IntS1D bottomResult;
    UTL::IntS1D topResult;
    UTL::FloatS1D pinResult;

    // S4. Search transient detect threshold for 1st channel group (wait 0.11ms for each Vth setting)
    // S5. repeat steps 2a to 4 for other 3 channel groups
    bool searchStatus = DcvSearchFindZoneBoundaries(
      searchStep,
      searchStart,
      searchStop,
      1,
      SEARCH_SAMPLE_COUNT,
      bottomResult,
      topResult);

# if (DISPLAY_HOT_ZONE)
    {
      if (HOT_ZONE_TESTING == 0) {
        printf("top=%d bottom=%d diff=%d\n",  topResult[0], bottomResult[0], topResult[0] - bottomResult[0]);
      } else {
        int index = 0;
        const Core::Resource slotrsrc(iPinsAcrossSlms.GetFilteredTesterBusResource());
        for (Core::SlotRsrcIter slotItr(slotrsrc); !slotItr.atEnd(); ++slotItr) {
          int slot = slotItr.getSlotId();
          printf("slot=%d top=%d bottom=%d diff=%d\n", slot, topResult[index], bottomResult[index], topResult[index] - bottomResult[index]);
          index++;
        }
      }
    }
# endif  // DISPLAY_HOT_ZONE

    searchStatus = DcvLinearSearch(
      searchStep,
      bottomResult,
      topResult,
      VRF_LINEAR_SEARCH_STEP,
      SEARCH_SAMPLE_COUNT,
      pinResult);

    if (verbose & SWITCH_STATE_INFO)
      dcvUtil->displayAllRly(iPinsAcrossSlms, "ClampVoltage: after linearSearch for clampAt29V");

    if (searchStatus == false) {
      const Core::Resource slotrsrc(iPinsAcrossSlms.GetFilteredTesterBusResource());
      for (Core::SlotRsrcIter slotItr(slotrsrc); !slotItr.atEnd(); ++slotItr) {
        int slot = slotItr.getSlotId();
        char errMessage[128];
        sprintf(errMessage, "Transient detect threshold searching failed on (%g V)", slmsVForce);
        GenericDlog::DLogFailMessage(slot, 0, -1, errMessage, "");
      }
    } else {
      int pinIdx(0);
      for (utl_IPinMLIter pinIter(iPinsAcrossSlms.Begin()); !pinIter.End(); ++pinIter, ++pinIdx) {
        int const slot(pinIter->GetBoardSlot());
        int const chan(pinIter->GetBoardChannel());

        status &= GenericDlog::DLog(
          clampAt29VDlogId,
          slot,
          chan+1,
          pinResult[pinIdx],
          clampAt29VExpect,
          clampAt29VLoLimit,
          clampAt29VHiLimit,
          DCV::DLOG_SCALE_AUTO,
          DCV::DLOG_UNIT_VOLT,
          clampAt29VDlogMsg.str().c_str());
      }
    }
    // S6. open SLMS for all channels and close all ch K_DC and BHF (wait 1.75ms before step 7)
    // Note: the K_DC is set in ThresholdStep::SetupStep when the flat (isVclampTestThctl) is true
    dcvUtil->connectSlmsRly(iPinsAcrossSlms, SLMS_LV, DISCONNECT);
    reg.setRegisterBus( regBus );
    hwc.usDelay().wait(reg.getTag((int)(SLMS_DELAY * 1e6)).get());

    if (!dcvUtil->connectMechaRly(iPinsAcrossSlms, CHSW_K_AC, DISCONNECT))
      return false;
    reg.setRegisterBus( regBus );
    hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());
  }
  VI.ForceV(pins, 0.0); // reset to 0
  
  return status;
}
  
/* *************************************************************************
     Implementation of class member functions
 *****************************************************************************
******************************************************************************
Measure clamp voltage using transient detect and THCTL IForce:
7. open SLMS_LV for all channels and set THCTL current source to -5mA and connect to ch1
   (CAL_HF, all SEG_CAL, ch1 CAL), THCTL Isourc (K17 IHF_BHF) (wait 0.65ms before step 8)
8. Search transient detect threshold for channel 1 (wait 0.11ms for each Vth setting)
9. repeat step 8 for other 63 channels, only need to change CAL relay (wait 0.65ms before next ch)
10. turn off THCTL, open all CAL related switches (open CAL_HF, SEG_CAL, CAL), THCTL Isource (openIHF_BHF)
   (wait 0.65ms before step 11)
11. open K_AC, K_DC, and BFH (wait 0.65ms before step 12)
*******************************************************************************/
bool AT1x_ClampVoltage::measVClampUsingTdAndThctlIForce(const utl_IPinML& iPins, int slot, Core::RegisterBus &regBus)
{
  bool status(true);
  PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  g_pmu->gate_off(slot, 1);
  g_pmu->close_relay_cal_bus(slot, 1);
  g_pmu->gate_on(slot, 1);
  g_pmu->force(slot, 1, 7.0, 7.0, 10e-6, fabs(thctlISource), DcvPmu::ForceCurrent); // workaround before focing a negative value
  g_pmu->force(slot, 1, 7.0, 7.0, thctlISource, fabs(thctlISource), DcvPmu::ForceCurrent);

  // S7. open SLMS_LV for all channels and set THCTL current source to -5mA and connect to ch1
  //     (CAL_HF, all SEG_CAL, ch1 CAL), THCTL Isourc (K17 IHF_BHF) (wait 0.65ms before step 8)
  if (!dcvUtil->connectMechaRly(iPins, CALBUS_BHF, CONNECT))
    return false;
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());
  dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrcMap[slot],
    CALSW_CAL_HF,
    CONNECT);
  dcvUtil->connectPhotoRly(iPins, CALSW_SEG_CAL, CONNECT);

  UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "IHF_BHF", true);
  UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MLF_GND_N", true);

  for (utl_IPinMLIter pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
    PinM pinM(UTL_GetPinMFromPgid(((*pinItr).GetPgid())));
    utl_IPinML iPin(UTL_GetInternalPinML(pinM));
    int const chan(pinItr->GetBoardChannel());

    dcvUtil->connectPhotoRly(iPin, CHSW_CAL, CONNECT);
    reg.setRegisterBus( regBus );
    hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

    ThresholdStep searchStep(
      iPin,
      HOT_ZONE_TESTING,
      SEARCH_SAMPLE_COUNT,
      NUM_OF_LSB * TD_DAC_REF_VAL_LSB);

    searchStep.SetTripTarget(0); // trip target
    searchStep.SetIsVclampTestThctl(true);
    int const searchStart(clampAtNeg1p8VHiLimit / (NUM_OF_LSB * TD_DAC_REF_VAL_LSB) + 0.5);
    int const searchStop (clampAtNeg1p8VLoLimit / (NUM_OF_LSB * TD_DAC_REF_VAL_LSB) + 0.5);

    UTL::IntS1D bottomResult;
    UTL::IntS1D topResult;
    UTL::FloatS1D pinResult;

    // S8. Search transient detect threshold for channel 1 (wait 0.11ms for each Vth setting)
    bool searchStatus = DcvSearchFindZoneBoundaries(
      searchStep,
      searchStart,
      searchStop,
      1,
     SEARCH_SAMPLE_COUNT,
      bottomResult,
      topResult);

# if (DISPLAY_HOT_ZONE)
    {
      if (HOT_ZONE_TESTING == 0) {
        printf("top=%d bottom=%d diff=%d\n",  topResult[0], bottomResult[0], topResult[0] - bottomResult[0]);
      } else {
        int index = 0;
        const Core::Resource slotrsrc(iPin.GetFilteredTesterBusResource());
        for (Core::SlotRsrcIter slotItr(slotrsrc); !slotItr.atEnd(); ++slotItr) {
          int slot = slotItr.getSlotId();
          printf("slot=%d top=%d bottom=%d diff=%d\n", slot, topResult[index], bottomResult[index], topResult[index] - bottomResult[index]);
          index++;
        }
      }
    }
# endif  // DISPLAY_HOT_ZONE

    searchStatus = DcvLinearSearch(
      searchStep,
      bottomResult,
      topResult,
      VRF_LINEAR_SEARCH_STEP,
      SEARCH_SAMPLE_COUNT,
      pinResult);

    if (verbose & SWITCH_STATE_INFO)
      dcvUtil->displayAllRly(iPin, "ClampVoltage: after linearSearch for clampAtNeg1p8V");

    if (searchStatus == false) {
      const Core::Resource slotrsrc(iPin.GetFilteredTesterBusResource());
      for (Core::SlotRsrcIter slotItr(slotrsrc); !slotItr.atEnd(); ++slotItr) {
        int slot = slotItr.getSlotId();
        char errMessage[128];
        sprintf(errMessage, "Transient detect threshold searching failed on (%g V)", slmsVForce);
        GenericDlog::DLogFailMessage(slot, 0, -1, errMessage, "");
      }
    } else {
      int pinIdx(0);
      for (utl_IPinMLIter pinIter(iPin.Begin()); !pinIter.End(); ++pinIter, ++pinIdx) {
        int const slot(pinIter->GetBoardSlot());
        int const chan(pinIter->GetBoardChannel());

        status &= GenericDlog::DLog(
          clampAtNeg1p8VDlogId,
          slot,
          chan+1,
          pinResult[pinIdx],
          clampAtNeg1p8VExpect,
          clampAtNeg1p8VLoLimit,
          clampAtNeg1p8VHiLimit,
          DCV::DLOG_SCALE_AUTO,
          DCV::DLOG_UNIT_VOLT,
          clampAtNeg1p8VDlogMsg.str().c_str());
      }
    }
    // S10. turn off THCTL, open all CAL related switches (open CAL_HF, SEG_CAL, CAL), THCTL Isource (openIHF_BHF)
    //      (wait 0.65ms before step 11)
    dcvUtil->connectPhotoRly(iPin, CHSW_CAL, DISCONNECT);
    reg.setRegisterBus( regBus );
    hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());
  }
  // S10. turn off THCTL, open all CAL related switches (open CAL_HF, SEG_CAL, CAL), THCTL Isource (openIHF_BHF)
  //     (wait 0.65ms before step 11)
  UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "O_MLF_GND_N", false);
  UTL_SYSTEMDIAG::SetRelay(thctlSlotNum, "IHF_BHF", false);
  dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrcMap[slot],
    CALSW_CAL_HF,
    DISCONNECT);
  dcvUtil->connectPhotoRly(iPins, CALSW_SEG_CAL, DISCONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());
  // S11. open K_AC, K_DC, and BFH (wait 0.65ms before step 12)
  if (!dcvUtil->connectMechaRly(iPins,
    CHSW_K_AC |
    CHSW_K_DC |
    CALBUS_BHF,
    DISCONNECT))
    return false;
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  g_pmu->force(slot, 1, 5.0, 5.0, 0.0, 10.0, DcvPmu::ForceCurrent);
  g_pmu->gate_off(slot, 1);
  g_pmu->open_relay_cal_bus(slot, 1);

  return status;
}

/* *************************************************************************
     Implementation of class member functions
 *****************************************************************************
******************************************************************************
Measure clamp voltage using WFMS:
12. Set all channel LIN Drive Vhigh=20V and Vlow=0V (wait 1ms before step 15).
13. Set all channel LIN driver mode to Force High and clear 6.8V clamp bit (should be clear by default,
    reg DBG_CALSW_STATE/CLAMP_6_8V, bit 20) (wait 0.65ms before step 15).
14. connect HV_Term, WFMS, and DIG for all ch (wait 0.65ms before step 15)
15. Use WFMS MV measure clamp voltage for all channels (avg=32).  Should measure ~12.5V+0.7V.
16. Set 6.8V clamp bit (reg DBG_CALSW_STATE/CLAMP_6_8V, bit 20)
17. Use WFMS MV measure clamp voltage for all channels (avg=32).  Should measure ~6.8V+0.7V.
Clean up:
18. Open HV_Term, WFMS, and DIG for all ch (wait 0.65ms before step 19).
19. Open K_AC.
*******************************************************************************/
bool AT1x_ClampVoltage::measVClampUsingWfms(const utl_IPinML& iPins, int slot, Core::RegisterBus &regBus)
{
  bool status(true);
  PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());
  int const chan(iPins.Begin()->GetBoardChannel());

  DIGITAL.SetRlv(pins, 1000.0); // 1000 ohms
  DIGITAL.SetClv(pins, 1e-9);
  DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RCLOAD);
  // S12. Set all channel LIN Drive Vhigh=20V and Vlow=0V (wait 1ms before step 15).
  DIGITAL.SetVih(pins, linVHigh);
  DIGITAL.SetVil(pins, linVLow);
  // S13. Set all channel LIN driver mode to Force High and clear 6.8V clamp bit (should be clear by default,
  //      reg DBG_CALSW_STATE/CLAMP_6_8V, bit 20) (wait 0.65ms before step 15).
  DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_HIGH);

  dcvUtil->connectPhotoRly(iPins, CHSW_TRANSIENT, DISCONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());
  if (!dcvUtil->connectMechaRly(iPins, CHSW_K_AC, DISCONNECT))
    return false;
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  // S14. connect HV_Term, WFMS, and DIG for all ch (wait 0.65ms before step 15)
  dcvUtil->connectPhotoRly(iPins,
    CHSW_HV_TERM | CHSW_WFMS,
    CONNECT);
  dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrcMap[slot],
    CALSW_CLAMP_6_8V,
    DISCONNECT);
  dcvUtil->connectPhotoRly(iPins, CHSW_LDR, DISCONNECT);
  dcvUtil->connectPhotoRly(iPins, CHSW_DIG, CONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  if (verbose & SWITCH_STATE_INFO)
    dcvUtil->displayAllRly(iPins, "ClampVoltage: before clampAt12p5V");

  // S15. Use WFMS MV measure clamp voltage for all channels (avg=32).  Should measure ~12.5V+0.7V.
  status &= doWfmsMeasure(
    iPins,
    clampAt12p5VExpect,
    clampAt12p5VLoLimit,
    clampAt12p5VHiLimit,
    clampAt12p5VDlogId,
    clampAt12p5VDlogMsg);

  // S16. Set 6.8V clamp bit (reg DBG_CALSW_STATE/CLAMP_6_8V, bit 20)
  dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrcMap[slot],
    CALSW_CLAMP_6_8V,
    CONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  if (verbose & SWITCH_STATE_INFO)
    dcvUtil->displayAllRly(iPins, "ClampVoltage: before clampAt6p8V");

  // S17. Use WFMS MV measure clamp voltage for all channels (avg=32).  Should measure ~6.8V+0.7V.
  status &= doWfmsMeasure(
    iPins,
    clampAt6p8VExpect,
    clampAt6p8VLoLimit,
    clampAt6p8VHiLimit,
    clampAt6p8VDlogId,
    clampAt6p8VDlogMsg);

  DIGITAL.SetVih(pins, 0.0);
  DIGITAL.SetVil(pins, 0.0);

  // Clean up:
  // S18. Open HV_Term, WFMS, and DIG for all ch (wait 0.65ms before step 19).
  // S19. Open K_AC.
  dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrcMap[slot],
    CALSW_CLAMP_6_8V,
    DISCONNECT);
  dcvUtil->connectPhotoRly(iPins,
    CHSW_DIG         |
    CHSW_WFMS        |
    CHSW_HV_TERM,
    DISCONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  if (!dcvUtil->connectMechaRly(iPins, CHSW_K_AC, DISCONNECT))
    return false;
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  return status;
}

bool AT1x_ClampVoltage::runtest(const utl_IPinML& iPins, DcvMode dcvMode)
{
  bool status(true);
  PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));

  // generic parameters
  DiagSupportLib::GetCharParameter("Verbose", verbose);
  DiagSupportLib::GetCharParameter("WfmsAvgCount", wfmsAvgCount);
  DiagSupportLib::GetCharParameter("TdReadAvgCount", tdReadAvgCount);
  DiagSupportLib::GetCharParameter("SlmsVForce", slmsVForce);
  DiagSupportLib::GetCharParameter("ThctlISource", thctlISource);
  DiagSupportLib::GetCharParameter("LinVHigh", linVHigh);
  DiagSupportLib::GetCharParameter("LinVLow", linVLow);

  // cal and seg_cal switch section
  DiagSupportLib::GetTaskLimits("ClampAt29V", clampAt29VExpect, clampAt29VLoLimit, clampAt29VHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("ClampAtNeg1p8V", clampAtNeg1p8VExpect, clampAtNeg1p8VLoLimit, clampAtNeg1p8VHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("ClampAt12p5V", clampAt12p5VExpect, clampAt12p5VLoLimit, clampAt12p5VHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("ClampAt6p8V", clampAt6p8VExpect, clampAt6p8VLoLimit, clampAt6p8VHiLimit, 0.0, 0.0, 0.0);

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().enableLog();

  dcvUtil->disconnectAll (iPins); // disconnect all relays.

  // iterate per cage. S2S aligns the slots within a cage to each others.
  PinGroupFilter filtGrpBy1(iPins, 1);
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
    g_pmu->init(thctlSlotNum);

    // Iterate over slots
    for (slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr) {
      utl_IPinML iPinsPerSlot = ((*slotItr).second); // this contains all the pins for this slot 
      PinML pinsPerSlot = UTL_GetPinMLFromPgid(iPinsPerSlot.GetPgid());
      int const slot((*iPinsPerSlot.Begin()).GetBoardSlot());
      int const firstChan((*iPinsPerSlot.Begin()).GetBoardChannel());

      Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
      const unsigned int segment = 2;  // THC FPGA is in bus seg 2
      Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segment)); // need to get the regBus for the current slot
     
      status &= measVClampUsingTdAndSlmsVForce(iPinsPerSlot, slot, regBus);
      status &= measVClampUsingTdAndThctlIForce(iPinsPerSlot, slot, regBus);
      status &= measVClampUsingWfms(iPinsPerSlot, slot, regBus);

    } //for (slotItr = 
  } //for (CageIPinMLMap::iterator cageItr
  g_pmu->init(thctlSlotNum);
  dcvUtil->disconnectAll (iPins); // disconnect all relays.

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().disableLog();
  
  return status;
}

/* *************************************************************************
     Implementation of class member functions
 *****************************************************************************
******************************************************************************
Execute method for Clamp Voltage checker:
Use various methods to measure clamp voltages. Methods are different for each
clamp because only SLMS can reach the voltage for the 29.7V clamp, only the THCTL
can go negative without driving a lot of current for the -1.8V clamp, and only LIN
can measure in parallel for all channels for the 6.8/12.5V clamp.

Since it is a long sequence of test, it is divided into 3 sections:
1.  measVClampUsingTdAndSlmsVForce:  measure clamp voltage using transient detect and SLMS VForce
2.  measVClampUsingTdAndThctlIForce: measure clamp voltage using transient detect and THCTL IForce
3.  measVClampUsingWfms:             measure clamp voltage using WFMS

Detailed steps:
1. Set all SLMS FV=35V (wait 6ms before step 4)  8-ch board may not have enough voltage for this measurement.
2. Connect K_AC for all channels (wait 0.65ms before step 3).
2a. Connect SLMS_LV for 1st channel group (i.e. ch 1-4, 17-20, 33-36, 49-52). (wait 0.65ms before step 3)
3. Connect transient detects for all channels and SLMS for 1st channel group (i.e. ch 1-4, 17-20, 33-36, 49-52).
   (wait 1.75ms before step 4)
4. Search transient detect threshold for 1st channel group (wait 0.11ms for each Vth setting)
5. repeat steps 2a to 4 for other 3 channel groups
6. open SLMS for all channels and close all ch K_DC and BHF (wait 1.75ms before step 7)

7. open SLMS_LV for all channels and set THCTL current source to -5mA and connect to ch1
   (CAL_HF, all SEG_CAL, ch1 CAL), THCTL Isourc (K17 IHF_BHF) (wait 0.65ms before step 8)
8. Search transient detect threshold for channel 1 (wait 0.11ms for each Vth setting)
9. repeat step 8 for other 63 channels, only need to change CAL relay (wait 0.65ms before next ch)
10. turn off THCTL, open all CAL related switches (open CAL_HF, SEG_CAL, CAL), THCTL Isource (openIHF_BHF)
   (wait 0.65ms before step 11)
11. open K_AC, K_DC, and BFH (wait 0.65ms before step 12)

12. Set all channel LIN Drive Vhigh=20V and Vlow=0V (wait 1ms before step 15).
13. Set all channel LIN driver mode to Force High and clear 6.8V clamp bit (should be clear by default,
    reg DBG_CALSW_STATE/CLAMP_6_8V, bit 20) (wait 0.65ms before step 15).
14. connect HV_Term, WFMS, and DIG for all ch (wait 0.65ms before step 15)
15. Use WFMS MV measure clamp voltage for all channels (avg=32).  Should measure ~12.5V+0.7V.
16. Set 6.8V clamp bit (reg DBG_CALSW_STATE/CLAMP_6_8V, bit 20)
17. Use WFMS MV measure clamp voltage for all channels (avg=32).  Should measure ~6.8V+0.7V.
Clean up:
18. Open HV_Term, WFMS, and DIG for all ch (wait 0.65ms before step 19).
19. Open K_AC.

LTXC::DCVAPI::DiagStatus AT1x_ClampVoltage::Execute(const utl_IPinML& iPins)
returns DiagStatus
input : full pin list
*******************************************************************************/
LTXC::DCVAPI::DiagStatus AT1x_ClampVoltage::Execute(const utl_IPinML& iPins)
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

void AT1x_ClampVoltage::TaskCleanup(const utl_IPinML& iPins)
{
  AT1xDcvUtil::getInstance()->disconnectAll (iPins);
}
