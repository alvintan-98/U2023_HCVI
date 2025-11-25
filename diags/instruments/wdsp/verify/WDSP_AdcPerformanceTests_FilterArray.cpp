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
// Module: WDSP_AdcPerformanceTests.cpp
//
// Purpose: Verify the clock broadband noise and spur performance meets the
// WDSP/D Specification. See Section 6 "ADC Performance Tests" in the Verify
// design doc: 
// http://pdeng.ltx.com/projects/swordfish/phase3-design/DCV/WDSP_DCV_Verify_Description.docx
//
// History:
//          01/13/2020 Sukhjot Bassi  Rev. 1.0  Created
//          05/15/2020 Sukhjot Bassi  Rev. 2.0  Added AC Performance Test
//
//////////////////////////////////////////////////////////////////////////

#include "WDSP_AdcPerformanceTests.h"
#include "../common/WDSP_FactoryCalData.h"
#include "support_lib/wdsp_dig/ADCRegisters.h"
#include "support_lib/wdsp_dig/WDSPConfigSupport.h"
#include "support_lib/wdsp_dig/WDSPSupport.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "instrument_generic/generic/Instrument.h"
#include "core/testerbus/manager/InstrumentTable.h"
#include "../common/WDSP_DiagUtil.h"
#include "include/dev/UnisonDriver.h"
#include "XDB/Phoenix/derived/registers/WDSP_DIG.h"
#include "genericDlog.h"
#include "WDSP_Verify_TestID_Registry.h"
#include "UDSDiagSupport.h" 
#include "DiagCommonSupport.h"
#include "dspFunctionsSV.h"
#include <cmath>

using namespace LTXC;
using namespace Core;
using namespace DCV;
using namespace DCVAPI;
using namespace WDSP_DIG;

namespace {
  IntS BinNumberReal(const FloatS& signal_freq, const FloatS& sample_rate, const UnsignedS& num_samples)
  {
    double Nyquist = sample_rate/2.0;
    double Fourier = sample_rate/FloatS((double)num_samples);
    double aliasfreq;
    int NyquistBand =  ((int)(fabs(signal_freq)/Nyquist));
    if((NyquistBand % 2) == 0)
      aliasfreq = fabs(signal_freq.GetScalarValue())-(((double)NyquistBand)*Nyquist);
    else
      aliasfreq = ( ((double)NyquistBand +1)*Nyquist)-fabs(signal_freq.GetScalarValue());

    return(MATH.Round(FloatS(aliasfreq/Fourier)));
  }

  bool fileExists(const std::string& filename)
  {
    struct stat buf;
    if (stat(filename.c_str(), &buf) != -1)
      return true;
    return false;
  }

  void DumpAdcFrequencyDomainDataS1D(const FloatS1D &fresult1D, const char* fileName, int binSize)
  {
    std::ofstream myFile;
    myFile.open(fileName);

    std::cout << "Dumping data to " << fileName << std::endl;

    // Add values
    for (int idx(0); idx < fresult1D.GetSize(1); ++idx)
      myFile << (binSize*idx)<< "," << fresult1D[idx] << std::endl;
    myFile.close();
  }

  //===Calculate SINAD(Signal to noise and Distotion)=====================================
  template<class T>
    T measureSINADLocal (int inPoints, int fundBin, T *freqDomainArray, int lowerInBandBin, int UpperInBandBin, int SINADStartBin, T &sum) 
    {
      //This function take input number sample of point, freqDomainArray waveform, and fundamental bin
      //Then return Signal to Noise Ratio include harmonics in noise power

      T sinad_dB(0.0);
      sum = 0.0;
      int bin(1); 

      if (int errorCode = checkParameters(FFT_PWR, inPoints, fundBin, lowerInBandBin, UpperInBandBin))
      {return  (T) errorCode;}  // error 

      if(lowerInBandBin == 0){lowerInBandBin = 1;}           // If no lowerInBandBin argument passed, start sum at Bin 1 to exclude the DC bin
      if(UpperInBandBin == 0){UpperInBandBin = (inPoints/2) - 1;}  // If no UpperInBandBin argument passed, include full bandwidth
      // Clear out phase noise close to the fundamental 
      if (SINADStartBin > 0 ) {
        for (int clearBin(fundBin-SINADStartBin); clearBin <= (fundBin+SINADStartBin); ++clearBin) {
          if (clearBin == fundBin)
            continue;
          freqDomainArray[clearBin] = 0.0;
        }
      }
      for(bin = lowerInBandBin; bin <= UpperInBandBin; bin++)
      {
        if(bin != fundBin)             //do not sum the fundamental 
          sum += freqDomainArray[bin]; //sum all power of noise and harmonics,
      }
      sinad_dB = (T)(10 * log10(freqDomainArray[fundBin]/sum));
      return (sinad_dB);
    }

  //===Calculate SFDR(spurious free dynamic range include hamonic)==========================
  template<class T>
    T measureSFDRLocal (int inPoints, int fundBin, int SFDRStartBin, int SFDRStopBin, int SFDRStepBin, T *freqDomainArray, T percent)
    {
      //This function take input number sample of point, timeArray waveform,fundamental bin
      //and percent around Fund Bin
      //Then search for spur with highest amplitude 
      //Then calculate and return Spur Free Dynamic Range 

      T sfdr_dB(0.0);
      T max(0);
      T max2(0);

      // Determine the range of bins to search for the highest spur
      int loPoint = (int)((fundBin) *(1.0 - percent/100.0));
      // eliminate DC
      if(loPoint < 1) 
      {
        loPoint = 1;
        std::cout << "LoPoint is < 1, so setting to 1\n";
      }

      int hiPoint = (int)((fundBin) *(1.0 + percent/100.0));
      // Do not over run the array
      if(hiPoint > (int)(inPoints/2 - 1)) 
      {
        hiPoint = (int)(inPoints/2 - 1);
        std::cout << "SFDR Warning: HiPoint is > samples/2 - 1, so setting to samples/2 - 1\n";
      }

      for (int sfdrLoop(SFDRStartBin); sfdrLoop <= SFDRStopBin; sfdrLoop += SFDRStepBin)
      {
        // Determine max spur above and below the fundamental
        max = MaxVal(loPoint, (fundBin - sfdrLoop), freqDomainArray);  
        max2 = MaxVal((fundBin+sfdrLoop), hiPoint, freqDomainArray) ;
        if (max2 > max)
          max = max2;

        // calculate SFDR
        if (max != 0.0)
          sfdr_dB = (T) (10 * log10(freqDomainArray[fundBin] / max));
        else
          sfdr_dB = 9999; // error indication
        
        if (SFDRStartBin != SFDRStopBin) {
          std::cout << "SFDRStartBin: " << sfdrLoop
            << "\tFund Bin: " << fundBin
            << "\tloPoint: " << loPoint
            << "\thiPoint: " << hiPoint
            << "\tmax: " << max
            << "\tmax2: " << max2
            << "\tSFDR: " << sfdr_dB
            << std::endl;
        }
      }
      return (sfdr_dB);
    }

  //===Calculate SNHR (Ratio of fundamental Signal to combine noise none harmonic)======
  template<class T>
    T measureSNHRLocal (int inPoints, int fundBin, T *freqDomainArray, int startBin, int UpperInBandBin)
    {
      //This function take input number sample of point, timeArray waveform, and fundamental bin
      //StartBin will determine when spectral noise bin will be include in calculation
      //Then return Signal to Noise Ratio without harmonics

      T snhr_dB(0.0); 
      T sum(0.0);
      int bin(1);

      if (int errorCode = checkParameters(FFT_PWR, inPoints, fundBin, startBin, UpperInBandBin))
      {return  (T) errorCode;}  // error 

      if(startBin == 0)  // start sum Bin exclude DC bin if do not have startBin input
        startBin = 1;         
      if(UpperInBandBin == 0) //If do not have UpperInBandBin input, include full bandwidth
        UpperInBandBin = (inPoints/2) - 1;
      
      for(bin = startBin; bin <= UpperInBandBin; bin++)
      {
        if(bin % fundBin != 0)  //do not sum the fundamental and harmonic
        {
          if((((inPoints) - bin)% fundBin) !=0) //do not sum alias harmonic
            sum += freqDomainArray[bin];
        }
      }
      snhr_dB = (T)(10 * log10(freqDomainArray[fundBin]/sum));
      return (snhr_dB);
    }

  FloatS  measureTHDLocal (IntS inPoints, IntS fundBin, IntS numHarms, FloatS1D powerSpec, FloatS1D outHarmArray, BoolS inDB, IntS lowerInBandBin, IntS UpperInBandBin, double &harmonicPwr)
  {
    FloatS local_THD_dB(0);
    int bin(0);
    int toneBin = fundBin;
    
    for(int index = 2, i = 0; index <= numHarms; index++, i++) { 
      bin = MATH.Min( (index * fundBin) % inPoints, ((-index * fundBin) % inPoints)+ inPoints);
      //std::cout << "index: " << index << " Bin: " << bin << " Pwr: " <<  powerSpec[bin] << std::endl;
      if ((bin != 0) && (bin != toneBin)) {
        harmonicPwr += powerSpec[bin];
        powerSpec[bin] = 0;
        outHarmArray[i] = (float) 10*log10(powerSpec[bin]/powerSpec[toneBin]);
      }
    }
    
    // return harmonic power
    local_THD_dB   = (float) 10*log10(harmonicPwr / powerSpec[toneBin]); 
    return (local_THD_dB);
  }  
} // namespace

LTXC::DCVAPI::DiagStatus WDSP_AdcACPerformanceTestsFilterArray::Execute(const utl_IPinML& iPins)
{
  bool testPassed = true;
  int testID = 0;
  double expect = 0.0;
  double loLim  = 0.0;
  double hiLim  = 0.0;
  bool plotTimeDomain(false);
  bool plotFreqDomain(false);
  double xAxisMin(0);
  double xAxisMax(0); // 0 means all samples
  bool dumpData(false);
  int verbose(0);
  bool runAPins(true);
  bool runBPins(true);
  bool applyCal(true);
  bool useFreqFile(true);
  const char *dataSavePath = "";
  int SFDRStartBin(0);
  int SFDRStopBin(0);
  int SFDRStepBin(1);
  double slope(0.24);
  double yIntercept(-10);
  double SINADSlope(0.075);
  double SINADyIntercept(-39);
  int THDNumHarms(5);
  const char *forceChanSel = "All";
  int forceChan(0); // 0 means cal all chans  
  bool isSim = Core::TesterBusIf::isSimMode();

  // DSP settings
  double adcClk(0); // 0 means ConvRate will be calculated automatically
  double desiredBin(10e3); // 10 kHz FFT bin
  double bin(10e3); // 10 kHz FFT bin
  int samples(2097152); // 2^21 samples
  unsigned decimation(1);

  const WDSPSupport &suppRef(WDSPSupport::reference());
  bool isDmdx = suppRef.IsDmdx();

  // Source Settings
  int genSlot(192);
  int cbitSlot(0); // CBits used to control muxes    
  //std::vector<double> frequency { 1e6, 3e6, 10e6, 30e6, 100e6, 300e6, 1000e6, 2800e6, 3200e6 };
  std::vector< std::pair<int,double>> testPoints = { {5,1e6}, {6,2.5e6}, {4,12e6}, {8,100e6},
                                                   {2,900e6}, {3,1500e6}, {7,2300e6}, {1,3200e6}
                                                   };
  std::string channels[8] = { "1A", "1B", "2A", "2B", "3A", "3B", "4A", "4B" };
  double level(4.0); // 4 dBm
  double maxOutputPower(15.0);

  DCV::GenericDlog::useRegistry(WDSP_vrf_Registry);
  DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  DiagSupportLib::GetCharParameter("Verbose", verbose);
  if (isDmdx) {  
    DiagSupportLib::GetCharParameter("RunAPins", runAPins);
    DiagSupportLib::GetCharParameter("RunBPins", runBPins);
  }
  DiagSupportLib::GetCharParameter("PlotTimeDomain", plotTimeDomain);
  DiagSupportLib::GetCharParameter("PlotFreqDomain", plotFreqDomain);
  DiagSupportLib::GetCharParameter("xAxisMin", xAxisMin);
  DiagSupportLib::GetCharParameter("xAxisMax", xAxisMax);
  DiagSupportLib::GetCharParameter("DumpData", dumpData);
  DiagSupportLib::GetCharParameter("GeneratorSlot", genSlot);  
  DiagSupportLib::GetCharParameter("ApplyCal", applyCal);  
  DiagSupportLib::GetCharParameter("UseFrequencyFile", useFreqFile);  
  DiagSupportLib::GetCharParameter("Level(dBm)", level);  
  DiagSupportLib::GetCharParameter("MaxOutputPower", maxOutputPower);  
  DiagSupportLib::GetCharParameter("SaveDataPath", dataSavePath);
  // Bug in GetCharParam with String variables. Need to immediately copy the 
  // value after calling GetCharParam
  std::string dataPath(dataSavePath);

  DiagSupportLib::GetCharParameter("ConverterRate", adcClk);  
  DiagSupportLib::GetCharParameter("DesiredBin", desiredBin);  
  DiagSupportLib::GetCharParameter("NumSamples", samples);  
  if (isDmdx)
    DiagSupportLib::GetCharParameter("CbitSlot_DMDx", cbitSlot);
  else
    DiagSupportLib::GetCharParameter("CbitSlot_PAx", cbitSlot);
  // Allow to override OVI slot with env variable
  if (getenv("WDSP_CBIT_SLOT")) {
    int cbitSlotOverride = std::stoi(getenv("WDSP_CBIT_SLOT"));
    if (cbitSlotOverride != cbitSlot)
      cbitSlot = cbitSlotOverride;
  }

  DiagSupportLib::GetCharParameter("SFDRStartBin", SFDRStartBin);  
  DiagSupportLib::GetCharParameter("SFDRStopBin", SFDRStopBin);  
  DiagSupportLib::GetCharParameter("SFDRStepBin", SFDRStepBin);  
  DiagSupportLib::GetCharParameter("SFDRSlope", slope);  
  DiagSupportLib::GetCharParameter("SFDRyIntercept", yIntercept);  
  DiagSupportLib::GetCharParameter("SINADSlope", SINADSlope);  
  DiagSupportLib::GetCharParameter("SINADyIntercept", SINADyIntercept);  
  DiagSupportLib::GetCharParameter("THDNumHarms", THDNumHarms);  
  DiagSupportLib::GetCharParameter("ForceChanSel", forceChanSel);
  // Bug in GetCharParam with String variables. Need to immediately copy the 
  // value after calling GetCharParam
  StringS chanToForce(forceChanSel);

  // Use formula to calculate SFDR start bin, unless char param overrides it
  bool useSFDRFormula(true);
  if (SFDRStartBin != 0)
    useSFDRFormula = false;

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

  if (useFreqFile) { // Load test Freq from file
    std::stringstream filePath;  
    filePath  << "/opt/ltx/testers/" << SYS.GetTesterName() << "/calfiles/WdspTestFrequencyFile";

    if(fileExists(filePath.str())){
      std::ifstream fin(filePath.str());
      // Opening may fail, always check
      if (!fin) { 
        std::cout << "Warning, could not open frequecny file. Creating a default file" << std::endl; 
      }

      //std::vector<double> tempFreqArray;
      std::vector< std::pair<int,double>> tempVec;      
      double tempFreq(0);
      int tempFilter(0);
      std::string ignoreData;            
      while (fin >> tempFreq >> tempFilter, getline(fin, ignoreData))
        tempVec.push_back(std::make_pair(tempFilter,tempFreq));

      // Overwrite default frequecny list
      testPoints = tempVec;
    }
    else { // create a file with the default frequecny list
      std::ofstream fout; 
      fout.open(filePath.str());
      for (auto it = testPoints.begin(); it!=testPoints.end(); it++) {
        fout << it->second << "\t" << it->first << std::endl;
      }
      fout.close();
    }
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
   if (calDataRef.LoadCalFactors(genSerialNum)) 
     std::cout << "Successfully loaded cal from file\n";
   else
     std::cout << "Error: Unable to load cal from file\n";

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

   if (chanToForce == "All" || chanToForce == "all" || chanToForce == "ALL")
     forceChan = 0;
   else if (chanToForce == "1A" || chanToForce == "1a")
     forceChan = 1;
   else if (chanToForce == "1B" || chanToForce == "1b")
     forceChan = 2;
   else if (chanToForce == "2A" || chanToForce == "2a")
     forceChan = 3;
   else if (chanToForce == "2B" || chanToForce == "2b")
     forceChan = 4;
   else if (chanToForce == "3A" || chanToForce == "3a")
     forceChan = 5;
   else if (chanToForce == "3B" || chanToForce == "3b")
     forceChan = 6;
   else if (chanToForce == "4A" || chanToForce == "4a")
     forceChan = 7;
   else if (chanToForce == "4B" || chanToForce == "4b")
     forceChan = 8;

   WDSPFactoryCal::freqMap calData;      
   int prevFilterIdx(-1);
   bool useCalcConvRate(true);
   if (adcClk != 0)
     useCalcConvRate = false;
   for (auto test: testPoints)
   {
     int filt(test.first);
     double freq(test.second);

     // Only change filter mux selection if it is different from the prev
     // selection
     if (filt != prevFilterIdx) {
       int invertedFilterBits = ~filt & 0xf;
       if (verbose & 0x2) std::cout << "invertedFilterBits = 0x" << std::hex << invertedFilterBits << std::dec << std::endl;
       CBIT.Set(filterCtrlPins, invertedFilterBits);
     }

     int numCycles(freq/desiredBin);
     // numCycles must be an odd integer
     if ((numCycles % 2) == 0)
       ++numCycles;

     // If converterRate is 0(default), calculate the convRate based on freq
     // and number of samples 
     if (useCalcConvRate) {
       bin = freq/numCycles;
       adcClk = freq/numCycles*samples;
       if ((adcClk < 1.8e9) || (adcClk > 2.5e9)) {
         std::cout << "Error: DesiredBin is out of range. Valid range is from " 
                   << double(1.8e9/samples) << " to "
                   << double(2.5e9/samples) << std::endl;
         adcClk = 2.5e9;
       }
     }
     else // converterRate is specified in char params
     {
       // calculate bin from converterRate
       bin = adcClk/samples;
     }
     double sampleRate(adcClk/decimation);

     if (useSFDRFormula) {
       SFDRStartBin = (slope*(freq/1e6) + yIntercept) * (1000/bin);
       if (SFDRStartBin < 1)
         SFDRStartBin = 1;
       SFDRStopBin = SFDRStartBin;
     }

     int SINADStartBin = (SINADSlope*(freq/1e6) + SINADyIntercept) * (1000/bin);

     if (verbose & 0x4) {
       std::cout << "adcClk: " << adcClk << std::endl;
       std::cout << "bin: " << bin << std::endl;
       std::cout << "sampleRate: " << sampleRate << std::endl;
       std::cout << "samples: " << samples << std::endl;
       std::cout << "numCycles: " << numCycles << std::endl;
     }


     prevFilterIdx = filt;
     for(utl_IPinMLIter pItr = iPins.Begin(); !pItr.End(); ++pItr) {   
       int slot = (*pItr).GetBoardSlot();
       int chan = (*pItr).GetBoardChannel();
       int pgid = (*pItr).GetPgid();
       UTL::PinML pinml = UTL_GetPinMLFromPgid(pgid);
       utl_IPinML iPin = UTL_GetInternalPinML(pinml);
       Core::ResourceItem const &rsrcItem(pItr->GetTesterBusResourceItem());
       int relId(rsrcItem.getInstrRelativeId());
       int portNum(relId+1);

       // Skip APins on dmdx if char param is false
       if (((relId%2) == 0) && (!runAPins))
         continue;

       // Skip BPins on dmdx if char param is false
       if (((relId%2) == 1) && (!runBPins))
         continue;
       
       // Get Wdsp SN
       Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
       std::string wdspSerialnum("");
       if (instr) {
         if (verbose & 0x1) std::cout << "WDSP Info: " << (*instr) << std::endl;
         Core::InstrumentInfo const &digInfo(instr->getInstrInfo());
         Core::InstrumentId const &digId(digInfo.getId());
         wdspSerialnum = digId.serialNum();
       }
       else {
         std::cout << "Error: WDSP Not Found on slot " << genSlot 
           << ". The correct SN will not be appended to the filenames" << std::endl;
       }

       // Get calFactors for current chan, filter        
       calData = calDataRef.GetFreqCalFactors(portNum,filt);

       // Connect SMA for channel to test
       WDSPDcvUtil::ConnectSMA(iPin, true/*connect*/);
       int chanMuxSel(relId+1);
       if (forceChan != 0) 
         chanMuxSel = forceChan;
       int invertedChanBits = ~(chanMuxSel) & 0xf; 
       if (verbose & 0x2) std::cout << "invertedChanBits = 0x" << std::hex << invertedChanBits << std::dec << std::endl;
       CBIT.Set(chanCtrlPins, invertedChanBits);
       usleep(25000); //  25ms settling delay for the muxes     
       rssgs_SetRFState(handle, VI_TRUE); // Turn Output On  

       double calFactor(0);
       if (applyCal)
         calDataRef.GetSourceCalFactor(calData, freq, calFactor, verbose);

       double levelToProgram(level+calFactor);
       // Limit max output to 15 dBm
       if (levelToProgram > maxOutputPower) {
         levelToProgram = maxOutputPower;
         std::cout << "Warning: Generator level exceeds MaxOutputPower " << maxOutputPower <<  " dBm. Level is set to " << levelToProgram << " dBm" << std::endl;
       }
       if (verbose & 0x1) std::cout << "Programmed Level: " << levelToProgram << std::endl;
       // Program the Source
       rssgs_SetFrequencyAndLevel(handle, freq, levelToProgram);
       usleep(5000); //  5ms settling delay      

       // Perform the capture
       FloatS2D capAry(1,samples); // TODO: update when finished
       WDSPDcvUtil::DoCapture((*pItr), adcClk, decimation, samples, capAry, false /*enablePlot*/, false);
       IntS fundBin = BinNumberReal(FloatS(freq), FloatS(sampleRate), UnsignedS(samples)); 
       IntS lowerInBandBin(1);
       IntS upperInBandBin = (int)(samples/2.0) - 2;
       bool inDB(true); // THD
       FloatS1D outHarmArray(THDNumHarms); // THD
       double percent(10.0); // SFDR
       double SINADSum(0.0); // SINAD
       double harmPwr(0.0); // THD

       FloatS THD, SNHR, SINAD, SFDR, AmplitudeVp, AmplitudedBm;
       FloatS1D dftHarm;
       FloatS1D data = capAry[0];

       FloatS1D powerFFT(samples);
       Pwrfft (samples, false, data , powerFFT);

       double *lArray;
       int sz = powerFFT.GetSize();
       lArray = new double[sz];
       svFloatS1D2dArray (powerFFT, lArray);

       SINAD = measureSINADLocal(samples, fundBin, lArray, lowerInBandBin, upperInBandBin, SINADStartBin, SINADSum);             
       SFDR = measureSFDRLocal(samples, fundBin, SFDRStartBin, SFDRStopBin, SFDRStepBin, lArray, percent);
       // Dlog SFDR in linear units for Cpk purposes
       double SFDR_Gain = pow(10, (SFDR/(-10)));
       THD = measureTHDLocal(IntS(samples), fundBin, THDNumHarms, powerFFT, outHarmArray, inDB, lowerInBandBin, upperInBandBin, harmPwr);       
       // Dlog THD in linear units for Cpk purposes
       double THD_Gain = pow(10, (THD/10));
       
       // SNHRPwr = SINADSum - harmPwr
       // snhr_dB = (T)(10 * log10(freqDomainArray[fundBin]/SNHRPwr));
       double SNHRPwr = SINADSum-harmPwr;
       SNHR = (10 * log10(powerFFT[fundBin]/SNHRPwr));

       dftHarm = MATH.DFTHarmonics(data, FloatS(freq), FloatS(sampleRate), IntS(5) /*numHarms*/);
       AmplitudeVp = dftHarm[0];
       // Convert Vpeak to dBm
       AmplitudedBm = 10 + 20*log10(AmplitudeVp);
       delete [] lArray;         

       if (verbose & 0x1)
       {
         std::cout << "chan: " << chan << std::endl
           << "freq: " << freq/1e6 << "MHz" << std::endl
           << "Amplitude = " << AmplitudeVp << "Vp" << std::endl
           << "Amplitude = " << AmplitudedBm << "dBm" << std::endl
           << "fundBin: " << fundBin << std::endl
           << "THD: " << THD << std::endl
           << "SINAD: " << SINAD << std::endl
           << "SNHR: " << SNHR << std::endl
           << "SFDR: " << SFDR << std::endl
           << std::endl;
       }

       std::stringstream limitName;
       if (freq < 1.75e6)
         limitName << "Amplitude_1MHz";
       else if (freq < 7.25e6)
         limitName << "Amplitude_2.5MHz";
       else if (freq < 56e6)
         limitName << "Amplitude_12MHz";
       else if (freq < 500e6)
         limitName << "Amplitude_100MHz";
       else if (freq < 1200e6)
         limitName << "Amplitude_900MHz";
       else if (freq < 1900e6)
         limitName << "Amplitude_1500MHz";
       else if (freq < 2750e6)
         limitName << "Amplitude_2300MHz";
       else 
         limitName << "Amplitude_3200MHz";

       DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expect, loLim, hiLim, 0.0, 0.0, 0.0);   
       std::stringstream comment;
       comment << "Adc: Amplitude Chan:" << channels[relId] << " Filter:" << filt << " Freq:"<< freq/1e6 << "MHz";
       testID = (10e3) + (freq/1e6); 
       if (isSim)
         AmplitudedBm = expect;
       testPassed = DCV::GenericDlog::DLog(
           testID,
           slot, 
           chan,
           AmplitudedBm,
           expect,
           loLim,
          hiLim,
          DCV::DLOG_SCALE_AUTO,
          DCV::DLOG_UNIT_DBM,
          comment.str().c_str());

      limitName.str("");
      if (freq < 1.75e6)
        limitName << "THD_1MHz";
      else if (freq < 7.25e6)
        limitName << "THD_2.5MHz";
      else if (freq < 56e6)
        limitName << "THD_12MHz";
      else if (freq < 500e6)
        limitName << "THD_100MHz";
      else if (freq < 1200e6)
        limitName << "THD_900MHz";
      else if (freq < 1900e6)
        limitName << "THD_1500MHz";
      else if (freq < 2750e6)
        limitName << "THD_2300MHz";
      else
        limitName << "THD_3200MHz";

      DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expect, loLim, hiLim, 0.0, 0.0, 0.0);   
      comment.str("");
      // Display the measured val in dBc in the test comment
      comment << "Adc: THD Gain Chan:" << channels[relId] << " Filter:" << filt << " Freq:"<< freq/1e6 << "MHz Measured " << THD << " dBc" ;
      testID = 10e4 + (10e3) + (freq/1e6); 
      if (isSim)
        THD_Gain = expect;
      testPassed = DCV::GenericDlog::DLog(
          testID,
          slot, 
          chan,
          THD_Gain,
          expect,
          TR_NO_FLOAT,
          hiLim,
          DCV::DLOG_SCALE_MICRO,
          DCV::DLOG_UNIT_GAIN,
          comment.str().c_str());

      limitName.str("");
      if (freq < 1200e6)
        limitName << "SINAD_1_900MHz";
      else if (freq < 1900e6)
        limitName << "SINAD_1500MHz";
      else if (freq < 2750e6)
        limitName << "SINAD_2300MHz";
      else
        limitName << "SINAD_3200MHz";

      DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expect, loLim, hiLim, 0.0, 0.0, 0.0); 
      comment.str("");
      comment << "Adc: SINAD Chan:" << channels[relId] << " Filter:" << filt << " Freq:"<< freq/1e6 << "MHz";
      testID = 20e4 + (10e3) + (freq/1e6); 
      if (isSim)
        SINAD = expect;
      testPassed = DCV::GenericDlog::DLog(
          testID,
          slot, 
          chan,
          SINAD,
          expect,
          loLim,
          hiLim,
          DCV::DLOG_SCALE_AUTO,
          DCV::DLOG_UNIT_DBC,
          comment.str().c_str());
      
      limitName.str("");
      if (freq < 1.75e6)
        limitName << "SNHR_1MHz";
      else if (freq < 7.25e6)
        limitName << "SNHR_2.5MHz";
      else if (freq < 56e6)
        limitName << "SNHR_12MHz";
      else if (freq < 500e6)
        limitName << "SNHR_100MHz";
      else if (freq < 1200e6)
        limitName << "SNHR_900MHz";
      else if (freq < 1900e6)
        limitName << "SNHR_1500MHz";
      else if (freq < 2750e6)
        limitName << "SNHR_2300MHz";
      else 
        limitName << "SNHR_3200MHz";

      DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expect, loLim, hiLim, 0.0, 0.0, 0.0);      
      comment.str("");
      comment << "Adc: SNHR Chan:" << channels[relId] << " Filter:" << filt << " Freq:" << freq/1e6 << "MHz";
      testID = 30e4 + (10e3) + (freq/1e6); 
      if (isSim)
        SNHR = expect;
      testPassed = DCV::GenericDlog::DLog(
          testID,
          slot, 
          chan,
          SNHR,
          expect,
          loLim,
          hiLim,
          DCV::DLOG_SCALE_AUTO,
          DCV::DLOG_UNIT_DB,
          comment.str().c_str());

      limitName.str("");
      if (freq < 1.75e6)
        limitName << "SFDR_1MHz";
      else if (freq < 7.25e6)
        limitName << "SFDR_2.5MHz";
      else if (freq < 56e6)
        limitName << "SFDR_12MHz";
      else if (freq < 500e6)
        limitName << "SFDR_100MHz";
      else if (freq < 1200e6)
        limitName << "SFDR_900MHz";
      else if (freq < 1900e6)
        limitName << "SFDR_1500MHz";
      else if (freq < 2750e6)
        limitName << "SFDR_2300MHz";
      else 
        limitName << "SFDR_3200MHz";

      DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expect, loLim, hiLim, 0.0, 0.0, 0.0);   
      comment.str("");
      // Display the measured val in dBc in the test comment
      comment << "Adc: SFDR Gain Chan:" << channels[relId] << " Filter:" << filt << " Freq:"<< freq/1e6 << "MHz Measured " << SFDR << " dBc";
      testID = 40e4 + (10e3) + (freq/1e6); 
      if (isSim)
        SFDR_Gain = expect;
      testPassed = DCV::GenericDlog::DLog(
          testID,
          slot, 
          chan,
          SFDR_Gain,
          expect,
          TR_NO_FLOAT,
          hiLim,
          DCV::DLOG_SCALE_NANO,
          DCV::DLOG_UNIT_GAIN,
          comment.str().c_str());

      // Dump and/or Plot Time-Domain and Frequency-Domain Data
      if (dumpData | plotTimeDomain | plotFreqDomain) {
        FloatS1D freqDomainData = MATH.PowerFFT(data);
        freqDomainData = 10*MATH.Log(10*freqDomainData); // convert to dBm

        if(dumpData) {
          std::stringstream dumpFile;
          dumpFile << dataPath << "/AdcAcVrf_TimeDomain_SN" << wdspSerialnum << "_Chan" << channels[relId] << "_" << freq << "_DataDump.txt";
          WDSPDcvUtil::DumpCaptureS1D(data, dumpFile.str().c_str());

          dumpFile.str("");
          dumpFile << dataPath << "/AdcAcVrf_FrequencyDomain_SN" << wdspSerialnum << "_Chan" << channels[relId] << "_" << freq << "_DataDump.txt";
          DumpAdcFrequencyDomainDataS1D(freqDomainData, dumpFile.str().c_str(), bin);
        }

        if(plotTimeDomain) {
          // plot time domain
          int arraySize(data.GetSize());
          FloatS2D timeDomainDataPlot(2,arraySize);
          for(int x(0); x < arraySize; ++x){
            timeDomainDataPlot[0][x] = x;
            timeDomainDataPlot[1][x] = data[x];
          }

          std::stringstream outFileName;
          outFileName << dataPath<< "/AdcAcVrf_TimeDomain_SN" << wdspSerialnum << "_Chan" << channels[relId] << "_" << freq;
          StringS1D headers(2);
          headers[0] = "Sample";
          headers[1] = "Time Domain (V)";
          WDSPDcvUtil::WriteSVArray(timeDomainDataPlot, headers, outFileName.str(), "\t");

          int xAxisMaxTemp(xAxisMax);
          if (xAxisMaxTemp == 0)
            xAxisMaxTemp = arraySize;

          std::string cmd = WDSPDcvUtil::composePlotCmd(timeDomainDataPlot, outFileName.str(), 0 /*lines*/, headers);      

          std::ostringstream buff;
          buff << "Time Domain: Ch " << channels[relId] << " Freq: " << freq;
          WDSPDcvUtil::xyPlot(cmd.c_str(),
              outFileName.str().c_str(),
              "Sample",          // x-axis label
              "V",                // y-axis label
              buff.str().c_str(),  // title
              false,            // logarithmic scale for X
              false,           // logarithmic scale for Y
              xAxisMin,
              xAxisMaxTemp,
              -0.6,
              0.6
              );
        }
        
        if(plotFreqDomain) {
          // plot frequency domain
          int arraySize(freqDomainData.GetSize());
          FloatS2D freqDomainDataPlot(2,arraySize);
          for(int x(0); x < arraySize; ++x){
            freqDomainDataPlot[0][x] = bin*x;
            freqDomainDataPlot[1][x] = freqDomainData[x];
          }

          std::stringstream outFileName;
          outFileName << dataPath << "/AdcAcVrf_FreqDomain_SN" << wdspSerialnum << "_Chan" <<  channels[relId] << "_" << freq;
          StringS1D headers(2);
          headers[0] = "Frequency(Hz)";
          headers[1] = "Frequency Domain (dBc)";
          WDSPDcvUtil::WriteSVArray(freqDomainDataPlot, headers, outFileName.str(), "\t");

          int xAxisMaxTemp(xAxisMax);
          if ((xAxisMaxTemp == 0))
            xAxisMaxTemp = arraySize*bin;

          std::string cmd = WDSPDcvUtil::composePlotCmd(freqDomainDataPlot, outFileName.str(), 0 /*lines*/, headers);      

          std::ostringstream buff;
          buff << "Frequency Domain: Ch " << channels[relId] << " Freq: " << freq;
          WDSPDcvUtil::xyPlot(cmd.c_str(),
              outFileName.str().c_str(),
              "Freq(Hz)",          // x-axis label
              "dBm",                // y-axis label
              buff.str().c_str(),  // title
              false,            // logarithmic scale for X
              false,           // logarithmic scale for Y
              xAxisMin,        // X-axis min
              xAxisMaxTemp,    // X-axis max
              -160,            // Y1 min
              20);             // Y2 max
        }
      }

      rssgs_SetRFState(handle, VI_FALSE); // Turn Output Off      
      usleep(5000); //  5ms settling delay      
      // Disconnect SMA for channel
      WDSPDcvUtil::ConnectSMA(iPin, false/*connect*/);

    } // pin loop
  } // freq loop
   
  // Disable DUT power supplies
  if (isDmdx)
  {
    SYS.DisableDUTPower(dutSupplyPin);
    usleep(100000); // Settling time for DUTPower (100ms)
  }
  rssgs_SetFrequencyAndLevel(handle, 1000000, -120); // Turn down source
  rssgs_SetRFState(handle, VI_FALSE); // Turn Output Off
  rssgs_close(handle); // Close Connections

  // Do not want to reset the cbits to prevent unnecessary switching when
  // looping
  //CBIT.Close(chanCtrlPins);    
  //CBIT.Close(filterCtrlPins);
   
  return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

void WDSP_AdcACPerformanceTestsFilterArray::TaskCleanup(const utl_IPinML& iPins)
{
}
