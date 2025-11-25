/*************************************************************************\
 * (c) Copyright 2021-2024, Cohu, Inc.                                     *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_ForceCurrentCmrr.cpp
//
// Purpose:
// Force Current Measure Current calibration. 
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "dev/PinGroupFilter.h"
#include "VI100_ForceCurrentCmrr.h"
#include "config/phx_vi100/VI100Globals.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "testerbus/manager/InstrumentTable.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                        // for GenericDlog::
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"            // VI100 registers
#include "VI100_Cal_Vrf_TestID_Registry.h"                      // for VI100_ck_Registry
#include "../check/VI100_Check_TestID_Registry.h"
#include "../common/VI100_DiagUtil.h"
#include "dev/PinSupport.h"
#include "support_lib/vi100/config/vi100CalData.h"
#include <cfloat>                                               // DBL_MAX
#include "DcvPmu.h"
#include "DcvMeter.h"
#include <math.h>
#include <iomanip>
#include "cosmlib/numeric/EngValue.h"
#include "UnisonDiag.h"
#include "include/DCVBase.h"

using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace UTL;
using namespace std;
using namespace DCV;
using namespace DCVAPI;
using namespace LTXC::PHX_VI100::SEG1::VIC;

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus VI100_ForceCurrentCmrr::Execute(const utl_IPinML& iPins)
{
  int dcvMode = 0;
  bool skipSafetyCheck = false;
  DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);
  DiagSupportLib::GetCharParameter("SkipSafetyCheck", skipSafetyCheck);
  if (dcvMode == DCV::checker)
    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
  else
    DCV::GenericDlog::useRegistry(VI100_cal_vrf_Registry);
  DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  UTL::PinML viAPins;
  utl_IPinML viAiPins;

  VI100_DcvUtil::getSafeAPins(iPins, viAPins, viAiPins, skipSafetyCheck);

  const double vForce[4] = {100.0, 0.0, -45.0, 0.0};
  Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);

  bool testPassed = true;
  int verbose = 0;
  int samples = 0;
  double selectIRange = 0.0;
  double selectChABWRange = 0.0;
  double selectChBBWRange = 0.0;
  bool disconnectHf(true);
  double fvChanIRange(50e-3);
  bool dumpGateOnData(false);
  bool disableActiveSettle(true);

  DiagSupportLib::GetCharParameter("Verbose", verbose);
  DiagSupportLib::GetCharParameter("Samples", samples);
  DiagSupportLib::GetCharParameter("SelectIRange", selectIRange);
  DiagSupportLib::GetCharParameter("SelectChABWRange", selectChABWRange);
  DiagSupportLib::GetCharParameter("SelectChBBWRange", selectChBBWRange);
  DiagSupportLib::GetCharParameter("DisconnectHF", disconnectHf);
  DiagSupportLib::GetCharParameter("FvChanIRange", fvChanIRange);
  DiagSupportLib::GetCharParameter("DumpGateOnData", dumpGateOnData);
  DiagSupportLib::GetCharParameter("DisableActiveSettleOnGateOn", disableActiveSettle);

  VI.Initialize(viAPins);

  utl_IPinML oddIPinML;
  utl_IPinML evenIPinML;
  PinML oddPinML;
  PinML evenPinML;
  VI100_DcvUtil::GetPairPins(viAiPins, oddPinML, evenPinML, oddIPinML, evenIPinML);
  if(verbose == 2) {
    std::cout << "All Odd Pins: " << oddPinML << std::endl;
    std::cout << "All Even Pins: " << evenPinML << std::endl;
  }
  for(int pin = 0; pin < PHX_VI100::MAX_CHANNELS_PER_SEGMENT; ++pin) {
    UTL::PinML prePinMLChA;
    UTL::PinML prePinMLChB;
    utl_IPinML preiPinMLChA;
    utl_IPinML preiPinMLChB;

    VI100_DcvUtil::GetOneSpecificPinPerSegment(oddIPinML, prePinMLChA, preiPinMLChA, pin);          
    VI100_DcvUtil::GetOneSpecificPinPerSegment(evenIPinML, prePinMLChB, preiPinMLChB, pin+1);          
    if(prePinMLChA.GetNumPins() == 0 || prePinMLChB.GetNumPins() == 0)
      continue;

    if(verbose == 2) {
      std::cout << "Seg Odd Pins: " << prePinMLChA << std::endl;
      std::cout << "Seg Even Pins: " << prePinMLChB << std::endl;
    }

    for(int setUp = 0; setUp < 2; ++setUp) {
      UTL::PinML pinMLChA;
      UTL::PinML pinMLChB;
      utl_IPinML iPinMLChA;
      utl_IPinML iPinMLChB;

      VI.SetMeasureSamples(viAPins, samples);
      if(setUp == 0) {
        pinMLChA = prePinMLChB;
        pinMLChB = prePinMLChA;

        iPinMLChA = UTL_GetInternalPinML(pinMLChA);
        iPinMLChB = UTL_GetInternalPinML(pinMLChB);

        if(verbose == 2) {
          std::cout << "pinMLChA:" << pinMLChA << std::endl;
          std::cout << "pinMLChB:" << pinMLChB << std::endl;
        }
      }
      else {
        pinMLChA = prePinMLChA;
        pinMLChB = prePinMLChB;

        iPinMLChA = UTL_GetInternalPinML(pinMLChA);
        iPinMLChB = UTL_GetInternalPinML(pinMLChB);

        if(verbose == 2) {
          std::cout << "pinMLChA:" << pinMLChA << std::endl;
          std::cout << "pinMLChB:" << pinMLChB << std::endl;
        }
      }
      //check pin
      for(utl_IPinMLIter chAPinItr = iPinMLChA.Begin(), chBPinItr = iPinMLChB.Begin(); !chAPinItr.End(), !chBPinItr.End(); ++chAPinItr, ++chBPinItr) {
        int chASlot = (*chAPinItr).GetBoardSlot();
        int chAChan = (*chAPinItr).GetBoardChannel() + 1;
        int chBSlot = (*chBPinItr).GetBoardSlot();
        int chBChan = (*chBPinItr).GetBoardChannel() + 1;

        if(chASlot != chBSlot) {
          std::cout << "Non-Pair Channel Have Been Detected And Skipped Test." << std::endl;
          continue;
        }
        if(setUp == 0 && ((chAChan <= chBChan) || (abs(chBChan - chAChan) != 1))) {
          std::cout << "chAChan" << chAChan << std::endl;
          std::cout << "chBChan" << chBChan << std::endl;
          std::cout << "Non-Pair Channel Have Been Detected And Skipped Test." << std::endl;
          continue;
        }
        if(setUp == 1 && ((chAChan >= chBChan) || (abs(chBChan - chAChan) != 1))) {
          std::cout << "chAChan" << chAChan << std::endl;
          std::cout << "chBChan" << chBChan << std::endl;
          std::cout << "Non-Pair Channel Have Been Detected And Skipped Test." << std::endl;
          continue;
        }
      }

      if (disconnectHf){
        VI100_DcvUtil::ConnectChannelSwitches(iPinMLChA, VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
        VI100_DcvUtil::ConnectKelvinSwitches(iPinMLChA, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
        VI100_DcvUtil::ConnectChannelSwitches(iPinMLChB, VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
        VI100_DcvUtil::ConnectKelvinSwitches(iPinMLChB, VI100_DcvUtil::LS_GND, VI100_DcvUtil::DISCONNECT);
        VI100_DcvUtil::ConnectKelvinSwitches(iPinMLChB, VI100_DcvUtil::HS_LCL, VI100_DcvUtil::CONNECT);
      }
      else {
        VI100_DcvUtil::ConnectChannelSwitches(iPinMLChA, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
        VI100_DcvUtil::ConnectKelvinSwitches(iPinMLChA, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
        VI100_DcvUtil::ConnectChannelSwitches(iPinMLChB, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
        VI100_DcvUtil::ConnectKelvinSwitches(iPinMLChB, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
      }
      FloatM1D measureVChA(pinMLChA.GetNumPins());
      FloatM1D measureVChB(pinMLChB.GetNumPins());
      FloatM1D measureIChA(pinMLChA.GetNumPins());
      FloatM1D measureIChB(pinMLChB.GetNumPins());

      FloatM1D measureV1ChA(pinMLChA.GetNumPins());
      FloatM1D measureV2ChA(pinMLChA.GetNumPins());
      FloatM1D measureI1ChA(pinMLChA.GetNumPins());
      FloatM1D measureI2ChA(pinMLChA.GetNumPins());
      FloatM1D measureV1ChB(pinMLChB.GetNumPins());
      FloatM1D measureV2ChB(pinMLChB.GetNumPins());
      FloatM1D measureI1ChB(pinMLChB.GetNumPins());
      FloatM1D measureI2ChB(pinMLChB.GetNumPins());
      for(int iRng = 0; iRng < PHX_VI100::MAX_FI_RANGES; ++iRng) {
        if((selectIRange != 0) && (VI100_DcvUtil::FIRanges[iRng] != selectIRange))
          continue;

        VI.Gate(pinMLChA, VI_GATE_OFF_LOZ);
        VI.Gate(pinMLChB, VI_GATE_OFF_HIZ);

        // Connect HF Cal for IRanges > 5mA
        if (disconnectHf && VI100_DcvUtil::FIRanges[iRng] > 5e-3){
            // Set IClamps and IRange to 500nA to avoid triggering hot-switches on the connect to calbus
            VI.SetClampsI(pinMLChA+pinMLChB, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
            VI.SetMeasureIRange(pinMLChA+pinMLChB, VI100_DcvUtil::r500nA);
            VI100_DcvUtil::ConnectChannelSwitches(iPinMLChA, VI100_DcvUtil::HF_CAL, VI100_DcvUtil::CONNECT);
            VI100_DcvUtil::ConnectChannelSwitches(iPinMLChB, VI100_DcvUtil::HF_CAL, VI100_DcvUtil::CONNECT);
            VI100_DcvUtil::ConnectKelvinSwitches(iPinMLChB, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
        }

        for(int testPoint = 0; testPoint < 4; ++testPoint) {
          BoolM1D timedOut;
          // Skip the 0 TPs (For Debug Only)
          if (testPoint == 1 || testPoint == 3)
            continue;
          //chA
          double chAForceValue(0.0);
          double chAForceRange(0.0);
          double chAMeasureRange(0.0);
          double chAPosClampValue(0.0);
          double chANegClampValue(0.0);
          if(iRng == 5 || iRng == 6) {
            if(testPoint == 0)
              chAForceValue = 45;
            else if(testPoint == 2)
              chAForceValue = -45;
            else
              chAForceValue = 0;
            chAForceRange = VI100_DcvUtil::r50V;
            chAMeasureRange = VI100_DcvUtil::MIRanges[iRng];
            chAPosClampValue = 20_mA;
            chANegClampValue = -20_mA;
          }
          else{
            chAForceValue = vForce[testPoint];
            chAForceRange = VI100_DcvUtil::r100V;
            chAMeasureRange = VI100_DcvUtil::MIRanges[iRng];
            chAPosClampValue = VI100_DcvUtil::MIRanges[iRng];
            chANegClampValue = -VI100_DcvUtil::MIRanges[iRng];
          }
          VI.SetBandwidth(pinMLChA, selectChABWRange);
          VI.SetBandwidth(pinMLChB, selectChBBWRange);
          // For lower current ranges, we want to ramp up to 100V/-45V at 5mA Irange to
          // avoid long settle times. The Irange only changes on the A
          // channel, the test channel (Ch B) should not be affected
          if (iRng < 6) {
            chAMeasureRange = fvChanIRange;
            if (fvChanIRange < 50e-3){
              chAPosClampValue = fvChanIRange;
              chANegClampValue = -fvChanIRange;
            }
            else {
              chAPosClampValue = 15e-3;
              chANegClampValue = -15e-3;
            }
          }

          VI.Force(pinMLChA, VI_FORCE_V, chAForceValue, chAForceRange, chAMeasureRange, chAPosClampValue, chANegClampValue, UTL_VOID);

          double chBForceValue(0.0);
          double chBForceRange(0.0);
          double chBMeasureRange(0.0);
          double chBPosClampValue(0.0);
          double chBNegClampValue(0.0);
          //chB
          if(iRng == 5 || iRng == 6) {
            chBForceValue = 0;
            chBForceRange = VI100_DcvUtil::FIRanges[iRng];
            chBMeasureRange = VI100_DcvUtil::r50V;
            if(testPoint == 0) {
              chBPosClampValue = 45;
              chBNegClampValue = 0;
            }
            else if(testPoint == 2) {
              chBPosClampValue = 0;
              chBNegClampValue = -45;
            }
            else {
              chBPosClampValue = 40;
              chBNegClampValue = -40;
            }
            // Need goto lower clamps before switching from 100V to 50V measure range
            VI.SetClampsV(pinMLChB, chBPosClampValue, chBNegClampValue);
          }
          else{
            chBForceValue = 0;
            chBForceRange = VI100_DcvUtil::FIRanges[iRng];
            chBMeasureRange = VI100_DcvUtil::r100V;
            if(testPoint == 1 && (iRng == 1 || iRng == 2 || iRng == 3 || iRng == 4)) {
              chBPosClampValue = 40;
              chBNegClampValue = -40;
            }
            else {
              chBPosClampValue = 100;
              chBNegClampValue = -45;
            }
          }
          VI.SetMeasureVRange(pinMLChB, chBMeasureRange);// work-around for glitch prevention
          // Set the Irange on the FI chan to the Iclamps of the FV chan for the ramp up
          //       pins      ForceType   ForceVal       ForceIRange       MeasureVRange    VClamps+          Vclamps-          delay
          VI.Force(pinMLChB, VI_FORCE_I, chBForceValue, chAPosClampValue, chBMeasureRange, chBPosClampValue, chBNegClampValue, UTL_VOID);

          // Following used for debug dumps
          int samples(262144);
          UTL::PinML allPins = pinMLChA + pinMLChB;
          utl_IPinML alliPins = UTL_GetInternalPinML(allPins);
          if(dumpGateOnData){
            VI.ClearMeasurements(allPins);
            VI.StartMeasure(allPins, VI_MEASURE_V_I, VI_MEASURE_SAMPLES, VI100_DcvUtil::r100V, samples, UTL_VOID, 1);
          }

#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
          // Temporarily disable Active Settle to avoid Timeouts
          if (disableActiveSettle) {
            for (Core::SegmentRsrcIter segItr(alliPins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
              Core::Register &reg(hwc.getRegister());
              reg.setResource(*segItr);
              reg.write(ACT_SETTLE, ACT_SETTLE_VAL_WE);                  
            }
          }
#endif

          // FIXME: Why is this blocking for Active Settle!?
          VI.Gate(pinMLChA+pinMLChB, VI_GATE_ON);

#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
          // Re-enable Active Settle
          if (disableActiveSettle) {
            for (Core::SegmentRsrcIter segItr(alliPins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
              Core::Register &reg(hwc.getRegister());
              reg.setResource(*segItr);
              reg.write(ACT_SETTLE, ACT_SETTLE_VAL_WE | ACT_SETTLE_VAL_RESET);                  
            }
          }
#endif

          // Dumps the Data from the GateOn event
          if(dumpGateOnData){
            int numPins = allPins.GetNumPins();            
            FloatM2D measureIData(numPins,samples, 0.0);
            FloatM2D measureVData(numPins,samples, 0.0);
            FloatM2D simData(numPins,samples, 0.0);
            FloatM2D measureVIData(numPins, 2 * samples, 0.0);
            VI.ReadMeasureSamples(allPins, measureVIData, simData);            
            int localPinIdx(0);
            for(utl_IPinMLIter pinItr = alliPins.Begin(); !pinItr.End(); ++pinItr, ++localPinIdx) {
              int chan = (*pinItr).GetBoardChannel() + 1; 
              VP.Pick(measureVIData[SITE_1][localPinIdx], 0, 2, measureVData[SITE_1][localPinIdx], 0, 1, samples);
              VP.Pick(measureVIData[SITE_1][localPinIdx], 1, 2, measureIData[SITE_1][localPinIdx], 0, 1, samples);
              std::stringstream dataPath;
              dataPath << "/tmp/mvData_Ch" << chan << ".csv"; 
              VI100_DcvUtil::DumpCapture(measureVData[SITE_1][localPinIdx], dataPath.str().c_str());  
              dataPath.str("");
              dataPath << "/tmp/miData_Ch" << chan << ".csv";
              VI100_DcvUtil::DumpCapture(measureIData[SITE_1][localPinIdx], dataPath.str().c_str());  
            }
          }
#if 0
          // This will time out because the Gate On stays in a clamped
          // condition until the following calls
          timedOut  = VI.Wait(pinMLChA);
          if (timedOut.AnyEqual(true))
            DCV::GenericDlog::DLogFailMessage(0, 0, 0, "Timed Out in Wait() after Gate ChA", "");
          timedOut  = VI.Wait(pinMLChB);
          if (timedOut.AnyEqual(true))
            DCV::GenericDlog::DLogFailMessage(0, 0, 0, "Timed Out in Wait() after Gate ChB", "");
#endif

          Cosmos::MicroSecDelay::wait(10000);
          VI.ForceI(pinMLChB, chBForceValue, chBForceRange);
          double iclamps(chBForceRange);
          if (chBForceRange > 50e-3)
            iclamps = 15e-3;
          VI.SetClampsI(pinMLChA, iclamps, -iclamps);
          
          Cosmos::MicroSecDelay::wait(15000);
          if(verbose == 3)
            DCV::GenericDlog::DLogPassMessage(0, 0, 0, "Before Captures", "Before Captures");
          VI.MeasureIAverage(pinMLChA, measureIChA, 0.0);
          VI.MeasureVAverage(pinMLChA, measureVChA, 0.0);
          VI.MeasureIAverage(pinMLChB, measureIChB, 0.0);
          VI.MeasureVAverage(pinMLChB, measureVChB, 0.0);

          int fiCmrrDlogId(10000 + iRng * 1000 + testPoint * 100);
          double expectValue(0.0);
          double dummyVar(0.0);
          double miTol(0.0);
          double mvTol(0.0);
          double loLim(0.0);
          double hiLim(0.0);
          stringstream limitName;
          if(dcvMode == DCV::checker) {
            DiagSupportLib::GetTaskLimits("MvTolerance", dummyVar, dummyVar, mvTol, 0.0, 0.0, 0.0);
            if(chAForceValue == 0) {
              loLim = -chAForceRange * mvTol;
              hiLim = chAForceRange * mvTol;
            }
            else {
              loLim = chAForceValue - (abs(chAForceValue) * mvTol);
              hiLim = chAForceValue + (abs(chAForceValue) * mvTol);
            }
          }
          else {
            double fvGainSpec(0.0);
            double fvOffsetSpec(0.0);
            double mvGainSpec(0.0);
            double mvOffsetSpec(0.0);
            limitName << "FvGainSpec" << "_6months";
            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fvGainSpec, 0.0, 0.0, 0.0);
            limitName.str("");
            limitName << "FvOffsetSpec_" << chAForceRange << "V" << "_6months";
            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fvOffsetSpec, 0.0, 0.0, 0.0);
            limitName.str("");
            limitName << "MvGainSpec" << "_6months";
            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, mvGainSpec, 0.0, 0.0, 0.0);
            limitName.str("");
            limitName << "MvOffsetSpec_" << chAForceRange << "V" << "_6months";
            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, mvOffsetSpec, 0.0, 0.0, 0.0);
            loLim = chAForceValue - (fabs(chAForceValue) * fvGainSpec + fvOffsetSpec) - (fabs(chAForceValue) * mvGainSpec + mvOffsetSpec);
            hiLim = chAForceValue + (fabs(chAForceValue) * fvGainSpec + fvOffsetSpec) + (fabs(chAForceValue) * mvGainSpec + mvOffsetSpec);
          }
          std::stringstream measureDlogMsg;
          measureDlogMsg << "ChA Force " << chAForceValue << "V MV";
          expectValue = chAForceValue;
          if(VI100_DcvUtil::isSim())
            measureVChA[SITE_1] = expectValue;
          if(verbose > 1) {
            testPassed &= VI100_DcvUtil::DLog(
                /* testID    */ fiCmrrDlogId,
                /* utl_IPinML*/ iPinMLChA,
                /* FloatS1D  */ measureVChA[SITE_1],
                /* expected  */ expectValue,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_VOLT,
                /* comment   */ measureDlogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR);
          }
          measureDlogMsg.str("");
          measureDlogMsg << "ChB Force " << chBForceValue << "A MV";
          fiCmrrDlogId += 10;
          expectValue = chAForceValue;
          if(VI100_DcvUtil::isSim())
            measureVChB[SITE_1] = expectValue;
          if(verbose) {
            testPassed &= VI100_DcvUtil::DLog(
                /* testID    */ fiCmrrDlogId,
                /* utl_IPinML*/ iPinMLChB,
                /* FloatS1D  */ measureVChB[SITE_1],
                /* expected  */ expectValue,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_VOLT,
                /* comment   */ measureDlogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR);
          }

          if(dcvMode == DCV::checker) {
            DiagSupportLib::GetTaskLimits("MiTolerance", dummyVar, dummyVar, miTol, 0.0, 0.0, 0.0);
            loLim = -VI100_DcvUtil::MIRanges[iRng] * miTol;
            hiLim = VI100_DcvUtil::MIRanges[iRng] * miTol;
          }
          else {
            double fiGainSpec(0.0);
            double fiOffsetSpec(0.0);
            double miGainSpec(0.0);
            double miOffsetSpec(0.0);
            limitName.str("");
            limitName << "FIGainSpec" << "_6months";
            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fiGainSpec, 0.0, 0.0, 0.0);
            limitName.str("");
            limitName << "FIOffsetSpec_" << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::FIRanges[iRng]) << "_6months";
            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fiOffsetSpec, 0.0, 0.0, 0.0);
            limitName.str("");
            limitName << "MIGainSpec" << "_6months";
            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miGainSpec, 0.0, 0.0, 0.0);
            limitName.str("");
            limitName << "MIOffsetSpec_" << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) << "_6months";
            DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miOffsetSpec, 0.0, 0.0, 0.0);
            loLim = chBForceValue - (fabs(chBForceValue) * fiGainSpec + fiOffsetSpec) - (fabs(chBForceValue) * miGainSpec + miOffsetSpec);
            hiLim = chBForceValue + (fabs(chBForceValue) * fiGainSpec + fiOffsetSpec) + (fabs(chBForceValue) * miGainSpec + miOffsetSpec);
          }
          measureDlogMsg.str("");
          measureDlogMsg << "ChA Force " << chAForceValue << "V MI " << std::setprecision(1) << Cosmos::AmperageValue(chAMeasureRange) << " Range";
          fiCmrrDlogId += 10;
          expectValue = 0.0;
          if(VI100_DcvUtil::isSim())
            measureIChA[SITE_1] = expectValue;
          if(verbose > 1) {
            testPassed &= VI100_DcvUtil::DLog(
                /* testID    */ fiCmrrDlogId,
                /* utl_IPinML*/ iPinMLChA,
                /* FloatS1D  */ measureIChA[SITE_1],
                /* expected  */ expectValue,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_AMP,
                /* comment   */ measureDlogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR);
          }
          measureDlogMsg.str("");
          measureDlogMsg << "ChB Force " << chBForceValue << "A MI " << std::setprecision(1) << Cosmos::AmperageValue(chBForceRange) << " Range";
          fiCmrrDlogId += 10;
          expectValue = 0.0;
          if(VI100_DcvUtil::isSim())
            measureIChB[SITE_1] = expectValue;
          if(verbose) {
            testPassed &= VI100_DcvUtil::DLog(
                /* testID    */ fiCmrrDlogId,
                /* utl_IPinML*/ iPinMLChB,
                /* FloatS1D  */ measureIChB[SITE_1],
                /* expected  */ expectValue,
                /* loLim     */ loLim,
                /* hiLim     */ hiLim,
                /* scaling   */ DCV::DLOG_SCALE_AUTO,
                /* units     */ DCV::DLOG_UNIT_AMP,
                /* comment   */ measureDlogMsg.str().c_str(),
                /* numDigits */ DCV::DlogDefaultPrecision,
                /*           */ DCV::STDF_RATIO_LINEAR);
          }

          if(testPoint == 0) {
            measureV1ChA = measureVChA;
            measureI1ChA = measureIChA;
            measureV1ChB = measureVChB;
            measureI1ChB = measureIChB;
          }
          else if(testPoint == 2) {
            measureV2ChA = measureVChA;
            measureI2ChA = measureIChA;
            measureV2ChB = measureVChB;
            measureI2ChB = measureIChB;
          }
          VI.ForceV(pinMLChA, 0);
          Cosmos::MicroSecDelay::wait(10000);
          VI.Gate(pinMLChA, VI_GATE_OFF_LOZ);
          VI.Gate(pinMLChB, VI_GATE_OFF_HIZ);
          VI.SetClampsV(pinMLChB, 1.25, -1.25);
        }
        int pinIdx(0);
        double expectValue(0.0);
        double cmrrLoLim(0.0);
        double cmrrHiLim(0.0);
        stringstream limitName;
        limitName << "FI_Cmrr_" << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]);
        DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expectValue, cmrrLoLim, cmrrHiLim, 0.0, 0.0, 0.0);
        if(dcvMode == DCV::checker) {
          cmrrLoLim = cmrrLoLim * 10;
          cmrrHiLim = cmrrHiLim * 10;
        }
        
        for(utl_IPinMLIter pinItr = iPinMLChB.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
          int slot = (*pinItr).GetBoardSlot();
          int chan = (*pinItr).GetBoardChannel() + 1;

          double cmrr = (measureI1ChB[SITE_1][pinIdx] - measureI2ChB[SITE_1][pinIdx]) / (measureV1ChB[SITE_1][pinIdx] - measureV2ChB[SITE_1][pinIdx]);
          int fiCmrrDlogId(100000 + 10000 + iRng * 1000);
          std::stringstream measureDlogMsg;
          if(iRng == 5 || iRng == 6)
            measureDlogMsg << "Cmrr " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) << " (A/V)";
          else
            measureDlogMsg << "Cmrr " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) << " (A/V)";
          if(VI100_DcvUtil::isSim())
            cmrr = expectValue;
          testPassed &= GenericDlog::DLog(
              /* testID   */ fiCmrrDlogId,
              /* slot     */ slot,
              /* chan     */ chan,
              /* value    */ cmrr,
              /* expected */ expectValue,
              /* loLim    */ cmrrLoLim,
              /* hiLim    */ cmrrHiLim,
              /* scaling  */ DCV::DLOG_SCALE_AUTO,
              /* units    */ DCV::DLOG_UNIT_AMP,
              /* comment  */ measureDlogMsg.str().c_str(),
              /* numDigits*/ DCV::DlogDefaultPrecision,
              /*          */ DCV::STDF_RATIO_LINEAR);
        }
      } // irange
      // Set IClamps and IRange to 500nA to avoid triggering hot-switches on the disconnect to calbus
      VI.SetClampsI(pinMLChA+pinMLChB, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
      VI.SetMeasureIRange(pinMLChA+pinMLChB, VI100_DcvUtil::r500nA);
      // Need to FI to force range change
      VI.ForceI(pinMLChB, 0, VI100_DcvUtil::r500nA);
      VI.Gate(pinMLChB, VI_GATE_ON);
      VI.Gate(pinMLChB, VI_GATE_OFF_HIZ);
      VI100_DcvUtil::ConnectKelvinSwitches(iPinMLChA, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
      VI100_DcvUtil::ConnectKelvinSwitches(iPinMLChB, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
      VI100_DcvUtil::ConnectChannelSwitches(iPinMLChA, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
      VI100_DcvUtil::ConnectChannelSwitches(iPinMLChB, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
      VI.Initialize(pinMLChA + pinMLChB);
    } // setup loop
  } // pin per seg loop

  VI.Initialize(viAPins);

  return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_ForceCurrentCmrr::TaskCleanup(const utl_IPinML& iPins)
{
  //if (showDebug)
  //    cout << __PRETTY_FUNCTION__ << endl;

}

// ---------------------------------------------------------------------------
