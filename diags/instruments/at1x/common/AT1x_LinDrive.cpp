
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
// Module: AT1x_LinDrive.cpp
//
// Purpose: 
//
// History:
//          06/27/2017 Anthony Thongkham  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////
#include <math.h>
#include "support_lib/at1x_config_support/cal_data/AT1xCalData.h"
#include "libdiags/polyFitCal/polyFitCal.h"
#include "manager/ThreadInfo.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "AT1x_LinDrive.h"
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

AT1x_LinDrive::AT1x_LinDrive()
{
  AT1xDcvUtil::getInstance()->getPerBoardFirstSegRsrcMap(perBoardFirstSegRsrcMap);
}

bool AT1x_LinDrive::runtest(const utl_IPinML& iPins, DcvMode dcvMode)
{
  bool status(true);
  bool logStatus(true);

  PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
  AT1xDcvUtil *dcvUtil(AT1xDcvUtil::getInstance());

  std::vector<PinInfoStatusData> pinInfoStatusData1D;// holds all pin data
  pinInfoStatusData1D.assign(iPins.GetNumPins(), PinInfoStatusData());
  std::vector<double> testPoints;
  std::vector<double> attenExpects;
  std::vector<double> attenLoLimits;
  std::vector<double> attenHiLimits;
  std::vector<double> noAttenExpects;
  std::vector<double> noAttenLoLimits;
  std::vector<double> noAttenHiLimits;
  std::vector<double> calcExpects;
  std::vector<double> calcLoLimits;
  std::vector<double> calcHiLimits;

  int verbose(0);
  int avgCount(1);
  int numTestPoints(11);
  double attenBaseLimit(0.0);
  double attenPctLimit(0.0);
  double noAttenBaseLimit(0.0);
  double noAttenPctLimit(0.0);
  double calcBaseLimit(0.0);
  double calcPctLimit(0.0);
  double tpLow(0.0);
  double tpHigh(0.0);
  double ldrOffsetExpect(0.0);
  double ldrOffsetLoLimit(0.0);
  double ldrOffsetHiLimit(0.0);
  double ldrGainExpect(0.0);
  double ldrGainLoLimit(0.0);
  double ldrGainHiLimit(0.0);
  double ldrC2Expect(0.0);
  double ldrC2LoLimit(0.0);
  double ldrC2HiLimit(0.0);
  double ldrC3Expect(0.0);
  double ldrC3LoLimit(0.0);
  double ldrC3HiLimit(0.0);

  DiagSupportLib::GetCharParameter("Verbose", verbose);
  DiagSupportLib::GetCharParameter("AvgCount", avgCount);
  DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);
  DiagSupportLib::GetCharParameter("AttenBaseLimit", attenBaseLimit);
  DiagSupportLib::GetCharParameter("AttenPctLimit",  attenPctLimit);
  DiagSupportLib::GetCharParameter("NoAttenBaseLimit", noAttenBaseLimit);
  DiagSupportLib::GetCharParameter("NoAttenPctLimit",  noAttenPctLimit);
  DiagSupportLib::GetCharParameter("CalcBaseLimit", calcBaseLimit);
  DiagSupportLib::GetCharParameter("CalcPctLimit",  calcPctLimit);
  DiagSupportLib::GetCharParameter("TpLow",  tpLow);
  DiagSupportLib::GetCharParameter("TpHigh", tpHigh);
  DiagSupportLib::GetTaskLimits("LdrOffset", ldrOffsetExpect, ldrOffsetLoLimit, ldrOffsetHiLimit, 0.0, -5.0, 5.0);
  DiagSupportLib::GetTaskLimits("LdrGain", ldrGainExpect, ldrGainLoLimit, ldrGainHiLimit, 1.0, 0.5, 1.5);
  DiagSupportLib::GetTaskLimits("LdrC2", ldrC2Expect, ldrC2LoLimit, ldrC2HiLimit, 0.0, -0.00976, 0.00976);
  DiagSupportLib::GetTaskLimits("LdrC3", ldrC3Expect, ldrC3LoLimit, ldrC3HiLimit, 0.0, -5.53e-4, 5.53e-4);

  double const step((tpHigh - tpLow) / (numTestPoints-1));
  for (int idx = 0; idx < numTestPoints; ++idx) {
    double tp(tpLow + idx * step);
    testPoints.push_back(tp);
    double const attenExpect(tp/ATTENUATED_DIVIDER);
    double const noAttenExpect(tp);
    double const calcExpect(tp);
    double const attenLimit(attenBaseLimit + fabs(tp) * attenPctLimit);
    double const noAttenLimit(noAttenBaseLimit + fabs(tp) * noAttenPctLimit);
    double const calcLimit(calcBaseLimit + fabs(tp) * calcPctLimit);

    attenExpects.push_back(attenExpect);
    noAttenExpects.push_back(noAttenExpect);
    calcExpects.push_back(calcExpect);

    attenLoLimits.push_back(attenExpect - attenLimit);
    noAttenLoLimits.push_back(noAttenExpect - noAttenLimit);
    calcLoLimits.push_back(calcExpect - calcLimit);

    attenHiLimits.push_back(attenExpect + attenLimit);
    noAttenHiLimits.push_back(noAttenExpect + noAttenLimit);
    calcHiLimits.push_back(calcExpect + calcLimit);
  }
  int const ldrOffsetDlogId(1000);
  int const ldrGainDlogId(ldrOffsetDlogId + 10);
  int const ldrC2DlogId(ldrGainDlogId + 10);
  int const ldrC3DlogId(ldrC2DlogId + 10);
  std::stringstream ldrOffsetDlogMsg;
  ldrOffsetDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", offset";
  std::stringstream ldrGainDlogMsg;
  ldrGainDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", gain";
  std::stringstream ldrC2DlogMsg;
  ldrC2DlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", 2nd order coefficient";
  std::stringstream ldrC3DlogMsg;
  ldrC3DlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", 3rd order coefficient";

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().enableLog();

  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  dcvUtil->disconnectAll(iPins);

  DIGITAL.SetRlv(pins, 1000.0); // 1000 ohms
  DIGITAL.SetClv(pins, 1e-9);
  DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RCLOAD);
  DIGITAL.SetVih(pins, 0.0);
  DIGITAL.SetVil(pins, 0.0);
  // Cal/Vrf:
  // S3. Set LIN Drive mode to FORCE HIGH (reg LDR_DRIVE_CSR bits 1:0=0x2)
  DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_HIGH);

  // iterate per cage. S2S aligns the slots within a cage to each others.
  PinGroupFilter filtGrpBy1(iPins, 1 );
  CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
  
  CageIPinMLMap::iterator cageItr;
  int slotIdx(0);
  int baseIdx(0);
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

      AT1x::AT1xCalData &calData(AT1x::AT1xCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));

      g_pmu->gate_off(slot, 1);
      g_pmu->close_relay_cal_bus(slot, 1);
      g_pmu->gate_on(slot, 1);
      g_pmu->set_measure_mode_voltage(slot, 1, 10.0);

      // Cal/Vrf:
      // S0. Set SLMS FV=10mV for positive range (wait 6ms before step 8). This is needed for the attenuator.
      // force a small positive value to set the range polarity
      VI.ForceV(pinsPerSlot, 0.0);
      reg.setRegisterBus( regBus );
      hwc.usDelay().wait(reg.getTag((int)(SLMS_FV_RANGE_DELAY * 1e6)).get());

      VI.SetRailsV(pinsPerSlot, UTL_VOID, UTL_VOID, VI_RAILS_POSITIVE);
      reg.setRegisterBus( regBus );
      hwc.usDelay().wait(reg.getTag((int)(SLMS_FV_RANGE_DELAY * 1e6)).get());
      VI.ForceV(pinsPerSlot, 0.0);

      for (int tpIdx = 0; tpIdx < numTestPoints; ++tpIdx) {
        double const testPoint(testPoints[tpIdx]);
        double const attenExpect(attenExpects[tpIdx]);
        double const attenLoLimit(attenLoLimits[tpIdx]);
        double const attenHiLimit(attenHiLimits[tpIdx]);
        double const noAttenExpect(noAttenExpects[tpIdx]);
        double const noAttenLoLimit(noAttenLoLimits[tpIdx]);
        double const noAttenHiLimit(noAttenHiLimits[tpIdx]);
        double const calcExpect(calcExpects[tpIdx]);
        double const calcLoLimit(calcLoLimits[tpIdx]);
        double const calcHiLimit(calcHiLimits[tpIdx]);
        int const noAttenDlogId((tpIdx+1) + 0  );
        int const attenDlogId(  (tpIdx+1) + 20);
        int const calcDlogId(   (tpIdx+1) + 40);
        int const avgDlogId(    (tpIdx+1) + 60);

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
            calData.centralCal.attenuator.getElement()[0].getDArray()
          ));

        char tpStr[80];
        sprintf(tpStr, "%g V", testPoint);
        std::stringstream attenDlogMsg;
        attenDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", raw atten " << (tpStr);
        std::stringstream attenDbgDlogMsg;
        attenDbgDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", raw atten dbg " << (tpStr);
        std::stringstream noAttenDlogMsg;
        noAttenDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", raw no atten " << (tpStr);
        std::stringstream noAttenDbgDlogMsg;
        noAttenDbgDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", raw no atten dbg " << (tpStr);
        std::stringstream calcDlogMsg;
        calcDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", " << (tpStr);

        int pinIdx(0);
        for (utl_IPinMLIter pinItr = iPinsPerSlot.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
          int const chan(pinItr->GetBoardChannel());
          PinM pinM(UTL_GetPinMFromPgid((*pinItr).GetPgid()));
          utl_IPinML iPin = UTL_GetInternalPinML(pinM);

          // Cal/Vrf:
          // S1. Connect ch1 K_DC, ch1 K_AC, BHF, and BLF (wait 0.65ms before step 2).
          // S2. Connect ch1 LIN Drive to cal node w/o attenuator (WFMS, HV_Term, HV_Term_500, CAL,
          //     SEG_CAL, CAL_HF) and THCTL VM (K47 MLF_BLF, K5 MHF_BHF) (wait 0.65ms before step 5).
          // S7. connect attenuator (CAL_HF off)(CAL_ATTEN_ENA, ATTEN_HF on) (wait 0.65ms before step 5)
          if (!dcvUtil->connectMechaRly(iPin, 
            CHSW_K_AC    |
            CHSW_K_DC    |
            CALBUS_BHF,
            CONNECT))
            return false;
          reg.setRegisterBus( regBus );
          hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

          // per channel and segment
          dcvUtil->connectPhotoRly(iPin,
            CHSW_WFMS        |
            CHSW_HV_TERM     |
            CHSW_HV_TERM_500 |
            CHSW_CAL         | 
            CALSW_SEG_CAL    | 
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

          // Cal/Vrf:
          // S4. Set LIN Drive Vhigh=3V (wait 1ms before step 5)
          // S6. Repeat steps 4 to 5 for the other no-attenuator set points (<8.5V).
          // S8. Repeat steps 4 to 6 for w/attenuator set points (>=8.5V).
          // S10. repeat steps 4 to 9a for ch2 to ch64
          DIGITAL.SetVih(pinM, testPoint);
          reg.setRegisterBus( regBus );
          hwc.usDelay().wait(reg.getTag((int)(LIN_VOLTAGE_DELAY * 1e6)).get());

          if (verbose & SWITCH_STATE_INFO) {
            std::stringstream msg;
            msg << "LinDrive: before measure"
              << (isNoAtten ? " with no atten" : " with atten");
            dcvUtil->displayAllRly(iPin, msg.str());
          }

          // Cal/Vrf:
          // S5. Measure not-attenuated voltage with THCTL VM.
          // S6. Repeat steps 4 to 5 for the other no-attenuator set points (<8.5V).
          // S8. Repeat steps 4 to 6 for w/attenuator set points (>=8.5V).
          // S10. repeat steps 4 to 9a for ch2 to ch64
          // use THCTL measure voltage;
          double measSum(0.0);
          for (int idx(0); idx < avgCount; ++idx) {
            double vMeas(0.0);
            g_pmu->measure(slot, 1, &vMeas);
            if (TesterBusIf::isSimMode())
              vMeas = isNoAtten ? noAttenExpect  : attenExpect; 
            measSum += vMeas;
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
          double meas(measSum / avgCount);

          if (verbose & SUPPORT_INFO) {
            logStatus = GenericDlog::DLog(
              /* testID   */ isNoAtten ? noAttenDlogId : attenDlogId,
              /* slot     */ slot,
              /* chan     */ chan+1,
              /* value    */ meas,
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

          meas = meas * centralCalCoeff[Core::InstrCal::COEFF_C1] + centralCalCoeff[Core::InstrCal::COEFF_C0];

          logStatus = GenericDlog::DLog(
            /* testID   */ calcDlogId,
            /* slot     */ slot,
            /* chan     */ chan+1,
            /* value    */ meas,
            /* expected */ calcExpect,
            /* loLim    */ calcLoLimit,
            /* hiLim    */ calcHiLimit,
            /* scaling  */ DCV::DLOG_SCALE_AUTO,
            /* units    */ DCV::DLOG_UNIT_VOLT,
            /* comment  */ calcDlogMsg.str().c_str(),
            /* numDigits*/ DCV::DlogDefaultPrecision,
            /*          */ DCV::STDF_RATIO_LINEAR);
          status &= logStatus;

          DIGITAL.SetVih(pinM, 0.0);
  
          // Cal/Vrf:
          // S9. change to ch2 & disconnect attenuator, open photo relays (ch1 HV_Term,
          //     ch1 CAL, CAL_ATTEN_ENA, ATTEN_HF) and close mechanical relays (ch2 K_AC)
          //     (wait 0.65ms before step 9a) per channel and segment
          // S9a. open mechanical relays (ch1 K_AC) and close photo relays (ch2 HV_Term,
          //     ch2 CAL, CAL_HF) (wait 0.65ms before step 5)
          // Clean up:
          // S12. open photo relays (HV_Term, HV_Term_500, CAL, SEG_CAL, CAL_HF, CAL_ATTEN_ENA, ATTEN_HF)
          //     (wait 0.65ms before step 13).
          // S13. open K_DC, K_AC, BHF, and BLF (wait 0.65ms before exiting).
          dcvUtil->connectPhotoRly(iPin,
            CHSW_WFMS        |
            CHSW_HV_TERM     |
            CHSW_HV_TERM_500 |
            CHSW_CAL         | 
            CALSW_SEG_CAL    | 
            CALBUS_BLF,
            DISCONNECT);

          if (isNoAtten) {
            // Connect the slot to system cal bus and no attenuator
            // per board
            dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrcMap[slot],
              CALSW_CAL_HF,
              DISCONNECT);
          } else {
            // Connect the slot to system cal bus and switch in attenuator
            // per board
            dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrcMap[slot],
              CALSW_CAL_ATTEN_HS  |
              CALSW_ATTEN_HF      |
              CALSW_CAL_ATTEN_ENA,
              DISCONNECT);
          }
          reg.setRegisterBus( regBus );
          hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

          if (!dcvUtil->connectMechaRly(iPin, 
            CHSW_K_AC    |
            CHSW_K_DC    |
            CALBUS_BHF,
            DISCONNECT))
            return false;
          reg.setRegisterBus( regBus );
          hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());
          
          if (dcvMode == calibrate) {
            int const dataIdx(baseIdx + pinIdx);
            pinInfoStatusData1D[dataIdx].slot = slot;
            pinInfoStatusData1D[dataIdx].chNum = chan;
            pinInfoStatusData1D[dataIdx].expect1D.push_back(noAttenExpect);
            pinInfoStatusData1D[dataIdx].meas1D.push_back(meas);
            pinInfoStatusData1D[dataIdx].isPass &= logStatus;
          }
        }
      } // for (int tpIdx
      g_pmu->gate_off(slot, 1);
      g_pmu->open_relay_cal_bus(slot, 1);
      baseIdx += numPinsPerSlot;
    } // for (slotItr = slotPinGrpBySlotMap.begin
    g_pmu->init(thcSlotNum);
  } // for (cageItr = cagePinGrpBy1Map

  DIGITAL.SetVih(pins, 0.0);
  dcvUtil->disconnectAll(iPins);

  // Cal:
  // S11. extract 3rd order polynomial coefficients, and write to LDR_DCAL
  // save the cal value
  if (dcvMode == calibrate) {
    std::set<int> calDataSlots;
    std::vector<double> coeffs1D;
    //iterate through each pin stored in vector 
    for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it) {
      if (!(*it).meas1D.empty() && (*it).isPass) { //if pin passed then calculate coefficients 
        int const slot((*it).slot);
        int const chan((*it).chNum);
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument((*it).slot));
        AT1x::AT1xCalData &calData(AT1x::AT1xCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
        //calculate 3rd order polynomial calfactors
        if( !CalculatePolyCoef((*it).expect1D, (*it).meas1D, coeffs1D) )
          return false;
        if (TesterBusIf::isSimMode()) {
          coeffs1D[0] = 0.0012;
          coeffs1D[1] = 1.0159;
          coeffs1D[2] = 1.8e-15;
          coeffs1D[3] = 5.6e-16;
        }
        //std::cout << "chan=" << (*it).chNum << ", offset=" << coeffs1D[0] << ", gain=" << coeffs1D[1] << ", C2=" << coeffs1D[2] << ", C3=" << coeffs1D[3] << std::endl;

        bool calDlogStatus (true);
        logStatus = GenericDlog::DLog(
          /* testID   */ ldrOffsetDlogId,
          /* slot     */ slot,
          /* chan     */ chan+1,
          /* value    */ coeffs1D[0],
          /* expected */ ldrOffsetExpect,
          /* loLim    */ ldrOffsetLoLimit,
          /* hiLim    */ ldrOffsetHiLimit,
          /* scaling  */ DCV::DLOG_SCALE_AUTO,
          /* units    */ DCV::DLOG_UNIT_VOLT,
          /* comment  */ ldrOffsetDlogMsg.str().c_str(),
          /* numDigits*/ DCV::DlogDefaultPrecision,
          /*          */ DCV::STDF_RATIO_LINEAR);
        calDlogStatus &= logStatus;
        status &= logStatus;

        logStatus = GenericDlog::DLog(
          /* testID   */ ldrGainDlogId,
          /* slot     */ slot,
          /* chan     */ chan+1,
          /* value    */ coeffs1D[1],
          /* expected */ ldrGainExpect,
          /* loLim    */ ldrGainLoLimit,
          /* hiLim    */ ldrGainHiLimit,
          /* scaling  */ DCV::DLOG_SCALE_AUTO,
          /* units    */ DCV::DLOG_UNIT_NONE,
          /* comment  */ ldrGainDlogMsg.str().c_str(),
          /* numDigits*/ DCV::DlogDefaultPrecision,
          /*          */ DCV::STDF_RATIO_LINEAR);
        calDlogStatus &= logStatus;
        status &= logStatus;

        logStatus = GenericDlog::DLog(
          /* testID   */ ldrC2DlogId,
          /* slot     */ slot,
          /* chan     */ chan+1,
          /* value    */ coeffs1D[2],
          /* expected */ ldrC2Expect,
          /* loLim    */ ldrC2LoLimit,
          /* hiLim    */ ldrC2HiLimit,
          /* scaling  */ DCV::DLOG_SCALE_AUTO,
          /* units    */ DCV::DLOG_UNIT_NONE,
          /* comment  */ ldrC2DlogMsg.str().c_str(),
          /* numDigits*/ DCV::DlogDefaultPrecision,
          /*          */ DCV::STDF_RATIO_LINEAR);
        calDlogStatus &= logStatus;
        status &= logStatus;

        logStatus = GenericDlog::DLog(
          /* testID   */ ldrC3DlogId,
          /* slot     */ slot,
          /* chan     */ chan+1,
          /* value    */ coeffs1D[3],
          /* expected */ ldrC3Expect,
          /* loLim    */ ldrC3LoLimit,
          /* hiLim    */ ldrC3HiLimit,
          /* scaling  */ DCV::DLOG_SCALE_AUTO,
          /* units    */ DCV::DLOG_UNIT_NONE,
          /* comment  */ ldrC3DlogMsg.str().c_str(),
          /* numDigits*/ DCV::DlogDefaultPrecision,
          /*          */ DCV::STDF_RATIO_LINEAR);
        calDlogStatus &= logStatus;
        status &= logStatus;

        if (calDlogStatus) {
          Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
          calData.linVTerm.vterm.accessElement()[(*it).chNum].setDArray(coeffs);
          calDataSlots.insert((*it).slot);
        }

#if 0
        Cosmos::ConstArrayOfDouble const &vtermCoeff(calData.linVTerm.vterm.getElement()[(*it).chNum].getDArray());
        std::cout << "Vterm: chan=" << (*it).chNum << ", vtermOffset=" << vtermCoeff[Core::InstrCal::COEFF_C0] << ", vtermGain=" << vtermCoeff[Core::InstrCal::COEFF_C1] << ", vtermC2=" << vtermCoeff[Core::InstrCal::COEFF_C2] << ", vtermC3=" << fvCoeff[Core::InstrCal::COEFF_C3] << std::endl;
#endif
      }
    }
    // write new real cal to hardware
    for (std::set<int>::iterator slotItr(calDataSlots.begin()); slotItr != calDataSlots.end(); ++slotItr) {
      Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(*slotItr));
      AT1x::AT1xCalData &calData(AT1x::AT1xCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));

      //Core::HWContext hwc;
      LTXC::Core::Resource myRsrcsToTest(calData.linVTerm.vterm.getManagedRsrcs());
      LTXC::Core::HWContext::ResourcePusher pushit(hwc,myRsrcsToTest);
      calData.linVTerm.vterm.writeDataToHw(hwc);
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
Execute method for the LIN Drive for calibration/verify:
Cal:
This is similar to SLMS FV cal. Use THCTL (with and w/o attenuator) to cal LIN DAC
and driver circuit FV.  THCTL and attenuator cal from above is needed; therefore,
they need to be automatically selected if this test is selected.
0. Set SLMS FV=10mV for positive range (wait 6ms before step 8). This is needed for the attenuator.
1. Connect ch1 K_DC, ch1 K_AC, BHF, and BLF (wait 0.65ms before step 2).
2. Connect ch1 LIN Drive to cal node w/o attenuator (WFMS, HV_Term, HV_Term_500, CAL,
   SEG_CAL, CAL_HF) and THCTL VM (K47 MLF_BLF, K5 MHF_BHF) (wait 0.65ms before step 5).
3. Set LIN Drive mode to FORCE HIGH (reg LDR_DRIVE_CSR bits 1:0=0x2)
4. Set LIN Drive Vhigh=3V (wait 1ms before step 5)
5. Measure not-attenuated voltage with THCTL VM.
6. Repeat steps 4 to 5 for the other no-attenuator set points (<8.5V).
7. connect attenuator (CAL_HF off)(CAL_ATTEN_ENA, ATTEN_HF on) (wait 0.65ms before step 5)
8. Repeat steps 4 to 6 for w/attenuator set points (>=8.5V).
9. change to ch2 & disconnect attenuator, open photo relays (ch1 HV_Term, ch1 CAL, CAL_ATTEN_ENA,
   ATTEN_HF) and close mechanical relays (ch2 K_AC) (wait 0.65ms before step 9a)
9a. open mechanical relays (ch1 K_AC) and close photo relays (ch2 HV_Term, ch2 CAL, CAL_HF)
   (wait 0.65ms before step 5)
10. repeat steps 4 to 9a for ch2 to ch64
11. extract 3rd order polynomial coefficients, and write to LDR_DCAL
Clean up:
12. open photo relays (HV_Term, HV_Term_500, CAL, SEG_CAL, CAL_HF, CAL_ATTEN_ENA, ATTEN_HF)
    (wait 0.65ms before step 13).
13. open K_DC, K_AC, BHF, and BLF (wait 0.65ms before exiting).
------------------------------------------------------------------------------
Vrf:
This is similar to LIN Drive cal.  Use THCTL (with and w/o attenuator) to verify
LIN DAC and driver circuit FV.
0. Connect ch1 K_AC, K_DC, BHF, and BLF (wait 0.65ms before step 1)
1. Set SLMS FV=10mV for positive range (wait 6ms before step 5 for >=8.5V).
   This is needed for attenuator.
2. Connect ch1 LIN Drive to cal node w/o attenuator (WFMS, HV_Term, HV_Term_500, CAL,
   SEG_CAL, CAL_HF) and THCTL VM (K47 MLF_BLF, K5 MHF_BHF) (wait 0.65ms before step 5).
3. Set LIN Drive mode to FORCE HIGH (reg LDR_DRIVE_CSR bits 1:0=0x2)
4. Set LIN Drive Vhigh=3V (wait 1ms before step 5)
5. Measure not-attenuated voltage with THCTL VM.
6. Repeat steps 4 to 5 for the other no-attenuator set points (<8.5V).
7. connect attenuator (CAL_HF off)(CAL_ATTEN_ENA, ATTEN_HF on) (wait 0.65ms before step 5)
8. Repeat steps 4 to 6 for w/attenuator set points (>=8.5V).
9. change to ch2 (ch1 HV_Term, ch1 CAL, CAL_ATTEN_ENA, ATTEN_HF off)(ch2 K_AC on)
   (wait 0.65ms before step 9a)
9a. also disconnect attenuator (ch1 K_AC off)(ch2 HV_Term, ch2 CAL, CAL_HF on)
   (wait 0.65ms before step 5)
10. repeat steps 4 to 9 for ch2 to ch8
Clean up:
11. open photo relays except SLMS_LV (HV_Term, HV_Term_500, CAL, SEG_CAL, CAL_HF, CAL_ATTEN_ENA,
   ATTEN_HF) also in THCTL (K47 MLF_BLF, K5 MHF_BHF) (wait 1.75ms before step 12).
12. open K_AC, K_DC, BHF, and BLF (wait 0.65ms before exiting).

LTXC::DCVAPI::DiagStatus AT1x_LinDrive::Execute(const utl_IPinML& iPins)
returns DiagStatus
input : full pin list
*******************************************************************************/
LTXC::DCVAPI::DiagStatus AT1x_LinDrive::Execute(const utl_IPinML& iPins)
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
      LTXC::Core::Resource myRsrcsToTest(calData.linVTerm.vterm.getManagedRsrcs());
      LTXC::Core::HWContext::ResourcePusher pushit(hwc,myRsrcsToTest);
      calData.linVTerm.vterm.writeDefaultsToHw(hwc);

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

void AT1x_LinDrive::TaskCleanup(const utl_IPinML& iPins)
{
  AT1xDcvUtil::getInstance()->disconnectAll(iPins);
}
