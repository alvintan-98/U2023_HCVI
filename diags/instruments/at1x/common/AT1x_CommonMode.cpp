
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
// Module: AT1x_CommonMode.cpp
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
#include "AT1x_CommonMode.h"
#include "check/AT1x_Check_TestID_Registry.h"
#include "common/AT1x_Cal_Vrf_TestID_Registry.h" // for AT1x_Cal_Vrf Registry
#include "testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/InstrumentTable.h" // for InstrumentTable
#include "testerbus/resource/SlotRsrcIter.h"        // for SlotRsrcIter
#include "UnisonDlog.h"
#include "UTLDelayManager.h"
#include "dev/UTLDriverManager.h"

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;
using namespace LTXC::AT1x;
using namespace LTXC::PHX_AT1x;
using namespace LTXC::PHX_AT1x::SEG1::CHEZ;
using LTXC::Cosmos::MicroSecDelay;

static UTL_DELAY_MANAGER * viDelayManager(UTL_DELAY_MANAGER::GetDelayManager());
static UTL_DRIVER_MANAGER * dvrMgr(UTL_DRIVER_MANAGER::GetDriverManager());

bool AT1x_CommonMode::runtest(const utl_IPinML& iPins, DcvMode dcvMode)
{
  bool status(true);

  PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));
  AT1xDcvUtil *dcvUtil(AT1xDcvUtil::getInstance());

  utl_IPinMLIter pinItr;
  std::map <int, std::vector<PinInfoStatusData>> pinInfoStatusData1D;// holds all pin data
  pinInfoStatusData1D[AT1x::RANGE_POS].assign(iPins.GetNumPins(), PinInfoStatusData());
  pinInfoStatusData1D[AT1x::RANGE_NEG].assign(iPins.GetNumPins(), PinInfoStatusData());


  double expect(0.0); // all expect values are 0 A
  std::map<int, int> numTestPoints;

  std::map<int, std::vector<double>> testPoints;
  std::map<int, std::vector<double>> miLoLimits;
  std::map<int, std::vector<double>> miHiLimits;

  int verbose(0);
  int miAvgCount(1);
  double miBaseLimit(0.0);
  double miCalcLimit(0.0);
  double gainLimit(0.0);
  int numPosTestPoints(2);
  int numNegTestPoints(2);

  DiagSupportLib::GetCharParameter("Verbose", verbose);
  DiagSupportLib::GetCharParameter("MiAvgCount", miAvgCount);
  DiagSupportLib::GetCharParameter("MiBaseLimit", miBaseLimit);
  DiagSupportLib::GetCharParameter("MiCalcLimit", miCalcLimit);
  DiagSupportLib::GetCharParameter("GainLimit", gainLimit);

  DiagSupportLib::GetCharParameter("NumPosTestPoints", numPosTestPoints);
  DiagSupportLib::GetCharParameter("NumNegTestPoints", numNegTestPoints);
  numTestPoints[AT1x::RANGE_POS] = numPosTestPoints;
  numTestPoints[AT1x::RANGE_NEG] = numNegTestPoints;
  double posTpLow(0.0);
  double posTpHigh(0.0);
  double negTpLow(0.0);
  double negTpHigh(0.0);
  DiagSupportLib::GetCharParameter("PosTpLow",  posTpLow);
  DiagSupportLib::GetCharParameter("PosTpHigh", posTpHigh);
  DiagSupportLib::GetCharParameter("NegTpLow",  negTpLow);
  DiagSupportLib::GetCharParameter("NegTpHigh", negTpHigh);

  double const posStep((posTpHigh - posTpLow) / (numPosTestPoints-1));
  for (int idx = 0; idx < numPosTestPoints; ++idx) {
    double tp(posTpLow + idx * posStep);
    double miLimit(miBaseLimit + miCalcLimit * fabs(tp));
    testPoints[AT1x::RANGE_POS].push_back(tp);
    miLoLimits[AT1x::RANGE_POS].push_back(expect - miLimit);
    miHiLimits[AT1x::RANGE_POS].push_back(expect + miLimit);
  }
  double negStep((negTpHigh - negTpLow) / (numNegTestPoints-1));
  for (int idx = 0; idx < numNegTestPoints; ++idx) {
    double tp(negTpLow + idx * negStep);
    double miLimit(miBaseLimit + miCalcLimit * fabs(tp));
    testPoints[AT1x::RANGE_NEG].push_back(tp);
    miLoLimits[AT1x::RANGE_NEG].push_back(expect - miLimit);
    miHiLimits[AT1x::RANGE_NEG].push_back(expect + miLimit);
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
  int baseIdx(0);
  for (cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {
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
      const unsigned int segment(2);  // THC FPGA is in bus seg 2
      Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segment));

      std::map <int, utl_IPinML> iPinsAcrossSlmsMap;
      std::map <int, PinML> pinsAcrossSlmsMap;
      dcvUtil->getPinsAcrossSlmsMap(iPinsPerSlot, iPinsAcrossSlmsMap, pinsAcrossSlmsMap);
      std::map <int, utl_IPinML> iPinsPerSegMap;
      std::map <int, PinML> pinsPerSegMap;
      dcvUtil->getPinsPerSegMap(iPinsPerSlot, iPinsPerSegMap, pinsPerSegMap);

      for (int rangeIdx = 0; rangeIdx < AT1x::MAX_RANGES; ++rangeIdx) {
        for (int tpIdx = 0; tpIdx < numTestPoints[rangeIdx]; ++tpIdx) {
          double const testPoint(testPoints[rangeIdx][tpIdx]);
          double const miLoLimit(miLoLimits[rangeIdx][tpIdx]);
          double const miHiLimit(miHiLimits[rangeIdx][tpIdx]);
          
          int const miDlogId((tpIdx+1) + rangeIdx * 100);

          char tpStr[80];
          sprintf(tpStr, "%g V", testPoint);
          std::stringstream miDlogMsg;
          miDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", SLMS MI " << (tpStr);
          std::stringstream miDbgDlogMsg;
          miDbgDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", SLMS MI Dbg " << (tpStr);

          // <chanIdx, per-pin-avg-meas>
          std::map <int, double> perPinAvgMeasMap;
          std::map <int, bool> perPinLogStatusMap;
          for (std::map < int, utl_IPinML >::iterator itr(iPinsAcrossSlmsMap.begin()); itr != iPinsAcrossSlmsMap.end(); ++itr) {
            utl_IPinML iPinsAcrossSlms((*itr).second);
            PinML pinsAcrossSlms(pinsAcrossSlmsMap[(*itr).first]);

            std::map <int, double> iMeasMap;
            int const numPinsAcrossSlms(iPinsAcrossSlms.GetNumPins());
            if (numPinsAcrossSlms == 0)
              continue;

            dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);
            dcvUtil->connectPhotoRly(iPinsPerSlot, CHSW_TRANSIENT, CONNECT);

            // Cal/Vrf:
            // S0. Put all channels in DUT Safe mode (SW_DUT_CONNECT register) (wait 0.65ms before step 3).
            //     This should close Transient switch for all channels.
            // S0a. Close SLMS and SLMS_LV for 1st channel of each 4-channel group (e.g. ch 1-4 for seg 1)
            //     and open Transient for these channels.  Use safe sequence for SLMS switches.
            VI.Connect(pinsAcrossSlms, VI_TO_DUT, VI_MODE_LOCAL);
            reg.setRegisterBus( regBus );
            hwc.usDelay().wait(reg.getTag((int)(SLMS_DELAY * 1e6)).get());

            dcvUtil->connectPhotoRly(iPinsAcrossSlms, CHSW_TRANSIENT, DISCONNECT);

            // Cal/Vrf:
            // S3. 1. Set cal'ed SLMS FV=10mV for positive range (wait 6ms before step 3)
            // S6. Set SLMS FV=-10mV for negative range (wait 6ms before step 7)
            VI.ForceV(pinsAcrossSlms, 0.0);
            reg.setRegisterBus( regBus );
            hwc.usDelay().wait(reg.getTag((int)(SLMS_FV_RANGE_DELAY * 1e6)).get());

            VI.SetRailsV(pinsAcrossSlms, UTL_VOID, UTL_VOID, rangeIdx == 0 ? VI_RAILS_POSITIVE : VI_RAILS_NEGATIVE);
            reg.setRegisterBus( regBus );
            hwc.usDelay().wait(reg.getTag((int)(SLMS_FV_RANGE_DELAY * 1e6)).get());

            // Cal/Vrf:
            // S2. Set cal'ed SLMS FV=0V (wait 0.16ms before step 3)
            // S4. repeat steps 2 and 3 for 100V
            VI.ForceV(pinsAcrossSlms, testPoint);
            reg.setRegisterBus( regBus );
            hwc.usDelay().wait(reg.getTag((int)(SLMS_FV_VOLTAGE_DELAY * 1e6)).get());

            if (verbose & SWITCH_STATE_INFO) {
              std::stringstream msg;
              msg << "CommonMode: before measure"
                << (rangeIdx == 0 ? " on pos range" : " on neg range");
              dcvUtil->displayAllRly(iPinsAcrossSlms, msg.str());
            }

            // Cal/Vrf:
            // S3. MI with SLMS (avg=256, need to wait 20us between samples)
            // S3a. optional: also measure for other 3 channels for each amplifier and
            //     average (e.g. measure ch 1, 5, 9, 13 and avg).
            // S4. repeat steps 2 and 3 for 100V  
            for (utl_IPinMLIter pinItr = iPinsAcrossSlms.Begin(); !pinItr.End(); ++pinItr) {
              int const chan(pinItr->GetBoardChannel());
              PinM pinM(UTL_GetPinMFromPgid((*pinItr).GetPgid()));
              utl_IPinML iPin(UTL_GetInternalPinML(pinM));
                
              FloatM utlVoidM(1);
              utlVoidM = UTL_VOID;
              FloatM iMeasM;
              double iAvgMeas(0.0);
              if (verbose & AVG_DATA_SAMPLES) {
                double iMeasSum(0.0);
                for (int measIdx(0); measIdx < miAvgCount; ++measIdx) {
                  // wait 20 us between two measure samples
                  reg.setRegisterBus( regBus );
                  hwc.usDelay().wait(reg.getTag((int)(MI_MEAS_SAMPLE_DELAY * 1e6)).get());

                  VI.MeasureIAverage(pinM, iMeasM, utlVoidM);

                  double iMeas(iMeasM[SITE_1]);
                  if (TesterBusIf::isSimMode()) // should be close to zero with open connection
                    iMeas = expect;
                  iMeasSum += iMeas;

                  bool logStatus = GenericDlog::DLog(
                    /* testID   */ miDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan+1,
                    /* value    */ iMeas,
                    /* expected */ expect,
                    /* loLim    */ miLoLimit,
                    /* hiLim    */ miHiLimit,
                    /* scaling  */ DCV::DLOG_SCALE_MICRO,
                    /* units    */ DCV::DLOG_UNIT_AMP,
                    /* comment  */ miDbgDlogMsg.str().c_str(),
                    /* numDigits*/ 10, //DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
                } // for (int measIdx(0)

                iAvgMeas = iMeasSum / miAvgCount;
              } else {
                VI.MeasureIAverage(pinM, iMeasM, utlVoidM);
                iAvgMeas = iMeasM[SITE_1];
                if (TesterBusIf::isSimMode())
                  iAvgMeas = expect;
              } // if (verbose)

              bool logStatus = GenericDlog::DLog(
                /* testID   */ miDlogId,
                /* slot     */ slot,
                /* chan     */ chan+1,
                /* value    */ iAvgMeas,
                /* expected */ expect,
                /* loLim    */ miLoLimit,
                /* hiLim    */ miHiLimit,
                /* scaling  */ DCV::DLOG_SCALE_MICRO,
                /* units    */ DCV::DLOG_UNIT_AMP,
                /* comment  */ miDlogMsg.str().c_str(),
                /* numDigits*/ 10, //DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);
              status &= logStatus;

              perPinAvgMeasMap[chan] = iAvgMeas;
              perPinLogStatusMap[chan] = logStatus;
            } // for (utl_IPinMLIter pinItr = iPinsAcrossSlms.Begin()

            VI.Disconnect(pinsAcrossSlms);
            reg.setRegisterBus( regBus );
            hwc.usDelay().wait(reg.getTag((int)(SLMS_DELAY * 1e6)).get());
          } // for (std::map < int, utl_IPinML >::iterator itr(iPinsAcrossSlmsMap.begin())

          // Cal:
          // S5. extract CM gain ?I/?V (?V is 100V) and write to BD_ICAL.
          if (dcvMode == calibrate) {
            // sum up measurements across SLMS channels
            // <segIdx, <modIdx, meas-sum>>
            std::map <int, std::map <int, double>> measSumAcrossSlmsMap;
            // <segIdx, <modIdx, numOfChan>>
            std::map <int, std::map <int, int>> numOfChansAcrossSlmsMap;
            for (int segIdx = 0; segIdx < PHX_AT1x::NUM_SEGMENTS; ++segIdx) {
              int const numPinsPerSeg(iPinsPerSegMap[segIdx].GetNumPins());
              if (numPinsPerSeg == 0)
                continue;
              for (utl_IPinMLIter pinItr = iPinsPerSegMap[segIdx].Begin(); !pinItr.End(); ++pinItr) {
                int const chan(pinItr->GetBoardChannel());
                int const modIdx(chan%4);
                double const iAvgMeas(perPinAvgMeasMap[chan]);
                measSumAcrossSlmsMap[segIdx][modIdx] += iAvgMeas;
                ++numOfChansAcrossSlmsMap[segIdx][modIdx];
              }
            }

            // calculate the average across SLMS channels and store the average value in the pinInforStatusData per channel
            int perSlotPinIdx(0);
            for (int segIdx = 0; segIdx < PHX_AT1x::NUM_SEGMENTS; ++segIdx) {
              int const numPinsPerSeg(iPinsPerSegMap[segIdx].GetNumPins());
              if (numPinsPerSeg == 0)
                continue;
              for (utl_IPinMLIter pinItr = iPinsPerSegMap[segIdx].Begin(); !pinItr.End(); ++pinItr, ++perSlotPinIdx) {
                int const chan(pinItr->GetBoardChannel());
                int const modIdx(chan%4);
                double const measSum(measSumAcrossSlmsMap[segIdx][modIdx]);
                int const numOfChans(numOfChansAcrossSlmsMap[segIdx][modIdx]);
                double const iAvgMeasAcrossSlms(measSum/numOfChans);
                bool const logStatus(perPinLogStatusMap[chan]);

                int const dataIdx(baseIdx + perSlotPinIdx);
#if 0
                // use for debug purpose
                std::cout << "slot=" << slot << ", baseIdx=" << baseIdx << ", perSlotPinIdx=" << perSlotPinIdx << ", numPinsPerSlot=" << numPinsPerSlot << ", rangeIdx=" << rangeIdx << ", dataIdx=" << dataIdx << ", chan=" << (chan+1) << ", tp=" << testPoint << ", iAvgMeasAcrossSlms=" << iAvgMeasAcrossSlms << ", numOfAllPins=" << iPins.GetNumPins() << ", numPinsPerSeg=" << numPinsPerSeg << std::endl;
#endif
                pinInfoStatusData1D[rangeIdx][dataIdx].slot = slot;
                pinInfoStatusData1D[rangeIdx][dataIdx].chNum = chan;
                pinInfoStatusData1D[rangeIdx][dataIdx].expect1D.push_back(testPoint);
                pinInfoStatusData1D[rangeIdx][dataIdx].meas1D.push_back(iAvgMeasAcrossSlms);
                pinInfoStatusData1D[rangeIdx][dataIdx].isPass = logStatus;
              } // for (utl_IPinMLIter pinItr
            } // for (int segIdx
          } // if (dcvMode == calibrate)  
        } // for (int tpIdx

        // Cal/Vrf:
        // S7. repeat steps 2 to 5 for negative range 0V and -100V
      } // for (int rangeIdx
      baseIdx += numPinsPerSlot;
    } // for (slotItr = slotPinGrpBySlotMap.begin
  } // for (cageItr = cagePinGrpBy1Map

  dcvUtil->disconnectAll(iPins);

  // 8. extract CM gain deltaI/deltaV (deltaV is 100V) and write to BD_ICAL.
  if (dcvMode == calibrate) {
    std::set<int> calDataSlots;
    for (int rangeIdx = 0; rangeIdx < AT1x::MAX_RANGES; ++rangeIdx) {
      int const gainDlogId(1000 + rangeIdx);

      std::vector<double> coeffs1D;
      //iterate through each pin stored in vector 
      for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D[rangeIdx].begin(); it != pinInfoStatusData1D[rangeIdx].end(); ++it) {
#if 0
        // use for debug purpose
        std::cout << "rangIdx=" << rangeIdx << ", (*it).meas1D.size=" << (*it).meas1D.size() << ", slot=" << (*it).slot << ", chan=" << ((*it).chNum+1) << std::endl;
#endif
        if ((*it).meas1D.empty())
          continue;
        double iMeas(-((*it).meas1D[1]-(*it).meas1D[0]) / ((*it).expect1D[1]-(*it).expect1D[0]));
#if 0
        // use for debug purpose
        std::cout << "chan=" << ((*it).chNum+1) << ", rangeIdx=" << rangeIdx << ", meas1D[1]=" << (*it).meas1D[1] << ", meas1D[0]=" << (*it).meas1D[0] << ", expect1D[1]=" << (*it).expect1D[1] << ", expect1D[0]=" << (*it).expect1D[0] << ", iMeas=" << iMeas << std::endl;
#endif
        double const vrange(rangeIdx == AT1x::RANGE_POS ? 100.0 : -100.0);
        int const dlogIncrement((rangeIdx+1)*30);
        char rangeStr[80];
        sprintf(rangeStr, "%g V", vrange);
        std::stringstream gainDlogMsg;
        gainDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Gain @ Range " << (rangeStr);
        bool logStatus = GenericDlog::DLog(
          /* testID   */ gainDlogId,
          /* slot     */ (*it).slot,
          /* chan     */ (*it).chNum+1,
          /* value    */ iMeas,
          /* expected */ expect,
          /* loLim    */ -gainLimit,
          /* hiLim    */ gainLimit,
          /* scaling  */ DCV::DLOG_SCALE_MICRO,
          /* units    */ DCV::DLOG_UNIT_NONE,
          /* comment  */ gainDlogMsg.str().c_str(),
          /* numDigits*/ 10,
          /*          */ DCV::STDF_RATIO_LINEAR);

        // save cal data
        if ((*it).isPass && logStatus) {
          Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument((*it).slot));
          AT1x::AT1xCalData &calData(AT1x::AT1xCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
          coeffs1D.clear();
          coeffs1D.push_back(iMeas);
          Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
          calData.cmr.cmrr.accessElement()[rangeIdx][(*it).chNum].setDArray(coeffs);
          calDataSlots.insert((*it).slot);

          // use for debugging
#if 0 
          Cosmos::ConstArrayOfDouble const &cmrrCoeff(calData.cmr.cmrr.getElement()[rangeIdx][(*it).chNum].getDArray());
          std::cout << "CMR: rng=" << rangeIdx << ", chan=" << ((*it).chNum+1) << ", cmrr=" << cmrrCoeff[Core::InstrCal::COEFF_C0] << std::endl;
#endif
        }
        status &= logStatus;
      }
    }

    // write new real cal to hardware
    for (std::set<int>::iterator slotItr(calDataSlots.begin()); slotItr != calDataSlots.end(); ++slotItr) {
      Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(*slotItr));
      AT1x::AT1xCalData &calData(AT1x::AT1xCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
      LTXC::Core::Resource myRsrcsToTest(calData.cmr.cmrr.getManagedRsrcs()); 
      LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
      calData.cmr.cmrr.writeDataToHw(hwc);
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
Execute method for the Common Mode Measure Current for calibration/verify:
Cal:
Cal SLMS MI common-mode by setting different SLMS FV voltages (use cal'ed FV). Only first
channel of each 4-channel group are cal.ed since there is only 1 MI circuit for each
4-channel group. Only gain cal is performed since offsets are already cal'ed with the MI cal.
0. Put all channels in DUT Safe mode (SW_DUT_CONNECT register) (wait 0.65ms before step 3).
   This should close Transient switch for all channels.
0a. Close SLMS and SLMS_LV for 1st channel of each 4-channel group (e.g. ch 1-4 for seg 1)
   and open Transient for these channels.  Use safe sequence for SLMS switches.
1. Set cal'ed SLMS FV=10mV for positive range (wait 6ms before step 3)
2. Set cal'ed SLMS FV=0V (wait 0.16ms before step 3)
3. MI with SLMS (avg=256, need to wait 20us between samples)
3a. optional: also measure for other 3 channels for each amplifier and average (e.g. measure
   ch 1, 5, 9, 13 and avg).
4. repeat steps 2 and 3 for 100V
5. extract CM gain ?I/?V (?V is 100V) and write to BD_ICAL.
6. Set SLMS FV=-10mV for negative range (wait 6ms before step 7)
7. repeat steps 2 to 5 for negative range 0V and -100V
------------------------------------------------------------------------------
Vrf:
Verify SLMS MI common-mode by setting different SLMS FV voltages. Since channels
are in groups of 4, only one channel from the group can be verified at a time.
1. Put all channels in DUT Safe mode (SW_DUT_CONNECT register) (wait 0.65ms before step 3).
   This should close Transient switch for all channels.
2. Set SLMS FV=10mV for positive range (wait 6ms before step 4)
3. Set SLMS FV=0V (wait 0.16ms before step 4)
3a. Close SLMS and SLMS_LV for 1st channel of each 4-channel group (e.g. ch 1-4 for seg 1)
   and open Transient for these channels.  Use safe sequence for SLMS switches.
4. MI with SLMS (avg=64, need to wait 20us between samples)
5. repeat steps 3 and 4 for other set points to 100V
6. repeat steps 3 to 5 for 2nd, 3rd, and 4th channel in each group of 4
7. Set SLMS FV=-10mV for negative range (wait 6ms before step 4)
8. repeat steps 3 to 5 for negative range 0V and -100V

LTXC::DCVAPI::DiagStatus AT1x_CommonMode::Execute(const utl_IPinML& iPins)
returns DiagStatus
input : full pin list
*******************************************************************************/
LTXC::DCVAPI::DiagStatus AT1x_CommonMode::Execute(const utl_IPinML& iPins)
{
  int dcvModeInt(0);
  DiagSupportLib::GetTaskParameter("DcvMode", dcvModeInt, 0 /*default*/);
  DcvMode dcvMode((DcvMode)dcvModeInt);
  switch (dcvMode) {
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

      // use default cal for CMR 
      calData.useDefaults += AT1x::AT1xCalData::AT1x_CMR;
      LTXC::Core::Resource myRsrcsToTest1(calData.cmr.cmrr.getManagedRsrcs()); 
      LTXC::Core::HWContext::ResourcePusher pushit1(hwc, myRsrcsToTest1);
      calData.cmr.cmrr.writeDefaultsToHw(hwc);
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

void AT1x_CommonMode::TaskCleanup(const utl_IPinML& iPins)
{
  PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));

  AT1xDcvUtil::getInstance()->disconnectAll(iPins);
  VI.Disconnect(pins);
}
