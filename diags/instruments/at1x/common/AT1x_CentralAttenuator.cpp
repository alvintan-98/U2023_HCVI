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
// Author : Adel Sawaya
// Module : AT1x_DCV_Lib.cpp
// Created: 11/02/2017
// Purpose: Implementation of CentralAttenuator Check Cal and Vrf tasks.
//              
// History:
//           11/02/2017   -asawaya- Created.
//
///////////////////////////////////////////////////////////////////////////

#include <math.h>
#include "support_lib/at1x_config_support/cal_data/AT1xCalData.h"
#include "manager/ThreadInfo.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "AT1x_CentralAttenuator.h"
#include "check/AT1x_Check_TestID_Registry.h"
#include "common/AT1x_Cal_Vrf_TestID_Registry.h"    // for AT1x_Cal_Vrf Registry
#include "testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/InstrumentTable.h" // for InstrumentTable
#include "testerbus/resource/SlotRsrcIter.h"         // for SlotRsrcIter
#include "DcvPmu.h"
#include "UnisonDlog.h"
#include "DcvMeter.h"

using namespace LTXC;
using namespace Core;
using namespace DCVAPI;
using namespace DCV;
using namespace LTXC::AT1x;


AT1x_CentralAttenuator::AT1x_CentralAttenuator()
{
  AT1xDcvUtil::getInstance()->getPerBoardFirstSegRsrcMap(perBoardFirstSegRsrcMap);
}

bool AT1x_CentralAttenuator::runtest(const utl_IPinML& iPins, DcvMode dcvMode)
{
  bool   status(true);
  enum {forceSize = 2, modeSize = 2}; // use for checker and cal only
  // use for both checker and cal but not verify
  double thctlVMeas[modeSize][forceSize]={{0.0,0.0}, {0.0,0.0}}; //[with/outAtt][8.0v,0.0v]
  // use for cal but not checker and verify
  double dmmVMeas            [forceSize]={0.0,0.0}; // cal only [withoutAtt][8.0v,0.0v]
  double dvmNoAttenVMeas[AT1x::MAX_RANGES] = {0.0, 0.0};
  double thctlNoAttenVMeas[AT1x::MAX_RANGES] = {0.0, 0.0};
  int connectMode[modeSize] = {
    CALSW_CAL_HS | CALSW_CAL_HF,
    CALSW_CAL_ATTEN_HS | CALSW_ATTEN_HF | CALSW_CAL_ATTEN_ENA
  };

  double expect(0.0), loLimit(0.0), hiLimit(0.0);
  double attenDivExpect(0.0);
  double attenDivLoLimit(0.0);
  double attenDivHiLimit(0.0);
  DiagSupportLib::GetTaskLimits("AttenDiv", attenDivExpect, attenDivLoLimit, attenDivHiLimit, 10.56, 10.06, 11.06);
  double attenOffExpect(0.0);
  double attenOffLoLimit(0.0);
  double attenOffHiLimit(0.0);
  DiagSupportLib::GetTaskLimits("AttenOffset", attenOffExpect, attenOffLoLimit, attenOffHiLimit, 0.0, -1.0, 1.0);
  double noAttenGainExpect(0.0);
  double noAttenGainLoLimit(0.0);
  double noAttenGainHiLimit(0.0);
  DiagSupportLib::GetTaskLimits("NoAttenGain", noAttenGainExpect, noAttenGainLoLimit, noAttenGainHiLimit, 1.0, 0.5, 1.5);
  double noAttenOffExpect(0.0);
  double noAttenOffLoLimit(0.0);
  double noAttenOffHiLimit(0.0);
  DiagSupportLib::GetTaskLimits("NoAttenOffset", noAttenOffExpect, noAttenOffLoLimit, noAttenOffHiLimit, 0.0, -1.0, 1.0);

  std::map<int, std::vector<double>> testPoints;
  std::map<int, std::vector<double>> attenExpects;
  std::map<int, std::vector<double>> attenLoLimits;
  std::map<int, std::vector<double>> attenHiLimits;
  std::map<int, std::vector<double>> noAttenExpects;
  std::map<int, std::vector<double>> noAttenLoLimits;
  std::map<int, std::vector<double>> noAttenHiLimits;
  std::map<int, std::vector<double>> calcExpects;
  std::map<int, std::vector<double>> calcLoLimits;
  std::map<int, std::vector<double>> calcHiLimits;

  int verbose(0);
  int thctlAvgCount(1);
  int numTestPoints(11);
  double attenBaseLimit(0.0);
  double noAttenBaseLimit(0.0);
  double calcBaseLimit(0.0);
  double calcPctLimit(0.0);
  double gainBaseLimit(0.0);
  double offsetBaseLimit(0.0);

  DiagSupportLib::GetCharParameter("Verbose", verbose);
  DiagSupportLib::GetCharParameter("ThctlAvgCount", thctlAvgCount);
  DiagSupportLib::GetCharParameter("AttenBaseLimit", attenBaseLimit);
  DiagSupportLib::GetCharParameter("NoAttenBaseLimit",  noAttenBaseLimit);
  DiagSupportLib::GetCharParameter("CalcBaseLimit", calcBaseLimit);
  DiagSupportLib::GetCharParameter("CalcPctLimit",  calcPctLimit);
  DiagSupportLib::GetCharParameter("GainBaseLimit", gainBaseLimit);
  DiagSupportLib::GetCharParameter("OffsetBaseLimit",  offsetBaseLimit);
  DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);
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
  for (int idx = 0; idx < numTestPoints; ++idx) {
    double const posTp(testPoints[AT1x::RANGE_POS][idx]);
    double const negTp(testPoints[AT1x::RANGE_NEG][idx]);
    double const attenPosExpect(posTp/ATTENUATED_DIVIDER);
    double const attenNegExpect(negTp/ATTENUATED_DIVIDER);
    double const calcPosLimit(calcBaseLimit + fabs(posTp) * calcPctLimit);
    double const calcNegLimit(calcBaseLimit + fabs(negTp) * calcPctLimit);

    attenExpects[AT1x::RANGE_POS].push_back(attenPosExpect);
    attenExpects[AT1x::RANGE_NEG].push_back(attenNegExpect);
    noAttenExpects[AT1x::RANGE_POS].push_back(posTp);
    noAttenExpects[AT1x::RANGE_NEG].push_back(negTp);
    calcExpects[AT1x::RANGE_POS].push_back(posTp);
    calcExpects[AT1x::RANGE_NEG].push_back(negTp);

    attenLoLimits[AT1x::RANGE_POS].push_back(attenPosExpect - attenBaseLimit);
    attenLoLimits[AT1x::RANGE_NEG].push_back(attenNegExpect - attenBaseLimit);
    noAttenLoLimits[AT1x::RANGE_POS].push_back(posTp - noAttenBaseLimit);
    noAttenLoLimits[AT1x::RANGE_NEG].push_back(negTp - noAttenBaseLimit);
    calcLoLimits[AT1x::RANGE_POS].push_back(posTp - calcPosLimit);
    calcLoLimits[AT1x::RANGE_NEG].push_back(negTp - calcNegLimit);

    attenHiLimits[AT1x::RANGE_POS].push_back(attenPosExpect + attenBaseLimit);
    attenHiLimits[AT1x::RANGE_NEG].push_back(attenNegExpect + attenBaseLimit);
    noAttenHiLimits[AT1x::RANGE_POS].push_back(posTp + noAttenBaseLimit);
    noAttenHiLimits[AT1x::RANGE_NEG].push_back(negTp + noAttenBaseLimit);
    calcHiLimits[AT1x::RANGE_POS].push_back(posTp + calcPosLimit);
    calcHiLimits[AT1x::RANGE_NEG].push_back(negTp + calcNegLimit);
  }

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().enableLog();

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  AT1xDcvUtil *dcvUtil(AT1xDcvUtil::getInstance());
  dcvUtil->disconnectAll (iPins); // disconnect all relays.

  //Create a pingroup of one pin per port
  PinGroupFilter filtGrpBy64(iPins, PHX_AT1x::MAX_RESOURCES_PER_BOARD);
  utl_IPinML pinGrpBy64(filtGrpBy64.PinMLGroup());
  CageIPinMLMap cagePinGrpBy64Map(filtGrpBy64.CagePinMLGroupMap());

  for (CageIPinMLMap::iterator cageItr = cagePinGrpBy64Map.begin(); cageItr!= cagePinGrpBy64Map.end(); cageItr++ ) {
    int const cageNum((*cageItr).first);
    const utl_IPinML ThisCagePinMl = ((*cageItr).second); // this contains all the selected pins for this cage
    
    int thcSlotNum (FIRST_THCTL_SLOT);
    if (cageNum==1)
      thcSlotNum = SECOND_THCTL_SLOT;

    g_pmu->init(thcSlotNum);

    if (dcvMode == calibrate) {
      g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V,
                                    DcvMeter::DCVM_FAST_RATE, 0.0001);

      // Program DMM input resistance to 10 GOhms
      g_dcv_meter->SetInputResistance(10.0E+09);

      g_dcv_meter->ConnectDVMVoltage(thcSlotNum, false);  // Using photo MOS to connect
    }
    
    int dlogId(1);
    // Loop on one pin per board.
    for (utl_IPinMLIter pinIter (ThisCagePinMl.Begin()); !pinIter.End(); pinIter++) {
      int  slot = (*pinIter).GetBoardSlot();
      int chNum= (*pinIter).GetBoardChannel();

      Core::Resource const &perBoardFirstSegRsrc(perBoardFirstSegRsrcMap[slot]);
      //std::cout << "slot=" << slot << ", chan=" << (chNum+1) << ", Per-board rsrc=" << perBoardFirstSegRsrc << std::endl;

      Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
       const unsigned int segment = 2;  // THC FPGA is in bus seg 2
      Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segment)); // need to get the regBus for the current slot
     
      g_pmu->gate_off(slot, 1);
      g_pmu->close_relay_cal_bus(slot, 1);
      g_pmu->gate_on(slot, 1);
           
      // Connect the slot to system cal bus. chan=1 and voltage range=10.0V
      g_pmu->set_measure_mode_voltage(slot, 1, 10.0);
      
      utl_PinSRec const & srec = (*pinIter);
      int         pgid = srec.GetPgid();
      UTL::PinML const  & myPinML = UTL_GetPinMLFromPgid(pgid);
      utl_IPinML  testPin = UTL_GetInternalPinML(myPinML);
      
      // Connect the Slms to the Central Cal Subsystem

      // Chk/Cal/Vrf:
      // S0. Connect ch1 K_DC, ch1 SLMS_LV, BHF, and BLF (wait 0.65ms before step 1)
      // S1. Connect ch1 SLMS to cal node with and w/o attenuator (ch1 SLMS, ch1 CAL, ch1-16 SEG_CAL,
      //     CAL_HS, CAL_ATTEN_HF, BHS, BLS, CAL_ATTEN_ENA), THCTL VM (K47 MLF_BLF, K5 MHF_BHF), and 
      //     DMM using sense lines (K41 BHS_DHF, K44 BLS_DLF) (wait 1.75ms before step 4).

      dcvUtil->connectSlmsRly(testPin, SLMS_HV, CONNECT);
      if (!dcvUtil->connectMechaRly(
        testPin,
        CHSW_K_DC    |
        CALBUS_BHF,
        CONNECT))
        return false;
      reg.setRegisterBus( regBus );
      hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

      dcvUtil->connectPhotoRly(
        testPin,
        CHSW_CAL      |
        CALSW_SEG_CAL |
        CALBUS_BHS    |
        CALBUS_BLS    |
        CALBUS_BLF,
        CONNECT);
      reg.setRegisterBus( regBus );
      hwc.usDelay().wait(reg.getTag((int)(SLMS_DELAY * 1e6)).get());
      
      for(int rng = 0; rng < AT1x::MAX_RANGES; ++rng) {
        std::string const rangeStr(rng == 0 ? ", pos range" : ", neg range");
        bool testPassed(true);

        // Chk/Cal/Vrf:
        // S2. Set SLMS FV=10mV for positive range (wait 2.3ms before step 4)
        // S9. Set SLMS FV=-10mV for negative range (wait 2.3ms)
        VI.ForceV(myPinML, 0.0);
        reg.setRegisterBus( regBus );
        hwc.usDelay().wait(reg.getTag((int)(SLMS_FV_RANGE_DELAY * 1e6)).get());

        VI.SetRailsV(myPinML, UTL_VOID, UTL_VOID, rng == 0 ? VI_RAILS_POSITIVE : VI_RAILS_NEGATIVE);
        reg.setRegisterBus( regBus );
        hwc.usDelay().wait(reg.getTag((int)(SLMS_FV_RANGE_DELAY * 1e6)).get());

        for (int tpIdx = 0; tpIdx < numTestPoints; ++tpIdx) {
          double const testPoint(testPoints[rng][tpIdx]);
          double const attenExpect(attenExpects[rng][tpIdx]);
          double const attenLoLimit(attenLoLimits[rng][tpIdx]);
          double const attenHiLimit(attenHiLimits[rng][tpIdx]);
          double const noAttenExpect(noAttenExpects[rng][tpIdx]);
          double const noAttenLoLimit(noAttenLoLimits[rng][tpIdx]);
          double const noAttenHiLimit(noAttenHiLimits[rng][tpIdx]);
          double const calcExpect(calcExpects[rng][tpIdx]);
          double const calcLoLimit(calcLoLimits[rng][tpIdx]);
          double const calcHiLimit(calcHiLimits[rng][tpIdx]);
          
          char tpStr[80];
          sprintf(tpStr, "%g V", testPoint);
          
          // Chk/Cal/Vrf:
          // S3.  Set SLMS FV=0V (wait 0.16ms before step 4)
          // S5.  Repeat steps 3 to 4 for 8V
          // S10. repeat steps 3 to 7 for negative range 0 to -8V in 2 steps
          VI.ForceV(myPinML, testPoint);
          reg.setRegisterBus( regBus );
          hwc.usDelay().wait(reg.getTag((int)(SLMS_FV_VOLTAGE_DELAY * 1e6)).get());
            
          for (int md = 0; md < modeSize; ++md) {// first loop bypass second loop connect to attenuator
            std::string const attenStr(md == 0 ? " no atten" : " atten");
            std::stringstream dvmDlogMsg;
            dvmDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", DVM MV" << attenStr << " " << (tpStr);
            std::stringstream thctlDlogMsg;
            thctlDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << rangeStr << ", THCTL MV raw" << attenStr << " " << (tpStr);
            std::stringstream thctlDbgDlogMsg;
            thctlDbgDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << rangeStr << ", THCTL MV raw dbg" << attenStr << " " << (tpStr);

            // Chk/Cal/Vrf:
            // S6. bypass attenuator (ATTN_HF off)(CAL_HF on) (wait 0.65ms)
            // without attenuator: CAL_HS, CAL_HF
            // with attenuator: ATTEN_HS, ATTEN_HF, ATTEN_ENA
            dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrc, connectMode[md], CONNECT);
            reg.setRegisterBus( regBus );
            hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());
            
            if (md == 0) {
              expect = noAttenExpect;
              loLimit = noAttenLoLimit;
              hiLimit = noAttenHiLimit;
            } else {
              expect = attenExpect;
              loLimit = attenLoLimit;
              hiLimit = attenHiLimit;
            }

            if (verbose & SWITCH_STATE_INFO) {
              std::stringstream msg;
              msg << "CentralAttenuator: before measure" << attenStr
                << (rng == 0 ? " and pos range" : " and neg range");
              dcvUtil->displayAllRly(testPin, msg.str());
            }

            if (dcvMode == calibrate && md == 0) { // no attenuation
              // Cal:
              // S4. Measure no-attenuator voltage with DMM and attenuator voltage with THCTL VM.
              g_dcv_meter->stable_meter_reading(dmmVMeas[tpIdx], 1.0e-6, DcvMeter::DCVM_RELATIVE,  expect);
              
              testPassed &= GenericDlog::DLog(
                dlogId,
                slot, chNum+1,
                dmmVMeas[tpIdx],
                expect, loLimit, hiLimit, 
                DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT,
                dvmDlogMsg.str().c_str());
              dlogId += 10;
            }
                        
            // Chk/Cal/Vrf:
            // S4. Measure attenuator voltage with THCTL VM.
            // S7. Measure no-attenuator voltage with THCTL.
            // use THCTL measure voltage;
            double thctlMeasSum(0.0);
            for (int idx(0); idx < thctlAvgCount; ++idx) {
              double vMeas(0.0);
              g_pmu->measure(slot, 1, &vMeas);
              if (Core::TesterBusIf::isSimMode())
                vMeas= expect;
              thctlMeasSum += vMeas;
              if (verbose & AVG_DATA_SAMPLES) {
                testPassed &= GenericDlog::DLog(
                  dlogId,
                  slot, chNum+1,
                  vMeas,
                  expect, loLimit, hiLimit, 
                  DCV::DLOG_SCALE_AUTO,
                  DCV::DLOG_UNIT_VOLT,
                  thctlDbgDlogMsg.str().c_str());
              }
            }
            double thctlMeas(thctlMeasSum / thctlAvgCount);
            if (dcvMode == calibrate && testPoint != 0.0 && md == 0) { // no attentuation
              dvmNoAttenVMeas[rng] = dmmVMeas[tpIdx];
              thctlNoAttenVMeas[rng] = thctlMeas;
            }

            if (dcvMode == checker || dcvMode == calibrate)
              thctlVMeas[md][tpIdx] = thctlMeas;

            if (verbose & SUPPORT_INFO)
              testPassed &= GenericDlog::DLog(
                dlogId,
                slot,
                chNum+1,
                thctlMeas,
                expect,
                loLimit,
                hiLimit, 
                DCV::DLOG_SCALE_AUTO,
                DCV::DLOG_UNIT_VOLT,
                thctlDlogMsg.str().c_str());
            dlogId += 10;

            if (dcvMode == verify) {
              AT1x::AT1xCalData &calData(AT1x::AT1xCalData::reference(
                instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
              if (md == 0) { // no attenuation
                Cosmos::ConstArrayOfDouble const &centralNoAttenCoeff(
                  calData.centralCal.noAttenuator.getElement()[0].getDArray());
                thctlMeas = thctlMeas * centralNoAttenCoeff[Core::InstrCal::COEFF_C1] + centralNoAttenCoeff[Core::InstrCal::COEFF_C0];
                std::stringstream noAttenCalcDlogMsg;
                noAttenCalcDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << rangeStr << ", THCTL MV, no atten " << (tpStr);
                testPassed &= GenericDlog::DLog(
                  dlogId,
                  slot, chNum+1,
                  thctlMeas,
                  calcExpect, calcLoLimit, calcHiLimit, 
                  DCV::DLOG_SCALE_AUTO,
                  DCV::DLOG_UNIT_VOLT,
                  noAttenCalcDlogMsg.str().c_str());
              } else { // attenuation
                Cosmos::ConstArrayOfDouble const &centralAttenCoeff(
                  calData.centralCal.attenuator.getElement()[rng].getDArray());
                thctlMeas = thctlMeas * centralAttenCoeff[Core::InstrCal::COEFF_C1] + centralAttenCoeff[Core::InstrCal::COEFF_C0]; 
                std::stringstream attenCalcDlogMsg;
                attenCalcDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << rangeStr << ", THCTL MV, atten " << (tpStr);
                testPassed &= GenericDlog::DLog(
                  dlogId,
                  slot, chNum+1,
                  thctlMeas,
                  calcExpect, calcLoLimit, calcHiLimit, 
                  DCV::DLOG_SCALE_AUTO,
                  DCV::DLOG_UNIT_VOLT,
                  attenCalcDlogMsg.str().c_str());
              }
              dlogId += 10;
            }
            
            // Disconnect the Attenuator
            // without attenuator: CAL_HS, CAL_HF
            // with attenuator: ATTEN_HS, ATTEN_HF, ATTEN_ENA
            dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrc, connectMode[md], DISCONNECT);
            reg.setRegisterBus( regBus );
            hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());
          }// for (int md=0; md < connectModeSize;
        }// for( int tpIdx=0; tpIdx<connectModeSize; 

        // Chk/Cal/Vrf:
        // S8. calc attenuation and offset
        double attenDiv(10.56);
        double attenOffset(0.0);
        double noAttenGain(1.0);
        double noAttenOffset(0.0);
        if (dcvMode == checker ) {
          attenDiv = (thctlVMeas[0][1] - thctlVMeas[0][0]) / (thctlVMeas[1][1] - thctlVMeas[1][0]);
          attenOffset = thctlVMeas[0][1] - thctlVMeas[1][1] * attenDiv;
        } if (dcvMode == calibrate) {
          attenDiv = (dmmVMeas[1] - dmmVMeas[0]) / (thctlVMeas[1][1] - thctlVMeas[1][0]);
          attenOffset = dmmVMeas[1] - thctlVMeas[1][1] * attenDiv;
        }

        if (dcvMode == checker || dcvMode == calibrate) {
          std::stringstream attenDivDlogMsg;
          attenDivDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", attenuator divider" << rangeStr;
          std::stringstream attenOffsetDlogMsg;
          attenOffsetDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", attenuator offset" << rangeStr;

          if (Core::TesterBusIf::isSimMode())
            attenDiv= attenDivExpect;

          testPassed &= GenericDlog::DLog(dlogId,
                                          slot, chNum+1,
                                          attenDiv,
                                          attenDivExpect,
                                          attenDivLoLimit,
                                          attenDivHiLimit, 
                                          DCV::DLOG_SCALE_AUTO,
                                          DCV::DLOG_UNIT_NONE,
                                          attenDivDlogMsg.str().c_str());
          dlogId += 10;

          if (Core::TesterBusIf::isSimMode())
            attenOffset= attenOffExpect;

          testPassed &= GenericDlog::DLog(dlogId,
                                          slot, chNum+1,
                                          attenOffset,
                                          attenOffExpect,
                                          attenOffLoLimit,
                                          attenOffHiLimit, 
                                          DCV::DLOG_SCALE_AUTO,
                                          DCV::DLOG_UNIT_NONE,
                                          attenOffsetDlogMsg.str().c_str());
          dlogId += 10;
          if (dcvMode == calibrate && rng == 1) {
            std::stringstream noAttenGainDlogMsg;
            noAttenGainDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", no attenuator gain";
            std::stringstream noAttenOffsetDlogMsg;
            noAttenOffsetDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", no attenuator offset";

            noAttenGain = (dvmNoAttenVMeas[1] - dvmNoAttenVMeas[0]) / (thctlNoAttenVMeas[1] - thctlNoAttenVMeas[0]);
            noAttenOffset = dvmNoAttenVMeas[1] - thctlNoAttenVMeas[1] * noAttenGain;
            testPassed &= GenericDlog::DLog(dlogId,
                                            slot, chNum+1,
                                            noAttenGain,
                                            noAttenGainExpect,
                                            noAttenGainLoLimit,
                                            noAttenGainHiLimit, 
                                            DCV::DLOG_SCALE_AUTO,
                                            DCV::DLOG_UNIT_NONE,
                                            noAttenGainDlogMsg.str().c_str());
            dlogId += 10;
            testPassed &= GenericDlog::DLog(dlogId,
                                            slot, chNum+1,
                                            noAttenOffset,
                                            noAttenOffExpect,
                                            noAttenOffLoLimit,
                                            noAttenOffHiLimit, 
                                            DCV::DLOG_SCALE_AUTO,
                                            DCV::DLOG_UNIT_NONE,
                                            noAttenOffsetDlogMsg.str().c_str());
            dlogId += 10;
          }
        }
        //  If cal: Calculate Gain, Offset for attenuator
        //  If cal: Calculate short term gain/offset correct for THCTL VM      
        if ((dcvMode == calibrate) && testPassed) {
          AT1x::AT1xCalData &calData(AT1x::AT1xCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
          
          std::vector<double> attenCoeffs1D;
          attenCoeffs1D.push_back(attenOffset);
          attenCoeffs1D.push_back(attenDiv);
          //take ownership of existing array.
          Cosmos::ConstArrayOfDouble attenCoeffs(&attenCoeffs1D[0], attenCoeffs1D.size(), false);
          calData.centralCal.attenuator.accessElement()[rng].setDArray(attenCoeffs);

          if (rng == 1) {
            std::vector<double> noAttenCoeffs1D;
            noAttenCoeffs1D.push_back(noAttenOffset);
            noAttenCoeffs1D.push_back(noAttenGain);
            //take ownership of existing array.
            Cosmos::ConstArrayOfDouble noAttenCoeffs(&noAttenCoeffs1D[0], noAttenCoeffs1D.size(), false);
            calData.centralCal.noAttenuator.accessElement()[0].setDArray(noAttenCoeffs);
          }
#if 0
          Cosmos::ConstArrayOfDouble const &attenCoeff(calData.centralCal.attenuator.getElement()[rng].getDArray());
          Cosmos::ConstArrayOfDouble const &noAttenCoeff(calData.centralCal.noAttenuator.getElement()[0].getDArray());
          std::cout << "Atten Cal: rng=" << rng << ", attenOffset=" << attenCoeff[Core::InstrCal::COEFF_C0] << ", attenGain=" << attenCoeff[Core::InstrCal::COEFF_C1] << std::endl;
#endif
        }
        status &= testPassed;
      } //for(int rng=0; rng<2;

      // Chk/Cal/Vrf:
      // Clean up:
      // S11. open photo relays except SLMS_LV (SLMS, CAL, SEG_CAL, CAL_HS, CAL_ATTEN_HF, BHS, BLS,
      //     CAL_ATTEN_ENA) also in THCTL (K47 MLF_BLF, K5 MHF_BHF) (wait 1.75ms before step 12).
      // S12. open K_DC, SLMS_LV, BHF, and BLF (wait 0.65ms before exiting).

      dcvUtil->connectPhotoRly(
        testPin,
        CHSW_CAL      |
        CALSW_SEG_CAL |
        CALBUS_BHS    |
        CALBUS_BLS    |
        CALBUS_BLF,
        DISCONNECT);
      dcvUtil->connectSlmsRly(testPin, SLMS_LV, DISCONNECT);
      reg.setRegisterBus( regBus );
      hwc.usDelay().wait(reg.getTag((int)(SLMS_DELAY * 1e6)).get());

      if (!dcvUtil->connectMechaRly(
        testPin,
        CHSW_K_DC    |
        CALBUS_BHF,
        DISCONNECT))
        return false;
      reg.setRegisterBus( regBus );
      hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

      g_pmu->gate_off(slot, 1);
      g_pmu->open_relay_cal_bus(slot, 1);
    }

    if (dcvMode == calibrate){
      g_dcv_meter->DisconnectDVM(thcSlotNum); // disconnect meter
    }
  } //for (CageIPinMLMap::iterator cageItr

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().disableLog();
  
  return status;
}

/* *************************************************************************
     Implementation of class member functions
 *****************************************************************************
******************************************************************************
Central attenuator & THCTL for checker/calibration/verify:
Chk:
Use THCTL to check cal attenuator circuit using ch1 SLMS as voltage source.
0. Connect ch1 K_DC, ch1 SLMS_LV, BHF, and BLF (wait 0.65ms before step 1)
1. Connect ch1 SLMS to cal node no attenuator (SLMS, CAL, SEG_CAL, CAL_HF, CAL_ATTEN_ENA)
   and THCTL VM (K47 MLF_BLF, K5 MHF_BHF) (wait 1.75ms before step 4). 64-ch SLMS needs 1.75ms;
   all other switches are 0.65ms. 
2. Set SLMS FV=10mV for positive range (wait 6ms before step 4)
3. Set SLMS FV=0V (wait 0.16ms before step 4)
4. Measure no-attenuator voltage with THCTL VM.
5. Switch in attenuator (CAL_HF off) (ATTEN_HF on) (wait 0.65ms)
6. Measure attenuator voltage with THCTL VM.
7. Switch to no-attenuator (CAL_HF on) (ATTEN_HF off) (wait 0.65ms)
8. Repeat steps 3 to 7 for 8V 
9. calc attenuation and offset
10. Set SLMS FV=-10mV for negative range (wait 6ms)
11. repeat steps 3 to 9 for negative range 0 to -8V in 2 steps
Clean up:
12. open photo relays except SLMS_LV (SLMS, CAL, SEG_CAL, CAL_HF, CAL_ATTEN_ENA) also in THCTL
    (K47 MLF_BLF, K5 MHF_BHF) (wait 1.75ms before step 13).
13. open K_DC, SLMS_LV, BHF, and BLF (mechanical relays and SLMS_LV) (wait 0.65ms before exiting).
------------------------------------------------------------------------------
Cal:
Use DMM to calibrate THCTL VM attenuator measurements using ch1 SLMS as voltage source. 
   DMM measures not-attenuated voltage using sense lines while THCTL measures attenuated
   with force lines.  THCTL also measures not-attenuated using force lines for +/-8V.
0. Connect ch1 K_DC, ch1 SLMS_LV, BHF, and BLF (wait 0.65ms before step 1)
1. Connect ch1 SLMS to cal node with and w/o attenuator (ch1 SLMS, ch1 CAL, ch1-16 SEG_CAL,
   CAL_HS, CAL_ATTEN_HF, BHS, BLS, CAL_ATTEN_ENA), THCTL VM (K47 MLF_BLF, K5 MHF_BHF),
   and DMM using sense lines (K41 BHS_DHF, K44 BLS_DLF) (wait 1.75ms before step 4).
2. Set SLMS FV=10mV for positive range (wait 2.3ms before step 4)
3. Set SLMS FV=0V (wait 0.16ms before step 4)
4. Measure no-attenuator voltage with DMM and attenuator voltage with THCTL VM.
5. Repeat steps 3 to 4 for 8V 
6. bypass attenuator (ATTN_HF off)(CAL_HF on) (wait 0.65ms)
7. Measure no-attenuator voltage with THCTL.
8. calc attenuation and offset
9. Set SLMS FV=-10mV for negative range (wait 2.3ms)
10. repeat steps 3 to 7 for negative range 0 to -8V in 2 steps
Clean up:
11. open photo relays except SLMS_LV (SLMS, CAL, SEG_CAL, CAL_HS, CAL_ATTEN_HF, BHS,
    BLS, CAL_ATTEN_ENA) also in THCTL (K47 MLF_BLF, K5 MHF_BHF) (wait 1.75ms before step 12).
12. open K_DC, SLMS_LV, BHF, and BLF (wait 0.65ms before exiting).
------------------------------------------------------------------------------
Vrf:
Central attenuator verification (engineering mode only):
Use THCTL VM to verify attenuator measurements and THCTL cal using ch1 SLMS as voltage source.
0 (from step 2). Set SLMS FV=10mV for positive range (wait 6ms before step 4).
0a. Connect ch1 K_DC, ch1 SLMS_LV, BHF, and BLF (wait 0.65ms before step 1).
1. Connect ch1 SLMS to cal node w/o attenuator (SLMS, CAL, SEG_CAL, CAL_HF) and THCTL VM
   (K47 MLF_BLF, K5 MHF_BHF) (wait 1.75ms before step 4).
3. Set SLMS FV=0V (wait 0.16ms before step 4).
4. Measure not-attenuator voltage with THCTL VM and apply cal (Vin=Vthctl*gain+offset)
5. Repeat steps 3 to 4 for 3V, 6V, and 9V 
6. connect attenuator (CAL_HF off)(CAL_ATTEN_ENA, ATTEN_HF on) (wait 0.65ms before step 7).
7. Repeat steps 3 to 5 for measurements w/attenuator (apply cal  Vin=Vatten*Atten+Offset)
8. Set SLMS FV=-10mV for negative range (wait 6ms before step 4).
9. repeat steps 3 to 7 for negative range 0 to -9V in 4 steps
Clean up:
10. open photo relays except SLMS_LV (SLMS, CAL, SEG_CAL, CAL_HF, ATTEN_HF, CAL_ATTEN_ENA)
    also in THCTL (K47 MLF_BLF, K5 MHF_BHF) (wait 1.75ms before step 11).
11. open K_DC, SLMS_LV, BHF, and BLF (wait 0.65ms before exiting).

LTXC::DCVAPI::DiagStatus AT1x_MeasureVoltage::Execute(const utl_IPinML& iPins)
returns DiagStatus
input : full pin list
*******************************************************************************/
LTXC::DCVAPI::DiagStatus AT1x_CentralAttenuator::Execute(const utl_IPinML& iPins)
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
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    int slotNum(slotItr.getSlotId());
    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotNum));
    AT1x::AT1xCalData &calData(AT1x::AT1xCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));

    switch (dcvMode) {
    case calibrate: {
      // use real cal for CentralAttenuator
      calData.useDefaults += AT1x::AT1xCalData::AT1x_ATTENUATOR;
      // use default cal for FV
      calData.useDefaults += AT1x::AT1xCalData::AT1x_FV;
      LTXC::Core::Resource myRsrcsToTest(calData.ppmu.fv.getManagedRsrcs());
      LTXC::Core::HWContext::ResourcePusher pushit(hwc,myRsrcsToTest);
      calData.ppmu.fv.writeDefaultsToHw(hwc);
      break;
    }
    default:
      break;
    }
  }  // for SlotItr

  GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  runtest(iPins, dcvMode);   // pass the full pin list

  // restore the FV cal
  for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr) {
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    int slotNum(slotItr.getSlotId());
    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotNum));
    AT1x::AT1xCalData &calData(AT1x::AT1xCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));

    switch (dcvMode) {
    case calibrate: {
      // restore real cal for FV
      calData.useDefaults -= AT1x::AT1xCalData::AT1x_FV;
      LTXC::Core::Resource myRsrcsToTest(calData.ppmu.fv.getManagedRsrcs()); 
      LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
      calData.ppmu.fv.writeDataToHw(hwc);
      break;
    }
    default:
      break;
    }
  }  // for SlotItr
	
  // Return status does not really matter:  the DCV datalogger controls the
  // status displayed in the diag summary, and stored in the PDB.
  return DCVAPI::DIAGSTATUS_PASS;
}

void AT1x_CentralAttenuator::TaskCleanup(const utl_IPinML& iPins)
{
  AT1xDcvUtil::getInstance()->disconnectAll(iPins);
}
