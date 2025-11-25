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
// Module: WDSP_InputPathPerformanceTests.h
//
// Purpose: Validate the performance of the filters and other components
// leading to the ADC input. See Section 7 "ADC Performance Tests" in the Verify
// design doc: 
// http://pdeng.ltx.com/projects/swordfish/phase3-design/DCV/WDSP_DCV_Verify_Description.docx
//
// History:
//          01/14/2020 Sukhjot Bassi  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "WDSP_InputPathPerformanceTests.h"
#include "support_lib/wdsp_dig/WDSPConfigSupport.h"
#include "instrument_generic/generic/Instrument.h"
#include "dev/PinGroupFilter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "../common/WDSP_DiagUtil.h"
#include "include/dev/UnisonDriver.h"
#include "XDB/Phoenix/derived/registers/WDSP_DIG.h"
#include "genericDlog.h"
#include "WDSP_Verify_TestID_Registry.h"
#include "UDSDiagSupport.h" 
#include "GNUplotSV.h"

using namespace LTXC;
using namespace Core;
using namespace DCV;
using namespace DCVAPI;
using namespace WDSP_DIG;
using namespace WDSP_DIG::SEG1::SAIL;

namespace {
  //std::vector<std::tuple<int,int>> slotList; // count is for debug.
#if 0
  void GetPinIdxsPerSlot(const utl_IPinML iPins, std::vector<std::tuple<int,int>> slotList)
  {
    for (utl_IPinMLIter pItr = iPins.Begin(); !pItr.End(); pItr++)
    {
      int slotNum = (*pItr).GetBoardSlot();
      int pin_index((*pItr).GetPinIndex());
      slotList.push_back(std::make_tuple(slotNum, pin_index));
    }
  }
#endif
  void GetChanSpread(const utl_IPinML iPins, FloatS1D inputDataS1D, FloatS1D &resultS1D, int &numOfSlots, utl_IPinML &onePerSlotiPins)
  {
    int prevSlot(999);
    numOfSlots = 0;
    PinML pinML;// = UTL_GetPinMLFromPgid(iPins.GetPgid());
    PinML allPinML = UTL_GetPinMLFromPgid(iPins.GetPgid());
    int slotOffset(0);
    for (utl_IPinMLIter pItr = iPins.Begin(); !pItr.End(); ++pItr)
    {
      FloatS1D tempChanData(4);      
      ++numOfSlots;
      for(int i(0); i < 4; ++i) // Max 4 chans per board
      {
        int pin_index((*pItr).GetPinIndex());
        int currentSlot = (*pItr).GetBoardSlot();
        
        if((currentSlot != prevSlot) && (prevSlot != 999))
        {

          //tempChanData[i] = UTL_VOID;
          prevSlot = currentSlot;
          continue;
        }

        tempChanData[i] = inputDataS1D[pin_index];
        if(i == 0)
        {
          pinML += allPinML[pin_index];
        }
        if(i != 3)
          ++pItr;
      }
      double max = MATH.Max(tempChanData);
      double min = MATH.Min(tempChanData);
      double spread = max - min;
      resultS1D[slotOffset] = spread;
      ++slotOffset;
    }
    //std::cout << "pinML: " << pinML << std::endl;
    onePerSlotiPins = UTL_GetInternalPinML(pinML);
  }
}

LTXC::DCVAPI::DiagStatus WDSP_InputPathPerformanceTests::Execute(const utl_IPinML& iPins)
{
  bool testPassed = true;
  int testID = 0;
  double expect = 0.0;
  double loLim  = 0.0;
  double hiLim  = 0.0;
  bool plotTimeDomain(false);
  bool plotFreqDomain(false);
  int verbose(0);
  bool isSim = Core::TesterBusIf::isSimMode();

  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register &reg(hwc.getRegister());
  utl_IPinML digAiPins;
  PinML digAPins;
  WDSPDcvUtil::getDigAPins(iPins, digAPins, digAiPins);
  int numPins(digAPins.GetNumPins());
  int numSlots(numPins/MAX_CHANNELS_PER_BOARD); // 4 pins per slot
  const Core::Resource gRsrc(digAiPins.GetFilteredTesterBusResource());    

  int samples(262144);
  double fourierFreq(100e6); // 100 MHz
  double unitTestPeriod = 1.0 / fourierFreq;

  DCV::GenericDlog::useRegistry(WDSP_vrf_Registry);
  DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  DiagSupportLib::GetCharParameter("Verbose", verbose);
  DiagSupportLib::GetCharParameter("PlotTimeDomain", plotTimeDomain);
  DiagSupportLib::GetCharParameter("PlotFreqDomain", plotFreqDomain);
  FloatS2D capAryNoisy;
  FloatS2D capAryClean;
  WDSPDcvUtil::SquareWaveCapture(digAiPins, capAryNoisy, capAryClean, plotTimeDomain);

  FloatS1D dutyCyclePct(numPins);
  FloatS1D Voh(numPins);
  FloatS1D Vol(numPins);
  FloatS1D VpeakPos(numPins);
  FloatS1D VpeakNeg(numPins);
  FloatS1D riseTime(numPins);
  FloatS1D fallTime(numPins);
  FloatS2D freqResponse(numPins,25);
  FloatS1D freqResponse_500MHz(numPins);
  FloatS1D freqResponse_900MHz(numPins);
  FloatS1D freqResponse_1500MHz(numPins);
  FloatS1D freqResponse_1900MHz(numPins);
  FloatS1D freqResponse_2500MHz(numPins);
  FloatS1D freqResponse_3100MHz(numPins);
  FloatS1D freqResponse_4100MHz(numPins);

  FloatS1D riseTimeChanSpread(numSlots);
  FloatS1D fallTimeChanSpread(numSlots);

  // Read the raw data from DIG_MEMDAT for each channel
  // Used for the Overshoot calculations
  IntS2D memdatData(numPins, samples);
  int memSize(samples/2); // 2 16-bit real samples per memory location
  int pinIdx(0);
  for (Core::RsrcItemIter rsrcItr(gRsrc); !rsrcItr.atEnd(); ++rsrcItr, ++pinIdx) {
    reg.setResource(*rsrcItr);
    Cosmos::ArrayOfInt rawData;     
    rawData.resize(memSize);
    // Read raw data
    reg.write(SEG1::SAIL::DIG_MEMDAT_P, 0); 
    reg.dmaRead(SEG1::SAIL::DIG_MEMDAT, rawData);
    for (int idx = 0 ; idx < samples ; ++idx ) {
      if((idx & 1) == 0) {
        memdatData[pinIdx][idx] = static_cast<short>((rawData[idx/2] & 0x0000FFFF) >> 0);
      }
      else {
        memdatData[pinIdx][idx] = static_cast<short>((rawData[idx/2] & 0xFFFF0000) >> 16);
      }
    }
  }

  for(utl_IPinMLIter pItr = digAiPins.Begin(); !pItr.End(); pItr++) {   
    int pin_index((*pItr).GetPinIndex());

    // Calculate the Duty Cycle of the SquareWave (Test 7.3)
    int posIndex = WDSPDcvUtil::FindPosZeroCrossing(capAryClean[pin_index]);
    dutyCyclePct[pin_index] = 100 * (1-(posIndex/double(samples)));
    //std::cout << "posIndex: " << posIndex << std::endl;

    // Calculate Voh and Vol of the SquareWave (Test 7.4)
    unsigned binCount(2048);
    unsigned len(samples);
    WDSPDcvUtil::GetVohVolLevels(capAryClean[pin_index], binCount, len, Voh[pin_index], Vol[pin_index]);

#if 0
    // Overshoot Pos and Overshoot Neg tests removed as per SPR180317
    // Keep for debug purposes
    // Calculate Overshoot Positive and Negative (Test 7.5)
    VpeakPos[pin_index] = MATH.Max(capAryClean[pin_index]);
    VpeakNeg[pin_index] = MATH.Min(capAryClean[pin_index]);
    FloatS1D overshootPosPct(numPins);
    FloatS1D overshootNegPct(numPins);
    overshootPosPct[pin_index] = 100 * ((VpeakPos[pin_index] / Voh[pin_index]) - 1);
    overshootNegPct[pin_index] = 100 * ((VpeakNeg[pin_index] / Vol[pin_index]) - 1);
#endif
    // Calculate Vpeak Positive and Negative (Test 7.5)
    // We want to look at the raw adc lsbs for this test
    VpeakPos[pin_index] = MATH.Max(memdatData[pin_index]);
    VpeakNeg[pin_index] = MATH.Min(memdatData[pin_index]);

    // Calculate the Rise and Fall Times of the SquareWave (Test 7.6)
    int rise20(0);
    int rise80(0);
    WDSPDcvUtil::Get20and80PerRiseTimeIdxs(capAryClean[pin_index], Voh[pin_index], Vol[pin_index], rise80, rise20);
    riseTime[pin_index] = (rise80 - rise20) * unitTestPeriod / samples;    
    if (verbose > 0)
    {
      std::cout << "rise80Idx: " << rise80 
        << " capAryClean[pin_index][rise80]: " << capAryClean[pin_index][rise80]
        << std::endl;
      std::cout << "rise20Idx: " << rise20 
        << " capAryClean[pin_index][rise20]: " << capAryClean[pin_index][rise20]
        << std::endl;
      std::cout << "riseTime[pin_index]: " << riseTime[pin_index] << std::endl;
    }
    
    int fall20(0);
    int fall80(0);
    WDSPDcvUtil::Get20and80PerFallTimeIdxs(capAryClean[pin_index], Voh[pin_index], Vol[pin_index], fall80, fall20);
    fallTime[pin_index] = ((fall20 + samples) - fall80) * unitTestPeriod / samples;     

    // Calculate the Frequency Response of the SquareWave (Test 7.7)
    FloatS1D capArySpectrum = MATH.MagFFT (capAryNoisy[pin_index]);
    double fundamentaldB =  20 * MATH.Log(capArySpectrum[1] + 1e-27);
    //std::cout << "fundamentaldB: " << fundamentaldB << std::endl;
    for (int j(0); j < 25; ++j)
    {
      //std::cout << "capArySpectrum[" << j <<"]: " << capArySpectrum[j] << std::endl;
      // Multiply by index to remove sin(x)/x reduction in amplitude for each
      // harmonic of a squarewave
      freqResponse[pin_index][j] = capArySpectrum[j*2 + 1] * (j*2 +1);

      // Convert to dB
      freqResponse[pin_index][j] = 20 * MATH.Log(freqResponse[pin_index][j] + 1e-27);
      freqResponse[pin_index][j] -= fundamentaldB;
    }

    freqResponse_500MHz[pin_index] = freqResponse[pin_index][2];
    freqResponse_900MHz[pin_index] = freqResponse[pin_index][4];
    freqResponse_1500MHz[pin_index]= freqResponse[pin_index][7];
    freqResponse_1900MHz[pin_index]= freqResponse[pin_index][9];
    freqResponse_2500MHz[pin_index]= freqResponse[pin_index][12];
    freqResponse_3100MHz[pin_index]= freqResponse[pin_index][15];
    freqResponse_4100MHz[pin_index]= freqResponse[pin_index][20];
    
    if (verbose > 0)
    {
      std::cout << "capAryClean[pin_index][rise80]: " << capAryClean[pin_index][rise80] << std::endl;
      std::cout << "capAryClean[pin_index][rise20]: " << capAryClean[pin_index][rise20] << std::endl;
      std::cout << "capAryClean[pin_index][fall80]: " << capAryClean[pin_index][fall80] << std::endl;
      std::cout << "capAryClean[pin_index][fall20]: " << capAryClean[pin_index][fall20] << std::endl;
      
      std::cout << "riseTime[pin_index]: " << riseTime[pin_index] << std::endl;
      std::cout << "fallTime[pin_index]: " << fallTime[pin_index] << std::endl;

      std::cout << "freqResponse[pin_index][0]: " << freqResponse[pin_index][0] << std::endl;
      std::cout << "freqResponse[pin_index][2]: " << freqResponse[pin_index][2] << std::endl;
      std::cout << "freqResponse[pin_index][4]: " << freqResponse[pin_index][4] << std::endl;
      std::cout << "freqResponse[pin_index][7]: " << freqResponse[pin_index][7] << std::endl;
      std::cout << "freqResponse[pin_index][9]: " << freqResponse[pin_index][9] << std::endl;
      std::cout << "freqResponse[pin_index][12]: " << freqResponse[pin_index][12] << std::endl;
      std::cout << "freqResponse[pin_index][15]: " << freqResponse[pin_index][15] << std::endl;
      std::cout << "freqResponse[pin_index][20]: " << freqResponse[pin_index][20] << std::endl;
    }
    
    if(plotFreqDomain) {
      // plot frequency domain
      std::stringstream title;
      title << "Frequency Domain: Ch" << pin_index + 1;
      StringS plotTitle = title.str().c_str();
      GNUPlotSV freqPlotSV( "freq_domain_plot_name" );
      freqPlotSV.SetTitle( plotTitle);
      freqPlotSV.SetBinaryDataFileMode(false);
      freqPlotSV.SetPersist(true);
      freqPlotSV.PlotYSeries( 0, capArySpectrum.Slice(0, 40) );
      freqPlotSV.Close();
    }
  }

  // Get the Chan spreads
  int numOfSlots(0);
  utl_IPinML onePerSlotiPins;
  GetChanSpread(digAiPins, riseTime, riseTimeChanSpread, numOfSlots, onePerSlotiPins);
  GetChanSpread(digAiPins, fallTime, fallTimeChanSpread, numOfSlots, onePerSlotiPins);

  DiagSupportLib::GetTaskLimits("Input_001", expect, loLim, hiLim, 0.0, 0.0, 0.0);  
  if (isSim)
    dutyCyclePct = expect;
  testPassed &= WDSPDcvUtil::DLog(
        /* testID    */ testID,
        /* utl_IPinML*/ digAiPins,
        /* FloatS1D  */ dutyCyclePct,
        /* expected  */ expect,
        /* loLim     */ loLim,
        /* hiLim     */ hiLim,
        /* scaling   */ DCV::DLOG_SCALE_AUTO,
        /* units     */ DCV::DLOG_UNIT_PERCENT,
        /* comment   */ "Input Path: Duty Cycle",
        /* numDigits */ DCV::DlogDefaultPrecision,
        /*           */ DCV::STDF_RATIO_LINEAR
        );
    
  DiagSupportLib::GetTaskLimits("Input_010", expect, loLim, hiLim, 0.0, 0.0, 0.0);  
  testID += 1000;
  if (isSim)
    Voh = expect;
  testPassed &= WDSPDcvUtil::DLog(
      /* testID    */ testID,
      /* utl_IPinML*/ digAiPins,
      /* FloatS1D  */ Voh,
      /* expected  */ expect,
      /* loLim     */ loLim,
      /* hiLim     */ hiLim,
      /* scaling   */ DCV::DLOG_SCALE_AUTO,
      /* units     */ DCV::DLOG_UNIT_VOLT,
      /* comment   */ "Input Path: Voh",
      /* numDigits */ DCV::DlogDefaultPrecision,
      /*           */ DCV::STDF_RATIO_LINEAR
      );
  
  DiagSupportLib::GetTaskLimits("Input_012", expect, loLim, hiLim, 0.0, 0.0, 0.0);  
  testID += 1000;  
  if (isSim)
    Vol = expect;
  testPassed &= WDSPDcvUtil::DLog(
      /* testID    */ testID,
      /* utl_IPinML*/ digAiPins,
      /* FloatS1D  */ Vol,
      /* expected  */ expect,
      /* loLim     */ loLim,
      /* hiLim     */ hiLim,
      /* scaling   */ DCV::DLOG_SCALE_AUTO,
      /* units     */ DCV::DLOG_UNIT_VOLT,
      /* comment   */ "Input Path: Vol",
      /* numDigits */ DCV::DlogDefaultPrecision,
      /*           */ DCV::STDF_RATIO_LINEAR
      );
  
  int loLimInt(0);
  int hiLimInt(0);
  int expectInt(0);
  DiagSupportLib::GetTaskLimits("Input_020", expectInt, loLimInt, hiLimInt, 0.0, 0.0, 0.0);  
  testID += 1000;  
  if (isSim)
    VpeakPos = expectInt;
  testPassed &= WDSPDcvUtil::DLog(
      /* testID    */ testID,
      /* utl_IPinML*/ digAiPins,
      /* FloatS1D  */ VpeakPos,
      /* expected  */ expectInt,
      /* loLim     */ loLimInt,
      /* hiLim     */ hiLimInt,
      /* scaling   */ DCV::DLOG_SCALE_AUTO,
      /* units     */ DCV::DLOG_UNIT_INT,
      /* comment   */ "Input Path: Vpeak Positive (LSBs)",
      /* numDigits */ DCV::DlogDefaultPrecision,
      /*           */ DCV::STDF_RATIO_LINEAR
      );

  DiagSupportLib::GetTaskLimits("Input_021", expectInt, loLimInt, hiLimInt, 0.0, 0.0, 0.0);
  testID += 1000;  
  if (isSim)
    VpeakNeg = expectInt;
  testPassed &= WDSPDcvUtil::DLog(
      /* testID    */ testID,
      /* utl_IPinML*/ digAiPins,
      /* FloatS1D  */ VpeakNeg,
      /* expected  */ expectInt,
      /* loLim     */ loLimInt,
      /* hiLim     */ hiLimInt,
      /* scaling   */ DCV::DLOG_SCALE_AUTO,
      /* units     */ DCV::DLOG_UNIT_INT,
      /* comment   */ "Input Path: Vpeak Negative (LSBs)",
      /* numDigits */ DCV::DlogDefaultPrecision,
      /*           */ DCV::STDF_RATIO_LINEAR
      );
  
  DiagSupportLib::GetTaskLimits("Input_040", expect, loLim, hiLim, 0.0, 0.0, 0.0);
  testID += 3000;  
  if (isSim)
    riseTime = expect;
  testPassed &= WDSPDcvUtil::DLog(
      /* testID    */ testID,
      /* utl_IPinML*/ digAiPins,
      /* FloatS1D  */ riseTime,
      /* expected  */ expect,
      /* loLim     */ loLim,
      /* hiLim     */ hiLim,
      /* scaling   */ DCV::DLOG_SCALE_AUTO,
      /* units     */ DCV::DLOG_UNIT_SEC,
      /* comment   */ "Input Path: Rise Time",
      /* numDigits */ DCV::DlogDefaultPrecision,
      /*           */ DCV::STDF_RATIO_LINEAR
      );

  DiagSupportLib::GetTaskLimits("Input_041", expect, loLim, hiLim, 0.0, 0.0, 0.0);
  testID += 1000;  
  if (isSim)
    riseTimeChanSpread = expect;
  testPassed &= WDSPDcvUtil::DLog(
      /* testID    */ testID,
      /* utl_IPinML*/ onePerSlotiPins,
      /* FloatS1D  */ riseTimeChanSpread,
      /* expected  */ expect,
      /* loLim     */ TR_NO_FLOAT,
      /* hiLim     */ hiLim,
      /* scaling   */ DCV::DLOG_SCALE_AUTO,
      /* units     */ DCV::DLOG_UNIT_SEC,
      /* comment   */ "Input Path: Rise Time Chan Spread",
      /* numDigits */ DCV::DlogDefaultPrecision,
      /*           */ DCV::STDF_RATIO_LINEAR
      );
  
  DiagSupportLib::GetTaskLimits("Input_042", expect, loLim, hiLim, 0.0, 0.0, 0.0);
  testID += 1000;  
  if (isSim)
    fallTime = expect;
  testPassed &= WDSPDcvUtil::DLog(
      /* testID    */ testID,
      /* utl_IPinML*/ digAiPins,
      /* FloatS1D  */ fallTime,
      /* expected  */ expect,
      /* loLim     */ loLim,
      /* hiLim     */ hiLim,
      /* scaling   */ DCV::DLOG_SCALE_AUTO,
      /* units     */ DCV::DLOG_UNIT_SEC,
      /* comment   */ "Input Path: Fall Time",
      /* numDigits */ DCV::DlogDefaultPrecision,
      /*           */ DCV::STDF_RATIO_LINEAR
      );

  DiagSupportLib::GetTaskLimits("Input_043", expect, loLim, hiLim, 0.0, 0.0, 0.0);
  testID += 1000;  
  if (isSim)
    fallTimeChanSpread = expect;
  testPassed &= WDSPDcvUtil::DLog(
      /* testID    */ testID,
      /* utl_IPinML*/ onePerSlotiPins,
      /* FloatS1D  */ fallTimeChanSpread,
      /* expected  */ expect,
      /* loLim     */ TR_NO_FLOAT,
      /* hiLim     */ hiLim,
      /* scaling   */ DCV::DLOG_SCALE_AUTO,
      /* units     */ DCV::DLOG_UNIT_SEC,
      /* comment   */ "Input Path: Fall Time Chan Spread",
      /* numDigits */ DCV::DlogDefaultPrecision,
      /*           */ DCV::STDF_RATIO_LINEAR
      );

  double expected1801(0);
  double loLimit1801(0);
  double hiLimit1801(0);
  double expected1817(0);
  double loLimit1817(0);
  double hiLimit1817(0);

  DiagSupportLib::GetTaskLimits("Input_050_1801", expected1801, loLimit1801, hiLimit1801, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("Input_050_1817", expected1817, loLimit1817, hiLimit1817, 0.0, 0.0, 0.0);
  testID += 1000;  
  if (isSim)
    freqResponse_500MHz = expect;
  testPassed &= WDSPDcvUtil::DLog(
      /* testID    */ testID,
      /* utl_IPinML*/ digAiPins,
      /* FloatS1D  */ freqResponse_500MHz,
      /* expected  */ expected1801,
      /* loLim     */ loLimit1801,
      /* hiLim     */ hiLimit1801,
      /* expected  */ expected1817,
      /* loLim     */ loLimit1817,
      /* hiLim     */ hiLimit1817,
      /* scaling   */ DCV::DLOG_SCALE_AUTO,
      /* units     */ DCV::DLOG_UNIT_DBC,
      /* comment   */ "Input Path: Frequency Response 500MHz",
      /* numDigits */ DCV::DlogDefaultPrecision,
      /*           */ DCV::STDF_RATIO_LINEAR
      );
  
  DiagSupportLib::GetTaskLimits("Input_052_1801", expected1801, loLimit1801, hiLimit1801, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("Input_052_1817", expected1817, loLimit1817, hiLimit1817, 0.0, 0.0, 0.0);
  testID += 1000;  
  if (isSim)
    freqResponse_900MHz = expect;
  testPassed &= WDSPDcvUtil::DLog(
      /* testID    */ testID,
      /* utl_IPinML*/ digAiPins,
      /* FloatS1D  */ freqResponse_900MHz,
      /* expected  */ expected1801,
      /* loLim     */ loLimit1801,
      /* hiLim     */ hiLimit1801,
      /* expected  */ expected1817,
      /* loLim     */ loLimit1817,
      /* hiLim     */ hiLimit1817,
      /* scaling   */ DCV::DLOG_SCALE_AUTO,
      /* units     */ DCV::DLOG_UNIT_DBC,
      /* comment   */ "Input Path: Frequency Response 900MHz",
      /* numDigits */ DCV::DlogDefaultPrecision,
      /*           */ DCV::STDF_RATIO_LINEAR
      );

  DiagSupportLib::GetTaskLimits("Input_054_1801", expected1801, loLimit1801, hiLimit1801, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("Input_054_1817", expected1817, loLimit1817, hiLimit1817, 0.0, 0.0, 0.0);  
  testID += 1000;  
  if (isSim)
    freqResponse_1500MHz = expect;
  testPassed &= WDSPDcvUtil::DLog(
      /* testID    */ testID,
      /* utl_IPinML*/ digAiPins,
      /* FloatS1D  */ freqResponse_1500MHz,
      /* expected  */ expected1801,
      /* loLim     */ loLimit1801,
      /* hiLim     */ hiLimit1801,
      /* expected  */ expected1817,
      /* loLim     */ loLimit1817,
      /* hiLim     */ hiLimit1817, 
      /* scaling   */ DCV::DLOG_SCALE_AUTO,
      /* units     */ DCV::DLOG_UNIT_DBC,
      /* comment   */ "Input Path: Frequency Response 1500MHz",
      /* numDigits */ DCV::DlogDefaultPrecision,
      /*           */ DCV::STDF_RATIO_LINEAR
      );

  DiagSupportLib::GetTaskLimits("Input_056_1801", expected1801, loLimit1801, hiLimit1801, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("Input_056_1817", expected1817, loLimit1817, hiLimit1817, 0.0, 0.0, 0.0);  
  testID += 1000;  
  if (isSim)
    freqResponse_1900MHz = expect;
  testPassed &= WDSPDcvUtil::DLog(
      /* testID    */ testID,
      /* utl_IPinML*/ digAiPins,
      /* FloatS1D  */ freqResponse_1900MHz,
      /* expected  */ expected1801,
      /* loLim     */ loLimit1801,
      /* hiLim     */ hiLimit1801,
      /* expected  */ expected1817,
      /* loLim     */ loLimit1817,
      /* hiLim     */ hiLimit1817,
      /* scaling   */ DCV::DLOG_SCALE_AUTO,
      /* units     */ DCV::DLOG_UNIT_DBC,
      /* comment   */ "Input Path: Frequency Response 1900MHz",
      /* numDigits */ DCV::DlogDefaultPrecision,
      /*           */ DCV::STDF_RATIO_LINEAR
      );

  DiagSupportLib::GetTaskLimits("Input_058_1801", expected1801, loLimit1801, hiLimit1801, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("Input_058_1817", expected1817, loLimit1817, hiLimit1817, 0.0, 0.0, 0.0);
  testID += 1000;  
  if (isSim)
    freqResponse_2500MHz = expect;
  testPassed &= WDSPDcvUtil::DLog(
      /* testID    */ testID,
      /* utl_IPinML*/ digAiPins,
      /* FloatS1D  */ freqResponse_2500MHz,
      /* expected  */ expected1801,
      /* loLim     */ loLimit1801,
      /* hiLim     */ hiLimit1801,
      /* expected  */ expected1817,
      /* loLim     */ loLimit1817,
      /* hiLim     */ hiLimit1817,
      /* scaling   */ DCV::DLOG_SCALE_AUTO,
      /* units     */ DCV::DLOG_UNIT_DBC,
      /* comment   */ "Input Path: Frequency Response 2500MHz",
      /* numDigits */ DCV::DlogDefaultPrecision,
      /*           */ DCV::STDF_RATIO_LINEAR
      );

  DiagSupportLib::GetTaskLimits("Input_060_1801", expected1801, loLimit1801, hiLimit1801, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("Input_060_1817", expected1817, loLimit1817, hiLimit1817, 0.0, 0.0, 0.0);
  testID += 1000;  
  if (isSim)
    freqResponse_3100MHz = expect;
  testPassed &= WDSPDcvUtil::DLog(
      /* testID    */ testID,
      /* utl_IPinML*/ digAiPins,
      /* FloatS1D  */ freqResponse_3100MHz,
      /* expected  */ expected1801,
      /* loLim     */ loLimit1801,
      /* hiLim     */ hiLimit1801,
      /* expected  */ expected1817,
      /* loLim     */ loLimit1817,
      /* hiLim     */ hiLimit1817,
      /* scaling   */ DCV::DLOG_SCALE_AUTO,
      /* units     */ DCV::DLOG_UNIT_DBC,
      /* comment   */ "Input Path: Frequency Response 3100MHz",
      /* numDigits */ DCV::DlogDefaultPrecision,
      /*           */ DCV::STDF_RATIO_LINEAR
      );

  DiagSupportLib::GetTaskLimits("Input_062_1801", expected1801, loLimit1801, hiLimit1801, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("Input_062_1817", expected1817, loLimit1817, hiLimit1817, 0.0, 0.0, 0.0);
  testID += 1000;  
  if (isSim)
    freqResponse_4100MHz = expect;
  testPassed &= WDSPDcvUtil::DLog(
      /* testID    */ testID,
      /* utl_IPinML*/ digAiPins,
      /* FloatS1D  */ freqResponse_4100MHz,
      /* expected  */ expected1801,
      /* loLim     */ loLimit1801,
      /* hiLim     */ hiLimit1801,
      /* expected  */ expected1817,
      /* loLim     */ loLimit1817,
      /* hiLim     */ hiLimit1817,
      /* scaling   */ DCV::DLOG_SCALE_AUTO,
      /* units     */ DCV::DLOG_UNIT_DBC,
      /* comment   */ "Input Path: Frequency Response 4100MHz",
      /* numDigits */ DCV::DlogDefaultPrecision,
      /*           */ DCV::STDF_RATIO_LINEAR
      );

  return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

void WDSP_InputPathPerformanceTests::TaskCleanup(const utl_IPinML& iPins)
{
  using namespace WDSP_DIG::SPIBUS::KAYAK;
  bool testPassed = true;
  char    message[128];
  bool isSim = Core::TesterBusIf::isSimMode();
  PinGroupFilter oneRsrcPerSlot(iPins, 0); // 1 per board
  utl_IPinML iPinsPerSlot(oneRsrcPerSlot.PinMLGroup());
  utl_IPinML digAiPins;
  PinML digAPins;
  WDSPDcvUtil::getDigAPins(iPins, digAPins, digAiPins);
  sprintf(message, "Memory init bit failed: Make sure Memory Init Check passes ");

  const Core::Resource gRsrc(iPinsPerSlot.GetFilteredTesterBusResource());

  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register &reg(hwc.getRegister());

  UTL_DRIVER_MANAGER *dspMgr = UTL_DRIVER_MANAGER::GetDriverManager();
  UTL_PROPERTY_MANAGER *dspPM = dspMgr->GetDriver(UTL_DRIVER_NAME_WDSP_DIG)->GetPropertyManager();    
  UTL::PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

  for(Core::SlotRsrcIter slotItr(gRsrc);!slotItr.atEnd();++slotItr)
  {
      Core::Instrument &instr(slotItr.getInstrument());
      Core::RegisterBus &regBus(instr.getRegisterBusByName("Kayak"));
      reg.setRegisterBus( regBus  );

      reg.write(CLK_DIG_CTRL_Kayak, CLK_DIG_CTRL_Kayak_DRIVE_EN_WE | CLK_DIG_CTRL_Kayak_DRIVE_EN);
  }

  for(Core::SlotRsrcIter slotItr(gRsrc);!slotItr.atEnd();++slotItr)
  {
      int slot = slotItr.getSlotId();

      for (Core::SegmentRsrcIter segItr(*slotItr); !segItr.atEnd(); ++segItr)
      {
          int memInitRead = 0;
          int chan = (*segItr).getFirstResourceItem().getInstrRelativeId();
          reg.setResource(*segItr);

          memInitRead = (isSim ? 1 : ((reg.read(SAIL_STATUS) & SAIL_STATUS_DIG_DDR_INIT_DONE) >> SAIL_STATUS_DIG_DDR_INIT_DONE_OFFSET));

          if (memInitRead == 0) {
              testPassed &= GenericDlog::DLog(10000, slot, WDSPConfigSupport::getDspRelChannelId(chan), memInitRead, 1, 1, 1, DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_INT, message );
          }
      }
  }

  if (testPassed)
  {
      // call property UTL_WDSP_DIG_PR_INITIALIZE per slot
      PinGroupFilter oneRsrcPerSlot(iPins, 0); // 1 per board
      utl_IPinML iPinsPerSlot(oneRsrcPerSlot.PinMLGroup());
      for (utl_IPinMLIter pItr = iPinsPerSlot.Begin(); !pItr.End(); ++pItr)
      {
          PinML digPinML = UTL_GetPinMLFromPgid((*pItr).GetPgid());
          dspPM->WriteProperty(UTL_DSP_PR_INITIALIZE, digPinML, 1);
      }
  }
}

