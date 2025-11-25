
/*************************************************************************
* (c) Copyright 2016-2017, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: AT1x_MeasureCurrent.cpp
//
// Purpose: 
//
// History:
//          10/28/2016 Anthony Thongkham  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////
#include <math.h>
#include <algorithm>
#include "support_lib/at1x_config_support/cal_data/AT1xCalData.h"
#include "libdiags/polyFitCal/polyFitCal.h"
#include "manager/ThreadInfo.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "AT1x_MeasureCurrent.h"
#include "check/AT1x_Check_TestID_Registry.h"
#include "common/AT1x_Cal_Vrf_TestID_Registry.h"    // for AT1x_Cal_Vrf Registry
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"        // for SlotRsrcIter
#include "core/testerbus/manager/InstrumentTable.h" // for InstrumentTable
#include "DcvPmu.h"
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

AT1x_MeasureCurrent::AT1x_MeasureCurrent()
{
  AT1xDcvUtil::getInstance()->getPerBoardFirstSegRsrcMap(perBoardFirstSegRsrcMap);
}

bool AT1x_MeasureCurrent::runtest(const utl_IPinML& iPins, DcvMode dcvMode)
{
  bool status(true);
  bool logStatus(true);

  PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

  AT1xDcvUtil *dcvUtil(AT1xDcvUtil::getInstance());

  utl_IPinMLIter pinItr;
  std::map <int, std::vector<PinInfoStatusData>> pinInfoStatusData1D;// holds all pin data
  pinInfoStatusData1D[AT1x::RANGE_POS].assign(iPins.GetNumPins(), PinInfoStatusData());
  pinInfoStatusData1D[AT1x::RANGE_NEG].assign(iPins.GetNumPins(), PinInfoStatusData());

  std::map<int, std::vector<double>> testPoints;
  std::map<int, std::vector<double>> miExpects;
  std::map<int, std::vector<double>> miLoLimits;
  std::map<int, std::vector<double>> miAvgLoLimits;
  std::map<int, std::vector<double>> miHiLimits;
  std::map<int, std::vector<double>> miAvgHiLimits;
  std::map<int, std::vector<double>> mvExpects;
  std::map<int, std::vector<double>> mvLoLimits;
  std::map<int, std::vector<double>> mvHiLimits;

  int verbose(0);
  int miAvgCount(1);
  int numTestPoints(11);
  double miBaseLimit(0.0);
  double miPctLimit(0.0);
  double mvBaseLimit(0.0);

  double calPathResExpect(0.0);
  double calPathResLoLimit(0.0);
  double calPathResHiLimit(0.0);
  DiagSupportLib::GetTaskLimits("CalPathRes", calPathResExpect, calPathResLoLimit, calPathResHiLimit, 0.0, 0.0, 0.0);

  double offsetExpect(0.0);
  double offsetLoLimit(0.0);
  double offsetHiLimit(0.0);
  DiagSupportLib::GetTaskLimits("Offset", offsetExpect, offsetLoLimit, offsetHiLimit, 0.0, 0.0, 0.0);

  double gainExpect(0.0);
  double gainLoLimit(0.0);
  double gainHiLimit(0.0);
  DiagSupportLib::GetTaskLimits("Gain", gainExpect, gainLoLimit, gainHiLimit, 0.0, 0.0, 0.0);

  double c2Expect(0.0);
  double c2LoLimit(0.0);
  double c2HiLimit(0.0);
  DiagSupportLib::GetTaskLimits("C2", c2Expect, c2LoLimit, c2HiLimit, 0.0, 0.0, 0.0);

  double c3Expect(0.0);
  double c3LoLimit(0.0);
  double c3HiLimit(0.0);
  DiagSupportLib::GetTaskLimits("C3", c3Expect, c3LoLimit, c3HiLimit, 0.0, 0.0, 0.0);

  DiagSupportLib::GetCharParameter("Verbose", verbose);
  DiagSupportLib::GetCharParameter("MiAvgCount", miAvgCount);
  DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);
  DiagSupportLib::GetCharParameter("MiBaseLimit", miBaseLimit);
  DiagSupportLib::GetCharParameter("MiPctLimit",  miPctLimit);
  if (dcvMode == checker)
    DiagSupportLib::GetCharParameter("MvBaseLimit", mvBaseLimit);


  if (dcvMode == calibrate) {
    std::string posTpBaseStr("PosTp");
    std::string negTpBaseStr("NegTp");
    for (int tpIdx = 0; tpIdx < numTestPoints; ++tpIdx) {
      std::stringstream tpNumStr;
      tpNumStr << (tpIdx+1);

      std::string posTpStr(posTpBaseStr);
      posTpStr += tpNumStr.str();
      double posTp(0.0);
      DiagSupportLib::GetCharParameter(posTpStr.c_str(), posTp);
      testPoints[AT1x::RANGE_POS].push_back(posTp);

      std::string negTpStr(negTpBaseStr);
      negTpStr += tpNumStr.str();
      double negTp(0.0);
      DiagSupportLib::GetCharParameter(negTpStr.c_str(), negTp);
      testPoints[AT1x::RANGE_NEG].push_back(negTp);
    }
  } else {
    double posTpLow;
    double posTpHigh;
    double negTpLow;
    double negTpHigh;
    DiagSupportLib::GetCharParameter("PosTpLow",  posTpLow);
    DiagSupportLib::GetCharParameter("PosTpHigh", posTpHigh);
    DiagSupportLib::GetCharParameter("NegTpLow",  negTpLow);
    DiagSupportLib::GetCharParameter("NegTpHigh", negTpHigh);

    double const posStep((posTpHigh - posTpLow) / (numTestPoints-1));
   for (int idx = 0; idx < numTestPoints; ++idx) {
      double tp(posTpLow + idx * posStep);
      testPoints[AT1x::RANGE_POS].push_back(tp);
    }
    double negStep((negTpHigh - negTpLow) / (numTestPoints-1));
    for (int idx = 0; idx < numTestPoints; ++idx) {
      double tp(negTpLow + idx * negStep);
      testPoints[AT1x::RANGE_NEG].push_back(tp);
    }
  }
  for (int idx = 0; idx < numTestPoints; ++idx) {
    double const posTp(testPoints[AT1x::RANGE_POS][idx]);
    double const negTp(testPoints[AT1x::RANGE_NEG][idx]);
    double const miPosExpect(posTp);
    double const miNegExpect(negTp);
    double const miPosLimit(miBaseLimit * 4 + fabs(miPosExpect) * miPctLimit * 4);
    double const miAvgPosLimit(miBaseLimit + fabs(miPosExpect) * miPctLimit);
    double const miNegLimit(miBaseLimit * 4 + fabs(miNegExpect) * miPctLimit * 4);
    double const miAvgNegLimit(miBaseLimit + fabs(miNegExpect) * miPctLimit);

    miExpects[AT1x::RANGE_POS].push_back(miPosExpect);
    miExpects[AT1x::RANGE_NEG].push_back(miNegExpect);

    miLoLimits[AT1x::RANGE_POS].push_back(miPosExpect - miPosLimit);
    miAvgLoLimits[AT1x::RANGE_POS].push_back(miPosExpect - miAvgPosLimit);
    miLoLimits[AT1x::RANGE_NEG].push_back(miNegExpect - miNegLimit);
    miAvgLoLimits[AT1x::RANGE_NEG].push_back(miNegExpect - miAvgNegLimit);

    miHiLimits[AT1x::RANGE_POS].push_back(miPosExpect + miPosLimit);
    miAvgHiLimits[AT1x::RANGE_POS].push_back(miPosExpect + miAvgPosLimit);
    miHiLimits[AT1x::RANGE_NEG].push_back(miNegExpect + miNegLimit);
    miAvgHiLimits[AT1x::RANGE_NEG].push_back(miNegExpect + miAvgNegLimit);

    if (dcvMode == checker) {
      double const mvPosExpect(-posTp*THCTL_SLMS_RES_AT1x); // 40 ohms
      double const mvNegExpect(-negTp*THCTL_SLMS_RES_AT1x); // 40 ohms
      double const mvMinPosLimit(std::min(-posTp*4*THCTL_SLMS_RES_AT1x, 0.0) - mvBaseLimit); // 150 ohms
      double const mvMaxPosLimit(std::max(-posTp*4*THCTL_SLMS_RES_AT1x, 0.0) + mvBaseLimit); // 150 ohms
      double const mvMinNegLimit(std::min(-negTp*4*THCTL_SLMS_RES_AT1x, 0.0) - mvBaseLimit); // 150 ohms
      double const mvMaxNegLimit(std::max(-negTp*4*THCTL_SLMS_RES_AT1x, 0.0) + mvBaseLimit); // 150 ohms

      mvExpects[AT1x::RANGE_POS].push_back(mvPosExpect);
      mvExpects[AT1x::RANGE_NEG].push_back(mvNegExpect);

      mvLoLimits[AT1x::RANGE_POS].push_back(mvMinPosLimit);
      mvLoLimits[AT1x::RANGE_NEG].push_back(mvMinNegLimit);

      mvHiLimits[AT1x::RANGE_POS].push_back(mvMaxPosLimit);
      mvHiLimits[AT1x::RANGE_NEG].push_back(mvMaxNegLimit);
    }
  }

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().enableLog();

  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  // initialize SLMS PPMU
  if (verbose & AVG_DATA_SAMPLES)
    VI.SetMeasureSamples(pins, 1);
  else
    VI.SetMeasureSamples(pins, miAvgCount);
  VI.SetMeasureDelay(pins, MI_MEAS_SAMPLE_DELAY);
  VI.SetMeasureIRange(pins, 0.0127);

  dcvUtil->disconnectAll(iPins);

  // iterate per cage. S2S aligns the slots within a cage to each others.
  PinGroupFilter filtGrpBy1(iPins, 1 );
  CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
  
  CageIPinMLMap::iterator cageItr;
  int slotIdx = 0;
  int baseIdx(0);
  for (cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {
    int const cageNum((*cageItr).first);
    const utl_IPinML ThisCagePinML =((*cageItr).second); // this contains all the pins for this cage

    // get per slot PinML 
    PinGroupFilter filtPinsPerSlot(ThisCagePinML, 1); // use pin filter to get all pins per slot for testing.

    SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());
    SlotIPinMLMap::iterator slotItr;

    int const firstSlot((*((*slotPinsGrpBySlotMap.begin()).second).Begin()).GetBoardSlot());
    g_pmu->init(firstSlot);
    int thcSlotNum(FIRST_THCTL_SLOT);
    if (cageNum==1)
      thcSlotNum = SECOND_THCTL_SLOT;
    g_pmu->init(thcSlotNum);

    // Iterate over slots
    for (slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr, ++slotIdx) {
      utl_IPinML iPinsPerSlot =((*slotItr).second); // this contains all the pins for this slot 
      PinML pinsPerSlot = UTL_GetPinMLFromPgid(iPinsPerSlot.GetPgid());
      int const slot((*iPinsPerSlot.Begin()).GetBoardSlot());
      int const firstChan((*iPinsPerSlot.Begin()).GetBoardChannel());
      int const numPinsPerSlot(pinsPerSlot.GetNumPins());
      Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
      const unsigned int segment(2);  // THC FPGA is in bus seg 2
      Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segment));

      std::map <int, utl_IPinML> iPinsPerSegMap;
      std::map <int, PinML> pinsPerSegMap;
      dcvUtil->getPinsPerSegMap(iPinsPerSlot, iPinsPerSegMap, pinsPerSegMap);

      // initialize THCTL meter
      g_pmu->gate_off(slot, 1);
      g_pmu->close_relay_cal_bus(slot, 1);
      g_pmu->gate_on(slot, 1);
      g_pmu->set_measure_mode_voltage(slot, 1, 10.0);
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

      for (int rangeIdx = 0; rangeIdx < AT1x::MAX_RANGES; ++rangeIdx) {
        // map <tpIdx, map <chanId, iForce> >
        std::map <int, std::map <int, double> > iForceMapMap;
        // map <tpIdx, map <chanId, vMeas> >
        std::map <int, std::map <int, double> > vMeasMapMap;

        for (int tpIdx = 0; tpIdx < numTestPoints; ++tpIdx) {
          std::map <int, double> & vMeasMap(vMeasMapMap[tpIdx]);
          std::map <int, double> & iForceMap(iForceMapMap[tpIdx]);
          double const testPoint(testPoints[rangeIdx][tpIdx]);
          double const miExpect(miExpects[rangeIdx][tpIdx]);
          double const miLoLimit(miLoLimits[rangeIdx][tpIdx]);
          double const miAvgLoLimit(miAvgLoLimits[rangeIdx][tpIdx]);
          double const miHiLimit(miHiLimits[rangeIdx][tpIdx]);
          double const miAvgHiLimit(miAvgHiLimits[rangeIdx][tpIdx]);

          int const thctlDlogId((tpIdx+1) + rangeIdx * 1000 + 200);
          int const slmsDlogId ((tpIdx+1) + rangeIdx * 1000 + 400);

          char tpStr[80];
          sprintf(tpStr, "%g mA", testPoint * 1000.0);
          std::string rangeStr(rangeIdx == 0 ? ", pos range" : ", neg range"); 
          std::stringstream slmsDlogMsg;
          slmsDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << rangeStr << ", " << (tpStr);
          std::stringstream slmsDbgDlogMsg;
          slmsDbgDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << rangeStr << ", dbg, " << (tpStr);
          std::stringstream thctlDlogMsg;
          thctlDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << rangeStr << ", MV, " << (tpStr);

          int perSlotPinIdx(0);
          for (int segIdx = 0; segIdx < PHX_AT1x::NUM_SEGMENTS; ++segIdx) {
            std::map <int, double> slmsAvgMeasMap;
            int const numPinsPerSeg(iPinsPerSegMap[segIdx].GetNumPins());
            if (numPinsPerSeg == 0)
              continue;
            for (utl_IPinMLIter pinItr = iPinsPerSegMap[segIdx].Begin(); !pinItr.End(); ++pinItr, ++perSlotPinIdx) {
              int const chan(pinItr->GetBoardChannel());
              PinM pinM(UTL_GetPinMFromPgid((*pinItr).GetPgid()));
              utl_IPinML iPin = UTL_GetInternalPinML(pinM);
              double slmsAvgMeas(0.0);
              bool isCalibrated(false);
              if (dcvMode == calibrate) {
                std::map <int, double>::iterator slmsAvgMeasItr(slmsAvgMeasMap.find(chan%4));
                if (slmsAvgMeasItr != slmsAvgMeasMap.end()) {
                  slmsAvgMeas = slmsAvgMeasItr->second;
                  isCalibrated = true;
                }
              }

              if (dcvMode == checker || dcvMode == verify || (dcvMode == calibrate && !isCalibrated)) {
                VI.Connect(pinM, VI_TO_DUT, VI_MODE_LOCAL);
                // Chk/Cal/Vrf:
                // S2. Set cal'ed SLMS FV=10mV for positive range (wait 6ms before step 5).
                // S3. Set cal'ed SLMS FV=0V (wait 0.16ms before step 5).
                // S10. Set SLMS FV=-10mV for negative range (wait 6ms before step 5).
                // initialize the SLMS force voltage range based on positive or negative range
                VI.ForceV(pinM, 0.0);
                reg.setRegisterBus( regBus );
                hwc.usDelay().wait(reg.getTag((int)(SLMS_FV_RANGE_DELAY * 1e6)).get());

                VI.SetRailsV(pinM, UTL_VOID, UTL_VOID, rangeIdx == 0 ? VI_RAILS_POSITIVE : VI_RAILS_NEGATIVE);
                reg.setRegisterBus( regBus );
                hwc.usDelay().wait(reg.getTag((int)(SLMS_FV_RANGE_DELAY * 1e6)).get());
                VI.ForceV(pinM, 0.0);

                // Since VI.Connect connect TRANSIENT, need to disconnect it
                dcvUtil->connectPhotoRly(iPin, CHSW_TRANSIENT, DISCONNECT);

                // Chk/Cal/Vrf:
                // S0. Connect ch1 K_DC, ch1 SLMS_LV, BHF, and BLF (wait 0.65ms before step 1)
                // S1. Connect ch1 SLMS to cal node no attenuator (ch1 SLMS, ch1 CAL, all SEG_CAL, CAL_HF)
                //     and THCTL FI (K16 IHG_BHG, K17 IHF_BFH) (wait 1.75ms before step 5).
                dcvUtil->connectSlmsRly(iPin, SLMS_HV, CONNECT);
                if (!dcvUtil->connectMechaRly(iPin,
                  CHSW_K_DC |
                  CALBUS_BHF,
                  CONNECT))
                  return false;
                reg.setRegisterBus( regBus );
                hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

                // per board
                dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrcMap[slot],
                  CALSW_CAL_HF,
                  CONNECT);

                // per channel and segment
                dcvUtil->connectPhotoRly(iPin,
                  CHSW_CAL      |
                  CALSW_SEG_CAL |
                  CALBUS_BLF,
                  CONNECT);

                // Chk/Cal/Vrf:
                // S4. Set THCTL FI to (-1mA), negative of set point (wait 0.65ms before step 5).

                // Use THCTL to force current
                if (fabs(testPoint) < MIN_THCTL_FI) {
                  g_pmu->force(slot, 1, 5.0, 5.0,
                    -testPoint,
                    -testPoint,
                    DcvPmu::ForceNone);

                  // S4. Set THCTL FI to (0mA), negative of set point (wait 0.65ms before step 5). For set
                  //     points < 20nA in magnitude, open switches instead (SLMS, SLMS_LV, CAL, SEG_CAL).
                  //     This should give us a more accurate 0 current than the THCTL.
                  dcvUtil->connectSlmsRly(iPin, SLMS_LV, DISCONNECT);
                  dcvUtil->connectPhotoRly(iPin,
                    CHSW_CAL      |
                    CALSW_SEG_CAL,
                    DISCONNECT);
                  reg.setRegisterBus( regBus );
                  hwc.usDelay().wait(reg.getTag((int)(SLMS_DELAY * 1e6)).get());

                  if (!dcvUtil->connectMechaRly(iPin, CHSW_K_DC, DISCONNECT))
                    return false;
                } else {
                  g_pmu->force(slot, 1, 5.0, 5.0,
                    -testPoint,
                    -testPoint,
                    DcvPmu::ForceCurrent);
                }
                reg.setRegisterBus( regBus );
                hwc.usDelay().wait(reg.getTag((int)(SLMS_DELAY * 1e6)).get());

                if (verbose & SWITCH_STATE_INFO) {
                  std::stringstream msg;
                  msg << "MeasureCurrent: before measure"
                    << (rangeIdx == 0 ? " on pos range" : " on neg range");
                  dcvUtil->displayAllRly(iPin, msg.str());
                }

                if (dcvMode == checker) {
                  double const mvExpect(mvExpects[rangeIdx][tpIdx]);
                  double const mvLoLimit(mvLoLimits[rangeIdx][tpIdx]);
                  double const mvHiLimit(mvHiLimits[rangeIdx][tpIdx]);

                  // Chk:
                  // S5. MI with SLMS and meas voltage with THCTL VM
                  // use THCTL measure voltage;
                  double thctlMeas;
                  g_pmu->measure(slot, 1, &thctlMeas);
                  if (TesterBusIf::isSimMode())
                    thctlMeas = mvExpect;

                  vMeasMap[chan] = thctlMeas;
                  iForceMap[chan] = -testPoint;

                  if (verbose & SUPPORT_INFO) {
                    logStatus = GenericDlog::DLog(
                      /* testID   */ thctlDlogId,
                      /* slot     */ slot,
                      /* chan     */ chan+1,
                      /* value    */ thctlMeas,
                      /* expected */ mvExpect,
                      /* loLim    */ mvLoLimit,
                      /* hiLim    */ mvHiLimit,
                      /* scaling  */ DCV::DLOG_SCALE_AUTO,
                      /* units    */ DCV::DLOG_UNIT_VOLT,
                      /* comment  */ thctlDlogMsg.str().c_str(),
                      /* numDigits*/ DCV::DlogDefaultPrecision,
                      /*          */ DCV::STDF_RATIO_LINEAR);
                    status &= logStatus;
                  }
                }

                // Chk/Cal/Vrf:
                // S5. MI with SLMS (avg=64, need to wait 20us between samples)
                FloatM utlVoidM(1);
                utlVoidM = UTL_VOID;
                FloatM slmsMeasM;
                if (verbose & AVG_DATA_SAMPLES) {
                  double slmsMeasSum(0.0);
                  for (int measIdx(0); measIdx < miAvgCount; ++measIdx) {
                    // wait 20 us between two measure samples
                    reg.setRegisterBus( regBus );
                    hwc.usDelay().wait(reg.getTag((int)(MI_MEAS_SAMPLE_DELAY)).get());

                    VI.MeasureIAverage(pinM, slmsMeasM, utlVoidM);

                    double iMeas(slmsMeasM[SITE_1]);
                    if (TesterBusIf::isSimMode())
                      iMeas = miExpect; 
                    slmsMeasSum += iMeas;

                    logStatus = GenericDlog::DLog(
                      /* testID   */ slmsDlogId,
                      /* slot     */ slot,
                      /* chan     */ chan+1,
                      /* value    */ slmsMeasM[SITE_1],
                      /* expected */ miExpect,
                      /* loLim    */ miLoLimit,
                      /* hiLim    */ miHiLimit,
                      /* scaling  */ DCV::DLOG_SCALE_AUTO,
                      /* units    */ DCV::DLOG_UNIT_AMP,
                      /* comment  */ slmsDbgDlogMsg.str().c_str(),
                      /* numDigits*/ DCV::DlogDefaultPrecision,
                      /*          */ DCV::STDF_RATIO_LINEAR);
                    status &= logStatus;
                  }
                  slmsAvgMeas = slmsMeasSum / miAvgCount;
                } else {
                  VI.MeasureIAverage(pinM, slmsMeasM, utlVoidM);
                  slmsAvgMeas = slmsMeasM[SITE_1];
                  if (TesterBusIf::isSimMode())
                    slmsAvgMeas = miExpect;
                }
              }

              logStatus = GenericDlog::DLog(
                /* testID   */ slmsDlogId,
                /* slot     */ slot,
                /* chan     */ chan+1,
                /* value    */ slmsAvgMeas,
                /* expected */ miExpect,
                /* loLim    */ miAvgLoLimit,
                /* hiLim    */ miAvgHiLimit,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DCV::DLOG_UNIT_AMP,
                /* comment  */ slmsDlogMsg.str().c_str(),
                /* numDigits*/ DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);
              status &= logStatus;
              if (dcvMode == calibrate) {
                int const dataIdx(baseIdx + perSlotPinIdx);
                pinInfoStatusData1D[rangeIdx][dataIdx].slot = slot;
                pinInfoStatusData1D[rangeIdx][dataIdx].chNum = chan;
                pinInfoStatusData1D[rangeIdx][dataIdx].expect1D.push_back(testPoint);
                pinInfoStatusData1D[rangeIdx][dataIdx].meas1D.push_back(slmsAvgMeas);
                pinInfoStatusData1D[rangeIdx][dataIdx].isPass &= logStatus;
              }
              if (dcvMode == calibrate && !isCalibrated)
                slmsAvgMeasMap[chan%4] = slmsAvgMeas;

              if (dcvMode == checker || dcvMode == verify || (dcvMode == calibrate && !isCalibrated)) {
                if (fabs(testPoint) < MIN_THCTL_FI) {
                  dcvUtil->connectSlmsRly(iPin, SLMS_HV, CONNECT);
                  if (!dcvUtil->connectMechaRly(iPin, CHSW_K_DC, CONNECT))
                    return false;
                  reg.setRegisterBus( regBus );
                  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

                  // per channel and segment
                  dcvUtil->connectPhotoRly(iPin,
                    CHSW_CAL      |
                    CALSW_SEG_CAL,
                    CONNECT);
                }

                // Chk/Cal/Vrf:
                // S7. change to ch2, open ch1 SLMS and close ch2 SLMS_LV (wait 1.75ms before step 7a).
                // S7a. open ch1 SLMS_LV and CAL, and close ch2 SLMS and CAL (wait 1.75ms before step 5).
                // Clean up:
                // S12. open photo relays except SLMS_LV (SLMS, CAL, SEG_CAL, CAL_HF) also in THCTL (K16 IHG_BHG)
                //      (wait 1.75ms before step 13).
                // S13. open K_DC, SLMS_LV, BHF, and BLF also in THCTL (K17 IHF_BFH) (wait 0.65ms before exiting).

                // per channel and segment
                dcvUtil->connectSlmsRly(iPin, SLMS_LV, DISCONNECT);
                dcvUtil->connectPhotoRly(iPin,
                  CHSW_CAL      |
                  CALSW_SEG_CAL |
                  CALBUS_BLF,
                  DISCONNECT);
                // per board
                dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrcMap[slot],
                  CALSW_CAL_HF,
                  DISCONNECT);
                reg.setRegisterBus( regBus );
                hwc.usDelay().wait(reg.getTag((int)(SLMS_DELAY * 1e6)).get());

                if (!dcvUtil->connectMechaRly(iPin,
                  CHSW_K_DC  |
                  CALBUS_BHF,
                  DISCONNECT))
                  return false;
                reg.setRegisterBus( regBus );
                hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

                VI.Disconnect(pinM);

                // Chk/Cal/Vrf:
                // S8. Repeat steps 4 to 7a for other 64 channels
              }
            } // for (utl_IPinMLIter pinItr
            // Chk/Cal/Vrf:
            // S9. change to ch1, open ch8 SLMS, and close ch1 SLMS_LV (wait 1.75ms before step 9a).
            // S9a. open ch8 SLMS_LV and CAL, and close ch1 SLMS and CAL (wait 1.75ms before step 5).
          } // for (int segIdx
          // Chk/Cal/Vrf:
          // S6. repeat steps 4 and 5 for other set points to 12.2mA
        } // for (int tpIdx

        if (dcvMode == checker) {
          int const calPathResDlogId(rangeIdx + 1);
          std::string rangeStr(rangeIdx == 0 ? ", pos range" : ", neg range");
          std::stringstream calPathResDlogMsg;
          calPathResDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", cal path resistance" << rangeStr;

          int tpIdx5p5mA(0);
          int tpIdx1mA(0);
          if (rangeIdx == 0) { // pos range
            tpIdx5p5mA = 1;
            tpIdx1mA = 0;
          } else { // neg range
            tpIdx5p5mA = 1;
            tpIdx1mA = 2;
          }

          for (utl_IPinMLIter pinItr = iPinsPerSlot.Begin(); !pinItr.End(); ++pinItr) {
            int const chan(pinItr->GetBoardChannel());
            double const iForce5p5mA(iForceMapMap[tpIdx5p5mA][chan]);
            double const iForce1mA(iForceMapMap[tpIdx1mA][chan]);
            double const vMeas5p5mA(vMeasMapMap[tpIdx5p5mA][chan]);
            double const vMeas1mA(vMeasMapMap[tpIdx1mA][chan]);
            // Calculate path resistance from 1mA and 5.5mA measurements
            // R = (V@5.5mA-V@-1mA)/(5.5mA-(-1mA)) = (V@5.5mA-V@-1mA)/6.5mA.
            double const calPathRes((vMeas5p5mA - vMeas1mA) / (iForce5p5mA - iForce1mA));

            logStatus = GenericDlog::DLog(
              /* testID   */ calPathResDlogId,
              /* slot     */ slot,
              /* chan     */ chan+1,
              /* value    */ calPathRes,
              /* expected */ calPathResExpect,
              /* loLim    */ calPathResLoLimit,
              /* hiLim    */ calPathResHiLimit,
              /* scaling  */ DCV::DLOG_SCALE_AUTO,
              /* units    */ DCV::DLOG_UNIT_OHM,
              /* comment  */ calPathResDlogMsg.str().c_str(),
              /* numDigits*/ DCV::DlogDefaultPrecision,
              /*          */ DCV::STDF_RATIO_LINEAR);
          }
        }
        // Chk/Cal/Vrf:
        // S11. repeat steps 3 to 8 for negative range set points
      } // for (int rangeIdx
      baseIdx += numPinsPerSlot;

      g_pmu->gate_off(slot, 1);
      g_pmu->open_relay_cal_bus(slot, 1);
    } // for (slotItr = slotPinGrpBySlotMap.begin
    g_pmu->init(thcSlotNum);
  } // for (cageItr = cagePinGrpBy1Map

  // save the cal value
  if (dcvMode == calibrate) {
    std::set<int> calDataSlots;
    for (int rangeIdx = 0; rangeIdx < AT1x::MAX_RANGES; ++rangeIdx) {
      int const offsetDlogId(10 + rangeIdx * 100);
      int const gainDlogId(offsetDlogId + 10);
      int const c2DlogId(gainDlogId + 10);
      int const c3DlogId(c2DlogId + 10);
      std::stringstream offsetDlogMsg;
      std::string const rangeStr(rangeIdx == 0 ? ", pos range" : ", neg range");
      offsetDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << rangeStr << ", MI Ical offset";
      std::stringstream gainDlogMsg;
      gainDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << rangeStr << ", MI Ical gain";
      std::stringstream c2DlogMsg;
      c2DlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << rangeStr << ", MI Ical 2nd order coeff (C2)";
      std::stringstream c3DlogMsg;
      c3DlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << rangeStr << ", MI Ical 3rd order coeff (C3)";

      std::vector<double> coeffs1D;
      //iterate through each pin stored in vector 
      for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D[rangeIdx].begin(); it != pinInfoStatusData1D[rangeIdx].end(); ++it) {
        if (!(*it).meas1D.empty() && (*it).isPass) { //if pin passed then calculate coefficients 
          Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument((*it).slot));
          AT1x::AT1xCalData &calData(AT1x::AT1xCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
          //calculate 3rd order polynomial calfactors
          if( !CalculatePolyCoef((*it).expect1D, (*it).meas1D, coeffs1D) )
            return false;

          double const offset(coeffs1D[0]);
          double const gain(coeffs1D[1]);
          double const c2(coeffs1D[2]); // 2nd order coefficient
          double const c3(coeffs1D[3]); // 3rd order coefficient

          bool accLogStatus(true);
          logStatus = GenericDlog::DLog(
            /* testID   */ offsetDlogId,
            /* slot     */ (*it).slot,
            /* chan     */ ((*it).chNum+1),
            /* value    */ offset,
            /* expected */ offsetExpect,
            /* loLim    */ offsetLoLimit,
            /* hiLim    */ offsetHiLimit,
            /* scaling  */ DCV::DLOG_SCALE_AUTO,
            /* units    */ DCV::DLOG_UNIT_VOLT,
            /* comment  */ offsetDlogMsg.str().c_str(),
            /* numDigits*/ DCV::DlogDefaultPrecision,
            /*          */ DCV::STDF_RATIO_LINEAR);
          accLogStatus &= logStatus;

          logStatus = GenericDlog::DLog(
            /* testID   */ gainDlogId,
            /* slot     */ (*it).slot,
            /* chan     */ ((*it).chNum+1),
            /* value    */ gain,
            /* expected */ gainExpect,
            /* loLim    */ gainLoLimit,
            /* hiLim    */ gainHiLimit,
            /* scaling  */ DCV::DLOG_SCALE_AUTO,
            /* units    */ DCV::DLOG_UNIT_NONE,
            /* comment  */ gainDlogMsg.str().c_str(),
            /* numDigits*/ DCV::DlogDefaultPrecision,
            /*          */ DCV::STDF_RATIO_LINEAR);
          accLogStatus &= logStatus;

          logStatus = GenericDlog::DLog(
            /* testID   */ c2DlogId,
            /* slot     */ (*it).slot,
            /* chan     */ ((*it).chNum+1),
            /* value    */ c2,
            /* expected */ c2Expect,
            /* loLim    */ c2LoLimit,
            /* hiLim    */ c2HiLimit,
            /* scaling  */ DCV::DLOG_SCALE_AUTO,
            /* units    */ DCV::DLOG_UNIT_NONE,
            /* comment  */ c2DlogMsg.str().c_str(),
            /* numDigits*/ DCV::DlogDefaultPrecision,
            /*          */ DCV::STDF_RATIO_LINEAR);
          accLogStatus &= logStatus;

          logStatus = GenericDlog::DLog(
            /* testID   */ c3DlogId,
            /* slot     */ (*it).slot,
            /* chan     */ ((*it).chNum+1),
            /* value    */ c3,
            /* expected */ c3Expect,
            /* loLim    */ c3LoLimit,
            /* hiLim    */ c3HiLimit,
            /* scaling  */ DCV::DLOG_SCALE_AUTO,
            /* units    */ DCV::DLOG_UNIT_NONE,
            /* comment  */ c3DlogMsg.str().c_str(),
            /* numDigits*/ DCV::DlogDefaultPrecision,
            /*          */ DCV::STDF_RATIO_LINEAR);
          accLogStatus &= logStatus;
          status &= accLogStatus;

          if (accLogStatus) {
            Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
            calData.ppmu.mi.accessElement()[rangeIdx][(*it).chNum].setDArray(coeffs);
            calDataSlots.insert((*it).slot);

#if 0
            Cosmos::ConstArrayOfDouble const &miCoeff(calData.ppmu.mi.getElement()[rangeIdx][(*it).chNum].getDArray());
            std::cout << "MI Cal: rng=" << rangeIdx << ", chan=" << (*it).chNum << ", miOffset=" << miCoeff[Core::InstrCal::COEFF_C0] << ", miGain=" << miCoeff[Core::InstrCal::COEFF_C1] << ", miC2=" << miCoeff[Core::InstrCal::COEFF_C2] << ", miC3=" << miCoeff[Core::InstrCal::COEFF_C3] << std::endl;
#endif
          }
        }
      }
    }
    // write new real cal to hardware
    for (std::set<int>::iterator slotItr(calDataSlots.begin()); slotItr != calDataSlots.end(); ++slotItr) {
      Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(*slotItr));
      AT1x::AT1xCalData &calData(AT1x::AT1xCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
      LTXC::Core::Resource myRsrcsToTest(calData.ppmu.mi.getManagedRsrcs()); 
      LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
      calData.ppmu.mi.writeDataToHw(hwc);
    }
  }

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().disableLog();

  return status;
}

/* *************************************************************************
     Implementation of class member functions
 *****************************************************************************
******************************************************************************
Execute method for the SLMS MI for Checker/Calibration/Verify:
Chk:
Use THCTL FI to check SLMS MI functionality and THCTL VM to check SLMS FV under load.
0. Connect ch1 K_DC, ch1 SLMS_LV, BHF, and BLF (wait 0.65ms before step 1)
1. Connect ch1 SLMS to cal node no attenuator (SLMS, CAL, SEG_CAL, CAL_HF), THCTL FI
   (K16 IHG_BHG, K17 IHF_BFH), and THCTL VM (K47 MLF_BLF, K5 MHF_BHF) (wait 1.75ms 
   before step 5).  64-ch SLMS needs 1.75ms; all other switches are 0.65ms.
2. Set SLMS FV=10mV for positive range (wait 6ms before step 5)
3. Set SLMS FV=0V (wait 0.16ms before step 5)
4. Set THCTL FI to (-1mA), negative of set point (wait 0.65ms before step 5)
5. MI with SLMS and meas voltage with THCTL VM
6. repeat steps 4 and 5 for 5.5mA and 12mA
6a. Calculate path resistance from 1mA and 5mA measurements
    R = (V@5.5mA-V@-1mA)/(5.5mA-(-1mA)) = (V@5.5mA-V@-1mA)/6.5mA.
7. change to ch2, open ch1 SLMS and ch1 CAL, and close ch2 SLMS_LV (wait 1.75ms before step 7a)
7a. open ch1 SLMS_LV, and close ch2 SLMS and ch2 CAL (wait 1.75ms before step 8)
8. Repeat steps 4 to 6 for 7 other channels
9. change to ch1, open ch8 SLMS and ch8 CAL, and close ch1 SLMS_LV (wait 1.75ms before step 9a)
9a. open ch8 SLMS_LV, and close ch1 SLMS and ch1 CAL (wait 1.75ms before step 10)
10. Set SLMS FV=-10mV for negative range (wait 6ms before step 5)
11. repeat steps 3 to 8 for negative range -12mA, -5.5mA, and 1mA
Clean up:
12. open photo relays except SLMS_LV (SLMS, CAL, SEG_CAL, CAL_HF) also in THCTL (K16 IHG_BHG,
    K47 MLF_BLF, K5 MHF_BHF) (wait 1.75ms before step 13).
13. open K_DC, SLMS_LV, BHF, and BLF; also in THCTL (K17 IHF_BFH) (mechanical relays
    and SLMS_LV) (wait 0.65ms before exiting).
------------------------------------------------------------------------------
Cal:
Use THCTL FI to cal SLMS MI. Since only the 1st channel for each buffer amp is measured,
if ch1 fail, channels 5, 9, and 13 will also fail.
0. Connect ch1 K_DC, ch1 SLMS_LV, BHF, and BLF (wait 0.65ms before step 1)
1. Connect ch1 SLMS to cal node no attenuator (ch1 SLMS, ch1 CAL, all SEG_CAL, CAL_HF)
   and THCTL FI (K16 IHG_BHG, K17 IHF_BFH) (wait 1.75ms before step 5).
2. Set cal'ed SLMS FV=10mV for positive range (wait 6ms before step 5).
3. Set cal'ed SLMS FV=0V (wait 0.16ms before step 5).
4. Set THCTL FI to (-1mA), negative of set point (wait 0.65ms before step 5).
5. MI with SLMS (avg=64, need to wait 20us between samples)
6. repeat steps 4 and 5 for other set points to 12.2mA
7. extract 3rd order polynomial coefficients and write to BD_ICAL
8. change to ch2, open ch1 SLMS and close ch2 SLMS_LV (wait 1.75ms before step 8a).
8a. open ch1 SLMS_LV and CAL, and close ch2 SLMS and CAL (wait 1.75ms before step 5).
9. Repeat steps 4 to 8a for channels 2, 3, 4, 16, 17, 18, 19, 32, 33, 34, 35, 48, 49, 50,
   and 51 (1st channel in each SLMS buffer group).
10. change to ch1, open ch8 SLMS, and close ch1 SLMS_LV (wait 1.75ms before step 10a).
10a. open ch8 SLMS_LV and CAL, and close ch1 SLMS and CAL (wait 1.75ms before step 5).
11. Set SLMS FV=-10mV for negative range (wait 6ms before step 5).
12. repeat steps 3 to 9 for negative range set points
Clean up:
14. open photo relays except SLMS_LV (SLMS, CAL, SEG_CAL, CAL_HF) also in THCTL (K16 IHG_BHG)
   (wait 1.75ms before step 15).
15. open K_DC, SLMS_LV, BHF, and BLF also in THCTL (K17 IHF_BFH) (wait 0.65ms before exiting).
------------------------------------------------------------------------------
Vrf:
Use THCTL FI to verify SLMS MI. Since only the 1st channel for each buffer amp is measured,
if ch1 fail, channels 5, 9, and 13 will also fail.
0. Connect ch1 K_DC, ch1 SLMS_LV, BHF, and BLF (wait 0.65ms before step 1)
1. Connect ch1 SLMS to cal node no attenuator (SLMS, CAL, SEG_CAL, CAL_HF) and THCTL FI
   (K16 IHG_BHG, K17 IHF_BFH) (wait 1.75ms before step 5).
2. Set SLMS FV=10mV for positive range (wait 6ms before step 5).
3. Set SLMS FV=0V (wait 0.16ms before step 5).
4. Set THCTL FI to (0mA), negative of set point (wait 0.65ms before step 5). For set
   points < 20nA in magnitude, open switches instead (SLMS, SLMS_LV, CAL, SEG_CAL).
   This should give us a more accurate 0 current than the THCTL.
5. MI with SLMS (avg=64, need to wait 20us between samples)
6. repeat steps 4 and 5 for other set points to 12.2mA
7. change to ch2, open ch1 SLMS and close ch2 SLMS_LV (wait 1.75ms before step 7a).
7a. open ch1 SLMS_LV and CAL, and close ch2 SLMS and CAL (wait 1.75ms before step 5).
8. Repeat steps 4 to 7a for other 64 channels
9. change to ch1, open ch8 SLMS, and close ch1 SLMS_LV (wait 1.75ms before step 9a).
9a. open ch8 SLMS_LV and CAL, and close ch1 SLMS and CAL (wait 1.75ms before step 5).
10. Set SLMS FV=-10mV for negative range (wait 6ms before step 5).
11. repeat steps 3 to 8 for negative range set points
Clean up:
12. open photo relays except SLMS_LV (SLMS, CAL, SEG_CAL, CAL_HF) also in THCTL (K16 IHG_BHG)
    (wait 1.75ms before step 13).
13. open K_DC, SLMS_LV, BHF, and BLF also in THCTL (K17 IHF_BFH) (wait 0.65ms before exiting).

LTXC::DCVAPI::DiagStatus AT1x_MeasureCurrent::Execute(const utl_IPinML& iPins)
returns DiagStatus
input : full pin list
*******************************************************************************/
LTXC::DCVAPI::DiagStatus AT1x_MeasureCurrent::Execute(const utl_IPinML& iPins)
{
  int dcvModeInt(0);
  DiagSupportLib::GetTaskParameter("DcvMode", dcvModeInt, 0 /*default*/);
  DcvMode dcvMode((DcvMode)dcvModeInt);
  switch (dcvMode) {
  case checker:
    GenericDlog::useRegistry(AT1x_ck_Registry);
    break;
  case calibrate:
  case verify:
    GenericDlog::useRegistry(AT1x_cal_vrf_Registry);
    break;
  }

  const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
  for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr) {
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    int slotNum(slotItr.getSlotId());
    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotNum));
    AT1x::AT1xCalData &calData(AT1x::AT1xCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));

    switch (dcvMode) {
    case calibrate: {
      // use real cal for FV
      calData.useDefaults -= AT1x::AT1xCalData::AT1x_FV;
      LTXC::Core::Resource myRsrcsToTest(calData.ppmu.fv.getManagedRsrcs()); 
      LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
      calData.ppmu.fv.writeDataToHw(hwc);

      // use default cal for MI
      calData.useDefaults += AT1x::AT1xCalData::AT1x_MI;
      LTXC::Core::Resource myRsrcsToTest1(calData.ppmu.mi.getManagedRsrcs()); 
      LTXC::Core::HWContext::ResourcePusher pushit1(hwc, myRsrcsToTest1);
      calData.ppmu.mi.writeDefaultsToHw(hwc);
      break;
    }
    default:
      break;
    }
  }  // for SlotItr

  GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  runtest(iPins, dcvMode);   // pass the full pin list
	
  // Return status does not really matter:  the DCV datalogger controls the
  // status displayed in the diag summary, and stored in the PDB.
  return DCVAPI::DIAGSTATUS_PASS;
}

void AT1x_MeasureCurrent::TaskCleanup(const utl_IPinML& iPins)
{
  AT1xDcvUtil::getInstance()->disconnectAll(iPins);
}
