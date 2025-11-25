
/*************************************************************************
* (c) Copyright 2017-2018, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: AT1x_LinCapacitance.cpp
//
// Purpose: 
//
// History:
//          10/28/2016 Anthony Thongkham  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////
#include <math.h>
#include "support_lib/at1x_config_support/cal_data/AT1xCalData.h"
#include "manager/ThreadInfo.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "AT1x_LinCapacitance.h"
#include "check/AT1x_Check_TestID_Registry.h"
#include "common/AT1x_Cal_Vrf_TestID_Registry.h"    // for AT1x_Cal_Vrf Registry
#include "testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/InstrumentTable.h" // for InstrumentTable
#include "UnisonDlog.h"
#include "UTLDelayManager.h"

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;
using namespace LTXC::AT1x;
using namespace LTXC::PHX_AT1x;
using LTXC::Cosmos::MicroSecDelay;

static UTL_DELAY_MANAGER*  viDelayManager = UTL_DELAY_MANAGER::GetDelayManager();

AT1x_LinCapacitance::AT1x_LinCapacitance()
{
  numTestPoints = 2;

  vhighDlogId = 1;
  vlowDlogId = vhighDlogId + 10;
  riseTime1nfDlogId = vlowDlogId + 10;
  riseTime10nfDlogId = riseTime1nfDlogId + 10;
  measCount1nfDlogId = riseTime10nfDlogId + 10;
  measCount10nfDlogId = measCount1nfDlogId + 10;
  skipCount1nfDlogId = measCount10nfDlogId + 10;
  skipCount10nfDlogId = skipCount1nfDlogId + 10;

  vhighDbgDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Vhigh dbg";
  vhighDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Vhigh";
  vlowDbgDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Vlow dbg";
  vlowDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Vlow";
}

bool AT1x_LinCapacitance::measVhighVlow(
  PinML pins,
  utl_IPinML iPins,
  int slot,
  std::map <int, double> & v20PctMap,
  std::map <int, double> & v50PctMap,
  std::map <int, double> & v80PctMap
)
{
  bool status(true);
  bool logStatus(true);

  AT1xDcvUtil *dcvUtil(AT1xDcvUtil::getInstance());
  const unsigned seg1(1);
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
  Core::RegisterBus &regBus(instr->getRegisterBusByIndex(seg1));

  // map <chan, voltage>
  std::map <int, double> vhighMap;
  std::map <int, double> vlowMap;

  // S3. Set LIN driver mode to Force High (wait 0.65ms before step 4)
  // setup for Vhigh
  DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_HIGH);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(LIN_H_L_STATE_DELAY * 1e6)).get());

  if (verbose & SWITCH_STATE_INFO)
    dcvUtil->displayAllRly(iPins, "LinTermCapacitance: before vhigh");

  // S4. use WFMS to measure Vhigh (avg=32)
  MeasDataMap vhighMeasMap;
  dcvUtil->MeasureVSamples(
    iPins,
    vhighMeasMap,
    vhighExpect,
    avgCount);

  int pinIdx(0);
  for (utl_IPinMLIter pinItr = iPins.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
    int const chan(pinItr->GetBoardChannel());
    MeasData & vhighMeass(vhighMeasMap[pinIdx]);
    double vhighMeasSum(0.0);
    for (int measIdx(0); measIdx < avgCount; ++measIdx) {
      double vhighMeas(vhighMeass[measIdx]);
      if (TesterBusIf::isSimMode())
        vhighMeas = vhighExpect;
      vhighMeasSum += vhighMeas;
      if (verbose & AVG_DATA_SAMPLES) {
        logStatus = GenericDlog::DLog(
          /* testID   */ vhighDlogId,
          /* slot     */ slot,
          /* chan     */ chan+1,
          /* value    */ vhighMeas,
          /* expected */ vhighExpect,
          /* loLim    */ vhighLoLimit,
          /* hiLim    */ vhighHiLimit,
          /* scaling  */ DCV::DLOG_SCALE_AUTO,
          /* units    */ DCV::DLOG_UNIT_VOLT,
          /* comment  */ vhighDbgDlogMsg.str().c_str(),
          /* numDigits*/ DCV::DlogDefaultPrecision,
          /*          */ DCV::STDF_RATIO_LINEAR);
      }
    }
    double const vhighAvgMeas(vhighMeasSum / avgCount);
    vhighMap[chan] = vhighAvgMeas;
    logStatus = GenericDlog::DLog(
      /* testID   */ vhighDlogId,
      /* slot     */ slot,
      /* chan     */ chan+1,
      /* value    */ vhighAvgMeas,
      /* expected */ vhighExpect,
      /* loLim    */ vhighLoLimit,
      /* hiLim    */ vhighHiLimit,
      /* scaling  */ DCV::DLOG_SCALE_AUTO,
      /* units    */ DCV::DLOG_UNIT_VOLT,
      /* comment  */ vhighDlogMsg.str().c_str(),
      /* numDigits*/ DCV::DlogDefaultPrecision,
      /*          */ DCV::STDF_RATIO_LINEAR);
    status &= logStatus;
  }

  // S5. Set LIN driver mode to Force Low (wait 0.65ms before step 6)
  // setup for Vlow
  DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_LOW);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(LIN_H_L_STATE_DELAY * 1e6)).get());

  if (verbose & SWITCH_STATE_INFO)
    dcvUtil->displayAllRly(iPins, "LinTermCapacitance: before vlow");

  // S6. use WFMS to measure Vlow (avg=32)
  MeasDataMap vlowMeasMap;
  dcvUtil->MeasureVSamples(
    iPins,
    vlowMeasMap,
    vlowExpect,
    avgCount);

  pinIdx = 0;
  for (utl_IPinMLIter pinItr = iPins.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
    int const chan(pinItr->GetBoardChannel());
    MeasData & vlowMeass(vlowMeasMap[pinIdx]);
    double vlowMeasSum(0.0);
    for (int measIdx(0); measIdx < avgCount; ++measIdx) {
      double vlowMeas(vlowMeass[measIdx]);
      if (TesterBusIf::isSimMode())
        vlowMeas = vlowExpect;
      vlowMeasSum += vlowMeas;
      if (verbose & AVG_DATA_SAMPLES) {
        logStatus = GenericDlog::DLog(
          /* testID   */ vlowDlogId,
          /* slot     */ slot,
          /* chan     */ chan+1,
          /* value    */ vlowMeas,
          /* expected */ vlowExpect,
          /* loLim    */ vlowLoLimit,
          /* hiLim    */ vlowHiLimit,
          /* scaling  */ DCV::DLOG_SCALE_AUTO,
          /* units    */ DCV::DLOG_UNIT_VOLT,
          /* comment  */ vlowDbgDlogMsg.str().c_str(),
          /* numDigits*/ DCV::DlogDefaultPrecision,
          /*          */ DCV::STDF_RATIO_LINEAR);
      }
    }
    double const vlowAvgMeas(vlowMeasSum / avgCount);
    vlowMap[chan] = vlowAvgMeas;
    logStatus = GenericDlog::DLog(
      /* testID   */ vlowDlogId,
      /* slot     */ slot,
      /* chan     */ chan+1,
      /* value    */ vlowAvgMeas,
      /* expected */ vlowExpect,
      /* loLim    */ vlowLoLimit,
      /* hiLim    */ vlowHiLimit,
      /* scaling  */ DCV::DLOG_SCALE_AUTO,
      /* units    */ DCV::DLOG_UNIT_VOLT,
      /* comment  */ vlowDlogMsg.str().c_str(),
      /* numDigits*/ DCV::DlogDefaultPrecision,
      /*          */ DCV::STDF_RATIO_LINEAR);
    status &= logStatus;
  }
  for (utl_IPinMLIter pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
    int const chan(pinItr->GetBoardChannel());
    double const vhigh(vhighMap[chan]);
    double const vlow(vlowMap[chan]);
    v20PctMap[chan] = vlow + 0.2*(vhigh - vlow); // 20% point
    v50PctMap[chan] = vlow + 0.5*(vhigh - vlow); // 50% point
    v80PctMap[chan] = vlow + 0.8*(vhigh - vlow); // 80% point
  }
  return status;
}

bool AT1x_LinCapacitance::runtest(const utl_IPinML& iPins, DcvMode dcvMode)
{
  bool status(true);
  bool logStatus(true);

  PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));
  AT1xDcvUtil *dcvUtil(AT1xDcvUtil::getInstance());

  double vhighVlowBaseLimit(0.0);
  double riseTimePctLimit(0.0);

  DiagSupportLib::GetCharParameter("Verbose", verbose);
  DiagSupportLib::GetCharParameter("Samples", samples);
  DiagSupportLib::GetCharParameter("Resolution", resolution);
  DiagSupportLib::GetCharParameter("AvgCount", avgCount);
  DiagSupportLib::GetCharParameter("VhighExpect", vhighExpect);
  DiagSupportLib::GetCharParameter("VlowExpect", vlowExpect);
  DiagSupportLib::GetCharParameter("VhighVlowBaseLimit", vhighVlowBaseLimit);
  DiagSupportLib::GetCharParameter("RiseTime1nfExpect", riseTime1nfExpect);
  DiagSupportLib::GetCharParameter("RiseTime10nfExpect", riseTime10nfExpect);
  DiagSupportLib::GetCharParameter("RiseTimePctLimit", riseTimePctLimit);
  DiagSupportLib::GetCharParameter("RequiredMeasCount", requiredMeasCount);
  DiagSupportLib::GetCharParameter("MaxSkipMeasCount", maxSkipMeasCount);

  double const riseTime1nfLimit(riseTime1nfExpect * riseTimePctLimit);
  double const riseTime10nfLimit(riseTime10nfExpect * riseTimePctLimit);

  vhighHiLimit = vhighExpect + vhighVlowBaseLimit;
  vhighLoLimit = vhighExpect - vhighVlowBaseLimit;
  vlowHiLimit  = vlowExpect  + vhighVlowBaseLimit;
  vlowLoLimit  = vlowExpect  - vhighVlowBaseLimit;

  riseTime1nfHiLimit = riseTime1nfExpect + riseTime1nfLimit;
  riseTime1nfLoLimit = riseTime1nfExpect - riseTime1nfLimit;
  riseTime10nfHiLimit = riseTime10nfExpect + riseTime10nfLimit;
  riseTime10nfLoLimit = riseTime10nfExpect - riseTime10nfLimit;

  std::vector<int> linTermBits;
  linTermBits.push_back(CHSW_HV_TERM);
  linTermBits.push_back(CHSW_HV_TERM | CHSW_HV_TERM_10NF);

  std::vector<int> riseTimeDlogIds;
  riseTimeDlogIds.push_back(riseTime1nfDlogId);
  riseTimeDlogIds.push_back(riseTime10nfDlogId);

  std::vector<int> measCountDlogIds;
  measCountDlogIds.push_back(measCount1nfDlogId);
  measCountDlogIds.push_back(measCount10nfDlogId);

  std::vector<int> skipCountDlogIds;
  skipCountDlogIds.push_back(skipCount1nfDlogId);
  skipCountDlogIds.push_back(skipCount10nfDlogId);

  std::vector<double> riseTimeExpects;
  riseTimeExpects.push_back(riseTime1nfExpect);
  riseTimeExpects.push_back(riseTime10nfExpect);

  std::vector<double> riseTimeLoLimits;
  riseTimeLoLimits.push_back(riseTime1nfLoLimit);
  riseTimeLoLimits.push_back(riseTime10nfLoLimit);

  std::vector<double> riseTimeHiLimits;
  riseTimeHiLimits.push_back(riseTime1nfHiLimit);
  riseTimeHiLimits.push_back(riseTime10nfHiLimit);

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().enableLog();

  const unsigned seg1(1);
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  dcvUtil->disconnectAll(iPins);

  DIGITAL.SetRlv(pins, 1000.0); // 1000 ohms
  DIGITAL.SetClv(pins, 1e-9);
  DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RCLOAD);
  // S1. Set LIN Drive Vhigh=25V and Vlow=0V (wait 1ms before step 4)
  DIGITAL.SetVih(pins, vhighExpect);
  DIGITAL.SetVil(pins, vlowExpect);
  DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_HIGH);

  const double invalidMeasure = 9999.0;
  TMU.Initialize(pins);
  TMU.SetInvalidMeasureValue(pins, invalidMeasure);

  // iterate per cage. S2S aligns the slots within a cage to each others.
  PinGroupFilter filtGrpBy1(iPins, 1 );
  CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
  
  CageIPinMLMap::iterator cageItr;
  for (cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {
    int const cageNum((*cageItr).first);
    const utl_IPinML ThisCagePinML =((*cageItr).second); // this contains all the pins for this cage

    // get per slot PinML 
    PinGroupFilter filtPinsPerSlot(ThisCagePinML, 1); // use pin filter to get all pins per slot for testing.

    SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());
    SlotIPinMLMap::iterator slotItr;

    // Iterate over slots
    for (slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr) {
      utl_IPinML iPinsPerSlot =((*slotItr).second); // this contains all the pins for this slot 
      PinML pinsPerSlot = UTL_GetPinMLFromPgid(iPinsPerSlot.GetPgid());
      int const slot((*iPinsPerSlot.Begin()).GetBoardSlot());
      int const firstChan((*iPinsPerSlot.Begin()).GetBoardChannel());
      int const numPinsPerSlot(pinsPerSlot.GetNumPins());
      Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
      Core::RegisterBus &regBus(instr->getRegisterBusByIndex(seg1));
      AT1x::AT1xCalData &calData(AT1x::AT1xCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));

      // S2. Connect LIN to WFMS (HV_Term, WFMS) (wait 0.65ms before step 4)
      // connect all channels of the slot from LIN drive and WFMS to Central Cal
      dcvUtil->connectPhotoRly(iPinsPerSlot,
        CHSW_WFMS     |
        CHSW_HV_TERM,
        CONNECT);
      reg.setRegisterBus( regBus );
      hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

      // S3. Set LIN driver mode to Force High (wait 0.65ms before step 4)
      // S4. use WFMS to measure Vhigh (avg=32)
      // S5. Set LIN driver mode to Force Low (wait 0.65ms before step 6)
      // S6. use WFMS to measure Vlow (avg=32)
      // map <chan, thresholdPercent>
      std::map <int, double> v20PctMap;
      std::map <int, double> v50PctMap;
      std::map <int, double> v80PctMap;
      measVhighVlow(
        pinsPerSlot,
        iPinsPerSlot,
        slot,
        v20PctMap,
        v50PctMap,
        v80PctMap
      );

      // S7. Set WFMS thresholds to 20%/50%/80% of measured Vhigh and Vlow (reg WF_RISE_LEVEL_LOW/MID/HIGH
      //     and WF_FALL_LEVEL_LOW/MID/HIGH)
      // setup Levels
      UTL::PinML goodPinsPerSlot;
      for (utl_IPinMLIter pinItr = iPinsPerSlot.Begin(); !pinItr.End(); ++pinItr) {
        int const chan(pinItr->GetBoardChannel());
        PinM pinM(UTL_GetPinMFromPgid((*pinItr).GetPgid()));
        if (v80PctMap[chan] > v50PctMap[chan] && v50PctMap[chan] > v20PctMap[chan]) {
          TMULevelStruct riseFallLevels(1, v80PctMap[chan], v50PctMap[chan], v20PctMap[chan]);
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
          goodPinsPerSlot += pinM;
        } else {
          std::cout << "Warning: skip rise/fall measurement and related test on channel (" << (chan+1)
            << ") on slot (" << slot << ") because the amplitude is too low."
            << std::endl;
        }
      }
      utl_IPinML iGoodPinsPerSlot(UTL_GetInternalPinML(goodPinsPerSlot));

      for (int tpIdx(0); tpIdx < numTestPoints; ++tpIdx) {
        std::stringstream riseTimeDlogMsg;
        std::stringstream riseTimeDbgDlogMsg;
        std::stringstream measCountDlogMsg;
        std::stringstream skipCountDlogMsg;
        if (tpIdx == 0) {
          riseTimeDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", 1nF rise time";
          riseTimeDbgDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", 1nF rise time dbg";
          measCountDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", 1nF meas count";
          skipCountDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", 1nF skip count";
        } else {
          riseTimeDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", 10nF rise time";
          riseTimeDbgDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", 10nF rise time dbg";
          measCountDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", 10nF meas count";
          skipCountDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", 10nF skip count";
        }

        // S12. change capacitance to 10nF (HV_Term_10NF) (wait 0.65ms before step 13)
        // connect all channels of the slot from LIN drive and WFMS to Central Cal
        dcvUtil->connectPhotoRly(iPinsPerSlot, linTermBits[tpIdx], CONNECT);
        reg.setRegisterBus( regBus );
        hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

        std::map <int, double> riseTimeMeasSumMap;
        std::map <int, int>    skipMeasCountMap;
        std::map <int, int>    goodMeasCountMap;
        std::map <int, bool>   isDoneMap;
        bool isDone(false);
        while (!isDone) {
          // make sure all channels are set up to drive low
          DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_LOW);
          reg.setRegisterBus( regBus );
          hwc.usDelay().wait(reg.getTag((int)(LIN_H_L_STATE_DELAY * 1e6)).get());

          // S9. use WFMS to capture 8000 samples at 20ns resolution, which is 160us total (wait 160us before step 10)
          // S13. repeat steps 8 to 11 to measure rise time for 10nF
          TMU.Start(goodPinsPerSlot); // To read rise/fall time measurement average result

          // S8. Set LIN driver mode to Force High
          // S13. repeat steps 8 to 11 to measure rise time for 10nF
          // setup for vhigh
          DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_HIGH);
          TMU.Wait(goodPinsPerSlot);

          if (verbose & SWITCH_STATE_INFO)
            dcvUtil->displayAllRly(iPins, "LinTermCapacitance: before ReadMeasureRiseTimeAverage");

          // S10. measure 20%/80% rise time
          // S13. repeat steps 8 to 11 to measure rise time for 10nF
          // To read rise time measurement average result
          FloatM1D loHiRiseM1D;
          TMU.ReadMeasureRiseTimeAverage(goodPinsPerSlot, TMU_CMP_LOW, TMU_CMP_HIGH, loHiRiseM1D, UTL_VOID);

          int pinIdx(0);
          isDone = true;
          for (utl_IPinMLIter pinItr = iGoodPinsPerSlot.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
            int const chan(pinItr->GetBoardChannel());
            double riseTimeMeas(loHiRiseM1D[SITE_1][pinIdx]);
            if (TesterBusIf::isSimMode()) {
              riseTimeMeas = riseTimeExpects[tpIdx];
            }
            if (riseTimeMeas == invalidMeasure) {
              ++skipMeasCountMap[chan];
            } else {
              if (goodMeasCountMap[chan] < requiredMeasCount) {
                riseTimeMeasSumMap[chan] += riseTimeMeas;
                ++goodMeasCountMap[chan];
                if (verbose & AVG_DATA_SAMPLES) {
                  GenericDlog::DLog(
                    /* testID   */ riseTimeDlogIds[tpIdx],
                    /* slot     */ slot,
                    /* chan     */ chan+1,
                    /* value    */ riseTimeMeas,
                    /* expected */ riseTimeExpects[tpIdx],
                    /* loLim    */ riseTimeLoLimits[tpIdx],
                    /* hiLim    */ riseTimeHiLimits[tpIdx],
                    /* scaling  */ DCV::DLOG_SCALE_NANO,
                    /* units    */ DCV::DLOG_UNIT_SEC,
                    /* comment  */ riseTimeDbgDlogMsg.str().c_str(),
                    /* numDigits*/ 10, //DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
                }
              }
            }
            // S11. repeat steps 8 to 10 to calculate average of 10 measurements for rise time, skip if measurement is not
            //      valid (no edge detected) but limit the number of skipped measurements to 20 (data log all in verbose)
            // S13. repeat steps 8 to 11 to measure rise time for 10nF
            if (goodMeasCountMap[chan] >= requiredMeasCount || skipMeasCountMap[chan] > maxSkipMeasCount) {
              isDoneMap[chan] = true;
            } else {
              isDoneMap[chan] = false;
              isDone = false;
            }
          }
        }

        for (utl_IPinMLIter pinItr = iGoodPinsPerSlot.Begin(); !pinItr.End(); ++pinItr) {
          int const chan(pinItr->GetBoardChannel());
          if (goodMeasCountMap[chan]) { // at least one good measurement
            double const riseTimeVal(riseTimeMeasSumMap[chan] / goodMeasCountMap[chan]);
            logStatus = GenericDlog::DLog(
              /* testID   */ riseTimeDlogIds[tpIdx],
              /* slot     */ slot,
              /* chan     */ chan+1,
              /* value    */ riseTimeVal,
              /* expected */ riseTimeExpects[tpIdx],
              /* loLim    */ riseTimeLoLimits[tpIdx],
              /* hiLim    */ riseTimeHiLimits[tpIdx],
              /* scaling  */ DCV::DLOG_SCALE_NANO,
              /* units    */ DCV::DLOG_UNIT_SEC,
              /* comment  */ riseTimeDlogMsg.str().c_str(),
              /* numDigits*/ 10, //DCV::DlogDefaultPrecision,
              /*          */ DCV::STDF_RATIO_LINEAR);
            status &= logStatus;
            logStatus = GenericDlog::DLog(
              /* testID   */ measCountDlogIds[tpIdx],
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
            status &= logStatus;
            if (verbose & SUPPORT_INFO) { // some good measurements and some skip count
              logStatus = GenericDlog::DLog(
                /* testID   */ skipCountDlogIds[tpIdx],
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
              status &= logStatus;
            }
          } else { // none of measurement is good
            logStatus = GenericDlog::DLog(
              /* testID   */ riseTimeDlogIds[tpIdx],
              /* slot     */ slot,
              /* chan     */ chan+1,
              /* value    */ invalidMeasure,
              /* expected */ riseTimeExpects[tpIdx],
              /* loLim    */ riseTimeLoLimits[tpIdx],
              /* hiLim    */ riseTimeHiLimits[tpIdx],
              /* scaling  */ DCV::DLOG_SCALE_NANO,
              /* units    */ DCV::DLOG_UNIT_SEC,
              /* comment  */ riseTimeDlogMsg.str().c_str(),
              /* numDigits*/ 10, //DCV::DlogDefaultPrecision,
              /*          */ DCV::STDF_RATIO_LINEAR);
            status &= logStatus;
            logStatus = GenericDlog::DLog(
              /* testID   */ measCountDlogIds[tpIdx],
              /* slot     */ slot,
              /* chan     */ chan+1,
              /* value    */ 0,
              /* expected */ requiredMeasCount,
              /* loLim    */ requiredMeasCount - 0.5,
              /* hiLim    */ requiredMeasCount + 0.5,
              /* scaling  */ DCV::DLOG_SCALE_NONE,
              /* units    */ DCV::DLOG_UNIT_NONE,
              /* comment  */ measCountDlogMsg.str().c_str(),
              /* numDigits*/ 10, //DCV::DlogDefaultPrecision,
              /*          */ DCV::STDF_RATIO_LINEAR);
            if (verbose & SUPPORT_INFO) {
              logStatus = GenericDlog::DLog(
                /* testID   */ skipCountDlogIds[tpIdx],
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
              status &= logStatus;
            }
          }
        }
        // disconnect all channels of the slot from LIN drive and WFMS from Central Cal
        dcvUtil->connectPhotoRly(iPinsPerSlot, linTermBits[tpIdx], DISCONNECT);
        reg.setRegisterBus( regBus );
        hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());
      }
      // disconnect all channels of the slot from LIN drive and WFMS from Central Cal
      dcvUtil->connectPhotoRly(iPinsPerSlot, CHSW_WFMS, DISCONNECT);
      reg.setRegisterBus( regBus );
      hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());
    } // for (slotItr = slotPinGrpBySlotMap.begin
  } // for (cageItr = cagePinGrpBy1Map

  // disconnect and clean up
  dcvUtil->disconnectAll(iPins);

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().disableLog();

  return status;
}

/* *************************************************************************
     Implementation of class member functions
 *****************************************************************************
******************************************************************************
Execute method for the LIN Capacitance and switch checker:
Use WFMS to measure rise/fall times of LIN waveform to check difference in LIN termination capacitance.
All channels should be done in parallel.
1.  Set LIN Drive Vhigh=25V and Vlow=0V (wait 1ms before step 4)
2.  Connect LIN to WFMS (HV_Term, WFMS) (wait 0.65ms before step 4)
3.  Set LIN driver mode to Force High (wait 0.65ms before step 4)
4.  use WFMS to measure Vhigh (avg=32)
5.  Set LIN driver mode to Force Low (wait 0.65ms before step 6)
6.  use WFMS to measure Vlow (avg=32)
7.  Set WFMS thresholds to 20%/50%/80% of measured Vhigh and Vlow
    (reg WF_RISE_LEVEL_LOW/MID/HIGH and WF_FALL_LEVEL_LOW/MID/HIGH)
8.  use WFMS to capture 8000 samples at 20ns resolution, which is 160us total
9.  Set LIN driver mode to Force High (wait 160us before step 10)
10. measure 20%/80% rise time
11. repeat steps 8 to 10 to calculate average of 10 measurements for rise time,
    skip if measurement is not valid (no edge detected) but limit the number of
    skipped measurements to 20 (data log all in verbose)
12. change capacitance to 10nF (HV_Term_10NF) (wait 0.65ms before step 13)
13. repeat steps 8 to 11 to measure rise time for 10nF

LTXC::DCVAPI::DiagStatus AT1x_LinCapacitance::Execute(const utl_IPinML& iPins)
returns DiagStatus
input : full pin list
*******************************************************************************/
LTXC::DCVAPI::DiagStatus AT1x_LinCapacitance::Execute(const utl_IPinML& iPins)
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

void AT1x_LinCapacitance::TaskCleanup(const utl_IPinML& iPins)
{
  AT1xDcvUtil::getInstance()->disconnectAll(iPins);
}
