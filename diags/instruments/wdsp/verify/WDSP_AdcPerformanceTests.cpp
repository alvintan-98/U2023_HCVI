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
#include "support_lib/wdsp_dig/ADCRegisters.h"
#include "support_lib/wdsp_dig/WDSPConfigSupport.h"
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

  FloatS  measureSNHRFloat (IntS inPoints, IntS fundBin, FloatS1D &timeArray, IntS startBin, IntS UpperInBandBin)
  {
    int sz;
    int numPoints = inPoints, fund = fundBin, start = startBin, inBandU = UpperInBandBin;
    double lValue;
    double *lArray;
    sz = timeArray.GetSize();
    lArray = new double[sz];
    svFloatS1D2dArray (timeArray, lArray);
    lValue = measureSNHR (numPoints, fund, lArray, start, inBandU);
    delete [] lArray;
    return(lValue);
  }

  FloatS  measureSINADFloat(IntS inPoints, IntS fundBin, FloatS1D &timeArray, IntS lowerInBandBin, IntS UpperInBandBin)
  {
    int sz;
    int numPoints = inPoints, fund = fundBin, inBandL = lowerInBandBin, inBandU = UpperInBandBin;
    double lValue;
    double *lArray;
    sz = timeArray.GetSize();
    lArray = new double[sz];
    svFloatS1D2dArray (timeArray, lArray);
    lValue = measureSINAD (numPoints, fund, lArray, inBandL, inBandU);
    delete [] lArray;
    return(lValue);
  }

  FloatS  measureSFDRFloat (IntS inPoints, IntS fundBin, FloatS1D &timeDomain, FloatS percent)
  {
    int sz;
    int numPoints = inPoints, fund = fundBin;
    double lValue,lValue2 = percent;
    double *lArray;
    sz = timeDomain.GetSize();
    lArray = new double[sz];
    svFloatS1D2dArray (timeDomain, lArray);
    lValue = measureSFDR (numPoints, fund, lArray, lValue2);
    delete [] lArray;
    return(lValue);
  }

  bool fileExists(const std::string& filename)
  {
    struct stat buf;
    if (stat(filename.c_str(), &buf) != -1)
      return true;
    return false;
  }
  
  FloatS  measureTHDLocal  (IntS inPoints, IntS fundBin, IntS numHarms, FloatS1D timeArray, FloatS1D outHarmArray, BoolS inDB, IntS lowerInBandBin, IntS UpperInBandBin)
  {
    FloatS harmonicPwr = 0.0;
    FloatS local_THD_dB = 0;
    int index = 0;
    int bin   = 0;
    int i     = 0;
    int imageBand = 0;
    int image = 0;
    int tempBin = 0;
    int toneBin = fundBin;
    FloatS1D powerSpec(inPoints);
    Pwrfft (inPoints, false, timeArray , powerSpec);

    for(index = 2, i = 0; index <= numHarms; index++, i++)
    { 
      bin = ((index*toneBin)%inPoints);
      if(bin > inPoints/2)
      {
        bin = inPoints - bin;
        imageBand = (int)(2*bin/inPoints - 0.5);
        image = (int)(bin - imageBand*inPoints/2);
        if ((imageBand%2) == 0) {
          bin = image;
        }
        else
          bin = inPoints/2 - image;
      }
      if(bin == inPoints)
        harmonicPwr = harmonicPwr + (0.5*powerSpec[bin]);

      if((bin != 0)&&(bin != toneBin)&&(bin != tempBin) && (bin != (int)(inPoints/2))) {
        harmonicPwr = harmonicPwr + powerSpec[bin];
        outHarmArray[i] = (float) 10*log10(powerSpec[bin]/powerSpec[toneBin]);
        tempBin = bin;
      }
    }
    local_THD_dB   = (float) 10*log10(harmonicPwr / powerSpec[toneBin]); 
    return (local_THD_dB);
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
} // namespace

LTXC::DCVAPI::DiagStatus WDSP_AdcInputOffset::Execute(const utl_IPinML& iPins)
{
  bool testPassed = true;
  int testID = 0;
//  char message[128]; // unused
  double expect = 0.0;
  double loLim  = 0.0;
  double hiLim  = 0.0;
  int samples(262144);
  double sampleRate(2.18435130406e9);
  unsigned decimation(1);
  bool enablePlot(false);
  int verbose(0);
  bool isSim = Core::TesterBusIf::isSimMode();  

  utl_IPinML digAiPins;
  PinML digAPins;
  WDSPDcvUtil::getDigAPins(iPins, digAPins, digAiPins);
  int numPins(digAPins.GetNumPins());
  const Core::Resource gRsrc(digAiPins.GetFilteredTesterBusResource());    

  DCV::GenericDlog::useRegistry(WDSP_vrf_Registry);
  DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  DiagSupportLib::GetCharParameter("Verbose", verbose);
  DiagSupportLib::GetCharParameter("EnablePlot", enablePlot);
  FloatS1D dcOffsetUncorrected(numPins);  
  FloatS2D capAryNoisyUncorrected;

  // Perform the capture with the adc input offset disabled
  WDSPDcvUtil::DoCapture(digAiPins, sampleRate, decimation, samples, capAryNoisyUncorrected, enablePlot, false);

  for(utl_IPinMLIter pItr = digAiPins.Begin(); !pItr.End(); pItr++) {   
    int pin_index((*pItr).GetPinIndex());
    dcOffsetUncorrected[pin_index] = MATH.Average(capAryNoisyUncorrected[pin_index]);
    if (verbose)
    {
      std::cout << "pin_index: " << pin_index 
                << " dcOffsetUncorrected: " << dcOffsetUncorrected 
                << std::endl;
    }
  }

  DiagSupportLib::GetTaskLimits("Adc_001", expect, loLim, hiLim, 0.0, 0.0, 0.0);   
  if (isSim)
    dcOffsetUncorrected = expect;
  testPassed &= WDSPDcvUtil::DLog(
        /* testID    */ ++testID,
        /* utl_IPinML*/ digAiPins,
        /* FloatS1D  */ dcOffsetUncorrected,
        /* expected  */ expect,
        /* loLim     */ loLim,
        /* hiLim     */ hiLim,
        /* scaling   */ DCV::DLOG_SCALE_AUTO,
        /* units     */ DCV::DLOG_UNIT_VOLT,
        /* comment   */ "Adc: Input Offset Uncorrected",
        /* numDigits */ DCV::DlogDefaultPrecision,
        /*           */ DCV::STDF_RATIO_LINEAR
        );

  return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

void WDSP_AdcInputOffset::TaskCleanup(const utl_IPinML& iPins)
{
  //WDSPDcvUtil::Init(iPins);
}

LTXC::DCVAPI::DiagStatus WDSP_AdcPerformanceTests::Execute(const utl_IPinML& iPins)
{
  bool testPassed = true;
  int testID = 0;
//  char message[128]; // unused
  double expect = 0.0;
  double loLim  = 0.0;
  double hiLim  = 0.0;
  int samples(2457600);
  double fundamentalFrequency(100e6);
  double fourierFrequency(1e3);
  double fullScale(1.02);
  bool enablePlot(false);
  int verbose(0);
  bool isSim = Core::TesterBusIf::isSimMode();    

  utl_IPinML digAiPins, allDigAiPins;
  PinML digAPins, allDigAPins;
  WDSPDcvUtil::getDigEvenAPins(iPins, digAPins, digAiPins); // 100MHz sinewave only available on Chans 2 and 4
  WDSPDcvUtil::getDigAPins(iPins, allDigAPins, allDigAiPins); // Get all pins for noise floor check
  int numPins(digAPins.GetNumPins());
  int numAllPins(allDigAPins.GetNumPins());
  const Core::Resource gRsrc(digAiPins.GetFilteredTesterBusResource());    

  DCV::GenericDlog::useRegistry(WDSP_vrf_Registry);
  DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  DiagSupportLib::GetCharParameter("Verbose", verbose);
  DiagSupportLib::GetCharParameter("EnablePlot", enablePlot);
  FloatS2D capAry, capAryNoSignal;
  FloatS2D spectrumAry, spectrumAryNoSignal;
  
  // Capture the 100MHz Sinewave
  WDSPDcvUtil::SinewaveDirectCapture(digAiPins, capAry, spectrumAry, enablePlot, false);
  
  // Do a capture with the 100MHz sinewave disabled (used for noise measurement)
  //WDSPDcvUtil::SinewaveDirectCapture(allDigAiPins, capAryNoSignal, spectrumAryNoSignal, enablePlot, true);

  // The length of spectrumAry is one more than half of the length of the input array (capAry)
  // the length of HarmonicDistortion should be equal to spectrumAry
  FloatS2D HarmonicDistortion(numPins,((samples/2)+1));
  FloatS1D HarmonicDistortion200MHz(numPins);
  FloatS1D HarmonicDistortion300MHz(numPins);
  FloatS1D HarmonicDistortion400MHz(numPins);
  FloatS1D HarmonicDistortion500MHz(numPins);
  FloatS1D HarmonicDistortion600MHz(numPins);
  FloatS1D HarmonicDistortion700MHz(numPins);

  FloatS2D nonHarmonicSpurFreq(numPins, 5);
  FloatS2D nonHarmonicSpurBin(numPins, 5);
  FloatS2D nonHarmonicSpurMag(numPins, 5);

  FloatS1D noiseFloor100MHz(numPins);
  FloatS1D noiseFloorNoSignal(numAllPins);

  for(utl_IPinMLIter pItr = digAiPins.Begin(); !pItr.End(); pItr++) {   
    int pin_index((*pItr).GetPinIndex());

    // Find amplitude of the fundamental 100MHz sine wave
    FloatS fundamentalPower = MATH.Sqrt(spectrumAry[pin_index][int(fundamentalFrequency / 1.0e3)]);
    if (verbose > 0) std::cout << "BinIndx = " << int(fundamentalFrequency / 1.0e3) << std::endl;
    if (verbose > 0) std::cout << "fundamentalPower = " << fundamentalPower << std::endl;

    // Convert to dBfs
    FloatS fundamentalDbfs = 20 * MATH.Log(fundamentalPower/fullScale); 
    if (verbose > 0) std::cout << "fundamentalDbfs = " << fundamentalDbfs << std::endl;

    // Normalize spectrumAry to th fundamental level
    spectrumAry[pin_index] /= MATH.Max(spectrumAry[pin_index]);

    // Find the level of the first 6 harmonic spurs, then set its element in spectrumAry to zero.
    // Also want to set the 7th spur to 0
    for (int harmNum(1); harmNum < 8; ++harmNum)
    {
      int index = ((harmNum+1)*fundamentalFrequency / 1.0e3);
      HarmonicDistortion[pin_index][harmNum-1] = 10 * MATH.Log(spectrumAry[pin_index][index]);
      spectrumAry[pin_index][index] = 0.0;
      if (verbose > 0)
      {
        std::cout << "index = " << index 
          << " HarmonicDistortion[" << pin_index << "][" << harmNum-1 << "] = " 
          << HarmonicDistortion[pin_index][harmNum-1]
          << std::endl;
      }
    }

    HarmonicDistortion200MHz[pin_index] = HarmonicDistortion[pin_index][0];
    HarmonicDistortion300MHz[pin_index] = HarmonicDistortion[pin_index][1];
    HarmonicDistortion400MHz[pin_index] = HarmonicDistortion[pin_index][2];
    HarmonicDistortion500MHz[pin_index] = HarmonicDistortion[pin_index][3];
    HarmonicDistortion600MHz[pin_index] = HarmonicDistortion[pin_index][4];
    HarmonicDistortion700MHz[pin_index] = HarmonicDistortion[pin_index][5];

    // Test ADC3: Adc Non-harmonic Spurs
    // Set all bins +/- 2MHz of the carrier at 100MHz to zero
    // Fourier Freq = 1kHz
    // 2 MHz = 2MHz / 1khz = 2000 bins
    // 100 MHz = 100MHz / 1kHz = Bin 100000
    // So, Set +/- 2000 bins around Bin 100000 to zero
    int firstBin = (fundamentalFrequency/fourierFrequency) - (2e6 / fourierFrequency);
    int lastBin = (fundamentalFrequency/fourierFrequency) + (2e6 / fourierFrequency);
    for(int i(firstBin); i < lastBin; ++i)
    {
      spectrumAry[pin_index][i] = 0.0;
    }

    // Set the DC bin (Bin 0) to zero so it does not show up as a spur
    spectrumAry[pin_index][0] = 0.0;

    // Search for the next five highest frequency bins. After each spur is
    // found, set it to 0 in spectrumAry
    for(int j(0); j < 5; ++j)
    {
      int spurBin = VP.IndexMax(spectrumAry[pin_index], 1/*incr*/, spectrumAry[pin_index].GetSize());
      nonHarmonicSpurBin[pin_index][j] = spurBin;

      // Calculate the magnitude and frequency
      nonHarmonicSpurMag[pin_index][j] = 10 * MATH.Log(spectrumAry[pin_index][spurBin]) + fundamentalDbfs;
      nonHarmonicSpurFreq[pin_index][j] = spurBin * 1000; 

     // Set the found spur to zero
      spectrumAry[pin_index][spurBin] = 0.0;
    }

    // Test Adc 3: ADC Broadband Noise Floor
    // The broadband noise floor is the sum of the noise power after the close in phase 
    // noise and the worst spurs have been removed.  This indicates the random noise power 
    // across the full bandwidth of the ADC.  It is calculated as the sum of the power in each bin.
    noiseFloor100MHz[pin_index]  = 10 * MATH.Log(MATH.Sum(spectrumAry[pin_index])) + fundamentalDbfs;

    if (verbose > 0)
    {
      std::cout << "PinInx: " << pin_index
        << " fundamentalPower: " << fundamentalPower
        << " fundamentalDbfs: " << fundamentalDbfs
        << std::endl;
    }
  }

#if 0
  // Now, disable the 100MHz sine wave.  This means that the ADC will see zero input signal (just noise).  
  for(utl_IPinMLIter pItr = allDigAiPins.Begin(); !pItr.End(); pItr++) {   
    int pin_index((*pItr).GetPinIndex());
    // Set Bin 0 (DC Bin) anf Bin 1 to 0
    spectrumAryNoSignal[pin_index][0] = 0.0;
    spectrumAryNoSignal[pin_index][1] = 0.0;
    noiseFloorNoSignal[pin_index]  = 10 * MATH.Log(MATH.Sum(spectrumAryNoSignal[pin_index]));
  }
#endif
  
  DiagSupportLib::GetTaskLimits("Adc_010", expect, loLim, hiLim, 0.0, 0.0, 0.0);   
  if (isSim)
    HarmonicDistortion200MHz = expect;
  testPassed &= WDSPDcvUtil::DLog(
      /* testID    */ testID,
      /* utl_IPinML*/ digAiPins,
      /* FloatS1D  */ HarmonicDistortion200MHz,
      /* expected  */ expect,
      /* loLim     */ loLim,
      /* hiLim     */ hiLim,
      /* scaling   */ DCV::DLOG_SCALE_AUTO,
      /* units     */ DCV::DLOG_UNIT_DBC,
      /* comment   */ "Adc: Harmonic Distortion 200MHz",
      /* numDigits */ DCV::DlogDefaultPrecision,
      /*           */ DCV::STDF_RATIO_LINEAR
      );

  DiagSupportLib::GetTaskLimits("Adc_011", expect, loLim, hiLim, 0.0, 0.0, 0.0);
  testID += 1000;
  if (isSim)
    HarmonicDistortion300MHz = expect;
  testPassed &= WDSPDcvUtil::DLog(
      /* testID    */ testID,
      /* utl_IPinML*/ digAiPins,
      /* FloatS1D  */ HarmonicDistortion300MHz,
      /* expected  */ expect,
      /* loLim     */ loLim,
      /* hiLim     */ hiLim,
      /* scaling   */ DCV::DLOG_SCALE_AUTO,
      /* units     */ DCV::DLOG_UNIT_DBC,
      /* comment   */ "Adc: Harmonic Distortion 300MHz",
      /* numDigits */ DCV::DlogDefaultPrecision,
      /*           */ DCV::STDF_RATIO_LINEAR
      );
  
  DiagSupportLib::GetTaskLimits("Adc_012", expect, loLim, hiLim, 0.0, 0.0, 0.0);   
  testID += 1000;  
  if (isSim)
    HarmonicDistortion400MHz = expect;
  testPassed &= WDSPDcvUtil::DLog(
      /* testID    */ testID,
      /* utl_IPinML*/ digAiPins,
      /* FloatS1D  */ HarmonicDistortion400MHz,
      /* expected  */ expect,
      /* loLim     */ loLim,
      /* hiLim     */ hiLim,
      /* scaling   */ DCV::DLOG_SCALE_AUTO,
      /* units     */ DCV::DLOG_UNIT_DBC,
      /* comment   */ "Adc: Harmonic Distortion 400MHz",
      /* numDigits */ DCV::DlogDefaultPrecision,
      /*           */ DCV::STDF_RATIO_LINEAR
      );

  DiagSupportLib::GetTaskLimits("Adc_013", expect, loLim, hiLim, 0.0, 0.0, 0.0);
  testID += 1000;  
  if (isSim)
    HarmonicDistortion500MHz = expect;
  testPassed &= WDSPDcvUtil::DLog(
      /* testID    */ testID,
      /* utl_IPinML*/ digAiPins,
      /* FloatS1D  */ HarmonicDistortion500MHz,
      /* expected  */ expect,
      /* loLim     */ loLim,
      /* hiLim     */ hiLim,
      /* scaling   */ DCV::DLOG_SCALE_AUTO,
      /* units     */ DCV::DLOG_UNIT_DBC,
      /* comment   */ "Adc: Harmonic Distortion 500MHz",
      /* numDigits */ DCV::DlogDefaultPrecision,
      /*           */ DCV::STDF_RATIO_LINEAR
      );

  DiagSupportLib::GetTaskLimits("Adc_014", expect, loLim, hiLim, 0.0, 0.0, 0.0);
  testID += 1000;  
  if (isSim)
    HarmonicDistortion600MHz = expect;
  testPassed &= WDSPDcvUtil::DLog(
      /* testID    */ testID,
      /* utl_IPinML*/ digAiPins,
      /* FloatS1D  */ HarmonicDistortion600MHz,
      /* expected  */ expect,
      /* loLim     */ loLim,
      /* hiLim     */ hiLim,
      /* scaling   */ DCV::DLOG_SCALE_AUTO,
      /* units     */ DCV::DLOG_UNIT_DBC,
      /* comment   */ "Adc: Harmonic Distortion 600MHz",
      /* numDigits */ DCV::DlogDefaultPrecision,
      /*           */ DCV::STDF_RATIO_LINEAR
      );

  DiagSupportLib::GetTaskLimits("Adc_015", expect, loLim, hiLim, 0.0, 0.0, 0.0);
  testID += 1000;  
  if (isSim)
    HarmonicDistortion700MHz = expect;
  testPassed &= WDSPDcvUtil::DLog(
      /* testID    */ testID,
      /* utl_IPinML*/ digAiPins,
      /* FloatS1D  */ HarmonicDistortion700MHz,
      /* expected  */ expect,
      /* loLim     */ loLim,
      /* hiLim     */ hiLim,
      /* scaling   */ DCV::DLOG_SCALE_AUTO,
      /* units     */ DCV::DLOG_UNIT_DBC,
      /* comment   */ "Adc: Harmonic Distortion 700MHz",
      /* numDigits */ DCV::DlogDefaultPrecision,
      /*           */ DCV::STDF_RATIO_LINEAR
      );

  testID += 1000;
  // dlog the 5 highest spurs
  for(int i(0); i < 5; ++i)
  {
    std::stringstream comment, comment1, limitName, limitName1;
    comment << "Adc: Non-Harmonic Spurs Frequency " << i+1;
    limitName << "Adc_0" << (i*2)+20;
    comment1 << "Adc: Non-Harmonic Spurs Level " << i+1;
    limitName1 << "Adc_0" << (i*2)+21;

    utl_IPinMLIter pinItr = digAiPins.Begin();
    for (unsigned n = 0; !pinItr.End(); ++n, ++pinItr) {
      int slot = (*pinItr).GetBoardSlot();
      LTXC::Core::Resource rsrc(pinItr->GetTesterBusResourceItem());
      int chan = WDSPConfigSupport::getDspRelChannelId(rsrc.getFirstResourceItem().getInstrRelativeId()); //+ 1;

      // We want to dlog the Spur Frequency with no limits
      testPassed &= DCV::GenericDlog::DLog(
          testID+(chan*(i+1)), 
          slot,
          chan,
          nonHarmonicSpurFreq[n][i],
          TR_NO_FLOAT,
          TR_NO_FLOAT,
          TR_NO_FLOAT,
          DCV::DLOG_SCALE_MEGA,
          DCV::DLOG_UNIT_HZ,
          comment.str().c_str(),
          DCV::DlogDefaultPrecision,
          DCV::STDF_RATIO_LINEAR );

      DiagSupportLib::GetTaskLimits(limitName1.str().c_str(), expect, loLim, hiLim, 0.0, 0.0, 0.0);    
      if (isSim)
        nonHarmonicSpurMag[n][i] = expect;
      
      testPassed &= DCV::GenericDlog::DLog(
          testID+(chan*(i+1))+500,
          slot,
          chan,
          nonHarmonicSpurMag[n][i],
          expect,
          loLim,
          hiLim,
          DCV::DLOG_SCALE_AUTO,
          DCV::DLOG_UNIT_DB,
          comment1.str().c_str(),
          DCV::DlogDefaultPrecision,
          DCV::STDF_RATIO_LINEAR );
    }
    testID += 100;
  }  // for n

  DiagSupportLib::GetTaskLimits("Adc_050", expect, loLim, hiLim, 0.0, 0.0, 0.0);     
  testID += 1000;  
  if (isSim)
    noiseFloor100MHz = expect;
  testPassed &= WDSPDcvUtil::DLog(
      /* testID    */ testID,
      /* utl_IPinML*/ digAiPins,
      /* FloatS1D  */ noiseFloor100MHz,
      /* expected  */ expect,
      /* loLim     */ loLim,
      /* hiLim     */ hiLim,
      /* scaling   */ DCV::DLOG_SCALE_AUTO,
      /* units     */ DCV::DLOG_UNIT_DB,
      /* comment   */ "Adc: Broadband Noise Floor - 100MHz Sine In",
      /* numDigits */ DCV::DlogDefaultPrecision,
      /*           */ DCV::STDF_RATIO_LINEAR
      );

#if 0
  DiagSupportLib::GetTaskLimits("Adc_051", expect, loLim, hiLim, 0.0, 0.0, 0.0);     
  testID += 1000;  
  if (isSim)
    noiseFloorNoSignal = expect;
  testPassed &= WDSPDcvUtil::DLog(
      /* testID    */ testID,
      /* utl_IPinML*/ allDigAiPins,
      /* FloatS1D  */ noiseFloorNoSignal,
      /* expected  */ expect,
      /* loLim     */ loLim,
      /* hiLim     */ hiLim,
      /* scaling   */ DCV::DLOG_SCALE_AUTO,
      /* units     */ DCV::DLOG_UNIT_DB,
      /* comment   */ "Adc: Broadband Noise Floor - No Signal In",
      /* numDigits */ DCV::DlogDefaultPrecision,
      /*           */ DCV::STDF_RATIO_LINEAR
      );
#endif
  return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

void WDSP_AdcPerformanceTests::TaskCleanup(const utl_IPinML& iPins)
{
  //Initialize(iPins);
}

LTXC::DCVAPI::DiagStatus WDSP_AdcACPerformanceTests::Execute(const utl_IPinML& iPins)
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
  bool applyCal(true);
  bool useFreqFile(true);
  int testChan(1);
  int testRelId(0);
  bool enableChanCheckPrompt(true);
  auto dataPath = "";
  bool isSim = Core::TesterBusIf::isSimMode();

  // DSP settings
  double adcClk(2.5e9);
  int bin(10e3); // 10 kHz FFT bin
  unsigned decimation(1);

  // Source Settings
  int genSlot(194);
  std::vector<double> frequency { 1e6, 3e6, 10e6, 30e6, 100e6, 300e6, 1000e6, 2800e6, 3200e6 };
  double level(4.0); // 4 dBm

  DCV::GenericDlog::useRegistry(WDSP_vrf_Registry);
  DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  DiagSupportLib::GetCharParameter("Verbose", verbose);
  DiagSupportLib::GetCharParameter("PlotTimeDomain", plotTimeDomain);
  DiagSupportLib::GetCharParameter("PlotFreqDomain", plotFreqDomain);
  DiagSupportLib::GetCharParameter("xAxisMin", xAxisMin);
  DiagSupportLib::GetCharParameter("xAxisMax", xAxisMax);
  DiagSupportLib::GetCharParameter("DumpData", dumpData);
  DiagSupportLib::GetCharParameter("GeneratorSlot", genSlot);  
  DiagSupportLib::GetCharParameter("ApplyCal", applyCal);  
  DiagSupportLib::GetCharParameter("UseFrequencyFile", useFreqFile);  
  DiagSupportLib::GetCharParameter("Level(dBm)", level);  
  DiagSupportLib::GetTaskParameter("TestChan", testChan, 1);  
  DiagSupportLib::GetTaskParameter("TestRelId", testRelId, 0);  
  DiagSupportLib::GetCharParameter("EnableChanCheckPrompt", enableChanCheckPrompt);  
  DiagSupportLib::GetCharParameter("SaveDataPath", dataPath);
  DiagSupportLib::GetCharParameter("ConverterRate", adcClk);  
  DiagSupportLib::GetCharParameter("Bin", bin);  

  double sampleRate(adcClk/decimation);
  int samples(sampleRate/bin);

  if (verbose) {
    std::cout << "adcClk: " << adcClk << std::endl;
    std::cout << "bin: " << bin << std::endl;
    std::cout << "sampleRate: " << sampleRate << std::endl;
    std::cout << "samples: " << samples << std::endl;
  }

  std::stringstream chanUnderTest;
  chanUnderTest << testChan;
    if ((testRelId % 2) == 0) 
      chanUnderTest << "A";
    else
      chanUnderTest << "B";

  if (enableChanCheckPrompt) { // May want to disable when looping
    StringS userInput("");
    std::stringstream chanToConnect;
    chanToConnect << "\nPlease connect the SGMA Signal Generator to Chan " << chanUnderTest.str();
    std::cout << chanToConnect.str() << std::endl;
    
    IO.Print(IO.Stdout, "Press 'Enter' to continue, 'c' to cancel\n");
    IO.Scan(IO.Stdin, "%s", userInput);
    if(userInput == "c" || userInput == "C") {
      std::cout << "Task aborted by user\n";
      return DCVAPI::DIAGSTATUS_FAIL;
    }
  }

  if (useFreqFile) { // Load test Freq from file
    std::stringstream filePath;  
    filePath  << "/opt/ltx/testers/" << SYS.GetTesterName() << "/calfiles/WdspTestFrequencyFile";

    if(fileExists(filePath.str())){
      std::ifstream fin(filePath.str());
      // Opening may fail, always check
      if (!fin) { 
        std::cout << "Warning, could not open frequecny file. Creating a default file" << std::endl; 
      }

      std::vector<double> tempFreqArray;
      double tempFreq(0);
      while (fin >> tempFreq)
        tempFreqArray.push_back(tempFreq);

      // Overwrite default frequecny list
      frequency = tempFreqArray;
    }
    else { // create a file with the default frequecny list
      std::ofstream fout; 
      fout.open(filePath.str());
      for (std::vector<double>::iterator it = frequency.begin(); it!=frequency.end(); it++)
        fout << *it << std::endl;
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
   rssgs_SetRFState(handle, VI_TRUE); // Turn Output On
   rssgs_SetROSCSource(handle, RSSGS_SOURCE_EXT); // External Ref On   

  // Need to run entire test serially, and prompt the user to walk through
  // connecting the generator to each channel.
  for(utl_IPinMLIter pItr = iPins.Begin(); !pItr.End(); ++pItr) {   
    int slot = (*pItr).GetBoardSlot();
    int chan = (*pItr).GetBoardChannel();
    int pgid = (*pItr).GetPgid();
    UTL::PinML pinml = UTL_GetPinMLFromPgid(pgid);
    utl_IPinML iPin = UTL_GetInternalPinML(pinml);
    Core::ResourceItem const &rsrcItem(pItr->GetTesterBusResourceItem());
    int relId(rsrcItem.getInstrRelativeId());

    //std::cout << "relId: " << relId << "\ttestRelId: " << testRelId << std::endl;
    if ((relId != testRelId))
      continue;

    // Get Wdsp SN
    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
    std::string wdspSerialnum("");
    if (instr) {
      if (verbose) std::cout << "WDSP Info: " << (*instr) << std::endl;
      Core::InstrumentInfo const &digInfo(instr->getInstrInfo());
      Core::InstrumentId const &digId(digInfo.getId());
      wdspSerialnum = digId.serialNum();
    }
    else {
      std::cout << "Error: WDSP Not Found on slot " << genSlot 
        << ". The correct SN will not be appended to the filenames" << std::endl;
    }

    // Connect SMA for channel to test
    WDSPDcvUtil::ConnectSMA(iPin, true/*connect*/);

    for (auto freq: frequency)
    {
      double calFactor(0);
      if (applyCal)
        WDSPDcvUtil::ApplySourceCal(freq, genSerialNum, calFactor, verbose);
      // Program the Source
      rssgs_SetFrequencyAndLevel(handle, freq, level+calFactor);
      usleep(5000); //  5ms settling delay      

      // Perform the capture
      FloatS2D capAry;
      WDSPDcvUtil::DoCapture((*pItr), adcClk, decimation, samples, capAry, false /*enablePlot*/, false);
      IntS fundBin = BinNumberReal(FloatS(freq), FloatS(sampleRate), UnsignedS(samples)); 
      IntS lowerInBandBin(1);
      IntS upperInBandBin = (int)(samples/2.0) - 2;
      IntS numHarms(5); // THD
      bool inDB(true); // THD
      FloatS1D outHarmArray(numHarms); // THD
      FloatS percent(10.0); // SFDR

      FloatS THD, SNHR, SINAD, SFDR, AmplitudeVp, AmplitudedBm;
      FloatS1D dftHarm;
      FloatS1D data = capAry[0];

      //THD = measureTHDFloat(IntS(samples), fundBin, numHarms, data, inDB, startBin/*lowerInBandBin*/, upperInBandBin);      
      THD = measureTHDLocal(IntS(samples), fundBin, numHarms, data, outHarmArray, inDB, lowerInBandBin, upperInBandBin);
      SINAD = measureSINADFloat(IntS(samples), fundBin, data, lowerInBandBin, upperInBandBin);      
      SNHR = measureSNHRFloat(IntS(samples), fundBin, data, lowerInBandBin, upperInBandBin);
      SFDR = measureSFDRFloat(IntS(samples), fundBin, data, percent);
      dftHarm = MATH.DFTHarmonics(data, FloatS(freq), FloatS(sampleRate), IntS(5) /*numHarms*/);
      AmplitudeVp = dftHarm[0];
      // Convert Vpeak to dBm
      AmplitudedBm = 10 + 20*log10(AmplitudeVp);

#if 0  
      FloatS outTHD_dB,outSINAD_dB,outSNHR_dB,outSFDR_dB,fundAmp_dBm;
      AC(samples, data, sampleRate, freq, THD, outSINAD_dB, outSNHR_dB, outSFDR_dB, fundAmp_dBm);
      std::cout << "freq: " << freq << std::endl
        << "outTHD_dB: " << outTHD_dB << std::endl
        << "outSINAD_dB: " << outSINAD_dB << std::endl
        << "outSNHR_dB: " << outSNHR_dB << std::endl
        << "outSFDR_dB: " << outSFDR_dB << std::endl
        << "fundAmp_dBm: " << fundAmp_dBm << std::endl
        << std::endl;
#endif

      if (verbose)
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
      if (freq < 2e6)
        limitName << "Amplitude_1MHz";
      else if (freq < 6.5e6)
        limitName << "Amplitude_3MHz";
      else if (freq < 650e6)
        limitName << "Amplitude_10_300MHz";
      else if (freq < 1900e6)
        limitName << "Amplitude_1000MHz";
      else if (freq < 3000e6)
        limitName << "Amplitude_2800MHz";
      else 
        limitName << "Amplitude_3200MHz";

      DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expect, loLim, hiLim, 0.0, 0.0, 0.0);   
      std::stringstream comment;
      comment << "Adc: Amplitude " << freq/1e6 << "MHz";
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

      DiagSupportLib::GetTaskLimits("THD_1_3200MHz", expect, loLim, hiLim, 0.0, 0.0, 0.0);   
      comment.str("");
      comment << "Adc: THD " << freq/1e6 << "MHz";
      testID = 10e4 + (10e3) + (freq/1e6); 
      if (isSim)
        THD = expect;
      testPassed = DCV::GenericDlog::DLog(
          testID,
          slot, 
          chan,
          THD,
          expect,
          loLim,
          hiLim,
          DCV::DLOG_SCALE_AUTO,
          DCV::DLOG_UNIT_DBC,
          comment.str().c_str());

      DiagSupportLib::GetTaskLimits("SINAD_1_3200MHz", expect, loLim, hiLim, 0.0, 0.0, 0.0);   
      comment.str("");
      comment << "Adc: SINAD " << freq/1e6 << "MHz";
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

      if (freq < 2800e6)
        DiagSupportLib::GetTaskLimits("SNHR_1_1000MHz", expect, loLim, hiLim, 0.0, 0.0, 0.0);   
      else
        DiagSupportLib::GetTaskLimits("SNHR_2800_3200MHz", expect, loLim, hiLim, 0.0, 0.0, 0.0);   
      comment.str("");
      comment << "Adc: SNHR " << freq/1e6 << "MHz";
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
      if (freq < 65e6)
        limitName << "SFDR_1_30MHz";
      else if (freq < 200e6)
        limitName << "SFDR_100MHz";
      else if (freq < 650e6)
        limitName << "SFDR_300MHz";
      else if (freq < 1900e6)
        limitName << "SFDR_1000MHz";
      else 
        limitName << "SFDR_2800_3200MHz";

      DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expect, loLim, hiLim, 0.0, 0.0, 0.0);   
      comment.str("");
      comment << "Adc: SFDR " << freq/1e6 << "MHz";
      testID = 40e4 + (10e3) + (freq/1e6); 
      if (isSim)
        SFDR = expect;
      testPassed = DCV::GenericDlog::DLog(
          testID,
          slot, 
          chan,
          SFDR,
          expect,
          loLim,
          hiLim,
          DCV::DLOG_SCALE_AUTO,
          DCV::DLOG_UNIT_DBC,
          comment.str().c_str());

      // Dump and/or Plot Time-Domain and Frequency-Domain Data
      if (dumpData | plotTimeDomain | plotFreqDomain) {
        FloatS1D freqDomainData = MATH.PowerFFT(data);
        freqDomainData = 10*MATH.Log(10*freqDomainData); // convert to dBm

        if(dumpData) {
          std::stringstream dumpFile;
          dumpFile << dataPath << "/AdcAcVrf_TimeDomain_SN" << wdspSerialnum << "_Chan" << chanUnderTest.str() << "_" << freq << "_Data.csv";
          WDSPDcvUtil::DumpCaptureS1D(data, dumpFile.str().c_str());

          dumpFile.str("");
          dumpFile << dataPath << "/AdcAcVrf_FrequencyDomain_SN" << wdspSerialnum << "_Chan" << chanUnderTest.str() << "_" << freq << "_Data.csv";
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
          outFileName << dataPath<< "/AdcAcVrf_TimeDomain_SN" << wdspSerialnum << "_Chan" << chanUnderTest.str() << "_" << freq;
          StringS1D headers(2);
          headers[0] = "Sample";
          headers[1] = "Time Domain (V)";
          WDSPDcvUtil::WriteSVArray(timeDomainDataPlot, headers, outFileName.str(), "\t");

          int xAxisMaxTemp(xAxisMax);
          if (xAxisMaxTemp == 0)
            xAxisMaxTemp = arraySize;

          std::string cmd = WDSPDcvUtil::composePlotCmd(timeDomainDataPlot, outFileName.str(), 0 /*lines*/, headers);      

          std::ostringstream buff;
          buff << "Time Domain: Ch " << chanUnderTest.str() << " Freq: " << freq;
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
          outFileName << dataPath << "/AdcAcVrf_FreqDomain_SN" << wdspSerialnum << "_Chan" <<  chanUnderTest.str() << "_" << freq;
          StringS1D headers(2);
          headers[0] = "Frequency(Hz)";
          headers[1] = "Frequency Domain (dBc)";
          WDSPDcvUtil::WriteSVArray(freqDomainDataPlot, headers, outFileName.str(), "\t");

          int xAxisMaxTemp(xAxisMax);
          if ((xAxisMaxTemp == 0))
            xAxisMaxTemp = arraySize*bin;

          std::string cmd = WDSPDcvUtil::composePlotCmd(freqDomainDataPlot, outFileName.str(), 0 /*lines*/, headers);      

          std::ostringstream buff;
          buff << "Frequency Domain: Ch " << chanUnderTest.str() << " Freq: " << freq;
          WDSPDcvUtil::xyPlot(cmd.c_str(),
              outFileName.str().c_str(),
              "Freq(Hz)",          // x-axis label
              "dBc",                // y-axis label
              buff.str().c_str(),  // title
              false,            // logarithmic scale for X
              false,           // logarithmic scale for Y
              xAxisMin,        // X-axis min
              xAxisMaxTemp,    // X-axis max
              -160,            // Y1 min
              20);             // Y2 max
        }
      }

    } // freq loop

    rssgs_SetFrequencyAndLevel(handle, 1000000, -120); // Turn down source
    rssgs_SetRFState(handle, VI_FALSE); // Turn Output Off
    rssgs_close(handle); // Close Connections

    // Disconnect SMA for channel
    WDSPDcvUtil::ConnectSMA(iPin, false/*connect*/);
  } // Pin loop
   
  return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

void WDSP_AdcACPerformanceTests::TaskCleanup(const utl_IPinML& iPins)
{
}
