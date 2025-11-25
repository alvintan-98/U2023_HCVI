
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
// Module: AT1x_TimingCal.cpp
//
// Purpose: 
//
// History:
//          06/07/2017 Anthony Thongkham  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////
#include <math.h>
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "AT1x_TimingCal.h"
#include "check/AT1x_Check_TestID_Registry.h"
#include "common/AT1x_Cal_Vrf_TestID_Registry.h"    // for AT1x_Cal_Vrf Registry
#include "core/testerbus/manager/InstrumentTable.h" // for InstrumentTable
#include "UnisonDlog.h"
#include "UTLDelayManager.h"
#include "support_lib/at1x_config_support/cal_data/at1xSi5338.h"
#include "support_lib/at1x_config_support/cal_applicator/AT1xCalApplicatorMrg.h"

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;
using namespace LTXC::AT1x;
using namespace LTXC::PHX_AT1x;
//using namespace LTXC::PHX_AT1x::SEG1::AT1x;
using LTXC::Cosmos::MicroSecDelay;

static UTL_DELAY_MANAGER*  viDelayManager = UTL_DELAY_MANAGER::GetDelayManager();

AT1x_TimingCal::AT1x_TimingCal()
{
  AT1xDcvUtil::getInstance()->getPerBoardFirstSegRsrcMap(perBoardFirstSegRsrcMap);
  riseTimeDlogId = 1;
  fallTimeDlogId = riseTimeDlogId + 10;
  avgRiseTimeDlogId = fallTimeDlogId + 10;
  avgFallTimeDlogId = avgRiseTimeDlogId + 10;
  avgRiseFallTimeDlogId = avgFallTimeDlogId + 10;
  maxRiseTimeDlogId = avgRiseFallTimeDlogId + 10;
  minRiseTimeDlogId = maxRiseTimeDlogId + 10;
  maxFallTimeDlogId = minRiseTimeDlogId + 10;
  minFallTimeDlogId = maxFallTimeDlogId + 10;
  vtermDlogId = minFallTimeDlogId + 10;
  vhighDlogId = vtermDlogId + 10;
  vlowDlogId = vhighDlogId + 10;
  loHiRiseDlogId = vlowDlogId + 10;
  hiLoFallDlogId = loHiRiseDlogId + 10;
  avgLoHiRiseDlogId = hiLoFallDlogId + 10;
  avgHiLoFallDlogId = avgLoHiRiseDlogId + 10;
}

bool AT1x_TimingCal::measVtermVhighVlow(
  utl_IPinML ifirstPinsAcrossAdcBanks,
  int slot,
  int segment,
  LTXC::Core::RegisterBus & regBus,
  std::map <int, double> & vLowPctRiseMap,
  std::map <int, double> & vMidPctRiseMap,
  std::map <int, double> & vHighPctRiseMap,
  std::map <int, double> & vLowPctFallMap,
  std::map <int, double> & vMidPctFallMap,
  std::map <int, double> & vHighPctFallMap
)
{
  bool status(true);
  bool logStatus(true);
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  AT1xDcvUtil *dcvUtil(AT1xDcvUtil::getInstance());

  // map <chan, voltage>
  std::map <int, double> vhighMap;
  std::map <int, double> vlowMap;

  // Cal/Vrf:
  // S3. Disable all except clk output (LB ID EPROM GPIO=0x7E) (wait 2.3ms before step 4)
  // S4. Enable Load Board Dig Term & force clk high (LB ID EPROM GPIO =0x7B) (wait 2.3ms before step 7)
  // S5. Connect Tref to FPGA (reg DBG_CALSW_STATE/TREF_CONNECT) (wait 0.65ms before step 15)
  //     Connected by default.
  // S6. Connect Dig path to Load Board for channels 1,9,...56 (WFMS, DIG) (wait 0.65ms before step 7)

  // disable all except clk output (LB ID EPROM GPIO = 0x7E)
  dcvUtil->connectLoadboard(ifirstPinsAcrossAdcBanks, segment, 0x7E);
  // enable load board dig term & force clk high (LB ID EPROM GPIO = 0x7B)
  dcvUtil->connectLoadboard(ifirstPinsAcrossAdcBanks, segment, 0x7B);
  // per board
  dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrcMap[slot],
    CALSW_TREF_CONNECT,
    CONNECT);

  // setup for Vterm
  dcvUtil->connectPhotoRly(ifirstPinsAcrossAdcBanks,
    CHSW_DIG | CHSW_WFMS,
    CONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  if (verbose & SWITCH_STATE_INFO)
    dcvUtil->displayAllRly(ifirstPinsAcrossAdcBanks, "TimingCal: before vtermMeas");

  // Cal/Vrf:
  // S7. Measure termination voltage 10 times with WFMS and average results
  MeasDataMap vtermMeasMap;
  dcvUtil->MeasureVSamples(
    ifirstPinsAcrossAdcBanks,
    vtermMeasMap,
    vtermExpect,
    avgCount);

  int pinIdx(0);
  for (utl_IPinMLIter pinItr = ifirstPinsAcrossAdcBanks.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
    int const chan(pinItr->GetBoardChannel());
    MeasData & vtermMeass(vtermMeasMap[pinIdx]);
    double vtermMeasSum(0.0);
    for (int measIdx(0); measIdx < avgCount; ++measIdx) {
      double vtermMeas(vtermMeass[measIdx]);
      if (TesterBusIf::isSimMode())
        vtermMeas = vtermExpect; 
      vtermMeasSum += vtermMeas;
      // Cal/Vrf:
      // S18. Have verbose mode to log all measured data for debug.
      if (verbose & AVG_DATA_SAMPLES) {
        logStatus = GenericDlog::DLog(
          /* testID   */ vtermDlogId,
          /* slot     */ slot,
          /* chan     */ chan+1,
          /* value    */ vtermMeas,
          /* expected */ vtermExpect,
          /* loLim    */ vtermLoLimit,
          /* hiLim    */ vtermHiLimit,
          /* scaling  */ DCV::DLOG_SCALE_AUTO,
          /* units    */ DCV::DLOG_UNIT_VOLT,
          /* comment  */ vtermDbgDlogMsg.str().c_str(),
          /* numDigits*/ DCV::DlogDefaultPrecision,
          /*          */ DCV::STDF_RATIO_LINEAR);
      }
    }
    double const vtermAvgMeas(vtermMeasSum / avgCount);
    logStatus = GenericDlog::DLog(
      /* testID   */ vtermDlogId,
      /* slot     */ slot,
      /* chan     */ chan+1,
      /* value    */ vtermAvgMeas,
      /* expected */ vtermExpect,
      /* loLim    */ vtermLoLimit,
      /* hiLim    */ vtermHiLimit,
      /* scaling  */ DCV::DLOG_SCALE_AUTO,
      /* units    */ DCV::DLOG_UNIT_VOLT,
      /* comment  */ vtermDlogMsg.str().c_str(),
      /* numDigits*/ DCV::DlogDefaultPrecision,
      /*          */ DCV::STDF_RATIO_LINEAR);
    status &= logStatus;
  } 

  // Cal/Vrf:
  // S8. Connect WFMS and Dig path to Load Board for channels 1,9,...56 (K_AC, WFMS, DIG) (wait 0.65ms
  //     before step 9)
  // setup for Vhigh
  dcvUtil->connectPhotoRly(ifirstPinsAcrossAdcBanks,
    CHSW_DIG | CHSW_WFMS,
    DISCONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  dcvUtil->connectMechaRly(ifirstPinsAcrossAdcBanks, CHSW_K_AC, CONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  dcvUtil->connectPhotoRly(ifirstPinsAcrossAdcBanks,
    CHSW_DIG | CHSW_WFMS,
    CONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  if (verbose & SWITCH_STATE_INFO)
    dcvUtil->displayAllRly(ifirstPinsAcrossAdcBanks, "TimingCal: before vhighMeas");

  // Cal/Vrf:
  // S9. Measure Vhigh 10 times with WFMS and average results (8ch-board uses expected value, need to
  //     use measurement for 64ch)
  MeasDataMap vhighMeasMap;
  dcvUtil->MeasureVSamples(
    ifirstPinsAcrossAdcBanks,
    vhighMeasMap,
    vhighExpect,
    avgCount);

  pinIdx = 0;
  for (utl_IPinMLIter pinItr = ifirstPinsAcrossAdcBanks.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
    int const chan(pinItr->GetBoardChannel());
    MeasData & vhighMeass(vhighMeasMap[pinIdx]);
    double vhighMeasSum(0.0);
    for (int measIdx(0); measIdx < avgCount; ++measIdx) {
      double vhighMeas(vhighMeass[measIdx]);
      if (TesterBusIf::isSimMode())
        vhighMeas = vhighExpect;
      vhighMeasSum += vhighMeas;
      // Cal/Vrf:
      // S18. Have verbose mode to log all measured data for debug.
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

  // Cal/Vrf:
  // S10. Force clk low (LB ID EPROM GPIO =0x73) (wait 0.65ms before step 11)
  // setup for Vlow
  // force clk low (LB ID EPROM GPIO = 0x73)
  dcvUtil->connectLoadboard(ifirstPinsAcrossAdcBanks, segment, 0x73);
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  if (verbose & SWITCH_STATE_INFO)
    dcvUtil->displayAllRly(ifirstPinsAcrossAdcBanks, "TimingCal: before vlowMeas");

  // Cal/Vrf:
  // S11. Measure Vlow 10 times with WFMS and average results (8ch-board uses expected value, need to
  //      use measurement for 64ch)
  MeasDataMap vlowMeasMap;
  dcvUtil->MeasureVSamples(
    ifirstPinsAcrossAdcBanks,
    vlowMeasMap,
    vlowExpect,
    avgCount);

  pinIdx = 0;
  for (utl_IPinMLIter pinItr = ifirstPinsAcrossAdcBanks.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
    int const chan(pinItr->GetBoardChannel());
    MeasData & vlowMeass(vlowMeasMap[pinIdx]);
    double vlowMeasSum(0.0);
    for (int measIdx(0); measIdx < avgCount; ++measIdx) {
      double vlowMeas(vlowMeass[measIdx]);
      if (TesterBusIf::isSimMode())
        vlowMeas = vlowExpect;
      vlowMeasSum += vlowMeas;
      // Cal/Vrf:
      // S18. Have verbose mode to log all measured data for debug.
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
  for (utl_IPinMLIter pinItr = ifirstPinsAcrossAdcBanks.Begin(); !pinItr.End(); ++pinItr) {
    int const chan(pinItr->GetBoardChannel());
    double const vhigh(vhighMap[chan]);
    double const vlow(vlowMap[chan]);
    vLowPctRiseMap[chan]  = vlow + vtermLowPctRise  * (vhigh - vlow); // low % rise point
    vMidPctRiseMap[chan]  = vlow + vtermMidPctRise  * (vhigh - vlow); // mid % rise point
    vHighPctRiseMap[chan] = vlow + vtermHighPctRise * (vhigh - vlow); // high % rise point
    vLowPctFallMap[chan]  = vlow + vtermLowPctFall  * (vhigh - vlow); // low % fall point
    vMidPctFallMap[chan]  = vlow + vtermMidPctFall  * (vhigh - vlow); // mid % fall point
    vHighPctFallMap[chan] = vlow + vtermHighPctFall * (vhigh - vlow); // high % fall point
  }
  dcvUtil->connectPhotoRly(ifirstPinsAcrossAdcBanks,
    CHSW_DIG | CHSW_WFMS,
    DISCONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  dcvUtil->connectMechaRly(ifirstPinsAcrossAdcBanks, CHSW_K_AC, DISCONNECT);
  reg.setRegisterBus( regBus );
  hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

  return status;
}

bool AT1x_TimingCal::runtest(const utl_IPinML& iPins, DcvMode dcvMode)
{
  bool status(true);
  bool logStatus(true);

  PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
  AT1xDcvUtil *dcvUtil(AT1xDcvUtil::getInstance());

  DiagSupportLib::GetCharParameter("Verbose", verbose);
  DiagSupportLib::GetCharParameter("Samples", samples);
  DiagSupportLib::GetCharParameter("AvgCount", avgCount);
  DiagSupportLib::GetCharParameter("PhaseShiftCount", phaseShiftCount);
  DiagSupportLib::GetCharParameter("Resolution", resolution);
  DiagSupportLib::GetCharParameter("RiseTimeExpect", riseTimeExpect);
  DiagSupportLib::GetCharParameter("FallTimeExpect", fallTimeExpect);
  DiagSupportLib::GetCharParameter("AvgBaseLimit", avgBaseLimit);
  DiagSupportLib::GetCharParameter("MaxMinBaseLimit", maxMinBaseLimit);
  DiagSupportLib::GetCharParameter("VtermExpect", vtermExpect);
  DiagSupportLib::GetCharParameter("VhighExpect", vhighExpect);
  DiagSupportLib::GetCharParameter("VlowExpect", vlowExpect);
  DiagSupportLib::GetCharParameter("VtermBaseLimit", vtermBaseLimit);
  DiagSupportLib::GetCharParameter("VhighBaseLimit", vhighBaseLimit);
  DiagSupportLib::GetCharParameter("VlowBaseLimit", vlowBaseLimit);
  DiagSupportLib::GetCharParameter("VtermLowPctRise", vtermLowPctRise);
  DiagSupportLib::GetCharParameter("VtermMidPctRise", vtermMidPctRise);
  DiagSupportLib::GetCharParameter("VtermHighPctRise", vtermHighPctRise);
  DiagSupportLib::GetCharParameter("VtermLowPctFall", vtermLowPctFall);
  DiagSupportLib::GetCharParameter("VtermMidPctFall", vtermMidPctFall);
  DiagSupportLib::GetCharParameter("VtermHighPctFall", vtermHighPctFall);

  dcvUtil->parseCommaSepString("T_ch2tref_tcRiseOffset", t_ch2tref_tcRiseOffsets);
  dcvUtil->parseCommaSepString("T_ch2tref_tcFallOffset", t_ch2tref_tcFallOffsets);

  riseTimeLoLimit = riseTimeExpect - avgBaseLimit;
  riseTimeHiLimit = riseTimeExpect + avgBaseLimit;
  fallTimeLoLimit = fallTimeExpect - avgBaseLimit;
  fallTimeHiLimit = fallTimeExpect + avgBaseLimit;
  avgTimeExpect   = (riseTimeExpect  + fallTimeExpect)  / 2;
  avgTimeLoLimit  = (riseTimeLoLimit + fallTimeLoLimit) / 2;
  avgTimeHiLimit  = (riseTimeHiLimit + fallTimeHiLimit) / 2;
  maxMinRiseTimeLoLimit = riseTimeExpect - maxMinBaseLimit;
  maxMinRiseTimeHiLimit = riseTimeExpect + maxMinBaseLimit;
  maxMinFallTimeLoLimit = fallTimeExpect - maxMinBaseLimit;
  maxMinFallTimeHiLimit = fallTimeExpect + maxMinBaseLimit;
  vtermHiLimit = vtermExpect + vtermBaseLimit;
  vtermLoLimit = vtermExpect - vtermBaseLimit;
  vhighHiLimit = vhighExpect + vhighBaseLimit;
  vhighLoLimit = vhighExpect - vhighBaseLimit;
  vlowHiLimit  = vlowExpect  + vlowBaseLimit;
  vlowLoLimit  = vlowExpect  - vlowBaseLimit;

  DiagSupportLib::GetTaskLimits("LoHiRise", loHiRiseExpect, loHiRiseLoLimit, loHiRiseHiLimit, 1e-9, 0e-9, 5e-9);
  DiagSupportLib::GetTaskLimits("HiLoFall", hiLoFallExpect, hiLoFallLoLimit, hiLoFallHiLimit, 1e-9, 0e-9, 5e-9);

  riseTimeDlogMsg.str("");
  riseTimeDbgDlogMsg.str("");
  fallTimeDlogMsg.str("");
  fallTimeDbgDlogMsg.str("");
  avgRiseTimeDlogMsg.str("");
  avgFallTimeDlogMsg.str("");
  avgRiseFallTimeDlogMsg.str("");
  maxRiseTimeDlogMsg.str("");
  minRiseTimeDlogMsg.str("");
  maxFallTimeDlogMsg.str("");
  minFallTimeDlogMsg.str("");
  vtermDbgDlogMsg.str("");
  vtermDlogMsg.str("");
  vhighDbgDlogMsg.str("");
  vhighDlogMsg.str("");
  vlowDbgDlogMsg.str("");
  vlowDlogMsg.str("");
  loHiRiseDbgDlogMsg.str("");
  loHiRiseDlogMsg.str("");
  hiLoFallDbgDlogMsg.str("");
  hiLoFallDlogMsg.str("");
  avgLoHiRiseDlogMsg.str("");
  avgHiLoFallDlogMsg.str("");

  riseTimeDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Rising Edge at each time pt";
  riseTimeDbgDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Rising Edge at each time pt Dbg";
  fallTimeDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Falling Edge at each time pt";
  fallTimeDbgDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Falling Edge at each time pt Dbg";
  avgRiseTimeDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", avg of Rising Edge";
  avgFallTimeDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", avg of Falling Edge";
  avgRiseFallTimeDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", avg of Rising & Falling Edges";
  maxRiseTimeDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", max of Rising Edge";
  minRiseTimeDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", min of Rising Edge";
  maxFallTimeDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", max of Falling Edge";
  minFallTimeDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", min of Falling Edge";
  vtermDbgDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Digital Vterm dbg";
  vtermDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Digital Vterm";
  vhighDbgDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Vhigh dbg";
  vhighDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Vhigh";
  vlowDbgDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Vlow dbg";
  vlowDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Vlow";
  loHiRiseDbgDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", 20% to 60% Rise Time dbg";
  loHiRiseDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", 20% to 60% Rise Time";
  hiLoFallDbgDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", 80% to 40% Fall Time dbg";
  hiLoFallDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", 80% to 40% Fall Time";
  avgLoHiRiseDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", avg of 20% to 60% Rise Time";
  avgHiLoFallDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", avg of 80% to 40% Fall Time";

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().enableLog();

  int const numOfAdcBanks(PHX_AT1x::NUM_SEGMENTS * 2);
  int const numOfChanPerBank(MAX_RESOURCES_PER_BOARD/numOfAdcBanks);

  const unsigned seg1(1);
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  int segment(1);
  if (LTXC::Core::TesterBusIf().getSystemTypeName() == "VTAP")
    segment = 2;

  dcvUtil->disconnectAll(iPins);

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

      // Cal/Vrf:
      // S2. Enable Load Board Clk&Power (reg DBG_CALSW_STATE/LOADBOARD_CLK_PWR_ENA) (wait 2.3ms before step 7)
      dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrcMap[slot],
        CALSW_LOADBOARD_CLK_PWR_ENA,
        CONNECT);

      utl_IPinML ifirstPinsAcrossAdcBanks;
      PinML firstPinsAcrossAdcBanks;
      dcvUtil->getFirstPinsAcrossAdcBanks(iPinsPerSlot, ifirstPinsAcrossAdcBanks, firstPinsAcrossAdcBanks);
      if (ifirstPinsAcrossAdcBanks.GetNumPins() == 0)
        continue;

      // map <chan, thresholdPercent>
      std::map <int, double> vLowPctRiseMap;
      std::map <int, double> vMidPctRiseMap;
      std::map <int, double> vHighPctRiseMap;
      std::map <int, double> vLowPctFallMap;
      std::map <int, double> vMidPctFallMap;
      std::map <int, double> vHighPctFallMap;
      measVtermVhighVlow(
        ifirstPinsAcrossAdcBanks,
        slot,
        segment,
        regBus,
        vLowPctRiseMap,
        vMidPctRiseMap,
        vHighPctRiseMap,
        vLowPctFallMap,
        vMidPctFallMap,
        vHighPctFallMap
      );

      // Cal/Vrf:
      // S8. Connect WFMS and Dig path to Load Board for channels 1,9,...56 (K_AC, WFMS, DIG) (wait 0.65ms
      //     before step 9)
      // S12. Unforce clk output (LB ID EPROM GPIO =0x7F) (wait 0.65ms before step 15)
      // unforce clk output (LB ID EPROM GPIO = 0x7F)
      dcvUtil->connectLoadboard(ifirstPinsAcrossAdcBanks, segment, 0x7F);
      // per board
      dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrcMap[slot],
        CALSW_TREF_CONNECT,
        CONNECT);

      dcvUtil->connectMechaRly(ifirstPinsAcrossAdcBanks, CHSW_K_AC, CONNECT);
      reg.setRegisterBus( regBus );
      hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

      dcvUtil->connectPhotoRly(ifirstPinsAcrossAdcBanks,
        CHSW_DIG | CHSW_WFMS,
        CONNECT);
        reg.setRegisterBus( regBus );
      hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

      // rise data
      MeasDataMap riseDataMap;
      MeasDataMap maxRiseDataMap;
      MeasDataMap minRiseDataMap;
      MeasDataMap loHiRiseDataMap;

      // fall data
      MeasDataMap fallDataMap;
      MeasDataMap maxFallDataMap;
      MeasDataMap minFallDataMap;
      MeasDataMap hiLoFallDataMap;

      // Cal/Vrf:
      // S13. Set WFMS thresholds to 20%/50%/80% of measured Vhigh and Vlow (reg WF_RISE_LEVEL_LOW/MID/HIGH
      //      and WF_FALL_LEVEL_LOW/MID/HIGH)
      // S14. Set WFMS Acquire to 1000 samples 1ns resolution
      std::set<int> firstChanAcrossAdcSet;
      std::set<int> badChanSet;
      for (int phaseShiftIdx(0); phaseShiftIdx < phaseShiftCount; ++phaseShiftIdx) {
        // setup Levels
        UTL::PinML goodFirstPinsAcrossAdcBanks;
        for (utl_IPinMLIter pinItr = ifirstPinsAcrossAdcBanks.Begin(); !pinItr.End(); ++pinItr) {
          int const chan(pinItr->GetBoardChannel());
          firstChanAcrossAdcSet.insert(chan);
          PinM pinM(UTL_GetPinMFromPgid((*pinItr).GetPgid()));
          if ((vHighPctRiseMap[chan] > vMidPctRiseMap[chan] && vMidPctRiseMap[chan] > vLowPctRiseMap[chan]) &&
              (vHighPctFallMap[chan] > vMidPctFallMap[chan] && vMidPctFallMap[chan] > vLowPctFallMap[chan])) {
            TMULevelStruct riseLevels(1, vHighPctRiseMap[chan], vMidPctRiseMap[chan], vLowPctRiseMap[chan]);
            TMULevelStruct fallLevels(1, vHighPctFallMap[chan], vMidPctFallMap[chan], vLowPctFallMap[chan]);
            double const period(resolution*samples);
            TMU.SetupWaveformMeasure(
              pinM,
              TMU_MEASURE_SE,
              riseLevels,
              fallLevels,
              period,
              resolution,
              TMU_WAVEFORM_REPETITIVE,
              1);
            goodFirstPinsAcrossAdcBanks += pinM;
          } else {
            if (phaseShiftIdx == 0) {
              badChanSet.insert(chan);
              std::cout << "Warning: skip rise/fail measurement and related tests on channel (" << (chan+1)
                << ") on slot (" << slot << ") because the amplitude is too low."
                << std::endl;
            }
          }
        }
        utl_IPinML iGoodFirstPinsAcrossAdcBanks(UTL_GetInternalPinML(goodFirstPinsAcrossAdcBanks));

        if (verbose & SWITCH_STATE_INFO)
          dcvUtil->displayAllRly(ifirstPinsAcrossAdcBanks, "TimingCal: before ReadMeasureDelayAverage");

        std::map <int, double> maxRiseTimeVal;
        std::map <int, double> minRiseTimeVal;
        std::map <int, double> maxFallTimeVal;
        std::map <int, double> minFallTimeVal;

        std::map <int, double> riseTimeMeasSum;
        std::map <int, double> fallTimeMeasSum;
        std::map <int, double> loHiRiseSum;
        std::map <int, double> hiLoFallSum;
        bool isFirstMeas(true);
        for (int avgIdx(0); avgIdx < avgCount; ++avgIdx) {

          // Cal/Vrf:
          // S15. Trigger Acquisition and Measure offset from WFMS Rise to Tref Rise (50% crossing) 10 times,
          //      average result, and same for WFMS Fall to Tref Fall. If any measurement (before averaging)
          //      is > 0.5us, we should interpret this as the Tref edge wrapped around while the WFMS edge did not.
          //      To correct the situation, we should subtract 1us from the result.  Similarly, if any measurement
          //      is < -0.5us, we should add 1us to the result.  Also measure 20%/80% rise/fall times, average result.
          TMU.Start(goodFirstPinsAcrossAdcBanks); // To read rise/fall time measurement average result
          TMU.Wait(goodFirstPinsAcrossAdcBanks);

          // To read rise time measurement average result
          FloatM1D riseTimeMeasM1D;
          TMU.ReadMeasureDelayAverage(
            goodFirstPinsAcrossAdcBanks,
            TMU_RISING_EDGE,
            TMU_CMP_REF_PIN,
            TMU_RISING_EDGE,
            TMU_CMP_MID,
            UTL_VOID,
            riseTimeMeasM1D,
            UTL_VOID);
          // To read fall time measurement average result
          FloatM1D fallTimeMeasM1D;
          TMU.ReadMeasureDelayAverage(
            goodFirstPinsAcrossAdcBanks,
            TMU_FALLING_EDGE,
            TMU_CMP_REF_PIN,
            TMU_FALLING_EDGE,
            TMU_CMP_MID,
            UTL_VOID,
            fallTimeMeasM1D,
            UTL_VOID);
          FloatM1D loHiRiseM1D;
          TMU.ReadMeasureRiseTimeAverage(goodFirstPinsAcrossAdcBanks, TMU_CMP_LOW, TMU_CMP_HIGH, loHiRiseM1D, UTL_VOID);
          FloatM1D hiLoFallM1D;
          TMU.ReadMeasureFallTimeAverage(goodFirstPinsAcrossAdcBanks, TMU_CMP_HIGH, TMU_CMP_LOW, hiLoFallM1D, UTL_VOID);

          int pinIdx(0);
          for (utl_IPinMLIter pinItr = iGoodFirstPinsAcrossAdcBanks.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
            int const chan(pinItr->GetBoardChannel());

            double riseTimeMeas(riseTimeMeasM1D[SITE_1][pinIdx]);
            double fallTimeMeas(fallTimeMeasM1D[SITE_1][pinIdx]);
            double loHiRise(loHiRiseM1D[SITE_1][pinIdx]);
            double hiLoFall(hiLoFallM1D[SITE_1][pinIdx]);
            // adjust for the wrapped around
            if (riseTimeMeas > HALF_WRAP_PERIOD)
              riseTimeMeas -= WRAP_PERIOD;
            else if (riseTimeMeas < -HALF_WRAP_PERIOD)
              riseTimeMeas += WRAP_PERIOD;
            if (fallTimeMeas > HALF_WRAP_PERIOD)
              fallTimeMeas -= WRAP_PERIOD;
            else if (fallTimeMeas < -HALF_WRAP_PERIOD)
              fallTimeMeas += WRAP_PERIOD;
            if (loHiRise > HALF_WRAP_PERIOD)
              loHiRise -= WRAP_PERIOD;
            else if (loHiRise < -HALF_WRAP_PERIOD)
              loHiRise += WRAP_PERIOD;
            if (hiLoFall > HALF_WRAP_PERIOD)
              hiLoFall -= WRAP_PERIOD;
            else if (hiLoFall < -HALF_WRAP_PERIOD)
              hiLoFall += WRAP_PERIOD;

            if (dcvMode == verify) {
              double const t_dutdrv(calData.timingCal.t_ch2tref_tc.getElement()[chan].getDArray()[0]);
              riseTimeMeas -= t_dutdrv;
              fallTimeMeas -= t_dutdrv;
            }
            if (TesterBusIf::isSimMode()) {
              riseTimeMeas = riseTimeExpect;
              fallTimeMeas = fallTimeExpect;
              loHiRise = loHiRiseExpect;
              hiLoFall = hiLoFallExpect;
            }
            riseTimeMeasSum[chan] += riseTimeMeas;
            fallTimeMeasSum[chan] += fallTimeMeas;
            loHiRiseSum[chan] += loHiRise;
            hiLoFallSum[chan] += hiLoFall;
            if (isFirstMeas) {
              maxRiseTimeVal[chan] = riseTimeMeas;
              minRiseTimeVal[chan] = riseTimeMeas;
              maxFallTimeVal[chan] = fallTimeMeas;
              minFallTimeVal[chan] = fallTimeMeas;
              isFirstMeas = false;
            } else {
              if (maxRiseTimeVal[chan] < riseTimeMeas)
                maxRiseTimeVal[chan] = riseTimeMeas;
              if (minRiseTimeVal[chan] > riseTimeMeas)
                minRiseTimeVal[chan] = riseTimeMeas;
              if (maxFallTimeVal[chan] < fallTimeMeas)
                maxFallTimeVal[chan] = fallTimeMeas;
              if (minFallTimeVal[chan] > fallTimeMeas)
                minFallTimeVal[chan] = fallTimeMeas;
            }

            // Cal/Vrf:
            // S18. Have verbose mode to log all measured data for debug.
            if (verbose & AVG_DATA_SAMPLES) {
              GenericDlog::DLog(
                /* testID   */ riseTimeDlogId,
                /* slot     */ slot,
                /* chan     */ chan+1,
                /* value    */ riseTimeMeas,
                /* expected */ riseTimeExpect,
                /* loLim    */ riseTimeLoLimit,
                /* hiLim    */ riseTimeHiLimit,
                /* scaling  */ DCV::DLOG_SCALE_NANO,
                /* units    */ DCV::DLOG_UNIT_SEC,
                /* comment  */ riseTimeDbgDlogMsg.str().c_str(),
                /* numDigits*/ 10, //DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);

              GenericDlog::DLog(
                /* testID   */ fallTimeDlogId,
                /* slot     */ slot,
                /* chan     */ chan+1,
                /* value    */ fallTimeMeas,
                /* expected */ fallTimeExpect,
                /* loLim    */ fallTimeLoLimit,
                /* hiLim    */ fallTimeHiLimit,
                /* scaling  */ DCV::DLOG_SCALE_NANO,
                /* units    */ DCV::DLOG_UNIT_SEC,
                /* comment  */ fallTimeDbgDlogMsg.str().c_str(),
                /* numDigits*/ 10, //DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);

              GenericDlog::DLog(
                /* testID   */ loHiRiseDlogId,
                /* slot     */ slot,
                /* chan     */ chan+1,
                /* value    */ loHiRise,
                /* expected */ loHiRiseExpect,
                /* loLim    */ loHiRiseLoLimit,
                /* hiLim    */ loHiRiseHiLimit,
                /* scaling  */ DCV::DLOG_SCALE_NANO,
                /* units    */ DCV::DLOG_UNIT_SEC,
                /* comment  */ loHiRiseDbgDlogMsg.str().c_str(),
                /* numDigits*/ 10, //DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);
                
              GenericDlog::DLog(
                /* testID   */ hiLoFallDlogId,
                /* slot     */ slot,
                /* chan     */ chan+1,
                /* value    */ hiLoFall,
                /* expected */ hiLoFallExpect,
                /* loLim    */ hiLoFallLoLimit,
                /* hiLim    */ hiLoFallHiLimit,
                /* scaling  */ DCV::DLOG_SCALE_NANO,
                /* units    */ DCV::DLOG_UNIT_SEC,
                /* comment  */ hiLoFallDbgDlogMsg.str().c_str(),
                /* numDigits*/ 10, //DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);
            }
          }
        }
        for (utl_IPinMLIter pinItr = iGoodFirstPinsAcrossAdcBanks.Begin(); !pinItr.End(); ++pinItr) {
          int const chan(pinItr->GetBoardChannel());

          double const riseTimeVal(riseTimeMeasSum[chan] / avgCount);
          double const fallTimeVal(fallTimeMeasSum[chan] / avgCount);
          double const loHiRiseVal(loHiRiseSum[chan] / avgCount);
          double const hiLoFallVal(hiLoFallSum[chan] / avgCount);

          // store the rise value
          riseDataMap[chan].push_back(riseTimeVal);
          maxRiseDataMap[chan].push_back(maxRiseTimeVal[chan]);
          minRiseDataMap[chan].push_back(minRiseTimeVal[chan]);
          loHiRiseDataMap[chan].push_back(loHiRiseVal);

          // store the fall value
          fallDataMap[chan].push_back(fallTimeVal);
          maxFallDataMap[chan].push_back(maxFallTimeVal[chan]);
          minFallDataMap[chan].push_back(minFallTimeVal[chan]);
          hiLoFallDataMap[chan].push_back(hiLoFallVal);
 
          // Cal/Vrf:
          // S18. Have verbose mode to log all measured data for debug.
          if (verbose & SUPPORT_INFO) {              
            logStatus = GenericDlog::DLog(
              /* testID   */ riseTimeDlogId,
              /* slot     */ slot,
              /* chan     */ chan+1,
              /* value    */ riseTimeVal,
              /* expected */ riseTimeExpect,
              /* loLim    */ riseTimeLoLimit,
              /* hiLim    */ riseTimeHiLimit,
              /* scaling  */ DCV::DLOG_SCALE_NANO,
              /* units    */ DCV::DLOG_UNIT_SEC,
              /* comment  */ riseTimeDlogMsg.str().c_str(),
              /* numDigits*/ 10, //DCV::DlogDefaultPrecision,
              /*          */ DCV::STDF_RATIO_LINEAR);
            status &= logStatus;

            logStatus = GenericDlog::DLog(
              /* testID   */ fallTimeDlogId,
              /* slot     */ slot,
              /* chan     */ chan+1,
              /* value    */ fallTimeVal,
              /* expected */ fallTimeExpect,
              /* loLim    */ fallTimeLoLimit,
              /* hiLim    */ fallTimeHiLimit,
              /* scaling  */ DCV::DLOG_SCALE_NANO,
              /* units    */ DCV::DLOG_UNIT_SEC,
              /* comment  */ fallTimeDlogMsg.str().c_str(),
              /* numDigits*/ 10, //DCV::DlogDefaultPrecision,
              /*          */ DCV::STDF_RATIO_LINEAR);
            status &= logStatus;

            logStatus = GenericDlog::DLog(
              /* testID   */ loHiRiseDlogId,
              /* slot     */ slot,
              /* chan     */ chan+1,
              /* value    */ loHiRiseVal,
              /* expected */ loHiRiseExpect,
              /* loLim    */ loHiRiseLoLimit,
              /* hiLim    */ loHiRiseHiLimit,
              /* scaling  */ DCV::DLOG_SCALE_NANO,
              /* units    */ DCV::DLOG_UNIT_SEC,
              /* comment  */ loHiRiseDlogMsg.str().c_str(),
              /* numDigits*/ 10, //DCV::DlogDefaultPrecision,
              /*          */ DCV::STDF_RATIO_LINEAR);
            status &= logStatus;

            logStatus = GenericDlog::DLog(
              /* testID   */ hiLoFallDlogId,
              /* slot     */ slot,
              /* chan     */ chan+1,
              /* value    */ hiLoFallVal,
              /* expected */ hiLoFallExpect,
              /* loLim    */ hiLoFallLoLimit,
              /* hiLim    */ hiLoFallHiLimit,
              /* scaling  */ DCV::DLOG_SCALE_NANO,
              /* units    */ DCV::DLOG_UNIT_SEC,
              /* comment  */ hiLoFallDlogMsg.str().c_str(),
              /* numDigits*/ 10, //DCV::DlogDefaultPrecision,
              /*          */ DCV::STDF_RATIO_LINEAR);
            status &= logStatus;
          }
        }

        // Cal/Vrf:
        // S16. Increment Cal Clock phase by 100ps using I2C write (write clk chip Si5338 I2C poke decimal 74
        //      to address 0x12), Repeat steps 15-16 , increment again, etc until 10 sets of data over 1ns
        //      have been collected.
        // phase shift 100 ps forward each loop
        Si5338(regBus).poke(74, 0x12);
        LTXC::Cosmos::MicroSecDelay(350e3).wait();
      }

      // Cal/Vrf:
      // S20. Disconnect WFMS and Dig path to Load Board for channels 1,9,...56 (K_AC, WFMS, DIG)
      //      (wait 0.65ms before exiting)
      dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrcMap[slot],
        CALSW_TREF_CONNECT,
        DISCONNECT);
      dcvUtil->connectPhotoRly(ifirstPinsAcrossAdcBanks,
        CHSW_DIG | CHSW_WFMS,
        DISCONNECT);
      reg.setRegisterBus( regBus );
      hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

      dcvUtil->connectMechaRly(ifirstPinsAcrossAdcBanks, CHSW_K_AC, DISCONNECT);
      reg.setRegisterBus( regBus );
      hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

      // Cal/Vrf:
      // S19. Decrement Cal Clock phase back by 9 steps of 100ps (write clk chip Si5338 I2C poke
      //      decimal 74 to address 0x13).
      // phase shift 100 ps backward for 10 times
      for (int phaseShiftIdx(0); phaseShiftIdx < phaseShiftCount; ++phaseShiftIdx) {
        Si5338(regBus).poke(74, 0x13);
        LTXC::Cosmos::MicroSecDelay(350e3).wait();
      }

      // Cal/Vrf:
      // S17. Datalog average rise and fall results separately and then together. Since we have only 1 cal
      //      number, use average of Rise and Fall offset, and store in cal table under "T_ch2tref_tc",
      //      unique value for each pin. 
      // process data for all channels

      std::map <int, utl_IPinML> iPinsPerAdcBankMap;
      std::map <int, PinML> pinsPerAdcBankMap;
      dcvUtil->getPinsPerAdcBankMap(iPinsPerSlot, iPinsPerAdcBankMap, pinsPerAdcBankMap);

      for (int bankIdx = 0; bankIdx < numOfAdcBanks; ++bankIdx) {
        bool foundFirstChanOfBank(false);
        double riseTimeFirstChan(0.0);
        double maxRiseTimeFirstChan(0.0);
        double minRiseTimeFirstChan(0.0);
        double fallTimeFirstChan(0.0);
        double maxFallTimeFirstChan(0.0);
        double minFallTimeFirstChan(0.0);
        double avgRiseTimeVal(0.0);
        double maxRise(0.0);
        double minRise(0.0);
        double avgFallTimeVal(0.0);
        double maxFall(0.0);
        double minFall(0.0);
        double avgLoHiRiseVal(0.0);
        double avgHiLoFallVal(0.0);
        for (utl_IPinMLIter pinItr = iPinsPerAdcBankMap[bankIdx].Begin(); !pinItr.End(); ++pinItr) {
          int const chan(pinItr->GetBoardChannel());
          std::set<int>::iterator foundFirstChanAcrossAdcItr(firstChanAcrossAdcSet.find(chan));
          bool const isFoundFirstChanAcrossAdc(foundFirstChanAcrossAdcItr != firstChanAcrossAdcSet.end());

          std::set<int>::iterator foundBadChanItr(badChanSet.find(chan));
          bool const isFoundBadChan(foundBadChanItr != badChanSet.end());

          PinM pinM(UTL_GetPinMFromPgid((*pinItr).GetPgid()));
          utl_IPinML iPin = UTL_GetInternalPinML(pinM);
          bool isFirstChanOfBank((chan % numOfChanPerBank) == 0);
          if (!foundFirstChanOfBank) {
            if (!isFirstChanOfBank)
              break; // if first chan of bank is not selected, skip the whole bank
            foundFirstChanOfBank = true;
          }
          if (isFirstChanOfBank) { // first channel of a bank (group of 8 channels)
            double sumRise(0.0);
            double sumFall(0.0);
            double sumLoHiRise(0.0);
            double sumHiLoFall(0.0);
            bool isFirstLoop(true);
            int numOfMeas(0);

            MeasData & riseTimeVals(riseDataMap[chan]);
            MeasData & maxRiseTimeVals(maxRiseDataMap[chan]);
            MeasData & minRiseTimeVals(minRiseDataMap[chan]);
            MeasData & loHiRiseTimeVals(loHiRiseDataMap[chan]);

            MeasData & fallTimeVals(fallDataMap[chan]);
            MeasData & maxFallTimeVals(maxFallDataMap[chan]);
            MeasData & minFallTimeVals(minFallDataMap[chan]);
            MeasData & hiLoFallTimeVals(hiLoFallDataMap[chan]);

            MeasData::iterator riseItr(riseTimeVals.begin());
            MeasData::iterator maxRiseItr(maxRiseTimeVals.begin());
            MeasData::iterator minRiseItr(minRiseTimeVals.begin());
            MeasData::iterator loHiRiseItr(loHiRiseTimeVals.begin());
            MeasData::iterator fallItr(fallTimeVals.begin());
            MeasData::iterator maxFallItr(maxFallTimeVals.begin());
            MeasData::iterator minFallItr(minFallTimeVals.begin());
            MeasData::iterator hiLoFallItr(hiLoFallTimeVals.begin());
            for (;
              riseItr     != riseTimeVals.end()     &&
              maxRiseItr  != maxRiseTimeVals.end()  &&
              minRiseItr  != minRiseTimeVals.end()  &&
              loHiRiseItr != loHiRiseTimeVals.end() &&
              fallItr     != fallTimeVals.end()     &&
              maxFallItr  != fallTimeVals.end()  &&
              minFallItr  != minFallTimeVals.end()  &&
              hiLoFallItr != hiLoFallTimeVals.end();
              ++riseItr, ++maxRiseItr, ++minRiseItr, ++loHiRiseItr, ++fallItr, ++maxFallItr, ++minFallItr, ++hiLoFallItr, ++numOfMeas)
            {
              sumRise += *riseItr;
              sumFall += *fallItr;
              sumLoHiRise += *loHiRiseItr;
              sumHiLoFall += *hiLoFallItr;
              if (isFirstLoop) {
                maxRise = *maxRiseItr;
                minRise = *minRiseItr;
                maxFall = *maxFallItr;
                minFall = *minFallItr;
                isFirstLoop = false;
              } else {
                if (maxRise < *maxRiseItr)
                  maxRise = *maxRiseItr;
                if (minRise > *minRiseItr)
                  minRise = *minRiseItr;
                if (maxFall < *maxFallItr)
                  maxFall = *maxFallItr;
                if (minFall > *minFallItr)
                  minFall = *minFallItr;
              }
            }
            maxRiseTimeFirstChan = maxRise;
            minRiseTimeFirstChan = minRise;
            maxFallTimeFirstChan = maxFall;
            minFallTimeFirstChan = minFall;
            avgRiseTimeVal = riseTimeFirstChan = sumRise/numOfMeas;
            avgFallTimeVal = fallTimeFirstChan = sumFall/numOfMeas;
            avgLoHiRiseVal = sumLoHiRise/numOfMeas;
            avgHiLoFallVal = sumHiLoFall/numOfMeas;
          } else { // other channels
            avgRiseTimeVal    = riseTimeFirstChan    + t_ch2tref_tcRiseOffsets[chan];
            avgFallTimeVal    = fallTimeFirstChan    + t_ch2tref_tcFallOffsets[chan];
            maxRise = maxRiseTimeFirstChan + t_ch2tref_tcRiseOffsets[chan];
            minRise = minRiseTimeFirstChan + t_ch2tref_tcRiseOffsets[chan];
            
            maxFall = maxFallTimeFirstChan + t_ch2tref_tcFallOffsets[chan];
            minFall = minFallTimeFirstChan + t_ch2tref_tcFallOffsets[chan];
          }
          double const avgTimeVal((avgRiseTimeVal + avgFallTimeVal) / 2);
       
          if (dcvMode == verify || (dcvMode == calibrate && isFoundFirstChanAcrossAdc)) { 
            logStatus = GenericDlog::DLog(
              /* testID   */ avgRiseTimeDlogId,
              /* slot     */ slot,
              /* chan     */ chan+1,
              /* value    */ avgRiseTimeVal,
              /* expected */ riseTimeExpect,
              /* loLim    */ riseTimeLoLimit,
              /* hiLim    */ riseTimeHiLimit,
              /* scaling  */ DCV::DLOG_SCALE_NANO,
              /* units    */ DCV::DLOG_UNIT_SEC,
              /* comment  */ avgRiseTimeDlogMsg.str().c_str(),
              /* numDigits*/ 10, //DCV::DlogDefaultPrecision,
              /*          */ DCV::STDF_RATIO_LINEAR);
            status &= logStatus;

            logStatus = GenericDlog::DLog(
              /* testID   */ avgFallTimeDlogId,
              /* slot     */ slot,
              /* chan     */ chan+1,
              /* value    */ avgFallTimeVal,
              /* expected */ fallTimeExpect,
              /* loLim    */ fallTimeLoLimit,
              /* hiLim    */ fallTimeHiLimit,
              /* scaling  */ DCV::DLOG_SCALE_NANO,
              /* units    */ DCV::DLOG_UNIT_SEC,
              /* comment  */ avgFallTimeDlogMsg.str().c_str(),
              /* numDigits*/ 10, //DCV::DlogDefaultPrecision,
              /*          */ DCV::STDF_RATIO_LINEAR);
            status &= logStatus;
           }

          if (dcvMode == calibrate) {
            if (isFoundFirstChanAcrossAdc) {
              logStatus = GenericDlog::DLog(
                /* testID   */ avgRiseFallTimeDlogId,
                /* slot     */ slot,
                /* chan     */ chan+1,
                /* value    */ avgTimeVal,
                /* expected */ avgTimeExpect,
                /* loLim    */ avgTimeLoLimit,
                /* hiLim    */ avgTimeHiLimit,
                /* scaling  */ DCV::DLOG_SCALE_NANO,
                /* units    */ DCV::DLOG_UNIT_SEC,
                /* comment  */ avgRiseFallTimeDlogMsg.str().c_str(),
                /* numDigits*/ 10, //DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);
              status &= logStatus;
            }
            
            // only save the cal value if it passes
            if (!isFoundBadChan && avgTimeLoLimit <= avgTimeVal && avgTimeVal <= avgTimeHiLimit) {
              Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
              AT1x::AT1xCalData &calData(AT1x::AT1xCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
              std::vector<double> coeffs1D;
              coeffs1D.push_back(avgTimeVal);
              Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
              calData.timingCal.t_ch2tref_tc.accessElement()[chan].setDArray(coeffs);
            }
          } else if (dcvMode == verify) {
            // rise times
            logStatus = GenericDlog::DLog(
              /* testID   */ maxRiseTimeDlogId,
              /* slot     */ slot,
              /* chan     */ chan+1,
              /* value    */ maxRise,
              /* expected */ riseTimeExpect,
              /* loLim    */ maxMinRiseTimeLoLimit,
              /* hiLim    */ maxMinRiseTimeHiLimit,
              /* scaling  */ DCV::DLOG_SCALE_NANO,
              /* units    */ DCV::DLOG_UNIT_SEC,
              /* comment  */ maxRiseTimeDlogMsg.str().c_str(),
              /* numDigits*/ 10, //DCV::DlogDefaultPrecision,
              /*          */ DCV::STDF_RATIO_LINEAR);
            status &= logStatus;
            logStatus = GenericDlog::DLog(
              /* testID   */ minRiseTimeDlogId,
              /* slot     */ slot,
              /* chan     */ chan+1,
              /* value    */ minRise,
              /* expected */ riseTimeExpect,
              /* loLim    */ maxMinRiseTimeLoLimit,
              /* hiLim    */ maxMinRiseTimeHiLimit,
              /* scaling  */ DCV::DLOG_SCALE_NANO,
              /* units    */ DCV::DLOG_UNIT_SEC,
              /* comment  */ minRiseTimeDlogMsg.str().c_str(),
              /* numDigits*/ 10, //DCV::DlogDefaultPrecision,
              /*          */ DCV::STDF_RATIO_LINEAR);
            status &= logStatus;

            // fall times
            logStatus = GenericDlog::DLog(
              /* testID   */ maxFallTimeDlogId,
              /* slot     */ slot,
              /* chan     */ chan+1,
              /* value    */ maxFall,
              /* expected */ fallTimeExpect,
              /* loLim    */ maxMinFallTimeLoLimit,
              /* hiLim    */ maxMinFallTimeHiLimit,
              /* scaling  */ DCV::DLOG_SCALE_NANO,
              /* units    */ DCV::DLOG_UNIT_SEC,
              /* comment  */ maxFallTimeDlogMsg.str().c_str(),
              /* numDigits*/ 10, //DCV::DlogDefaultPrecision,
              /*          */ DCV::STDF_RATIO_LINEAR);
            status &= logStatus;
            logStatus = GenericDlog::DLog(
              /* testID   */ minFallTimeDlogId,
              /* slot     */ slot,
              /* chan     */ chan+1,
              /* value    */ minFall,
              /* expected */ fallTimeExpect,
              /* loLim    */ maxMinFallTimeLoLimit,
              /* hiLim    */ maxMinFallTimeHiLimit,
              /* scaling  */ DCV::DLOG_SCALE_NANO,
              /* units    */ DCV::DLOG_UNIT_SEC,
              /* comment  */ minFallTimeDlogMsg.str().c_str(),
              /* numDigits*/ 10, //DCV::DlogDefaultPrecision,
              /*          */ DCV::STDF_RATIO_LINEAR);
            status &= logStatus;
          }

          if ((dcvMode == calibrate && isFoundFirstChanAcrossAdc) ||
              (dcvMode == verify && verbose & SUPPORT_INFO))
          {
            logStatus = GenericDlog::DLog(
              /* testID   */ avgLoHiRiseDlogId,
              /* slot     */ slot,
              /* chan     */ chan+1,
              /* value    */ avgLoHiRiseVal,
              /* expected */ loHiRiseExpect,
              /* loLim    */ loHiRiseLoLimit,
              /* hiLim    */ loHiRiseHiLimit,
              /* scaling  */ DCV::DLOG_SCALE_NANO,
              /* units    */ DCV::DLOG_UNIT_SEC,
              /* comment  */ avgLoHiRiseDlogMsg.str().c_str(),
              /* numDigits*/ 10, //DCV::DlogDefaultPrecision,
              /*          */ DCV::STDF_RATIO_LINEAR);
            status &= logStatus;

            logStatus = GenericDlog::DLog(
              /* testID   */ avgHiLoFallDlogId,
              /* slot     */ slot,
              /* chan     */ chan+1,
              /* value    */ avgHiLoFallVal,
              /* expected */ hiLoFallExpect,
              /* loLim    */ hiLoFallLoLimit,
              /* hiLim    */ hiLoFallHiLimit,
              /* scaling  */ DCV::DLOG_SCALE_NANO,
              /* units    */ DCV::DLOG_UNIT_SEC,
              /* comment  */ avgHiLoFallDlogMsg.str().c_str(),
              /* numDigits*/ 10, //DCV::DlogDefaultPrecision,
              /*          */ DCV::STDF_RATIO_LINEAR);
            status &= logStatus;
          }
        }
      }
      // Cal/Vrf:
      // S21. Disable Load Board Clk&Power (reg DBG_CALSW_STATE/LOADBOARD_CLK_PWR_ENA)
      //      (wait 0.65ms before exiting)
      // disconnect and clean up
      dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrcMap[slot],
        CALSW_LOADBOARD_CLK_PWR_ENA,
        DISCONNECT);
    } // for (slotItr = slotPinGrpBySlotMap.begin
  } // for (cageItr = cagePinGrpBy1Map

  if (dcvMode == calibrate) {
    const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::HWContext::ResourcePusher pushit(hwc, rsrc);
    AT1xCalApplicatorMrg::getInstance()->update(hwc);
    if (verbose & AVG_DATA_SAMPLES)
      AT1xCalApplicatorMrg::getInstance()->dump(hwc, 1);
  }

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().disableLog();

  return status;
}

/* *************************************************************************
     Implementation of class member functions
 *****************************************************************************
******************************************************************************
Execute method for the Timing calribration and verify: 
Cal:
Use Timing Cal Finger Board to buffer cal clock from AT1x to Tref input and 1 out of
every 8 DUT channels (1 WFMS ADC bank). Timing difference between WFMS and FPGA Tref
measurements is recorded as cal value. Differences in trace length within the group
of 8 channels will be adjusted from a calculated time difference. The WFMS only has
1ns resolution. To increase resolution, the cal clock is phase shifted by 100ps steps
through a 1ns cycle, shifting both the Tref and DUT signals. This needs to run with
a calibrated WFMS or else the thresholds would not be correct. Rise/fall time is
measured to check waveform quality.

1. Enable Main Street Pwr (through SDU?) (wait standard main street time ~100ms? before step 4)
2. Enable Load Board Clk&Power (reg DBG_CALSW_STATE/LOADBOARD_CLK_PWR_ENA) (wait 2.3ms before step 7)
3. Disable all except clk output (LB ID EPROM GPIO=0x7E) (wait 2.3ms before step 4)
4. Enable Load Board Dig Term & force clk high (LB ID EPROM GPIO =0x7B) (wait 2.3ms before step 7)
5. Connect Tref to FPGA (reg DBG_CALSW_STATE/TREF_CONNECT) (wait 0.65ms before step 15)
   Connected by default.
6. Connect Dig path to Load Board for channels 1,9,...56 (WFMS, DIG) (wait 0.65ms before step 7)
7. Measure termination voltage 10 times with WFMS and average results
8. Connect WFMS and Dig path to Load Board for channels 1,9,...56 (K_AC, WFMS, DIG) (wait 0.65ms
   before step 9)
9. Measure Vhigh 10 times with WFMS and average results (8ch-board uses expected value, need to
   use measurement for 64ch)
10. Force clk low (LB ID EPROM GPIO =0x73) (wait 0.65ms before step 11)
11. Measure Vlow 10 times with WFMS and average results (8ch-board uses expected value, need to
    use measurement for 64ch)
12. Unforce clk output (LB ID EPROM GPIO =0x7F) (wait 0.65ms before step 15)
13. Set WFMS thresholds to 20%/50%/80% of measured Vhigh and Vlow (reg WF_RISE_LEVEL_LOW/MID/HIGH
    and WF_FALL_LEVEL_LOW/MID/HIGH)
14. Set WFMS Acquire to 1000 samples 1ns resolution
15. Trigger Acquisition and Measure offset from WFMS Rise to Tref Rise (50% crossing) 10 times,
    average result, and same for WFMS Fall to Tref Fall. If any measurement (before averaging)
    is > 0.5us, we should interpret this as the Tref edge wrapped around while the WFMS edge did not.
    To correct the situation, we should subtract 1us from the result.  Similarly, if any measurement
    is < -0.5us, we should add 1us to the result.  Also measure 20%/80% rise/fall times, average result.
16. Increment Cal Clock phase by 100ps using I2C write (write clk chip Si5338 I2C poke decimal 74
    to address 0x12), Repeat steps 15-16 , increment again, etc until 10 sets of data over 1ns
    have been collected.
17. Datalog average rise and fall results separately and then together. Since we have only 1 cal
    number, use average of Rise and Fall offset, and store in cal table under "T_ch2tref_tc",
    unique value for each pin. 
18. Have verbose mode to log all measured data for debug.

Clean Up:
19. Decrement Cal Clock phase back by 9 steps of 100ps (write clk chip Si5338 I2C poke
    decimal 74 to address 0x13).
20. Disconnect WFMS and Dig path to Load Board for channels 1,9,...56 (K_AC, WFMS, DIG)
    (wait 0.65ms before exiting)
21. Disable Load Board Clk&Power (reg DBG_CALSW_STATE/LOADBOARD_CLK_PWR_ENA)
    (wait 0.65ms before exiting)
22. Disable Main Street Pwr (through SDU?) (wait standard main street time ~100ms? before exiting)

Note: Note Use HW provided adjustment table of the other 7 pins in each 8 pin group since
we only actually measure 1 pin in each 8 pin group.
------------------------------------------------------------------------------
Vrf:
Use cal values to measure same timing cal signals, and we should measure a near 0 delta
in the Tref and WFMS times.  Even though rising and falling edges share the same cal,
they are verified separately.  This needs to run with a calibrated WFMS or else the
thresholds would not be correct.  Rise/fall time is measured to check waveform quality.

1. Enable Main Street Pwr (through SDU?) (wait standard main street time ~100ms?
   before step 4)
2. Enable Load Board Clk&Power (reg DBG_CALSW_STATE/LOADBOARD_CLK_PWR_ENA)
   (wait 2.3ms before step 7)
3. Disable all except clk output (LB ID EPROM GPIO=0x7E) (wait 2.3ms before step 4)
4. Enable Load Board Dig Term & force clk high (LB ID EPROM GPIO =0x73)
   (wait 2.3ms before step 7)
5. Connect Tref to FPGA (reg DBG_CALSW_STATE/TREF_CONNECT) (wait 0.65ms before step 15)
   Connected by default.
6. Connect Dig path to Load Board for channels 1,9,...56 (WFMS, DIG)
   (wait 0.65ms before step 7)
7. Measure termination voltage 10 times with WFMS and average results
8. Connect WFMS and Dig path to Load Board for channels 1,9,...56 (K_AC, WFMS, DIG)
   (wait 0.65ms before step 9)
9. Measure Vhigh 10 times with WFMS and average results (8ch-board uses expected value,
   need to use measurement for 64ch)
10. Force clk low (LB ID EPROM GPIO =0x7B) (wait 0.65ms before step 11)
11. Measure Vlow 10 times with WFMS and average results (8ch-board uses expected value,
    need to use measurement for 64ch)
12. Unforce clk output (LB ID EPROM GPIO =0x7F) (wait 0.65ms before step 15)
13. Set WFMS thresholds to 20%/50%/80% of measured Vhigh and Vlow (reg WF_RISE_LEVEL_LOW/MID/HIGH
    and WF_FALL_LEVEL_LOW/MID/HIGH)
14. Set WFMS Acquire to 1000 samples 1ns resolution
15. Trigger Acquisition and Measure offset from WFMS Rise to Tref Rise 10 times, and keep stats
    for both Rise and Fall. If any measurement (before averaging) is > 0.5us, we should interpret
    this as the Tref edge wrapped around while the WFMS edge did not. To correct the situation,
    we should subtract 1us from the result. Similarly, if any measurement is < -0.5us,
    we should add 1us to the result.  Also measure 20%/80% rise/fall times
16. Increment Cal Clock phase by 100ps using I2C write (write clk chip Si5338 I2C poke decimal 74
    to address 0x12), Repeat steps 15-16 , increment again, etc until 10 sets of data over 1ns
    have been collected.
17. Datalog max, average, and min (of all 100 samples) for Rise and Fall separately.
    (The average shows the accuracy of the cal and of a slow edge from the customer since
    interpolation by the WFMS is like an average. Max and min show the accuracy of a fast edge
    from the customer, which is susceptible to quantization error, which shows up as an edge
    can take two possible values separated by 1ns LSB of the WFMS.) Also datalog average for
    20%/80% rise/fall times.
18. Have verbose mode to log all measured data for debug.

Clean Up:
19. Decrement Cal Clock phase back by 9 steps of 100ps (write clk chip Si5338 I2C poke
    decimal 74 to address 0x13).
20. Disconnect WFMS and Dig path to Load Board for channels 1,9,...56 (K_AC, WFMS, DIG)
    (wait 0.65ms before exiting)
21. Disable Load Board Clk&Power (reg DBG_CALSW_STATE/LOADBOARD_CLK_PWR_ENA)
    (wait 0.65ms before exiting)
22. Disable Main Street Pwr (through SDU?) (wait standard main street time ~100ms? before exiting)

Note Use HW provided adjustment table of the other 7 pins in each 8 pin group since we only
actually measure 1 pin in each 8 pin group.
------------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus AT1x_TimingCal::Execute(const utl_IPinML& iPins)
returns DiagStatus
input : full pin list
*******************************************************************************/
LTXC::DCVAPI::DiagStatus AT1x_TimingCal::Execute(const utl_IPinML& iPins)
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

  GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  // Cal/Vrf:
  // S1. Enable Main Street Pwr (through SDU?) (wait standard main street time ~100ms? before step 4)
  // Check Finger board
  if ( ! AT1xDcvUtil::getInstance()->checkFingerBoard(iPins)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  runtest(iPins, dcvMode);   // pass the full pin list

  // Cal/Vrf:
  // S22. Disable Main Street Pwr (through SDU?) (wait standard main street time ~100ms? before exiting)
  // TBD: need to add code to disable the mainstreet
	
  // Return status does not really matter:  the DCV datalogger controls the
  // status displayed in the diag summary, and stored in the PDB.
  return DCVAPI::DIAGSTATUS_PASS;
}

void AT1x_TimingCal::TaskCleanup(const utl_IPinML& iPins)
{
  AT1xDcvUtil::getInstance()->disconnectAll (iPins);
}
