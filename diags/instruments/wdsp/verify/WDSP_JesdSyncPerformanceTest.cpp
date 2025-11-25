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
// Module: WDSP_JesdSyncPerformanceTests.h
//
// Purpose: Measure the time it takes to change converter rate 
// and decimation since this is important to test time.  
// This test will sequence through a number of converter rates 
// and decimations that checks each decimation at min and max 
// converter rates.It also checks within group decimation changes.
//
// History:
//          05/30/2020 Sukhjot Bassi  Rev. 1.0  Created
//          03/24/2021 Eric Lau       Rev. 1.1  Updated for multiple board support
//                                              Datalogged value is delta vs expected
//
//////////////////////////////////////////////////////////////////////////

#include "WDSP_JesdSyncPerformanceTest.h"
#include "support_lib/wdsp_dig/WDSPConfigSupport.h"
#include "support_lib/wdsp_dig/WDSPSupport.h"
#include "support_lib/wdsp_dig/WDSPADCSupport.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "../common/WDSP_DiagUtil.h"
#include "include/dev/UnisonDriver.h"
#include "WDSP_Verify_TestID_Registry.h"
#include "cosmlib/time/CpuTickTime.h" 
#include "cosmlib/numeric/EngValue.h"
#include "UDSDiagSupport.h" 

using namespace LTXC;
using namespace Core;
using namespace DCV;
using namespace DCVAPI;
using namespace WDSP_DIG;

LTXC::DCVAPI::DiagStatus WDSP_JesdSync::Execute(const utl_IPinML& iPins)
{
  bool testPassed = true;
  double expect = 0.0;
  double loLim  = 0.0;
  double hiLim  = 0.0;
  const double minAdcClk(1.8e9);
  const double maxAdcClk(2.7e9);
  int measToAvg(10);
  double changeGroupDeltaTimeInc(0.65e-3);
  double withinGroupDeltaTimeInc(0.03e-3);
  bool isSim = Core::TesterBusIf::isSimMode();
  WDSPSupport &suppRef(WDSPSupport::reference());
  const WDSPADCSupport &adcRef(WDSPADCSupport::reference());  
  int verbose(0);

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());  
  Core::Resource gRsrc(iPins.GetFilteredTesterBusResource());
  Core::HWContext::ResourcePusher push(hwc, gRsrc);

  int numSlots(0);
  for (Core::SlotRsrcIter slotItr(gRsrc); !slotItr.atEnd(); ++slotItr) {
    ++numSlots;
  }
  int boardMultiplier = numSlots - 1;

  DCV::GenericDlog::useRegistry(WDSP_vrf_Registry);
  DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  DiagSupportLib::GetCharParameter("MeasToAvg", measToAvg);
  DiagSupportLib::GetCharParameter("ChangeGroupDeltaTimeInc", changeGroupDeltaTimeInc);
  DiagSupportLib::GetCharParameter("WithinGroupDeltaTimeInc", withinGroupDeltaTimeInc);
  DiagSupportLib::GetCharParameter("Verbose", verbose);

  // Set to known condition
  adcRef.Init(hwc); 
  Clk_Subsystem_Info csiPrev;        
  GetClkSubsystemInfo(wdsp_real, 1.9e9, 1,  csiPrev);

  struct AdcSettingsStruct
  {
    unsigned decimation;
    double adcClk;
    bool changeGroup;
  };

  const std::vector<AdcSettingsStruct> adcSettingsStruct = {
    // Decimation AdcClk
    { 1,  minAdcClk, true },
    { 1,      2.5e9, true },
    { 2,      2.5e9, true },
    { 2,  minAdcClk, true },
    { 4,  minAdcClk, false}, // Change decimation within group
    { 8,  minAdcClk, false}, // Change decimation within group
    {16,  minAdcClk, false}, // Change decimation within group
    { 2,  minAdcClk, false}, // Change decimation within group
    { 3,  minAdcClk, true },
    { 6,  minAdcClk, false}, // Change decimation within group
    {12,  minAdcClk, false}, // Change decimation within group
    { 3,  minAdcClk, false}, // Change decimation within group
    { 3,  maxAdcClk, true },
    { 4,  maxAdcClk, true },
    { 4,  minAdcClk, true },
    { 6,  minAdcClk, true },
    { 6,  maxAdcClk, true },
    { 8,  maxAdcClk, true },
    { 8,  minAdcClk, true },
    {10,  minAdcClk, true },
    {10,  maxAdcClk, true },
    {12,  maxAdcClk, true },
    {12,  minAdcClk, true },
    {16,  minAdcClk, true },
    {16,  maxAdcClk, true },
  };


  for (Core::SegmentRsrcIter segItr(gRsrc); !segItr.atEnd(); ++segItr) {
    FloatS2D execTimes(adcSettingsStruct.size(), measToAvg); 

    int slot = segItr.getSlotId();
    int chan = WDSPConfigSupport::getDspRelChannelId((*segItr).getFirstResourceItem().getInstrRelativeId());

    for (int avg(0); avg < measToAvg; ++avg) {
      int testNum(0); // Test order, used to fetch limits    
      for (auto test : adcSettingsStruct)
      {
        Clk_Subsystem_Info csi;        
        wdspGetClkSubsystemInfoStatus status = GetClkSubsystemInfo(wdsp_real, test.adcClk, test.decimation,  csi);
        if (status != Success){ // Should never hit this
          std::cout << "Invalid Converter Rate/Decimation Selected\n";
          continue; 
        }

        Cosmos::CpuTickTime startTime;  // mark the current time                
        suppRef.ProgramClockSubsystem(hwc, csi, csiPrev);
        Cosmos::CpuTickTime stopTime;
        //double executionTime(stopTime.time(startTime)); // in Sec
        execTimes[testNum][avg] = stopTime.time(startTime); // in Sec
        csiPrev = csi;
        ++testNum;
      } // for auto
    } // for avg

    int idx(0);
    for (auto test : adcSettingsStruct)
    {
      FloatS avgVal = MATH.Average(execTimes[idx]);
      FloatS minVal = MATH.Min(execTimes[idx]);
      FloatS maxVal = MATH.Max(execTimes[idx]);
      FloatS sigmaVal = MATH.Sigma(execTimes[idx]);
      
      std::stringstream limitName;
      limitName << "Decimate_" << test.decimation << "_AdcClk_" << test.adcClk << "_" << idx;
      DiagSupportLib::GetTaskLimits(limitName.str().c_str(), expect, loLim, hiLim, 0.0, 0.0, 0.0);

      hiLim = (hiLim - expect);
      loLim = (loLim - expect);
      // Additional boards require additional time to sync.
      // +0.65ms for each addional board for changing decimation group
      // +0.03ms for each addional board for within decimation group
      double newExpect =  (test.changeGroup) ? (expect + (boardMultiplier*changeGroupDeltaTimeInc)) : (expect + (boardMultiplier*withinGroupDeltaTimeInc));
      double measDiff = (double)avgVal - newExpect;
      double dlogExpect = 0.0;

      std::stringstream comment, verboseComment;
      comment << "AdcClk: " << test.adcClk << " Decimation: " << test.decimation
              << ", Delta from expected(ms): " << newExpect*1e3 << ", Measured(ms): " << (double)avgVal*1e3;
      if (verbose)
      {
        verboseComment << "AdcClk: " << test.adcClk << " Decimation: " << test.decimation
                       << " Min: " << minVal*1e3 << " Max: " << maxVal*1e3
                       << " StdDev: " << sigmaVal*1e3;
        std::cout << verboseComment.str().c_str() << std::endl;
      }

      if (isSim)
        measDiff = dlogExpect;
      testPassed &= DCV::GenericDlog::DLog(
          (test.decimation*1e6) + idx*1e3 + (test.adcClk/1e9)*10, 
          slot,
          chan,
          measDiff,
          dlogExpect,
          loLim,
          hiLim,
          DCV::DLOG_SCALE_MILLI,
          DCV::DLOG_UNIT_SEC,
          comment.str().c_str(),
          DCV::DlogDefaultPrecision,
          DCV::STDF_RATIO_LINEAR );
      ++idx;
    }
  } // segItr

  return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

void WDSP_JesdSync::TaskCleanup(const utl_IPinML& iPins)
{
  // Need to call Initialize because the driver cache is no longer valid
  WDSPDcvUtil::Init(iPins);
}

