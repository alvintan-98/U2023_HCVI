/****************************************************************************\
* (c) Copyright 2020, Cohu, Inc.                                             *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of Cohu. Unless otherwise agreed to in writing         *
*   by Cohu, you have no license to use or exploit this program, and         *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of Cohu. All Rights Reserved.                   *
\****************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: WDSP_ClockPerformanceTest.cpp
//
// Purpose: Verify the clock broadband noise and spur performance meets the
// WDSP/D Specification. See Section 5 "Clock Performance Tests" in the Verify
// design doc: 
// http://pdeng.ltx.com/projects/swordfish/phase3-design/DCV/WDSP_DCV_Verify_Description.docx
//
// History:
//          01/02/2020 Sukhjot Bassi  Rev. 1.0  Created
//          05/27/2020 Sukhjot Bassi  Rev. 2.0  Updated Phase Noise Verify
//
//////////////////////////////////////////////////////////////////////////

#include "WDSP_ClockPerformanceTest.h"
#include "../common/WDSP_FactoryCalData.h"
#include "support_lib/wdsp_dig/WDSPConfigSupport.h"
#include "support_lib/wdsp_dig/WDSPSupport.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/InstrumentTable.h"
#include "instrument_generic/generic/Instrument.h"
#include "core/instrument_generic/generic/InstrumentModule.h"
#include "../common/WDSP_DiagUtil.h"
#include "include/dev/UnisonDriver.h"
#include "XDB/Phoenix/derived/registers/WDSP_DIG.h"
#include "genericDlog.h"
#include "WDSP_Verify_TestID_Registry.h"
#include "UDSDiagSupport.h" 
#include "GNUplotSV.h"
#include "rssgs.h"
#include "testerbus/hwaccess/HWContext.h"
#include <math.h>
#include <iostream> // std::cout, std::fixed
#include <iomanip>  // std::setprecision
#include <unistd.h> //access
#include <algorithm> // std::sort

using namespace LTXC;
using namespace Core;
using namespace DCV;
using namespace DCVAPI;
using namespace LTXC::WDSP_DIG;

namespace {
  FloatS1D SlidingAvg(double phaseNoiseAvgRatio, FloatS1D inputData) {
    int inputDataSize = inputData.GetSize();
    FloatS1D outputData(inputDataSize);
    double runningSum(0);
    int prevStartBin(0);
    int prevStopBin(0);
    for (int i(0); i < inputDataSize; ++i) {
      int binsToAvg(i*phaseNoiseAvgRatio);
      int startBin(i-binsToAvg);
      int stopBin(i+binsToAvg);
      if (stopBin >= inputDataSize)
        stopBin = inputDataSize - 1;
      if (startBin < 0)
        startBin = 0;

      if (binsToAvg == 0) {
        outputData[i] = inputData[i];
        runningSum = inputData[i];
      }
      else {
        // StartBin will always be the same as prev or prev+1
        if (startBin != prevStartBin)
          runningSum -= inputData[prevStartBin];

        // StopBin could increment by more than 1
        while (prevStopBin != stopBin) {
          runningSum += inputData[prevStopBin+1];
          ++prevStopBin;
        } // while (prevStopBin != stopBin)

        outputData[i] = runningSum / (stopBin-startBin+1);
      } // else
     
      prevStartBin = startBin;
      prevStopBin = stopBin;
    } // for loop
    return outputData;
  }

  FloatS AverageSpectrumArray(int binToAvg, double phaseNoiseAvgRatio, int spurWidth, FloatS1D inputData) {
    int inputDataSize = inputData.GetSize();
    int numBinsToAvg(binToAvg*phaseNoiseAvgRatio);

    if (numBinsToAvg == 0)
      return binToAvg;

    int startBin(binToAvg-numBinsToAvg);
    int stopBin(binToAvg+numBinsToAvg);
    if (stopBin >= inputDataSize)
      stopBin = inputDataSize - 1;
    if (startBin < 0)
      startBin = 0;

    //std::cout << "Current Bin: " << idx << "\tStartBin: " << startBin << "\tStopBin: " << stopBin << std::endl;
    int spurWidthStart(binToAvg-spurWidth);
    int spurWidthStop(binToAvg+spurWidth);
    if (spurWidthStart < 0)
      spurWidthStart = 0;
    if (spurWidthStop >= inputData.GetSize())
      spurWidthStop = inputData.GetSize() - 1;

    double sum(0);
    int binsAveraged(0);
    for(int i(startBin); i < stopBin; ++i) {
      // Do not include the binToAvg +/- spurWidth in the average
      // Include the Spur width
      if ((i >= spurWidthStart) && (i <= spurWidthStop))
        continue;
      sum += inputData[i];
      ++binsAveraged;
    }
    // Create log values and scale to dBc
    return sum/binToAvg;
  }

  void DumpPhaseNoiseS1D(const FloatS1D &fresult1D, const char* fileName, int binSize)
  {
    std::ofstream myFile;
    myFile.open(fileName);

    std::cout << "Dumping data to " << fileName << std::endl;

    // Add values
    for (int idx(0); idx < fresult1D.GetSize(1); ++idx)
      myFile << (binSize*idx)<< "," << fresult1D[idx] << std::endl;
    myFile.close();
  }

  FloatS1D SComplexMultiply(FloatS1D inAry1, FloatS1D inAry2, UnsignedS offset2, UnsignedS increment2, 
       UnsignedS offset3, UnsignedS increment3, UnsignedS length )
  {
    FloatS1D in1(length * 2);
    FloatS1D in2(length * 2);
    FloatS1D outAry(length * 2,-999);

    FloatS1D s(length);
    s = inAry1[0];
    VP.Pick(s, 0, 1, in1, 0, increment2 * 2, length);
    s = inAry1[1];
    VP.Pick(s , 0, 1, in1, 1, increment2 * 2, length);
    VP.Pick(inAry2, offset2 * 2, increment2 * 2, in2, 0, 2, length);
    VP.Pick(inAry2, offset2 * 2 + 1, increment2 * 2, in2, 1, 2, length);
    in1 = MATH.ComplexMultiply(in1, in2);
    VP.Pick(in1, 0, 2, outAry, offset3 * 2, increment3 * 2, length);
    VP.Pick(in1, 1, 2, outAry, offset3 * 2 + 1, increment3 * 2, length);
    return outAry;    
  }

  // Driver function to sort the vector elements by the second element of the
  // pair in descending order
  bool sortBySecDesc(const std::pair<int,double> &a, const std::pair<int,double> &b)
  {
    return (a.second > b.second);
  }
}


LTXC::DCVAPI::DiagStatus WDSP_ClockSpursPhaseNoiseTestFilterArray::Execute(const utl_IPinML& iPins)
{
  bool testPassed = true;
  double expect = 0.0;
  double loLim  = 0.0;
  double hiLim  = 0.0;
  bool isSim = Core::TesterBusIf::isSimMode();    

  DCV::GenericDlog::useRegistry(WDSP_vrf_Registry);
  DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  bool enablePlot(false);
  bool saveDataPerFreq(false);
  bool enablePlotPhaseNoise(false);
  bool EnableSpurPlot(false);
  double xAxisMin(0);
  double xAxisMax(0); // 0 means all samples
  double SumPlotMaxPhaseNoise(-90);
  double SumPlotMinPhaseNoise(-140);
  double SumPlotMaxJitter(200);
  double SumPlotMinJitter(60);
  double PhNoisePlotMax(-50);
  double PhNoisePlotMin(-150);
  bool logxAxis(false);
  bool logyAxis(false);
  bool logScale(false);
  int verbose(0);
  // 0x0001 - Basic Debug
  // 0x0010 - More Debug Info
  // 0x0100 - Dump Debug Files
  // 0x1000 - Sorted Array Algorithm Info
  bool saveCapture(false);
  bool saveDataOnFail(false);
  bool applyCal(true); 
  int genSlot(194);  
  int cbitSlot(0); // CBits used to control muxes 
  // Frequency Sweep for Ch 1A
  double adcClkStart1(1.8e9);
  double adcClkStop1(2.7e9);
  double adcClkStep1(1.0e6);
  // Frequency Sweep for Ch 1B
  double adcClkStart2(1.8e9);
  double adcClkStop2(2.7e9);
  double adcClkStep2(100e6);
  // Frequency Sweep for Ch 2A
  double adcClkStart3(1.8e9);
  double adcClkStop3(2.7e9);
  double adcClkStep3(100e6);
  // Frequency Sweep for Ch 2B
  double adcClkStart4(1.8e9);
  double adcClkStop4(2.7e9);
  double adcClkStep4(100e6);
  // Frequency Sweep for Ch 3A
  double adcClkStart5(1.8e9);
  double adcClkStop5(2.7e9);
  double adcClkStep5(100e6);
  // Frequency Sweep for Ch 3B
  double adcClkStart6(1.8e9);
  double adcClkStop6(2.7e9);
  double adcClkStep6(100e6);
  // Frequency Sweep for Ch 4A
  double adcClkStart7(1.8e9);
  double adcClkStop7(2.7e9);
  double adcClkStep7(100e6);
  // Frequency Sweep for Ch 4B
  double adcClkStart8(1.8e9);
  double adcClkStop8(2.7e9);
  double adcClkStep8(100e6);
  int decimation(16);
  double binRes(0); // FFT Bin resolution will depend on samples and change per freq, unless not 0 
  int samplesReq(1048576);
  bool isComplex(true);
  double ncoFreq(100e6); // Will change within freq loop
  double ncoFreqProp(84.393984e6);
  double sourceFreq(0); // Will change within freq loop
  double sourceLevel(8.0); // 8 dBm
  double maxOutputPower(15.0);
  double jittLowFreq(10e3);
  double jittHighFreq(20e6);
  double phaseNoiseAvgRatio = 0.2; // +/- 20%
  int spurWidth = 2;
  int testChan(1);
  int testRelId(0);
  double spurAboveAvg(11.0); //dB
  double minSpur(-100.0); //dBc, don't care about spurs below this
  double avgPhaseCalcThreshold = -80.0; // dBc, max spur to include in calculation of avg phase noise
  int retestsOnFail(0); // 0 means no retest
  auto dataPath = "";

  // convRate = Clk1074MHz/cycles * PLLMuliplier
  double clk1074 = pow(2,30);
  int pllMultiplier(16);

  const WDSPSupport &suppRef(WDSPSupport::reference());
  bool isDmdx = suppRef.IsDmdx();

  struct BoundaryVals
  {
    int cylesTimes2;
    double lowerBoundary;
    double upperBoundary;
  };

  // cycles multiplied by 2 to always get integer vals
  std::vector<BoundaryVals> boundaryVals = {
  // cycles*2    lowerBound                                  upperBound
    {13,         ((clk1074/(13.0/2)*pllMultiplier)-1.0e6),  ((clk1074/(13.0/2)*pllMultiplier)+1.0e6)},
    {14,         ((clk1074/(14.0/2)*pllMultiplier)-1.0e6),  ((clk1074/(14.0/2)*pllMultiplier)+1.0e6)},
    {15,         ((clk1074/(15.0/2)*pllMultiplier)-1.0e6),  ((clk1074/(15.0/2)*pllMultiplier)+1.0e6)},
    {16,         ((clk1074/(16.0/2)*pllMultiplier)-1.0e6),  ((clk1074/(16.0/2)*pllMultiplier)+1.0e6)},
    {17,         ((clk1074/(17.0/2)*pllMultiplier)-1.0e6),  ((clk1074/(17.0/2)*pllMultiplier)+1.0e6)},
    {18,         ((clk1074/(18.0/2)*pllMultiplier)-1.0e6),  ((clk1074/(18.0/2)*pllMultiplier)+1.0e6)},
    {19,         ((clk1074/(19.0/2)*pllMultiplier)-1.0e6),  ((clk1074/(19.0/2)*pllMultiplier)+1.0e6)},
  };

  // Wider limits for +/- 0.5MHz of truncation spurs
  double truncationSpurWidth(0.5e6);
  std::vector<double> truncationSpurBoundaryVals = { 2.06159e9, 2.24085e9, 2.684355e9 };

  DiagSupportLib::GetCharParameter("Verbose", verbose);
  DiagSupportLib::GetCharParameter("EnablePlotsPerFreq", enablePlot);
  DiagSupportLib::GetCharParameter("SaveDataPerFreq", saveDataPerFreq);
  DiagSupportLib::GetCharParameter("EnableSummaryPlot", enablePlotPhaseNoise);
  DiagSupportLib::GetCharParameter("EnableSpurPlot", EnableSpurPlot);
  DiagSupportLib::GetCharParameter("xAxisMin", xAxisMin);
  DiagSupportLib::GetCharParameter("xAxisMax", xAxisMax);
  DiagSupportLib::GetCharParameter("SumPlotMinPhaseNoise", SumPlotMinPhaseNoise);
  DiagSupportLib::GetCharParameter("SumPlotMaxPhaseNoise", SumPlotMaxPhaseNoise);
  DiagSupportLib::GetCharParameter("SumPlotMinJitter", SumPlotMinJitter);
  DiagSupportLib::GetCharParameter("SumPlotMaxJitter", SumPlotMaxJitter);
  DiagSupportLib::GetCharParameter("PhNoisePlotMin", PhNoisePlotMin);
  DiagSupportLib::GetCharParameter("PhNoisePlotMax", PhNoisePlotMax);
  DiagSupportLib::GetCharParameter("LogScale", logScale);
  DiagSupportLib::GetCharParameter("SaveCapture", saveCapture);
  DiagSupportLib::GetCharParameter("SaveDataOnFail", saveDataOnFail);
  DiagSupportLib::GetCharParameter("ApplyCal", applyCal);
  DiagSupportLib::GetCharParameter("GeneratorSlot", genSlot);
  if (isDmdx)
    DiagSupportLib::GetCharParameter("CbitSlot_DMDx", cbitSlot);  
  else
    DiagSupportLib::GetCharParameter("CbitSlot_PAx", cbitSlot);  
  // Allow to override CBIT slot with env variable
  if (getenv("WDSP_CBIT_SLOT")) {
    int cbitSlotOverride = std::stoi(getenv("WDSP_CBIT_SLOT"));
    if (cbitSlotOverride != cbitSlot)
      cbitSlot = cbitSlotOverride;
  }
  DiagSupportLib::GetCharParameter("AdcClkStart1", adcClkStart1);
  DiagSupportLib::GetCharParameter("AdcClkStop1", adcClkStop1);
  DiagSupportLib::GetCharParameter("AdcClkStep1", adcClkStep1);
  DiagSupportLib::GetCharParameter("AdcClkStart2", adcClkStart2);
  DiagSupportLib::GetCharParameter("AdcClkStop2", adcClkStop2);
  DiagSupportLib::GetCharParameter("AdcClkStep2", adcClkStep2);
  DiagSupportLib::GetCharParameter("AdcClkStart3", adcClkStart3);
  DiagSupportLib::GetCharParameter("AdcClkStop3", adcClkStop3);
  DiagSupportLib::GetCharParameter("AdcClkStep3", adcClkStep3);
  DiagSupportLib::GetCharParameter("AdcClkStart4", adcClkStart4);
  DiagSupportLib::GetCharParameter("AdcClkStop4", adcClkStop4);
  DiagSupportLib::GetCharParameter("AdcClkStep4", adcClkStep4);
  DiagSupportLib::GetCharParameter("AdcClkStart5", adcClkStart5);
  DiagSupportLib::GetCharParameter("AdcClkStop5", adcClkStop5);
  DiagSupportLib::GetCharParameter("AdcClkStep5", adcClkStep5);
  DiagSupportLib::GetCharParameter("AdcClkStart6", adcClkStart6);
  DiagSupportLib::GetCharParameter("AdcClkStop6", adcClkStop6);
  DiagSupportLib::GetCharParameter("AdcClkStep6", adcClkStep6);
  DiagSupportLib::GetCharParameter("AdcClkStart7", adcClkStart7);
  DiagSupportLib::GetCharParameter("AdcClkStop7", adcClkStop7);
  DiagSupportLib::GetCharParameter("AdcClkStep7", adcClkStep7);
  DiagSupportLib::GetCharParameter("AdcClkStart8", adcClkStart8);
  DiagSupportLib::GetCharParameter("AdcClkStop8", adcClkStop8);
  DiagSupportLib::GetCharParameter("AdcClkStep8", adcClkStep8);
  DiagSupportLib::GetCharParameter("NcoFreqAt1.8G", ncoFreqProp);
  DiagSupportLib::GetCharParameter("Decimation", decimation);
  DiagSupportLib::GetCharParameter("Samples", samplesReq);
  DiagSupportLib::GetCharParameter("BinResolution", binRes);
  DiagSupportLib::GetCharParameter("SourceLevel(dBm)", sourceLevel);
  DiagSupportLib::GetCharParameter("MaxOutputPower", maxOutputPower);
  DiagSupportLib::GetCharParameter("JittLowFreq", jittLowFreq);
  DiagSupportLib::GetCharParameter("JittHighFreq", jittHighFreq);
  DiagSupportLib::GetCharParameter("PhaseNoiseAvgRatio", phaseNoiseAvgRatio);
  DiagSupportLib::GetCharParameter("SpurWidth", spurWidth);
  DiagSupportLib::GetCharParameter("SpurAboveAvg", spurAboveAvg);
  DiagSupportLib::GetCharParameter("MinSpur", minSpur);
  DiagSupportLib::GetCharParameter("RetestsOnFail", retestsOnFail);
  DiagSupportLib::GetTaskParameter("TestChan", testChan, 1);  
  DiagSupportLib::GetTaskParameter("TestRelId", testRelId, 0);  
  DiagSupportLib::GetCharParameter("SaveDataPath", dataPath);
  DiagSupportLib::GetCharParameter("AvgPhaseCalcThreshold", avgPhaseCalcThreshold);

  // Get OVI Cbits to control Muxes
  // cbits 1(lsb) to 4(msb) will control chan selections
  // cbits 5(lsb) to 8(msb) will control filter selections
  PinML chanCtrlPins;
  PinML filterCtrlPins;
  for (int i(4); i > 0; --i) {
    std::stringstream chanRsrc, filtRsrc;
    chanRsrc << "Slot" << cbitSlot << "_CBIT_" << (i);
    filtRsrc << "Slot" << cbitSlot << "_CBIT_" << (i+4);
    PinML chanPin(chanRsrc.str().c_str());
    PinML filterPin(filtRsrc.str().c_str());
    chanCtrlPins += chanPin;
    filterCtrlPins += filterPin;
  }

  //std::cout << "filterCtrlPins: " << filterCtrlPins << std::endl;
  //std::cout << "chanCtrlPins: " << chanCtrlPins << std::endl;

  // Check if datapth is valid
  int directoryWritable = access(dataPath, W_OK);
  if (directoryWritable == 0){
    if(verbose & 0x1) std::cout << "SaveDataPath: " << dataPath << " exists and is writable" << std::endl;
  }
  else {
    std::cout << "Warning: SaveDataPath(" << dataPath << ") does not exist or is not writable" << std::endl;
    std::cout << "Saving data to /tmp/" << std::endl;
    dataPath = "/tmp";
  }

  // Initialize the Generator
  ViSession handle = 0;
  std::string genSerialNum;
  ViStatus status = WDSPDcvUtil::rssgsInit(genSlot, handle, genSerialNum);
  if ((status != VI_SUCCESS) && (!isSim)) { 
    std::cout << "SGS Generator Failed to Initialize\n";
    const Core::Resource gRsrc(iPins.GetFilteredTesterBusResource());
    int slot = gRsrc.getFirstResourceItem().getSlotId();
    GenericDlog::DLogFailMessage(slot, 0, 99999, "", "Failed to initialize the SGMA Generator");
    return DCVAPI::DIAGSTATUS_FAIL;
  }
  rssgs_ConfigureIQ(handle, VI_FALSE, VI_FALSE); // Modulation Off
  rssgs_SetROSCSource(handle, RSSGS_SOURCE_EXT); // External Ref On

  WDSPFactoryCal &calDataRef(WDSPFactoryCal::reference());

  // Enable DUT Power supplies. PAx has a physical switch. DMDx needs to enable by software.
  PinML dutSupplyPin;
  if (isDmdx)
  {
    std::stringstream supplyr5vRsrc, supplyp15vRsrc;
    supplyr5vRsrc << "Slot" << cbitSlot << "_R5V_1";
    supplyp15vRsrc << "Slot" << cbitSlot << "_P15V_1";
    PinML supplyr5v(supplyr5vRsrc.str().c_str());
    PinML supplyp15v(supplyp15vRsrc.str().c_str());
    dutSupplyPin = supplyr5v+supplyp15v;
    SYS.EnableDUTPower(dutSupplyPin);
    usleep(100000); // Settling time for DUTPower (100ms)
  }

  // Only use Bypass filter for Clock Test
  int invertedFilterBits = ~1 & 0xf;
  if (verbose & 0x2) std::cout << "invertedFilterBits = 0x" << std::hex << invertedFilterBits << std::dec << std::endl;
  CBIT.Set(filterCtrlPins, invertedFilterBits);

  if (calDataRef.LoadCalFactors(genSerialNum)) 
    std::cout << "Successfully loaded cal from file\n";
  else
    std::cout << "Error: Unable to load cal from file\n";

  for(utl_IPinMLIter pItr = iPins.Begin(); !pItr.End(); pItr++) {   
    int pin_index(0); // Since we only capture data for 1 pin at a time, index in the data containers will always be 0
    int slot = (*pItr).GetBoardSlot();
    int chan = (*pItr).GetBoardChannel();
    int pgid = (*pItr).GetPgid();
    UTL::PinML pinml = UTL_GetPinMLFromPgid(pgid);
    utl_IPinML iPin = UTL_GetInternalPinML(pinml);
    Core::ResourceItem const &rsrcItem(pItr->GetTesterBusResourceItem());
    int relId(rsrcItem.getInstrRelativeId());
    int boundaryIncr(1);

    std::stringstream chanUnderTest;
    chanUnderTest << chan;
    if ((testRelId % 2) == 0) 
      chanUnderTest << "A";
    else
      chanUnderTest << "B";

    double convRateStart(0);
    double convRateStop(0);
    double convRateStep(0);
    switch (relId) {
      case 0:
        convRateStart = adcClkStart1;
        convRateStop = adcClkStop1;
        convRateStep = adcClkStep1;
        break;
      case 1:
        convRateStart = adcClkStart2;
        convRateStop = adcClkStop2;
        convRateStep = adcClkStep2;
        break;
      case 2:
        convRateStart = adcClkStart3;
        convRateStop = adcClkStop3;
        convRateStep = adcClkStep3;
        break;
      case 3:
        convRateStart = adcClkStart4;
        convRateStop = adcClkStop4;
        convRateStep = adcClkStep4;
        break;
      case 4:
        convRateStart = adcClkStart5;
        convRateStop = adcClkStop5;
        convRateStep = adcClkStep5;
        break;
      case 5:
        convRateStart = adcClkStart6;
        convRateStop = adcClkStop6;
        convRateStep = adcClkStep6;
        break;
      case 6:
        convRateStart = adcClkStart7;
        convRateStop = adcClkStop7;
        convRateStep = adcClkStep7;
        break;
      case 7:
        convRateStart = adcClkStart8;
        convRateStop = adcClkStop8;
        convRateStep = adcClkStep8;
        break;
      default:
        convRateStart = adcClkStart1;
        convRateStop = adcClkStop1;
        convRateStep = adcClkStep1;
    }
    
    // If start is negative number, skip that chan
    if (convRateStart < 0) 
      continue;

    WDSPFactoryCal::freqMap calData;
    // Get calFactors for current filter(Bypass)        
    calData = calDataRef.GetFreqCalFactors(chan, 1);

    // Get Wdsp and ClockMod SN
    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
    std::string wdspSerialnum("");
    std::string clockModSerialnum("");
    if (instr) {
      if (verbose & 0x1) std::cout << "WDSP Info: " << (*instr) << std::endl;
      Core::InstrumentInfo const &digInfo(instr->getInstrInfo());
      Core::InstrumentId const &digId(digInfo.getId());
      wdspSerialnum = digId.serialNum();

      Core::InstrumentId const &clkModId(instr->getModule("ClkModule").getId());
      std::string Variation ("");
      std::string Revision  ("");
      clockModSerialnum = clkModId.serialNum();
      Variation         = clkModId.variationId();
      Revision          = clkModId.revisionId();
      //SerialNumber = clkModId.serialNum();
      int var(stoi(Variation));
      int rev1 = std::toupper(Revision[0]);
      int rev2 = std::toupper(Revision[1]);

      if (verbose & 0x1) {
        std::cout << "Clock Mod Variation: " << Variation << std::endl;
        std::cout << "Clock Mod Revision: " << Revision << std::endl;
        //std::cout << "Clock Mod SerialNumber: " << SerialNumber << std::endl;

        std::cout << "var: " << var << std::endl;
        std::cout << "rev1 Ascii: " << rev1 << std::endl;
        std::cout << "rev2 Ascii: " << rev2 << std::endl;
      }
    }
    else {
      std::cout << "Error: WDSP Not Found on slot " << genSlot 
        << ". The correct SN will not be appended to the filenames" << std::endl;
    }

    // Connect SMA for channel to test
    WDSPDcvUtil::ConnectSMA(iPin, true/*connect*/);
    int invertedChanBits = ~(relId+1) & 0xf; 
    if (verbose & 0x2) std::cout << "invertedChanBits = 0x" << std::hex << invertedChanBits << std::dec << std::endl;
    CBIT.Set(chanCtrlPins, invertedChanBits);
    usleep(25000); //  25ms settling delay for the muxes     
    rssgs_SetRFState(handle, VI_TRUE); // Turn Output On

    int numOfFreqs(((convRateStop-convRateStart)/convRateStep)+1);
    FloatS1D phaseNoiseAdcClkPlot(numOfFreqs);
    FloatS1D phaseNoise10kHzPlot(numOfFreqs);
    FloatS1D phaseNoise100kHzPlot(numOfFreqs);
    FloatS1D phaseNoise1MHzPlot(numOfFreqs);
    FloatS1D jitterPlot(numOfFreqs);

    FloatS1D SpurLevel1Plot(numOfFreqs);
    FloatS1D SpurLevel2Plot(numOfFreqs);
    FloatS1D SpurLevel3Plot(numOfFreqs);
    FloatS1D SpurFreq1Plot(numOfFreqs);
    FloatS1D SpurFreq2Plot(numOfFreqs);
    FloatS1D SpurFreq3Plot(numOfFreqs);
#if 0
    std::stringstream phaseNoisePath;
    phaseNoisePath << dataPath << "/PhaseNoiseData_SN" << wdspSerialnum << "_Chan" << chanUnderTest.str() << ".csv";
    std::ofstream phaseNoiseFile;
    phaseNoiseFile.open(phaseNoisePath.str());
    phaseNoiseFile << "adcClk,10kHzOffset,100kHzOffset,1MHzOffset" << std::endl;
#endif
    std::stringstream spurPath;
    spurPath << dataPath << "/Spurs_WdspSN" << wdspSerialnum << "_ClockModSN" << clockModSerialnum << "_Chan" << chanUnderTest.str() << ".csv";
    std::ofstream spurFile;
    spurFile.open(spurPath.str());
    spurFile << "adcClk,SpurFreq,SpurLevel" << std::endl;

    //int stepCount = ((convRateStop - convRateStart) / convRateStep) + 1;
    for(int freqIdx(0); freqIdx < numOfFreqs; ++freqIdx) {

      double convRate = convRateStart + convRateStep * freqIdx;
      int samples(samplesReq);
      double bin(binRes);
      if (bin == 0)
        bin = convRate/decimation/samples;        
      else  
        samples = convRate/decimation/bin; 
      
      if (verbose & 0x1) {
        std::cout << "Bin Size = " << bin << std::endl;
        std::cout << "samples = " << samples << std::endl;
      }
      ncoFreq = ncoFreqProp * convRate / 1.8e9;
      sourceFreq = convRate + ncoFreq;

      if (xAxisMax == 0)
        xAxisMax = samples;

      if (verbose & 0x1) {
        std::cout << "sourceFreq: "  << sourceFreq << std::endl;
        std::cout << "sourceLevel: " << sourceLevel << std::endl;

        std::cout << "chan: "       << chan << std::endl;
        std::cout << "convRate: "   << convRate << std::endl;
        std::cout << "decimation: " << decimation << std::endl;
        std::cout << "samples: "    << samples << std::endl;
        std::cout << "EnablePlotsPerFreq: " << enablePlot << std::endl;
        std::cout << "isComplex: "  << isComplex << std::endl;
        std::cout << "ncoFreq: "    << ncoFreq << std::endl;
      }

      // Program the Source
      double calFactor(0);
      if (applyCal)
        calDataRef.GetSourceCalFactor(calData, sourceFreq, calFactor, verbose);                
      double levelToProgram(sourceLevel+calFactor);
      // Limit max output to 15 dBm
      if (levelToProgram > maxOutputPower) {
        levelToProgram = maxOutputPower;
        std::cout << "Warning: Generator level exceeds MaxOutputPower " << maxOutputPower <<  " dBm. Level is set to " << levelToProgram << " dBm" << std::endl;
      }
      if (verbose & 0x1) std::cout << "Programmed Level: " << levelToProgram << std::endl;
      rssgs_SetFrequencyAndLevel(handle, sourceFreq, levelToProgram);
      usleep(5000); //sleep for 5mS

      for (int tryAgain(0); tryAgain <= retestsOnFail; ++tryAgain) {
        FloatS2D capAry;      
        WDSPDcvUtil::DoCapture(iPin, convRate, decimation, samples, capAry, false/*enablePlot*/, isComplex, ncoFreq);

#if 0 // To read input data from file
        int ddcFactor = (isComplex ? 2 : 1);
        int captureSize(samples*ddcFactor);
        IntM captureSizeM(captureSize); 
        capAry.Resize(1, captureSize); 

        std::stringstream fileName;
        fileName << dataPath << "/capAryfreq_SN" << wdspSerialnum << "_"<< convRate/1e9 << ".csv";
        std::ifstream fin;
        fin.open(fileName.str().c_str());
        double tempData(0);
        int i(0);
        while (fin >> tempData) {
          capAry[0][i] = tempData;
          ++i;
        }
        fin.close();
#endif
        if (saveCapture)
        {
          std::stringstream temp;
          temp << dataPath << "/capAryfreq_WdspSN" << wdspSerialnum << "_ClockModSN" << clockModSerialnum << "_"<< convRate/1e9 << ".csv";
          WDSPDcvUtil::DumpCaptureS1D(capAry[0], temp.str().c_str());   
        }

        // Step 1: Rotate phase angle of collected IQ data to zero degrees on average by multiplying 
        // by the average complex conjugate
        unsigned pSz(capAry[pin_index].GetSize()/2);
        double avgI = VP.Sum(capAry[pin_index], 2, pSz);
        double avgQ = VP.Sum(capAry[pin_index].Slice(1, pSz*2-1), 2, pSz);
        double cplxScale = MATH.Sqrt(avgI*avgI + avgQ*avgQ);
        avgI /= cplxScale;
        avgQ /= -cplxScale;
        FloatS1D iq(2);
        iq[0] = avgI;
        iq[1] = avgQ;
        FloatS1D ZeroDegArray;
        ZeroDegArray =SComplexMultiply(iq, capAry[pin_index], UnsignedS(0), UnsignedS(1), UnsignedS(0), UnsignedS(1), pSz);
        
        if (verbose & 0x2) std::cout << "pSz: " << pSz << " avgI: " << avgI << " avgQ: " << avgQ << " cplxScale: " << cplxScale << std::endl;
        if (verbose & 0x4) WDSPDcvUtil::DumpCaptureS1D(ZeroDegArray, "/tmp/capAryAfterScalarMultiply.csv");

        // Step 2: Extract phase information from the data set
        FloatS1D polarAry = CONV.CartesianToPolar(ZeroDegArray);
        FloatS1D angleAry(pSz);
        VP.Pick(polarAry, 1, 2, angleAry, 0, 1, pSz);
        if (verbose & 0x4) WDSPDcvUtil::DumpCaptureS1D(angleAry, "/tmp/angleAryAfterExtraction.csv");      

        // Step 3: Window the data
        // The Hann Window is a raised cosine that is multiplied with the sample set sample by sample.  
        // The purpose of this is to push the ends of the sample set to zero, forcing the sample set to 
        // be coherent in the sense that the first and last samples line up, ie., they are zero.
        // Because of random phase wander during sampling, the phase of the clock to input sinewave 
        // drifts across the capture.  FFT math is cyclic in nature and expects the ends of the capture to 
        // align seamlessly.  Because of slow phase wander, this does not happen. The ends of the capture 
        // do not line up.  This causes "leakage" in the FFT, which is energy in bins that shouldn't 
        // have any. Applying the Hann Window fixes this with minor, well understood, side effects.
        angleAry *= MATH.HannWindow(pSz);

        // Step 4: Create the spectrum of jitter versus frequency.  
        // Obsolete: Note:  Bin 1=100Hz offset, Bin 2=200Hz offset, etc.  Bin 200,000=20MHz offset
        // Note:  Bin 1=128Hz offset, Bin 2=228Hz offset, etc.  Bin 156,250=20MHz offset
        FloatS1D phaseSpectrumAry = MATH.PowerFFT(angleAry);
        if (verbose & 0x4) {
          std::stringstream temp;
          temp << "/tmp/phaseSpectrumAry_freq" << convRate/1e9 << ".csv";
          WDSPDcvUtil::DumpCaptureS1D(phaseSpectrumAry, temp.str().c_str());   
        }

        // Step 5:  Calculate integrated phase noise then Pick out highest spurious values.
        // Sum the values in capAry from bin 100 to bin 200,000. This will give the total single 
        // sideband phase noise from 10kHz to 2MHz including random jitter and discrete tones.
        int jitterLowFreqBin(jittLowFreq/bin);
        int jitterHighFreqBin(jittHighFreq/bin);
        if (jitterLowFreqBin < 0) {
          std::cout << "Error: jitterLowFreqBin < 0\n Skipping this Freq\n";
          continue;
        }
        if (jitterHighFreqBin >= phaseSpectrumAry.GetSize()) {
          std::cout << "Error: jitterHighFreqBin > phaseSpectrumAry.GetSize()\n Skipping this Freq\n";
          continue;
        }
        FloatS Jitter10kHzTo20MHz = MATH.Sqrt(MATH.Sum(phaseSpectrumAry.Slice(jitterLowFreqBin, jitterHighFreqBin))) / (360*sourceFreq * MATH.Sqrt(2)) / 1.2247;
        jitterPlot[freqIdx] = Jitter10kHzTo20MHz*1e15; // plot in fSecs

        // Step 6: Create log values and scale to dBc
        FloatS1D phaseSpurSpectrum = -43 + 10*MATH.Log(phaseSpectrumAry + 1e-36);
        if (verbose & 0x4) {
          std::stringstream temp;
          temp << "/tmp/phaseSpurSpectrumfreq" << convRate/1e9 << ".csv";
          WDSPDcvUtil::DumpCaptureS1D(phaseSpurSpectrum, temp.str().c_str());   
        }

        // Only look for Spurs from 10kHz to end of array
        FloatS1D phaseSpurSpectrumSliced = phaseSpurSpectrum.Slice(jitterLowFreqBin, phaseSpurSpectrum.GetSize()-1);
        FloatS1D phaseSpectrumArySliced = phaseSpectrumAry.Slice(jitterLowFreqBin,phaseSpectrumAry.GetSize()-1);
        if (verbose & 0x4)
        {
          std::stringstream temp;
          temp << "/tmp/phaseSpurSpectrumSliced_freq" << convRate/1e9 << ".csv";
          WDSPDcvUtil::DumpCaptureS1D(phaseSpurSpectrumSliced, temp.str().c_str());   
        }

        // Create a vector to pair the index(bin) and result (level), and to sort
        std::vector< std::pair<int,double>> sorted_phaseSpurSpectrumSliced;

        // Populate the vector
        for (int i(0); i < phaseSpurSpectrumSliced.GetSize(); ++i)
          sorted_phaseSpurSpectrumSliced.push_back(std::make_pair(i, phaseSpurSpectrumSliced[i]));

        // Sort the vector on the spur level (Descending order)
        std::sort(sorted_phaseSpurSpectrumSliced.begin(), sorted_phaseSpurSpectrumSliced.end(), sortBySecDesc);

        if (verbose & 0x8) {
          std::ofstream myFile;
          std::stringstream temp;
          temp << "/tmp/Sorted_phaseSpurSpectrumSliced_freq" << convRate/1e9 << ".csv";
          myFile.open(temp.str().c_str());
          std::cout << "Dumping sorted array to: " << temp.str().c_str() << std::endl;
          for(int i(0); i < sorted_phaseSpurSpectrumSliced.size(); ++i)
          {
            myFile << sorted_phaseSpurSpectrumSliced[i].first << "\t" 
                   << sorted_phaseSpurSpectrumSliced[i].second << std::endl;
          }
          myFile.close();
        }
        
        FloatS1D phaseSpectrumAryTemp(phaseSpectrumAry);
        for (auto it =  sorted_phaseSpurSpectrumSliced.begin(); it != sorted_phaseSpurSpectrumSliced.end(); ++it) {
          if (it->second <= avgPhaseCalcThreshold)
            break;
          int currentBin((it->first)+jitterLowFreqBin);
          int binNum(it->first);
          FloatS averagedVal = AverageSpectrumArray(currentBin, phaseNoiseAvgRatio, spurWidth, phaseSpectrumAryTemp);
          if (verbose & 0x8) std::cout << "averagedVal: " << averagedVal << std::endl;

          // Before setting unsorted list to avg, check if already accounted
          // for as part of previous spur width
          if(phaseSpectrumAryTemp[currentBin] != phaseSpectrumAry[currentBin])
          {
            sorted_phaseSpurSpectrumSliced.erase(
                std::remove_if(
                  sorted_phaseSpurSpectrumSliced.begin(),
                  sorted_phaseSpurSpectrumSliced.end(),
                [&binNum](const std::pair<int, double>& el)
                { return el.first == binNum;}),
                sorted_phaseSpurSpectrumSliced.end());                      
            it--;
            continue;
          }
          // Set the Spur width to the average as well
          int clearBinStart(currentBin-spurWidth);
          int clearBinStop(currentBin+spurWidth);
          if (clearBinStart < 0)
            clearBinStart = 0;
          if (clearBinStop >= phaseSpurSpectrumSliced.GetSize())
            clearBinStop = phaseSpurSpectrumSliced.GetSize() - 1;
          for (int clearBin(clearBinStart); clearBin <= clearBinStop; ++clearBin) {
            phaseSpectrumAryTemp[clearBin] = averagedVal;
          }
        }
        
        if (verbose & 0x8) {
          std::ofstream myFile;
          std::stringstream temp;
          temp << "/tmp/Modified_Sorted_phaseSpurSpectrumSliced_freq" << convRate/1e9 << ".csv";
          myFile.open(temp.str().c_str());
          std::cout << "Dumping sorted array to: " << temp.str().c_str() << std::endl;
          for(int i(0); i < sorted_phaseSpurSpectrumSliced.size(); ++i)
          {
            myFile << sorted_phaseSpurSpectrumSliced[i].first << "\t" 
              << sorted_phaseSpurSpectrumSliced[i].second << std::endl;
          }
          myFile.close();
        }

        FloatS1D AveragedArray = SlidingAvg(phaseNoiseAvgRatio, phaseSpectrumAryTemp);
        FloatS1D AveragedArraySpurSpectrum = -43 + 10*MATH.Log(AveragedArray + 1e-36);
        FloatS1D AveragedArrayPhaseSpectrum = -43 + 10*MATH.Log(AveragedArray + 1e-36) - 10*MATH.Log(bin);

        // Get the 3 highest spurs
        IntS1D spurBin(3);
        FloatS1D spurMag(3);
        FloatS1D spurFreqOffset(3);
        int spurIdx(0);
        for (int spur(0); spur < 3; ++spur)
        {
          bool spurFound(false);
          while (!spurFound) {
            spurBin[spur] = sorted_phaseSpurSpectrumSliced[spurIdx].first;
            spurMag[spur] = sorted_phaseSpurSpectrumSliced[spurIdx].second;
            ++spurIdx;            
            // Check if tempArray != -500
            // -500 means the spur has already been accounted for, or it's
            // within the suprWidth of previous spur (need to account for sliced
            // 10kHz bins)
            if (phaseSpectrumAryTemp[spurBin[spur]+int(jittLowFreq/bin)] == -500)
              continue;
            FloatS AvgVal = AveragedArraySpurSpectrum[spurBin[spur]];
            if (verbose & 0x4) 
              std::cout << "spurMag[spur]: " << spurMag[spur] << "\tAvgVal: " << AvgVal << "  Diff: " << (spurMag[spur] - AvgVal) << std::endl;
            if ((spurMag[spur] - AvgVal) >= spurAboveAvg)
              spurFound = true;
            if (spurMag[spur] < minSpur) // Prevent infinite loop
              break;
          }
          // Clear the spurBin and +/- spurWidth bins
          int clearBinStart(spurBin[spur]-spurWidth);
          int clearBinStop(spurBin[spur]+spurWidth);
          if (clearBinStart < 0)
            clearBinStart = 0;
          if (clearBinStop >= sorted_phaseSpurSpectrumSliced.size())
            clearBinStop = sorted_phaseSpurSpectrumSliced.size() - 1;

          for (int clearBin(clearBinStart); clearBin <= clearBinStop; ++clearBin) {
            // No need to remove, just set tempArray to -500 at bin idx
            // Need to account for sliced 10kHz bins
            phaseSpectrumAryTemp[clearBin+int(jittLowFreq/bin)] = -500;
          }
            
          spurFreqOffset[spur] = (spurBin[spur] + int(jittLowFreq/bin))* bin; // Need to add the 0-10KHz bins that were sliced out     
          spurFile << std::setprecision(12) << convRate << "," << spurFreqOffset[spur] << "," << spurMag[spur] << std::endl;          
          if (verbose & 0x1)
            std::cout << "Largest Spur " << spur << " Bin: " << spurBin[spur] << " Mag: " << spurMag[spur] << " Freq: " << spurFreqOffset[spur] << std::endl;
        }

        // Save all Spurs to file (by definition, anything above -100 is a spur)
        while (sorted_phaseSpurSpectrumSliced[spurIdx].second > minSpur)
        {
          //std::cout << "sorted_phaseSpurSpectrumSliced[spurIdx].second: " << sorted_phaseSpurSpectrumSliced[spurIdx].second << std::endl;
          bool spurFound(false);
          int spur(0);
          double mag(0);
          while (!spurFound) {
            spur = sorted_phaseSpurSpectrumSliced[spurIdx].first;
            mag = sorted_phaseSpurSpectrumSliced[spurIdx].second;
            ++spurIdx;            
            // Check if tempArray != -500
            // -500 means the spur has already been accounted for, or it's
            // within the suprWidth of previous spur (need to account for sliced
            // 10kHz bins)
            //std::cout << "spur+int(jittLowFreq/bin) = " << spur+int(jittLowFreq/bin) << std::endl;
            if (phaseSpectrumAryTemp[spur+int(jittLowFreq/bin)] == -500)
              continue;
            FloatS AvgVal = AveragedArraySpurSpectrum[spur];
            if (verbose & 0x4) 
              std::cout << "mag: " << mag << "\tAvgVal: " << AvgVal << "  Diff: " << (mag - AvgVal) << std::endl;
            if ((mag - AvgVal) >= spurAboveAvg)
              spurFound = true;
            if (mag < minSpur) // Prevent infinite loop
              break;
          }
          // Clear the spurBin and +/- spurWidth bins
          int clearBinStart(spur-spurWidth);
          int clearBinStop(spur+spurWidth);
          if (clearBinStart < 0)
            clearBinStart = 0;
          if (clearBinStop >= sorted_phaseSpurSpectrumSliced.size())
            clearBinStop = sorted_phaseSpurSpectrumSliced.size() - 1;
            //std::cout << "clearBinStart: " << clearBinStart << std::endl;
            //std::cout << "clearBinStop: " << clearBinStop << std::endl;

          for (int clearBin(clearBinStart); clearBin <= clearBinStop; ++clearBin) {
            // No need to remove, just set tempArray to -500 at bin idx
            // Need to account for sliced 10kHz bins
            phaseSpectrumAryTemp[clearBin+int(jittLowFreq/bin)] = -500;
          }
            
          int spurFreq = (spur + int(jittLowFreq/bin))* bin; // Need to add the 0-10KHz bins that were sliced out     
          spurFile << std::setprecision(12) << convRate << "," << spurFreq << "," << mag << std::endl;
        }
        
        if (verbose & 0x8) {
          std::ofstream myFile;
          std::stringstream temp;
          temp << "/tmp/Final_Sorted_phaseSpurSpectrumSliced_freq" << convRate/1e9 << ".csv";
          myFile.open(temp.str().c_str());
          std::cout << "Dumping sorted array to: " << temp.str().c_str() << std::endl;
          for(int i(0); i < sorted_phaseSpurSpectrumSliced.size(); ++i)
          {
            myFile << sorted_phaseSpurSpectrumSliced[i].first << "\t" 
              << sorted_phaseSpurSpectrumSliced[i].second << std::endl;
          }
          myFile.close();
        }

        // Calculate Phase Noise
        // Average each bin with +/- a fraction of the bin we are in
        // i.e. if the ratio is 0.4, for bin 1000, we would average bins 600 to 1400
        int bin10kHz(10e3/bin);
        int bin100kHz(100e3/bin);
        int bin1MHz(1e6/bin);

        FloatS phaseNoise10kHz = AveragedArrayPhaseSpectrum[bin10kHz];
        FloatS phaseNoise100kHz = AveragedArrayPhaseSpectrum[bin100kHz];
        FloatS phaseNoise1MHz = AveragedArrayPhaseSpectrum[bin1MHz];

        // Save data to Plot Arrays
        SpurLevel1Plot[freqIdx] = spurMag[0];
        SpurLevel2Plot[freqIdx] = spurMag[1];
        SpurLevel3Plot[freqIdx] = spurMag[2];
        SpurFreq1Plot[freqIdx] = spurFreqOffset[0];
        SpurFreq2Plot[freqIdx] = spurFreqOffset[1];
        SpurFreq3Plot[freqIdx] = spurFreqOffset[2];
        phaseNoiseAdcClkPlot[freqIdx] = convRate;
        phaseNoise10kHzPlot[freqIdx] = phaseNoise10kHz;
        phaseNoise100kHzPlot[freqIdx] = phaseNoise100kHz;
        phaseNoise1MHzPlot[freqIdx] = phaseNoise1MHz;
        //phaseNoiseFile << convRate << "," << phaseNoise10kHz << "," << phaseNoise100kHz << "," << phaseNoise1MHz << std::endl;

        if (enablePlot || saveDataPerFreq) {
          std::stringstream temp;
          temp << dataPath << "/avgPhaseNoise_WdspSN" << wdspSerialnum << "_ClockModSN" << clockModSerialnum << "_chan" << chanUnderTest.str() << "_freq" << convRate/1e9 << ".txt";

          int arraySize(AveragedArrayPhaseSpectrum.GetSize());
          FloatS2D PhaseNoisePlot(3,arraySize);
          for(int x(0); x < arraySize; ++x){
            PhaseNoisePlot[0][x] = bin*x;
            PhaseNoisePlot[1][x] = phaseSpurSpectrum[x];
            PhaseNoisePlot[2][x] = AveragedArrayPhaseSpectrum[x];
          }

          // write data to text file
          std::stringstream outFileName;
          outFileName << dataPath<< "/SpurSpec_PhaseNoise_WdspSN" << wdspSerialnum << "_ClockModSN" << clockModSerialnum << "_Chan" << chanUnderTest.str() << "_" << convRate/1e9;
          StringS1D headers(3);
          headers[0] = "Frequency(Hz)";
          headers[1] = "Phase Spur Spectrum(dBc)";
          headers[2] = "Phase Noise(dBc/Hz)";
          WDSPDcvUtil::WriteSVArray(PhaseNoisePlot, headers, outFileName.str(), "\t");
          if (logScale) {
            xAxisMin =1e3;
            xAxisMax =1e8;
            logxAxis = true;
            logyAxis = false;
          }

          std::string cmd = WDSPDcvUtil::composePlotCmd(PhaseNoisePlot, outFileName.str(), 0 /*lines*/, headers);      

          std::ostringstream buff;
          buff << "Clock Spurs and Phase Noise: Ch" << chanUnderTest.str() << " AdcClk: " << convRate;
          WDSPDcvUtil::xyPlot(cmd.c_str(),
              outFileName.str().c_str(),
              "Freq(Hz)",          // x-axis label
              "dBc",                // y-axis label
              buff.str().c_str(), // title
              logxAxis,           // logarithmic scale for X
              logyAxis,           // logarithmic scale for Y
              xAxisMin,
              xAxisMax,
              PhNoisePlotMin,
              PhNoisePlotMax,
              "",                 // Use Y2 Label
              saveDataPerFreq     // nopersist
              ); 
          }

        // +/- 1MHz of Boundary Val freqs are to be avoided per Spec.
        // Open up limits for such freqs in this test
        bool isBoundaryVal(false);
        double cycles = clk1074 * pllMultiplier / convRate; // number of cycles
        if (verbose & 0x2) std::cout << "cycles = " << cycles << std::endl;
        int n = round(cycles*2);
        if (verbose & 0x2) std::cout << "n*2 = " << n << std::endl;
        for (auto test : boundaryVals) {
          if (test.cylesTimes2 == n) {
            if ((convRate >= test.lowerBoundary) && (convRate <= test.upperBoundary)) {
              isBoundaryVal = true;
              if (verbose & 0x1) 
                std::cout << "Boundary Val detected at " << convRate << std::endl;
            }
          }
        }

        // +/- 0.5MHz of the intermediate truncation spurs should have wider
        // limits for Jitter
        bool isTruncationSpur(false);
        for (auto test : truncationSpurBoundaryVals) {
            if ((convRate >= (test-truncationSpurWidth)) && (convRate <= (test+truncationSpurWidth))) {
              isTruncationSpur = true;
              if (verbose & 0x1) 
                std::cout << "Truncation Spur detected at " << convRate << std::endl;
            }
        }


        bool currentFreqPass(true);
        std::stringstream comment, limitName;        
        comment << "Clock: " << std::fixed<< std::setprecision(10) << convRate/1e9 << " GHz Jitter 10kHz to 20MHz";
        limitName << "JitterLimits";
        int jitterTestId((convRate/1e4));

        if (isBoundaryVal) {
          limitName << "_IntegerBoundary";
          ++jitterTestId;
          DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expect, loLim, hiLim, 0.0, 0.0, 0.0);              
        }
        else if (isTruncationSpur) {
          limitName << "_TruncationSpur";
          jitterTestId += 2;
          DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expect, loLim, hiLim, 0.0, 0.0, 0.0);              
        }
        else {
          // Offset_desired = Offset1+  ((Freq_desired-Freq1)/(Freq2-Freq1)) * (Offset2-Offset1)              
          double loLim1, loLim2, hiLim1, hiLim2, expect1, expect2;
          DiagSupportLib::GetTaskLimits("Jitter_1.8GHz", expect1, loLim1, hiLim1, 0.0, 0.0, 0.0);
          DiagSupportLib::GetTaskLimits("Jitter_2.7GHz", expect2, loLim2, hiLim2, 0.0, 0.0, 0.0);
          expect = expect1 + ((convRate-1.8e9)/(2.7e9-1.8e9)) * (expect2-expect1);
          loLim = loLim1 + ((convRate-1.8e9)/(2.7e9-1.8e9)) * (loLim2-loLim1);
          hiLim = hiLim1 + ((convRate-1.8e9)/(2.7e9-1.8e9)) * (hiLim2-hiLim1);
          //std::cout << "expect: " << expect << " loLim: " << loLim << " hiLim: " << hiLim << std::endl;
        }
        if (isSim)
          Jitter10kHzTo20MHz = expect;
        currentFreqPass &= DCV::GenericDlog::DLog(
            jitterTestId, 
            slot,
            chan,
            Jitter10kHzTo20MHz,
            expect,
            loLim,
            hiLim,
            DCV::DLOG_SCALE_AUTO,
            DCV::DLOG_UNIT_SEC,
            comment.str().c_str(),
            DCV::DlogDefaultPrecision,
            DCV::STDF_RATIO_LINEAR );
        limitName.str("");
        comment.str("");

        for(int j(0); j < 3; ++j)
        {
          comment << "Clock: " << std::fixed<< std::setprecision(10) << convRate/1e9 << " GHz Spur " << j+1 << " Frequency Offset";
          DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expect, loLim, hiLim, 0.0, 0.0, 0.0);    
          if (isSim)
            spurFreqOffset[j] = expect;
          currentFreqPass &= DCV::GenericDlog::DLog(
              (1000000)+((j+1)*1000), 
              slot,
              chan,
              spurFreqOffset[j],
              TR_NO_FLOAT,
              TR_NO_FLOAT,
              TR_NO_FLOAT,
              DCV::DLOG_SCALE_AUTO,
              DCV::DLOG_UNIT_HZ,
              comment.str().c_str(),
              DCV::DlogDefaultPrecision,
              DCV::STDF_RATIO_LINEAR );
          limitName.str("");
          comment.str("");

          // Display the measured val in dBc in the test comment
          comment << "Clock: " << std::fixed<< std::setprecision(10) << convRate/1e9 << " GHz Spur " << j+1 << " Level" << " Measured " << spurMag[j] << " dBc";
          limitName << "SpurLevel_" << j+1;
          DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expect, loLim, hiLim, 0.0, 0.0, 0.0);    
          int testIdBoundaryIncluded = (1000000)+((j+1)*1000)+((j+1)*100);
          if ((j == 0) && (isBoundaryVal)) {
            hiLim *= 10;
            testIdBoundaryIncluded += boundaryIncr;
          }

          // Dlog in linear units for Cpk purposes
          double spurMag_Gain = pow(10, (spurMag[j]/10));
          if (isSim)
            spurMag[j] = expect;
          currentFreqPass &= DCV::GenericDlog::DLog(
              testIdBoundaryIncluded, 
              slot,
              chan,
              spurMag_Gain,
              expect,
              TR_NO_FLOAT,
              hiLim,
              DCV::DLOG_SCALE_NANO,
              DCV::DLOG_UNIT_GAIN,
              comment.str().c_str(),
              DCV::DlogDefaultPrecision,
              DCV::STDF_RATIO_LINEAR );
          limitName.str("");
          comment.str("");
        }

        comment << "Clock: " << std::fixed<< std::setprecision(10) << convRate/1e9 << " PhaseNoise 10kHz Offset (dBc/Hz)";
        limitName << "PhaseNoise10kHz";
        DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expect, loLim, hiLim, 0.0, 0.0, 0.0);    
        if (isSim)
          phaseNoise100kHz = expect;
        currentFreqPass &= DCV::GenericDlog::DLog(
            1010000, 
            slot,
            chan,
            phaseNoise10kHz,
            expect,
            loLim,
            hiLim,
            DCV::DLOG_SCALE_AUTO,
            DCV::DLOG_UNIT_DBC,
            comment.str().c_str(),
            DCV::DlogDefaultPrecision,
            DCV::STDF_RATIO_LINEAR );
        limitName.str("");
        comment.str("");

        comment << "Clock: " << std::fixed<< std::setprecision(10) << convRate/1e9 << " PhaseNoise 100kHz Offset (dBc/Hz)";
        limitName << "PhaseNoise100kHz";
        int phaseNoise100kHzTestId(1020000);

        DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expect, loLim, hiLim, 0.0, 0.0, 0.0);    
        if (isSim)
          phaseNoise100kHz = expect;
        currentFreqPass &= DCV::GenericDlog::DLog(
            phaseNoise100kHzTestId, 
            slot,
            chan,
            phaseNoise100kHz,
            expect,
            loLim,
            hiLim,
            DCV::DLOG_SCALE_AUTO,
            DCV::DLOG_UNIT_DBC,
            comment.str().c_str(),
            DCV::DlogDefaultPrecision,
            DCV::STDF_RATIO_LINEAR );
        limitName.str("");
        comment.str("");

        comment << "Clock: " << std::fixed<< std::setprecision(10) << convRate/1e9 << " PhaseNoise 1MHz Offset (dBc/Hz)";
        limitName << "PhaseNoise1MHz";
        DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expect, loLim, hiLim, 0.0, 0.0, 0.0);    
        if (isSim)
          phaseNoise1MHz = expect;
        currentFreqPass &= DCV::GenericDlog::DLog(
            1030000, 
            slot,
            chan,
            phaseNoise1MHz,
            expect,
            loLim,
            hiLim,
            DCV::DLOG_SCALE_AUTO,
            DCV::DLOG_UNIT_DBC,
            comment.str().c_str(),
            DCV::DlogDefaultPrecision,
            DCV::STDF_RATIO_LINEAR );
        limitName.str("");
        comment.str("");

        if (!currentFreqPass && saveDataOnFail){
          std::stringstream temp;
          temp << dataPath << "/FAILED_capAryfreq_WdspSN" << wdspSerialnum << "_ClockModSN" << clockModSerialnum << "_freq" << convRate/1e9 << ".csv";
          WDSPDcvUtil::DumpCaptureS1D(capAry[0], temp.str().c_str());  
          temp.str("");
          temp << dataPath << "/FAILED_phaseSpurSpectrum_WdspSN" << wdspSerialnum << "_ClockModSN" << clockModSerialnum << "_freq" << convRate/1e9 << ".csv";
          WDSPDcvUtil::DumpCaptureS1D(phaseSpurSpectrum, temp.str().c_str());

          temp.str("");
          temp << dataPath << "/FAILED_PhaseNoise_WdspSN" << wdspSerialnum << "_ClockModSN" << clockModSerialnum << "_freq" << convRate/1e9 << ".csv";
          DumpPhaseNoiseS1D(AveragedArrayPhaseSpectrum, temp.str().c_str(), bin);

          // Plot the Phase Noise Data as well
          int arraySize(AveragedArrayPhaseSpectrum.GetSize());
          FloatS2D PhaseNoisePlot(3,arraySize);
          for(int x(0); x < arraySize; ++x){
            PhaseNoisePlot[0][x] = bin*x;
            PhaseNoisePlot[1][x] = phaseSpurSpectrum[x];
            PhaseNoisePlot[2][x] = AveragedArrayPhaseSpectrum[x];
          }

          // write data to text file
          std::stringstream outFileName;
          outFileName << dataPath << "/FAILED_ClockSpursAndPhaseNoise_WdspSN" << wdspSerialnum << "_ClockModSN" << clockModSerialnum << "_Chan" << chanUnderTest.str() << "_" << convRate/1e9;
          StringS1D headers(3);
          headers[0] = "Frequency(Hz)";
          headers[1] = "Phase Spur Spectrum(dBc)";
          headers[2] = "Phase Noise(dBc/Hz)";
          WDSPDcvUtil::WriteSVArray(PhaseNoisePlot, headers, outFileName.str(), "\t");
          if (logScale) {
            xAxisMin =1e3;
            xAxisMax =1e8;
            logxAxis = true;
            logyAxis = false;
          }
          std::string cmd = WDSPDcvUtil::composePlotCmd(PhaseNoisePlot, outFileName.str(), 0 /*lines*/, headers);      

          std::ostringstream buff;
          buff << "Clock Spurs and Phase Noise: Ch" << chanUnderTest.str() << " AdcClk: " << convRate;
          WDSPDcvUtil::xyPlot(cmd.c_str(),
              outFileName.str().c_str(),
              "Freq(Hz)",          // x-axis label
              "dBc",               // y-axis label
              buff.str().c_str(),  // title
              logxAxis,            // logarithmic scale for X
              logyAxis,            // logarithmic scale for Y
              xAxisMin,
              xAxisMax,
              PhNoisePlotMin,
              PhNoisePlotMax); 
        } // saveDataOnFail loop
        
        testPassed &= currentFreqPass;
        if ((tryAgain == 0) && currentFreqPass)
          break; // Only retest if Fail

      } //tryAgain loop
    } // freq loop

    //phaseNoiseFile.close();
    spurFile.close();    
    
    rssgs_SetFrequencyAndLevel(handle, 1000000, -120); // Turn down source
    rssgs_SetRFState(handle, VI_FALSE); // Turn Output Off
    usleep(5000); //  5ms settling delay      

    // Disconnect SMA for channel
    WDSPDcvUtil::ConnectSMA(iPin, false/*connect*/);

    // Always Dump SpurPlot, but only plot if selected
      bool persist(!EnableSpurPlot);    
      int arraySize(phaseNoiseAdcClkPlot.GetSize());
      FloatS2D SpurPlots(4,arraySize);
      FloatS2D SpurFreqPlots(4,arraySize);

      SpurPlots[0] = phaseNoiseAdcClkPlot;
      SpurPlots[1] = SpurLevel1Plot;
      SpurPlots[2] = SpurLevel2Plot;
      SpurPlots[3] = SpurLevel3Plot;
      
      SpurFreqPlots[0] = phaseNoiseAdcClkPlot;
      SpurFreqPlots[1] = SpurFreq1Plot;
      SpurFreqPlots[2] = SpurFreq2Plot;
      SpurFreqPlots[3] = SpurFreq3Plot;

      // write data to text file
      std::stringstream outFileName;
      outFileName << dataPath << "/SpurLevel_Summary_WdspSN" << wdspSerialnum << "_ClockModSN" << clockModSerialnum << "_Chan" << chanUnderTest.str();
      StringS1D headers(4);
      headers[0] = "AdcClk(Hz)";
      headers[1] = "Spur 1 Level(dBc)";
      headers[2] = "Spur 2 Level(dBc)";
      headers[3] = "Spur 3 Level(dBc)";

      WDSPDcvUtil::WriteSVArray(SpurPlots, headers, outFileName.str(), "\t");
      std::string cmd = WDSPDcvUtil::composePlotCmd(SpurPlots, outFileName.str(), 0 /*lines*/,
          headers, false/*UseY2Ais*/);      

      std::ostringstream buff;
      buff << "Clock Spur Levels: Ch" << chanUnderTest.str();
      WDSPDcvUtil::xyPlot(cmd.c_str(),
          outFileName.str().c_str(),
          "Adc Clk(Hz)",          // x-axis label
          "Level (dBc)",            // y-axis label
          buff.str().c_str(),  // title
          false,            // logarithmic scale for X
          false,            // logarithmic scale for Y
          1.8e9, 2.7e9,   // xMin and xMax, Hz
          SumPlotMinPhaseNoise, // Y1 min
          SumPlotMaxPhaseNoise, // Y1 max
          "",         // y2-axis
          persist, // nopersist
          0, //Y2 min
          0, //Y2 max
          false, // autoscale X
          true, // autoscale Y1
          false); // autoscale Y2

      headers[1] = "Spur 1 Freq(Hz)";
      headers[2] = "Spur 2 Freq(Hz)";
      headers[3] = "Spur 3 Freq(Hz)";
      std::stringstream outFileName2;
      outFileName2 << dataPath << "/SpurFreq_Summary_WdspSN" << wdspSerialnum << "_ClockModSN" << clockModSerialnum << "_Chan" << chanUnderTest.str();
      
      WDSPDcvUtil::WriteSVArray(SpurFreqPlots, headers, outFileName2.str(), "\t");
      std::string cmd2 = WDSPDcvUtil::composePlotCmd(SpurFreqPlots, outFileName2.str(), 0 /*lines*/,
          headers, false/*UseY2Ais*/);      

      std::ostringstream buff2;
      buff2 << "Clock Spur Frequencies: Ch" << chanUnderTest.str();
      WDSPDcvUtil::xyPlot(cmd2.c_str(),
          outFileName2.str().c_str(),
          "Adc Clk(Hz)",          // x-axis label
          "Frequency (Hz)",            // y-axis label
          buff2.str().c_str(),  // title
          false,            // logarithmic scale for X
          true,            // logarithmic scale for Y
          1.8e9, 2.7e9,   // xMin and xMax, Hz
          SumPlotMinPhaseNoise, // Y1 min
          SumPlotMaxPhaseNoise, // Y1 max
          "",         // y2-axis
          persist, // nopersist
          SumPlotMinJitter, //Y2 min
          SumPlotMaxJitter, //Y2 max
          false, // autoscale X
          true, // autoscale Y1
          false); // autoscale Y2

    if (enablePlotPhaseNoise) {
      int arraySize(phaseNoiseAdcClkPlot.GetSize());
      FloatS2D PhaseNoisePlots(5,arraySize);

      PhaseNoisePlots[0] = phaseNoiseAdcClkPlot;
      PhaseNoisePlots[1] = phaseNoise10kHzPlot;
      PhaseNoisePlots[2] = phaseNoise100kHzPlot;
      PhaseNoisePlots[3] = phaseNoise1MHzPlot;
      PhaseNoisePlots[4] = jitterPlot;
      
      // write data to text file
      std::stringstream outFileName;
      outFileName << dataPath << "/PhNoise_JittSummary_WdspSN" << wdspSerialnum << "_ClockModSN" << clockModSerialnum << "_Chan" << chanUnderTest.str();
      StringS1D headers(5);
      headers[0] = "AdcClk(Hz)";
      headers[1] = "10 kHz Offset(dBc/Hz)";
      headers[2] = "100 kHz Offset(dBc/Hz)";
      headers[3] = "1 MHz Offset(dBc/Hz)";
      headers[4] = "Jitter 10kHz to 20MHz (fs rms)";
      WDSPDcvUtil::WriteSVArray(PhaseNoisePlots, headers, outFileName.str(), "\t");
  
      std::string cmd = WDSPDcvUtil::composePlotCmd(PhaseNoisePlots, outFileName.str(), 0 /*lines*/, headers, true/*UseY2Ais*/);      

      std::ostringstream buff;
      buff << "Clock Phase Noise and Jitter: Ch" << chanUnderTest.str();
      WDSPDcvUtil::xyPlot(cmd.c_str(),
          outFileName.str().c_str(),
          "Adc Clk(Hz)",          // x-axis label
          "dBc/Hz",            // y-axis label
          buff.str().c_str(),  // title
          false,            // logarithmic scale for X
          false,            // logarithmic scale for Y
          1.8e9, 2.7e9,   // xMin and xMax, Hz
          SumPlotMinPhaseNoise, SumPlotMaxPhaseNoise,   // yMin and yMax in dB
          "fs rms",         // y2-axis
          saveDataPerFreq, // nopersist
          SumPlotMinJitter,
          SumPlotMaxJitter);  
    }
  } // Pin loop

  // Disable DUT power supplies
  if (isDmdx)
  {
    SYS.DisableDUTPower(dutSupplyPin);
    usleep(100000); // Settling time for DUTPower (100ms)
  }
  rssgs_close(handle); // Close Connections  
  return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

void WDSP_ClockSpursPhaseNoiseTestFilterArray::TaskCleanup(const utl_IPinML& iPins)
{
}
