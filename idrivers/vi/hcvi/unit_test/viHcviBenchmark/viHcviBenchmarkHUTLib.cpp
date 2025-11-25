/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/
#include "viHcviBenchmark.h"

namespace {
  // -----------------------------------------------------------------------------------
  void getPinsFromStrategy(const viHcviPinStrategy pinStrategy, PinML& testPins) {
    static const PinML PinsA_gang0("PinsA_gang0");
    // TODO: enable when ganging configuration is supported
    // static const PinML Pins_gang2("Pins_gang2");
    // static const PinML Pins_gang3("Pins_gang3");
    // static const PinML Pins_gang4("Pins_gang4");
    static const PinML PinsAB_gang0("PinsAB_gang0");
    // TODO: enable when ganging configuration is supported
    // static const PinML PinsAB_gang2("PinsAB_gang2");
    // static const PinML PinsAB_gang3("PinsAB_gang3");
    // static const PinML PinsAB_gang4("PinsAB_gang4");

    // set testPins base on pinStrategy and gangNumber
    testPins.Erase();
    switch(pinStrategy) {
      case NormalPinsA:
        switch(viHcviGangNum) {
          case 0: testPins = PinsA_gang0; break;
          // case 2: testPins = Pins_gang2; break;
          // case 3: testPins = Pins_gang3; break;
          // case 4: testPins = Pins_gang4; break;
        }
        break;
      case NormalPinsAB: // will be used for benchmarking connection with A + B pins and high current rails
        switch(viHcviGangNum) {
          case 0: testPins = PinsAB_gang0; break;
          // case 2: testPins = PinsAB_gang2; break;
          // case 3: testPins = PinsAB_gang3; break;
          // case 4: testPins = PinsAB_gang4; break;
        }
        break;
      default: // should not reach here
        VERBOSE_TEXT(std::cout << "Unreasonable pin strategy usage." << std::endl);
        break;
    }
  }

  // -----------------------------------------------------------------------------------
  void startTestWithFakePostDelayReport(const char* title, const viHcviPinStrategy pinStrategy, const bool useFakeTime, const TTRTestTarget& target, const TTRSetup& preSetup = emptySetup, const TTRSetup& postSetup = emptySetup)
  {
    startTestWithPostDelayReport(title, pinStrategy, useFakeTime, target, preSetup, postSetup, false);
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
      case VI_MEASURE_V_I:
        result = "VI_MEASURE_V_I";
        break;
      default:
        result = "Not Supported!";
        break;
    };
    return result;
  }

  // -----------------------------------------------------------------------------------
  std::string PinStrategyStr(viHcviPinStrategy pinStrategy)
  {
    std::string result;
    switch (pinStrategy) {
      case NormalPinsA:
        result = "PinsA";
        break;
      case NormalPinsAB:
        result = "PinsAB";
        break;
      case SharedPins:
        result = "SharedPins";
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
  void doMeasureAverage(unsigned testNum, unsigned subtestNum, int maxSamples, bool doV)
  { //TODO: to check the implementation once API Benchmark scenario is ready
    PinML testPins;
    getPinsFromStrategy(NormalPinsA, testPins);

    VI.SetTimeout(50.0);
    VI.InitializeMeasure(testPins);
    FloatM1D resultsM1D(testPins.GetNumPins(), 0.0);

    // [1] cache for delay, samples, avgCount = existing HW state (should yield minimal capture setup time)
    for (int numSamples : {1, 16, 128, 1024, 8192}) {
      bool useFakeTime(maxSamples < numSamples);
      for (int numAvgCnt : {1, 16, 32, 1024}) {
        double measDelay(500e-9 * numAvgCnt);
        VI.SetMeasureSamples(testPins, numSamples);
        VI.SetSamplesAverageCount(testPins, numAvgCnt);
        VI.SetMeasureDelay(testPins, measDelay);

        if(doV) {
          auto MeasVAverageSE = [&](const PinSetupStruct pinStruct){ VI.MeasureVAverage(pinStruct.pins, resultsM1D, static_cast<FloatM1D>(UTL_VOID)); };
          // Set MeasureSamples, SamplesAverageCount and MeasureDelay to register
          VI.MeasureVAverage(testPins, resultsM1D, static_cast<FloatM1D>(UTL_VOID));
          std::stringstream title;
          title << "TC.MSEA." << testNum << "."<< ++subtestNum << ", MeasureVAverage samples:" << numSamples
                << " avgCount:" << numAvgCnt << " measDelay:" << measDelay;
          startTest(title.str().c_str(), NormalPinsA, useFakeTime, MeasVAverageSE);
        }
        else {
          auto MeasIAverageSE = [&](PinSetupStruct pinStruct){ VI.MeasureIAverage(pinStruct.pins, resultsM1D, static_cast<FloatM1D>(UTL_VOID)); };
          // Set MeasureSamples, SamplesAverageCount and MeasureDelay to register
          VI.MeasureIAverage(testPins, resultsM1D, static_cast<FloatM1D>(UTL_VOID));
          std::stringstream title;
          title << "TC.MSEA." << testNum << "."<< ++subtestNum << ", MeasureIAverage samples:" << numSamples
                << " avgCount:" << numAvgCnt << " measDelay:" << measDelay;
          startTest(title.str().c_str(), NormalPinsA, useFakeTime, MeasIAverageSE);
        }
      }
    }

    // change cache for delay, samples, avgCount vs existing HW state
    {
      const int numSamples(HCVI_MEASURE_SAMPLES_DEF);
      const int numAvgCnt(HCVI_SAMPLES_AVG_COUNT_DEF);
      const double measDelay(500e-9 * numAvgCnt);
      const double changeMeasDelay(measDelay*2);
      const int changeSamples(numSamples*2);
      const int changeAvgCnt(numAvgCnt*2);

      VI.InitializeMeasure(testPins);
      VI.SetMeasureSamples(testPins, numSamples);
      VI.SetSamplesAverageCount(testPins, numAvgCnt);
      VI.SetMeasureDelay(testPins, measDelay);

      bool useFakeTime(false);
      if(doV) { // MeasureVAverage
        auto MeasVAverage = [&](PinSetupStruct pinStruct)   { VI.MeasureVAverage(pinStruct.pins, resultsM1D, static_cast<FloatM1D>(UTL_VOID));
                                                            };
        auto ChangeMeasureDelay = [&](PinSetupStruct pinStruct) {   VI.SetMeasureDelay(pinStruct.pins, changeMeasDelay);
                                                                    VI.MeasureVAverage(pinStruct.pins, resultsM1D, static_cast<FloatM1D>(UTL_VOID));
                                                                    VI.SetMeasureDelay(pinStruct.pins, measDelay);
                                                                };
        auto ChangeDelaySamples = [&](PinSetupStruct pinStruct) {   VI.SetMeasureDelay(pinStruct.pins, changeMeasDelay);
                                                                    VI.SetMeasureSamples(pinStruct.pins, changeSamples);
                                                                    VI.MeasureVAverage(pinStruct.pins, resultsM1D, static_cast<FloatM1D>(UTL_VOID));
                                                                    VI.SetMeasureDelay(pinStruct.pins, measDelay);
                                                                    VI.SetMeasureSamples(pinStruct.pins, numSamples);
                                                                };
        auto ChangeDelaySamplesAvgCnt = [&](PinSetupStruct pinStruct) { VI.SetMeasureDelay(pinStruct.pins, changeMeasDelay);
                                                                        VI.SetMeasureSamples(pinStruct.pins, changeSamples);
                                                                        VI.SetSamplesAverageCount(pinStruct.pins, changeAvgCnt);
                                                                        VI.MeasureVAverage(pinStruct.pins, resultsM1D, static_cast<FloatM1D>(UTL_VOID));
                                                                        VI.SetMeasureDelay(pinStruct.pins, measDelay);
                                                                        VI.SetMeasureSamples(pinStruct.pins, numSamples);
                                                                        VI.SetSamplesAverageCount(pinStruct.pins, numAvgCnt);
                                                                      };

        // Run once so hw state matches cache
        VI.MeasureVAverage(testPins, resultsM1D, static_cast<FloatM1D>(UTL_VOID));

        // [2] cache for delay != existing HW state; cache for samples, avgCount = existing HW state
        std::stringstream title;
        title << "TC.MSEA." << testNum << "."<< ++subtestNum << ", MeasureVAverage samples:" << numSamples
              << " avgCount:" << numAvgCnt << " change measDelay from " << measDelay * 2 << " to " << measDelay;
        startTest(title.str().c_str(), NormalPinsA, useFakeTime, MeasVAverage, ChangeMeasureDelay);

        // [3] cache for delay and samples != existing HW state; cache for avgCount = existing HW state
        title.str(""); title.clear();
        title << "TC.MSEA." << testNum << "."<< ++subtestNum << ", MeasureVAverage avgCount:" << numAvgCnt
              << " change samples from " << changeSamples << " to " << numSamples
              << "; measDelay from " << changeMeasDelay << " to " << measDelay;
        startTest(title.str().c_str(), NormalPinsA, useFakeTime, MeasVAverage, ChangeDelaySamples);

        // [4] cache for delay, samples, avgCount != existing HW state (should yield maximum capture setup time)
        title.str(""); title.clear();
        title << "TC.MSEA." << testNum << "."<< ++subtestNum << ", MeasureVAverage change samples from " << changeSamples << " to " << numSamples
              << "; avgCnt from "<< changeAvgCnt << " to " << numAvgCnt << "; measDelay from " << changeMeasDelay << " to " << measDelay;
        startTest(title.str().c_str(), NormalPinsA, useFakeTime, MeasVAverage, ChangeDelaySamplesAvgCnt);
      }
      else {  // MeasureIAverage
        auto MeasIAverage = [&](PinSetupStruct pinStruct)   { VI.MeasureIAverage(pinStruct.pins, resultsM1D, static_cast<FloatM1D>(UTL_VOID));
                                                            };
        auto ChangeMeasureDelay = [&](PinSetupStruct pinStruct) {   VI.SetMeasureDelay(pinStruct.pins, changeMeasDelay);
                                                                    VI.MeasureIAverage(pinStruct.pins, resultsM1D, static_cast<FloatM1D>(UTL_VOID));
                                                                    VI.SetMeasureDelay(pinStruct.pins, measDelay);
                                                                };
        auto ChangeDelaySamples = [&](PinSetupStruct pinStruct) {   VI.SetMeasureDelay(pinStruct.pins, changeMeasDelay);
                                                                    VI.SetMeasureSamples(pinStruct.pins, changeSamples);
                                                                    VI.MeasureIAverage(pinStruct.pins, resultsM1D, static_cast<FloatM1D>(UTL_VOID));
                                                                    VI.SetMeasureDelay(pinStruct.pins, measDelay);
                                                                    VI.SetMeasureSamples(pinStruct.pins, numSamples);
                                                                };
        auto ChangeDelaySamplesAvgCnt = [&](PinSetupStruct pinStruct) { VI.SetMeasureDelay(pinStruct.pins, changeMeasDelay);
                                                                        VI.SetMeasureSamples(pinStruct.pins, changeSamples);
                                                                        VI.SetSamplesAverageCount(pinStruct.pins, changeAvgCnt);
                                                                        VI.MeasureIAverage(pinStruct.pins, resultsM1D, static_cast<FloatM1D>(UTL_VOID));
                                                                        VI.SetMeasureDelay(pinStruct.pins, measDelay);
                                                                        VI.SetMeasureSamples(pinStruct.pins, numSamples);
                                                                        VI.SetSamplesAverageCount(pinStruct.pins, numAvgCnt);
                                                                      };

        // Run once so hw state matches cache
        VI.MeasureIAverage(testPins, resultsM1D, static_cast<FloatM1D>(UTL_VOID));

        // [2] cache for delay != existing HW state; cache for samples, avgCount = existing HW state
        std::stringstream title;
        title << "TC.MSEA." << testNum << "."<< ++subtestNum << ", MeasureIAverage samples:" << numSamples
              << " avgCount:" << numAvgCnt << " change measDelay from " << measDelay * 2 << " to " << measDelay;
        startTest(title.str().c_str(), NormalPinsA, useFakeTime, MeasIAverage, ChangeMeasureDelay);

        // [3] cache for delay and samples != existing HW state; cache for avgCount = existing HW state
        title.str(""); title.clear();
        title << "TC.MSEA." << testNum << "."<< ++subtestNum << ", MeasureIAverage avgCount:" << numAvgCnt
              << " change samples from " << changeSamples << " to " << numSamples
              << "; measDelay from " << changeMeasDelay << " to " << measDelay;
        startTest(title.str().c_str(), NormalPinsA, useFakeTime, MeasIAverage, ChangeDelaySamples);

        // [4] cache for delay, samples, avgCount != existing HW state (should yield maximum capture setup time)
        title.str(""); title.clear();
        title << "TC.MSEA." << testNum << "."<< ++subtestNum << ", MeasureIAverage change samples from " << changeSamples << " to " << numSamples
              << "; avgCnt from "<< changeAvgCnt << " to " << numAvgCnt << "; measDelay from " << changeMeasDelay << " to " << measDelay;
        startTest(title.str().c_str(), NormalPinsA, useFakeTime, MeasIAverage, ChangeDelaySamplesAvgCnt);
      }
    }
    // Restore defaults
    VI.SetTimeout(HCVI_TIMEOUT_DEF);
    VI.InitializeMeasure(testPins);
  }

  // -----------------------------------------------------------------------------------
  void doMeasureSamples(unsigned testNum, unsigned subtestNum, int maxSamples, bool doV)
  { //TODO: to check the implementation once API Benchmark scenario is ready
    PinML testPins;
    getPinsFromStrategy(NormalPinsA, testPins);

    VI.SetTimeout(50.0);
    VI.InitializeMeasure(testPins);

    // [1] cache for delay, samples, avgCount = existing HW state (should yield minimal capture setup time)
    for (int numSamples : {1, 16, 128, 1024, 8192}) {
      bool useFakeTime(maxSamples < numSamples);
      FloatM2D resultsM2D(testPins.GetNumPins(), numSamples, 0.0);
      for (int numAvgCnt : {1, 16, 32, 1024}) {
        double measDelay(500e-9 * numAvgCnt);
        VI.SetMeasureSamples(testPins, numSamples);
        VI.SetSamplesAverageCount(testPins, numAvgCnt);
        VI.SetMeasureDelay(testPins, measDelay);

        if(doV) {
          auto MeasVSamplesSE = [&](const PinSetupStruct pinStruct){ VI.MeasureVSamples(pinStruct.pins, resultsM2D, static_cast<FloatM2D>(UTL_VOID)); };
          // Set MeasureSamples, SamplesAverageCount and MeasureDelay to register
          VI.MeasureVSamples(testPins, resultsM2D, static_cast<FloatM2D>(UTL_VOID));
          std::stringstream title;
          title << "TC.MSES." << testNum << "."<< ++subtestNum << ", MeasureVSamples samples:" << numSamples
                << " avgCount:" << numAvgCnt << " measDelay:" << measDelay;
          startTest(title.str().c_str(), NormalPinsA, useFakeTime, MeasVSamplesSE);
        }
        else {
          auto MeasISamplesSE = [&](PinSetupStruct pinStruct){ VI.MeasureISamples(pinStruct.pins, resultsM2D, static_cast<FloatM2D>(UTL_VOID)); };
          // Set MeasureSamples, SamplesAverageCount and MeasureDelay to register
          VI.MeasureISamples(testPins, resultsM2D, static_cast<FloatM2D>(UTL_VOID));
          std::stringstream title;
          title << "TC.MSES." << testNum << "."<< ++subtestNum << ", MeasureISamples samples:" << numSamples
                << " avgCount:" << numAvgCnt << " measDelay:" << measDelay;
          startTest(title.str().c_str(), NormalPinsA, useFakeTime, MeasISamplesSE);
        }
      }
    }

    // change cache for delay, samples, avgCount vs existing HW state
    {
      const int numSamples(HCVI_MEASURE_SAMPLES_DEF);
      const int numAvgCnt(HCVI_SAMPLES_AVG_COUNT_DEF);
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
      if(doV) { // MeasureVSamples
        auto MeasVSamples = [&](PinSetupStruct pinStruct)   { VI.MeasureVSamples(pinStruct.pins, resultsM2D, static_cast<FloatM2D>(UTL_VOID));
                                                            };
        auto ChangeMeasureDelay = [&](PinSetupStruct pinStruct) {   VI.SetMeasureDelay(pinStruct.pins, changeMeasDelay);
                                                                    VI.MeasureVSamples(pinStruct.pins, resultsM2D, static_cast<FloatM2D>(UTL_VOID));
                                                                    VI.SetMeasureDelay(pinStruct.pins, measDelay);
                                                                };
        auto ChangeDelaySamples = [&](PinSetupStruct pinStruct) {   VI.SetMeasureDelay(pinStruct.pins, changeMeasDelay);
                                                                    VI.SetMeasureSamples(pinStruct.pins, changeSamples);
                                                                    VI.MeasureVSamples(pinStruct.pins, resultsChangeM2D, static_cast<FloatM2D>(UTL_VOID));
                                                                    VI.SetMeasureDelay(pinStruct.pins, measDelay);
                                                                    VI.SetMeasureSamples(pinStruct.pins, numSamples);
                                                                };
        auto ChangeDelaySamplesAvgCnt = [&](PinSetupStruct pinStruct) { VI.SetMeasureDelay(pinStruct.pins, changeMeasDelay);
                                                                        VI.SetMeasureSamples(pinStruct.pins, changeSamples);
                                                                        VI.SetSamplesAverageCount(pinStruct.pins, changeAvgCnt);
                                                                        VI.MeasureVSamples(pinStruct.pins, resultsChangeM2D, static_cast<FloatM2D>(UTL_VOID));
                                                                        VI.SetMeasureDelay(pinStruct.pins, measDelay);
                                                                        VI.SetMeasureSamples(pinStruct.pins, numSamples);
                                                                        VI.SetSamplesAverageCount(pinStruct.pins, numAvgCnt);
                                                                      };

        // Run once so hw state matches cache
        VI.MeasureVSamples(testPins, resultsM2D, static_cast<FloatM2D>(UTL_VOID));

        // [2] cache for delay != existing HW state; cache for samples, avgCount = existing HW state
        std::stringstream title;
        title << "TC.MSES." << testNum << "."<< ++subtestNum << ", MeasureVSamples samples:" << numSamples
              << " avgCount:" << numAvgCnt << " change measDelay from " << measDelay * 2 << " to " << measDelay;
        startTest(title.str().c_str(), NormalPinsA, useFakeTime, MeasVSamples, ChangeMeasureDelay);

        // [3] cache for delay and samples != existing HW state; cache for avgCount = existing HW state
        title.str(""); title.clear();
        title << "TC.MSES." << testNum << "."<< ++subtestNum << ", MeasureVSamples avgCount:" << numAvgCnt
              << " change samples from " << changeSamples << " to " << numSamples
              << "; measDelay from " << changeMeasDelay << " to " << measDelay;
        startTest(title.str().c_str(), NormalPinsA, useFakeTime, MeasVSamples, ChangeDelaySamples);

        // [4] cache for delay, samples, avgCount != existing HW state (should yield maximum capture setup time)
        title.str(""); title.clear();
        title << "TC.MSES." << testNum << "."<< ++subtestNum << ", MeasureVSamples change samples from " << changeSamples << " to " << numSamples
              << "; avgCnt from "<< changeAvgCnt << " to " << numAvgCnt << "; measDelay from " << changeMeasDelay << " to " << measDelay;
        startTest(title.str().c_str(), NormalPinsA, useFakeTime, MeasVSamples, ChangeDelaySamplesAvgCnt);
      }
      else {  // MeasureISamples
        auto MeasISamples = [&](PinSetupStruct pinStruct)   { VI.MeasureISamples(pinStruct.pins, resultsM2D, static_cast<FloatM2D>(UTL_VOID));
                                                            };
        auto ChangeMeasureDelay = [&](PinSetupStruct pinStruct) {   VI.SetMeasureDelay(pinStruct.pins, changeMeasDelay);
                                                                    VI.MeasureISamples(pinStruct.pins, resultsM2D, static_cast<FloatM2D>(UTL_VOID));
                                                                    VI.SetMeasureDelay(pinStruct.pins, measDelay);
                                                                };
        auto ChangeDelaySamples = [&](PinSetupStruct pinStruct) {   VI.SetMeasureDelay(pinStruct.pins, changeMeasDelay);
                                                                    VI.SetMeasureSamples(pinStruct.pins, changeSamples);
                                                                    VI.MeasureISamples(pinStruct.pins, resultsChangeM2D, static_cast<FloatM2D>(UTL_VOID));
                                                                    VI.SetMeasureDelay(pinStruct.pins, measDelay);
                                                                    VI.SetMeasureSamples(pinStruct.pins, numSamples);
                                                                };
        auto ChangeDelaySamplesAvgCnt = [&](PinSetupStruct pinStruct) { VI.SetMeasureDelay(pinStruct.pins, changeMeasDelay);
                                                                        VI.SetMeasureSamples(pinStruct.pins, changeSamples);
                                                                        VI.SetSamplesAverageCount(pinStruct.pins, changeAvgCnt);
                                                                        VI.MeasureISamples(pinStruct.pins, resultsChangeM2D, static_cast<FloatM2D>(UTL_VOID));
                                                                        VI.SetMeasureDelay(pinStruct.pins, measDelay);
                                                                        VI.SetMeasureSamples(pinStruct.pins, numSamples);
                                                                        VI.SetSamplesAverageCount(pinStruct.pins, numAvgCnt);
                                                                      };

        // Run once so hw state matches cache
        VI.MeasureISamples(testPins, resultsM2D, static_cast<FloatM2D>(UTL_VOID));

        // [2] cache for delay != existing HW state; cache for samples, avgCount = existing HW state
        std::stringstream title;
        title << "TC.MSES." << testNum << "."<< ++subtestNum << ", MeasureISamples samples:" << numSamples
              << " avgCount:" << numAvgCnt << " change measDelay from " << measDelay * 2 << " to " << measDelay;
        startTest(title.str().c_str(), NormalPinsA, useFakeTime, MeasISamples, ChangeMeasureDelay);

        // [3] cache for delay and samples != existing HW state; cache for avgCount = existing HW state
        title.str(""); title.clear();
        title << "TC.MSES." << testNum << "."<< ++subtestNum << ", MeasureISamples avgCount:" << numAvgCnt
              << " change samples from " << changeSamples << " to " << numSamples
              << "; measDelay from " << changeMeasDelay << " to " << measDelay;
        startTest(title.str().c_str(), NormalPinsA, useFakeTime, MeasISamples, ChangeDelaySamples);

        // [4] cache for delay, samples, avgCount != existing HW state (should yield maximum capture setup time)
        title.str(""); title.clear();
        title << "TC.MSES." << testNum << "."<< ++subtestNum << ", MeasureISamples change samples from " << changeSamples << " to " << numSamples
              << "; avgCnt from "<< changeAvgCnt << " to " << numAvgCnt << "; measDelay from " << changeMeasDelay << " to " << measDelay;
        startTest(title.str().c_str(), NormalPinsA, useFakeTime, MeasISamples, ChangeDelaySamplesAvgCnt);
      }
    }
    // Restore defaults
    VI.SetTimeout(HCVI_TIMEOUT_DEF);
    VI.InitializeMeasure(testPins);
  }

  // -----------------------------------------------------------------------------------
  void doStartMeasure(unsigned testNum, unsigned subtestNum, const VI_MEASURE_MODE measMode, const VI_MEASURE_TYPE measType)
  { //TODO: to check the implementation once API Benchmark scenario is ready
    PinML testPins;
    getPinsFromStrategy(NormalPinsA, testPins);

    VI.SetTimeout(50.0);
    VI.InitializeMeasure(testPins);

    // change cache for range, delay, samples, avgCount vs existing HW state
    {
      const int numSamples(HCVI_MEASURE_SAMPLES_DEF);
      const int numAvgCnt(HCVI_SAMPLES_AVG_COUNT_DEF);
      double measDelay(500e-9 * numAvgCnt);
      double measRange = (VI_MEASURE_I == measType) ? 5.0e-3 : 2.5;
      double measDelayChange(measDelay*2);
      double measRangeChange(measRange*2);
      double samplesChange(numSamples*2);
      double avgCntChange(numAvgCnt*2);

      bool useFakeTime(false);
      auto StartMeasureSE_with3Params = [&](PinSetupStruct pinStruct)  { VI.StartMeasure(pinStruct.pins, measType, measMode); };
      auto ClearMeasure   = [&](PinSetupStruct pinStruct)  { VI.ClearMeasurements(pinStruct.pins); };
      auto StartMeasureSE = [&](PinSetupStruct pinStruct)  {  VI.StartMeasure(pinStruct.pins, measType, measMode, measRange, numSamples, measDelay, numAvgCnt);
                                                           };
      auto ChangeRange    = [&](PinSetupStruct pinStruct)  {  VI.ClearMeasurements(pinStruct.pins);
                                                              VI.StartMeasure(pinStruct.pins, measType, measMode, measRangeChange, numSamples, measDelay, numAvgCnt);
                                                              // VI.Wait(pinStruct.pins); ok to call ClearMeasurements if acquisition didn't complete.
                                                              VI.ClearMeasurements(pinStruct.pins);
                                                           };
      auto ChangeSamples  = [&](PinSetupStruct pinStruct)  {  VI.ClearMeasurements(pinStruct.pins);
                                                              VI.StartMeasure(pinStruct.pins, measType, measMode, measRange, samplesChange, measDelay, numAvgCnt);
                                                              // VI.Wait(pinStruct.pins); ok to call ClearMeasurements if acquisition didn't complete.
                                                              VI.ClearMeasurements(pinStruct.pins);
                                                           };
      auto ChangeDelay    = [&](PinSetupStruct pinStruct)  {  VI.ClearMeasurements(pinStruct.pins);
                                                              VI.StartMeasure(pinStruct.pins, measType, measMode, measRange, numSamples, measDelayChange, numAvgCnt);
                                                              // VI.Wait(pinStruct.pins); ok to call ClearMeasurements if acquisition didn't complete.
                                                              VI.ClearMeasurements(pinStruct.pins);
                                                           };
      auto ChangeAvgCnt   = [&](PinSetupStruct pinStruct)  {  VI.ClearMeasurements(pinStruct.pins);
                                                              VI.StartMeasure(pinStruct.pins, measType, measMode, measRange, numSamples, measDelay, avgCntChange);
                                                              // VI.Wait(pinStruct.pins); ok to call ClearMeasurements if acquisition didn't complete.
                                                              VI.ClearMeasurements(pinStruct.pins);
                                                           };
      auto ChangeRangeSamplesDelayAvgCnt = [&](PinSetupStruct pinStruct)   {  VI.ClearMeasurements(pinStruct.pins);
                                                                              VI.StartMeasure(pinStruct.pins, measType, measMode, measRangeChange, samplesChange, measDelayChange, avgCntChange);
                                                                              // VI.Wait(pinStruct.pins); ok to call ClearMeasurements if acquisition didn't complete.
                                                                              VI.ClearMeasurements(pinStruct.pins);
                                                                           };

      // [1] Range, Samples, Delay, SamplesAverageCount don't need to be changed (HW already in desired setup).
      std::stringstream title;
      title << "TC.SMSE." << testNum << "."<< ++subtestNum << ", StartMeasure " << MeasTypeStr(measType) << " " << MeasModeStr(measMode)
            << " measRange " << measRange << " samples:" << numSamples << " avgCount:" << numAvgCnt << " measDelay:" << measDelay;
      startTest(title.str().c_str(), NormalPinsA, useFakeTime, StartMeasureSE_with3Params, ClearMeasure );

      // [2] Range changes; Samples, Delay, SamplesAverageCount don't need to be changed.
      title.str(""); title.clear();
      title << "TC.SMSE." << testNum << "."<< ++subtestNum << ", StartMeasure " << MeasTypeStr(measType) << " " << MeasModeStr(measMode)
            << " samples:" << numSamples << " avgCount:" << numAvgCnt << " measDelay:" << measDelay
            << " change range from " << measRangeChange << " to " << measRange;
      startTest(title.str().c_str(), NormalPinsA, useFakeTime, StartMeasureSE, ChangeRange);

      // [3] Samples changes; Range, Delay, SamplesAveraqeCount don't need to be changed.
      title.str(""); title.clear();
      title << "TC.SMSE." << testNum << "."<< ++subtestNum << ", StartMeasure " << MeasTypeStr(measType) << " " << MeasModeStr(measMode)
              << " measRrange:" << measRange << " avgCount:" << numAvgCnt << " measDelay:" << measDelay
              << " change sample from " << samplesChange << " to " << numSamples;
      startTest(title.str().c_str(), NormalPinsA, useFakeTime, StartMeasureSE, ChangeSamples);

      // [4] Delay changes; Range, Samples, SamplesAverageCount don't need to be changed.
      title.str(""); title.clear();
      title << "TC.SMSE." << testNum << "."<< ++subtestNum << ", StartMeasure " << MeasTypeStr(measType) << " " << MeasModeStr(measMode)
            << " measRange:" << measRange << " samples:" << numSamples << " avgCount:" << numAvgCnt
            << " change delay from " << measDelayChange << " to " << measDelay;
      startTest(title.str().c_str(), NormalPinsA, useFakeTime, StartMeasureSE, ChangeDelay);

      // [5] SamplesAverageCount changes; Range, Samples, Delay don't need to be changed.
      title.str(""); title.clear();
      title << "TC.SMSE." << testNum << "."<< ++subtestNum << ", StartMeasure " << MeasTypeStr(measType) << " " << MeasModeStr(measMode)
            << " measRange:" << measRange << " samples:" << numSamples << " measDelay:" << measDelay
            << " change avgCnt from " << avgCntChange << " to " << numAvgCnt;
      startTest(title.str().c_str(), NormalPinsA, useFakeTime, StartMeasureSE, ChangeAvgCnt);

      // [6] Range, Samples, Delay, SamplesAverageCount all need to be changed.
      title.str(""); title.clear();
      title << "TC.SMSE." << testNum << "."<< ++subtestNum << ", StartMeasure " << MeasTypeStr(measType) << " " << MeasModeStr(measMode)
            << " change measRange from "<< measRangeChange << " to " << measRange
            << "; samples from "<< samplesChange << " to"  << numSamples
            << "; avgCount from " << avgCntChange << " to " << numAvgCnt
            << "; measDelay from " << measDelayChange << " to " << measDelay;
      startTest(title.str().c_str(), NormalPinsA, useFakeTime, StartMeasureSE, ChangeRangeSamplesDelayAvgCnt);
    }
    // Restore defaults
    VI.SetTimeout(HCVI_TIMEOUT_DEF);
    VI.InitializeMeasure(testPins);
  }

  // -----------------------------------------------------------------------------------
  void doStartMeasureTrigger(unsigned testNum, unsigned subtestNum, const VI_MEASURE_MODE measMode, const VI_MEASURE_TYPE measType, const VI_TRIGGER_TYPE TriggerType)
  { //TODO: to check the implementation once API Benchmark scenario is ready
    IMPORT_UT_CONTEXT();

    PinML testPins;
    getPinsFromStrategy(NormalPinsA, testPins);

    // Load the Sync Table in preparation for Trigger API related testing (no errors expected from the loading of this table)
    UnitTestSetupObjects setupObjects("SyncTable1_gang0");
    // TODO: enable when ganging configuration is supported
    // UnitTestSetupObjects setupObjects(viHcviGangNum == 0 ? "SyncTable1_gang0" :
    //                                   viHcviGangNum == 2 ? "SyncTable1_gang2" :
    //                                   viHcviGangNum == 3 ? "SyncTable1_gang3" :
    //                                   viHcviGangNum == 4 ? "SyncTable1_gang4" : "SyncTable1_gang0");
    CHECK(setupObjects.Valid());

    StringS syncRef;
    const PinML& trigPin("sysTrigOutShared");

    switch (viHcviGangNum) {
      case 0: syncRef = "SyncRef_gang0"; break;
      // TODO: enable when ganging configuration is supported
      // case 2: syncRef = "SyncRef_gang2"; break;
      // case 3: syncRef = "SyncRef_gang3"; break;
      // case 4: syncRef = "SyncRef_gang4"; break;
      default: syncRef = "SyncRef_gang0"; break;
    }

    VI.ConnectMeasureTrigger(testPins, TriggerType, syncRef);
    SYS.ConnectSyncRef(trigPin, syncRef);

    VI.SetTimeout(50.0);
    VI.InitializeMeasure(testPins);

    // change cache for range, delay, samples, avgCount vs existing HW state
    {
      const int numSamples(HCVI_MEASURE_SAMPLES_DEF);
      const int numAvgCnt(HCVI_SAMPLES_AVG_COUNT_DEF);
      double measDelay(500e-9 * numAvgCnt);
      double measRange = (VI_MEASURE_I == measType) ? 5.0e-3 : 2.5;
      double measDelayChange(measDelay*2);
      double measRangeChange(measRange*2);
      double samplesChange(numSamples*2);
      double avgCntChange(numAvgCnt*2);

      bool useFakeTime(false);
      auto StartMeasureSE_with3Params = [&](PinSetupStruct pinStruct)  { VI.StartMeasure(pinStruct.pins, measType, measMode); };
      auto ClearMeasure   = [&](PinSetupStruct pinStruct)  { VI.ClearMeasurements(pinStruct.pins); };
      auto StartMeasureSE = [&](PinSetupStruct pinStruct)  { VI.StartMeasure(pinStruct.pins, measType, measMode, measRange, numSamples, measDelay, numAvgCnt);
                                                           };
      auto ChangeRangeSamplesDelayAvgCnt = [&](PinSetupStruct pinStruct)   {  VI.ClearMeasurements(pinStruct.pins);
                                                                              VI.StartMeasure(pinStruct.pins, measType, measMode, measRangeChange, samplesChange, measDelayChange, avgCntChange);
                                                                              // VI.Wait(pinStruct.pins); ok to call ClearMeasurements if acquisition didn't complete.
                                                                              VI.ClearMeasurements(pinStruct.pins);
                                                                           };

      // [1] Range, Samples, Delay, SamplesAverageCount don't need to be changed (HW already in desired setup).
      std::stringstream title;
      title << "TC.SMSE." << testNum << "."<< ++subtestNum << ", StartMeasure " << TriggerTypeStr(TriggerType) << " " << MeasTypeStr(measType) << " " << MeasModeStr(measMode)
            << " measRange " << measRange << " samples:" << numSamples << " avgCount:" << numAvgCnt << " measDelay:" << measDelay;
        startTestWithFakePostDelayReport(title.str().c_str(), NormalPinsA, useFakeTime, StartMeasureSE_with3Params, ClearMeasure);

      // [2]] Range, Samples, Delay, SamplesAverageCount all need to be changed.
      title.str(""); title.clear();
      title << "TC.SMSE." << testNum << "."<< ++subtestNum << ", StartMeasure " << TriggerTypeStr(TriggerType) << " " << MeasTypeStr(measType) << " " << MeasModeStr(measMode)
            << " change measRange from "<< measRangeChange << " to " << measRange
            << "; samples from "<< samplesChange << " to"  << numSamples
            << "; avgCount from " << avgCntChange << " to " << numAvgCnt
            << "; measDelay from " << measDelayChange << " to " << measDelay;
      startTestWithFakePostDelayReport(title.str().c_str(), NormalPinsA, useFakeTime, StartMeasureSE, ChangeRangeSamplesDelayAvgCnt);
    }
    // Restore defaults
    VI.SetTimeout(HCVI_TIMEOUT_DEF);
    VI.InitializeMeasure(testPins);
    VI.DisconnectMeasureTrigger(testPins, TriggerType);
    SYS.DisconnectSyncRef(trigPin);
  }

  // -----------------------------------------------------------------------------------
  void doReadMeasure(unsigned testNum, unsigned subtestNum, const VI_MEASURE_MODE measMode, const VI_MEASURE_TYPE measType, int maxSamples)
  { //TODO: to check the implementation once API Benchmark scenario is ready
    PinML testPins;
    getPinsFromStrategy(NormalPinsA, testPins);

    double measRange = (VI_MEASURE_I == measType) ? 5.0e-3 : 2.5;

    for (int numSamples : {1, 16, 128, 1024, 8192})
    {
        bool useFakeTime(maxSamples < numSamples);
        for (int numAvgCnt : {1, 16, 32, 1024})
        {
            double measDelay(500e-9 * numAvgCnt);

            // VI.ClearMeasurements(testPins);
            // VI.StartMeasure(testPins, measType, measMode, measRange, numSamples, measDelay, numAvgCnt);

            switch (measMode) {
                case VI_MEASURE_AVERAGE:
                {
                    FloatM1D resultM1D(testPins.GetNumPins(), 0.0);
                    auto ReadMeasure = [&](PinSetupStruct pinStruct) { VI.ReadMeasureAverage(pinStruct.pins, resultM1D, static_cast<FloatM1D>(UTL_VOID)); };
                    std::stringstream title;
                    title << "TC.RMA." << testNum << "."<< ++subtestNum << ", ReadMeasureAverage samples:" << numSamples << " avgCount:" << numAvgCnt;
                    if(false == useFakeTime) {
                        VI.SetTimeout(GetAcqTime(numSamples, numAvgCnt, measDelay, true));
                        VI.ClearMeasurements(testPins);
                        VI.StartMeasure(testPins, measType, measMode, measRange, numSamples, measDelay, numAvgCnt);
                        VI.Wait(testPins);
                    }
                    startTest(title.str().c_str(), NormalPinsA, useFakeTime, ReadMeasure);
                    break;
                }
                case VI_MEASURE_SAMPLES:
                {
                    int resultSize(numSamples);
                    if (measType == VI_MEASURE_V_I) {
                        resultSize = numSamples * 2;
                    }
                    FloatM2D resultM2D(testPins.GetNumPins(), resultSize, 0.0);
                    auto ReadMeasure = [&](PinSetupStruct pinStruct) { VI.ReadMeasureSamples(pinStruct.pins, resultM2D, static_cast<FloatM1D>(UTL_VOID)); };
                    std::stringstream title;
                    title << "TC.RMS." << testNum << "."<< ++subtestNum << ", ReadMeasureSamples samples:" << numSamples << " avgCount:" << numAvgCnt;
                    if(false == useFakeTime) {
                        VI.SetTimeout(GetAcqTime(numSamples, numAvgCnt, measDelay, false));
                        VI.ClearMeasurements(testPins);
                        VI.StartMeasure(testPins, measType, measMode, measRange, numSamples, measDelay, numAvgCnt);
                        VI.Wait(testPins);
                    }
                    startTest(title.str().c_str(), NormalPinsA, useFakeTime, ReadMeasure);
                    break;
                };
            };
        }
    }
    // Restore defaults
    VI.SetTimeout(HCVI_TIMEOUT_DEF);
    VI.InitializeMeasure(testPins);
  }

}

// -----------------------------------------------------------------------------------
// Check Loadboard, Must be first test and cannot be by-passed
// -----------------------------------------------------------------------------------
TEST(AdapterBoardCheck)
{
  PrintTestName(true);
  doNotRunHUT = false;  // initialze back to false for opvar changes.

  const char* pnumBrds(getenv("viHcviNumBoards"));
  const char* pnumSites(getenv("viHcviNumSites"));
  const char* pgangNum(getenv("viHcviGangNum"));

  if (pnumBrds)
    viHcviNumBoards = atoi(pnumBrds);
  else
    viHcviNumBoards = intVar("AdapterBoardCheck_NumBoards");

  if (pnumSites)
    viHcviNumSites = atoi(pnumSites);
  else
    viHcviNumSites = intVar("AdapterBoardCheck_NumSites");

  if (pgangNum)
    viHcviGangNum = atoi(pgangNum);
  else
    viHcviGangNum = intVar("AdapterBoardCheck_GangNum");

  // For the Adapterboard test the header information needs to come after boards, sites, and gang are set as global variables.
  printTestHeaderInformation();
  // TODO: Validate the Loadboard

  UT_LoadBoardInfo(); // display load board info; no pass/fail needed

  // Check for HCVI boards
  const int MAX_BOARDS_TO_USE(2);
  int numHcviBoards(0);
  int cnt(0);
  Core::Resource allRsrcs("AllSystemResources");
  for (Core::SlotRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
    if (cnt < MAX_BOARDS_TO_USE) {
      Core::InstrumentInfo const &iInfo(rItr.getInstrInfo());
      Core::InstrumentId const &id(iInfo.getId());
      const std::string &partName(id.partName());

      if (partName == "PHX_HCVI") {
        ++numHcviBoards;
        ++cnt;
      }
    }
  }

  if (numHcviBoards == 0) {
    std::cout << "Skipping HUT run, no HCVI boards found." << std::endl;
    doNotRunHUT = true;
    return;
  }

  int maxSitesToTest(0);
  int maxBrdsToTest(0);
  // Determine max boards and sites available for testing
  // TODO: Update when more than 2 sites are supported
  if (numHcviBoards) {
    if (viHcviNumBoards < MAX_BOARDS_TO_USE) {
      maxSitesToTest = 2;
      maxBrdsToTest =  1;
    }
    else if(numHcviBoards >= MAX_BOARDS_TO_USE) {
    maxSitesToTest = 2;
    maxBrdsToTest = 2;
    }
    else {
    maxSitesToTest = 2;
    maxBrdsToTest = 1;
    }
  }

  std::cout << "Maximum Boards can be Configured for Test: " << maxBrdsToTest << " Maximum Sites can be Configured for Test: " << maxSitesToTest << std::endl;

  if (viHcviNumBoards > maxBrdsToTest) {
    std::cout << "Skipping HUT run, Too many boards requested. Requested boards: " << viHcviNumBoards << " detected boards: " << maxBrdsToTest << std::endl;
    doNotRunHUT = true;
    return;
  }

  if (viHcviNumSites > maxSitesToTest) {
    std::cout << "Skipping HUT run, Too many sites requested than resources available. Requested sites: " << viHcviNumSites << " detected sites: " << maxSitesToTest << std::endl;
    doNotRunHUT = true;
    return;
  }

  std:: string defaultLB("brd1_1site_gang0"); // safe adapterboard to load in case a selected adapterboard has insufficient resources.

  std::stringstream needAdapterboard;
  needAdapterboard << "brd" << viHcviNumBoards << "_" << viHcviNumSites << "site_gang" << viHcviGangNum;

  const Adapterboard desiredAdapterboard = Adapterboard::Find(needAdapterboard.str().c_str());
  CHECK(desiredAdapterboard.Valid());
  if ( !desiredAdapterboard.Valid() ) {
    doNotRunHUT = false;
    VERBOSE_TEXT(std::cout << "skipping - Failed to activate required Adapterboard " << needAdapterboard.str() << std::endl);
    SetActiveAdapterboard(defaultLB.c_str());  // Set default adapterboard so we can update on the next run.
    return;
  }

  bool validAdapterboard = SetActiveAdapterboard(needAdapterboard.str().c_str());
  if (!validAdapterboard) {
    doNotRunHUT = false;
    VERBOSE_TEXT(std::cout << "skipping - Failed to activate required Adapterboard " << needAdapterboard.str() << std::endl);
    SetActiveAdapterboard(defaultLB.c_str());  // Set default adapterboard so we can update on the next run.
    return;
  }

}

// -----------------------------------------------------------------------------------
// Must be second test and cannot be by-passed.
// -----------------------------------------------------------------------------------
TEST(InstrumentBoardInfo)
{
  PrintTestName(true);
  printTestHeaderInformation();

  if (doNotRunHUT) {
    std::cout << "Skipping HUT run" << std::endl;
    return;
  }

  static int loopNo(0);
  loopNo += 1;
  std::cout << "\n###################### Loop " << std::setw(3) << loopNo << " ################################" << std::endl;
  if (1 == loopNo) {
    time_t timev;
    time(&timev);
    char time_buf[128];
    struct tm tmp;
    std::cout<< "Build: "<< ev_GetTargetName()<<"  Date: "<<asctime_r(localtime_r(&timev, &tmp), time_buf); // asctime_r terminates with \n.
    std::cout<<"Host: "<<SYS.GetTesterName()<<std::endl;
    std::cout<<"TP: "<<SYS.GetProgramPath()<<SYS.GetProgramFileName()<<std::endl;
  }

  //TODO: Display and check instrument board info
  //TODO: Add the fpga version checker

}

// -----------------------------------------------------------------------------------
TEST(EnableSimTrace)
{
  if (doNotRunHUT) {
    std::cout << "Skipping HUT run" << std::endl;
    return;
  }

  enableSimTrace = false;
  PrintTestName(true);
  enableSimTrace = true;
  std::cout << "SimTrace has been enabled!\n";

  PinML testPins;
  getPinsFromStrategy(NormalPinsA, testPins);

  if (regBusForTraceMark == NULL)
  {
    const utl_IPinML iPinML = UTL_GetInternalPinML(testPins);
    Core::Resource pinRsrc(iPinML.GetFilteredTesterBusResource());
    for (Core::SlotRsrcIter slotItr(pinRsrc); !slotItr.atEnd(); ++slotItr) {
      IntS slot = slotItr.getSlotId();
      Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
      Core::RegisterBus &vicRegBus(instr->getRegisterBusByName("Seg1"));
      regBusForTraceMark = &vicRegBus;
    }
  }
}

// -----------------------------------------------------------------------------------
// No-Op test to cause test infrastructure initialization so TTR APIs show their actual time
// Cannot disable this test.  Needs to be the first test ran that uses startTest.
TEST(NoOp)
{
  PrintTestName(true);
  printTestHeaderInformation();

  if (doNotRunHUT) {
    std::cout << "Skipping HUT run" << std::endl;
    return;
  }

  bool useFakeTime(false);
  auto NoOp = [](PinSetupStruct pinStruct){  };
  startTest("TC.NoOp.1, NoOp ", NormalPinsA, useFakeTime, NoOp);
  std::stringstream title;
  title << "TC.NoOp.2, NoOp with Fake Post Delay Report " << PinStrategyStr(NormalPinsA);
  startTestWithFakePostDelayReport(title.str().c_str(), NormalPinsA, useFakeTime, NoOp);

  startTest("TC.NoOp.3, NoOp (Port AB) ", NormalPinsAB, useFakeTime, NoOp);
  title.str(""); title.clear();
  title << "TC.NoOp.4, NoOp with Fake Post Delay Report " << PinStrategyStr(NormalPinsAB);
  startTestWithFakePostDelayReport(title.str().c_str(), NormalPinsAB, useFakeTime, NoOp);


  // TODO: To be removed once the API Benchmark scenario tests are iplemented - need to call once to avoid unused function warnings
  unsigned testNum(1);
  unsigned subtestStartNum(0);
  bool doVMeasure(true);
  doMeasureAverage(testNum, subtestStartNum, 128, doVMeasure);
  doMeasureSamples(testNum, subtestStartNum, 128, doVMeasure);
  doStartMeasure(testNum, subtestStartNum, VI_MEASURE_AVERAGE, VI_MEASURE_V);
  doStartMeasureTrigger(testNum, subtestStartNum, VI_MEASURE_AVERAGE, VI_MEASURE_V, VI_TRIGGER_START);
  doReadMeasure(++testNum, subtestStartNum, VI_MEASURE_AVERAGE, VI_MEASURE_V, 128);
}