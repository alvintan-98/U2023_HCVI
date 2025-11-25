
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
// Module: AT1x_ForceVoltage.cpp
//
// Purpose: 
//
// History:
//          10/28/2016 Anthony Thongkham  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////
#include <math.h>
#include "support_lib/at1x_config_support/cal_data/AT1xCalData.h"
#include "libdiags/polyFitCal/polyFitCal.h"
#include "manager/ThreadInfo.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "AT1x_ForceVoltage.h"
#include "check/AT1x_Check_TestID_Registry.h"
#include "common/AT1x_Cal_Vrf_TestID_Registry.h"    // for AT1x_Cal_Vrf Registry
#include "testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/InstrumentTable.h" // for InstrumentTable
#include "testerbus/resource/SlotRsrcIter.h"        // for SlotRsrcIter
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

AT1x_ForceVoltage::AT1x_ForceVoltage()
{
  AT1xDcvUtil::getInstance()->getPerBoardFirstSegRsrcMap(perBoardFirstSegRsrcMap);
}

bool AT1x_ForceVoltage::runtest(const utl_IPinML& iPins, DcvMode dcvMode)
{
  bool status(true);
  bool logStatus(true);

  PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
  AT1xDcvUtil *dcvUtil(AT1xDcvUtil::getInstance());

  utl_IPinMLIter pinItr;
  // get per DAC PinML 
  PinGroupFilter filtPerDac(iPins, PHX_AT1x::MAX_RESOURCES_PER_SEGMENT); // use pin filter to get one pin per DAC (or segment) for testing.
  utl_IPinML pinsPerDacOfAllSlots(filtPerDac.PinMLGroup());
  std::map <int, std::vector<PinInfoStatusData>> pinInfoStatusData1D;// holds all pin data
  pinInfoStatusData1D[AT1x::RANGE_POS].assign(pinsPerDacOfAllSlots.GetNumPins(), PinInfoStatusData());
  pinInfoStatusData1D[AT1x::RANGE_NEG].assign(pinsPerDacOfAllSlots.GetNumPins(), PinInfoStatusData());
  std::map<int, std::vector<double>> testPoints;
  std::map<int, std::vector<double>> attenExpects;
  std::map<int, std::vector<double>> attenLoLimits;
  std::map<int, std::vector<double>> attenHiLimits;
  std::map<int, std::vector<double>> noAttenExpects;
  std::map<int, std::vector<double>> noAttenLoLimits;
  std::map<int, std::vector<double>> noAttenHiLimits;

  int verbose(0);
  int thctlAvgCount(1);
  int numTestPoints(11);
  double attenBaseLimit(0.0);
  double attenPctLimit(0.0);
  double noAttenBaseLimit(0.0);
  double noAttenPctLimit(0.0);

  DiagSupportLib::GetCharParameter("Verbose", verbose);
  DiagSupportLib::GetCharParameter("ThctlAvgCount", thctlAvgCount);
  DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);
  DiagSupportLib::GetCharParameter("AttenBaseLimit", attenBaseLimit);
  DiagSupportLib::GetCharParameter("AttenPctLimit",  attenPctLimit);
  DiagSupportLib::GetCharParameter("NoAttenBaseLimit", noAttenBaseLimit);
  DiagSupportLib::GetCharParameter("NoAttenPctLimit",  noAttenPctLimit);
  if (dcvMode == checker) {
    double posTpLow;
    double posTpMid;
    double posTpHigh;
    double negTpLow;
    double negTpMid;
    double negTpHigh;
    DiagSupportLib::GetCharParameter("PosTpLow",  posTpLow);
    testPoints[AT1x::RANGE_POS].push_back(posTpLow);
    DiagSupportLib::GetCharParameter("PosTpMid",  posTpMid);
    testPoints[AT1x::RANGE_POS].push_back(posTpMid);
    DiagSupportLib::GetCharParameter("PosTpHigh", posTpHigh);
    testPoints[AT1x::RANGE_POS].push_back(posTpHigh);
    DiagSupportLib::GetCharParameter("NegTpLow",  negTpLow);
    testPoints[AT1x::RANGE_NEG].push_back(negTpLow);
    DiagSupportLib::GetCharParameter("NegTpMid",  negTpMid);
    testPoints[AT1x::RANGE_NEG].push_back(negTpMid);
    DiagSupportLib::GetCharParameter("NegTpHigh", negTpHigh);
    testPoints[AT1x::RANGE_NEG].push_back(negTpHigh);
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
    double const attenPosExpect(posTp/ATTENUATED_DIVIDER);
    double const attenNegExpect(negTp/ATTENUATED_DIVIDER);
    double const noAttenPosExpect(posTp);
    double const noAttenNegExpect(negTp);
    double const attenPosLimit(attenBaseLimit + fabs(posTp) * attenPctLimit);
    double const attenNegLimit(attenBaseLimit + fabs(negTp) * attenPctLimit);
    double const noAttenPosLimit(noAttenBaseLimit + fabs(noAttenPosExpect) * noAttenPctLimit);
    double const noAttenNegLimit(noAttenBaseLimit + fabs(noAttenNegExpect) * noAttenPctLimit);

    attenExpects[AT1x::RANGE_POS].push_back(attenPosExpect);
    attenExpects[AT1x::RANGE_NEG].push_back(attenNegExpect);
    noAttenExpects[AT1x::RANGE_POS].push_back(noAttenPosExpect);
    noAttenExpects[AT1x::RANGE_NEG].push_back(noAttenNegExpect);

    attenLoLimits[AT1x::RANGE_POS].push_back(attenPosExpect - attenPosLimit);
    attenLoLimits[AT1x::RANGE_NEG].push_back(attenNegExpect - attenNegLimit);
    noAttenLoLimits[AT1x::RANGE_POS].push_back(noAttenPosExpect - noAttenPosLimit);
    noAttenLoLimits[AT1x::RANGE_NEG].push_back(noAttenNegExpect - noAttenNegLimit);

    attenHiLimits[AT1x::RANGE_POS].push_back(attenPosExpect + attenPosLimit);
    attenHiLimits[AT1x::RANGE_NEG].push_back(attenNegExpect + attenNegLimit);
    noAttenHiLimits[AT1x::RANGE_POS].push_back(noAttenPosExpect + noAttenPosLimit);
    noAttenHiLimits[AT1x::RANGE_NEG].push_back(noAttenNegExpect + noAttenNegLimit);
  }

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

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().enableLog();

  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  dcvUtil->disconnectAll(iPins);

  // iterate per cage. S2S aligns the slots within a cage to each others.
  PinGroupFilter filtGrpBy1(iPins, 1 );
  CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
  
  CageIPinMLMap::iterator cageItr;
  int slotIdx(0);
  for (cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {
    int const cageNum((*cageItr).first);
    const utl_IPinML ThisCagePinML =((*cageItr).second); // this contains all the pins for this cage

    // get per slot PinML 
    PinGroupFilter filtPinsPerSlot(ThisCagePinML, 1); // use pin filter to get all pins per slot for testing.

    SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());
    SlotIPinMLMap::iterator slotItr;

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

      g_pmu->gate_off(slot, 1);
      g_pmu->close_relay_cal_bus(slot, 1);
      g_pmu->gate_on(slot, 1);
      g_pmu->set_measure_mode_voltage(slot, 1, 10.0);

      for (int rangeIdx = 0; rangeIdx < AT1x::MAX_RANGES; ++rangeIdx) {
        std::string const rangeStr(rangeIdx == 0 ? ", pos range" : ", neg range");
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        AT1x::AT1xCalData &calData(AT1x::AT1xCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));

        // Chk/Cal/Vrf:
        // S2. Set SLMS FV=10mV for positive range (wait 6ms before step 4).
        //     force a small positive or negative value to set the range polarity before forcing 0V
        // S12. Set SLMS FV=-10mV for negative range (wait 6ms before step 4).
        VI.ForceV(pinsPerSlot, 0.0);
        reg.setRegisterBus( regBus );
        hwc.usDelay().wait(reg.getTag((int)(SLMS_FV_RANGE_DELAY * 1e6)).get());

        VI.SetRailsV(pinsPerSlot, UTL_VOID, UTL_VOID, rangeIdx == 0 ? VI_RAILS_POSITIVE : VI_RAILS_NEGATIVE);
#if 0
        hwc.usDelay().wait(); // status poller BDMS_BUSY
        Core::HwStatus::ItemPtr isBusy(reg.getStatusItem("BDMS_BUSY"));
        if (isBusy->isSet()) {
          std::cout << "BDMS_BUSY" << std::endl;
        }
#endif
        reg.setRegisterBus( regBus );
        hwc.usDelay().wait(reg.getTag((int)(SLMS_FV_RANGE_DELAY * 1e6)).get());

        for (int tpIdx = 0; tpIdx < numTestPoints; ++tpIdx) {
          double const testPoint(testPoints[rangeIdx][tpIdx]);
          double const attenExpect(attenExpects[rangeIdx][tpIdx]);
          double const attenLoLimit(attenLoLimits[rangeIdx][tpIdx]);
          double const attenHiLimit(attenHiLimits[rangeIdx][tpIdx]);
          double const noAttenExpect(noAttenExpects[rangeIdx][tpIdx]);
          double const noAttenLoLimit(noAttenLoLimits[rangeIdx][tpIdx]);
          double const noAttenHiLimit(noAttenHiLimits[rangeIdx][tpIdx]);
          int const noAttenDlogId((tpIdx+1) + rangeIdx * 1000 + 200  );
          int const attenDlogId(  (tpIdx+1) + rangeIdx * 1000 + 400);
          int const calcDlogId(   (tpIdx+1) + rangeIdx * 1000 + 600);
          int const avgDlogId(    (tpIdx+1) + rangeIdx * 1000 + 800);

          bool const isNoAtten(fabs(testPoint) <= NO_ATTEN_FV_MAX);

          Cosmos::ConstArrayOfDouble const &centralCalCoeff(
            dcvMode == checker ?
            (
              isNoAtten ?
              calData.centralCal.noAttenuator.getDefault()
              :
              calData.centralCal.attenuator.getDefault()
            )
            :
            (
              isNoAtten ?
              calData.centralCal.noAttenuator.getElement()[0].getDArray() // one value per board
              :
              calData.centralCal.attenuator.getElement()[rangeIdx].getDArray()
            ));

          char tpStr[80];
          sprintf(tpStr, "%g V", testPoint);
          std::stringstream attenDlogMsg;
          attenDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << rangeStr << ", raw atten " << (tpStr);
          std::stringstream attenDbgDlogMsg;
          attenDbgDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << rangeStr << ", raw atten dbg " << (tpStr);
          std::stringstream noAttenDlogMsg;
          noAttenDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << rangeStr << ", raw no atten " << (tpStr);
          std::stringstream noAttenDbgDlogMsg;
          noAttenDbgDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << rangeStr << ", raw no atten dbg " << (tpStr);
          std::stringstream calcDlogMsg;
          calcDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << rangeStr << " " << (tpStr);
          std::stringstream avgDlogMsg;
          avgDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << rangeStr << ", 64ch avg, " << (tpStr);

          // Chk/Cal/Vrf:
          // S3. Set SLMS FV=0V (wait 0.16ms before step 4).
          // S5. Repeat steps 3 to 4 for the other no-attenuator set points (<8.5V).  None for 64-ch board.
          // S7. Repeat steps 3 to 5 for w/attenuator set points (>=8.5V).
          VI.ForceV(pinsPerSlot, testPoint);
          hwc.usDelay().wait(); // status poller SLMS_BUSY
          viDelayManager->WaitForSystem(); // wait for settling delay queued by the idrivers

          double measSumPerSlot(0.0);
          int numOfChanPerSlot(0);
          for (utl_IPinMLIter pinItr = iPinsPerSlot.Begin(); !pinItr.End(); ++pinItr) {
            int const chan(pinItr->GetBoardChannel());
            PinM pinM(UTL_GetPinMFromPgid((*pinItr).GetPgid()));
            utl_IPinML iPin = UTL_GetInternalPinML(pinM);

            // Chk/Cal/Vry:
            // S0. Connect ch1 K_DC, ch1 SLMS_LV, BHF, and BLF (wait 0.65ms before step 1)
            // S1. Connect ch1 SLMS to cal node w/o attenuator (ch1 SLMS, ch1 CAL, all SEG_CAL, CAL_HF)
            //     and THCTL VM (K47 MLF_BLF, K5 MHF_BHF) (wait 1.75ms before step 4).

            dcvUtil->connectSlmsRly(iPin, SLMS_HV, CONNECT);
            if (!dcvUtil->connectMechaRly(iPin,
              CHSW_K_DC    |
              CALBUS_BHF,
              CONNECT))
              return false;
            reg.setRegisterBus( regBus );
            hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

            // per channel and segment
            dcvUtil->connectPhotoRly(iPin,
              CHSW_CAL      |
              CALSW_SEG_CAL |
              CALBUS_BLF,
              CONNECT);

            if (isNoAtten) {
              // Connect the slot to system cal bus and no attenuator
              // per board
              dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrcMap[slot],
                CALSW_CAL_HF,
                CONNECT);
            } else {
              // Connect the slot to system cal bus and switch in attenuator
              // per board
              dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrcMap[slot],
                CALSW_CAL_ATTEN_HS  |
                CALSW_ATTEN_HF      |
                CALSW_CAL_ATTEN_ENA,
                CONNECT);
            }
            reg.setRegisterBus( regBus );
            hwc.usDelay().wait(reg.getTag((int)(SLMS_DELAY * 1e6)).get());

            if (verbose & SWITCH_STATE_INFO) {
              std::stringstream msg;
              msg << "ForceVoltage: before measure"
                << (isNoAtten ? " with no atten" : " with atten")
                << (rangeIdx == 0 ? " and pos range" : " and neg range");
              dcvUtil->displayAllRly(iPin, msg.str());
            }

            // Chk/Cal/Vrf:
            // S4. Measure not-attenuated voltage with THCTL VM.
            // use THCTL measure voltage;
            double thctlMeasSum(0.0);
            for (int idx(0); idx < thctlAvgCount; ++idx) {
              double vMeas(0.0);
              g_pmu->measure(slot, 1, &vMeas);
              if (TesterBusIf::isSimMode())
                vMeas = isNoAtten ? noAttenExpect  : attenExpect; 
              thctlMeasSum += vMeas;
              if (verbose & AVG_DATA_SAMPLES) {
                logStatus = GenericDlog::DLog(
                  /* testID   */ isNoAtten ? noAttenDlogId : attenDlogId,
                  /* slot     */ slot,
                  /* chan     */ chan+1,
                  /* value    */ vMeas,
                  /* expected */ isNoAtten ? noAttenExpect  : attenExpect,
                  /* loLim    */ isNoAtten ? noAttenLoLimit : attenLoLimit,
                  /* hiLim    */ isNoAtten ? noAttenHiLimit : attenHiLimit,
                  /* scaling  */ DCV::DLOG_SCALE_AUTO,
                  /* units    */ DCV::DLOG_UNIT_VOLT,
                  /* comment  */ isNoAtten ? noAttenDbgDlogMsg.str().c_str() : attenDbgDlogMsg.str().c_str(),
                  /* numDigits*/ DCV::DlogDefaultPrecision,
                  /*          */ DCV::STDF_RATIO_LINEAR);
              }
            }
            double thctlMeas(thctlMeasSum / thctlAvgCount);

            if (verbose & SUPPORT_INFO) {
              logStatus = GenericDlog::DLog(
                /* testID   */ isNoAtten ? noAttenDlogId : attenDlogId,
                /* slot     */ slot,
                /* chan     */ chan+1,
                /* value    */ thctlMeas,
                /* expected */ isNoAtten ? noAttenExpect  : attenExpect,
                /* loLim    */ isNoAtten ? noAttenLoLimit : attenLoLimit,
                /* hiLim    */ isNoAtten ? noAttenHiLimit : attenHiLimit,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DCV::DLOG_UNIT_VOLT,
                /* comment  */ isNoAtten ? noAttenDlogMsg.str().c_str() : attenDlogMsg.str().c_str(),
                /* numDigits*/ DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);
              status &= logStatus;
            }

            thctlMeas = thctlMeas * centralCalCoeff[Core::InstrCal::COEFF_C1] + centralCalCoeff[Core::InstrCal::COEFF_C0];

            logStatus = GenericDlog::DLog(
              /* testID   */ calcDlogId,
              /* slot     */ slot,
              /* chan     */ chan+1,
              /* value    */ thctlMeas,
              /* expected */ noAttenExpect,
              /* loLim    */ noAttenLoLimit,
              /* hiLim    */ noAttenHiLimit,
              /* scaling  */ DCV::DLOG_SCALE_AUTO,
              /* units    */ DCV::DLOG_UNIT_VOLT,
              /* comment  */ calcDlogMsg.str().c_str(),
              /* numDigits*/ DCV::DlogDefaultPrecision,
              /*          */ DCV::STDF_RATIO_LINEAR);
            status &= logStatus;

            // measure sum for all pins per slot 
            measSumPerSlot += thctlMeas;
            ++numOfChanPerSlot;

            // Chk/Cal/Vrf:
            // S8. change to ch2, disconnect ch1 SLMS and connect ch2 SLMS_LV (wait 1.75ms before step 8a).
            // S8a. also disconnect attenuator (ch1 SLMS_LV, ch1 CAL, CAL_ATTEN_ENA, ATTEN_HF off)
            //     (ch2 SLMS, ch2 CAL, CAL_HF on) (wait 1.75ms before step 9).
            // S11. change to ch1, disconnect ch8 SLMS and connect ch1 SLMS_LV (wait 1.75ms before step 11a).
            // S11a. also disconnect attenuator (ch8 SLMS_LV, ch8 CAL, CAL_ATTEN_ENA, ATTEN_HF off)
            //      (ch1 SLMS, ch1 CAL, CAL_HF on) (wait 1.75ms before step 4).
            // Clean up:
            // S14. open photo relays except SLMS_LV (SLMS, CAL, SEG_CAL, CAL_HF, CAL_ATTEN_ENA, ATTEN_HF)
            //      also in THCTL (K47 MLF_BLF, K5 MHF_BHF) (wait 1.75ms before step 15).
            // S15. open K_DC, SLMS_LV, BHF, and BLF (wait 0.65ms before exiting).

            dcvUtil->connectSlmsRly(iPin, SLMS_LV, DISCONNECT);
            // per channel and segment
            dcvUtil->connectPhotoRly(iPin,
              CHSW_CAL      |
              CALSW_SEG_CAL |
              CALBUS_BLF,
              DISCONNECT);
            if (isNoAtten) {
              // per board
              dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrcMap[slot],
                CALSW_CAL_HF,
                DISCONNECT);
            } else {
              // per board
              dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrcMap[slot],
                CALSW_CAL_ATTEN_HS  |
                CALSW_ATTEN_HF      |
                CALSW_CAL_ATTEN_ENA,
                DISCONNECT);
            }
            reg.setRegisterBus( regBus );
            hwc.usDelay().wait(reg.getTag((int)(SLMS_DELAY * 1e6)).get());

            if (!dcvUtil->connectMechaRly(iPin,
              CHSW_K_DC    |
              CALBUS_BHF,
              DISCONNECT))
              return false;
            reg.setRegisterBus( regBus );
            hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

            // Chk/Cal/Vrf:
            // S9. repeat steps 3 to 8a for ch2 to ch8

          } // for (utl_IPinMLIter pinItr

          // Cal:
          // S10. average data for all channels, extract 3rd order polynomial coefficients, and write to BD_DCAL.
          //      Even though we have per channel cal data, there is only one DAC and only one correction can be applied.
          if (dcvMode == calibrate) {
            double const measAvgPerSlot(measSumPerSlot / numOfChanPerSlot);
            int const firstChan(iPinsPerSlot.Begin()->GetBoardChannel());
            logStatus = GenericDlog::DLog(
              /* testID   */ avgDlogId,
              /* slot     */ slot,
              /* chan     */ firstChan+1,
              /* value    */ measAvgPerSlot,
              /* expected */ noAttenExpect,
              /* loLim    */ noAttenLoLimit,
              /* hiLim    */ noAttenHiLimit,
              /* scaling  */ DCV::DLOG_SCALE_AUTO,
              /* units    */ DCV::DLOG_UNIT_VOLT,
              /* comment  */ avgDlogMsg.str().c_str(),
              /* numDigits*/ DCV::DlogDefaultPrecision,
              /*          */ DCV::STDF_RATIO_LINEAR);
            status &= logStatus;

#if 0
            std::cout << "slot=" << slot
              << ", chan=" << (firstChan+1)
              << ", allSegs=" << pinsPerDacOfAllSlots.GetNumPins()
              << ", slotIdx=" << slotIdx
              << ", measAvg=" << measAvgPerSlot
              << std::endl;
#endif
            pinInfoStatusData1D[rangeIdx][slotIdx].slot = slot;
            pinInfoStatusData1D[rangeIdx][slotIdx].chNum = firstChan;
            pinInfoStatusData1D[rangeIdx][slotIdx].expect1D.push_back(noAttenExpect);
            pinInfoStatusData1D[rangeIdx][slotIdx].meas1D.push_back(measAvgPerSlot);
            pinInfoStatusData1D[rangeIdx][slotIdx].isPass &= logStatus;
          }

          VI.ForceV(pinsPerSlot, 0.0);

          // Chk/Cal/Vrf:
          // S13. repeat steps 3 to 10 for negative range set points 0V to -99V

        } // for (int tpIdx
      } // for (int rangeIdx
      g_pmu->gate_off(slot, 1);
      g_pmu->open_relay_cal_bus(slot, 1);
    } // for (slotItr = slotPinGrpBySlotMap.begin
    g_pmu->init(thcSlotNum);
  } // for (cageItr = cagePinGrpBy1Map

  // save the cal value
  if (dcvMode == calibrate) {
    std::set<int> calDataSlots;
    for (int rangeIdx = 0; rangeIdx < AT1x::MAX_RANGES; ++rangeIdx) {
      std::vector<double> coeffs1D;
      //iterate through each pin stored in vector 
      for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D[rangeIdx].begin(); it != pinInfoStatusData1D[rangeIdx].end(); ++it) {
        if (!(*it).meas1D.empty() && (*it).isPass) { //if pin passed then calculate coefficients 
          Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument((*it).slot));
          AT1x::AT1xCalData &calData(AT1x::AT1xCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
          //calculate 3rd order polynomial calfactors
          if( !CalculatePolyCoef((*it).expect1D, (*it).meas1D, coeffs1D) )
            return false;
          if (TesterBusIf::isSimMode()) {
            if (rangeIdx == 0) {
              coeffs1D[0] = 0.0012;
              coeffs1D[1] = 1.0159;
              coeffs1D[2] = 1.8e-15;
              coeffs1D[3] = 5.6e-16;
            } else {
              coeffs1D[0] = -0.0015;
              coeffs1D[1] = 0.9981;
              coeffs1D[2] = -1.5e-15;
              coeffs1D[3] = -6.3e-16;
            }
          }
#if 0
          std::cout << "rng=" << rangeIdx
            << ", chan=" << (*it).chNum
            << ", offset=" << coeffs1D[0]
            << ", gain=" << coeffs1D[1]
            << ", C2=" << coeffs1D[2]
            << ", C3=" << coeffs1D[3]
            << std::endl;
#endif

          int const offsetDlogId(10 + rangeIdx * 100);
          int const gainDlogId(offsetDlogId + 10);
          int const c2DlogId(gainDlogId + 10);
          int const c3DlogId(c2DlogId + 10);

          std::stringstream offsetDlogMsg;
          offsetDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << (rangeIdx == 0 ? ", pos range" : ", neg range") << ", FV Dcal offset";
          std::stringstream gainDlogMsg;
          gainDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << (rangeIdx == 0 ? ", pos range" : ", neg range") << ", FV Dcal gain";
          std::stringstream c2DlogMsg;
          c2DlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << (rangeIdx == 0 ? ", pos range" : ", neg range") << ", FV Dcal 2nd order coeff (C2)";
          std::stringstream c3DlogMsg;
          c3DlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << (rangeIdx == 0 ? ", pos range" : ", neg range") << ", FV Dcal 3rd order coeff (C3)";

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
            for (int segIdx = 0; segIdx < PHX_AT1x::NUM_SEGMENTS; ++segIdx) {
              Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
              calData.ppmu.fv.accessElement()[rangeIdx][segIdx].setDArray(coeffs);

#if 0
              Cosmos::ConstArrayOfDouble const &fvCoeff(calData.ppmu.fv.getElement()[rangeIdx][segIdx].getDArray());
              std::cout << "FV Cal: rng=" << rangeIdx
                << ", segIdx=" << segIdx
                << ", fvOffset=" << fvCoeff[Core::InstrCal::COEFF_C0]
                << ", fvGain=" << fvCoeff[Core::InstrCal::COEFF_C1]
                << ", fvC2=" << fvCoeff[Core::InstrCal::COEFF_C2]
                << ", fvC3=" << fvCoeff[Core::InstrCal::COEFF_C3]
                << std::endl;
#endif
            }
            calDataSlots.insert((*it).slot);
          }
        }
      }
    }
    // write new real cal to hardware
    for (std::set<int>::iterator slotItr(calDataSlots.begin()); slotItr != calDataSlots.end(); ++slotItr) {
      Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(*slotItr));
      AT1x::AT1xCalData &calData(AT1x::AT1xCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
#if 0
      for (int rangeIdx = 0; rangeIdx < AT1x::MAX_RANGES; ++rangeIdx) {
        for (int segIdx = 0; segIdx < PHX_AT1x::NUM_SEGMENTS; ++segIdx) { 
          Cosmos::ConstArrayOfDouble const &fvCoeff(calData.ppmu.fv.getElement()[rangeIdx][segIdx].getDArray());
          std::cout << "dbg2: rng=" << rangeIdx
            << ", segIdx=" << segIdx
            << ", fvOffset=" << fvCoeff[Core::InstrCal::COEFF_C0]
            << ", fvGain=" << fvCoeff[Core::InstrCal::COEFF_C1]
            << ", fvC2=" << fvCoeff[Core::InstrCal::COEFF_C2]
            << ", fvC3=" << fvCoeff[Core::InstrCal::COEFF_C3]
            << std::endl;
        }
      }
#endif
      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
      LTXC::Core::Resource myRsrcsToTest(calData.ppmu.fv.getManagedRsrcs()); 
      LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
      calData.ppmu.fv.writeDataToHw(hwc);

#if 0
      for (int rangeIdx = 0; rangeIdx < AT1x::MAX_RANGES; ++rangeIdx) {
        for (int segIdx = 0; segIdx < PHX_AT1x::NUM_SEGMENTS; ++segIdx) { 
          Cosmos::ConstArrayOfDouble const &fvCoeff(calData.ppmu.fv.getElement()[rangeIdx][segIdx].getDArray());
          std::cout << "dbg3: rng=" << rangeIdx
            << ", segIdx=" << segIdx
            << ", fvOffset=" << fvCoeff[Core::InstrCal::COEFF_C0]
            << ", fvGain=" << fvCoeff[Core::InstrCal::COEFF_C1]
            << ", fvC2=" << fvCoeff[Core::InstrCal::COEFF_C2]
            << ", fvC3=" << fvCoeff[Core::InstrCal::COEFF_C3]
            << std::endl;
        }
      }
#endif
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
Execute method for the SLMS FV for checker/calibration/verify.
Chk:
0. Connect ch1 K_DC, ch1 SLMS_LV, BHF, and BLF (wait 0.65ms before step 1)
1. Connect ch1 SLMS to cal node with attenuator (SLMS, CAL, SEG_CAL, ATTEN_HF, CAL_ATTEN_ENA)
   and THCTL VM (K47 MLF_BLF, K5 MHF_BHF) (wait 1.75ms before step 4).
   64-ch SLMS needs 1.75ms; all other switches are 0.65ms.
2. Set SLMS FV=10mV for positive range (wait 6ms)
3. Set SLMS FV=0V (wait 0.16ms)
4. Measure attenuated voltage with THCTL VM.
5. Repeat steps 3 to 4 for 68.37485V (5555H) and 100V
6. change to ch2, open ch1 SLMS and ch1 CAL, and close ch2 SLMS_LV (wait 1.75ms before step 6a)
6a. open ch1 SLMS_LV, and close ch2 SLMS and ch2 CAL (wait 1.75ms before step 7)
7. repeat steps 3 to 5 for ch2 to ch8
8. change to ch1 (ch8 SLMS, CAL off)(ch1 SLMS, CAL on) (wait 0.65ms)
9. Set SLMS FV=-10mV for negative range (wait 6ms)
10. repeat steps 3 to 7 for negative range 0V, -68.37798V (AAAAH), and -100V
Clean up:
12. open photo relays except SLMS_LV (SLMS, CAL, SEG_CAL, CAL_HF, CAL_ATTEN_ENA) also in THCTL
    (K47 MLF_BLF, K5 MHF_BHF) (wait 1.75ms before step 13).
13. open K_DC, SLMS_LV, BHF, and BLF (mechanical relays and SLMS_LV) (wait 0.65ms before exiting).
------------------------------------------------------------------------------
Cal:
Use THCTL (with and w/o attenuator) to cal SLMS FV.
0. Connect ch1 K_DC, ch1 SLMS_LV, BHF, and BLF (wait 0.65ms before step 1)
1. Connect ch1 SLMS to cal node w/o attenuator (ch1 SLMS, ch1 CAL, all SEG_CAL, CAL_HF)
   and THCTL VM (K47 MLF_BLF, K5 MHF_BHF) (wait 1.75ms before step 4).
2. Set SLMS FV=10mV for positive range (wait 6ms before step 4).
3. Set SLMS FV=0V (wait 0.16ms before step 4).
4. Measure not-attenuated voltage with THCTL VM.
5. Repeat steps 3 to 4 for the other no-attenuator set points (<8.5V).  None for 64-ch board.
6. connect attenuator (CAL_HF off)(CAL_ATTEN_ENA, ATTEN_HF on) (wait 0.65ms before step 7).
7. Repeat steps 3 to 5 for w/attenuator set points (>=8.5V).
8. change to ch2, disconnect ch1 SLMS and connect ch2 SLMS_LV (wait 1.75ms before step 8a).
8a. also disconnect attenuator (ch1 SLMS_LV, ch1 CAL, CAL_ATTEN_ENA, ATTEN_HF off)(ch2 SLMS, ch2 CAL,
    CAL_HF on) (wait 1.75ms before step 9).
9. repeat steps 3 to 8a for ch2 to ch8
10. average data for all channels, extract 3rd order polynomial coefficients, and write to BD_DCAL.
    Even though we have per channel cal data, there is only one DAC and only one correction can be applied.
11. change to ch1, disconnect ch8 SLMS and connect ch1 SLMS_LV (wait  1.75ms before step 11a).
11a. also disconnect attenuator (ch8 SLMS_LV, ch8 CAL, CAL_ATTEN_ENA, ATTEN_HF off)(ch1 SLMS, ch1 CAL,
    CAL_HF on) (wait 1.75ms before step 4).
12. Set SLMS FV=-10mV for negative range (wait 6ms before step 4).
13. repeat steps 3 to 10 for negative range set points 0V to -99V
Clean up:
14. open photo relays except SLMS_LV (SLMS, CAL, SEG_CAL, CAL_HF, CAL_ATTEN_ENA, ATTEN_HF) also
    in THCTL (K47 MLF_BLF, K5 MHF_BHF) (wait 1.75ms before step 15).
15. open K_DC, SLMS_LV, BHF, and BLF (wait 0.65ms before exiting).
------------------------------------------------------------------------------
Vrf:
Use THCTL with and w/o attenuator to verify SLMS FV cal.
0. Connect ch1 K_DC, ch1 SLMS_LV, BHF, and BLF (wait 0.65ms before step 1)
1. Connect ch1 SLMS to cal node w/o attenuator (SLMS, CAL, SEG_CAL, CAL_HF) and
   THCTL VM (K47 MLF_BLF, K5 MHF_BHF) (wait 1.75ms before step 4).
2. Set SLMS FV=10mV for positive range (wait 6ms before step 4).
3. Set SLMS FV=0V (wait 0.16ms before step 4).
4. Measure voltage with THCTL VM no attenuator and apply THCTL cal.
5. Repeat steps 3 to 4 for the other set points <8.5V.  None for 64-ch board.
6. connect attenuator (CAL_HF off)(CAL_ATTEN_ENA, ATTEN_HF on) (wait 0.65ms)
7. Repeat steps 3 to 5 for w/attenuator set points (>=8.5V).
8. change to ch2, disconnect ch1 SLMS and connect ch2 SLMS_LV (wait 1.75ms before step 8a).
8a. also disconnect attenuator (ch1 SLMS_LV, ch1 CAL, CAL_ATTEN_ENA, ATTEN_HF off)(ch2 SLMS, ch2 CAL,
   CAL_HF on) (wait 1.75ms before step 9).
9. repeat steps 3 to 8a for ch2 to ch8
10. change to ch1, disconnect ch8 SLMS and connect ch1 SLMS_LV (wait  1.75ms before step 10a).
10a. also disconnect attenuator (ch8 SLMS_LV, ch8 CAL, CAL_ATTEN_ENA, ATTEN_HF off)(ch1 SLMS, ch1 CAL,
    CAL_HF on) (wait 1.75ms before step 4).
11. Set SLMS FV=-10mV for negative range (wait 6ms before step 4).
12. repeat steps 3 to 9 for negative range set points 0V to -100V
Clean up:
13. open photo relays except SLMS_LV (SLMS, CAL, SEG_CAL, CAL_HF, ATTEN_HF, CAL_ATTEN_ENA) also in
    THCTL (K47 MLF_BLF, K5 MHF_BHF) (wait 1.75ms before step 11).
14. open K_DC, SLMS_LV, BHF, and BLF (wait 0.65ms before exiting).

LTXC::DCVAPI::DiagStatus AT1x_ForceVoltage::Execute(const utl_IPinML& iPins)
returns DiagStatus
input : full pin list
*******************************************************************************/
LTXC::DCVAPI::DiagStatus AT1x_ForceVoltage::Execute(const utl_IPinML& iPins)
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
      // use default cal for FV
      calData.useDefaults += AT1x::AT1xCalData::AT1x_FV;
      LTXC::Core::Resource myRsrcsToTest(calData.ppmu.fv.getManagedRsrcs()); 
      LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
      calData.ppmu.fv.writeDefaultsToHw(hwc);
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

void AT1x_ForceVoltage::TaskCleanup(const utl_IPinML& iPins)
{
  AT1xDcvUtil::getInstance()->disconnectAll(iPins);
}
