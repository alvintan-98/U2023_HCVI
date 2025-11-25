/*************************************************************************\
* (c) Copyright 2023-2023, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/

#include "cosmlib/autolog/AutoLog.h"
#include "instrument_generic/generic/Instrument.h"
#include "unit_test/UnitTestDebug.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "vi/fpvi/unit_test/viFpviUT.h"
#include "XDB/Phoenix/derived/registers/PHX_FPVI.h"
#include <functional>   // std::function, std::negate

//#define DEBUG

using namespace LTXC;
using namespace LTXC::UT_DEBUG;
using namespace LTXC::PHX_FPVI;
using namespace LTXC::PHX_FPVI::SEG1::FPVI;

typedef std::function<void(PinML const &)> TTRSetup;
typedef std::function<void(PinML const &)> TTRTestTarget;
using TimeList = std::vector<double>;

namespace {
  /* verbose levels:
   0 - test names
   1 - fail + all of above
   2 - subtest names + all of above
   3 - subtest3 names + cout objects + all of above
   4 - all calls + P/F + all of above
   5 - expected vs actual + all of above
  */

  UTL_WAVEFORM_MANAGER* viWfMgr(UTL_WAVEFORM_MANAGER::GetVIInstance());
  TTRSetup emptySetup {};
  TTRTestTarget emptyTestTarget {};

  Core::RegisterBus *regBusForTraceMark;
  bool enableSimTrace(false);
  bool doNotRunHUT(false); // TODO not set

  constexpr double FPVI_WF_SRATE_MAX(250_kHz);
  FloatM const floatMvoid(UTL_VOID);
  FloatM1D const floatM1Dvoid(UTL_VOID);
  FloatM2D const floatM2Dvoid(UTL_VOID);

  struct GangStackConfig {
    friend std::ostream &operator<<(std::ostream &stm, GangStackConfig const &self) {
      if (self.gangMult  != 1) stm << " gang x" << self.gangMult;
      if (self.stackMult != 1) stm << " stack x" << self.stackMult;
      return stm;
    }

    int gangMult;
    int stackMult;
  };

  std::vector<GangStackConfig> gangStackConfigs {
    // gangMult   stackMult
    {         1,          1 },
    {         2,          1 },
    {         3,          1 },
    {         4,          1 },
    {         1,          2 },
    {         1,          3 },
    {         1,          4 },
    {         2,          2 },
  };

  PinML pinsAllah("PinAllah");
  class PinsStrategy {
  public:
    void getPinsFromStrategy(PinML &testPins, GangStackConfig const &gangStackConfig = gangStackConfigs[0]) {
      if (gangStackConfig.gangMult == 1 && gangStackConfig.stackMult == 1) {
        testPins = pinsAllah;
      }
      else if ((gangStackConfig.gangMult == 2 && gangStackConfig.stackMult == 1) ||
               (gangStackConfig.gangMult == 1 && gangStackConfig.stackMult == 2)) { // gang or stack by 2
        pins = "pin01+pin03+pin05+pin07";
        testPins = pins;
      }
      else if (((gangStackConfig.gangMult == 3 && gangStackConfig.stackMult == 1) ||
                (gangStackConfig.gangMult == 1 && gangStackConfig.stackMult == 3)) || // gang or stack by 3
               ((gangStackConfig.gangMult == 4 && gangStackConfig.stackMult == 1) ||
                (gangStackConfig.gangMult == 1 && gangStackConfig.stackMult == 4)) || // gang or stack by 4
               (gangStackConfig.gangMult == 2 && gangStackConfig.stackMult == 2)) { // gang 2 stack 2
        pins = "pin01+pin05";
        testPins = pins;
      }
      else {
        std::cout << "The ganging/stacking configuration setup is wrong.\n";
      }
    }
    ~PinsStrategy() {
      if (pins.GetNumPins() != 0) {
        VERBOSE(VI.SetConfigIndependent(pins));
      }
    }
  private:
    PinML pins;
  };
  bool isAllPinsFPVI(PinML const &pins) {
    // TODO may store persistent proccessed slots and FPVI slots for speed if necessary
    BoolS isSlotValid;
    for (PinMLIter ptr(pins.Begin()); !ptr.End(); ++ptr) {
      IntM const slotM((*ptr).GetSlotNumber());
      for (SiteIter str(ActiveSites.Begin()); !str.End(); ++str) {
        IntS const slot(slotM[*str]);
        if (slot == -1)
          continue; // skip nullPinType
        StringS1D hwTypeS1D(SYS.GetHardwareType(slot, isSlotValid));
        if (hwTypeS1D.GetSize() > 1)
          return false; // more than 1 hwtype= not all FPVI
        if (hwTypeS1D.AllNotEqual("FPVI")) // size=1 thus same as NotEqual
          return false; // not FPVI
      }
    }
    return true;
  }

  // -----------------------------------------------------------------------------------
  std::string MeasModeStr(VI_MEASURE_MODE measMode)
  {
    std::string result;
    switch (measMode) {
      case VI_MEASURE_AVERAGE:
        result = "VI_MEASURE_AVERAGE";
        break;
      case VI_MEASURE_SAMPLES:
        result = "VI_MEASURE_SAMPLES";
        break;
      default:
        result = "Not Supported!";
        break;
    };
    return result;
  }

  // -----------------------------------------------------------------------------------
  std::string MeasTypeStr(VI_MEASURE_TYPE measType)
  {
    std::string result;
    switch (measType) {
      case VI_MEASURE_V:
        result = "VI_MEASURE_V";
        break;
      case VI_MEASURE_I:
        result = "VI_MEASURE_I";
        break;
      default:
        result = "Not Supported!";
        break;
    };
    return result;
  }

  // -----------------------------------------------------------------------------------
  std::string TriggerTypeStr(VI_TRIGGER_TYPE TriggerType)
  {
    std::string result;
    switch (TriggerType) {
      case VI_TRIGGER_START:
        result = "VI_TRIGGER_START";
        break;
      case VI_TRIGGER_STEP:
        result = "VI_TRIGGER_STEP";
        break;
      default:
        result = "Not Supported!";
        break;
    };
    return result;
  }

  // -----------------------------------------------------------------------------------
  double GetAcqTime(const double sampleCount, const double delay, const bool shouldConsiderOptimization)
  {//TODO check values. coppied for VI100
    double sampleCount_act = sampleCount;

    const double T_additional = 50e-6; // FW take up to an additional 50uS from the time of the last sample
    const double T_acq_ss = 500e-9; // acquisition time for single samples
    const double T_s_period = std::max(T_acq_ss, delay); // delay between the start of samples
    double calculated_time = 0.0;

    if (sampleCount_act == 1) {
      calculated_time = T_acq_ss + T_additional;
    } else {
        calculated_time = ((sampleCount_act - 1) * T_s_period + T_acq_ss) + T_additional;
    }

    if (calculated_time > 3.0) {
      std::cout << "The capture is expected to take " << calculated_time << " seconds" << std::endl;
    }

    return calculated_time;
  }

  void checkQueue(PinML const &pins) {
    const utl_IPinML &iPins(UTL_GetInternalPinML(pins));
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    for (Core::SlotRsrcIter sItr(iPins.GetFilteredTesterBusResource()); !sItr.atEnd(); ++sItr) {
      reg.setRegisterBus(sItr.getInstrument().getRegisterBusByIndex(0));
      if (reg.read(SEG0::CPIN::SST_MAXQ_S1) == 383) { // limit = 383
        TIME.Wait(50e-3);
        reg.write(SEG0::CPIN::SST_MAXIO_S1, SEG0::CPIN::SST_MAXIO_S1_RST);
      }
    }
  }

  void printMeasureResult(const char *title, const Sites& activeSites, const int& numPins, TimeList::iterator itTime, bool enablePTE) {
    // print header of table.
    dprintf(title);
    dprintf("\n%11s,", "pins\\sites");
    bool doPTE(false);
    int cnt(0);
    for (SiteIter siteItr = activeSites.Begin(); !siteItr.End(); ++siteItr) {
      SITE siteNo = *siteItr;
      dprintf("%20d,", siteNo);
      ++cnt;
      if (cnt > 1)
        doPTE = true;  // if more than 1 site active then do PTE
    }
    dprintf("\n");
    
    // print table content.
    TimeList finalValues;
    for (int pdx(1); pdx <= numPins; ++pdx) {
      dprintf("%11d,", pdx);
      for (SiteIter siteItr = activeSites.Begin(); !siteItr.End(); ++siteItr) {
        if (pdx == numPins)
          finalValues.push_back(*itTime);
        dprintf("%20g,", *itTime);
        ++itTime;
      }
      dprintf("\n");
    }

    // Calculate and print PTE
    if (enablePTE) {
      if (doPTE) {
        dprintf("%11s,", "PTE");
        double site1Time(0.0);
        int siteCnt(0);
        TimeList::iterator itVal = finalValues.begin();
        for (SiteIter siteItr = activeSites.Begin(); !siteItr.End(); ++siteItr) {
          if (siteCnt == 0) {
            site1Time = *itVal;
            dprintf("%20s,", "");
          }
          else {
            double curSiteTime(*itVal);
            double pte = 100-(100 * (curSiteTime - site1Time) / siteCnt / site1Time);
            // std::cout << "site1:" << site1Time << " site" << siteCnt+1 << ":" << curSiteTime << std::endl;
            dprintf("%20g,", pte);
          }
          ++itVal;
          ++siteCnt;
        }
        dprintf("\n");
      }
      else {
        dprintf("\n");  // Let single site data that doesn't do PTE have an line just like PTE is done.
      }
    }
    dprintf("\n\n");
  };

  void StartTestWithPostDelayReport(std::string const &title, PinML const &pins, bool useFakeTime, TTRTestTarget const &target, TTRSetup const &preSetup, TTRSetup const &postSetup, bool enablePostDelayReport)
  {
    dprintf("\n");
    subTestHeader(title, 1);

    if (enableSimTrace) LTXC::Core::TesterBus::TesterItf::enableLog();

    Sites savedSites = ActiveSites;
    #ifdef DEBUG
      int numPins(1);
    #else
      int numPins = pins.GetNumPins();
    #endif
    int validNumPins(0);  
    double fakeResultVal(-1);
  
    TimeList avgTime, minTime, maxTime, postDelayTime;
    PinML testPins;
    for (int pinNo = 0; pinNo < numPins; ++pinNo) {
      // filter out the pin with Null PinType
      if (pins[pinNo].GetResourceInstance() == -1)
        continue;
      validNumPins += 1;

      Sites sites;
      testPins += pins[pinNo];

      for (SiteIter siteItr = savedSites.Begin(); !siteItr.End(); ++siteItr) {
        sites += siteItr.GetValue();
        RunTime.SetActiveSites(sites);
        double time = 0, min_time = 999999, max_time = 0, posted_delay = 0;
        int maxLoops = 32;
        int numTrash = 6;
        
        if (true == useFakeTime) {
          avgTime.push_back(fakeResultVal);
          minTime.push_back(fakeResultVal);
          maxTime.push_back(fakeResultVal);
          postDelayTime.push_back(fakeResultVal);
        }
        else {
          for (int loopNo = 0; loopNo < numTrash+maxLoops; ++loopNo) {
            // Preparation of the test
            if (preSetup) {
              preSetup(testPins);
              checkQueue(testPins);
            }
        
            double timeOfEach = 0;
            double postedDelayOfEach = 0;
            // FPVI no using VI.Wait
            TIME.Wait(0_s);

            if (enableSimTrace && (numTrash <= loopNo)) {
              std::ostringstream stm;
              stm << "--------- " << title << " start " << "(pins: " << testPins << ", sites: " << sites << ") ---------";
              regBusForTraceMark->tracerMark(stm.str());
            }

            TIME.StartTimer(); // Start of timer, only after setup is completed and stable.
            target(testPins); // Focused API whose benchmark measurement is done.
            timeOfEach = TIME.StopTimer(); // Stop of timer, immediately after API is returned.

            if (enableSimTrace && (numTrash <= loopNo)) {
              std::ostringstream stm;
              stm << "--------- " << title << " end " << "(pins: " << testPins << ", sites: " << sites << ") ---------";
              regBusForTraceMark->tracerMark(stm.str());
            }

            if (enablePostDelayReport) {
              TIME.StartTimer(); // Start posted delay timer, only after API returned.
              TIME.Wait(0_s);  // Wait for fpga time
              postedDelayOfEach = TIME.StopTimer(); // Stop of timer, immediately after API is returned.
            }

            if (numTrash <= loopNo) {
              posted_delay += postedDelayOfEach;
              min_time = timeOfEach < min_time ? timeOfEach : min_time;
              max_time = timeOfEach > max_time ? timeOfEach : max_time;
              time += timeOfEach;
            }
      
            if (postSetup)
              postSetup(testPins);
          }

          avgTime.push_back(time / maxLoops * 1e3);
          minTime.push_back(min_time * 1e3);
          maxTime.push_back(max_time * 1e3);

          if (enablePostDelayReport)
            postDelayTime.push_back(posted_delay / maxLoops * 1e3);
        }
      }
    }
    
    if (enableSimTrace) LTXC::Core::TesterBus::TesterItf::disableLog();

    printMeasureResult("Average time (ms) vs number of pins and number of sites.", savedSites, validNumPins, avgTime.begin(), true);
    printMeasureResult("Minimum time (ms) vs number of pins and number of sites.", savedSites, validNumPins, minTime.begin(), true);
    printMeasureResult("Maximum time (ms) vs number of pins and number of sites.", savedSites, validNumPins, maxTime.begin(), true);
    
    if (enablePostDelayReport)
      printMeasureResult("VI.Wait time (ms) vs number of pins and number of sites.", savedSites, validNumPins, postDelayTime.begin(), false);

    RunTime.SetActiveSites(savedSites);
  }

  void StartTest(std::string const &title, PinML const &pins, bool useFakeTime, TTRTestTarget const &target, TTRSetup const &preSetup = emptySetup, TTRSetup const &postSetup = emptySetup)
  {
    StartTestWithPostDelayReport(title, pins, useFakeTime, target, preSetup, postSetup, false);
  }

  void DoMeasureAverage(unsigned testNum, unsigned subtestNum, int maxSamples, bool doV, GangStackConfig const &gangStackConfig)
  { 
    PinML testPins;
    PinsStrategy pinsStrategy;
    pinsStrategy.getPinsFromStrategy(testPins, gangStackConfig);

    VERBOSE(VI.InitializeMeasure(testPins));
    FloatM1D resultsM1D(testPins.GetNumPins(), 0.0);

    // VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL));
    VERBOSE(VI.Gate(testPins, VI_GATE_ON));
    TIME.Wait(0_s);

    // [1] cache for delay, samples, avgCount = existing HW state (should yield minimal capture setup time)
    // TODO: In Qfvi driver, it set the max sample constraint to 4K, however FS says 8K which still need to investigate
    for (int numSamples : {1, 4, 8, 16, 32, 64, 128, 1024, 2048, 4096, 8192}) {
      bool useFakeTime(maxSamples < numSamples);

      double measDelay(3.33e-6);
      VERBOSE(VI.SetTimeout(numSamples * measDelay));
      VERBOSE(VI.SetMeasureSamples(testPins, useFakeTime ? 1 : numSamples));
      VERBOSE(VI.SetMeasureDelay(testPins, measDelay));
      
      if (doV) {
        // not VERBOSE for target func, VERBOSE will make it slow down
        auto MeasVAverageSE = [&](PinML const &pins){ VI.MeasureVAverage(pins, resultsM1D, floatM1Dvoid); };
        // Set MeasureSamples, SamplesAverageCount and MeasureDelay to register
        VERBOSE(VI.MeasureVAverage(testPins, resultsM1D, floatM1Dvoid));
        std::ostringstream title;
        title << "TC.MSEA." << testNum << "."<< ++subtestNum << ", MeasureVAverage samples:" << numSamples 
              << " measDelay:" << measDelay << gangStackConfig;
        StartTest(title.str(), testPins, useFakeTime, MeasVAverageSE);
      }
      else {
        // not VERBOSE for target func, VERBOSE will make it slow down
        auto MeasIAverageSE = [&](PinML const &pins){ VI.MeasureIAverage(pins, resultsM1D, floatM1Dvoid); };
        // Set MeasureSamples, SamplesAverageCount and MeasureDelay to register        
        VERBOSE(VI.MeasureIAverage(testPins, resultsM1D, floatM1Dvoid)); 
        std::ostringstream title;
        title << "TC.MSEA." << testNum << "."<< ++subtestNum << ", MeasureIAverage samples:" << numSamples 
              << " measDelay:" << measDelay << gangStackConfig;
        StartTest(title.str(), testPins, useFakeTime, MeasIAverageSE);
      }
    }

    #if 0
    // TODO: change cache for delay, samples, avgCount vs existing HW state
    {
      const int numSamples(VI100_DEF_MEASURE_SAMPLES);
      const int numAvgCnt(VI100_DEF_SAMPLES_AVG_COUNT);
      const double measDelay(500e-9 * numAvgCnt);
      const double changeMeasDelay(measDelay*2);
      const int changeSamples(numSamples*2);
      const int changeAvgCnt(numAvgCnt*2);

      VI.InitializeMeasure(testPins);
      VI.SetMeasureSamples(testPins, numSamples);
      VI.SetSamplesAverageCount(testPins, numAvgCnt);
      VI.SetMeasureDelay(testPins, measDelay);

      bool useFakeTime(false);
      if (doV) { // MeasureVAverage
        auto MeasVAverage = [&](PinSetup const &pinSetup)   {
          VI.MeasureVAverage(pinSetup.pins, resultsM1D, floatM1Dvoid); 
        };
        auto ChangeMeasureDelay = [&](PinSetup const &pinSetup) {
          VI.SetMeasureDelay(pinSetup.pins, changeMeasDelay);
          VI.MeasureVAverage(pinSetup.pins, resultsM1D, floatM1Dvoid); 
          VI.SetMeasureDelay(pinSetup.pins, measDelay); 
        };
        auto ChangeDelaySamples = [&](PinSetup const &pinSetup) {
          VI.SetMeasureDelay(pinSetup.pins, changeMeasDelay);
          VI.SetMeasureSamples(pinSetup.pins, changeSamples);
          VI.MeasureVAverage(pinSetup.pins, resultsM1D, floatM1Dvoid); 
          VI.SetMeasureDelay(pinSetup.pins, measDelay);
          VI.SetMeasureSamples(pinSetup.pins, numSamples);
        };
        auto ChangeDelaySamplesAvgCnt = [&](PinSetup const &pinSetup) {
          VI.SetMeasureDelay(pinSetup.pins, changeMeasDelay);
          VI.SetMeasureSamples(pinSetup.pins, changeSamples);
          VI.SetSamplesAverageCount(pinSetup.pins, changeAvgCnt);
          VI.MeasureVAverage(pinSetup.pins, resultsM1D, floatM1Dvoid); 
          VI.SetMeasureDelay(pinSetup.pins, measDelay); 
          VI.SetMeasureSamples(pinSetup.pins, numSamples);
          VI.SetSamplesAverageCount(pinSetup.pins, numAvgCnt);
        };

        // Run once so hw state matches cache
        VI.MeasureVAverage(testPins, resultsM1D, floatM1Dvoid); 

        // [2] cache for delay != existing HW state; cache for samples, avgCount = existing HW state
        std::ostringstream title;
        title << "TC.MSEA." << testNum << "."<< ++subtestNum << ", MeasureVAverage samples:" << numSamples 
              << " avgCount:" << numAvgCnt << " change measDelay from " << measDelay * 2 << " to " << measDelay;
        StartTest(title.str(), NonDiffPins, useFakeTime, MeasVAverage, ChangeMeasureDelay);

        // [3] cache for delay and samples != existing HW state; cache for avgCount = existing HW state
        title.str(""); title.clear();
        title << "TC.MSEA." << testNum << "."<< ++subtestNum << ", MeasureVAverage avgCount:" << numAvgCnt 
              << " change samples from " << changeSamples << " to " << numSamples 
              << "; measDelay from " << changeMeasDelay << " to " << measDelay;
        StartTest(title.str(), NonDiffPins, useFakeTime, MeasVAverage, ChangeDelaySamples);

        // [4] cache for delay, samples, avgCount != existing HW state (should yield maximum capture setup time)
        title.str(""); title.clear();
        title << "TC.MSEA." << testNum << "."<< ++subtestNum << ", MeasureVAverage change samples from " << changeSamples << " to " << numSamples 
              << "; avgCnt from "<< changeAvgCnt << " to " << numAvgCnt << "; measDelay from " << changeMeasDelay << " to " << measDelay;
        StartTest(title.str(), NonDiffPins, useFakeTime, MeasVAverage, ChangeDelaySamplesAvgCnt);
      }
      else {  // MeasureIAverage
        auto MeasIAverage = [&](PinSetup const &pinSetup) {
          VI.MeasureIAverage(pinSetup.pins, resultsM1D, floatM1Dvoid); 
        };
        auto ChangeMeasureDelay = [&](PinSetup const &pinSetup) {
          VI.SetMeasureDelay(pinSetup.pins, changeMeasDelay);
          VI.MeasureIAverage(pinSetup.pins, resultsM1D, floatM1Dvoid); 
          VI.SetMeasureDelay(pinSetup.pins, measDelay); 
        };
        auto ChangeDelaySamples = [&](PinSetup const &pinSetup) {
          VI.SetMeasureDelay(pinSetup.pins, changeMeasDelay);
          VI.SetMeasureSamples(pinSetup.pins, changeSamples);
          VI.MeasureIAverage(pinSetup.pins, resultsM1D, floatM1Dvoid); 
          VI.SetMeasureDelay(pinSetup.pins, measDelay);
          VI.SetMeasureSamples(pinSetup.pins, numSamples);
        };
        auto ChangeDelaySamplesAvgCnt = [&](PinSetup const &pinSetup) {
          VI.SetMeasureDelay(pinSetup.pins, changeMeasDelay);
          VI.SetMeasureSamples(pinSetup.pins, changeSamples);
          VI.SetSamplesAverageCount(pinSetup.pins, changeAvgCnt);
          VI.MeasureIAverage(pinSetup.pins, resultsM1D, floatM1Dvoid); 
          VI.SetMeasureDelay(pinSetup.pins, measDelay); 
          VI.SetMeasureSamples(pinSetup.pins, numSamples);
          VI.SetSamplesAverageCount(pinSetup.pins, numAvgCnt);
        };

        // Run once so hw state matches cache
        VI.MeasureIAverage(testPins, resultsM1D, floatM1Dvoid); 

        // [2] cache for delay != existing HW state; cache for samples, avgCount = existing HW state
        std::ostringstream title;
        title << "TC.MSEA." << testNum << "."<< ++subtestNum << ", MeasureIAverage samples:" << numSamples 
              << " avgCount:" << numAvgCnt << " change measDelay from " << measDelay * 2 << " to " << measDelay;
        StartTest(title.str(), NonDiffPins, useFakeTime, MeasIAverage, ChangeMeasureDelay);

        // [3] cache for delay and samples != existing HW state; cache for avgCount = existing HW state
        title.str(""); title.clear();
        title << "TC.MSEA." << testNum << "."<< ++subtestNum << ", MeasureIAverage avgCount:" << numAvgCnt 
              << " change samples from " << changeSamples << " to " << numSamples 
              << "; measDelay from " << changeMeasDelay << " to " << measDelay;
        StartTest(title.str(), NonDiffPins, useFakeTime, MeasIAverage, ChangeDelaySamples);

        // [4] cache for delay, samples, avgCount != existing HW state (should yield maximum capture setup time)
        title.str(""); title.clear();
        title << "TC.MSEA." << testNum << "."<< ++subtestNum << ", MeasureIAverage change samples from " << changeSamples << " to " << numSamples 
              << "; avgCnt from "<< changeAvgCnt << " to " << numAvgCnt << "; measDelay from " << changeMeasDelay << " to " << measDelay;
        StartTest(title.str(), NonDiffPins, useFakeTime, MeasIAverage, ChangeDelaySamplesAvgCnt);
      }
    }
    #endif
    // Restore defaults
    VERBOSE(VI.SetTimeout(FPVI_TIMEOUT_DEF));
    VERBOSE(VI.InitializeMeasure(testPins));
  }

  // -----------------------------------------------------------------------------------
  void DoMeasureSamples(unsigned testNum, unsigned subtestNum, int maxSamples, bool doV, GangStackConfig const &gangStackConfig)
  { 
    PinML testPins;
    PinsStrategy pinsStrategy;
    pinsStrategy.getPinsFromStrategy(testPins, gangStackConfig);

    VERBOSE(VI.InitializeMeasure(testPins));
    FloatM1D resultsM1D(testPins.GetNumPins(), 0.0);

    // VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL));
    VERBOSE(VI.Gate(testPins, VI_GATE_ON));
    TIME.Wait(0_s);

    // [1] cache for delay, samples, avgCount = existing HW state (should yield minimal capture setup time)
    for (int numSamples : {1, 4, 8, 16, 32, 64, 128, 1024, 2048, 4096, 8192}) { // use sample=1024 or more would raise error: Qfvi timed out while waiting for Fifo count
      bool useFakeTime(maxSamples < numSamples);
      FloatM2D resultsM2D(testPins.GetNumPins(), numSamples, 0.0); 
      double measDelay(3.33e-6);
      VERBOSE(VI.SetMeasureSamples(testPins, useFakeTime ? 1 : numSamples));
      VERBOSE(VI.SetMeasureDelay(testPins, measDelay));
      
      if (doV) {
        auto MeasVSamplesSE = [&](PinML const &pins){ VI.MeasureVSamples(pins, resultsM2D, floatM2Dvoid); };
        // Set MeasureSamples, SamplesAverageCount and MeasureDelay to register        
        VERBOSE(VI.MeasureVSamples(testPins, resultsM2D, floatM2Dvoid));
        std::ostringstream title;
        title << "TC.MSES." << testNum << "."<< ++subtestNum << ", MeasureVSamples samples:" << numSamples 
              << " measDelay:" << measDelay << gangStackConfig;
        StartTest(title.str(), testPins, useFakeTime, MeasVSamplesSE);
      }
      else {
        auto MeasISamplesSE = [&](PinML const &pins){ VI.MeasureISamples(pins, resultsM2D, floatM2Dvoid); };
        // Set MeasureSamples, SamplesAverageCount and MeasureDelay to register        
        VERBOSE(VI.MeasureISamples(testPins, resultsM2D, floatM2Dvoid)); 
        std::ostringstream title;
        title << "TC.MSES." << testNum << "."<< ++subtestNum << ", MeasureISamples samples:" << numSamples 
              << " measDelay:" << measDelay << gangStackConfig;
        StartTest(title.str(), testPins, useFakeTime, MeasISamplesSE);
      }
    }

    #if 0
    // TODO: change cache for delay, samples, avgCount vs existing HW state
    {
      const int numSamples(VI100_DEF_MEASURE_SAMPLES);
      const int numAvgCnt(VI100_DEF_SAMPLES_AVG_COUNT);
      const double measDelay(500e-9 * numAvgCnt);
      const double changeMeasDelay(measDelay*2);
      const int changeSamples(numSamples*2);
      const int changeAvgCnt(numAvgCnt*2);
      FloatM2D resultsM2D(testPins.GetNumPins(), numSamples, 0.0); 
      FloatM2D resultsChangeM2D(testPins.GetNumPins(), changeSamples, 0.0); 

      VI.InitializeMeasure(testPins);
      VI.SetMeasureSamples(testPins, numSamples);
      VI.SetSamplesAverageCount(testPins, numAvgCnt);
      VI.SetMeasureDelay(testPins, measDelay);

      bool useFakeTime(false);
      if (doV) { // MeasureVSamples
        auto MeasVSamples = [&](PinSetup const &pinSetup) {
          VI.MeasureVSamples(pinSetup.pins, resultsM2D, floatM2Dvoid); 
        };
        auto ChangeMeasureDelay = [&](PinSetup const &pinSetup) {
          VI.SetMeasureDelay(pinSetup.pins, changeMeasDelay);
          VI.MeasureVSamples(pinSetup.pins, resultsM2D, floatM2Dvoid); 
          VI.SetMeasureDelay(pinSetup.pins, measDelay); 
        };
        auto ChangeDelaySamples = [&](PinSetup const &pinSetup) {
          VI.SetMeasureDelay(pinSetup.pins, changeMeasDelay);
          VI.SetMeasureSamples(pinSetup.pins, changeSamples);
          VI.MeasureVSamples(pinSetup.pins, resultsChangeM2D, floatM2Dvoid); 
          VI.SetMeasureDelay(pinSetup.pins, measDelay);
          VI.SetMeasureSamples(pinSetup.pins, numSamples);
        };
        auto ChangeDelaySamplesAvgCnt = [&](PinSetup const &pinSetup) {
          VI.SetMeasureDelay(pinSetup.pins, changeMeasDelay);
          VI.SetMeasureSamples(pinSetup.pins, changeSamples);
          VI.SetSamplesAverageCount(pinSetup.pins, changeAvgCnt);
          VI.MeasureVSamples(pinSetup.pins, resultsChangeM2D, floatM2Dvoid); 
          VI.SetMeasureDelay(pinSetup.pins, measDelay); 
          VI.SetMeasureSamples(pinSetup.pins, numSamples);
          VI.SetSamplesAverageCount(pinSetup.pins, numAvgCnt);
        };

        // Run once so hw state matches cache
        VI.MeasureVSamples(testPins, resultsM2D, floatM2Dvoid); 

        // [2] cache for delay != existing HW state; cache for samples, avgCount = existing HW state
        std::ostringstream title;
        title << "TC.MSES." << testNum << "."<< ++subtestNum << ", MeasureVSamples samples:" << numSamples 
            << " avgCount:" << numAvgCnt << " change measDelay from " << measDelay * 2 << " to " << measDelay;
        StartTest(title.str(), NonDiffPins, useFakeTime, MeasVSamples, ChangeMeasureDelay);

        // [3] cache for delay and samples != existing HW state; cache for avgCount = existing HW state
        title.str(""); title.clear();
        title << "TC.MSES." << testNum << "."<< ++subtestNum << ", MeasureVSamples avgCount:" << numAvgCnt 
            << " change samples from " << changeSamples << " to " << numSamples 
            << "; measDelay from " << changeMeasDelay << " to " << measDelay;
        StartTest(title.str(), NonDiffPins, useFakeTime, MeasVSamples, ChangeDelaySamples);

        // [4] cache for delay, samples, avgCount != existing HW state (should yield maximum capture setup time)
        title.str(""); title.clear();
        title << "TC.MSES." << testNum << "."<< ++subtestNum << ", MeasureVSamples change samples from " << changeSamples << " to " << numSamples 
            << "; avgCnt from "<< changeAvgCnt << " to " << numAvgCnt << "; measDelay from " << changeMeasDelay << " to " << measDelay;
        StartTest(title.str(), NonDiffPins, useFakeTime, MeasVSamples, ChangeDelaySamplesAvgCnt);
      }
      else {  // MeasureISamples
        auto MeasISamples = [&](PinSetup const &pinSetup) {
          VI.MeasureISamples(pinSetup.pins, resultsM2D, floatM2Dvoid); 
        };
        auto ChangeMeasureDelay = [&](PinSetup const &pinSetup) {
          VI.SetMeasureDelay(pinSetup.pins, changeMeasDelay);
          VI.MeasureISamples(pinSetup.pins, resultsM2D, floatM2Dvoid); 
          VI.SetMeasureDelay(pinSetup.pins, measDelay); 
        };
        auto ChangeDelaySamples = [&](PinSetup const &pinSetup) {
          VI.SetMeasureDelay(pinSetup.pins, changeMeasDelay);
          VI.SetMeasureSamples(pinSetup.pins, changeSamples);
          VI.MeasureISamples(pinSetup.pins, resultsChangeM2D, floatM2Dvoid); 
          VI.SetMeasureDelay(pinSetup.pins, measDelay);
          VI.SetMeasureSamples(pinSetup.pins, numSamples);
        };
        auto ChangeDelaySamplesAvgCnt = [&](PinSetup const &pinSetup) {
          VI.SetMeasureDelay(pinSetup.pins, changeMeasDelay);
          VI.SetMeasureSamples(pinSetup.pins, changeSamples);
          VI.SetSamplesAverageCount(pinSetup.pins, changeAvgCnt);
          VI.MeasureISamples(pinSetup.pins, resultsChangeM2D, floatM2Dvoid); 
          VI.SetMeasureDelay(pinSetup.pins, measDelay); 
          VI.SetMeasureSamples(pinSetup.pins, numSamples);
          VI.SetSamplesAverageCount(pinSetup.pins, numAvgCnt);
        };

        // Run once so hw state matches cache
        VI.MeasureISamples(testPins, resultsM2D, floatM2Dvoid); 

        // [2] cache for delay != existing HW state; cache for samples, avgCount = existing HW state
        std::ostringstream title;
        title << "TC.MSES." << testNum << "."<< ++subtestNum << ", MeasureISamples samples:" << numSamples 
            << " avgCount:" << numAvgCnt << " change measDelay from " << measDelay * 2 << " to " << measDelay;
        StartTest(title.str(), NonDiffPins, useFakeTime, MeasISamples, ChangeMeasureDelay);

        // [3] cache for delay and samples != existing HW state; cache for avgCount = existing HW state
        title.str(""); title.clear();
        title << "TC.MSES." << testNum << "."<< ++subtestNum << ", MeasureISamples avgCount:" << numAvgCnt 
            << " change samples from " << changeSamples << " to " << numSamples 
            << "; measDelay from " << changeMeasDelay << " to " << measDelay;
        StartTest(title.str(), NonDiffPins, useFakeTime, MeasISamples, ChangeDelaySamples);

        // [4] cache for delay, samples, avgCount != existing HW state (should yield maximum capture setup time)
        title.str(""); title.clear();
        title << "TC.MSES." << testNum << "."<< ++subtestNum << ", MeasureISamples change samples from " << changeSamples << " to " << numSamples 
            << "; avgCnt from "<< changeAvgCnt << " to " << numAvgCnt << "; measDelay from " << changeMeasDelay << " to " << measDelay;
        StartTest(title.str(), NonDiffPins, useFakeTime, MeasISamples, ChangeDelaySamplesAvgCnt);
      }
    }
    #endif
    // Restore defaults
    VERBOSE(VI.SetTimeout(FPVI_TIMEOUT_DEF));
    VERBOSE(VI.InitializeMeasure(testPins));
  }

  // -----------------------------------------------------------------------------------
  void DoStartMeasure(unsigned testNum, unsigned subtestNum, const VI_MEASURE_MODE measMode, const VI_MEASURE_TYPE measType, GangStackConfig const &gangStackConfig)
  {
    PinML testPins;
    PinsStrategy pinsStrategy;
    pinsStrategy.getPinsFromStrategy(testPins, gangStackConfig);

    VI.InitializeMeasure(testPins);
    VERBOSE(VI.Gate(testPins, VI_GATE_ON));

    // change cache for range, delay, samples, avgCount vs existing HW state
    {
      const int numSamples(FPVI_MEASURE_SAMPLES_DEF);
      double measDelay(33.3e-6);
      double measRange = (VI_MEASURE_I == measType) ? FPVI_IRANGE_DEF : FPVI_MVRANGE_DEF;
      double measDelayChange(measDelay*2);
      double measRangeChange((VI_MEASURE_I == measType) ? 0.5 : 25);
      double samplesChange(32);
      VERBOSE(VI.SetTimeout(GetAcqTime(samplesChange, measDelayChange, true)));

      bool useFakeTime(false);
      auto StartMeasureSE_with3Params = [&](PinML const &pins)  { VI.StartMeasure(pins, measType, measMode); };
      auto ClearMeasure   = [&](PinML const &pins)  { VI.Wait(pins); //Benchmark hangs without this wait
                                                      VI.ClearMeasurements(pins); };            
      auto StartMeasureSE = [&](PinML const &pins)  { VI.StartMeasure(pins, measType, measMode, measRange, numSamples, measDelay);};
      auto ChangeRange    = [&](PinML const &pins)  { VI.Wait(pins); //Benchmark hangs without this wait
                                                      VI.ClearMeasurements(pins);
                                                      VI.StartMeasure(pins, measType, measMode, measRangeChange, numSamples, measDelay); 
                                                      VI.Wait(pins);// ok to call ClearMeasurements if acquisition didn't complete.
                                                      VI.ClearMeasurements(pins);
                                                    };
      auto ChangeSamples  = [&](PinML const &pins)  { VI.Wait(pins); //Benchmark hangs without this wait
                                                      VI.ClearMeasurements(pins);
                                                      VI.StartMeasure(pins, measType, measMode, measRange, samplesChange, measDelay); 
                                                      VI.Wait(pins);// ok to call ClearMeasurements if acquisition didn't complete.
                                                      VI.ClearMeasurements(pins);
                                                    };
      auto ChangeDelay    = [&](PinML const &pins)  { VI.Wait(pins); //Benchmark hangs without this wait
                                                      VI.ClearMeasurements(pins);
                                                      VI.StartMeasure(pins, measType, measMode, measRange, numSamples, measDelayChange);
                                                      VI.Wait(pins);
                                                      VI.ClearMeasurements(pins);
                                                    };
      auto ChangeRangeSamplesDelay = [&](PinML const &pins)   { VI.Wait(pins); //Benchmark hangs without this wait
                                                                VI.ClearMeasurements(pins);
                                                                VI.StartMeasure(pins, measType, measMode, measRangeChange, samplesChange, measDelayChange); 
                                                                VI.Wait(pins);
                                                                VI.ClearMeasurements(pins);
                                                              };

      // [1] Range, Samples, Delay, SamplesAverageCount don't need to be changed (HW already in desired setup).
      std::stringstream title;
      title << "TC.SMSE." << testNum << "."<< ++subtestNum << " StartMeasure " << MeasTypeStr(measType) << " " << MeasModeStr(measMode)
            << " measRange " << measRange << " samples:" << numSamples << " measDelay:" << measDelay << gangStackConfig;
      StartTest(title.str().c_str(), testPins, useFakeTime, StartMeasureSE_with3Params, ClearMeasure );     

      // [2] Range changes; Samples, Delay, SamplesAverageCount don't need to be changed.
      title.str(""); title.clear();
      title << "TC.SMSE." << testNum << "."<< ++subtestNum << " StartMeasure " << MeasTypeStr(measType) << " " << MeasModeStr(measMode)
            << " samples:" << numSamples << " measDelay:" << measDelay
            << " change range from " << measRangeChange << " to " << measRange << gangStackConfig;
      StartTest(title.str().c_str(), testPins, useFakeTime, StartMeasureSE, ChangeRange);

      // [3] Samples changes; Range, Delay, SamplesAveraqeCount don't need to be changed.
      title.str(""); title.clear();
      title << "TC.SMSE." << testNum << "."<< ++subtestNum << " StartMeasure " << MeasTypeStr(measType) << " " << MeasModeStr(measMode)
            << " measRrange:" << measRange << " measDelay:" << measDelay
            << " change sample from " << samplesChange << " to " << numSamples << gangStackConfig;
      StartTest(title.str().c_str(), testPins, useFakeTime, StartMeasureSE, ChangeSamples);

      // [4] Delay changes; Range, Samples, SamplesAverageCount don't need to be changed.
      title.str(""); title.clear();
      title << "TC.SMSE." << testNum << "."<< ++subtestNum << " StartMeasure " << MeasTypeStr(measType) << " " << MeasModeStr(measMode)
            << " measRange:" << measRange << " samples:" << numSamples
            << " change delay from " << measDelayChange << " to " << measDelay << gangStackConfig;
      StartTest(title.str().c_str(), testPins, useFakeTime, StartMeasureSE, ChangeDelay);

      // [5] Range, Samples, Delay, SamplesAverageCount all need to be changed.
      title.str(""); title.clear();
      title << "TC.SMSE." << testNum << "."<< ++subtestNum << " StartMeasure " << MeasTypeStr(measType) << " " << MeasModeStr(measMode)
            << " change measRange from "<< measRangeChange << " to " << measRange 
            << "; samples from "<< samplesChange << " to"  << numSamples 
            << "; measDelay from " << measDelayChange << " to " << measDelay << gangStackConfig;
        StartTest(title.str().c_str(), testPins, useFakeTime, StartMeasureSE, ChangeRangeSamplesDelay);
    }
    // Restore defaults
    VERBOSE(VI.SetTimeout(FPVI_TIMEOUT_DEF));
    VERBOSE(VI.InitializeMeasure(testPins));
    VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
  }

  // -----------------------------------------------------------------------------------
  void DoStartMeasureTrigger(unsigned testNum, unsigned subtestNum, const VI_MEASURE_MODE measMode, const VI_MEASURE_TYPE measType, GangStackConfig const &gangStackConfig, const VI_TRIGGER_TYPE TriggerType)
  {
    
    PinML testPins;
    PinsStrategy pinsStrategy;
    pinsStrategy.getPinsFromStrategy(testPins, gangStackConfig);

    VERBOSE(VI.InitializeMeasure(testPins));
    VERBOSE(VI.Gate(testPins, VI_GATE_ON));

    // change cache for range, delay, samples, avgCount vs existing HW state
    {
      const int numSamples(FPVI_MEASURE_SAMPLES_DEF);
      double measDelay(33.3e-6);
      double measRange = (VI_MEASURE_I == measType) ? FPVI_IRANGE_DEF : FPVI_MVRANGE_DEF;
      double measDelayChange(measDelay*2);
      double measRangeChange((VI_MEASURE_I == measType) ? 0.5 : 25);
      double samplesChange(32);
      VERBOSE(VI.SetTimeout(GetAcqTime(numSamples, measDelay, true)));

      bool useFakeTime(false);
      auto StartMeasureSE_with3Params = [&](PinML const &pins)  { VI.StartMeasure(pins, measType, measMode);};
      auto ClearMeasure   = [&](PinML const &pins)  { VI.Wait(pins); //Benchmark hangs without this wait
                                                      VI.ClearMeasurements(pins);};       
      auto StartMeasureSE = [&](PinML const &pins)  { VI.StartMeasure(pins, measType, measMode, measRange, numSamples, measDelay);};
      auto ChangeRangeSamplesDelayAvgCnt = [&](PinML const &pins)   { VI.Wait(pins);// ok to call ClearMeasurements if acquisition didn't complete.
                                                                      VI.ClearMeasurements(pins);
                                                                      VI.StartMeasure(pins, measType, measMode, measRangeChange, samplesChange, measDelayChange); 
                                                                      VI.Wait(pins);// ok to call ClearMeasurements if acquisition didn't complete.
                                                                      VI.ClearMeasurements(pins);
                                                                    };

      // [1] Range, Samples, Delay, SamplesAverageCount don't need to be changed (HW already in desired setup).
      std::stringstream title;
      title << "TC.SMSE." << testNum << "."<< ++subtestNum << " StartMeasure " << TriggerTypeStr(TriggerType) << " " << MeasTypeStr(measType) << " " << MeasModeStr(measMode)
              << " measRange " << measRange << " samples:" << numSamples << " measDelay:" << measDelay << gangStackConfig;
      StartTest(title.str().c_str(), testPins, useFakeTime, StartMeasureSE_with3Params, ClearMeasure);

      // [2] Range, Samples, Delay, SamplesAverageCount all need to be changed.
      title.str(""); title.clear();
      title << "TC.SMSE." << testNum << "."<< ++subtestNum << " StartMeasure " << TriggerTypeStr(TriggerType) << " " << MeasTypeStr(measType) << " " << MeasModeStr(measMode)
              << " change measRange from "<< measRangeChange << " to " << measRange 
              << "; samples from "<< samplesChange << " to"  << numSamples 
              << "; measDelay from " << measDelayChange << " to " << measDelay << gangStackConfig;
      StartTest(title.str().c_str(), testPins, useFakeTime, StartMeasureSE, ChangeRangeSamplesDelayAvgCnt);
    }
    // Restore defaults
    VERBOSE(VI.SetTimeout(FPVI_TIMEOUT_DEF));  
    VERBOSE(VI.InitializeMeasure(testPins));
    VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
  }

  // -----------------------------------------------------------------------------------
  void DoReadMeasure(unsigned testNum, unsigned subtestNum, const VI_MEASURE_MODE measMode, const VI_MEASURE_TYPE measType, int maxSamples, GangStackConfig const &gangStackConfig)  
  {
    PinML testPins;
    PinsStrategy pinsStrategy;
    pinsStrategy.getPinsFromStrategy(testPins, gangStackConfig);

    double measRange = (VI_MEASURE_I == measType) ? 5.0e-3 : 2.5;

    VERBOSE(VI.Gate(testPins, VI_GATE_ON));

    for (int numSamples : {1, 4, 8, 16, 32, 128, 1024, 4096, 8192})
    {        
      bool useFakeTime(maxSamples < numSamples);
      double measDelay(33.3e-6);
      switch (measMode) {
        case VI_MEASURE_AVERAGE: 
        {
          if(numSamples > 128) break; //Using SW averaging. The results will look the same as samples
          FloatM1D resultM1D(testPins.GetNumPins(), 0.0);
          auto ReadMeasure = [&](PinML const &pins) { VI.ReadMeasureAverage(pins, resultM1D, static_cast<FloatM1D>(UTL_VOID)); };
          auto StartMeasure = [&](PinML const &pins) {if (useFakeTime) return;
                                                      VI.ClearMeasurements(pins);
                                                      VI.SetTimeout(GetAcqTime(numSamples, measDelay, true));
                                                      VI.StartMeasure(pins, measType, measMode, measRange, numSamples, measDelay);
                                                      VI.Wait(pins); };
          std::ostringstream title;
          title << "TC.RMA." << testNum << "."<< ++subtestNum << " ReadMeasureAverage samples:" << numSamples << gangStackConfig;
          StartTest(title.str().c_str(), testPins, useFakeTime, ReadMeasure, StartMeasure);
        }
          break;
        case VI_MEASURE_SAMPLES: 
        {  
          int resultSize(numSamples);
          if (measType == VI_MEASURE_V_I) {
            resultSize = numSamples * 2;
          }                   
          FloatM2D resultM2D(testPins.GetNumPins(), resultSize, 0.0);
          auto ReadMeasure = [&](PinML const &pins) { VI.ReadMeasureSamples(pins, resultM2D, static_cast<FloatM1D>(UTL_VOID)); };
          auto StartMeasure = [&](PinML const &pins) {if (useFakeTime) return;
                                                      VI.ClearMeasurements(pins);
                                                      VI.SetTimeout(GetAcqTime(numSamples, measDelay, true));
                                                      VI.StartMeasure(pins, measType, measMode, measRange, numSamples, measDelay);
                                                      VI.Wait(pins); };
          std::ostringstream title;
          title << "TC.RMS." << testNum << "."<< ++subtestNum << " ReadMeasureSamples samples:" << numSamples << gangStackConfig;
          StartTest(title.str().c_str(), testPins, useFakeTime, ReadMeasure, StartMeasure);
        };
          break;
      };
    }
    // Restore defaults
    VERBOSE(VI.SetTimeout(FPVI_TIMEOUT_DEF));  
    VERBOSE(VI.InitializeMeasure(testPins));
    VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
  }

  // -----------------------------------------------------------------------------------
  void DoReadMeasureCount(unsigned testNum, unsigned subtestNum, GangStackConfig const &gangStackConfig)  
  {
    PinML testPins;
    PinsStrategy pinsStrategy;
    pinsStrategy.getPinsFromStrategy(testPins, gangStackConfig);

    UnsignedM1D resultM1D(testPins.GetNumPins(), 0.0);
    auto ReadMeasureCount = [&](PinML const &pins){ VI.ReadMeasureCount(pins, resultM1D, 0.0); };

    std::ostringstream title;
    title << "TC.RMC." << testNum << "."<< ++subtestNum << " ReadMeasureCount " << gangStackConfig;
    StartTest(title.str().c_str(), testPins, false, ReadMeasureCount);
    
    // Restore defaults
    VERBOSE(VI.SetTimeout(FPVI_TIMEOUT_DEF));  
    VERBOSE(VI.InitializeMeasure(testPins));
    VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
  }

  void SetNonDefaultsByAPIs(PinML const &pins, const char notDefSyncRef[], const StringS & waveform)
  {
    //Set non defaults the will be reset by initialize
    VERBOSE(VI.SetRailsV(pins, 9, -9));
    VERBOSE(VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE));
    VERBOSE(VI.Gate(pins, VI_GATE_ON));
    VERBOSE(VI.SetGateMode(pins, VI_GATE_TRIGGERED));
    VERBOSE(VI.SetGateTime (pins, 10e-3));
    VERBOSE(VI.SetClampsI(pins, 0.4, -0.4));
    VERBOSE(VI.SetClampsV(pins, 15, -15));
    VERBOSE(VI.ForceV(pins, 4));
    VERBOSE(VI.SetMeasureIRange(pins, 5e-3));
    VERBOSE(VI.ForceI(pins, 0.4));
    VERBOSE(VI.SetBandwidth(pins, 10_kHz));
    VERBOSE(VI.SetBandwidthV(pins, VI_COMP_MIN_SETTLING_TIME, 0));
    VERBOSE(VI.SetAmmeterCompensation(pins, true));
    VERBOSE(VI.ConnectRipple(pins, VI_RIPPLE_TO_DUT, VI_RIPPLE_INVERTED));
    VERBOSE(VI.SetMeasureSamples(pins, 5));
    VERBOSE(VI.SetMeasureDelay(pins, 100e-6));
    VERBOSE(VI.SetMeasureFilter(pins, VI_FILTER_BYPASS, 20e3));
    VERBOSE(VI.SetInvalidMeasureValue(pins, 987.66e-6));
    VERBOSE(VI.ConnectDZ(pins, VI_MODE_LOCAL));
    VERBOSE(VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_LOW, 10.0e-6, 10.0e-6));
    VERBOSE(VI.EnableTransientDetect(pins));


    //using namespace SEG1::VIC;
    //using LTXC::VI100_SUP_LIB::constmin;
    //using LTXC::VI100_SUP_LIB::constmax;

    //int   const& gangFactor(vi100GangNum == 0 ? 1 : vi100GangNum);

    //// Ganging Configuration
    //// double constexpr notDefConfigV(Lower(VI100_DEF_FORCE_VRANGE    ));
    //// double const   notDefConfigI(Lower(defVector.forceIRange));
    //// This is no-op
    //// VI.SetConfig  (pins, notDefConfigV, notDefConfigI         );

    //// Connection
    //VI_CONNECT_PATH constexpr notDefConnectPath  (VI_TO_DUT    );
    //VI_CONNECT_MODE constexpr notDefConnectMode  (VI_MODE_REMOTE );
    //VI_CONNECT_MODE constexpr notDefConnectDZMode(VI_MODE_REMOTE );
    //VI_GATE_STATE   constexpr notDefGateOffState (VI_GATE_OFF_HIZ);
    //VI_GATE_STATE   constexpr notDefGateState  (VI_GATE_ON   );
    //VI_SWITCH_MODE  constexpr notDefSwitchMode   (VI_SWITCH_HOT  );
    //VI.SetSwitchMode(pins , notDefSwitchMode);
    //VI.Gate     (pins , notDefGateOffState );
    //VI.Gate     (pins , notDefGateState );
    //VI.Connect    (pins , notDefConnectPath,   notDefConnectMode);
    //VI.ConnectDZ  (pins , notDefConnectDZMode);
    //VI.Connect    (pins , notDefConnectPath,   notDefConnectMode);
    //VI.ConnectDZ  (pins , notDefConnectDZMode);

    //// Trigger
#if 0   //// FIXME: need to test trigger API's
    //double constexpr notDefMeasureTriggerDelay(Higher(VI100_DEF_MEASURE_TRIGGER_DELAY));
    //VI.SetMeasureTriggerDelay(pins, notDefMeasureTriggerDelay );
    //CONNECT_STATE constexpr notDefConnectState(CONNECT_ON);
    //VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START,   notDefSyncRef);
    //VI.ConnectMeasureTrigger(pins, VI_TRIGGER_STEP,  notDefSyncRef);
    //VI.ConnectSourceTrigger (pins, VI_TRIGGER_START,   notDefSyncRef);
    //VI.ConnectSourceTrigger (pins, VI_TRIGGER_STEP,  notDefSyncRef);
#endif
    //// Clamp
    //double const notDefClampIMax(VI100_DEF_CLAMPI_MAX - FI_REF_SET_VAL_LSB_arr[5]);
    //double const notDefClampIMin(VI100_DEF_CLAMPI_MIN + FV_REF_SET_VAL_LSB_arr[5]);
    //double const notDefClampVMax(VI100_DEF_CLAMPV_MAX - std::abs(VCL_REF_HI_LSB));
    //double const notDefClampVMin(VI100_DEF_CLAMPV_MIN + std::abs(VCL_REF_LO_LSB));
    //VI.SetMeasureIRange(pins, notDefClampIMax); // so that clampsI won't exceed Irange
    //VI.SetClampsI   (pins, notDefClampIMax, notDefClampIMin);
    //VI.SetClampsV   (pins, notDefClampVMax, notDefClampVMin);

    //// Ammeter and Load Compensation
    //// FIXME: need to test VI.SetDefaultBandwidth
    //bool         constexpr notDefAmmeterCompensationState(!VI100_DEF_AMMETERCOMPENSATION_STATE );
    //double         constexpr notDefBandwidth         (VI100_DEF_BANDWIDTH * 2        );
    //double         const   notDefCompensationVCload    (Higher(VI100_DEF_COMPENSATION_VCLOAD));
    //VI_COMPENSATION_TYPE constexpr notDefCompensationType    (VI_COMP_MIN_SETTLING_TIME      );
    //VI.SetAmmeterCompensation(pins, notDefAmmeterCompensationState);
    //VI.SetBandwidth      (pins, notDefBandwidth);
    //VI.SetBandwidthV     (pins, notDefCompensationType, notDefCompensationVCload);

#if TEST//_WAVEFORM // FIXME: Theses were deferred until Waveform sprint
    //// Waveform
    //double  constexpr notDefWaveformRange   (Lower (VI100_DEF_WAVEFORM_RANGE    ));
    //double  constexpr notDefWaveformSampleRate(Higher(VI100_DEF_WAVEFORM_SAMPLE_RATE));
    //VI.SetWaveformRange   (waveform, pins, notDefWaveformRange   );
    //VI.SetWaveformSampleRate(waveform, pins, notDefWaveformSampleRate);
#endif

#if TEST//_TRANSIENT // FIXME: Theses were deferred until Transient sprint
    //// Transient Detect
    //bool        constexpr notDefTransientEnable   (!VI100_DEF_TRANSIENT_ENABLE       );
    //double        constexpr notDefTransientHighLimit(Lower (VI100_DEF_TRANSIENT_HIGH_LIMIT));
    //double        constexpr notDefTransientLowLimit (Higher(VI100_DEF_TRANSIENT_LOW_LIMIT ));
    //VI_TRANSIENT_STATUS constexpr notDefTransientMode   (VI_TRANSIENT_TRIP_BOTH         );
    //VI_MEASURE_TYPE   constexpr notDefTransientType   (VI_MEASURE_I             );
    //if (notDefTransientEnable)
    //  VI.EnableTransientDetect(pins);
    //else
    //  VI.DisableTransientDetect(pins);
    //VI.SetTransientLimits(pins, notDefTransientType,    notDefTransientMode,      notDefTransientHighLimit, notDefTransientLowLimit);
#endif
    //// Force
    //double    const   notDefForceI   (FI_REF_SET_VAL_LSB_arr[5]                  );
    //double    const   notDefForceIRange(Higher(Higher(VI100_DEF_FORCE_IRANGE*gangFactor      )));
    //double    const   expNotDefForceIRange(PromoteToHardwareFCMIRange(notDefForceIRange, gangFactor ));
    //double    const   notDefForceV   (FV_REF_SET_VAL_LSB_arr[1]                  );
    //double    constexpr notDefForceVRange(Higher(Higher(VI100_DEF_FORCE_VRANGE)             ));
    //double    const   expForceVRange   (PromoteToHardwareForceVRange(notDefForceVRange)        );
    //VI_FORCE_TYPE constexpr notDefForceType  (VI_FORCE_I    );
    //VI.ForceV     (pins, notDefForceV   , notDefForceVRange );
    //VI.ForceI     (pins, notDefForceI   , notDefForceIRange );

    //// Measurement
    //double      const   notDefInvalidMeasValue(888.77e-3                );
    //double      constexpr notDefMeasDelay     (Higher(1e-06               ));
    //double      const   notDefMeasIRange    ( VI100_DEF_MEASURE_IRANGE / 10      );  // Needs to be a promoted value so check will pass.
    //double      constexpr notDefMeasVRange    (VI100_DEF_MEASURE_VRANGE / 4        );  // Needs to be a promoted value so check will pass.
    //unsigned    constexpr notDefMeasSamples   (Higher(VI100_DEF_MEASURE_SAMPLES     ));
    //unsigned    constexpr notDefSamplesAvgCount (Higher(VI100_DEF_SAMPLES_AVG_COUNT     ));
    //MEASURE_METHOD  constexpr notDefMeasMethod    (MEASURE_SERIAL               );
    //VI_MEASURE_MODE constexpr notDefMeasMode    (VI_MEASURE_SAMPLES             );
    //VI_MEASURE_TYPE constexpr notDefMeasType    (VI_MEASURE_I               );
    //VI.SetInvalidMeasureValue(pins, notDefInvalidMeasValue                         );
    //VI.SetMeasureDelay     (pins, notDefMeasDelay                            );
    //VI.SetMeasureVRange    (pins, notDefMeasVRange                           );
    //VI.SetMeasureMethod    (    notDefMeasMethod                           );
    //VI.ClearMeasurements   (pins);
    //VI.StartMeasure      (pins, notDefMeasType,     notDefMeasMode);
    //VI.SetMeasureSamples   (pins, notDefMeasSamples           );
    //VI.SetSamplesAverageCount(pins, notDefSamplesAvgCount         );
 
    //// Miscellaneous
    //bool       constexpr notDefAutoRailsState(!VI100_DEF_AUTO_RAILS_STATE );
    //double       const   notDefRailVmax    (Higher(VI100_DEF_CLAMPV_MAX));
    //double       const   notDefRailVmin    (Lower (VI100_DEF_CLAMPV_MIN));
    //double       constexpr notDefTimeout     (Higher(VI100_DEF_TIMEOUT   ));
    //VI_ACCURACY_MODE constexpr notDefAccuracyMode  (VI_ACCURACY_LOW       );
    //VI_RAILS_MODE  constexpr notDefRailsMode   (VI_RAILS_BALANCED       );
    //double       const   notDefRailsModeVmax (VI100_BALANCED_RAIL_VMAX  );
    //double       const   notDefRailsModeVmin (VI100_BALANCED_RAIL_VMIN  );

    //const RailsPower railsPower(notDefRailsModeVmax, notDefRailsModeVmin);
    //bool dummyValid(true);
    //double clampImaxLimit(constmin(railsPower.GetClampImaxQ1(expNotDefForceIRange, gangFactor, dummyValid), railsPower.GetClampImaxQ2(expNotDefForceIRange, notDefForceV, gangFactor, dummyValid)));
    //double clampIminLimit(constmax(railsPower.GetClampIminQ4(expNotDefForceIRange, notDefForceV, gangFactor, dummyValid), railsPower.GetClampIminQ3(expNotDefForceIRange, gangFactor, dummyValid)));

    //VI.SetAccuracy  (pins, notDefAccuracyMode );
    //VI.SetTimeout   (    notDefTimeout    );

    //VI.ForceV     (pins, notDefForceV,  notDefForceVRange);
    //// VI.SetRailsV  (pins, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN); // set rails back to defaults
    //if (VI.GetClampImax(pins) <= clampImaxLimit && VI.GetClampImin(pins) >= clampIminLimit){
    //  VI.SetRailsV  (pins, notDefRailVmax, notDefRailVmin, notDefRailsMode); // set rails by rail mode
    //}
    //VI.SetRailsV  (pins, notDefRailVmax, notDefRailVmin  ); // set rails

    //VI.ForceI     (pins, notDefForceI  , notDefForceIRange );
  }
}

// -----------------------------------------------------------------------------------
// Check Loadboard, Must be first test and cannot be by-passed
// -----------------------------------------------------------------------------------
TEST(TestAdapterBoardCheck)
{
  PrintTestName();
}

// -----------------------------------------------------------------------------------
// Must be second test and cannot be by-passed.
// -----------------------------------------------------------------------------------
TEST(TestInstrumentBoardInfo)
{
  PrintTestName();

  static int loopNo(0);
  loopNo += 1;
  std::cout << "\n###################### Loop " << std::setw(3) << loopNo << " ################################" << std::endl;
  if (1 == loopNo) {
    time_t timev;
    time(&timev);
    char time_buf[128];
    struct tm tmp;
    std::cout<< "Build: "<< ev_GetTargetName()<<"  Date: "<<asctime_r(localtime_r(&timev, &tmp), time_buf); // asctime_r terminates with \n.
    std::cout<<"Host: "<<SYS.GetTesterName()<<"  PinAllah hwType: "<<((isAllPinsFPVI(pinsAllah)) ? "FPVI" : "QFVI")<<std::endl;
    std::cout<<"TP: "<<SYS.GetProgramPath()<<SYS.GetProgramFileName()<<std::endl;

    if (!regBusForTraceMark) {
      utl_IPinML const iPinML(UTL_GetInternalPinML(pinsAllah));
      // TODO regBusForTraceMark points to last slot's RegisterBus
      for (Core::SlotRsrcIter slotItr(iPinML.GetFilteredTesterBusResource()); !slotItr.atEnd(); ++slotItr)
        regBusForTraceMark = slotItr.currRegisterBus();
    }
  }
}

// -----------------------------------------------------------------------------------
TEST(TestInitialize)
{
    PrintTestName();

    if (doNotRunHUT) {
        std::cout << "Skipping HUT run" << std::endl;
        return;
    }

    PinML testPins("PinAllah");

    StringS syncRefStart("SyncRef_gang0");
    bool useFakeTime(false);
    StringS waveform("MyWaveform");

    auto PreInitialize = [&](PinML const &pins){ SetNonDefaultsByAPIs(pins, syncRefStart, waveform); };
    auto Initialize    = [](PinML const &pins){ VI.Initialize(pins); };

    StartTest("TC.Init.1.1, Initialize from non-default state", testPins, useFakeTime, Initialize, PreInitialize);
    StartTest("TC.Init.1.2, Initialize from default state", testPins, useFakeTime, Initialize);
    //TODO: additional test cases by be nessesary in the future if the flow withing initilize changes.

    // Restore defaults
    VI.Initialize(testPins);
}

// -----------------------------------------------------------------------------------
TEST(TestConnection)
{
  PrintTestName();

  if (doNotRunHUT) {
      std::cout << "Skipping HUT run" << std::endl;
      return;
  }
  bool useFakeTime(false);

  PinML testPins;
  PinsStrategy pinsStrategy;
  pinsStrategy.getPinsFromStrategy(testPins);

  auto ConnectToDUTRemote = [](const PinML &pins){ VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE); };
  auto ConnectToDUTVM     = [](const PinML &pins){ VI.Connect(pins, VI_TO_DUT, VI_MODE_VM); };
  auto ConnectToDUTLocal  = [](const PinML &pins){ VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL); };
  auto ConnectDZLocal     = [](const PinML &pins){ VI.ConnectDZ(pins, VI_MODE_LOCAL); };
  auto ConnectDZRemote    = [](const PinML &pins){ VI.ConnectDZ(pins, VI_MODE_REMOTE); };
  auto Disconnect         = [](const PinML &pins){ VI.Disconnect(pins); };

  StartTest("TC.CD.1, Disconnect -> Connect VI_TO_DUT mode VI_MODE_REMOTE", testPins, useFakeTime, ConnectToDUTRemote, Disconnect);
  StartTest("TC.CD.2, Connect -> Disconnect from VI_MODE_REMOTE", testPins, useFakeTime, Disconnect, ConnectToDUTRemote);
  StartTest("TC.CD.3, Disconnect -> Connect VI_TO_DUT mode VI_MODE_VM", testPins, useFakeTime, ConnectToDUTVM, Disconnect);
  StartTest("TC.CD.4, Connect -> Disconnect from VI_MODE_VM", testPins, useFakeTime, Disconnect, ConnectToDUTVM);
  StartTest("TC.CD.5, Connect -> Connect from VI_TO_DUT to VI_TO_DUT VI_MODE_LOCAL No-Op", testPins, useFakeTime, ConnectToDUTLocal, ConnectToDUTLocal);
  StartTest("TC.CD.6, ConnectDZ -> ConnectDZ VI_from VI_MODE_LOCAL to VI_MODE_REMOTE", testPins, useFakeTime, ConnectDZRemote, ConnectDZLocal);
  StartTest("TC.CD.7, ConnectDZ -> ConnectDZ VI_MODE_REMOTE No-Op", testPins, useFakeTime, ConnectDZRemote, ConnectDZRemote); // Purposely redundant.
  StartTest("TC.CD.8, Disconnect -> Disconnect No-Op", testPins, useFakeTime, Disconnect, Disconnect);

  // Restore defaults
  VI.ConnectDZ(testPins, VI_MODE_LOCAL);
  VI.Disconnect(testPins);
}

// -----------------------------------------------------------------------------------
TEST(TestGate)
{
  PrintTestName();

  bool useFakeTime(false);

  int testNum(1);
  PinML testPins;
  for (auto const &gangStackConfig : gangStackConfigs) {
    PinsStrategy pinsStrategy;
    pinsStrategy.getPinsFromStrategy(testPins, gangStackConfig);

    auto GateOffLoz = [](PinML const &pins){ VI.Gate(pins, VI_GATE_OFF_LOZ); };
    auto GateOffHiz = [](PinML const &pins){ VI.Gate(pins, VI_GATE_OFF_HIZ); };
    auto GateOn     = [](PinML const &pins){ VI.Gate(pins, VI_GATE_ON); };

    std::ostringstream title;
    title << "TC.G." << testNum << ".1: GATE_OFF_LOZ -> VI_GATE_ON" << gangStackConfig;
    StartTest(title.str(), testPins, useFakeTime, GateOn, GateOffLoz);

    title.str("");
    title << "TC.G." << testNum << ".2: GATE_ON -> VI_GATE_OFF_LOZ" << gangStackConfig;
    StartTest(title.str(), testPins, useFakeTime, GateOffLoz, GateOn);

    title.str("");
    title << "TC.G." << testNum << ".3: GATE_OFF_LOZ -> VI_GATE_OFF_HIZ" << gangStackConfig;
    StartTest(title.str(), testPins, useFakeTime, GateOffHiz, GateOffLoz);

    title.str("");
    title << "TC.G." << testNum << ".4: GATE_OFF_HIZ -> VI_GATE_ON" << gangStackConfig;
    StartTest(title.str(), testPins, useFakeTime, GateOn, GateOffHiz);

    title.str("");
    title << "TC.G." << testNum << ".5: GATE_ON -> VI_GATE_OFF_HIZ" << gangStackConfig;
    StartTest(title.str(), testPins, useFakeTime, GateOffHiz, GateOn);

    title.str("");
    title << "TC.G." << testNum << ".6: GATE_OFF_HIZ -> VI_GATE_OFF_LOZ" << gangStackConfig;
    StartTest(title.str(), testPins, useFakeTime, GateOffLoz, GateOffHiz);

    title.str("");
    title << "TC.G." << testNum << ".7: GATE_OFF_LOZ -> VI_GATE_OFF_LOZ No-Op" << gangStackConfig;
    StartTest(title.str(), testPins, useFakeTime, GateOffLoz, GateOffLoz);
    
    ++testNum;
    // Restore defaults
    VI.Gate(testPins, VI_GATE_OFF_LOZ);
  }
}

// -----------------------------------------------------------------------------------
TEST(TestClamps)
{
  PrintTestName();

  if (doNotRunHUT) {
    std::cout << "Skipping HUT run" << std::endl;
    return;
  }

  bool useFakeTime(false);
  PinML testPins("PinAllah");

  // ClampsI
  auto SetClampsIDefault                 = [&](PinML const &pins){ VI.SetClampsI(pins, FPVI_CURRENT_MAX, FPVI_CURRENT_MIN); };
  auto SetClampsIMinSpan                 = [&](PinML const &pins){ VI.SetClampsI(pins, FPVI_CI_LSB, 0); };
  auto SetClampsIHalfDefault             = [&](PinML const &pins){ VI.SetClampsI(pins, FPVI_CURRENT_MAX/2, FPVI_CURRENT_MIN/2); };
  auto SetClampsIDefaultAndGateOn        = [&](PinML const &pins){ VI.SetClampsI(pins, FPVI_CURRENT_MAX, FPVI_CURRENT_MIN);
                                                                   VI.Gate(pins, VI_GATE_ON);
                                                                   VI.ForceV(pins, 0.0, 0.0); };
  auto SetClampsIMinSpanAndGateOn        = [&](PinML const &pins){ VI.SetClampsI(pins, FPVI_CI_LSB, 0);
                                                                   VI.Gate(pins, VI_GATE_ON); };
  auto SetClampsIDefaultAndGateOnAndFI0  = [&](PinML const &pins){ VI.SetClampsI(pins, FPVI_CURRENT_MAX, FPVI_CURRENT_MIN);
                                                                   VI.Gate(pins, VI_GATE_ON); 
                                                                   VI.ForceI(pins, 0, 0.005); };
  auto SetClampsIDefaultAndGateOffHiz    = [&](PinML const &pins){ VI.SetClampsI(pins, FPVI_CURRENT_MAX, FPVI_CURRENT_MIN);
                                                                   VI.Gate(pins, VI_GATE_OFF_HIZ); };
  // ClampsV
  auto SetClampsVDefault                 = [&](PinML const &pins){ VI.SetClampsV(pins, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF); };
  auto SetClampsVMinSpan                 = [&](PinML const &pins){ VI.SetClampsV(pins, FPVI_CV_LSB, 0); };
  auto SetClampsVMaxSpan                 = [&](PinML const &pins){ VI.SetClampsV(pins, 1.5, -1.5); };
  auto SetClampsVHalfDefault             = [&](PinML const &pins){ VI.SetClampsV(pins, FPVI_CV_MAX_DEF/2, FPVI_CV_MIN_DEF/2); };
  auto SetClampsVDefaultAndGateOnAndFI0  = [&](PinML const &pins){ VI.SetClampsV(pins, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF);
                                                                   VI.Gate(pins, VI_GATE_ON); 
                                                                   VI.ForceI(pins, 0, 0.005); };
  auto SetClampsVMinSpanAndGateOnAndFI0  = [&](PinML const &pins){ VI.SetClampsV(pins, FPVI_CV_LSB, 0);
                                                                   VI.Gate(pins, VI_GATE_ON); 
                                                                   VI.ForceI(pins, 0, 0.005); };
  auto SetClampsVDefaultAndGateOnAndFV0  = [&](PinML const &pins){ VI.SetClampsV(pins, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF);
                                                                   VI.Gate(pins, VI_GATE_ON);
                                                                   VI.ForceV(pins, 0.0, 0.0); };
  auto SetClampsVDefaultAndGateOffHiz    = [&](PinML const &pins){ VI.SetClampsV(pins, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF);
                                                                   VI.Gate(pins, VI_GATE_OFF_HIZ); };
  int testNum(1);
  for (auto const &gangStackConfig : gangStackConfigs) {
    PinsStrategy pinsStrategy;
    pinsStrategy.getPinsFromStrategy(testPins, gangStackConfig);

    // Restore defaults for ClampsV
    VI.SetClampsV(testPins, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF);
    
    std::ostringstream title;
    title << "TC.C." << testNum << ".1: SetClampsI: Default+GateOn -> MinSpan" << gangStackConfig;
    // [1] From default + gate on state; set Iclamps to min span 
    StartTest(title.str(), testPins, useFakeTime, SetClampsIMinSpan, SetClampsIDefaultAndGateOn);

    title.str("");
    title << "TC.C." << testNum << ".2: SetClampsI: MinSpan+GateOn -> MaxSpan" << gangStackConfig;
    // [2] From default + gate on state + Iclamps @ min span; set Iclamps to max span
    StartTest(title.str().c_str(), testPins, useFakeTime, SetClampsIDefault, SetClampsIMinSpanAndGateOn);

    title.str("");
    title << "TC.C." << testNum << ".3: SetClampsI: Default -> Default No-Op" << gangStackConfig;
    // [3] SetClampsI No-Op: From default; set Iclamps to defaults
    StartTest(title.str(), testPins, useFakeTime, SetClampsIDefault, SetClampsIDefault);

    title.str("");
    title << "TC.C." << testNum << ".4: SetClampsI: Default+GateOn+FI=0 -> Default/2 HW No-Op" << gangStackConfig;
    // [4] SetClampsI HW No-Op; From default + gate on + FI=0 mode; set Iclamps to defaults/2
    StartTest(title.str(), testPins, useFakeTime, SetClampsIHalfDefault, SetClampsIDefaultAndGateOnAndFI0);

    // [5] From default + gate off HiZ; set Iclamps to defaults/2
    {
      title.str("");
      title << "TC.C." << testNum << ".5: SetClampsI: Default+GateOffHiz -> Default/2" << gangStackConfig;
      // ActiveSettleDisableRestore activeSettleDisableRestore(testPins);
      VI.ForceV(testPins, FPVI_FV_DEF, FPVI_FVRANGE_DEF); // TC.C.1.5 should in FV mode
      VI.SetClampsV(testPins, FPVI_CV_LSB, -FPVI_CV_LSB);  // in FI, voltmeter mode or gate off Hiz, the vclamps should be within mvrange, otherwise an error with be reported
      StartTest(title.str(), testPins, useFakeTime, SetClampsIHalfDefault, SetClampsIDefaultAndGateOffHiz);
    }

    // Restore defaults for ClampsI
    VI.SetClampsI(testPins, FPVI_CURRENT_MAX, FPVI_CURRENT_MIN);
    VI.Gate(testPins, VI_GATE_OFF_LOZ);
    testNum++;

    VI.SetMeasureVRange(testPins, FPVI_CV_MAX_DEF); // in FI, voltmeter mode or gate off Hiz, the vclamps should be within mvrange, otherwise an error with be reported

    title.str("");
    title << "TC.C." << testNum << ".1: SetClampsV: Default+GateOn+FI=0 -> MinSpan " << gangStackConfig;
    // [1] From default + gate on + FI=0 mode; set Vclamps to min span
    StartTest(title.str(), testPins, useFakeTime, SetClampsVMinSpan, SetClampsVDefaultAndGateOnAndFI0);

    title.str("");
    title << "TC.C." << testNum << ".2: SetClampsV: MinSpan+GateOn+FI=0 -> MaxSpan " << gangStackConfig;
    // [2] From default + gate on + FI=0 mode + Vclamps @ min span; set Vclamps to max span
    StartTest(title.str(), testPins, useFakeTime, SetClampsVMaxSpan, SetClampsVMinSpanAndGateOnAndFI0);

    title.str("");
    title << "TC.C." << testNum << ".3: SetClampsV: Default+GateOn+FI=0 -> Default No-Op " << gangStackConfig;
    // [3] SetClampsV No-Op: From default + gate on + FI=0 mode; set Vclamps to defaults
    StartTest(title.str(), testPins, useFakeTime, SetClampsVDefault, SetClampsVDefaultAndGateOnAndFI0);

    title.str("");
    title << "TC.C." << testNum << ".4: SetClampsV: Default+GateOn -> Default/2 HW No-Op " << gangStackConfig;
    // [4] SetClampsV HW No-Op: From default + gate on; set Vclamps to defaults/2
    StartTest(title.str(), testPins, useFakeTime, SetClampsVHalfDefault, SetClampsVDefaultAndGateOnAndFV0);

    title.str("");
    title << "TC.C." << testNum << ".5: SetClampsV: Default+GateOffHiz -> Default/2 " << gangStackConfig;
    // [5] From default + gate off HiZ; set Vclamps to defaults/2
    VI.ForceI(testPins, FPVI_FI_DEF, FPVI_IRANGE_DEF); // TC.C.2.5 should in FI mode
    StartTest(title.str(), testPins, useFakeTime, SetClampsVHalfDefault, SetClampsVDefaultAndGateOffHiz);
    
    // Restore defaults for ClampsV
    VI.SetClampsV(testPins, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF);
    VI.Gate(testPins, VI_GATE_OFF_LOZ);
    ++testNum;
  }
}

TEST(TestForce)
{
  PrintTestName();

  auto ForceVDefault = [](PinML const &pins) { VI.ForceV(pins, FPVI_FV_DEF); };
  auto ForceV2_5V = [](PinML const &pins) { VI.ForceV(pins, 2.5); };
  auto ForceV2_5VandVrng5V = [](PinML const &pins) { VI.ForceV(pins, 2.5, 5.0); };
  auto ForceV7_5VandVrng10V = [](PinML const &pins) { VI.ForceV(pins, 7.5, 10.0); };
  auto ForceV2_5VandIClampMax0P5A = [](PinML const &pins) { VI.Force(pins, VI_FORCE_V, 2.5, 2.5, 0.5); };
  auto ForceV2_5VandIClampMax5A = [](PinML const &pins) { VI.Force(pins, VI_FORCE_V, 2.5, 2.5, 5.0); };
  auto ForceV2_5VandIClamp0P5A = [](PinML const &pins) { VI.Force(pins, VI_FORCE_V, 2.5, 2.5, 0.5, -0.5); };
  auto ForceV2_5VandIClampMin0P1A = [](PinML const &pins) { VI.Force(pins, VI_FORCE_V, 2.5, 2.5, 0.5, -0.1); };
  auto RailsVAutoandBalanced = [](PinML const &pins) { VI.SetRailsV(pins, 0, 0, VI_RAILS_BALANCED); VI.EnableAutomaticRails(pins); TIME.Wait(0.5);};
  auto ForceV45V = [](PinML const &pins) { VI.ForceV(pins, 45); };

  auto ForceIDefault = [](PinML const &pins) { VI.Force(pins, VI_FORCE_I, FPVI_FI_DEF, FPVI_FI_DEF, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF); };

  PinML testPins;
  int testNum(1);
  for (auto const &gangStackConfig : gangStackConfigs) {
    PinsStrategy pinsStrategy;
    pinsStrategy.getPinsFromStrategy(testPins, gangStackConfig);

    // Pre setup
    VERBOSE(VI.ForceV(testPins, FPVI_FV_DEF));
    VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL));
    VERBOSE(VI.Gate(testPins, VI_GATE_ON));

    std::ostringstream title;
    title << "TC.F." << testNum << ".1: ForceV -> No-Op " << gangStackConfig;
    StartTest(title.str(), testPins, false, ForceVDefault);
    title.str("");
    title << "TC.F." << testNum << ".2, ForceV -> ForceV change force value " << gangStackConfig;
    StartTest(title.str(), testPins, false, ForceV2_5V, ForceVDefault);
    title.str("");
    title << "TC.F." << testNum << ".3, ForceV -> ForceV change force range " << gangStackConfig;
    StartTest(title.str(), testPins, false, ForceV2_5VandVrng5V, ForceV2_5V);
    title.str("");
    title << "TC.F." << testNum << ".4, ForceV -> ForceV change force value & range " << gangStackConfig;
    StartTest(title.str(), testPins, false, ForceV7_5VandVrng10V, ForceV2_5VandVrng5V);
    title.str("");
    title << "TC.F." << testNum << ".5, ForceV -> ForceVandRange No-Op " << gangStackConfig;
    StartTest(title.str(), testPins, false, ForceV7_5VandVrng10V);

    ForceV2_5VandIClampMax0P5A(testPins);
    title.str("");
    title << "TC.FV." << testNum << ".6, ForceV -> ForceV change iClampMax " << gangStackConfig;
    StartTest(title.str(), testPins, false, ForceV2_5VandIClampMax5A, ForceV2_5VandIClampMax0P5A);
    title.str("");
    title << "TC.FV." << testNum << ".7, ForceV -> ForceV change iClamps " << gangStackConfig;
    StartTest(title.str(), testPins, false, ForceV2_5VandIClamp0P5A, ForceV2_5VandIClampMax5A);
    title.str("");
    title << "TC.FV." << testNum << ".8, ForceV -> ForceV change iClampMin " << gangStackConfig;
    StartTest(title.str(), testPins, false, ForceV2_5VandIClampMin0P1A, ForceV2_5VandIClamp0P5A);
    title.str("");
    title << "TC.FV." << testNum << ".9, ForceV -> ForceV changes rails mode " << gangStackConfig;
    StartTest(title.str(), testPins, false, ForceV45V, RailsVAutoandBalanced, RailsVAutoandBalanced);
    title.str("");
    title << "TC.FV." << testNum << ".10, ForceI -> ForceV " << gangStackConfig;
    StartTest(title.str(), testPins, false, ForceVDefault, ForceIDefault);

    // restore to default
    VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
    VERBOSE(VI.Disconnect(testPins));
    VERBOSE(VI.ForceV(testPins, FPVI_FV_DEF));

    ++testNum;
  }
}

TEST(TestDCTEST)
{
  PrintTestName();

  PinML testPins;
  auto GetHighLimits = [](PinML const &pins) { DCTEST.GetHighLimits(pins); };
  auto GetLowLimits = [](PinML const &pins) { DCTEST.GetLowLimits(pins); };
  auto GetInfo = [](PinML const &pins) { DCTEST.GetInfo(pins); };
  auto FirstSetup = [](PinML const &pins) { DCTEST.Setup(pins, VI_FORCE_V, 1.0, 60.0, VI_MEASURE_V, 1.0, 10e-6, -10e-6, 10e-6, -10e-6); };
  auto ExistingSetup = [](PinML const &pins) { DCTEST.Setup(pins, VI_FORCE_I, 10e-6, 10e-3, VI_MEASURE_V, 1.0, 1.0, -1.0, 1.0, -1.0); };
  auto InitMeasure = [](PinML const &pins) { VI.InitializeMeasure(pins); };

  // lambda to print each test separately for TTR Excel sheet
  auto StartDCTest = [](std::string const &description, TTRTestTarget const &target, TTRSetup const &preSetup = emptySetup) {
    PinML testPins;
    int testNum(1);
    for (auto const &gangStackConfig : gangStackConfigs) {
      PinsStrategy pinsStrategy;
      pinsStrategy.getPinsFromStrategy(testPins, gangStackConfig);
      std::ostringstream title;
      title << "TD.DCT." << testNum++ << description << gangStackConfig;
      StartTest(title.str(), testPins, false, target, preSetup);
    }
  };

  // DCTEST.Setup() must occur first for there to be an existing setup for other DCTEST APIs
  StartDCTest(".1: DCTEST.Setup() push_back new pin group setup", FirstSetup);
  StartDCTest(".2: DCTEST.Setup() reuse existing pin group setup", ExistingSetup);
  StartDCTest(".3: DCTEST.GetHighLimits()", GetHighLimits);
  StartDCTest(".4: DCTEST.GetLowLimits()", GetLowLimits);
  StartDCTest(".5: DCTEST.GetInfo()", GetInfo);

  // need to define resultsM1D inside for-loop for ganged testPins from PinsStrategy
  int testNum(1);
  std::ostringstream title;
  for (auto const &gangStackConfig : gangStackConfigs) {
    PinsStrategy pinsStrategy;
    pinsStrategy.getPinsFromStrategy(testPins, gangStackConfig);

    FloatM1D resultsM1D(testPins.GetNumPins(), 0.0);
    FloatM1D resultsFVMVNoConnM1D;
    FloatM1D resultsFIMVNoConnM1D;
    FloatM1D resultsFVMVConnDiscM1D;
    FloatM1D resultsFIMVConnDiscM1D;
    auto MeasureParallel = [&](PinML const &pins) { DCTEST.Measure(pins, MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 10e-6, 10e-6, 10, resultsM1D, floatM1Dvoid); };
    auto MeasureSerial = [&](PinML const &pins) { DCTEST.Measure(pins, MEASURE_SERIAL, OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 10e-6, 10e-6, 10, resultsM1D, floatM1Dvoid); };
    auto MeasureFVMVNoConn = [&](PinML const &pins) {
      // DCTEST.Measure(Pins,  ForceType, ForceValue, ForceRange, ClampMaxValue, ClampMinValue,  MeasureType, MeasureRange, Samples, SettlingDelay,      Sequence,              Results, SimulatedValue);
         DCTEST.Measure(pins, VI_FORCE_V,        1.0,       60.0,         10e-6,        -10e-6, VI_MEASURE_V,          1.0,       1,         10e-6, VI_NO_CONNECT, resultsFVMVNoConnM1D,     floatMvoid);
    };
    auto postMeasureFVMVNoConn = [&](PinML const &pins) {
      resultsFVMVNoConnM1D = FloatM1D();
    };
    auto MeasureFIMVNoConn = [&](PinML const &pins) {
      // DCTEST.Measure(Pins,  ForceType, ForceValue, ForceRange, ClampMaxValue, ClampMinValue,  MeasureType, MeasureRange, Samples, SettlingDelay,      Sequence,              Results, SimulatedValue);
         DCTEST.Measure(pins, VI_FORCE_I,      10e-6,      10e-3,           1.0,          -1.0, VI_MEASURE_V,          1.0,       1,         10e-6, VI_NO_CONNECT, resultsFIMVNoConnM1D,     floatMvoid);
    };
    auto postMeasureFIMVNoConn = [&](PinML const &pins) {
      resultsFIMVNoConnM1D = FloatM1D();
    };
    auto MeasureFVMVConnDisc = [&](PinML const &pins) {
      // DCTEST.Measure(Pins,  ForceType, ForceValue, ForceRange, ClampMaxValue, ClampMinValue,  MeasureType, MeasureRange, Samples, SettlingDelay,                  Sequence,                Results, SimulatedValue);
         DCTEST.Measure(pins, VI_FORCE_V,        1.0,       60.0,         10e-6,        -10e-6, VI_MEASURE_V,          1.0,       1,         10e-6, VI_CONNECT_AND_DISCONNECT, resultsFVMVConnDiscM1D,      floatMvoid);
    };
    auto postMeasureFVMVConnDisc = [&](PinML const &pins) {
      resultsFVMVConnDiscM1D = FloatM1D();
    };
    auto MeasureFIMVConnDisc = [&](PinML const &pins) {
      // DCTEST.Measure(Pins,  ForceType, ForceValue, ForceRange, ClampMaxValue, ClampMinValue,  MeasureType, MeasureRange, Samples, SettlingDelay,                  Sequence,                Results, SimulatedValue);
         DCTEST.Measure(pins, VI_FORCE_I,      10e-6,      10e-3,           1.0,          -1.0, VI_MEASURE_V,          1.0,       1,         10e-6, VI_CONNECT_AND_DISCONNECT, resultsFIMVConnDiscM1D,     floatMvoid);
    };
    auto postMeasureFIMVConnDisc = [&](PinML const &pins) {
      resultsFIMVConnDiscM1D = FloatM1D();
    };

    title.str(""); title << "TC.DCT." << testNum << ".6: DCTEST.Measure() MEASURE_SERIAL" << gangStackConfig;
    StartTest(title.str(), testPins, false, MeasureSerial, InitMeasure);
    title.str(""); title << "TC.DCT." << testNum << ".7: DCTEST.Measure() MEASURE_PARALLEL" << gangStackConfig;
    StartTest(title.str(), testPins, false, MeasureParallel, InitMeasure);
    title.str(""); title << "TC.DCT." << testNum << ".8: DCTEST.Measure() c-type FVMV, VI_NO_CONNECT" << gangStackConfig;
    StartTest(title.str(), testPins, false, MeasureFVMVNoConn, InitMeasure, postMeasureFVMVNoConn);
    title.str(""); title << "TC.DCT." << testNum << ".9: DCTEST.Measure() c-type FIMV, VI_NO_CONNECT" << gangStackConfig;
    StartTest(title.str(), testPins, false, MeasureFIMVNoConn, InitMeasure, postMeasureFIMVNoConn);

    VERBOSE(VI.Disconnect(testPins));
    title.str(""); title << "TC.DCT." << testNum << ".10: DCTEST.Measure() c-type FVMV, VI_CONNECT_AND_DISCONNECT" << gangStackConfig;
    StartTest(title.str(), testPins, false, MeasureFVMVConnDisc, InitMeasure, postMeasureFVMVConnDisc);
    title.str(""); title << "TC.DCT." << testNum << ".11: DCTEST.Measure() c-type FIMV, VI_CONNECT_AND_DISCONNECT" << gangStackConfig;
    StartTest(title.str(), testPins, false, MeasureFIMVConnDisc, InitMeasure, postMeasureFIMVConnDisc);
    testNum++;
  }
}

TEST(TestForceI)
{
  PrintTestName();

  auto ForceIDefault = [](PinML const &pins) { VI.Force(pins, VI_FORCE_I, FPVI_FI_DEF, FPVI_FI_DEF, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF); };
  auto ForceI3mA = [](PinML const &pins) { VI.ForceI(pins, 3e-3); };
  auto ForceI1A = [](PinML const &pins) { VI.ForceI(pins, 1); };
  auto ForceI3mAIrng5mA = [](PinML const &pins) { VI.ForceI(pins, 3e-3, 5e-3); };
  auto ForceI6mAIrng50mA = [](PinML const &pins) { VI.ForceI(pins, 6e-3, 50e-3); };
  auto ForceI3mAVClampMax5V = [](PinML const &pins) { VI.Force(pins, VI_FORCE_I, 3e-3, 3e-3, 5.0);};
  auto ForceI3mAVClampMax10V = [](PinML const &pins) { VI.Force(pins, VI_FORCE_I, 3e-3, 3e-3, 10.0); };
  auto ForceI3mAVClamp5V = [](PinML const &pins) { VI.Force(pins, VI_FORCE_I, 3e-3, 3e-3, 5.0, -5.0); };
  auto ForceI3mAVClampMin3V = [](PinML const &pins) { VI.Force(pins, VI_FORCE_I, 3e-3, 3e-3, 5.0, -3.0); };
  auto ForceI3mAVClampMax45VMin1 = [](PinML const &pins) { VI.Force(pins, VI_FORCE_I, 3e-3, 3e-3, 45.0, -1.0); };
  auto RailsVAutoandBalanced = [](PinML const &pins) { VI.SetRailsV(pins, 0, 0, VI_RAILS_BALANCED); VI.EnableAutomaticRails(pins); TIME.Wait(0.5); };
  auto ForceVDefault = [](PinML const &pins) { VI.ForceV(pins, FPVI_FV_DEF); };

  PinML testPins;
  int testNum(1);
  for (auto const &gangStackConfig : gangStackConfigs) {
    PinsStrategy pinsStrategy;
    pinsStrategy.getPinsFromStrategy(testPins, gangStackConfig);
    // Pre setup
    ForceIDefault(testPins);
    VERBOSE(VI.Gate(testPins, VI_GATE_ON));

//enableSimTrace = true;
    std::ostringstream title;
    title << "TC.F." << testNum << ".1: ForceI -> No-Op " << gangStackConfig;
    StartTest(title.str(), testPins, false, ForceI3mA, ForceI3mA);
    title.str("");
    title << "TC.F." << testNum << ".2: ForceI -> ForceI change force value " << gangStackConfig;
    StartTest(title.str(), testPins, false, ForceI1A, ForceIDefault);
    title.str("");
    title << "TC.F." << testNum << ".3: ForceI -> ForceI change force range " << gangStackConfig;
    StartTest(title.str(), testPins, false, ForceI3mAIrng5mA, ForceI3mA);
    title.str("");
    title << "TC.F." << testNum << ".4: ForceI -> ForceI change force value & range " << gangStackConfig;
    StartTest(title.str(), testPins, false, ForceI6mAIrng50mA, ForceI3mAIrng5mA);
    title.str("");
    title << "TC.F." << testNum << ".5: ForceI -> ForceIandRange No-Op " << gangStackConfig;
    StartTest(title.str(), testPins, false, ForceI3mAIrng5mA, ForceI3mAIrng5mA);

    title.str("");
    title << "TC.F." << testNum << ".6: ForceI -> ForceI change vClampMax " << gangStackConfig;
    StartTest(title.str(), testPins, false, ForceI3mAVClampMax10V, ForceI3mAVClampMax5V);
    title.str("");
    title << "TC.F." << testNum << ".7: ForceI -> ForceI change vClamps " << gangStackConfig;
    StartTest(title.str(), testPins, false, ForceI3mAVClamp5V, ForceI3mAVClampMax10V);
    title.str("");
    title << "TC.F." << testNum << ".8: ForceI -> ForceI change vClampMin " << gangStackConfig;
    StartTest(title.str(), testPins, false, ForceI3mAVClampMin3V, ForceI3mAVClamp5V);
    title.str("");
    title << "TC.F." << testNum << ".9: ForceI -> ForceI changes rails mode " << gangStackConfig;
    StartTest(title.str(), testPins, false, ForceI3mAVClampMax45VMin1, RailsVAutoandBalanced, RailsVAutoandBalanced);
    title.str("");
    title << "TC.F." << testNum << ".10: ForceV -> ForceI " << gangStackConfig;
    StartTest(title.str(), testPins, false, ForceI3mA, ForceVDefault);

#ifdef DEBUG
    if (isAllPinsFPVI(testPins)) { // debug: is readback last set values correct?
      Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
      utl_IPinML const iPinML(UTL_GetInternalPinML(testPins));
      for (Core::RsrcItemIter rItr(iPinML.GetFilteredTesterBusResource()); !rItr.atEnd(); ++rItr) {
        reg.setResource(*rItr);
        reg.write(CH_CSR2, CH_CSR2_R1_R0_WE); // rd clamp neg
        unsigned const cmin((reg.read(CH_CDAC) & CH_CDAC_C_DATA) >> CH_CDAC_C_DATA_OFFSET);
        reg.write(CH_CSR2, CH_CSR2_R1_R0_WE | (CH_CSR2_R1_R0 & (2 << CH_CSR2_R1_R0_OFFSET))); // rd clamp pos
        unsigned const cmax((reg.read(CH_CDAC) & CH_CDAC_C_DATA) >> CH_CDAC_C_DATA_OFFSET);
        unsigned const fmode(reg.read(CH_FMODE));
        reg.read(CH_FDAC);
        std::ostringstream stm;
        stm<<"readback, rsrc,"<<(*rItr)<<", cmin,0x"<<std::hex<<cmin<<", cmax,0x"<<cmax<<std::dec<<", fmode_frng,"<<((fmode & CH_FMODE_F_RANGE) >> CH_FMODE_F_RANGE_OFFSET)<<", fmode_irng,"<<((fmode & CH_FMODE_I_RANGE) >> CH_FMODE_I_RANGE_OFFSET)<<std::endl;
        //regBusForTraceMark->tracerMark(stm.str());
        //Cosmos::AutoLog log;
        //log << "TraceMark: " << stm.str() << std::endl;
        std::cout << stm.str();
      }
    }
#endif
//enableSimTrace = false;

    // restore to default
    VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
    VERBOSE(VI.ForceV(testPins, FPVI_FV_DEF));

    testNum++;
  }
}

TEST(TestMeasureMisc)
{
    PrintTestName();

    if (doNotRunHUT) {
        std::cout << "Skipping HUT run" << std::endl;
        return;
    }

    PinML testPins("PinAllah");
    int numPins(testPins.GetNumPins());
    const bool useFakeTime(false);
    const unsigned samples(useFakeTime ? 1 : 4);
    const double measDelay(3.33e-6);

    VI.SetTimeout(FPVI_TIMEOUT_DEF);
    VI.InitializeMeasure(testPins);

    auto MeasureVAverage = [&] (const PinML &pins) {
      FloatM1D resultsM1D(pins.GetNumPins(), 0.0);
      VI.InitializeMeasure(pins);
      VI.Gate(pins, VI_GATE_ON);
      VI.SetTimeout(samples * measDelay);
      VI.SetMeasureSamples(pins, samples);
      VI.SetMeasureDelay(pins, measDelay);
      VI.MeasureVAverage(pins, resultsM1D, static_cast<FloatM1D>(UTL_VOID));
    };
    auto MeasureIAverage = [&] (const PinML &pins) {
      FloatM1D resultsM1D(pins.GetNumPins(), 0.0);
      VI.InitializeMeasure(pins);
      VI.Gate(pins, VI_GATE_ON);
      VI.SetTimeout(samples * measDelay);
      VI.SetMeasureSamples(pins, samples);
      VI.SetMeasureDelay(pins, measDelay);
      VI.MeasureIAverage(pins, resultsM1D, static_cast<FloatM1D>(UTL_VOID));
    };
    auto MeasureVSamples = [&] (const PinML &pins) {
      FloatM2D resultsM2D(pins.GetNumPins(), samples, 0.0);
      VI.InitializeMeasure(pins);
      VI.Gate(pins, VI_GATE_ON);
      VI.SetTimeout(samples * measDelay);
      VI.SetMeasureSamples(pins, samples);
      VI.SetMeasureDelay(pins, measDelay);
      VI.MeasureVSamples(pins, resultsM2D, static_cast<FloatM1D>(UTL_VOID));
    };
    auto MeasureISamples = [&] (const PinML &pins) {
      FloatM2D resultsM2D(pins.GetNumPins(), samples, 0.0);
      VI.InitializeMeasure(pins);
      VI.Gate(pins, VI_GATE_ON);
      VI.SetTimeout(samples * measDelay);
      VI.SetMeasureSamples(pins, samples);
      VI.SetMeasureDelay(pins, measDelay);
      VI.MeasureISamples(pins, resultsM2D, static_cast<FloatM1D>(UTL_VOID));
    };
    auto ClearMeasurement  = [](const PinML &pins){ VI.ClearMeasurements(pins); };
    auto InitializeMeasure = [](const PinML &pins){ VI.InitializeMeasure(pins); };

    // No-op: From default
    StartTest("TC.MM.1.1, ClearMeasurement -> No-op", testPins, useFakeTime, ClearMeasurement);
    StartTest("TC.MM.1.2, MeasureVAverage -> ClearMeasurement", testPins, useFakeTime, ClearMeasurement, MeasureVAverage);
    StartTest("TC.MM.1.3, MeasureIAverage -> ClearMeasurement", testPins, useFakeTime, ClearMeasurement, MeasureIAverage);
    StartTest("TC.MM.1.4, MeasureVSamples -> ClearMeasurement", testPins, useFakeTime, ClearMeasurement, MeasureVSamples);
    StartTest("TC.MM.1.5, MeasureISamples -> ClearMeasurement", testPins, useFakeTime, ClearMeasurement, MeasureISamples);

#if 0 // TODO: enable when VI.StarMeasure implemented
    // Abort active SE measure
    VI.SetTimeout(10e-6);  // Very quick timeout for presetup StartMeasure.
    StartTest("TC.MM.1.6, ClearMeasurement -> Abort active SE measure", testPins, useFakeTime, ClearMeasurement, NotWaitStartMeasure);
    VI.SetTimeout(FPVI_TIMEOUT_DEF);  // Back to timeout for this test..

    // After SE measure complete
    StartTest("TC.MM.1.7, ClearMeasurement -> After SE measure complete", testPins, useFakeTime, ClearMeasurement, WaitStartMeasure);
#endif

    // TODO: enable when trigger implemented
    // StartTest("TC.MM.1.4, ClearMeasurement -> After measure trigger error", testPins, useFakeTime, ClearMeasurement, MeasureTriggerError, MeasureTriggerDisconnect);

    // No-op: From default
    StartTest("TC.MM.2.1, InitializeMeasure -> No-op", testPins, useFakeTime, InitializeMeasure);
    StartTest("TC.MM.2.2, MeasureVAverage -> InitializeMeasure", testPins, useFakeTime, InitializeMeasure, MeasureVAverage);
    StartTest("TC.MM.2.3, MeasureIAverage -> InitializeMeasure", testPins, useFakeTime, InitializeMeasure, MeasureIAverage);
    StartTest("TC.MM.2.4, MeasureVSamples -> InitializeMeasure", testPins, useFakeTime, InitializeMeasure, MeasureVSamples);
    StartTest("TC.MM.2.5, MeasureISamples -> InitializeMeasure", testPins, useFakeTime, InitializeMeasure, MeasureISamples);

#if 0 // TODO: enable when VI.StarMeasure implemented
    // Abort active SE measure
    VI.SetTimeout(10e-6);  // Very quick timeout for presetup StartMeasure.
    StartTest("TC.MM.2.6, InitializeMeasure -> Abort active SE measure", testPins, useFakeTime, InitializeMeasure, NotWaitStartMeasure);
    VI.SetTimeout(FPVI_TIMEOUT_DEF);  // Back to timeout for this test..

    // After SE measure complete
    StartTest("TC.MM.2.7, InitializeMeasure -> After SE measure complete", testPins, useFakeTime, InitializeMeasure, WaitStartMeasure);
#endif

    // TODO: enable when trigger implemented
    // StartTest("TC.Meas.2.4, InitializeMeasure -> After measure trigger error", testPins, useFakeTime, InitializeMeasure, MeasureTriggerError, MeasureTriggerDisconnect);

    // Restore defaults
    VI.SetTimeout(FPVI_TIMEOUT_DEF);
    VI.InitializeMeasure(testPins);
}

// -----------------------------------------------------------------------------------
TEST(TestMeasureAverage)
{
  PrintTestName();

  // TODO: need fake time?
  int maxSamples = intVar("MeasureSamplesCount", 8192);
  unsigned testNum(0);

  // MeasureVAverage
  {
    unsigned subtestStartNum(0);
    bool doVMeasure(true);

    for (auto const &gangStackConfig : gangStackConfigs) {
      DoMeasureAverage(++testNum, subtestStartNum, maxSamples, doVMeasure, gangStackConfig);
    }
  }

  // MeasureIAverage
  {  
    unsigned subtestStartNum(0);
    bool doVMeasure(false);

    for (auto const &gangStackConfig : gangStackConfigs) {
      DoMeasureAverage(++testNum, subtestStartNum, maxSamples, doVMeasure, gangStackConfig);
    }
  }
}

// -----------------------------------------------------------------------------------
TEST(TestMeasureSamples)
{
  PrintTestName();

  // TODO: need fake time?
  int maxSamples = intVar("MeasureSamplesCount", 8192);
  unsigned testNum(0);

   // MeasureVSamples
  {
    unsigned subtestStartNum(0);
    bool doVMeasure(true);

    for (auto const &gangStackConfig : gangStackConfigs) {
      DoMeasureSamples(++testNum, subtestStartNum, maxSamples, doVMeasure, gangStackConfig);
    }
  }

  // MeasureISamples
  {  
    unsigned subtestStartNum(0);
    bool doVMeasure(false);

    for (auto const &gangStackConfig : gangStackConfigs) {
      DoMeasureSamples(++testNum, subtestStartNum, maxSamples, doVMeasure, gangStackConfig);
    }
  }
}

// -----------------------------------------------------------------------------------
TEST(TestStartMeasure)
{
  PrintTestName();

  if (doNotRunHUT) {
      std::cout << "Skipping HUT run" << std::endl;
      return;
  }

  unsigned testNum(0);
  unsigned subtestStartNum(0);
  for (auto const &gangStackConfig : gangStackConfigs) {
    DoStartMeasure(++testNum, subtestStartNum, VI_MEASURE_SAMPLES, VI_MEASURE_V, gangStackConfig);
    DoStartMeasure(++testNum, subtestStartNum, VI_MEASURE_SAMPLES, VI_MEASURE_I, gangStackConfig);
    DoStartMeasure(++testNum, subtestStartNum, VI_MEASURE_AVERAGE, VI_MEASURE_V, gangStackConfig);
    DoStartMeasure(++testNum, subtestStartNum, VI_MEASURE_AVERAGE, VI_MEASURE_I, gangStackConfig);
    DoStartMeasureTrigger(++testNum, subtestStartNum, VI_MEASURE_SAMPLES, VI_MEASURE_V, gangStackConfig, VI_TRIGGER_START);
    DoStartMeasureTrigger(++testNum, subtestStartNum, VI_MEASURE_SAMPLES, VI_MEASURE_I, gangStackConfig, VI_TRIGGER_START);
    DoStartMeasureTrigger(++testNum, subtestStartNum, VI_MEASURE_AVERAGE, VI_MEASURE_V, gangStackConfig, VI_TRIGGER_STEP);
    DoStartMeasureTrigger(++testNum, subtestStartNum, VI_MEASURE_AVERAGE, VI_MEASURE_I, gangStackConfig, VI_TRIGGER_STEP);
  }
}

// -----------------------------------------------------------------------------------
TEST(TestReadMeasureAverage)
{
  PrintTestName();
  if (doNotRunHUT) {
      std::cout << "Skipping HUT run" << std::endl;
      return;
  }

  int maxSamples = intVar("MeasureSamplesCount", 8192);

  unsigned testNum(0);
  unsigned subtestStartNum(0);
  for (auto const &gangStackConfig : gangStackConfigs) {
    DoReadMeasure (++testNum, subtestStartNum, VI_MEASURE_AVERAGE, VI_MEASURE_V, maxSamples, gangStackConfig);
    DoReadMeasure (++testNum, subtestStartNum, VI_MEASURE_AVERAGE, VI_MEASURE_I, maxSamples, gangStackConfig);
  }
}

// -----------------------------------------------------------------------------------
TEST(TestReadMeasureSamples)
{
  PrintTestName();
  if (doNotRunHUT) {
      std::cout << "Skipping HUT run" << std::endl;
      return;
  }

  int maxSamples = intVar("MeasureSamplesCount", 8192);

  unsigned testNum(0);
  unsigned subtestStartNum(0);
  for (auto const &gangStackConfig : gangStackConfigs) {
    DoReadMeasure (++testNum, subtestStartNum, VI_MEASURE_SAMPLES, VI_MEASURE_V, maxSamples, gangStackConfig );
    DoReadMeasure (++testNum, subtestStartNum, VI_MEASURE_SAMPLES, VI_MEASURE_I, maxSamples, gangStackConfig );
  }
}

TEST(TestReadMeasureCount)
{
  PrintTestName();
  if (doNotRunHUT) {
      std::cout << "Skipping HUT run" << std::endl;
      return;
  }

  unsigned testNum(0);
  unsigned subtestStartNum(0);
  for (auto const &gangStackConfig : gangStackConfigs) {
    DoReadMeasureCount (++testNum, subtestStartNum, gangStackConfig );
  }
}

// -----------------------------------------------------------------------------------
TEST(TestRipple)
{
  PrintTestName();

  auto ConnectRipple = [](PinML const &pins){ VI.ConnectRipple(pins, VI_RIPPLE_TO_DUT, VI_RIPPLE_INVERTED); };
  auto DisconnectRipple = [](PinML const &pins){ VI.DisconnectRipple(pins); };

  int testNum(1);
  PinML testPins;
  for (auto const &gangStackConfig : gangStackConfigs) {
    PinsStrategy pinsStrategy;
    pinsStrategy.getPinsFromStrategy(testPins, gangStackConfig);
    // Pre setup
    VI.Gate(testPins, VI_GATE_ON);
    std::ostringstream title;
    title << "TC.R." << testNum << ".1: RIPPLE_DISCONNECTED -> RIPPLE_TO_DUT" << gangStackConfig;
    StartTest(title.str(), testPins, false, ConnectRipple);
    
    title.str("");
    title << "TC.R." << testNum << ".2: RIPPLE_TO_DUT -> RIPPLE_TO_DUT No-Op" << gangStackConfig;
    StartTest(title.str(), testPins, false, ConnectRipple);
    
    title.str("");
    title << "TC.R." << testNum << ".3: RIPPLE_TO_DUT -> RIPPLE_DISCONNECTED" << gangStackConfig;
    StartTest(title.str(), testPins, false, DisconnectRipple);
    
    testNum++;
    // restore to default
    VI.Gate(testPins, VI_GATE_OFF_LOZ);
  }
}

// -----------------------------------------------------------------------------------
TEST(TestAmmeterAndLoadCompensation)
{
  PrintTestName();

  auto SetAmmeterCompensationDefaultV =     [](const PinML &pins){ VI.SetAmmeterCompensation(pins, false); 
                                                                   VI.ForceV(pins, FPVI_FV_DEF); };
  auto SetAmmeterCompensationForceV =       [](const PinML &pins){ VI.SetAmmeterCompensation(pins, true); 
                                                                   VI.ForceV(pins, 2.5); };
  auto SetAmmeterCompensationForceVRange =  [](const PinML &pins){ VI.SetAmmeterCompensation(pins, true); 
                                                                   VI.ForceV(pins, 2.5, 5.0); };
  auto SetAmmeterCompensationForceVClamp =  [](const PinML &pins){ VI.SetAmmeterCompensation(pins, true); 
                                                                   VI.Force(pins, VI_FORCE_V, 2.5, 2.5, 5.0); };
  auto SetAmmeterCompensationDefaultI =     [](const PinML &pins){ VI.SetAmmeterCompensation(pins, false); 
                                                                   VI.ForceI(pins, FPVI_FI_DEF);
                                                                   TIME.Wait(5e-5); };
  auto SetAmmeterCompensationForceI =       [](const PinML &pins){ VI.SetAmmeterCompensation(pins, true); 
                                                                   VI.ForceI(pins, 3e-3);
                                                                   TIME.Wait(5e-5); };
  auto SetAmmeterCompensationForceIRange =  [](const PinML &pins){ VI.SetAmmeterCompensation(pins, true); 
                                                                   VI.ForceI(pins, 3e-3, 5e-3);
                                                                   TIME.Wait(5e-5); };
  auto SetAmmeterCompensationForceIClamp =  [](const PinML &pins){ VI.SetAmmeterCompensation(pins, true); 
                                                                   VI.Force(pins, VI_FORCE_I, 3e-3, 3e-3, 5.0);
                                                                   TIME.Wait(5e-5); };
  auto SetBandwidthDefault =                [](const PinML &pins){ VI.SetBandwidth(pins, FPVI_BANDWIDTH_DEF); };
  auto SetBandwidthNonDefault =             [](const PinML &pins){ VI.SetBandwidth(pins, 80.0e3); };
  auto SetBandwidthFactorsDefault =         [](const PinML &pins){ VI.SetBandwidthFactors(pins, 0.0, 0.0, FPVI_BANDWIDTH_GAIN_DEF); };
  auto SetBandwidthFactorsNonDefault =      [](const PinML &pins){ VI.SetBandwidthFactors(pins, 0.0, 0.0, FPVI_BANDWIDTH_GAIN_MAX); };
  auto SetDefaultBandwidth =                [](const PinML &pins){ VI.SetDefaultBandwidth(pins); };

  int testNum(1);
  PinML testPins;
  for (auto gangStackConfig : gangStackConfigs) {
    PinsStrategy pinsStrategy;
    pinsStrategy.getPinsFromStrategy(testPins, gangStackConfig);
    
    std::ostringstream title;
    title << "TC.ALC." << testNum << ".1: SetAmmeterCompensation using ForceV false -> true " << gangStackConfig;
    VERBOSE(VI.SetClampsI(testPins, FPVI_CI_MAX_DEF, FPVI_CI_MIN_DEF));
    StartTest(title.str(), testPins, false, SetAmmeterCompensationForceV, SetAmmeterCompensationDefaultV);

    title.str("");
    title << "TC.ALC." << testNum << ".2: SetAmmeterCompensation using ForceV Range false -> true " << gangStackConfig;
    StartTest(title.str(), testPins, false, SetAmmeterCompensationForceVRange, SetAmmeterCompensationDefaultV);

    title.str("");
    title << "TC.ALC." << testNum << ".3: SetAmmeterCompensation using ForceV Clamps false -> true " << gangStackConfig;
    StartTest(title.str(), testPins, false, SetAmmeterCompensationForceVClamp, SetAmmeterCompensationDefaultV);

    title.str("");
    title << "TC.ALC." << testNum << ".4: SetAmmeterCompensation using ForceI false -> true " << gangStackConfig;
    VERBOSE(VI.SetClampsV(testPins, FPVI_CV_MAX_DEF, FPVI_CV_MIN_DEF));
    StartTest(title.str(), testPins, false, SetAmmeterCompensationForceI, SetAmmeterCompensationDefaultI);

    title.str("");
    title << "TC.ALC." << testNum << ".5: SetAmmeterCompensation using ForceI Range false -> true " << gangStackConfig;
    StartTest(title.str(), testPins, false, SetAmmeterCompensationForceIRange, SetAmmeterCompensationDefaultI);

    title.str("");
    title << "TC.ALC." << testNum << ".6: SetAmmeterCompensation using ForceI Clamps false -> true " << gangStackConfig;
    StartTest(title.str(), testPins, false, SetAmmeterCompensationForceIClamp, SetAmmeterCompensationDefaultI);

    title.str("");
    title << "TC.ALC." << testNum << ".7: SetAmmeterCompensation true -> true (no-op Ammeter)" << gangStackConfig;
    StartTest(title.str(), testPins, false, SetAmmeterCompensationForceV, SetAmmeterCompensationForceI);

    title.str("");
    title << "TC.ALC." << testNum << ".8: SetAmmeterCompensation true -> true (no-op both ForceI/Ammeter)" << gangStackConfig;
    StartTest(title.str(), testPins, false, SetAmmeterCompensationForceI, SetAmmeterCompensationForceI);

    title.str("");
    title << "TC.ALC." << testNum << ".9: SetAmmeterCompensation false -> false (no-op Ammeter) " << gangStackConfig;
    StartTest(title.str(), testPins, false, SetAmmeterCompensationDefaultV, SetAmmeterCompensationDefaultI);

    title.str("");
    title << "TC.ALC." << testNum << ".10: SetAmmeterCompensation false -> false (no-op both ForceI/Ammeter) " << gangStackConfig;
    StartTest(title.str(), testPins, false, SetAmmeterCompensationDefaultI, SetAmmeterCompensationDefaultI);

    // restore to default
    VERBOSE(VI.Force(testPins, VI_FORCE_I, FPVI_FI_DEF, FPVI_IRANGE_DEF, FPVI_CV_MAX_DEF));
    VERBOSE(VI.Force(testPins, VI_FORCE_V, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF)); // Need Force V last as it sets default Force type cache

    testNum++;

    title.str("");
    title << "TC.ALC." << testNum << ".1: SetBandwidth 5kHz -> 80kHz " << gangStackConfig;
    StartTest(title.str(), testPins, false, SetBandwidthNonDefault, SetBandwidthDefault);

    title.str("");
    title << "TC.ALC." << testNum << ".2: SetBandwidth 5kHz -> 5kHz (no-op) " << gangStackConfig;
    StartTest(title.str(), testPins, false, SetBandwidthDefault, SetBandwidthDefault);

    ++testNum;

    title.str("");
    title << "TC.ALC." << testNum << ".1: SetBandwidthFactors 0.0 Default Loop Gain -> 4.0 Max Loop Gain " << gangStackConfig;
    StartTest(title.str(), testPins, false, SetBandwidthFactorsNonDefault, SetBandwidthFactorsDefault);

    title.str("");
    title << "TC.ALC." << testNum << ".2: SetBandwidthFactors 0.0 Default Loop Gain -> 0.0 Default Loop Gain (no-op) " << gangStackConfig;
    StartTest(title.str(), testPins, false, SetBandwidthFactorsDefault, SetBandwidthFactorsDefault);

    ++testNum;

    title.str("");
    title << "TC.ALC." << testNum << ".1: SetBandwidthNonDefault -> SetDefaultBandwidth " << gangStackConfig;
    StartTest(title.str(), testPins, false, SetDefaultBandwidth, SetBandwidthNonDefault);

    title.str("");
    title << "TC.ALC." << testNum << ".2: SetDefaultBandwidth -> SetDefaultBandwidth (no-op) " << gangStackConfig;
    StartTest(title.str(), testPins, false, SetDefaultBandwidth, SetDefaultBandwidth);

    ++testNum;
  }
}

TEST(TestWaveform)
{
  PrintTestName()
  auto emptyFunc = [](PinML const &pins) {}; // this empty function is used to trigger the checkQueue for CPI.
  const std::vector<VIForceTypeS> forceTypes { VI_FORCE_V, VI_FORCE_I };

  const unsigned samples(100);
  const double start(0.0);
  const double end(5.0);
  const double step((end - start) / samples);
  auto genArbWfData = [](double start, double step, unsigned samples) -> FloatS1D {
    double wfVal(start);
    unsigned index(0);
    FloatS1D arbWfData(samples);
    for (RWFloatS1DIter dataItr(arbWfData.Begin()); !dataItr.End(); ++dataItr) {
      *dataItr = wfVal;
      wfVal += (++index % 6 == 0) ? -(step * 3) : step;
    }
    return arbWfData;
  };
  bool useFakeTime(false);
  int testNum(1);
  PinML testPins;
  for (auto gangStackConfig : gangStackConfigs) {
    PinsStrategy pinsStrategy;
    pinsStrategy.getPinsFromStrategy(testPins, gangStackConfig);

    for (const auto& forceType : forceTypes) {
      StringS rampWfName("RampWaveform"), triangleWfName("TriangleWaveform"), sineWfName("SineWaveform"), arbitraryWfName("ArbitraryWaveform");
      std::vector<StringS> waveforms { rampWfName, triangleWfName, sineWfName, arbitraryWfName };
      VI.DefineRampWaveform(rampWfName, testPins, start, end, samples, forceType);
      VI.DefineTriangleWaveform(triangleWfName, testPins, start, end, samples, forceType);
      VI.DefineSineWaveform(sineWfName, testPins, 3.0, 0, 6, 0, 1024, forceType);
      VI.DefineWaveform(arbitraryWfName, testPins, forceType);

      VI.Force(testPins, forceType, 0.0, 5.0, 5.0);
      VI.Gate(testPins, VI_GATE_ON);

      for (const auto& waveform : waveforms) {
        VI.SetWaveformSampleRate(waveform, 10_kHz);
        VI.SetWaveformLoopCount(waveform, 1);

        std::ostringstream title;
        title << "TC.WF." << testNum << ".1: LoadWaveform(" << waveform << ") " << forceType << " " << gangStackConfig;
        if (waveform == arbitraryWfName) {
          FloatS1D arbWfData(genArbWfData(start, step, samples));
          StartTest(title.str(), testPins, useFakeTime, [&](const PinML &pins) { VI.LoadWaveform(waveform, arbWfData); },
            [&](const PinML &pins) { 
              VI.DeleteWaveform(waveform); 
              VI.DefineWaveform(waveform, testPins, forceType);
              VI.SetWaveformSampleRate(waveform, 10_kHz);
              VI.SetWaveformLoopCount(waveform, 1);
            });
        }
        else {
          StartTest(title.str(), testPins, useFakeTime, [&](const PinML &pins) { VI.LoadWaveform(waveform); }, emptyFunc);
        }

        title.str("");
        title << "TC.WF." << testNum << ".2: PrepareWaveform(" << waveform << ") " << forceType << " " << gangStackConfig;
        StartTest(title.str(), testPins, useFakeTime, [&](const PinML &pins) { VI.PrepareWaveform(); }, [&](const PinML &pins) { VI.SelectWaveform(waveform, pins); }, emptyFunc);

        title.str("");
        title << "TC.WF." << testNum << ".3: StartWaveform(" << waveform << ") " << forceType << " " << gangStackConfig;
        StartTest(title.str(), testPins, useFakeTime, [](const PinML &pins) { VI.StartWaveform(pins); }, emptyFunc, [](const PinML &pins) { VI.StopWaveform(pins); });

        title.str("");
        title << "TC.WF." << testNum << ".4: StopWaveform(" << waveform << ") " << forceType << " " << gangStackConfig;
        StartTest(title.str(), testPins, useFakeTime, [](const PinML &pins) { VI.StopWaveform(pins); }, emptyFunc);

        title.str("");
        title << "TC.WF." << testNum << ".5: DeleteWaveform(" << waveform << ") " << forceType << " " << gangStackConfig;
        UTL_WAVEFORM_TYPE wfType(viWfMgr->FindWaveform(waveform)->GetType());
        VI.DeleteWaveform(waveform);
        StartTest(title.str(), testPins, useFakeTime, [&](const PinML &pins) { VI.DeleteWaveform(waveform); }, [&](const PinML &pins) { 
          switch (wfType) {
          case UTL_WAVEFORM_TYPE_RAMP:
            VI.DefineRampWaveform(waveform, testPins, start, end, samples, forceType); 
            break;
          case UTL_WAVEFORM_TYPE_TRIANGLE:
            VI.DefineTriangleWaveform(triangleWfName, testPins, start, end, samples, forceType);
            break;
          case UTL_WAVEFORM_TYPE_SINE:
            VI.DefineSineWaveform(sineWfName, testPins, 3.0, 0, 6, 0, 1024, forceType);
            break;
          case UTL_WAVEFORM_TYPE_ARBITRARY:
            VI.DefineWaveform(arbitraryWfName, testPins, forceType);
            break;
          }

          if (wfType == UTL_WAVEFORM_TYPE_ARBITRARY) {
            FloatS1D arbWfData(genArbWfData(start, step, samples));
            VI.LoadWaveform(waveform, arbWfData);
          }
          else {
            VI.LoadWaveform(waveform); 
          }
        });
        
        ++testNum;
      }
    }

    VI.Gate(testPins, VI_GATE_OFF_LOZ);
  }
}

// -----------------------------------------------------------------------------------
namespace {
  // Test types (non ganged) at fastest sampling rate:
  // - FV in loop
  // - FV in loop using data sequencer
  // - Ramp Waveform cpu trigger
  void doRampVPOC(unsigned testId, PinML const &testPins, int sampleMax, double start, double step, double range) {
    unsigned subtestId(0);
    std::ostringstream titlePre, titlePos;
    titlePre<<"TC.WPOC."<<testId<<".";
    titlePos<<", ramp, samples,"<<sampleMax<<", start,"<<start<<", step,"<<step<<", range,"<<range;

    auto postDelay = [](PinML const &pins) {
      TIME.Wait(50e-3);
    };

    int const numPins(testPins.GetNumPins());
    FloatM1D const rangeM1D(numPins, range);
    double fval(start);
    ArrayOfFloatM1D rampFvAM1D(sampleMax);
    for (int sdx(0); sdx < sampleMax; ++sdx, fval += step)
      rampFvAM1D[sdx] = FloatM1D(numPins, fval);
    //std::cout << (rampFvAM1D[0][SITE_1][0]*1e3) << " " << (rampFvAM1D[sampleMax-1][SITE_1][0]*1e3) << std::endl;

    // FV ramp
    std::ostringstream title;
    title.str(""); title.clear();
    title<<titlePre.str()<<(++subtestId)<<", FV"<<titlePos.str();
    auto FVramp = [&](PinML const &pins) {
      for (RArrayOfFloatM1DIter itr(rampFvAM1D.Begin()); !itr.End(); ++itr) {
        // use fastest VI.Force API version
        VI.ForceV(pins, *itr, rangeM1D); // assuming settling time is negligeable for test time purpose
      }
    };
    StartTest(title.str(), testPins, false, FVramp, postDelay);

    // FV ramp Seq
    title.str(""); title.clear();
    title<<titlePre.str()<<(++subtestId)<<", FVSeq"<<titlePos.str();
    StringS const seqName("FVrampSeq");
    PinML currentPins(testPins);
    auto seqPreSetup = [&](PinML const &pins) {
      if (currentPins == pins) {
        return;
      }
      else {
        currentPins = pins;
        VERBOSE(SEQ.DeleteAll());    
      }
      VERBOSE(SEQ.BeginRecording(seqName)); {
        for (RArrayOfFloatM1DIter itr(rampFvAM1D.Begin()); !itr.End(); ++itr) {
          // use fastest VI.Force API version
          VI.ForceV(pins, *itr, rangeM1D); // assuming settling time is negligeable for test time purpose
        }
      } VERBOSE(SEQ.EndRecording());
    };
    auto FVrampSeq = [&](PinML const &) {
      SEQ.Start(seqName);
      if (SEQ.Wait()) // stops further program execution until after the sequence finishes execution or a timeout
        SEQ.Stop(); // aborts the currently executing sequence
    };
    StartTest(title.str(), testPins, false, FVrampSeq, seqPreSetup, postDelay);
    VERBOSE(SEQ.DeleteAll());
  }
}

TEST(TestWaveformPOC)
{
  PrintTestName();

  // test context inspired from MT6360 Usecases 1&2 using voltage ramps (small & large size)
  // Teams PMIC_TTR->Phase 1-3 - Idea thru Planning->Concept Docs->Use Cases->Use Case 1 & 2 Analysis.xlsx
  // https://cohuinc.sharepoint.com/:x:/s/ProjTTR2/EW52ooFfYc1JgyGfjwnvHjUBm6UermfCyFDThvKWb6T5Qg?e=w8Pch3
  // wfName              samples start  stop   step  (Voltage must be<5V to be considered low power <2.5W @ 10Ohm)
  // UC#2-VREFCV435           33 4.382V 4.318V -2.0mV
  // UC#1-VDDA_UVLO_RISE     201 2.2V   3.2V    5.0mV

  PinML testPins;
  PinsStrategy pinsStrategy;
  pinsStrategy.getPinsFromStrategy(testPins);

  // Pre setup // TODO needed?
  VERBOSE(VI.SetRailsV(testPins, 0, 0, VI_RAILS_BALANCED)); // autorails not supported in SEQ

  auto rampByAwg = [&](unsigned testId, unsigned sampleMax, double start, double step, double range, double sampleRate) {
    if (isAllPinsFPVI(testPins)) { // WF ramp: supported for FPVI only
      std::ostringstream title;
      title.str(""); title.clear();
      
      title<<"TC.WPOC."<<testId<<": WF ramp"<<" srate:"<<sampleRate<<" samples:"<<sampleMax<<" start:"<<start<<" step:"<<step<<" range:"<<range;
      StringS const wfName("WFramp");
      VERBOSE(VI.SetTimeout(FPVI_TIMEOUT_DEF));
      VERBOSE(VI.Gate(testPins, VI_GATE_ON));
      VERBOSE(VI.ForceV(testPins, start, range));
      VERBOSE(VI.DefineRampWaveform(wfName, testPins, start, start+step*sampleMax, sampleMax));
      VERBOSE(VI.SetWaveformSampleRate(wfName, sampleRate));
      VERBOSE(VI.SetWaveformRange(wfName, range));
      VERBOSE(VI.SetWaveformLoopCount(wfName, 1));
      VERBOSE(VI.LoadWaveform(wfName));
      VERBOSE(VI.SelectWaveform(wfName, testPins));
      VERBOSE(VI.PrepareWaveform());
      auto WFramp = [&](PinML const &pins) {
        VI.StartWaveform(pins);
        VI.Wait(pins);
      };
      StartTest(title.str(), testPins, false, WFramp, nullptr, [](PinML const& pins) { VI.StopWaveform(pins); });
      VERBOSE(VI.StopWaveform(testPins));
      VERBOSE(VI.DeleteAllWaveforms());
      VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
    }
  };

  //     testId testPins samples start  step  range
  rampByAwg( 1,             33,  4.382, -2e-3, 5.0, 250e3);
  rampByAwg( 2,            201,    2.2,  5e-3, 5.0, 250e3);
  rampByAwg( 3,             33,  4.382, -2e-3, 5.0,  76e3);
  rampByAwg( 4,            201,    2.2,  5e-3, 5.0,  76e3);

  doRampVPOC(1, testPins,   33,  4.382, -2e-3, 5.0);
  doRampVPOC(2, testPins,  201,  2.2  ,  5e-3, 5.0);

  VERBOSE(VI.ForceV(testPins, FPVI_FV_DEF, FPVI_FVRANGE_DEF));
  VERBOSE(VI.EnableAutomaticRails(testPins)); // restore autorails
}

TEST(TestTransientDetect)
{
  PrintTestName();

  auto SetTransientLimitsVBoth =   [](const PinML &pins){ VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, 10.0, -10.0); };
  auto SetTransientLimitsVHigh =   [](const PinML &pins){ VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_HIGH, 10.0, -10.0); };
  auto SetTransientLimitsVLow =    [](const PinML &pins){ VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_LOW, 10.0, -10.0); };
  auto SetTransientLimitsVNone =   [](const PinML &pins){ VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_NONE, 10.0, -10.0); };
  auto SetTransientLimitsIBoth =   [](const PinML &pins){ VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, 100.0e-6, -100.0e-6); };
  auto SetTransientLimitsIHigh =   [](const PinML &pins){ VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_HIGH, 100.0e-6, -100.0e-6); };
  auto SetTransientLimitsILow =    [](const PinML &pins){ VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_LOW, 100.0e-6, -100.0e-6); };
  auto SetTransientLimitsINone =   [](const PinML &pins){ VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_NONE, 100.0e-6, -100.0e-6); };
  auto SetTransientLimitsDefault = [](const PinML &pins){ VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, FPVI_VOLTAGE_MAX, FPVI_VOLTAGE_MIN); };
  auto EnableTransientDetect =     [](const PinML &pins){ VI.EnableTransientDetect(pins); };
  auto DisableTransientDetect =    [](const PinML &pins){ VI.DisableTransientDetect(pins); };

  int testNum(1);
  PinML testPins;
  for (auto gangStackConfig : gangStackConfigs) {
    PinsStrategy pinsStrategy;
    pinsStrategy.getPinsFromStrategy(testPins, gangStackConfig);

    // Testing the following APIs:
    // VI.EnableTransientLimits()
    // VI.DisableTransientLimits()
    // VI.SetTransientLimits()

    std::ostringstream title;
    title << "TC.TD." << testNum << ".1: SetTransientLimits VI_MEASURE_I VI_TRANSIENT_TRIP_HIGH -> VI_MEASURE_I VI_TRANSIENT_TRIP_BOTH" << gangStackConfig;
    StartTest(title.str(), testPins, false, SetTransientLimitsIBoth, SetTransientLimitsIHigh);
    title.str("");
    title << "TC.TD." << testNum << ".2: SetTransientLimits VI_MEASURE_I VI_TRANSIENT_TRIP_BOTH -> VI_MEASURE_I VI_TRANSIENT_TRIP_NONE" << gangStackConfig;
    StartTest(title.str(), testPins, false, SetTransientLimitsINone, SetTransientLimitsIBoth);
    title.str("");
    title << "TC.TD." << testNum << ".3: SetTransientLimits VI_MEASURE_I VI_TRANSIENT_TRIP_LOW -> VI_MEASURE_V VI_TRANSIENT_TRIP_BOTH" << gangStackConfig;
    StartTest(title.str(), testPins, false, SetTransientLimitsVBoth, SetTransientLimitsILow);
    title.str("");
    title << "TC.TD." << testNum << ".4: SetTransientLimits VI_MEASURE_V VI_TRANSIENT_TRIP_LOW -> VI_MEASURE_V VI_TRANSIENT_TRIP_BOTH" << gangStackConfig;
    StartTest(title.str(), testPins, false, SetTransientLimitsVBoth, SetTransientLimitsVLow);
    title.str("");
    title << "TC.TD." << testNum << ".5: SetTransientLimits VI_MEASURE_V VI_TRANSIENT_TRIP_HIGH -> VI_MEASURE_V VI_TRANSIENT_TRIP_NONE" << gangStackConfig;
    StartTest(title.str(), testPins, false, SetTransientLimitsVNone, SetTransientLimitsVHigh);
    title.str("");
    title << "TC.TD." << testNum << ".6: SetTransientLimits VI_MEASURE_V VI_TRANSIENT_TRIP_BOTH -> VI_MEASURE_V VI_TRANSIENT_TRIP_BOTH (no-op)" << gangStackConfig;
    StartTest(title.str(), testPins, false, SetTransientLimitsDefault, SetTransientLimitsDefault);
    ++testNum;

    title.str("");
    title << "TC.TD." << testNum << ".1: DisableTransientDetect -> EnableTransientDetect" << gangStackConfig;
    StartTest(title.str(), testPins, false, EnableTransientDetect, DisableTransientDetect);
    title.str("");
    title << "TC.TD." << testNum << ".2: DisableTransientDetect -> DisableTransientDetect (no-op)" << gangStackConfig;
    StartTest(title.str(), testPins, false, DisableTransientDetect, DisableTransientDetect);
    ++testNum;
  }
}

TEST(TestMiscellaneous)
{
  PrintTestName();

  if (doNotRunHUT) {
    std::cout << "Skipping HUT run" << std::endl;
    return;
  }

  bool useFakeTime(false);

  constexpr double halfBalVMax(FPVI_RAILSV_BAL_MAX / 2);
  constexpr double halfBalVMin(FPVI_RAILSV_BAL_MIN / 2);
  constexpr double halfPosVMax(FPVI_RAILSV_POS_MAX / 2);
  constexpr double halfPosVMin(FPVI_RAILSV_POS_MIN / 2);
  constexpr double halfNegVMax(FPVI_RAILSV_NEG_MAX / 2);
  constexpr double halfNegVMin(FPVI_RAILSV_NEG_MIN / 2);
  auto ReadAlarmsClearLimits = [](const PinML &pins){ VI.ReadAlarms(pins, (VI_ALARM_TRANSIENT_HIGHLIMIT | VI_ALARM_TRANSIENT_LOWLIMIT)); }; 
  auto ReadAlarmsClearAll = [](const PinML &pins){ VI.ReadAlarms(pins); }; 
  auto SetRailsVBalHalfVals = [&](const PinML &pins){ VI.SetRailsV(pins, halfBalVMax, halfBalVMin); };
  auto SetRailsVNegHalfVals = [&](const PinML &pins){ VI.SetRailsV(pins, halfNegVMax, halfNegVMin); };
  auto SetRailsVPosHalfVals = [&](const PinML &pins){ VI.SetRailsV(pins, halfPosVMax, halfPosVMin); };
  auto SetRailsVBal = [](const PinML &pins){ VI.SetRailsV(pins, FPVI_RAILSV_BAL_MAX, FPVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED); };
  auto SetRailsVNeg = [](const PinML &pins){ VI.SetRailsV(pins, FPVI_RAILSV_NEG_MAX, FPVI_RAILSV_NEG_MIN, VI_RAILS_NEGATIVE); };
  auto SetRailsVPos = [](const PinML &pins){ VI.SetRailsV(pins, FPVI_RAILSV_POS_MAX, FPVI_RAILSV_POS_MIN, VI_RAILS_POSITIVE); };
  auto CoolingDown = [](const PinML &pins){ TIME.Wait(0.5); }; // dissipate accumulated zener diode enery

  std::ostringstream title;
  int testNum(1);
  PinML testPins;
  for (auto gangStackConfig : gangStackConfigs) {
    PinsStrategy pinsStrategy;
    pinsStrategy.getPinsFromStrategy(testPins, gangStackConfig);

    title.str("");
    // void SetRailsV(const PinML &Pins, const FloatM &Vmax, const FloatM &Vmin)
    title << "TC.MISC.1." << testNum << ".1, SetRailsV with BALANCE, change Vmax/Vmin " << gangStackConfig;
    StartTest(title.str(), testPins, useFakeTime, SetRailsVBalHalfVals, SetRailsVBal, CoolingDown);
    title.str("");
    title << "TC.MISC.1." << testNum << ".2, SetRailsV from BALANCE to NEGATIVE, change Vmax/Vmin " << gangStackConfig;
    StartTest(title.str(), testPins, useFakeTime, SetRailsVNegHalfVals, SetRailsVBal, CoolingDown);
    title.str("");
    title << "TC.MISC.1." << testNum << ".3, SetRailsV from NEGATIVE to POSITIVE, change Vmax/Vmin " << gangStackConfig;
    StartTest(title.str(), testPins, useFakeTime, SetRailsVPosHalfVals, SetRailsVNeg, CoolingDown);
    title.str("");
    title << "TC.MISC.1." << testNum << ".4, SetRailsV from POSITIVE to BALANCE, change Vmax/Vmin " << gangStackConfig;
    StartTest(title.str(), testPins, useFakeTime, SetRailsVBalHalfVals, SetRailsVPos, CoolingDown);
    title.str("");
    title << "TC.MISC.1." << testNum << ".5, SetRailsV with BALANCE, change Vmax/Vmin No-op " << gangStackConfig;
    StartTest(title.str(), testPins, useFakeTime, SetRailsVBalHalfVals, SetRailsVBalHalfVals, CoolingDown);
    // void SetRailsV(const PinML &Pins, const FloatM &Vmax, const FloatM &Vmin, const VIRailsModeM &RailsMode)
    title.str("");
    title << "TC.MISC.1." << testNum << ".6, SetRailsV from BALANCE to NEGATIVE " << gangStackConfig;
    StartTest(title.str(), testPins, useFakeTime, SetRailsVNeg, SetRailsVBal, CoolingDown);
    title.str("");
    title << "TC.MISC.1." << testNum << ".7, SetRailsV from NEGATIVE to POSITIVE " << gangStackConfig;
    StartTest(title.str(), testPins, useFakeTime, SetRailsVPos, SetRailsVNeg, CoolingDown);
    title.str("");
    title << "TC.MISC.1." << testNum << ".8, SetRailsV from NEGATIVE to BALANCE " << gangStackConfig;
    StartTest(title.str(), testPins, useFakeTime, SetRailsVBal, SetRailsVNeg, CoolingDown);
    title.str("");
    title << "TC.MISC.1." << testNum << ".9, SetRailsV from BALANCE to BALANCE No-op " << gangStackConfig;
    StartTest(title.str(), testPins, useFakeTime, SetRailsVBal, SetRailsVBal, CoolingDown);


    // IntM ReadAlarms(const PinML &Pins)
    title.str("");
    title << "TC.MISC.2." << testNum << ".1: ReadAlarms Clear High/Low Alarms VI.ReadAlarms(pins - alarmsToClear)" << gangStackConfig;
    StartTest(title.str(), testPins, false, ReadAlarmsClearLimits);
    // IntM ReadAlarms(const PinML &Pins)
    title.str("");
    title << "TC.MISC.2." << testNum << ".2: ReadAlarms Clear All Alarms VI.ReadAlarms(pins)" << gangStackConfig;
    StartTest(title.str(), testPins, false, ReadAlarmsClearAll);

    title.str("");
    title << "TC.MISC.3." << testNum << ".1: Wait " << gangStackConfig;
    StartTest(title.str(), testPins, false, [](const PinML &pins) { VI.Wait(pins); });

    title.str("");
    title << "TC.MISC.4." << testNum << ".1: WaitForCharge " << gangStackConfig;
    StartTest(title.str(), testPins, false, [](const PinML &pins) { VI.WaitForCharge(pins); });

    title.str("");
    title << "TC.MISC.5." << testNum << ".1: ReadDutyCycleCredit " << gangStackConfig;
    StartTest(title.str(), testPins, false, [](const PinML &pins) { VI.ReadDutyCycleCredit(pins); });

    testNum++;
  }

  // Restore defaults
  VI.Initialize(testPins);
}

// -----------------------------------------------------------------------------------
TEST(TestSysConnect)
{
  PrintTestName();

  // SysConnect only can do one pin one site at a time
  const StringS ActiveAdapterName = TestProg.GetActiveAdapterboard().GetName();
  if (ActiveAdapterName != "brd1_1site_gang0") { return; }

  PinM dvmPin("dvmPin");
  PinM pin1("pin01");
  PinM pin3("pin03");
  PinM pin4("pin04");
  PinML pins(pin1+pin3+pin4);

  auto SysConnectToDVM = [pin1, dvmPin](PinML const &pin){ SYS.Connect(pin1, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, dvmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V); };
  auto SysDisconnectFromDVM = [pin1, dvmPin](PinML const &pin){ SYS.Disconnect(pin1, dvmPin); };
  auto SysConnect = [pin3, pin4](PinML const &pin){ SYS.Connect(pin3, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, pin4, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL); };
  auto SysDisconnect = [pin3, pin4](PinML const &pin){ SYS.Disconnect(pin3, pin4); };

  // configure DMM pin
  VERBOSE(DMM.Initialize(dvmPin));
  VERBOSE(DMM.SetMeasureMode(dvmPin, DMM_MODE_MEASURE_V));
  VERBOSE(DMM.SetMeasureSamples(dvmPin, 10));

  // configure FPVI pin
  VERBOSE(VI.ForceV(pin1, 3.0, 5.0));

  VERBOSE(VI.SetMeasureVRange(pin3, 5.0));
  VERBOSE(VI.Force(pin3, VI_FORCE_I, 1.0, 1.0, 5.0, -2.0));

  VERBOSE(VI.Force(pin4, VI_FORCE_V, 3.0, 3.0, 5.0));

  VERBOSE(VI.Gate(pins, VI_GATE_ON));
  VERBOSE(TIME.Wait(500e-3)); // force settling

  StartTest("TC.S.1, DISCONNECTED -> SYSConnect DVM", pin1, false, SysConnectToDVM, SysDisconnectFromDVM);
  StartTest("TC.S.2, SYSConnect DVM -> SYSDisConnect DVM", pin1, false, SysDisconnectFromDVM);
  StartTest("TC.S.3, SYSDisConnect DVM -> SYSDisConnect DVM No-Op", pin1, false, SysDisconnectFromDVM);

  StartTest("TC.S.4, DISCONNECTED -> SYSConnect", pin1, false, SysConnect, SysDisconnect);
  StartTest("TC.S.5, SYSConnect-> SYSDisConnect", pin1, false, SysDisconnect);
  StartTest("TC.S.6, SYSDisConnect-> SYSDisConnect No-Op", pin1, false, SysDisconnect);

  // restore to default
  VERBOSE(VI.Gate(pins, VI_GATE_OFF_LOZ));
  VERBOSE(VI.Force(pins, VI_FORCE_V, FPVI_FV_DEF, FPVI_FVRANGE_DEF, FPVI_CI_MAX_DEF));
  VERBOSE(VI.Force(pins, VI_FORCE_I, FPVI_FI_DEF, FPVI_IRANGE_DEF, FPVI_CV_MAX_DEF));
}

//------------------------------------------------------------------------------
// Note: This must be the last test executed and must not be bypassed.
//------------------------------------------------------------------------------
TEST(TestLast)
{
  PrintTestName();
}
