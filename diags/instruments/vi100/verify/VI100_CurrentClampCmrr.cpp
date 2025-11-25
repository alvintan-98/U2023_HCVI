/*************************************************************************\
* (c) Copyright 2024-2025, Cohu, Inc.                                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_CurrentClampCmrr.cpp
//
// Purpose:
// Verify Current Clamp Cmrr. 
//
// History:
//
//////////////////////////////////////////////////////////////////////////
#include "dev/PinGroupFilter.h"
#include "VI100_CurrentClampCmrr.h"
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
#include "../common/VI100_Cal_Vrf_TestID_Registry.h"            // for VI100_ck_Registry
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
#include "cosmlib/time/CpuTickTime.h"

using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace UTL;
using namespace std;
using namespace DCV;
using namespace DCVAPI;

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus VI100_CurrentClampCmrr::Execute(const utl_IPinML& iPins)
{
  UTL::PinML viAPins;
  utl_IPinML viAiPins;
  UTL::PinML viASegPins;
  utl_IPinML viAiSegPins;

  VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

  const double vForceA[4] = {100.0, 1.0, -45.0, -1.0};
  const double vForceB[4] = {98.0, 0.0, -43.0, 0.0};
  int numTestPoints(4);
  Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::HWContext::ResourcePusher push(hwc, allPinsRsrc);

  bool testPassed = true;
  int dcvMode = 0;
  int verbose = 0;
  int samples = 0;
  double selectIRange = 0.0;
  double selectChABWRange = 0.0;
  double selectChBBWRange = 0.0;
  bool dumpData = false;

  int meterType(1);
  int calInterval(0);
  std::string limName;
  DiagSupportLib::GetTaskParameter("MeterType", meterType, 1 /*default*/);
  DiagSupportLib::GetTaskParameter("CalInterval", calInterval, 0 /*default*/);
  std::string dmmType("");
  std::string calInt("");
  if (meterType == 3458)
    dmmType = "_3458";
  else if (meterType == 34401)
    dmmType = "_34401";
  if (calInterval == 0)
    calInt = "_6months";
  else if (calInterval == 1)
    calInt = "_30days";
  else if (calInterval == 2)
    calInt = "_24hr";
  limName = calInt + dmmType;
  //std::cout << "limName = " << limName << std::endl;

  DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);
  DiagSupportLib::GetCharParameter("Verbose", verbose);
  DiagSupportLib::GetCharParameter("Samples", samples);
  DiagSupportLib::GetCharParameter("SelectIRange", selectIRange);
  DiagSupportLib::GetCharParameter("SelectChABWRange", selectChABWRange);
  DiagSupportLib::GetCharParameter("SelectChBBWRange", selectChBBWRange);
  DiagSupportLib::GetCharParameter("DumpData", dumpData);

  if (dcvMode == DCV::checker)
    DCV::GenericDlog::useRegistry(VI100_ck_Registry);
  else
    DCV::GenericDlog::useRegistry(VI100_cal_vrf_Registry);
  DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  VI.Initialize(viAPins);

  utl_IPinML oddIPinML;
  utl_IPinML evenIPinML;
  PinML oddPinML;
  PinML evenPinML;
  VI100_DcvUtil::GetPairPins(iPins, oddPinML, evenPinML, oddIPinML, evenIPinML);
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

    for(int setUp = 0; setUp < 4; ++setUp) {
      UTL::PinML pinMLChA;
      UTL::PinML pinMLChB;
      utl_IPinML iPinMLChA;
      utl_IPinML iPinMLChB;

      VI.SetMeasureSamples(viAPins, samples);
      if(setUp == 0 || setUp == 1) {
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
        if(setUp <= 1 && ((chAChan <= chBChan) || (abs(chBChan - chAChan) != 1))) {
          std::cout << "chAChan" << chAChan << std::endl;
          std::cout << "chBChan" << chBChan << std::endl;
          std::cout << "Non-Pair Channel Have Been Detected And Skipped Test." << std::endl;
          continue;
        }
        if(setUp >= 2 && ((chAChan >= chBChan) || (abs(chBChan - chAChan) != 1))) {
          std::cout << "chAChan" << chAChan << std::endl;
          std::cout << "chBChan" << chBChan << std::endl;
          std::cout << "Non-Pair Channel Have Been Detected And Skipped Test." << std::endl;
          continue;
        }
      }
      UTL::PinML pinMLPair = pinMLChA + pinMLChB;
      utl_IPinML iPinMLPair = UTL_GetInternalPinML(pinMLPair);
      // Set IClamps and IRange to 500nA to avoid triggering hot-switches on the connect to calbus
      VI.SetClampsI(pinMLChA+pinMLChB, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
      VI.SetMeasureIRange(pinMLChA+pinMLChB, VI100_DcvUtil::r500nA);

      VI100_DcvUtil::ConnectChannelSwitches(iPinMLChA, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
      VI100_DcvUtil::ConnectKelvinSwitches(iPinMLChA, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
      VI100_DcvUtil::ConnectChannelSwitches(iPinMLChB, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
      VI100_DcvUtil::ConnectKelvinSwitches(iPinMLChB, VI100_DcvUtil::KELVIN_RLY_ALL, VI100_DcvUtil::DISCONNECT);
      FloatM1D measureVChA(pinMLChA.GetNumPins());
      FloatM1D measureVChB(pinMLChB.GetNumPins());
      FloatM1D measureIChA(pinMLChA.GetNumPins());
      FloatM1D measureIChB(pinMLChB.GetNumPins());

      FloatM2D measureV_ChA(numTestPoints, pinMLChA.GetNumPins());
      FloatM2D measureI_ChA(numTestPoints, pinMLChA.GetNumPins());
      FloatM2D measureV_ChB(numTestPoints, pinMLChA.GetNumPins());
      FloatM2D measureI_ChB(numTestPoints, pinMLChA.GetNumPins());

      for(int iRng = 0; iRng < PHX_VI100::MAX_FI_RANGES; ++iRng) {
        if((selectIRange != 0) && (VI100_DcvUtil::FIRanges[iRng] != selectIRange))
          continue;
        for(int testPoint = 0; testPoint < numTestPoints; ++testPoint) {
          //Cosmos::CpuTickTime start_Timer;
          double chAForceValue(0.0);
          double chAForceRange(0.0);
          double chAMeasureRange(0.0);
          double chAPosClampValue(0.0);
          double chANegClampValue(0.0);

          chAForceValue = vForceA[testPoint];
          chAForceRange = VI100_DcvUtil::r100V;
          chAMeasureRange = VI100_DcvUtil::MIRanges[iRng];
          chAPosClampValue = VI100_DcvUtil::MIRanges[iRng];
          chANegClampValue = -VI100_DcvUtil::MIRanges[iRng];
          if (iRng == 5 || iRng == 6) {
            if(testPoint == 0)
              chAForceValue = 45;
            else if(testPoint == 2)
              chAForceValue = -45;
            if (iRng == 6){
              chAPosClampValue = 50e-3;
              chANegClampValue = -50e-3;
            }
          }

          double chBForceValue(0.0);
          double chBForceRange(0.0);
          double chBMeasureRange(0.0);
          double chBPosClampValue(0.0);
          double chBNegClampValue(0.0);
          //chB
          chBForceValue = vForceB[testPoint];
          chBForceRange = VI100_DcvUtil::r100V;
          chBMeasureRange = VI100_DcvUtil::MIRanges[iRng];
          chBPosClampValue = 0.0;
          chBNegClampValue = 0.0;
          if(iRng == 5 || iRng == 6) {
            if(testPoint == 0)
              chBForceValue = 43;
            else if(testPoint == 2)
              chBForceValue = -43;
          }

          if (setUp == 1 || setUp == 3) {
            // Simply swap the clamp Values
            double tempPos = chAPosClampValue;
            double tempNeg = chANegClampValue;
            chAPosClampValue = chBPosClampValue;
            chANegClampValue = chBNegClampValue;
            chBPosClampValue = tempPos;
            chBNegClampValue = tempNeg;
          }

          //Cosmos::CpuTickTime start_Timer;
          VI.SetBandwidth(pinMLChA, selectChABWRange);
          VI.SetBandwidth(pinMLChB, selectChBBWRange);
          VI.Force(pinMLChA, VI_FORCE_V, chAForceValue, chAForceRange, VI100_DcvUtil::r5mA, VI100_DcvUtil::r5mA, -VI100_DcvUtil::r5mA, UTL_VOID);
          VI.Force(pinMLChB, VI_FORCE_V, chBForceValue, chBForceRange, VI100_DcvUtil::r5mA, VI100_DcvUtil::r5mA, -VI100_DcvUtil::r5mA, UTL_VOID);
          VI.SetMeasureVRange(pinMLChA, chAForceRange);
          VI.SetMeasureVRange(pinMLChB, chBForceRange);

          VI.Gate(pinMLPair, VI_GATE_ON);
          //std::cout << "ChanA: " << pinMLChA << " ChanB: " << pinMLChB << " Pair: " << pinMLPair << std::endl;

          int delay(1000);
#ifdef DEBUG_DELAY
          Cosmos::MicroSecDelay::wait(delay);//1ms delay
#endif
          if(iRng < 5) { 
            if (setUp == 0 || setUp == 2) {
              VI.SetClampsI(pinMLChB, chBPosClampValue, chBNegClampValue);
              VI.SetMeasureIRange(pinMLChB, chBMeasureRange);
            }
            else if (setUp == 1 || setUp == 3) {
              VI.SetClampsI(pinMLChA, chAPosClampValue, chANegClampValue);
              VI.SetMeasureIRange(pinMLChA, chAMeasureRange);
            }
          }
          else {
            VI.SetMeasureIRange(pinMLChA, chAMeasureRange);
            VI.SetMeasureIRange(pinMLChB, chBMeasureRange);
            VI.SetClampsI(pinMLChA, chAPosClampValue, chANegClampValue);
            VI.SetClampsI(pinMLChB, chBPosClampValue, chBNegClampValue);
          }
          
          Cosmos::MicroSecDelay::wait(500);
          if(verbose == 3)
            DCV::GenericDlog::DLogPassMessage(0, 0, 0, "Before Captures", "Before Captures");

          FloatM2D measureVIM2D(pinMLPair.GetNumPins(), samples*2);
          FloatM2D iMeasSample(pinMLPair.GetNumPins(), samples);
          FloatM2D vMeasSample(pinMLPair.GetNumPins(), samples);
          FloatM simM = chAForceValue;

          VI.ClearMeasurements(pinMLPair);
          VI.StartMeasure(pinMLPair, VI_MEASURE_V_I, VI_MEASURE_SAMPLES, chAForceRange, samples, UTL_VOID, 1);
          // Do not call a VI.Wait() here because active settle will timeout due to clamps
          //VI.Wait(pinMLPair);
          Cosmos::MicroSecDelay::wait(samples*500e-9*1.25);
          VI.ReadMeasureSamples(pinMLPair, measureVIM2D, simM);
          //double deltaTimer(Cosmos::CpuTickTime().time(start_Timer)); // stops the timer
          //std::cout<<" The Time it took is: "<< Cosmos::SecondsValue(deltaTimer)<<std::endl; // Prints the delta

          int idx(0);
          int chanBOffset = ( pinMLPair.GetNumPins() / 2);
          for(utl_IPinMLIter pinItr = iPinMLPair.Begin(); !pinItr.End(); ++pinItr, ++idx) {
            int chan = (*pinItr).GetBoardChannel() + 1;
            //std::cout << "Chan: " << chan << " idx: " << idx << " chanBOffset: " << chanBOffset << std::endl;

            VP.Pick(measureVIM2D[SITE_1][idx], 0, 2, vMeasSample[SITE_1][idx], 0, 1, samples);
            VP.Pick(measureVIM2D[SITE_1][idx], 1, 2, iMeasSample[SITE_1][idx], 0, 1, samples);

            if(dumpData) {
              std::stringstream dumpDataPath;
              dumpDataPath << "/tmp/MIData_Irange_" << VI100_DcvUtil::FIRanges[iRng] << "_tp_" << testPoint << "_CH_" << chan <<".csv"; 
              VI100_DcvUtil::DumpCapture(iMeasSample[SITE_1][idx], dumpDataPath.str().c_str());
              dumpDataPath.str("");
              dumpDataPath << "/tmp/MVData_IRange_" << VI100_DcvUtil::FIRanges[iRng] << "_tp_" << testPoint << "_CH_" << chan << ".csv"; 
              VI100_DcvUtil::DumpCapture(vMeasSample[SITE_1][idx], dumpDataPath.str().c_str());
            }

            if (idx < chanBOffset) { // Chan A
              measureIChA[SITE_1][idx] = MATH.Average(iMeasSample[SITE_1][idx]);
              measureVChA[SITE_1][idx] = MATH.Average(vMeasSample[SITE_1][idx]);
            }
            else { // Chan B
              measureIChB[SITE_1][idx-chanBOffset] = MATH.Average(iMeasSample[SITE_1][idx]);
              measureVChB[SITE_1][idx-chanBOffset]  = MATH.Average(vMeasSample[SITE_1][idx]);
            }
          }
          VI.ReadAlarms(pinMLPair);//clear alarm status

          int dlogId(setUp * 10000 + iRng * 1000 + testPoint * 100);
          double expectValue(0.0);
          double dummyVar(0.0);
          double loLim(0.0);
          double hiLim(0.0);
          stringstream limitName;
          double fvOffsetSpec = 0.0;
          double fvGainSpec = 0.0;
          double miOffsetSpec = 0.0;
          double miGainSpec = 0.0;
          double mvOffsetSpec = 0.0;
          double mvGainSpec = 0.0;
          double iclampOffsetSpec = 0.0;
          double iclampGainSpec = 0.0;
          double miCmrrSpec = 0.0;
          double miOffsetSpec_5mA = 0.0;
          double iclampOffsetSpec_5mA = 0.0;
          double miCmrrSpec_5mA = 0.0;

          limitName.str("");
          limitName << "FvOffsetSpec_" << VI100_DcvUtil::FVRanges[5] << "V" << limName;
          DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fvOffsetSpec, 0.0, 0.0, 0.0);
          limitName.str("");
          limitName << "FvGainSpec" << limName;
          DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, fvGainSpec, 0.0, 0.0, 0.0);
          limitName.str("");
          limitName << "MIOffsetSpec_" << std::setprecision(1) << Cosmos::AmperageValue(chAMeasureRange) << limName;
          DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miOffsetSpec, 0.0, 0.0, 0.0);
          limitName.str("");
          limitName << "MIGainSpec" << limName; 
          DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miGainSpec, 0.0, 0.0, 0.0);
          limitName.str("");
          limitName << "MvOffsetSpec_" << VI100_DcvUtil::MVRanges[6] << "V" << limName;
          DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, mvOffsetSpec, 0.0, 0.0, 0.0);
          limitName.str("");
          limitName << "MvGainSpec" << limName; 
          DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, mvGainSpec, 0.0, 0.0, 0.0);
          limitName.str("");
          limitName << "IClampOffsetSpec_" << std::setprecision(1) << Cosmos::AmperageValue(chAMeasureRange);
          DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, iclampOffsetSpec, 0.0, 0.0, 0.0);
          limitName.str("");
          limitName << "IClampGainSpec"; 
          DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, iclampGainSpec, 0.0, 0.0, 0.0);
          limitName.str("");
          limitName << "MI_Cmrr_" << std::setprecision(1) << Cosmos::AmperageValue(chAMeasureRange);
          DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miCmrrSpec, 0.0, 0.0, 0.0);

          limitName.str("");
          limitName << "MIOffsetSpec_5mA" << limName;
          DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miOffsetSpec_5mA, 0.0, 0.0, 0.0);
          limitName.str("");
          limitName << "IClampOffsetSpec_5mA";
          DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, iclampOffsetSpec_5mA, 0.0, 0.0, 0.0);
          limitName.str("");
          limitName << "MI_Cmrr_5mA";
          DiagSupportLib::GetTaskLimits(limitName.str().c_str(), dummyVar, dummyVar, miCmrrSpec_5mA, 0.0, 0.0, 0.0);

#if 0
          std::cout << "fvOffsetSpec: " << fvOffsetSpec << std::endl;
          std::cout << "fvGainSpec: " << fvGainSpec << std::endl;
          std::cout << "mvOffsetSpec: " << mvOffsetSpec << std::endl;
          std::cout << "mvGainSpec: " << mvGainSpec << std::endl;
          std::cout << "miOffsetSpec: " << miOffsetSpec << std::endl;
          std::cout << "miGainSpec: " << miGainSpec << std::endl;
          std::cout << "iclampOffsetSpec: " << iclampOffsetSpec << std::endl;
          std::cout << "iclampGainSpec: " << iclampGainSpec << std::endl;
          std::cout << "miCmrrSpec: " << miCmrrSpec << std::endl;
          std::cout << "miOffsetSpec_5mA: " << miOffsetSpec_5mA << std::endl;
          std::cout << "iclampOffsetSpec_5mA: " << iclampOffsetSpec_5mA << std::endl;
          std::cout << "miCmrrSpec_5mA: " << miCmrrSpec_5mA << std::endl;
#endif
          double forceVal = chAForceValue;
          if (setUp == 1 || setUp == 3)
            forceVal = chBForceValue;

          loLim = forceVal - (fabs(forceVal) * fvGainSpec + fvOffsetSpec) - (fabs(forceVal) * mvGainSpec + mvOffsetSpec);
          hiLim = forceVal + (fabs(forceVal) * fvGainSpec + fvOffsetSpec) + (fabs(forceVal) * mvGainSpec + mvOffsetSpec);

          double measureRange = chAMeasureRange;
          double chACLampValue = chAPosClampValue;
          if ((setUp == 0 || setUp == 2) && iRng < 5) {
            measureRange = 5e-3;
            chACLampValue = 5e-3;
          }
          std::stringstream measureDlogMsg;
          measureDlogMsg << "ChA Force: " << chAForceValue << "V / MV / IClamps " << std::setprecision(1) << Cosmos::AmperageValue(chACLampValue) 
            << " / Range " << std::setprecision(1) << Cosmos::AmperageValue(measureRange) << " / Setup " << setUp;
          expectValue = forceVal;
          if(VI100_DcvUtil::isSim())
            measureVChA[SITE_1] = expectValue;
          testPassed &= VI100_DcvUtil::DLog(
              /* testID    */ dlogId,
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

          measureRange = chBMeasureRange;
          double chBClampValue = chBPosClampValue;
          if ((setUp == 1 || setUp == 3) && iRng < 5) {
            measureRange = 5e-3;
            chBClampValue = 5e-3;
          }
          measureDlogMsg.str("");
          measureDlogMsg << "ChB Force: " << chBForceValue << "V / MV / IClamps " << std::setprecision(1) << Cosmos::AmperageValue(chBClampValue) 
            << " / Range " << std::setprecision(1) << Cosmos::AmperageValue(measureRange) << " / Setup " << setUp;
          dlogId += 10;
          if(VI100_DcvUtil::isSim())
            measureVChB[SITE_1] = expectValue;
          testPassed &= VI100_DcvUtil::DLog(
              /* testID    */ dlogId,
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


          expectValue = 0.04*chAMeasureRange;
          if (chAForceValue < 0) expectValue *= -1;
          measureRange = chAMeasureRange;
          if ((setUp == 0 || setUp == 2) && iRng < 5) {
            measureRange = 5e-3;
            loLim = expectValue - (fabs(expectValue) * iclampGainSpec + iclampOffsetSpec_5mA) - (fabs(expectValue) * miGainSpec + miOffsetSpec_5mA) - (fabs(chAForceValue)*miCmrrSpec_5mA);
            hiLim = expectValue + (fabs(expectValue) * iclampGainSpec + iclampOffsetSpec_5mA) + (fabs(expectValue) * miGainSpec + miOffsetSpec_5mA) + (fabs(chAForceValue)*miCmrrSpec_5mA);
          }
          else {
            loLim = expectValue - (fabs(expectValue) * iclampGainSpec + iclampOffsetSpec) - (fabs(expectValue) * miGainSpec + miOffsetSpec) - (fabs(chAForceValue)*miCmrrSpec);
            hiLim = expectValue + (fabs(expectValue) * iclampGainSpec + iclampOffsetSpec) + (fabs(expectValue) * miGainSpec + miOffsetSpec) + (fabs(chAForceValue)*miCmrrSpec);
          }

          measureDlogMsg.str("");
          measureDlogMsg << "ChA Force: " << chAForceValue << "V / MI / IClamps " << std::setprecision(1) << Cosmos::AmperageValue(chACLampValue) 
            << " / Range " << std::setprecision(1) << Cosmos::AmperageValue(measureRange) << " / Setup " << setUp;
          dlogId += 10;
          if(VI100_DcvUtil::isSim())
            measureIChA[SITE_1] = expectValue;
          testPassed &= VI100_DcvUtil::DLog(
              /* testID    */ dlogId,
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
          
          expectValue *= -1;
          measureRange = chBMeasureRange;
          if ((setUp == 1 || setUp == 3) && iRng < 5) {
            measureRange = 5e-3;
            loLim = expectValue - (fabs(expectValue) * iclampGainSpec + iclampOffsetSpec_5mA) - (fabs(expectValue) * miGainSpec + miOffsetSpec_5mA) - (fabs(chAForceValue)*miCmrrSpec_5mA);
            hiLim = expectValue + (fabs(expectValue) * iclampGainSpec + iclampOffsetSpec_5mA) + (fabs(expectValue) * miGainSpec + miOffsetSpec_5mA) + (fabs(chAForceValue)*miCmrrSpec_5mA);
          }
          else {
            loLim = expectValue - (fabs(expectValue) * iclampGainSpec + iclampOffsetSpec) - (fabs(expectValue) * miGainSpec + miOffsetSpec) - (fabs(chAForceValue)*miCmrrSpec);
            hiLim = expectValue + (fabs(expectValue) * iclampGainSpec + iclampOffsetSpec) + (fabs(expectValue) * miGainSpec + miOffsetSpec) + (fabs(chAForceValue)*miCmrrSpec);
          }

          measureDlogMsg.str("");
          measureDlogMsg << "ChB Force: " << chBForceValue << "V / MI / IClamps " << std::setprecision(1) << Cosmos::AmperageValue(chBClampValue) 
            << " / Range " << std::setprecision(1) << Cosmos::AmperageValue(measureRange) << " / Setup " << setUp;
          dlogId += 10;
          if(VI100_DcvUtil::isSim())
            measureIChB[SITE_1] = expectValue;
          testPassed &= VI100_DcvUtil::DLog(
              /* testID    */ dlogId,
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


          measureV_ChA[SITE_1][testPoint] = measureVChA[SITE_1];
          measureI_ChA[SITE_1][testPoint] = measureIChA[SITE_1];
          measureV_ChB[SITE_1][testPoint] = measureVChB[SITE_1];
          measureI_ChB[SITE_1][testPoint] = measureIChB[SITE_1];

          if (iRng < 4) {
            VI.SetMeasureIRange(pinMLPair, VI100_DcvUtil::r5mA);
            VI.SetClampsI(pinMLPair, VI100_DcvUtil::r5mA, -VI100_DcvUtil::r5mA);
          }
          else {
            VI.SetClampsI(pinMLPair, VI100_DcvUtil::r5mA, -VI100_DcvUtil::r5mA);
            VI.SetMeasureIRange(pinMLPair, VI100_DcvUtil::r5mA);
          }

          VI.ForceV(pinMLPair, 0);
          VI.Gate(pinMLPair, VI_GATE_OFF_LOZ);
          //double deltaTimer(Cosmos::CpuTickTime().time(start_Timer)); // stops the timer
          //std::cout<<" The Time it took is: "<< Cosmos::SecondsValue(deltaTimer)<<std::endl; // Prints the delta
        }
        int pinIdx(0);
        double expectValue(0.0);
        double cmrrLoLim(0.0);
        double cmrrHiLim(0.0);
        stringstream limitName;
        limitName << "IClamp_Cmrr_" << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]);
        DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expectValue, cmrrLoLim, cmrrHiLim, 0.0, 0.0, 0.0);
        cmrrLoLim *= 5;
        cmrrHiLim *= 5;

        for(utl_IPinMLIter pinItr = iPinMLChB.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
          int slot = (*pinItr).GetBoardSlot();
          int chan = (*pinItr).GetBoardChannel() + 1;

#if 0
          std::cout << "measureI_ChB[SITE_1][0][pinIdx]: " << measureI_ChB[SITE_1][0][pinIdx] << " measureV_ChB[SITE_1][0][pinIdx]: " << measureV_ChB[SITE_1][0][pinIdx] << std::endl;
          std::cout << "measureI_ChB[SITE_1][1][pinIdx]: " << measureI_ChB[SITE_1][1][pinIdx] << " measureV_ChB[SITE_1][1][pinIdx]: " << measureV_ChB[SITE_1][1][pinIdx] << std::endl;
          std::cout << "measureI_ChB[SITE_1][2][pinIdx]: " << measureI_ChB[SITE_1][2][pinIdx] << " measureV_ChB[SITE_1][2][pinIdx]: " << measureV_ChB[SITE_1][2][pinIdx] << std::endl;
          std::cout << "measureI_ChB[SITE_1][3][pinIdx]: " << measureI_ChB[SITE_1][3][pinIdx] << " measureV_ChB[SITE_1][3][pinIdx]: " << measureV_ChB[SITE_1][3][pinIdx] << std::endl;
#endif
          double negClampCmrr(0);
          double posClampCmrr(0);
          std::stringstream measureDlogMsgNeg;
          std::stringstream measureDlogMsgPos;
          measureDlogMsgNeg << "Negative Clamp Cmrr " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) << " (A/V) / Setup " << setUp;
          measureDlogMsgPos << "Positive Clamp Cmrr " << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) << " (A/V) / Setup " << setUp;

          
          if (setUp == 0 || setUp == 2) {
            negClampCmrr = (measureI_ChB[SITE_1][0][pinIdx] - measureI_ChB[SITE_1][1][pinIdx]) / (measureV_ChB[SITE_1][0][pinIdx] - measureV_ChB[SITE_1][1][pinIdx]);
            posClampCmrr = (measureI_ChB[SITE_1][3][pinIdx] - measureI_ChB[SITE_1][2][pinIdx]) / (measureV_ChB[SITE_1][3][pinIdx] - measureV_ChB[SITE_1][2][pinIdx]);
            measureDlogMsgNeg << " / ChB Q4";
            measureDlogMsgPos << " / ChB Q2";
          }
          else if (setUp == 1 || setUp == 3) {
            negClampCmrr = (measureI_ChA[SITE_1][0][pinIdx] - measureI_ChA[SITE_1][1][pinIdx]) / (measureV_ChA[SITE_1][0][pinIdx] - measureV_ChA[SITE_1][1][pinIdx]);
            posClampCmrr = (measureI_ChA[SITE_1][3][pinIdx] - measureI_ChA[SITE_1][2][pinIdx]) / (measureV_ChA[SITE_1][3][pinIdx] - measureV_ChA[SITE_1][2][pinIdx]);
            measureDlogMsgNeg << " / ChA Q3";
            measureDlogMsgPos << " / ChA Q1";
          }

          int dlogId(100000 + setUp * 10000 + iRng * 1000);

          if(VI100_DcvUtil::isSim())
            negClampCmrr = expectValue;
          testPassed &= GenericDlog::DLog(
              /* testID   */ dlogId,
              /* slot     */ slot,
              /* chan     */ chan,
              /* value    */ negClampCmrr,
              /* expected */ expectValue,
              /* loLim    */ cmrrLoLim,
              /* hiLim    */ cmrrHiLim,
              /* scaling  */ DCV::DLOG_SCALE_AUTO,
              /* units    */ DCV::DLOG_UNIT_AMP,
              /* comment  */ measureDlogMsgNeg.str().c_str(),
              /* numDigits*/ DCV::DlogDefaultPrecision,
              /*          */ DCV::STDF_RATIO_LINEAR);

          dlogId += 10;
          if(VI100_DcvUtil::isSim())
            negClampCmrr = expectValue;
          testPassed &= GenericDlog::DLog(
              /* testID   */ dlogId,
              /* slot     */ slot,
              /* chan     */ chan,
              /* value    */ posClampCmrr,
              /* expected */ expectValue,
              /* loLim    */ cmrrLoLim,
              /* hiLim    */ cmrrHiLim,
              /* scaling  */ DCV::DLOG_SCALE_AUTO,
              /* units    */ DCV::DLOG_UNIT_AMP,
              /* comment  */ measureDlogMsgPos.str().c_str(),
              /* numDigits*/ DCV::DlogDefaultPrecision,
              /*          */ DCV::STDF_RATIO_LINEAR);
        }
        if (verbose)
          std::cout << std::endl;
      } // irange
      VI100_DcvUtil::SafeMode(viAiPins);
      // Set IClamps and IRange to 500nA to avoid triggering hot-switches on the connect to calbus
      VI.SetClampsI(pinMLChA+pinMLChB, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
      VI.SetMeasureIRange(pinMLChA+pinMLChB, VI100_DcvUtil::r500nA);
      VI100_DcvUtil::ConnectChannelSwitches(iPinMLChA, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
      VI100_DcvUtil::ConnectKelvinSwitches(iPinMLChA, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
      VI100_DcvUtil::ConnectChannelSwitches(iPinMLChB, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
      VI100_DcvUtil::ConnectKelvinSwitches(iPinMLChB, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
    } // setup loop
  } // pin per seg loop

  VI.Initialize(viAPins);

  return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_CurrentClampCmrr::TaskCleanup(const utl_IPinML& iPins)
{
  //if (showDebug)
  //    cout << __PRETTY_FUNCTION__ << endl;

}

// ---------------------------------------------------------------------------
