/*************************************************************************\
 * (c) Copyright 2021-2025, Cohu, Inc.                                     *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_Noise.cpp
//
// Purpose:
// Noise checker. 
//
// History:
//
//////////////////////////////////////////////////////////////////////////

#include "VI100_Noise.h"
#include "config/phx_vi100/VI100Globals.h"
#include "UDSDiagSupport.h"                                     // DiagSupportLib::GetTaskParameter
#include "genericDlog.h"                                        // for GenericDlog::
#include "../check/VI100_Check_TestID_Registry.h"
#include "../common/VI100_DiagUtil.h"
#include "support_lib/vi100/config/vi100CalData.h"
#include <math.h>
#include <iomanip>
#include "cosmlib/numeric/EngValue.h"

#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "testerbus/manager/InstrumentTable.h"

using namespace LTXC;
using namespace LTXC::PHX_VI100;
using namespace UTL;
using namespace std;
using namespace DCV;

// ---------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus VI100_Noise::Execute(const utl_IPinML& iPins)
{
  string MVRangeNames[] = { "r1p25V", "r2p5V", "r5V", "r10V", "r25V", "r50V", "r100V" };

  UTL::PinML viAPins;
  utl_IPinML viAiPins;

  bool useStartMeasure(false);
  bool testPassed = true;
  int samples = 262144;
  bool doMVRange = false;
  bool doMIRange = false;
  bool doEDVT = false;
  bool dumpData = false;
  unsigned int mvRangeNum = 0;
  unsigned int miRangeNum = 0;
  unsigned int bwRangeNum = 0;
  unsigned int fvRangeNum = 1;
  int verbose = 0;
  bool plotTimeDomain = false;
  bool plotFreqDomain = false;
  double bwSel = 0;
  double iRangeSel = 0;
  double vRangeSel = 0;
  int itemSel = -1;
  double rLoadFI(0.5);    
  double rLoadFV(0.5);    
  double rLoad(0.0);    
  bool skipHigherBWs(true);
  bool RichDebug(false);
  bool breakBeforeStart(false);
  bool userMode(true);
  bool engrMode(false);
  bool shortInputChar(true);

  VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);

  DiagSupportLib::GetCharParameter("Verbose", verbose);
  DiagSupportLib::GetCharParameter("Samples", samples);
  DiagSupportLib::GetCharParameter("DoMVRange", doMVRange);
  DiagSupportLib::GetCharParameter("DoMIRange", doMIRange);
  DiagSupportLib::GetCharParameter("DoEDVT", doEDVT);//engineer mode
  DiagSupportLib::GetCharParameter("DumpData", dumpData);
  DiagSupportLib::GetCharParameter("PlotTimeDomain", plotTimeDomain);
  DiagSupportLib::GetCharParameter("PlotFreqDomain", plotFreqDomain);
  DiagSupportLib::GetCharParameter("BwSel", bwSel);
  DiagSupportLib::GetCharParameter("iRangeSel", iRangeSel);
  DiagSupportLib::GetCharParameter("vRangeSel", vRangeSel);
  DiagSupportLib::GetCharParameter("ItemSel", itemSel);
  DiagSupportLib::GetCharParameter("rLoadFI", rLoadFI);    
  DiagSupportLib::GetCharParameter("rLoadFV", rLoadFV);    
  DiagSupportLib::GetCharParameter("SkipHigherBWs", skipHigherBWs);
  DiagSupportLib::GetCharParameter("RichDebugFI", RichDebug);
  DiagSupportLib::GetCharParameter("BreakBeforeStart", breakBeforeStart);
  DiagSupportLib::GetCharParameter("ShortInputFI", shortInputChar);
  if(VI100_DcvUtil::isSim())
    samples = 2048;

  double binFreq = 2e6 / samples;        

  struct userModeTestPoint
  {
    double mvRange;
    double fvRange;
    double iRange;
    double bwRange;
    
    userModeTestPoint(
      double mvRange,
      double fvRange,
      double iRange,
      double bwRange) :
      mvRange(mvRange),
      fvRange(fvRange),
      iRange(iRange),
      bwRange(bwRange) {}
  };

  DCV::GenericDlog::useRegistry(VI100_ck_Registry);

  std::string taskName = DCVAPI::DiagSupportAPI::GetExternalName();
  if(taskName.compare("Engr Noise Chk") == 0) {
    GenericDlog::DLogTestTitle("Engr Noise Chk");
    userMode = false;
    engrMode = true;
  }
  else {
    GenericDlog::DLogTestTitle("Noise Chk");
    userMode = true;
    engrMode = false;
  }
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());  
  //item 0:Acquire grounded input Noise of the Measure Channels MV/MI
  //item 1:Acquire Composite Voltage Sourece and Measure Noise
  //[DEPRECATED]item 2:Measure Noise as a function of CM level, FI Mode:This will primaryily be part of EDVT only(+90%)
  //[DEPRECATED]item 3:Measure Noise as a function of CM level, FI Mode:This will primaryily be part of EDVT only(-90%)
  //[DEPRECATED]item 4:Measure Noise as a function of CM level, FV Mode:This will primaryily be part of EDVT only(+90%)
  //[DEPRECATED]item 5:Measure Noise as a function of CM level, FV Mode:This will primaryily be part of EDVT only(-90%)
  //item 6-9:BoardUser Mode.FV Mode Composite Noise testing
  //item 10-11:BoardUser Mode. FI Mode Composite Noise testing
  vector <userModeTestPoint> userModeTP = {
    // mvRnage | fvRnage | iRange | bwRnage //
    {       2.5,       10,    50e-3,   160e3 }, // item6: FIMV for GNDed, FVMV for Loopback
    {       2.5,      100,    50e-3,   160e3 }, // item7: FIMV for GNDed, FVMV for Loopback
    {        25,       10,    50e-3,   160e3 }, // item8: FIMV for GNDed, FVMV for Loopback 
    {        25,      100,    50e-3,   160e3 }, // item9: FIMV for GNDed, FVMV for Loopback
    {      1.25,      2.5,    50e-3,   160e3 }, // item10: FVMI for GNDed(shortInput), FIMI for Loopback
    {      1.25,      2.5,     5e-3,   160e3 }, // item11: FVMI for GNDed(shortInput), FIMI for Loopback
    {      1.25,      2.5,   500e-6,   160e3 }, // item12: FVMI for GNDed(shortInput), FIMI for Loopback
  };
  //Initialize the VI100
  VI.Initialize(viAPins);
  int startItem(0);
  int endItem(0);
  if(doEDVT) {//have to put EDVT loadboard
    startItem = 0;
    endItem = 6;
  }
  else if(engrMode) {
    startItem = 0;
    endItem = 2;
  }   
  else if(userMode) {
    startItem = 6;
    endItem = 13;
  }

  for(int item = startItem; item < endItem; ++item) {
    //std::cout << "Item: " << item << std::endl;
    if ((itemSel != -1) && (itemSel != item))
      continue;
    switch (item) {
      case 1: 
      case 2:
      case 3:
      case 10:
      case 11:
      case 12:
        rLoad = rLoadFI;
        break;
      case 0:
      case 4:
      case 5:
      case 6:
      case 7:
      case 8:
      case 9:
        rLoad = rLoadFV;
        break;
      default:
        rLoad = 0;
        break;
    }
    if(item == 0) {//current ranges and BW ranges
      if(doMVRange)
        mvRangeNum = PHX_VI100::MAX_MV_RANGES;
      else
        mvRangeNum = 1;//1.25V
      fvRangeNum = 1;
      miRangeNum = PHX_VI100::MAX_MI_RANGES;
      bwRangeNum = 8;//FI has 8 BW ranges
    }
    else if(item == 1) {//voltage ranges
      mvRangeNum = PHX_VI100::MAX_MV_RANGES;
      if(doMIRange)
        miRangeNum = PHX_VI100::MAX_MI_RANGES;
      else
        miRangeNum = 1;//MI range 500nA

      fvRangeNum = 1; 
      bwRangeNum = 6;//FV has 6 BW ranges
    }
    else if(item > 5 && item < 10) {
      mvRangeNum = PHX_VI100::MAX_MV_RANGES;
      miRangeNum = PHX_VI100::MAX_MI_RANGES;
      bwRangeNum = 6;//FV has 6 BW ranges
    }
    else if(item > 9 && item < 13) {
      mvRangeNum = PHX_VI100::MAX_MV_RANGES;
      miRangeNum = PHX_VI100::MAX_MI_RANGES;
      bwRangeNum = 8;//FI has 6 BW ranges
    }


    for(unsigned int fvRng = 0; fvRng < fvRangeNum; ++fvRng) {
    for(unsigned int vRng = 0; vRng < mvRangeNum; ++vRng) {
      if ((vRangeSel != 0) && (vRangeSel != VI100_DcvUtil::MVRanges[vRng]))
        continue;
      if (userMode == true && userModeTP[item-startItem].mvRange != VI100_DcvUtil::MVRanges[vRng])
        continue;
      VI.SetRailsV(viAPins, 1.5, -1.5);//Make sure the rail is minimum.
      VI.EnableAutomaticRails(viAPins);
      //VI.SetRailsV(viAPins, 25, -25, VI_RAILS_BALANCED);//Make sure the rail is minimum.

      for(unsigned int iRng = 0; iRng < miRangeNum; ++iRng) {
        if ((iRangeSel != 0) && (iRangeSel != VI100_DcvUtil::MIRanges[iRng]))
          continue;
        if (userMode == true && userModeTP[item-startItem].iRange != VI100_DcvUtil::MIRanges[iRng])
          continue;
        for(unsigned int bw = 0; bw < bwRangeNum; ++bw) {
          if ((bwSel != 0) && (bwSel !=  VI100_DcvUtil::BWRanges[bw]))
            continue;
          if (skipHigherBWs) {
            if ((VI100_DcvUtil::BWRanges[bw] == 320e3) || (VI100_DcvUtil::BWRanges[bw] == 640e3))
              continue;
          }
          if (userMode == true && userModeTP[item-startItem].bwRange != VI100_DcvUtil::BWRanges[bw])
            continue;
          
          int numLoops(2);
          double rLoadAct(rLoad);
          bool shortInput(false);
          double fiNoise(0.0);
          double fiNoiseData1(0.0);
          double fiNoiseData2(0.0);
          double fvNoise(0.0);
          double fvNoiseData1(0.0);
          double fvNoiseData2(0.0);
          stringstream fiNoiseDlogMsg;
          stringstream fvNoiseDlogMsg;
          // loop 0 added to measure Grounded Input Noise
          for (int i(0); i < numLoops; ++i) {
            if( i == 0) {
              if ((item >= 6) && (item <= 9 ))
                rLoad = 0.5;
              if ((item == 1) || (item == 10) || (item == 11 ) || (item == 12 )){
                shortInput = shortInputChar;
                rLoad = 0;                
              }
              if (item == 1)
                fvRangeNum = PHX_VI100::MAX_FV_RANGES;                
              if (item == 0) {
                fvRangeNum = 1;    
                rLoad = 0.5;
              }
            }
            else {
              if (item == 1)
                fvRangeNum = 1;                
              if (item == 0)
                fvRangeNum = PHX_VI100::MAX_FV_RANGES;                
            }
            // only connect the rLoad for the first channel and leave it connected for subsequent chans
            bool loadConnected(false);
            int numSegsConnected(0);
            for(int pin = 0; pin < PHX_VI100::MAX_CHANNELS_PER_SEGMENT; ++pin) {
              PinML testPins;
              utl_IPinML testiPins;
              VI100_DcvUtil::GetOneSpecificPinPerSegment(viAiPins, testPins, testiPins, pin);
              int numPins = testPins.GetNumPins();
              if(numPins == 0)
                continue;
              FloatM2D measureIData(numPins,samples, 0.0);
              FloatM2D measureVData(numPins,samples, 0.0);
              FloatM2D simData(numPins,samples, 0.0);
              FloatM2D measureVIData(numPins, 2 * samples, 0.0);     

              VI100_DcvUtil::SafeMode(testiPins);
              VI.SetClampsI(testPins, 10e-9);
              if(!loadConnected || (numPins > numSegsConnected)) {
                if (verbose) std::cout << "rLoad: " << rLoad << std::endl;
                if (rLoad != 0){
                  VI100_DcvUtil::ConnectVI100CalResistor(testiPins, rLoad, VI100_DcvUtil::CONNECT);//set currently pin
                  loadConnected = true;
                  numSegsConnected = numPins;
                  if (verbose) std::cout << "numSegsConnected: " << numSegsConnected << std::endl;
                }
              }
              if (rLoad == 0)
                VI100_DcvUtil::ConnectKelvinSwitches(testiPins, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND, VI100_DcvUtil::CONNECT);
              else
                VI100_DcvUtil::ConnectKelvinSwitches(testiPins, VI100_DcvUtil::HS_LCL | VI100_DcvUtil::LS_GND |  VI100_DcvUtil::HS_LS, VI100_DcvUtil::DISCONNECT);

              if(item  == 4 || item == 5) {
                VI100_DcvUtil::ConnectKelvinSwitches(testiPins, VI100_DcvUtil::HS_LCL, VI100_DcvUtil::CONNECT);
                VI100_DcvUtil::ConnectChannelSwitches(testiPins, VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
              }
              else {
                  if (rLoad != 0) {
                      // Set IClamps and IRange to 500nA to avoid triggering hot-switches on the connect to calbus
                      VI.SetClampsI(testPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
                      VI.SetMeasureIRange(testPins, VI100_DcvUtil::r500nA);
                      VI100_DcvUtil::ConnectChannelSwitches(testiPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::CONNECT);
                  }
              }

              if(doMVRange || item != 0)//item 1,2,3,4,5,6-11 need to set or doMVRange is true
                VI.SetMeasureVRange(testPins, VI100_DcvUtil::MVRanges[vRng]);
              if(doMIRange || item != 1)//item 0,2,3,4,5,6-11 need to set or doMIRange is true
                VI.SetMeasureIRange(testPins, VI100_DcvUtil::MIRanges[iRng]);

              std::stringstream ForceDlogMsg;                        
              bool fvMode(true);
              if(item == 0) {//current ranges and BW ranges
                if (RichDebug) {
                  VI100_DcvUtil::ConnectKelvinSwitches(testiPins, VI100_DcvUtil::LS_GND | VI100_DcvUtil::HS_LCL, VI100_DcvUtil::CONNECT);
                  VI100_DcvUtil::ConnectChannelSwitches(testiPins, VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);
                  VI100_DcvUtil::ConnectVI100CalResistor(testiPins, rLoad, VI100_DcvUtil::DISCONNECT, VI100_DcvUtil::HS_CAL_RLOAD );//set currently pin
                  VI100_DcvUtil::ConnectVI100CalResistor(testiPins, rLoad, VI100_DcvUtil::DISCONNECT, VI100_DcvUtil::HS_LS_MUX );//set currently pin
                }
                if (i == 0) {
                  VI.SetClampsV(testPins, 1.25, -1.25); 
                  VI.Gate(testPins, VI_GATE_OFF_HIZ);
                  VI.SetClampsV(testPins, 0.2, -0.2);
                  //VI.ForceI(testPins, 0.0, VI100_DcvUtil::MIRanges[iRng]);
                  VI.ForceI(testPins, 0.0, 500e-6);
                  ForceDlogMsg << "ForceI 0A / ";
                  fvMode = false;
                }
                else {
                  VI.Gate(testPins, VI_GATE_OFF_LOZ);
                  VI.SetClampsI(testPins, 10e-9);
                  VI.ForceV(testPins, 0.0, VI100_DcvUtil::FVRanges[fvRng]);
                  ForceDlogMsg << "ForceV 0V / "
                    << std::setprecision(3) << Cosmos::VoltageValue(VI100_DcvUtil::FVRanges[fvRng]) << "FVRange / ";
                  fvMode = true;
                }
                if (rLoad != 0)
                  ForceDlogMsg << "rLoad " << rLoad << "ohms / ";

              }
              else if(item == 1) {//voltage ranges
                if (i == 0) {
                  VI.Gate(testPins, VI_GATE_OFF_LOZ);
                  VI.SetClampsI(testPins, 10e-9);
                  VI.ForceV(testPins, 0.0, VI100_DcvUtil::FVRanges[fvRng]);
                  ForceDlogMsg << "ForceV 0V / "
                    << std::setprecision(3) << Cosmos::VoltageValue(VI100_DcvUtil::FVRanges[fvRng]) << "FVRange / ";
                  fvMode = true;
                }
                else {
                  VI.Gate(testPins, VI_GATE_OFF_LOZ);
                  VI.SetClampsV(testPins, 0.2, -0.2);
                  VI.ForceI(testPins, 0.0, VI100_DcvUtil::MIRanges[iRng]);
                  ForceDlogMsg << "ForceI 0A / ";
                  fvMode = false;
                }
                if (rLoad != 0)
                  ForceDlogMsg << "rLoad " << rLoad << "ohms / ";
              }
              else if(item > 5 && item < 10) {//UserMode FVMI
                if (i == 0) {
                  VI.Gate(testPins, VI_GATE_OFF_HIZ);
                  VI.SetClampsV(testPins, 0.2, -0.2);
                  //VI.ForceI(testPins, 0.0, VI100_DcvUtil::MIRanges[iRng]);
                  VI.ForceI(testPins, 0.0, 500e-6);
                  ForceDlogMsg << "ForceI 0A / ";
                  fvMode = false;
                }
                else {
                  VI.Gate(testPins, VI_GATE_OFF_LOZ);
                  VI.SetClampsI(testPins, 10e-9);
                  VI.ForceV(testPins, 0.0, userModeTP[item-startItem].fvRange);
                  ForceDlogMsg << "ForceV 0V / "
                    << std::setprecision(3) << Cosmos::VoltageValue(userModeTP[item-startItem].fvRange) << "FVRange / ";
                  fvMode = true;
                }
                if (rLoad != 0)
                  ForceDlogMsg << "rLoad " << rLoad << "ohms / ";
              }
              else if(item > 9 && item < 13) {//UserMode FIMV
               
                if (i == 0) {
                  VI.Gate(testPins, VI_GATE_OFF_LOZ);
                  VI.SetClampsI(testPins, 10e-9);
                  VI.ForceV(testPins, 0.0, userModeTP[item-startItem].fvRange);
                  ForceDlogMsg << "ForceV 0V / "
                    << std::setprecision(3) << Cosmos::VoltageValue(userModeTP[item-startItem].fvRange) << "FVRange / ";
                  fvMode = true;
                }
                else {
                  VI.Gate(testPins, VI_GATE_OFF_HIZ);
                  VI.SetClampsV(testPins, 0.2, -0.2);
                  VI.ForceI(testPins, 0.0, VI100_DcvUtil::MIRanges[iRng]);
                  ForceDlogMsg << "ForceI 0A / ";
                  fvMode = false;
                }
                if (rLoad != 0)
                  ForceDlogMsg << "rLoad " << rLoad << "ohms / ";
              }

              VI.SetBandwidth(testPins, VI100_DcvUtil::BWRanges[bw]);
              double waitTime = 12 * (1 / (2 * M_PI * VI100_DcvUtil::BWRanges[bw]));
              TIME.Wait(waitTime);
              VI.ClearMeasurements(testPins);
              VI.SetSamplesAverageCount(testPins, 1);                        
              VI.SetMeasureVRange(testPins, VI100_DcvUtil::MVRanges[vRng]);
              VI.SetMeasureSamples(testPins, samples);
              VI.Gate(testPins, VI_GATE_ON);
              VI.Wait(testPins);
              if (shortInput) {
                // Needs to be called after GateOn as that changes the IRange
                //std::cout << "Shorted Ammeter\n";
                Core::Resource allPinsRsrc(testiPins.GetFilteredTesterBusResource());              
                Core::Register &reg(hwc.getRegister());                  
                for (Core::SegmentRsrcIter segItr(allPinsRsrc); !segItr.atEnd(); ++segItr) {
                  reg.setResource(*segItr);        
                  reg.write(SEG1::VIC::DBG_PA_RNG,  0x4 | SEG1::VIC::DBG_PA_RNG_IRANGE_WE); // Write DBG_PA RNG IRANGE bits to 4
                }  // for segItr
              }
#ifdef DEBUG_DELAY
              Cosmos::MicroSecDelay::wait(3000);//3ms delay
#endif
              if (useStartMeasure) {
                VI.StartMeasure(testPins, VI_MEASURE_V_I, VI_MEASURE_SAMPLES, VI100_DcvUtil::MVRanges[vRng], samples, UTL_VOID, 1);
                VI.ReadMeasureSamples(testPins, measureVIData, simData);
              }
              else {
                if (breakBeforeStart) DCV::GenericDlog::DLogPassMessage(0, 0, 999, "Before Measure", "");                          
                VI.MeasureVSamples(testPins, measureVData, simData);
                VI.MeasureISamples(testPins, measureIData, simData);
              }

              int localPinIdx(0);
              // Proecess and dlog 1 chan at a time
              for(utl_IPinMLIter pinItr = testiPins.Begin(); !pinItr.End(); ++pinItr, ++localPinIdx) {
                int slot = (*pinItr).GetBoardSlot();
                int chan = (*pinItr).GetBoardChannel() + 1; 

                if (useStartMeasure) {
                  VP.Pick(measureVIData[SITE_1][localPinIdx], 0, 2, measureVData[SITE_1][localPinIdx], 0, 1, samples);
                  VP.Pick(measureVIData[SITE_1][localPinIdx], 1, 2, measureIData[SITE_1][localPinIdx], 0, 1, samples);
                }

                if (dumpData) {
                  if (i == 0) {
                    if (shortInput) {
                      std::stringstream dataPath;
                      dataPath << "/tmp/item" << item << "_" << std::setprecision(3) << MVRangeNames[vRng] << "_" 
                        << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) << "_" 
                        << std::setprecision(1) << Cosmos::FrequencyValue(VI100_DcvUtil::BWRanges[bw]) << "BW_VData_ShortedAmmeter.csv"; 
                      VI100_DcvUtil::DumpCapture(measureVData[SITE_1][localPinIdx], dataPath.str().c_str());  
                      dataPath.str("");
                      dataPath << "/tmp/item" << item << "_" << std::setprecision(3) << MVRangeNames[vRng] << "_" 
                        << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) << "_" 
                        << std::setprecision(1) << Cosmos::FrequencyValue(VI100_DcvUtil::BWRanges[bw]) << "BW_IData_ShortedAmmeter.csv";
                      VI100_DcvUtil::DumpCapture(measureIData[SITE_1][localPinIdx], dataPath.str().c_str());  
                    }
                    else {
                      std::stringstream dataPath;
                      dataPath << "/tmp/item" << item << "_" << std::setprecision(3) << MVRangeNames[vRng] << "_" 
                        << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) << "_" 
                        << std::setprecision(1) << Cosmos::FrequencyValue(VI100_DcvUtil::BWRanges[bw]) << "BW_VData_GroundedInput.csv"; 
                      VI100_DcvUtil::DumpCapture(measureVData[SITE_1][localPinIdx], dataPath.str().c_str());  
                      dataPath.str("");
                      dataPath << "/tmp/item" << item << "_" << std::setprecision(3) << MVRangeNames[vRng] << "_" 
                        << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) << "_" 
                        << std::setprecision(1) << Cosmos::FrequencyValue(VI100_DcvUtil::BWRanges[bw]) << "BW_IData_GroundedInput.csv";
                      VI100_DcvUtil::DumpCapture(measureIData[SITE_1][localPinIdx], dataPath.str().c_str());  
                    }
                  }
                  else {
                    std::stringstream dataPath;
                    dataPath << "/tmp/item" << item << "_" << std::setprecision(3) << MVRangeNames[vRng] << "_" 
                      << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) << "_" 
                      << std::setprecision(1) << Cosmos::FrequencyValue(VI100_DcvUtil::BWRanges[bw]) << "BW_VData.csv"; 
                    VI100_DcvUtil::DumpCapture(measureVData[SITE_1][localPinIdx], dataPath.str().c_str());  
                    dataPath.str("");
                    dataPath << "/tmp/item" << item << "_" << std::setprecision(3) << MVRangeNames[vRng] << "_" 
                      << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) << "_" 
                      << std::setprecision(1) << Cosmos::FrequencyValue(VI100_DcvUtil::BWRanges[bw]) << "BW_IData.csv";
                    VI100_DcvUtil::DumpCapture(measureIData[SITE_1][localPinIdx], dataPath.str().c_str());  
                  }
                }

                double specMultiple(0.0);

                Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
                if (instr) {
                  int variationId = std::stoul (instr->getId().variationId(), nullptr, 0);
                  if (instr->getId().partNum() == PHX_VI100::UTL_INSTRUMENT_PARTNUM_VI100_16) {                    
                    if (variationId >= 6)//PHX_VI100::MINIMUM_NEW_VI100_16_VARIATION_ID
                      specMultiple = 1;
                    else
                      specMultiple = 3;
                  }
                  else if (instr->getId().partNum() == PHX_VI100::UTL_INSTRUMENT_PARTNUM_VI100_32) {
                    if (variationId >= 3)//PHX_VI100::MINIMUM_NEW_VI100_32_VARIATION_ID
                      specMultiple = 1;
                    else
                      specMultiple = 3;
                  }
                }

                stringstream limitName;
                double loLim  = 0.0;
                double hiLim  = 0.0;
                double expectVal = 0.0;

                std::stringstream DlogMsg;
                int measureDlogId(vRng * 1000000 + 1000000 + iRng * 100000 + 100000 + bw * 10000 + 10000 + item * 1000 + 1000);

#if 1
                if (verbose) {
                  limitName << "V_RMS";
                  DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expectVal, loLim, hiLim, 0.0, 0.0, 0.0);
                  //RMS
                  FloatM vRMS = MATH.RMS(measureVData[SITE_1][localPinIdx]);
                  FloatM iRMS = MATH.RMS(measureIData[SITE_1][localPinIdx]);
                  DlogMsg << ForceDlogMsg.str() << std::setprecision(3) << Cosmos::VoltageValue(VI100_DcvUtil::MVRanges[vRng]) << " Range / " 
                    << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) << " Range / BW " 
                    << std::setprecision(1) << Cosmos::FrequencyValue(VI100_DcvUtil::BWRanges[bw]) << " Voltage RMS";
                  measureDlogId += 10;
                  testPassed &= GenericDlog::DLog(
                      /* testID   */ measureDlogId,
                      /* slot     */ slot,
                      /* chan     */ chan,
                      /* value    */ vRMS[SITE_1],
                      /* expected */ 0.0,
                      /* loLim    */ loLim * specMultiple,
                      /* hiLim    */ hiLim * specMultiple,
                      /* scaling  */ DCV::DLOG_SCALE_AUTO,
                      /* units    */ DCV::DLOG_UNIT_VOLT,
                      /* comment  */ DlogMsg.str().c_str(),
                      /* numDigits*/ DCV::DlogDefaultPrecision,
                      /*          */ DCV::STDF_RATIO_LINEAR);
                  limitName.str("");
                  limitName << "I_RMS";
                  DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expectVal, loLim, hiLim, 0.0, 0.0, 0.0);
                  DlogMsg.str("");
                  DlogMsg << ForceDlogMsg.str() << std::setprecision(3) << Cosmos::VoltageValue(VI100_DcvUtil::MVRanges[vRng]) << " Range / " 
                    << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) << " Range / BW " 
                    << std::setprecision(1) << Cosmos::FrequencyValue(VI100_DcvUtil::BWRanges[bw]) << " Current RMS";
                  measureDlogId += 10;
                  testPassed &= GenericDlog::DLog(
                      /* testID   */ measureDlogId,
                      /* slot     */ slot,
                      /* chan     */ chan,
                      /* value    */ iRMS[SITE_1],
                      /* expected */ 0.0,
                      /* loLim    */ loLim * specMultiple,
                      /* hiLim    */ hiLim * specMultiple,
                      /* scaling  */ DCV::DLOG_SCALE_MICRO,
                      /* units    */ DCV::DLOG_UNIT_AMP,
                      /* comment  */ DlogMsg.str().c_str(),
                      /* numDigits*/ DCV::DlogDefaultPrecision,
                      /*          */ DCV::STDF_RATIO_LINEAR);
                }
#endif

                // Standard Deviation
                // Remove the DC
                measureVData[SITE_1][localPinIdx] = measureVData[SITE_1][localPinIdx] - MATH.Average(measureVData[SITE_1][localPinIdx]);
                measureIData[SITE_1][localPinIdx] = measureIData[SITE_1][localPinIdx] - MATH.Average(measureIData[SITE_1][localPinIdx]);

                FloatM vStdDev = MATH.Sigma(measureVData[SITE_1][localPinIdx]);
                FloatM iStdDev = MATH.Sigma(measureIData[SITE_1][localPinIdx]);
                limitName.str("");
                if (item == 1)
                  limitName << "FV_";
                if (item > 5 && item < 13) {
                  limitName << "V_StdDev_MVRng_" << VI100_DcvUtil::MVRanges[vRng]
                    << "V_FVRng_" << userModeTP[item-startItem].fvRange
                    << "V_IRng_" << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng])
                    << "_" << i;
                }
                else {
                  limitName << "V_StdDev_" << VI100_DcvUtil::MVRanges[vRng] << "V";
                }
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expectVal, loLim, hiLim, 0.0, 0.0, 0.0);
                DlogMsg.str("");
                DlogMsg << ForceDlogMsg.str() << std::setprecision(3) << Cosmos::VoltageValue(VI100_DcvUtil::MVRanges[vRng]) << "MVRange / ";
                if ((item > 5 && item < 10) && (i == 0))
                  DlogMsg << std::setprecision(1) << Cosmos::AmperageValue(500e-6) << " Range / ";
                else
                  DlogMsg << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) << " Range / ";
                DlogMsg << "BW " << std::setprecision(1) << Cosmos::FrequencyValue(VI100_DcvUtil::BWRanges[bw]) << " Voltage StdDev";
                fvNoiseDlogMsg.str("");
                fvNoiseDlogMsg << DlogMsg.str();
                fvNoiseDlogMsg << " / FV Noise";

                measureDlogId += 10;
                if (i == 0) {
                  if (shortInput)
                    DlogMsg << " Shorted Ammeter Noise";
                  else
                    DlogMsg << " Grounded Noise";
                  measureDlogId += 1;
                }
                if((i != 0) || ((i == 0) && !fvMode)) {
                  if(i == 0) {
                    fvNoiseData1 = vStdDev[SITE_1];
                    DlogMsg << " / MV Noise";
                  }
                  else
                    fvNoiseData2 = vStdDev[SITE_1];
                  testPassed &= GenericDlog::DLog(
                      /* testID   */ measureDlogId,
                      /* slot     */ slot,
                      /* chan     */ chan,
                      /* value    */ vStdDev[SITE_1],
                      /* expected */ expectVal,
                      /* loLim    */ loLim * specMultiple,
                      /* hiLim    */ hiLim * specMultiple,
                      /* scaling  */ DCV::DLOG_SCALE_AUTO,
                      /* units    */ DCV::DLOG_UNIT_VOLT,
                      /* comment  */ DlogMsg.str().c_str(),
                      /* numDigits*/ DCV::DlogDefaultPrecision,
                      /*          */ DCV::STDF_RATIO_LINEAR);

                }
                limitName.str("");
                if (item == 1)
                  limitName << "FV_";
                if (item > 5 && item < 13) {
                  limitName << "I_StdDev_MVRng_" << VI100_DcvUtil::MVRanges[vRng]
                    << "V_FVRng_" << userModeTP[item-startItem].fvRange
                    << "V_IRng_" << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng])
                    << "_" << i;
                }
                else {
                  limitName << "I_StdDev_" << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]);
                }
                DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expectVal, loLim, hiLim, 0.0, 0.0, 0.0);
                DlogMsg.str("");
                DlogMsg << ForceDlogMsg.str() << std::setprecision(3) << Cosmos::VoltageValue(VI100_DcvUtil::MVRanges[vRng]) << "MVRange / ";
                if ((item > 5 && item < 10) && (i == 0))
                  DlogMsg << std::setprecision(1) << Cosmos::AmperageValue(500e-6) << " Range / ";
                else
                  DlogMsg << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) << " Range / ";
                DlogMsg  << "BW "<< std::setprecision(1) << Cosmos::FrequencyValue(VI100_DcvUtil::BWRanges[bw]) << " Current StdDev";
                fiNoiseDlogMsg.str("");                    
                fiNoiseDlogMsg << DlogMsg.str();
                fiNoiseDlogMsg << " / FI Noise";
                measureDlogId += 10;
                if (i == 0) {
                  if (shortInput)
                    DlogMsg << " Shorted Ammeter Noise";
                  else
                    DlogMsg << " Grounded Noise";
                  measureDlogId += 1;
                }
                if((i != 0) || ((i == 0) && fvMode)) {
                  if(i == 0) {
                    fiNoiseData1 = iStdDev[SITE_1];
                    DlogMsg << " / MI Noise";
                  }
                  else {
                    fiNoiseData2 = iStdDev[SITE_1];
                  }
                  testPassed &= GenericDlog::DLog(
                      /* testID   */ measureDlogId,
                      /* slot     */ slot,
                      /* chan     */ chan,
                      /* value    */ iStdDev[SITE_1],
                      /* expected */ expectVal,
                      /* loLim    */ loLim * specMultiple,
                      /* hiLim    */ hiLim * specMultiple,
                      /* scaling  */ DCV::DLOG_SCALE_MICRO,
                      /* units    */ DCV::DLOG_UNIT_AMP,
                      /* comment  */ DlogMsg.str().c_str(),
                      /* numDigits*/ DCV::DlogDefaultPrecision,
                      /*          */ DCV::STDF_RATIO_LINEAR);
                }

                if(i != 0 && fvMode) {
                  limitName.str("");
                  limitName << "V_StdDev_MVRng_" << VI100_DcvUtil::MVRanges[vRng]
                    << "V_FVRng_" << userModeTP[item-startItem].fvRange
                    << "V_IRng_" << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng])
                    << "_FV";
                  DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expectVal, loLim, hiLim, 0.0, 0.0, 0.0);
                  //fvNoiseDlogMsg << " / FV Noise";
                  fvNoise = MATH.Sqrt(fvNoiseData1 * fvNoiseData1 + fvNoiseData2 * fvNoiseData2);
                  measureDlogId = measureDlogId - 10 + 2;
                  testPassed &= GenericDlog::DLog(
                      /* testID   */ measureDlogId,
                      /* slot     */ slot,
                      /* chan     */ chan,
                      /* value    */ fvNoise,
                      /* expected */ expectVal,
                      /* loLim    */ loLim * specMultiple,
                      /* hiLim    */ hiLim * specMultiple,
                      /* scaling  */ DCV::DLOG_SCALE_AUTO,
                      /* units    */ DCV::DLOG_UNIT_VOLT,
                      /* comment  */ fvNoiseDlogMsg.str().c_str(),
                      /* numDigits*/ DCV::DlogDefaultPrecision,
                      /*          */ DCV::STDF_RATIO_LINEAR);
                }

                if((i != 0) && !fvMode) {
                  limitName.str("");
                  limitName << "I_StdDev_MVRng_" << VI100_DcvUtil::MVRanges[vRng]
                    << "V_FVRng_" << userModeTP[item-startItem].fvRange
                    << "V_IRng_" << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng])
                    << "_FI";
                  DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expectVal, loLim, hiLim, 0.0, 0.0, 0.0);
                  //fiNoiseDlogMsg << " / FI Noise";
                  fiNoise = MATH.Sqrt(fiNoiseData1 * fiNoiseData1 + fiNoiseData2 * fiNoiseData2);
                  measureDlogId += 3;
                  testPassed &= GenericDlog::DLog(
                      /* testID   */ measureDlogId,
                      /* slot     */ slot,
                      /* chan     */ chan,
                      /* value    */ fiNoise,
                      /* expected */ expectVal,
                      /* loLim    */ loLim * specMultiple,
                      /* hiLim    */ hiLim * specMultiple,
                      /* scaling  */ DCV::DLOG_SCALE_MICRO,
                      /* units    */ DCV::DLOG_UNIT_AMP,
                      /* comment  */ fiNoiseDlogMsg.str().c_str(),
                      /* numDigits*/ DCV::DlogDefaultPrecision,
                      /*          */ DCV::STDF_RATIO_LINEAR);
                }

                //FFT
                int totalBins = samples / 2;
                FloatM1D vFFT(totalBins + 1);
                FloatM1D iFFT(totalBins + 1);

                if (verbose || plotFreqDomain) {
                  vFFT[SITE_1] = MATH.PowerFFT(measureVData[SITE_1][localPinIdx]);
                  iFFT[SITE_1] = MATH.PowerFFT(measureIData[SITE_1][localPinIdx]);
                }

                if (verbose) {
                  //Voltage Noise
                  //Bin3 to Bin2833(15.2Hz to 22kHz)(uVrms)
                  int startBin = 2;//freq:15
                  int stopBin = 2883;//freq:21995
                  if(stopBin > (samples / 2))
                    stopBin = (samples / 2) - 1;//avoid to calculate FFT error when user change samples
                  double noiseB3toB2883(0.0);
                  double noiseB2(0.0);
                  for(int binIdx = startBin; binIdx <= stopBin; ++binIdx)
                    noiseB3toB2883 += vFFT[SITE_1][binIdx];

                  double noiseVpk(0.0);
                  if(VI100_DcvUtil::isSim())
                    noiseVpk =20 * MATH.Log(MATH.Sqrt(noiseB3toB2883) + 1e-27) - 10*MATH.Log((binFreq*(stopBin - startBin)) + 1e-27);//dBVpk/rtHz
                  else
                    noiseVpk =20 * MATH.Log(MATH.Sqrt(noiseB3toB2883)+ 1e-27) - 10*MATH.Log((binFreq*(stopBin - startBin)) + 1e-27);//dBVpk/rtHz
                  double noiseVrms = MATH.Sqrt(noiseB3toB2883)/MATH.Sqrt(2);//dBVRms/rtHz (Sqrt(2) = 1vrms)

                  if (verbose > 2) {
                    std::cout << "noiseVpkV(dBVpk/rtHz): " << noiseVpk << std::endl;
                    std::cout << "noiseVrmsV: " << noiseVrms << std::endl;
                  }

                  if(VI100_DcvUtil::isSim())
                    noiseVrms = 0.0;

                  limitName.str("");
                  limitName << "V_RMS_Noise";
                  DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expectVal, loLim, hiLim, 0.0, 0.0, 0.0);
                  DlogMsg.str("");
                  DlogMsg << ForceDlogMsg.str() << std::setprecision(3) << Cosmos::VoltageValue(VI100_DcvUtil::MVRanges[vRng]) << " Range / " 
                    << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) << " Range / BW " 
                    << std::setprecision(1) << Cosmos::FrequencyValue(VI100_DcvUtil::BWRanges[bw]) << " Voltage RMS Noise " <<  2 * binFreq << "Hz to " << 2883 * binFreq << "Hz";
                  measureDlogId += 10;
                  testPassed &= GenericDlog::DLog(
                      /* testID   */ measureDlogId,
                      /* slot     */ slot,
                      /* chan     */ chan,
                      /* value    */ noiseVrms,
                      /* expected */ expectVal,
                      /* loLim    */ loLim * specMultiple,
                      /* hiLim    */ hiLim * specMultiple,
                      /* scaling  */ DCV::DLOG_SCALE_MICRO,
                      /* units    */ DCV::DLOG_UNIT_VRMS,
                      /* comment  */ DlogMsg.str().c_str(),
                      /* numDigits*/ DCV::DlogDefaultPrecision,
                      /*          */ DCV::STDF_RATIO_LINEAR);

                  //Voltage Noise
                  //Bin2(7.6Hz to 15.2Hz)(uVpp)
                  noiseB2 = vFFT[SITE_1][2];
                  //double noiseVpp = 10 * MATH.Log(noiseB2 * 2 + 1e-15);
                  double noiseVpp = MATH.Sqrt(noiseB2) * 2;
                  if(VI100_DcvUtil::isSim())
                    noiseVpp = 0.0;

                  limitName.str("");
                  limitName << "V_P2P_Noise";
                  DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expectVal, loLim, hiLim, 0.0, 0.0, 0.0);
                  DlogMsg.str("");
                  DlogMsg << ForceDlogMsg.str() << std::setprecision(3) << Cosmos::VoltageValue(VI100_DcvUtil::MVRanges[vRng]) << " Range / " 
                    << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) << " Range / BW " 
                    << std::setprecision(1) << Cosmos::FrequencyValue(VI100_DcvUtil::BWRanges[bw]) << " Voltage Peak to Peak Noise " <<  1 * binFreq << "Hz to " << 2 * binFreq << "Hz";
                  measureDlogId += 10;
                  testPassed &= GenericDlog::DLog(
                      /* testID   */ measureDlogId,
                      /* slot     */ slot,
                      /* chan     */ chan,
                      /* value    */ noiseVpp,
                      /* expected */ expectVal,
                      /* loLim    */ loLim * specMultiple,
                      /* hiLim    */ hiLim * specMultiple,
                      /* scaling  */ DCV::DLOG_SCALE_MICRO,
                      /* units    */ DCV::DLOG_UNIT_VPP,
                      /* comment  */ DlogMsg.str().c_str(),
                      /* numDigits*/ DCV::DlogDefaultPrecision,
                      /*          */ DCV::STDF_RATIO_LINEAR);

                  //Current Noise
                  //Bin3 to Bin2833(15.2Hz to 22kHz)(Amp)
                  startBin = 2;//freq:15
                  stopBin = 2883;//freq:21995
                  if(stopBin > (samples / 2))
                    stopBin = (samples / 2) - 1;//avoid to calculate FFT error when user change samples
                  noiseB3toB2883 = 0.0;
                  noiseB2 = 0.0;
                  for(int binIdx = startBin; binIdx <= stopBin; ++binIdx)
                    noiseB3toB2883 += iFFT[SITE_1][binIdx];

                  if(VI100_DcvUtil::isSim())
                    noiseVpk = 20 * MATH.Log(MATH.Sqrt(noiseB3toB2883) + 1e-27) - 10*MATH.Log((binFreq*(stopBin - startBin)) + 1e-27);//dBVpk/rtHz
                  else
                    noiseVpk = 20 * MATH.Log(MATH.Sqrt(noiseB3toB2883)+ 1e-27) - 10*MATH.Log((binFreq*(stopBin - startBin))+ 1e-27);//dBVpk/rtHz
                  noiseVrms = MATH.Sqrt(noiseB3toB2883)/MATH.Sqrt(2);//dBVRms/rtHz (Sqrt(2) = 1vrms)

                  if (verbose > 2) {
                    std::cout << "noiseVpkI(dBVpk/rtHz): " << noiseVpk << std::endl;
                    std::cout << "noiseVrmsI: " << noiseVrms << std::endl;
                  }
                  if(VI100_DcvUtil::isSim())
                    noiseVrms = 0.0;

                  limitName.str("");
                  limitName << "I_RMS_Noise";
                  DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expectVal, loLim, hiLim, 0.0, 0.0, 0.0);
                  DlogMsg.str("");
                  DlogMsg << ForceDlogMsg.str() << std::setprecision(3) << Cosmos::VoltageValue(VI100_DcvUtil::MVRanges[vRng]) << " Range / " 
                    << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) << " Range / BW " 
                    << std::setprecision(1) << Cosmos::FrequencyValue(VI100_DcvUtil::BWRanges[bw]) << " Current RMS Noise " <<  2 * binFreq << "Hz to " << 2883 * binFreq << "Hz";
                  measureDlogId += 10;
                  testPassed &= GenericDlog::DLog(
                      /* testID   */ measureDlogId,
                      /* slot     */ slot,
                      /* chan     */ chan,
                      /* value    */ noiseVrms,
                      /* expected */ expectVal,
                      /* loLim    */ loLim * specMultiple,
                      /* hiLim    */ hiLim * specMultiple,
                      /* scaling  */ DCV::DLOG_SCALE_MICRO,
                      /* units    */ DCV::DLOG_UNIT_AMP,
                      /* comment  */ DlogMsg.str().c_str(),
                      /* numDigits*/ DCV::DlogDefaultPrecision,
                      /*          */ DCV::STDF_RATIO_LINEAR);

                  //Current Noise
                  //Bin2(7.6Hz to 15.2Hz)(Amp)
                  noiseB2 = iFFT[SITE_1][2];
                  //noiseVpp = 10 * MATH.Log(noiseB2 * 2 + 1e-15);//1e-15 avoid log calculation error
                  noiseVpp = MATH.Sqrt(noiseB2) * 2;
                  if (verbose > 1)                        
                    std::cout << "noiseVpp Bin 2 V: " << noiseVpp << std::endl;

                  if(VI100_DcvUtil::isSim())
                    noiseVpp = 0.0;

                  limitName.str("");
                  limitName << "I_P2P_Noise";
                  DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expectVal, loLim, hiLim, 0.0, 0.0, 0.0);
                  DlogMsg.str("");
                  DlogMsg << ForceDlogMsg.str() << std::setprecision(3) << Cosmos::VoltageValue(VI100_DcvUtil::MVRanges[vRng]) << " Range / " 
                    << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) << " Range / BW " 
                    << std::setprecision(1) << Cosmos::FrequencyValue(VI100_DcvUtil::BWRanges[bw]) << " Current Peak to Peak Noise " <<  1 * binFreq << "Hz to " << 2 * binFreq << "Hz";
                  measureDlogId += 10;
                  testPassed &= GenericDlog::DLog(
                      /* testID   */ measureDlogId,
                      /* slot     */ slot,
                      /* chan     */ chan,
                      /* value    */ noiseVpp,
                      /* expected */ expectVal,
                      /* loLim    */ loLim * specMultiple,
                      /* hiLim    */ hiLim * specMultiple,
                      /* scaling  */ DCV::DLOG_SCALE_MICRO,
                      /* units    */ DCV::DLOG_UNIT_AMP,
                      /* comment  */ DlogMsg.str().c_str(),
                      /* numDigits*/ DCV::DlogDefaultPrecision,
                      /*          */ DCV::STDF_RATIO_LINEAR);

                  //Voltage PeakSFDR Amp & Freq Loc
                  FloatM1D min_max(4);
                  min_max[SITE_1] = MATH.Xtrm(vFFT[SITE_1]);
                  double ampMax = MATH.Sqrt(min_max[SITE_1][0]);
                  double freqIdx = min_max[SITE_1][1];
                  double freqLocation = binFreq * freqIdx;
                  limitName.str("");
                  limitName << "V_SFDR_Amp";
                  DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expectVal, loLim, hiLim, 0.0, 0.0, 0.0);
                  DlogMsg.str("");
                  DlogMsg << ForceDlogMsg.str() << std::setprecision(3) << Cosmos::VoltageValue(VI100_DcvUtil::MVRanges[vRng]) << " Range / " 
                    << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) << " Range / BW " 
                    << std::setprecision(1) << Cosmos::FrequencyValue(VI100_DcvUtil::BWRanges[bw]) << " Voltage SFDR Amp";
                  measureDlogId += 10;
                  testPassed &= GenericDlog::DLog(
                      /* testID   */ measureDlogId,
                      /* slot     */ slot,
                      /* chan     */ chan,
                      /* value    */ ampMax,
                      /* expected */ expectVal,
                      /* loLim    */ loLim * specMultiple,
                      /* hiLim    */ hiLim * specMultiple,
                      /* scaling  */ DCV::DLOG_SCALE_AUTO,
                      /* units    */ DCV::DLOG_UNIT_VOLT,
                      /* comment  */ DlogMsg.str().c_str(),
                      /* numDigits*/ DCV::DlogDefaultPrecision,
                      /*          */ DCV::STDF_RATIO_LINEAR);
                  limitName.str("");
                  limitName << "V_SFDR_Freq_Loc";
                  DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expectVal, loLim, hiLim, 0.0, 0.0, 0.0);
                  DlogMsg.str("");
                  DlogMsg << ForceDlogMsg.str() << std::setprecision(3) << Cosmos::VoltageValue(VI100_DcvUtil::MVRanges[vRng]) << " Range / " 
                    << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) << " Range / BW " 
                    << std::setprecision(1) << Cosmos::FrequencyValue(VI100_DcvUtil::BWRanges[bw]) << " Voltage SFDR Freq Loc";
                  measureDlogId += 10;
                  testPassed &= GenericDlog::DLog(
                      /* testID   */ measureDlogId,
                      /* slot     */ slot,
                      /* chan     */ chan,
                      /* value    */ freqLocation,
                      /* expected */ expectVal,
                      /* loLim    */ loLim * specMultiple,
                      /* hiLim    */ hiLim * specMultiple,
                      /* scaling  */ DCV::DLOG_SCALE_AUTO,
                      /* units    */ DCV::DLOG_UNIT_HZ,
                      /* comment  */ DlogMsg.str().c_str(),
                      /* numDigits*/ DCV::DlogDefaultPrecision,
                      /*          */ DCV::STDF_RATIO_LINEAR);

                  //Current PeakSFDR Amp & Freq Loc
                  min_max[SITE_1] = MATH.Xtrm(iFFT[SITE_1]);
                  ampMax = MATH.Sqrt(min_max[SITE_1][0]);
                  freqIdx = min_max[SITE_1][1];
                  freqLocation = binFreq * freqIdx;
                  limitName.str("");
                  limitName << "I_SFDR_Amp";
                  DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expectVal, loLim, hiLim, 0.0, 0.0, 0.0);
                  DlogMsg.str("");
                  DlogMsg << ForceDlogMsg.str() << std::setprecision(3) << Cosmos::VoltageValue(VI100_DcvUtil::MVRanges[vRng]) << " Range / " 
                    << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) << " Range / BW " 
                    << std::setprecision(1) << Cosmos::FrequencyValue(VI100_DcvUtil::BWRanges[bw]) << " Current SFDR Amp";
                  measureDlogId += 10;
                  testPassed &= GenericDlog::DLog(
                      /* testID   */ measureDlogId,
                      /* slot     */ slot,
                      /* chan     */ chan,
                      /* value    */ ampMax,
                      /* expected */ expectVal,
                      /* loLim    */ loLim * specMultiple,
                      /* hiLim    */ hiLim * specMultiple,
                      /* scaling  */ DCV::DLOG_SCALE_AUTO,
                      /* units    */ DCV::DLOG_UNIT_AMP,
                      /* comment  */ DlogMsg.str().c_str(),
                      /* numDigits*/ DCV::DlogDefaultPrecision,
                      /*          */ DCV::STDF_RATIO_LINEAR);
                  limitName.str("");
                  limitName << "I_SFDR_Freq_Loc";
                  DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expectVal, loLim, hiLim, 0.0, 0.0, 0.0);
                  DlogMsg.str("");
                  DlogMsg << ForceDlogMsg.str() << std::setprecision(3) << Cosmos::VoltageValue(VI100_DcvUtil::MVRanges[vRng]) << " Range / " 
                    << std::setprecision(1) << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) << " Range / BW " 
                    << std::setprecision(1) << Cosmos::FrequencyValue(VI100_DcvUtil::BWRanges[bw]) << " Current SFDR Freq Loc";
                  measureDlogId += 10;
                  testPassed &= GenericDlog::DLog(
                      /* testID   */ measureDlogId,
                      /* slot     */ slot,
                      /* chan     */ chan,
                      /* value    */ freqLocation,
                      /* expected */ expectVal,
                      /* loLim    */ loLim * specMultiple,
                      /* hiLim    */ hiLim * specMultiple,
                      /* scaling  */ DCV::DLOG_SCALE_AUTO,
                      /* units    */ DCV::DLOG_UNIT_HZ,
                      /* comment  */ DlogMsg.str().c_str(),
                      /* numDigits*/ DCV::DlogDefaultPrecision,
                      /*          */ DCV::STDF_RATIO_LINEAR);
                } // if verbose

                if(plotTimeDomain) {
                  StringS1D headers(2);
                  ostringstream buff;
                  std::stringstream outFileName;
                  //MV
                  buff.str("");
                  outFileName.str("");
                  buff << "Slot_" << slot << "_Chan_" << chan << "_item_" << item << "_" << VI100_DcvUtil::MVRanges[vRng] << "V_" << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) << "_BW_" << VI100_DcvUtil::BWRanges[bw] << "_MV";
                  headers[0] = "Samples";
                  headers[1] = "V";
                  FloatS2D timeDomainVDataPlot(2, samples, 0.0);

                  // write data to text file
                  outFileName << "/tmp/" << buff.str().c_str();
                  timeDomainVDataPlot[1] = measureVData[SITE_1][localPinIdx];
                  for (int s = 0; s < samples; ++s) {
                    timeDomainVDataPlot[0][s] = s;
                  }
                  VI100_DcvUtil::WriteSVArray(timeDomainVDataPlot, headers, outFileName.str(), "\t");
                  std::string cmd = VI100_DcvUtil::composePlotCmd(timeDomainVDataPlot, outFileName.str(), 0, headers);
                  const char * y2Label="";
                  VI100_DcvUtil::xyPlot(cmd.c_str(),
                      outFileName.str().c_str(),
                      "Samples",          // x-axis label
                      "Amplitude(V)",     // y-axis label
                      buff.str().c_str(), // title
                      false,              // logarithmic scale for X
                      false,              // logarithmic scale for Y
                      0, // min X
                      samples, // max X
                      -5, // min Y
                      5, // max Y
                      y2Label, 
                      false, // persist
                      0,0, // Y2 min, Y2 max
                      false, // Autoscale X
                      true); // AutoScale Y
                  //MI
                  buff.str("");
                  outFileName.str("");
                  buff << "Slot_" << slot << "_Chan_" << chan << "_item_" << item << "_" << VI100_DcvUtil::MVRanges[vRng] << "V_" << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) << "_BW_" << VI100_DcvUtil::BWRanges[bw] << "_MI";
                  headers[0] = "Samples";
                  headers[1] = "A";
                  FloatS2D timeDomainIDataPlot(2, samples, 0.0);

                  // write data to text file
                  outFileName << "/tmp/" << buff.str().c_str();
                  timeDomainIDataPlot[1] = measureIData[SITE_1][localPinIdx];
                  for (int s = 0; s < samples; ++s) {
                    timeDomainIDataPlot[0][s] = s;
                  }
                  VI100_DcvUtil::WriteSVArray(timeDomainIDataPlot, headers, outFileName.str(), "\t");
                  cmd = VI100_DcvUtil::composePlotCmd(timeDomainIDataPlot, outFileName.str(), 0, headers);
                  VI100_DcvUtil::xyPlot(cmd.c_str(),
                      outFileName.str().c_str(),
                      "Samples",          // x-axis label
                      "Amplitude(A)",     // y-axis label
                      buff.str().c_str(), // title
                      false,              // logarithmic scale for X
                      false,              // logarithmic scale for Y
                      0, // min X
                      samples, // max X
                      -5, // min Y
                      5, // max Y
                      y2Label, 
                      false, // persist
                      0,0, // Y2 min, Y2 max
                      false, // Autoscale X
                      true); // AutoScale Y
                }
                if(plotFreqDomain) {
                  StringS1D headers(2);
                  ostringstream buff;
                  std::stringstream outFileName;
                  //vFFT
                  buff.str("");
                  outFileName.str("");

                  buff << "Slot_" << slot << "_Chan_" << chan << "_item_" << item << "_" << VI100_DcvUtil::MVRanges[vRng] << "V_" << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) << "_BW_" << VI100_DcvUtil::BWRanges[bw] << "_vFFT";
                  headers[0] = "Frequency(Hz)";
                  headers[1] = "Frequency Domain (dBc)";

                  FloatS2D freqDomainVDataPlot(2, totalBins + 1, 0.0);
                  vFFT = 10*MATH.Log(10*vFFT + 1e-27); // convert to dBm
                  freqDomainVDataPlot[1] = vFFT[SITE_1];
                  // write data to text file
                  outFileName << "/tmp/" << buff.str().c_str();
                  for (int f = 0; f < totalBins + 1; ++f) {
                    freqDomainVDataPlot[0][f] = f*binFreq;
                  }
                  VI100_DcvUtil::WriteSVArray(freqDomainVDataPlot, headers, outFileName.str(), "\t");
                  std::string cmd = VI100_DcvUtil::composePlotCmd(freqDomainVDataPlot, outFileName.str(), 0, headers);
                  VI100_DcvUtil::xyPlot(cmd.c_str(),
                      outFileName.str().c_str(),
                      "Frequency(Hz)",   // x-axis label
                      "dBc",             // y-axis label
                      buff.str().c_str(),  // title
                      false,             // logarithmic scale for X
                      false,             // logarithmic scale for Y
                      0,
                      totalBins + 1,
                      -160,
                      20,
                      "", 
                      false, // persist
                      0,0, // Y2 min, Y2 max
                      true, // Autoscale X
                      false); // AutoScale Y

                  //iFFT
                  buff.str("");
                  outFileName.str("");

                  buff << "Slot_" << slot << "_Chan_" << chan << "_item_" << item << "_" << VI100_DcvUtil::MVRanges[vRng] << "V_" << Cosmos::AmperageValue(VI100_DcvUtil::MIRanges[iRng]) << "_BW_" << VI100_DcvUtil::BWRanges[bw] << "_iFFT";
                  headers[0] = "Frequency(Hz)";
                  headers[1] = "Frequency Domain (dBc)";

                  FloatS2D freqDomainIDataPlot(2, totalBins + 1, 0.0);
                  iFFT = 10*MATH.Log(10*iFFT + 1e-27); // convert to dBm
                  freqDomainIDataPlot[1] = iFFT[SITE_1];
                  // write data to text file
                  outFileName << "/tmp/" << buff.str().c_str();
                  for (int f = 0; f < totalBins + 1; ++f) {
                    freqDomainIDataPlot[0][f] = f*binFreq;
                  }
                  VI100_DcvUtil::WriteSVArray(freqDomainIDataPlot, headers, outFileName.str(), "\t");
                  cmd = VI100_DcvUtil::composePlotCmd(freqDomainIDataPlot, outFileName.str(), 0, headers);
                  VI100_DcvUtil::xyPlot(cmd.c_str(),
                      outFileName.str().c_str(),
                      "Frequency(Hz)",   // x-axis label
                      "dBc",             // y-axis label
                      buff.str().c_str(),  // title
                      false,             // logarithmic scale for X
                      false,             // logarithmic scale for Y
                      0,
                      totalBins + 1,
                      -151,
                      -149,
                      "", 
                      false, // persist
                      0,0, // Y2 min, Y2 max
                      true, // Autoscale X
                      true); // AutoScale Y

                }
              } // pin iter

              if (fvMode)
                VI.Gate(testPins, VI_GATE_OFF_LOZ);
              else
                VI.Gate(testPins, VI_GATE_OFF_HIZ);
              //VI.SetBandwidth(testPins, VI100_DcvUtil::BW5k);

              if (shortInput) {
                Core::Resource allPinsRsrc(testiPins.GetFilteredTesterBusResource());              
                Core::Register &reg(hwc.getRegister());                  
                for (Core::SegmentRsrcIter segItr(allPinsRsrc); !segItr.atEnd(); ++segItr) {
                  reg.setResource(*segItr);        
                  reg.write(SEG1::VIC::DBG_PA_RNG,  0x0 | SEG1::VIC::DBG_PA_RNG_IRANGE_WE); // Write DBG_PA RNG IRANGE bits to 0
                }  // for segItr
              }

              // TODO: Is this needed?
              TIME.Wait(waitTime);

              // Set IClamps and IRange to 500nA to avoid triggering hot-switches on the connect to calbus
              VI.SetClampsI(testPins, VI100_DcvUtil::r500nA, -VI100_DcvUtil::r500nA);
              VI.SetMeasureIRange(testPins, VI100_DcvUtil::r500nA);
              VI100_DcvUtil::ConnectChannelSwitches(testiPins, VI100_DcvUtil::HF_CAL | VI100_DcvUtil::HS_CAL | VI100_DcvUtil::LS_CAL, VI100_DcvUtil::DISCONNECT);                        
              VI100_DcvUtil::ConnectKelvinSwitches(testiPins, VI100_DcvUtil::LS_GND | VI100_DcvUtil::HS_LCL, VI100_DcvUtil::CONNECT);                        
              VI.Gate(testPins, VI_GATE_OFF_LOZ);
              VI.SetBandwidth(testPins, VI100_DcvUtil::BW5k);
            } // pin loop
            VI100_DcvUtil::ConnectVI100CalResistor(viAiPins, rLoad, VI100_DcvUtil::DISCONNECT);
            VI100_DcvUtil::ConnectChannelSwitches(viAiPins, VI100_DcvUtil::IO_RLY_ALL, VI100_DcvUtil::DISCONNECT);
            rLoad =  rLoadAct;
            shortInput = false;
          } // i loop
        } // bw
      } // irange
    } //vrange
    } //fvrange
    //In order to avoid bandwidth errors when we change Force type. We need to set the bandwidth to the default value.
    VI.SetBandwidth(viAPins, VI100_DcvUtil::BW5k);
  } // item sel

  return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// ---------------------------------------------------------------------------

void VI100_Noise::TaskCleanup(const utl_IPinML& iPins)
{
  //if (showDebug)
  //    cout << __PRETTY_FUNCTION__ << endl;

  UTL::PinML viAPins;
  utl_IPinML viAiPins;
  VI100_DcvUtil::getAPins(iPins, viAPins, viAiPins);
  VI.SetBandwidth(viAPins, VI100_DcvUtil::BW5k);
  
  Core::Resource allPinsRsrc(viAiPins.GetFilteredTesterBusResource());              
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());                  
  for (Core::SegmentRsrcIter segItr(allPinsRsrc); !segItr.atEnd(); ++segItr) {
    reg.setResource(*segItr);        
    reg.write(SEG1::VIC::DBG_PA_RNG,  0x0 | SEG1::VIC::DBG_PA_RNG_IRANGE_WE); // Write DBG_PA RNG IRANGE bits to 0
  }  // for segItr
  VI.SetBandwidth(viAPins, VI100_DcvUtil::BW5k);
  VI.Initialize(viAPins);
}

// ---------------------------------------------------------------------------
