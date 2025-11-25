/*************************************************************************\
* (c) Copyright 2022-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "viVi100Benchmark.h"

namespace
{
    // -----------------------------------------------------------------------------------
    void GetPinsFromStrategy(const vi100PinStrategy pinStrategy, PinML& testPins, PinML& testRefPins) {
        static const PinML NonDiffPins_gang0("NonDiffPins_gang0");
        static const PinML NonDiffPins_gang2("NonDiffPins_gang2");
        static const PinML NonDiffPins_gang3("NonDiffPins_gang3");
        static const PinML NonDiffPins_gang4("NonDiffPins_gang4");
        static const PinML VDiffBelowPins_gang0("VDiffBelowPins_gang0");
        static const PinML VDiffBelowPins_gang2("VDiffBelowPins_gang2");
        static const PinML VDiffBelowPins_gang3("VDiffBelowPins_gang3");
        static const PinML VDiffBelowPins_gang4("VDiffBelowPins_gang4");
        static const PinML VDiffBelowRefPins_gang0("VDiffBelowRefPins_gang0");
        static const PinML VDiffBelowRefPins_gang2("VDiffBelowRefPins_gang2");
        static const PinML VDiffBelowRefPins_gang3("VDiffBelowRefPins_gang3");
        static const PinML VDiffBelowRefPins_gang4("VDiffBelowRefPins_gang4");
        static const PinML VDiffBelowStackPins_gang0("VDiffBelowStackPins_gang0");
        static const PinML VDiffBelowStackPins_gang2("VDiffBelowStackPins_gang2");
        static const PinML VDiffBelowStackPins_gang3("VDiffBelowStackPins_gang3");
        static const PinML VDiffBelowStackPins_gang4("VDiffBelowStackPins_gang4");
        static const PinML VDiffBelowStackRefPins_gang0("VDiffBelowStackRefPins_gang0");
        static const PinML VDiffBelowStackRefPins_gang2("VDiffBelowStackRefPins_gang2");
        static const PinML VDiffBelowStackRefPins_gang3("VDiffBelowStackRefPins_gang3");
        static const PinML VDiffBelowStackRefPins_gang4("VDiffBelowStackRefPins_gang4");
        static const PinML VDiffAbovePins_gang0("VDiffAbovePins_gang0");
        static const PinML VDiffAbovePins_gang2("VDiffAbovePins_gang2");
        static const PinML VDiffAbovePins_gang3("VDiffAbovePins_gang3");
        static const PinML VDiffAbovePins_gang4("VDiffAbovePins_gang4");
        static const PinML VDiffAboveRefPins_gang0("VDiffAboveRefPins_gang0");
        static const PinML VDiffAboveRefPins_gang2("VDiffAboveRefPins_gang2");
        static const PinML VDiffAboveRefPins_gang3("VDiffAboveRefPins_gang3");
        static const PinML VDiffAboveRefPins_gang4("VDiffAboveRefPins_gang4");
        static const PinML VDiffAboveStackPins_gang0("VDiffAboveStackPins_gang0");
        static const PinML VDiffAboveStackPins_gang2("VDiffAboveStackPins_gang2");
        static const PinML VDiffAboveStackPins_gang3("VDiffAboveStackPins_gang3");
        static const PinML VDiffAboveStackPins_gang4("VDiffAboveStackPins_gang4");
        static const PinML VDiffAboveStackRefPins_gang0("VDiffAboveStackRefPins_gang0");
        static const PinML VDiffAboveStackRefPins_gang2("VDiffAboveStackRefPins_gang2");
        static const PinML VDiffAboveStackRefPins_gang3("VDiffAboveStackRefPins_gang3");
        static const PinML VDiffAboveStackRefPins_gang4("VDiffAboveStackRefPins_gang4");

        // set testPins base on pinStrategy and gangNumber
        testPins.Erase();
        testRefPins.Erase();
        switch(pinStrategy) {
            case NonDiffPins:
                switch (vi100GangNum) {
                    case 0: testPins = NonDiffPins_gang0; break;
                    case 2: testPins = NonDiffPins_gang2; break;
                    case 3: testPins = NonDiffPins_gang3; break;
                    case 4: testPins = NonDiffPins_gang4; break;
                }
                break;
            case VDiffBelowPins:
            case VDiffWithDmmPins:
                switch (vi100GangNum) {
                    case 0: testPins = VDiffBelowPins_gang0; testRefPins = VDiffBelowRefPins_gang0; break;
                    case 2: testPins = VDiffBelowPins_gang2; testRefPins = VDiffBelowRefPins_gang2; break;
                    case 3: testPins = VDiffBelowPins_gang3; testRefPins = VDiffBelowRefPins_gang3; break;
                    case 4: testPins = VDiffBelowPins_gang4; testRefPins = VDiffBelowRefPins_gang4; break;
                }
                break;
            case VDiffBelowStackPins:
                switch (vi100GangNum) {
                    case 0: testPins = VDiffBelowStackPins_gang0; testRefPins = VDiffBelowStackRefPins_gang0; break;
                    case 2: testPins = VDiffBelowStackPins_gang2; testRefPins = VDiffBelowStackRefPins_gang2; break;
                    case 3: testPins = VDiffBelowStackPins_gang3; testRefPins = VDiffBelowStackRefPins_gang3; break;
                    case 4: testPins = VDiffBelowStackPins_gang4; testRefPins = VDiffBelowStackRefPins_gang4; break;
                }
                break;
            case VDiffAbovePins:
                switch (vi100GangNum) {
                    case 0: testPins = VDiffAbovePins_gang0; testRefPins = VDiffAboveRefPins_gang0; break;
                    case 2: testPins = VDiffAbovePins_gang2; testRefPins = VDiffAboveRefPins_gang2; break;
                    case 3: testPins = VDiffAbovePins_gang3; testRefPins = VDiffAboveRefPins_gang3; break;
                    case 4: testPins = VDiffAbovePins_gang4; testRefPins = VDiffAboveRefPins_gang4; break;
                }
                break;
            case VDiffAboveStackPins:
                switch (vi100GangNum) {
                    case 0: testPins = VDiffAboveStackPins_gang0; testRefPins = VDiffAboveStackRefPins_gang0; break;
                    case 2: testPins = VDiffAboveStackPins_gang2; testRefPins = VDiffAboveStackRefPins_gang2; break;
                    case 3: testPins = VDiffAboveStackPins_gang3; testRefPins = VDiffAboveStackRefPins_gang3; break;
                    case 4: testPins = VDiffAboveStackPins_gang4; testRefPins = VDiffAboveStackRefPins_gang4; break;
                }
                break;
        }
    }

    // -----------------------------------------------------------------------------------
    void StartTestWithFakePostDelayReport(const char* title, const vi100PinStrategy pinStrategy, const bool useFakeTime, const TTRTestTarget& target, const TTRSetup& preSetup = emptySetup, const TTRSetup& postSetup = emptySetup)
    {
        StartTestWithPostDelayReport(title, pinStrategy, useFakeTime, target, preSetup, postSetup, false);
    }

    // -----------------------------------------------------------------------------------
    void LevelsPinGroupSupport(PinML testPins, const std::string& name)
    {
        ::Levels* levels(nullptr);
        BaseSymbol *symb = TR_FindSymbol(name.c_str());
        if (symb != NULL) {
            if (symb->GetType() == EV_LEVELS) {
                 levels = static_cast<::Levels*>(symb);
            }
        }

        if (levels != nullptr) {
            // std::cout << "levels: " << levels->GetName() << std::endl;
            std::ostringstream stm;
            utl_IPinML ipins = UTL_GetInternalPinML(testPins);
            ipins.DisableInvalidPins();
            unsigned cnt(0);
            utl_IPinMLIter piter = (ipins.Begin());
            SITE firstSite((*piter).GetSite());
            for (; !piter.End(); ++piter) {
                if (firstSite == (*piter).GetSite()) {
                    if (cnt) {
                        stm << "+";
                    }
                    stm << (*piter).GetPinName();
                    ++cnt;
                }
            }
            // std::cout << "pin string: " << stm.str() << std::endl;
            int numColumns = levels->GetNumOfColumns();
            for (int col(0); col < numColumns; ++ col) {
                // std::cout << "col: " << col << std::endl;
                // std::cout << "old pinGroup: (" << levels->GetPinGroupStr(col) << ")" << std::endl;
                levels->ChangePinGroup(col, stm.str().c_str());
                // std::cout << "new pinGroup: " << levels->GetPinGroupStr(col) << std::endl;
            }
        }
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
            case VI_MEASURE_VDIFF:
                result = "VI_MEASURE_VDIFF";
                break;
            case VI_MEASURE_I_VDIFF:
                result = "VI_MEASURE_I_VDIFF";
                break;
            default:
                result = "Not Supported!";
                break;
        };
        return result;
    }

    // -----------------------------------------------------------------------------------
    std::string PinStrategyStr(vi100PinStrategy pinStrategy)
    {
        std::string result;
        switch (pinStrategy) {

            case NonDiffPins:
                result = "NonDiffPins";
                break;
            case VDiffBelowPins:
                result = "VDiffBelowPins";
                break;
            case VDiffBelowStackPins:
                result = "VDiffBelowStackPins";
                break;
            case VDiffAbovePins:
                result = "VDiffAbovePins";
                break;
            case VDiffAboveStackPins:
                result = "VDiffAboveStackPins";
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

    enum TRIGGER_TYPE {
        TRIGGER_START,
        TRIGGER_STEP,
        NO_EXTERNAL_TRIGGER
    };

    std::string TriggerTypeEnumStr(TRIGGER_TYPE TriggerType)
    {
        std::string result;
        switch (TriggerType) {
            case VI_TRIGGER_START:
                result = "VI_TRIGGER_START";
                break;
            case VI_TRIGGER_STEP:
                result = "VI_TRIGGER_STEP";
                break;
            case NO_EXTERNAL_TRIGGER:
                result = "NO_EXTERNAL_TRIGGER";
                break;
            default:
                result = "Not Supported!";
                break;
        };
        return result;
    }

    // -----------------------------------------------------------------------------------
    std::string WaveformTypeStr(VIWaveformTypeS waveformType)
    {
        std::string result;
        switch (waveformType) {
            case VI_WAVEFORM_RAMP:
                result = "VI_WAVEFORM_RAMP";
                break;
            case VI_WAVEFORM_TRIANGLE:
                result = "VI_WAVEFORM_TRIANGLE";
                break;
            default:
                result = "Not Supported!";
                break;
        };
        return result;
    }

    // -----------------------------------------------------------------------------------
    std::string ViAlarmStr(VI_ALARMS alarmType)
    {
        std::string result;
        switch (alarmType) {
            case VI_ALARM_CLAMP_MAX:
                result = "VI_ALARM_CLAMP_MAX";
                break;
            case VI_ALARM_GATE:
                result = "VI_ALARM_GATE";
                break;
            case VI_ALARM_MEASURE_OVERFLOW:
                result = "VI_ALARM_MEASURE_OVERFLOW";
                break;
            case VI_ALARM_MEASURE_TRIGGER:
                result = "VI_ALARM_MEASURE_TRIGGER";
                break;
            case VI_ALARM_SOURCE_TRIGGER:
                result = "VI_ALARM_SOURCE_TRIGGER";
                break;
            default:
                result = "UNKNOWN_ALARM";
                break;
        };
        return result;
    }

    // -----------------------------------------------------------------------------------
    void DoMeasureAverage(unsigned testNum, unsigned subtestNum, int maxSamples, bool doV)
    {
        PinML testPins;
        PinML testRefPins;
        GetPinsFromStrategy(NonDiffPins, testPins, testRefPins);

        VI.SetTimeout(50.0);
        VI.InitializeMeasure(testPins);
        FloatM1D resultsM1D(testPins.GetNumPins(), 0.0);

        // [1] cache for delay, samples, avgCount = existing HW state (should yield minimal capture setup time)
        for (int numSamples : {1, 16, 128, 1024, 8192})
        {
            bool useFakeTime(maxSamples < numSamples);
            for (int numAvgCnt : {1, 16, 32, 1024})
            {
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
                    StartTest(title.str().c_str(), NonDiffPins, useFakeTime, MeasVAverageSE);
                }
                else {
                    auto MeasIAverageSE = [&](PinSetupStruct pinStruct){ VI.MeasureIAverage(pinStruct.pins, resultsM1D, static_cast<FloatM1D>(UTL_VOID)); };
                    // Set MeasureSamples, SamplesAverageCount and MeasureDelay to register
                    VI.MeasureIAverage(testPins, resultsM1D, static_cast<FloatM1D>(UTL_VOID));
                    std::stringstream title;
                    title << "TC.MSEA." << testNum << "."<< ++subtestNum << ", MeasureIAverage samples:" << numSamples
                          << " avgCount:" << numAvgCnt << " measDelay:" << measDelay;
                    StartTest(title.str().c_str(), NonDiffPins, useFakeTime, MeasIAverageSE);
                }
            }
        }

        // change cache for delay, samples, avgCount vs existing HW state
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
                StartTest(title.str().c_str(), NonDiffPins, useFakeTime, MeasVAverage, ChangeMeasureDelay);

                // [3] cache for delay and samples != existing HW state; cache for avgCount = existing HW state
                title.str(""); title.clear();
                title << "TC.MSEA." << testNum << "."<< ++subtestNum << ", MeasureVAverage avgCount:" << numAvgCnt
                        << " change samples from " << changeSamples << " to " << numSamples
                        << "; measDelay from " << changeMeasDelay << " to " << measDelay;
                StartTest(title.str().c_str(), NonDiffPins, useFakeTime, MeasVAverage, ChangeDelaySamples);

                // [4] cache for delay, samples, avgCount != existing HW state (should yield maximum capture setup time)
                title.str(""); title.clear();
                title << "TC.MSEA." << testNum << "."<< ++subtestNum << ", MeasureVAverage change samples from " << changeSamples << " to " << numSamples
                        << "; avgCnt from "<< changeAvgCnt << " to " << numAvgCnt << "; measDelay from " << changeMeasDelay << " to " << measDelay;
                StartTest(title.str().c_str(), NonDiffPins, useFakeTime, MeasVAverage, ChangeDelaySamplesAvgCnt);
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
                StartTest(title.str().c_str(), NonDiffPins, useFakeTime, MeasIAverage, ChangeMeasureDelay);

                // [3] cache for delay and samples != existing HW state; cache for avgCount = existing HW state
                title.str(""); title.clear();
                title << "TC.MSEA." << testNum << "."<< ++subtestNum << ", MeasureIAverage avgCount:" << numAvgCnt
                        << " change samples from " << changeSamples << " to " << numSamples
                        << "; measDelay from " << changeMeasDelay << " to " << measDelay;
                StartTest(title.str().c_str(), NonDiffPins, useFakeTime, MeasIAverage, ChangeDelaySamples);

                // [4] cache for delay, samples, avgCount != existing HW state (should yield maximum capture setup time)
                title.str(""); title.clear();
                title << "TC.MSEA." << testNum << "."<< ++subtestNum << ", MeasureIAverage change samples from " << changeSamples << " to " << numSamples
                        << "; avgCnt from "<< changeAvgCnt << " to " << numAvgCnt << "; measDelay from " << changeMeasDelay << " to " << measDelay;
                StartTest(title.str().c_str(), NonDiffPins, useFakeTime, MeasIAverage, ChangeDelaySamplesAvgCnt);
            }
        }
        // Restore defaults
        VI.SetTimeout(VI100_DEF_TIMEOUT);
        VI.InitializeMeasure(testPins);
    }

    // -----------------------------------------------------------------------------------
    void DoMeasureSamples(unsigned testNum, unsigned subtestNum, int maxSamples, bool doV)
    {
        PinML testPins;
        PinML testRefPins;
        GetPinsFromStrategy(NonDiffPins, testPins, testRefPins);

        VI.SetTimeout(50.0);
        VI.InitializeMeasure(testPins);

        // [1] cache for delay, samples, avgCount = existing HW state (should yield minimal capture setup time)
        for (int numSamples : {1, 16, 128, 1024, 8192})
        {
            bool useFakeTime(maxSamples < numSamples);
            FloatM2D resultsM2D(testPins.GetNumPins(), numSamples, 0.0);
            for (int numAvgCnt : {1, 16, 32, 1024})
            {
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
                    StartTest(title.str().c_str(), NonDiffPins, useFakeTime, MeasVSamplesSE);
                }
                else {
                    auto MeasISamplesSE = [&](PinSetupStruct pinStruct){ VI.MeasureISamples(pinStruct.pins, resultsM2D, static_cast<FloatM2D>(UTL_VOID)); };
                    // Set MeasureSamples, SamplesAverageCount and MeasureDelay to register
                    VI.MeasureISamples(testPins, resultsM2D, static_cast<FloatM2D>(UTL_VOID));
                    std::stringstream title;
                    title << "TC.MSES." << testNum << "."<< ++subtestNum << ", MeasureISamples samples:" << numSamples
                          << " avgCount:" << numAvgCnt << " measDelay:" << measDelay;
                    StartTest(title.str().c_str(), NonDiffPins, useFakeTime, MeasISamplesSE);
                }
            }
        }

        // change cache for delay, samples, avgCount vs existing HW state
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
                StartTest(title.str().c_str(), NonDiffPins, useFakeTime, MeasVSamples, ChangeMeasureDelay);

                // [3] cache for delay and samples != existing HW state; cache for avgCount = existing HW state
                title.str(""); title.clear();
                title << "TC.MSES." << testNum << "."<< ++subtestNum << ", MeasureVSamples avgCount:" << numAvgCnt
                        << " change samples from " << changeSamples << " to " << numSamples
                        << "; measDelay from " << changeMeasDelay << " to " << measDelay;
                StartTest(title.str().c_str(), NonDiffPins, useFakeTime, MeasVSamples, ChangeDelaySamples);

                // [4] cache for delay, samples, avgCount != existing HW state (should yield maximum capture setup time)
                title.str(""); title.clear();
                title << "TC.MSES." << testNum << "."<< ++subtestNum << ", MeasureVSamples change samples from " << changeSamples << " to " << numSamples
                        << "; avgCnt from "<< changeAvgCnt << " to " << numAvgCnt << "; measDelay from " << changeMeasDelay << " to " << measDelay;
                StartTest(title.str().c_str(), NonDiffPins, useFakeTime, MeasVSamples, ChangeDelaySamplesAvgCnt);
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
                StartTest(title.str().c_str(), NonDiffPins, useFakeTime, MeasISamples, ChangeMeasureDelay);

                // [3] cache for delay and samples != existing HW state; cache for avgCount = existing HW state
                title.str(""); title.clear();
                title << "TC.MSES." << testNum << "."<< ++subtestNum << ", MeasureISamples avgCount:" << numAvgCnt
                        << " change samples from " << changeSamples << " to " << numSamples
                        << "; measDelay from " << changeMeasDelay << " to " << measDelay;
                StartTest(title.str().c_str(), NonDiffPins, useFakeTime, MeasISamples, ChangeDelaySamples);

                // [4] cache for delay, samples, avgCount != existing HW state (should yield maximum capture setup time)
                title.str(""); title.clear();
                title << "TC.MSES." << testNum << "."<< ++subtestNum << ", MeasureISamples change samples from " << changeSamples << " to " << numSamples
                        << "; avgCnt from "<< changeAvgCnt << " to " << numAvgCnt << "; measDelay from " << changeMeasDelay << " to " << measDelay;
                StartTest(title.str().c_str(), NonDiffPins, useFakeTime, MeasISamples, ChangeDelaySamplesAvgCnt);
            }
        }
        // Restore defaults
        VI.SetTimeout(VI100_DEF_TIMEOUT);
        VI.InitializeMeasure(testPins);
    }

    // -----------------------------------------------------------------------------------
    void DoStartMeasure(unsigned testNum, unsigned subtestNum, const VI_MEASURE_MODE measMode, const VI_MEASURE_TYPE measType)
    {
        PinML testPins;
        PinML testRefPins;
        GetPinsFromStrategy(NonDiffPins, testPins, testRefPins);

        VI.SetTimeout(50.0);
        VI.InitializeMeasure(testPins);

        // change cache for range, delay, samples, avgCount vs existing HW state
        {
            const int numSamples(VI100_DEF_MEASURE_SAMPLES);
            const int numAvgCnt(VI100_DEF_SAMPLES_AVG_COUNT);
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
            StartTest(title.str().c_str(), NonDiffPins, useFakeTime, StartMeasureSE_with3Params, ClearMeasure );

            // [2] Range changes; Samples, Delay, SamplesAverageCount don't need to be changed.
            title.str(""); title.clear();
            title << "TC.SMSE." << testNum << "."<< ++subtestNum << ", StartMeasure " << MeasTypeStr(measType) << " " << MeasModeStr(measMode)
                    << " samples:" << numSamples << " avgCount:" << numAvgCnt << " measDelay:" << measDelay
                    << " change range from " << measRangeChange << " to " << measRange;
            StartTest(title.str().c_str(), NonDiffPins, useFakeTime, StartMeasureSE, ChangeRange);

            // [3] Samples changes; Range, Delay, SamplesAveraqeCount don't need to be changed.
            title.str(""); title.clear();
            title << "TC.SMSE." << testNum << "."<< ++subtestNum << ", StartMeasure " << MeasTypeStr(measType) << " " << MeasModeStr(measMode)
                    << " measRrange:" << measRange << " avgCount:" << numAvgCnt << " measDelay:" << measDelay
                    << " change sample from " << samplesChange << " to " << numSamples;
            StartTest(title.str().c_str(), NonDiffPins, useFakeTime, StartMeasureSE, ChangeSamples);

            // [4] Delay changes; Range, Samples, SamplesAverageCount don't need to be changed.
            title.str(""); title.clear();
            title << "TC.SMSE." << testNum << "."<< ++subtestNum << ", StartMeasure " << MeasTypeStr(measType) << " " << MeasModeStr(measMode)
                    << " measRange:" << measRange << " samples:" << numSamples << " avgCount:" << numAvgCnt
                    << " change delay from " << measDelayChange << " to " << measDelay;
            StartTest(title.str().c_str(), NonDiffPins, useFakeTime, StartMeasureSE, ChangeDelay);

            // [5] SamplesAverageCount changes; Range, Samples, Delay don't need to be changed.
            title.str(""); title.clear();
            title << "TC.SMSE." << testNum << "."<< ++subtestNum << ", StartMeasure " << MeasTypeStr(measType) << " " << MeasModeStr(measMode)
                    << " measRange:" << measRange << " samples:" << numSamples << " measDelay:" << measDelay
                    << " change avgCnt from " << avgCntChange << " to " << numAvgCnt;
            StartTest(title.str().c_str(), NonDiffPins, useFakeTime, StartMeasureSE, ChangeAvgCnt);

            // [6] Range, Samples, Delay, SamplesAverageCount all need to be changed.
            title.str(""); title.clear();
            title << "TC.SMSE." << testNum << "."<< ++subtestNum << ", StartMeasure " << MeasTypeStr(measType) << " " << MeasModeStr(measMode)
                    << " change measRange from "<< measRangeChange << " to " << measRange
                    << "; samples from "<< samplesChange << " to"  << numSamples
                    << "; avgCount from " << avgCntChange << " to " << numAvgCnt
                    << "; measDelay from " << measDelayChange << " to " << measDelay;
             StartTest(title.str().c_str(), NonDiffPins, useFakeTime, StartMeasureSE, ChangeRangeSamplesDelayAvgCnt);
        }
        // Restore defaults
        VI.SetTimeout(VI100_DEF_TIMEOUT);
        VI.InitializeMeasure(testPins);
    }

    // -----------------------------------------------------------------------------------
    void DoStartMeasureTrigger(unsigned testNum, unsigned subtestNum, const VI_MEASURE_MODE measMode, const VI_MEASURE_TYPE measType, const VI_TRIGGER_TYPE TriggerType)
    {
        IMPORT_UT_CONTEXT();

        PinML testPins;
        PinML testRefPins;
        GetPinsFromStrategy(NonDiffPins, testPins, testRefPins);

        // Load the Sync Table in preparation for Trigger API related testing (no errors expected from the loading of this table)
        UnitTestSetupObjects setupObjects(vi100GangNum == 0 ? "SyncTable1_gang0" :
                                          vi100GangNum == 2 ? "SyncTable1_gang2" :
                                          vi100GangNum == 3 ? "SyncTable1_gang3" :
                                          vi100GangNum == 4 ? "SyncTable1_gang4" : "SyncTable1_gang0");
        CHECK(setupObjects.Valid());

        StringS syncRef;
        const PinML& trigPin("sysTrigOutShared");

        switch (vi100GangNum) {
            case 0: syncRef = "SyncRef_gang0"; break;
            case 2: syncRef = "SyncRef_gang2"; break;
            case 3: syncRef = "SyncRef_gang3"; break;
            case 4: syncRef = "SyncRef_gang4"; break;
            default: syncRef = "SyncRef_gang0"; break;
        }

        VI.ConnectMeasureTrigger(testPins, TriggerType, syncRef);
        SYS.ConnectSyncRef(trigPin, syncRef);

        VI.SetTimeout(50.0);
        VI.InitializeMeasure(testPins);

        // change cache for range, delay, samples, avgCount vs existing HW state
        {
            const int numSamples(VI100_DEF_MEASURE_SAMPLES);
            const int numAvgCnt(VI100_DEF_SAMPLES_AVG_COUNT);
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
            StartTestWithFakePostDelayReport(title.str().c_str(), NonDiffPins, useFakeTime, StartMeasureSE_with3Params, ClearMeasure);

            // [2]] Range, Samples, Delay, SamplesAverageCount all need to be changed.
            title.str(""); title.clear();
            title << "TC.SMSE." << testNum << "."<< ++subtestNum << ", StartMeasure " << TriggerTypeStr(TriggerType) << " " << MeasTypeStr(measType) << " " << MeasModeStr(measMode)
                    << " change measRange from "<< measRangeChange << " to " << measRange
                    << "; samples from "<< samplesChange << " to"  << numSamples
                    << "; avgCount from " << avgCntChange << " to " << numAvgCnt
                    << "; measDelay from " << measDelayChange << " to " << measDelay;
            StartTestWithFakePostDelayReport(title.str().c_str(), NonDiffPins, useFakeTime, StartMeasureSE, ChangeRangeSamplesDelayAvgCnt);
        }
        // Restore defaults
        VI.SetTimeout(VI100_DEF_TIMEOUT);
        VI.InitializeMeasure(testPins);
        VI.DisconnectMeasureTrigger(testPins, TriggerType);
        SYS.DisconnectSyncRef(trigPin);
    }

    // -----------------------------------------------------------------------------------
    void DoReadMeasure(unsigned testNum, unsigned subtestNum, const VI_MEASURE_MODE measMode, const VI_MEASURE_TYPE measType, int maxSamples)
    {
        PinML testPins;
        PinML testRefPins;
        GetPinsFromStrategy(NonDiffPins, testPins, testRefPins);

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
                        StartTest(title.str().c_str(), NonDiffPins, useFakeTime, ReadMeasure);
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
                        StartTest(title.str().c_str(), NonDiffPins, useFakeTime, ReadMeasure);
                        break;
                    };
                };
            }
        }
        // Restore defaults
        VI.SetTimeout(VI100_DEF_TIMEOUT);
        VI.InitializeMeasure(testPins);
    }

    void DoReadMeasureGanged(unsigned testNum, unsigned subtestNum, const VI_MEASURE_TYPE measType, int maxSamples)
    {
        PinML testPins;
        PinML testRefPins;
        GetPinsFromStrategy(NonDiffPins, testPins, testRefPins);

        double measRange = (VI_MEASURE_I == measType) ? 5.0e-3 : 2.5;

        for (int numSamples : {1, 16, 128, 1024, 8192})
        {
            bool useFakeTime(maxSamples < numSamples);
            for (int numAvgCnt : {1, 16, 32, 1024})
            {
                double measDelay(500e-9 * numAvgCnt);

                FloatM resultM;
                auto ReadMeasureGanged = [&](PinSetupStruct pinStruct) { VI.ReadMeasureGanged(pinStruct.pins, resultM, static_cast<FloatM>(UTL_VOID)); };
                std::stringstream title;
                title << "TC.RMG." << testNum << "."<< ++subtestNum << ", ReadMeasureGanged samples:" << numSamples << " avgCount:" << numAvgCnt;
                if(false == useFakeTime) {
                    VI.SetTimeout(GetAcqTime(numSamples, numAvgCnt, measDelay, true));
                    VI.ClearMeasurements(testPins);
                    VI.StartMeasure(testPins, measType, VI_MEASURE_AVERAGE, measRange, numSamples, measDelay, numAvgCnt);
                    VI.Wait(testPins);
                }
                StartTest(title.str().c_str(), NonDiffPins, useFakeTime, ReadMeasureGanged);
            }
        }
        // Restore defaults
        VI.SetTimeout(VI100_DEF_TIMEOUT);
        VI.InitializeMeasure(testPins);
    }

   // -----------------------------------------------------------------------------------
    void DoMeasureVdiff(unsigned testNum, unsigned subtestNum, const bool doVdiffAverage, int maxSamples, const vi100PinStrategy mvdPinStrategy)
    {
        PinML testPins;
        PinML testRefPins;
        GetPinsFromStrategy(mvdPinStrategy, testPins, testRefPins);
        const int numTestPins(testPins.GetNumPins());
        const double measDelay(5.0e-6); // get fastest delay time for MVD
        FloatM1D resultsM1D(numTestPins, 0.0);

        VI.SetTimeout(50.0);
        VI.InitializeMeasure(testPins);

        // [1] cache for delay, samples, avgCount = existing HW state (should yield minimal capture setup time)
        for (int numSamples : {1, 16, 128, 1024, 8192})
        {
            bool useFakeTime(maxSamples < numSamples);
            FloatM2D resultsM2D(numTestPins, numSamples, 0.0);  // size depends on numSamples
            for (int numAvgCnt : {1, 16, 32, 1024})
            {
                VI.SetMeasureSamples(testPins, numSamples);
                VI.SetMeasureDelay(testPins, measDelay);
                VI.SetSamplesAverageCount(testPins, numAvgCnt);

                if(doVdiffAverage) {
                    // Run once so hw state matches caches in all pins
                    VI.MeasureVdiffAverage(testPins, testRefPins, resultsM1D, static_cast<FloatM1D>(UTL_VOID));
                    std::stringstream title;
                    title << "TC.MVDA." << testNum << "."<< ++subtestNum << " , MeasureVdiffAverage pinStrategy:" << PinStrategyStr(mvdPinStrategy)
                            << " samples:" << numSamples << " avgCount:" << numAvgCnt << " measDelay:" << measDelay;
                    auto MeasVdiffAverageMVD = [&](PinSetupStruct pinStruct){ VI.MeasureVdiffAverage(pinStruct.pins, pinStruct.refPins, resultsM1D, static_cast<FloatM1D>(UTL_VOID)); };
                    StartTest(title.str().c_str(), mvdPinStrategy, useFakeTime, MeasVdiffAverageMVD);
                }
                else {
                    // Run twice so hw state matches caches in all pins
                    VI.MeasureVdiffSamples(testPins, testRefPins, resultsM2D, static_cast<FloatM2D>(UTL_VOID));
                    std::stringstream title;
                    title << "TC.MVDS." << testNum << "."<< ++subtestNum << ", MeasureVdiffSamples pinStrategy:" << PinStrategyStr(mvdPinStrategy)
                            << " samples:" << numSamples << " avgCount:" << numAvgCnt << " measDelay:" << measDelay;
                    auto MeasVdiffSamplesMVD = [&](PinSetupStruct pinStruct){ VI.MeasureVdiffSamples(pinStruct.pins, pinStruct.refPins, resultsM2D, static_cast<FloatM2D>(UTL_VOID)); };
                    StartTest(title.str().c_str(), mvdPinStrategy, useFakeTime, MeasVdiffSamplesMVD);
                }
            }
        }

        // change cache for delay, samples, avgCount vs existing HW state
        {
            const int numSamples(VI100_DEF_MEASURE_SAMPLES);
            const int numAvgCnt(VI100_DEF_SAMPLES_AVG_COUNT);
            const double measDelay(5.0e-6);
            const double changeMeasDelay(6e-6*numAvgCnt);
            const int changeSamples(numSamples*2);
            const int changeAvgCnt(numAvgCnt*2);

            VI.InitializeMeasure(testPins);
            VI.SetMeasureSamples(testPins, numSamples);
            VI.SetSamplesAverageCount(testPins, numAvgCnt);
            VI.SetMeasureDelay(testPins, measDelay);

            bool useFakeTime(false);
            if(doVdiffAverage) { // MeasureVdiffAverage
                FloatM1D resultsM1D(numTestPins, 0.0);
                auto MeasVdiffAverage = [&](PinSetupStruct pinStruct) {  VI.MeasureVdiffAverage(pinStruct.pins, pinStruct.refPins, resultsM1D, static_cast<FloatM1D>(UTL_VOID));
                                                                        };
                auto ChangeMeasureDelay = [&](PinSetupStruct pinStruct) {  VI.SetMeasureDelay(pinStruct.pins, changeMeasDelay); // make measDelay longer
                                                                            VI.MeasureVdiffAverage(pinStruct.pins, pinStruct.refPins, resultsM1D, static_cast<FloatM1D>(UTL_VOID));
                                                                            VI.SetMeasureDelay(pinStruct.pins, measDelay);
                                                                        };
                auto ChangeDelaySamples = [&](PinSetupStruct pinStruct) {  VI.SetMeasureDelay(pinStruct.pins, changeMeasDelay); // make measDelay longer
                                                                            VI.SetMeasureSamples(pinStruct.pins, changeSamples);
                                                                            VI.MeasureVdiffAverage(pinStruct.pins, pinStruct.refPins, resultsM1D, static_cast<FloatM1D>(UTL_VOID));
                                                                            VI.SetMeasureDelay(pinStruct.pins, measDelay);
                                                                            VI.SetMeasureSamples(pinStruct.pins, numSamples);
                                                                        };
                auto ChangeDelaySamplesAvgCnt = [&](PinSetupStruct pinStruct) {  VI.SetMeasureDelay(pinStruct.pins, changeMeasDelay); // make measDelay longer
                                                                                    VI.SetMeasureSamples(pinStruct.pins, changeSamples);
                                                                                    VI.SetSamplesAverageCount(pinStruct.pins, changeAvgCnt);
                                                                                    VI.MeasureVdiffAverage(pinStruct.pins, pinStruct.refPins, resultsM1D, static_cast<FloatM1D>(UTL_VOID));
                                                                                    VI.SetMeasureDelay(pinStruct.pins, measDelay);
                                                                                    VI.SetMeasureSamples(pinStruct.pins, numSamples);
                                                                                    VI.SetSamplesAverageCount(pinStruct.pins, numAvgCnt);
                                                                            };

                // [2] cache for delay != existing HW state; cache for samples, avgCount = existing HW state
                std::stringstream title;
                title << "TC.MVDA." << testNum << "."<< ++subtestNum << ", MeasureVdiffAverage pinStrategy:" << PinStrategyStr(mvdPinStrategy)
                        <<  " samples:" << numSamples << " avgCount:" << numAvgCnt << " change measDelay from " << changeMeasDelay << " to " << measDelay;
                StartTest(title.str().c_str(), mvdPinStrategy, useFakeTime, MeasVdiffAverage, ChangeMeasureDelay);

                // [3] cache for delay and samples != existing HW state; cache for avgCount = existing HW state
                title.str(""); title.clear();
                title << "TC.MVDA." << testNum << "."<< ++subtestNum << ", MeasureVdiffAverage pinStrategy:" << PinStrategyStr(mvdPinStrategy)
                        << " avgCount:" << numAvgCnt << " change samples from " << changeSamples << " to " << numSamples
                        << "; measDelay from " << changeMeasDelay << " to " << measDelay;
                StartTest(title.str().c_str(), mvdPinStrategy, useFakeTime, MeasVdiffAverage, ChangeDelaySamples);

                // [4] cache for delay, samples, avgCount != existing HW state (should yield maximum capture setup time)
                title.str(""); title.clear();
                title << "TC.MVDA." << testNum << "."<< ++subtestNum << ", MeasureVdiffAverage pinStrategy:" << PinStrategyStr(mvdPinStrategy)
                        << " change samples from " << changeSamples << " to " << numSamples
                        << "; avgCnt from "<< changeAvgCnt << " to " << numAvgCnt
                        << "; measDelay from " << changeMeasDelay << " to " << measDelay;
                StartTest(title.str().c_str(), mvdPinStrategy, useFakeTime, MeasVdiffAverage, ChangeDelaySamplesAvgCnt);
            }
            else {  // MeasureVdiffSamples
                FloatM2D resultsM2D(numTestPins, numSamples, 0.0);
                FloatM2D resultsChangeM2D(numTestPins, changeSamples, 0.0);
                auto MeasVdiffSamples   = [&](PinSetupStruct pinStruct) {  VI.MeasureVdiffSamples(pinStruct.pins, pinStruct.refPins, resultsM2D, static_cast<FloatM2D>(UTL_VOID));
                                                                        };
                auto ChangeMeasureDelay = [&](PinSetupStruct pinStruct) {  VI.SetMeasureDelay(pinStruct.pins, changeMeasDelay); // make measDelay longer
                                                                           VI.MeasureVdiffSamples(pinStruct.pins, pinStruct.refPins, resultsM2D, static_cast<FloatM2D>(UTL_VOID));
                                                                           VI.SetMeasureDelay(pinStruct.pins, measDelay);
                                                                        };
                auto ChangeDelaySamples = [&](PinSetupStruct pinStruct) {  VI.SetMeasureDelay(pinStruct.pins, changeMeasDelay); // make measDelay longer
                                                                           VI.SetMeasureSamples(pinStruct.pins, changeSamples);
                                                                           VI.MeasureVdiffSamples(pinStruct.pins, pinStruct.refPins, resultsChangeM2D, static_cast<FloatM2D>(UTL_VOID));
                                                                           VI.SetMeasureDelay(pinStruct.pins, measDelay);
                                                                           VI.SetMeasureSamples(pinStruct.pins, numSamples);
                                                                        };
                auto ChangeDelaySamplesAvgCnt = [&](PinSetupStruct pinStruct) {  VI.SetMeasureDelay(pinStruct.pins, changeMeasDelay); // make measDelay longer
                                                                                 VI.SetMeasureSamples(pinStruct.pins, changeSamples);
                                                                                 VI.SetSamplesAverageCount(pinStruct.pins, changeAvgCnt);
                                                                                 VI.MeasureVdiffSamples(pinStruct.pins, pinStruct.refPins, resultsChangeM2D, static_cast<FloatM2D>(UTL_VOID));
                                                                                 VI.SetMeasureDelay(pinStruct.pins, measDelay);
                                                                                 VI.SetMeasureSamples(pinStruct.pins, numSamples);
                                                                                 VI.SetSamplesAverageCount(pinStruct.pins, numAvgCnt);
                                                                            };

                // [2] cache for delay != existing HW state; cache for samples, avgCount = existing HW state
                std::stringstream title;
                title << "TC.MVDS." << testNum << "."<< ++subtestNum << ", MeasureVdiffSamples pinStrategy:" << PinStrategyStr(mvdPinStrategy)
                        <<  " samples:" << numSamples << " avgCount:" << numAvgCnt << " change measDelay from " << changeMeasDelay << " to " << measDelay;
                StartTest(title.str().c_str(), mvdPinStrategy, useFakeTime, MeasVdiffSamples, ChangeMeasureDelay);

                // [3] cache for delay and samples != existing HW state; cache for avgCount = existing HW state
                title.str(""); title.clear();
                title << "TC.MVDS." << testNum << "."<< ++subtestNum << ", MeasureVdiffSamples pinStrategy:" << PinStrategyStr(mvdPinStrategy)
                        << " avgCount:" << numAvgCnt << " change samples from " << changeSamples << " to " << numSamples
                        << "; measDelay from " << changeMeasDelay << " to " << measDelay;
                StartTest(title.str().c_str(), mvdPinStrategy, useFakeTime, MeasVdiffSamples, ChangeDelaySamples);

                // [4] cache for delay, samples, avgCount != existing HW state (should yield maximum capture setup time)
                title.str(""); title.clear();
                title << "TC.MVDS." << testNum << "."<< ++subtestNum << ", MeasureVdiffSamples pinStrategy:" << PinStrategyStr(mvdPinStrategy)
                        << " change samples from " << changeSamples << " to " << numSamples
                        << "; avgCnt from "<< changeAvgCnt << " to " << numAvgCnt
                        << "; measDelay from " << changeMeasDelay << " to " << measDelay;
                StartTest(title.str().c_str(), mvdPinStrategy, useFakeTime, MeasVdiffSamples, ChangeDelaySamplesAvgCnt);
            }
        }
        // Restore defaults
        VI.SetTimeout(VI100_DEF_TIMEOUT);
        VI.InitializeMeasure(testPins);
    }

    void DoStartMeasureDiff(unsigned testNum, unsigned subtestNum, const VI_MEASURE_MODE measMode, const VI_MEASURE_TYPE measType, const vi100PinStrategy mvdPinStrategy)
    {
        PinML testPins;
        PinML testRefPins;
        GetPinsFromStrategy(mvdPinStrategy, testPins, testRefPins);
        const int numTestPins(testPins.GetNumPins());
        bool useFakeTime(false);

        // VI_MEASURE_VDIFF and VI_MEASURE_I_VDIFF
        VI.SetTimeout(50.0);
        VI.InitializeMeasure(testPins);

        const int numSamples(VI100_DEF_MEASURE_SAMPLES);
        const int numAvgCnt(VI100_DEF_SAMPLES_AVG_COUNT);
        const double measDelay(5.0e-6); // get fastest delay time for MVD
        const double measRange(3.0);
        const double measRangeChange(measRange*2);
        const double samplesChange(numSamples*2);
        const double avgCntChange(numAvgCnt*2);
        const double measDelayChange(6e-6 * avgCntChange);

        auto ClearMeasure     = [&](PinSetupStruct pinStruct) {  VI.ClearMeasurements(pinStruct.pins); };
        auto StartMeasureDiff = [&](PinSetupStruct pinStruct) {  VI.StartMeasureDiff(pinStruct.pins, pinStruct.refPins, measType, measMode, measRange, numSamples, measDelay, numAvgCnt);
                                                                };
        auto ChangeRange      = [&](PinSetupStruct pinStruct) {  VI.ClearMeasurements(pinStruct.pins);
                                                                 VI.StartMeasureDiff(pinStruct.pins, pinStruct.refPins, measType, measMode, measRangeChange, numSamples, measDelay, numAvgCnt);
                                                                 VI.ClearMeasurements(pinStruct.pins);
                                                                };
        auto ChangeSamples    = [&](PinSetupStruct pinStruct) {  VI.ClearMeasurements(pinStruct.pins);
                                                                 VI.StartMeasureDiff(pinStruct.pins, pinStruct.refPins, measType, measMode, measRange, samplesChange, measDelay, numAvgCnt);
                                                                 VI.ClearMeasurements(pinStruct.pins);
                                                                };
        auto ChangeDelay      = [&](PinSetupStruct pinStruct) {  VI.ClearMeasurements(pinStruct.pins);
                                                                 VI.StartMeasureDiff(pinStruct.pins, pinStruct.refPins, measType, measMode, measRange, numSamples, measDelayChange, numAvgCnt);
                                                                 VI.ClearMeasurements(pinStruct.pins);
                                                                };
        auto ChangeAvgCnt     = [&](PinSetupStruct pinStruct) {  VI.ClearMeasurements(pinStruct.pins);
                                                                 VI.StartMeasureDiff(pinStruct.pins, pinStruct.refPins, measType, measMode, measRange, numSamples, measDelay, avgCntChange);
                                                                 VI.ClearMeasurements(pinStruct.pins);
                                                                };
        auto ChangeRangeSamplesDelayAvgCnt = [&](PinSetupStruct pinStruct) {  VI.ClearMeasurements(pinStruct.pins);
                                                                              VI.StartMeasureDiff(pinStruct.pins, pinStruct.refPins, measType, measMode, measRangeChange, samplesChange, measDelayChange, avgCntChange);
                                                                              VI.ClearMeasurements(pinStruct.pins);
                                                                            };

        // [1] Range, Samples, Delay, SamplesAverageCount don't need to be changed (HW already in desired setup).
        std::stringstream title;
        title << "TC.SMD." << testNum << "."<< ++subtestNum << ", StartMeasureDiff " << MeasTypeStr(measType) << " " << MeasModeStr(measMode)
                << " pinStrategy:" << PinStrategyStr(mvdPinStrategy) << " samples:" << numSamples << " avgCount:" << numAvgCnt
                << " measDelay:" << measDelay << " measRange:" << measRange;
        StartTest(title.str().c_str(), mvdPinStrategy, useFakeTime, StartMeasureDiff, ClearMeasure);

        // [2] Range changes; Samples, Delay, SamplesAverageCount don't need to be changed.
        title.str(""); title.clear();
        title << "TC.SMD." << testNum << "."<< ++subtestNum << ", StartMeasureDiff " << MeasTypeStr(measType) << " " << MeasModeStr(measMode)
                << " pinStrategy:" << PinStrategyStr(mvdPinStrategy) << " samples:" << numSamples << " avgCount:" << numAvgCnt << " measDelay:" << measDelay
                << " change range from " << measRangeChange << " to " << measRange;
        StartTest(title.str().c_str(), mvdPinStrategy, useFakeTime, StartMeasureDiff, ChangeRange);

        // [3] Samples changes; Range, Delay, SamplesAveraqeCount don't need to be changed.
        title.str(""); title.clear();
        title << "TC.SMD." << testNum << "."<< ++subtestNum << ", StartMeasureDiff " << MeasTypeStr(measType) << " " << MeasModeStr(measMode)
                << " pinStrategy:" << PinStrategyStr(mvdPinStrategy) << " measRange:" << measRange << " avgCount:" << numAvgCnt << " measDelay:" << measDelay
                << " change sample from " << samplesChange << " to " << numSamples;
        StartTest(title.str().c_str(), mvdPinStrategy, useFakeTime, StartMeasureDiff, ChangeSamples);

        // [4] Delay changes; Range, Samples, SamplesAverageCount don't need to be changed.
        title.str(""); title.clear();
        title << "TC.SMD." << testNum << "."<< ++subtestNum << ", StartMeasureDiff " << MeasTypeStr(measType) << " " << MeasModeStr(measMode)
                << " pinStrategy:" << PinStrategyStr(mvdPinStrategy) << " measRange:" << measRange << " samples:" << numSamples << " avgCount:" << numAvgCnt
                << " change delay from " << measDelayChange << " to " << measDelay;
        StartTest(title.str().c_str(), mvdPinStrategy, useFakeTime, StartMeasureDiff, ChangeDelay);

        // [5] SamplesAverageCount changes; Range, Samples, Delay don't need to be changed.
        title.str(""); title.clear();
        title << "TC.SMD." << testNum << "."<< ++subtestNum << ", StartMeasureDiff " << MeasTypeStr(measType) << " " << MeasModeStr(measMode)
                << " pinStrategy:" << PinStrategyStr(mvdPinStrategy) << " measRange:" << measRange << " samples:" << numSamples << " measDelay:" << measDelay
                << " change avgCnt from " << avgCntChange << " to " << numAvgCnt;
        StartTest(title.str().c_str(), mvdPinStrategy, useFakeTime, StartMeasureDiff, ChangeAvgCnt);

        // [6] Range, Samples, Delay, SamplesAverageCount all need to be changed.
        title.str(""); title.clear();
        title << "TC.SMD." << testNum << "."<< ++subtestNum << ", StartMeasureDiff " << MeasTypeStr(measType) << " " << MeasModeStr(measMode)
                << " pinStrategy:" << PinStrategyStr(mvdPinStrategy) << " change measRange from "<< measRangeChange << " to " << measRange
                << "; samples from "<< samplesChange << " to"  << numSamples
                << "; avgCount from " << avgCntChange << " to " << numAvgCnt
                << "; measDelay from " << measDelayChange << " to " << measDelay;
        StartTest(title.str().c_str(), mvdPinStrategy, useFakeTime, StartMeasureDiff, ChangeRangeSamplesDelayAvgCnt);

        // Restore defaults
        VI.SetTimeout(VI100_DEF_TIMEOUT);
        VI.InitializeMeasure(testPins);
    }

    // -----------------------------------------------------------------------------------
    void DoStartMeasureDiffTrigger(unsigned testNum, unsigned subtestNum, const VI_MEASURE_MODE measMode, const VI_MEASURE_TYPE measType, const vi100PinStrategy mvdPinStrategy, const VI_TRIGGER_TYPE TriggerType)
    {
        IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

        if (mvdPinStrategy != VDiffBelowPins) {
            std::cout << "ERROR: Skipping DoStartMeasureDiffTrigger testnum=" << testNum << " because PinStrategy " << PinStrategyStr(mvdPinStrategy) << " is not supported." << std::endl;
            return;
        }

        PinML testPins;
        PinML testRefPins;
        GetPinsFromStrategy(mvdPinStrategy, testPins, testRefPins);
        bool useFakeTime(false);

        // Load the Sync Table in preparation for Trigger API related testing (no errors expected from the loading of this table)
        UnitTestSetupObjects setupObjects("SyncTable2");
        CHECK(setupObjects.Valid());

        StringS syncRef;
        const PinML& trigPin("sysTrigOutShared");

        switch (vi100GangNum) {
            case 0: syncRef = "SyncRef_VDiffBelow_gang0"; break;
            case 2: syncRef = "SyncRef_VDiffBelow_gang2"; break;
            case 3: syncRef = "SyncRef_VDiffBelow_gang3"; break;
            case 4: syncRef = "SyncRef_VDiffBelow_gang4"; break;
            default: syncRef = "SyncRef_VDiffBelow_gang0"; break;
        }

        VI.ConnectMeasureTrigger(testPins, TriggerType, syncRef);
        SYS.ConnectSyncRef(trigPin, syncRef);

        // VI_MEASURE_VDIFF and VI_MEASURE_I_VDIFF
        VI.SetTimeout(50.0);
        VI.InitializeMeasure(testPins);

        const int numSamples(VI100_DEF_MEASURE_SAMPLES);
        const int numAvgCnt(VI100_DEF_SAMPLES_AVG_COUNT);
        const double measDelay(5.0e-6); // get fastest delay time for MVD
        const double measRange(3.0);
        const double measRangeChange(measRange*2);
        const double samplesChange(numSamples*2);
        const double avgCntChange(numAvgCnt*2);
        const double measDelayChange(6e-6 * avgCntChange);

        auto DummyFunction    = [&](PinSetupStruct pinStruct) {};
        auto ClearMeasure     = [&](PinSetupStruct pinStruct) {  VI.ClearMeasurements(pinStruct.pins); };
        auto StartMeasureDiff = [&](PinSetupStruct pinStruct) {  VI.StartMeasureDiff(pinStruct.pins, pinStruct.refPins, measType, measMode, measRange, numSamples, measDelay, numAvgCnt); };
        auto ChangeRangeSamplesDelayAvgCnt = [&](PinSetupStruct pinStruct) {  VI.ClearMeasurements(pinStruct.pins);
                                                                              VI.StartMeasureDiff(pinStruct.pins, pinStruct.refPins, measType, measMode, measRangeChange, samplesChange, measDelayChange, avgCntChange);
                                                                              // VI.Wait(pinStruct.pins); ok to call ClearMeasurements if acquisition didn't complete.
                                                                              VI.ClearMeasurements(pinStruct.pins);
                                                                            };

        // [1] Range, Samples, Delay, SamplesAverageCount don't need to be changed (HW already in desired setup).
        std::stringstream title;
        title << "TC.SMD." << testNum << "."<< ++subtestNum << ", StartMeasureDiff " << TriggerTypeStr(TriggerType) << " " << MeasTypeStr(measType) << " " << MeasModeStr(measMode)
                << " pinStrategy:" << PinStrategyStr(mvdPinStrategy) << " samples:" << numSamples << " avgCount:" << numAvgCnt
                << " measDelay:" << measDelay << " measRange:" << measRange;
        StartTestWithFakePostDelayReport(title.str().c_str(), mvdPinStrategy, useFakeTime, StartMeasureDiff, DummyFunction, ClearMeasure);

        // [2] Range, Samples, Delay, SamplesAverageCount changes.
        title.str(""); title.clear();
        title << "TC.SMD." << testNum << "."<< ++subtestNum << ", StartMeasureDiff " << TriggerTypeStr(TriggerType) << " " << MeasTypeStr(measType) << " " << MeasModeStr(measMode)
                << " pinStrategy:" << PinStrategyStr(mvdPinStrategy)
                << " change measRange from "<< measRangeChange << " to " << measRange
                << "; samples from "<< samplesChange << " to"  << numSamples
                << "; avgCount from " << avgCntChange << " to " << numAvgCnt
                << "; measDelay from " << measDelayChange << " to " << measDelay;
        StartTestWithFakePostDelayReport(title.str().c_str(), mvdPinStrategy, useFakeTime, StartMeasureDiff, ChangeRangeSamplesDelayAvgCnt, ClearMeasure);

        // Restore defaults
        VI.SetTimeout(VI100_DEF_TIMEOUT);
        VI.InitializeMeasure(testPins);
        VI.DisconnectMeasureTrigger(testPins, TriggerType);
    }

    void DoReadMeasureMVD(unsigned testNum, unsigned subtestNum, const VI_MEASURE_MODE measMode, const VI_MEASURE_TYPE measType, int maxSamples, const vi100PinStrategy mvdPinStrategy)
    {
        PinML testPins;
        PinML testRefPins;
        GetPinsFromStrategy(mvdPinStrategy, testPins, testRefPins);
        const int numTestPins(testPins.GetNumPins());
        FloatM1D resultsM1D(numTestPins, 0.0);

        VI.InitializeMeasure(testPins);
        const double measDelay(5.0e-6);
        const double measRange(VI100_DEF_MEASURE_DIFF_VRANGE);
        // auto ClearMeasure = [&](PinSetupStruct pinStruct) { VI.ClearMeasurements (pinStruct.pins); };

        for (int numSamples : {1, 16, 128, 1024, 8192})
        {
            bool useFakeTime(maxSamples < numSamples);
            for (int numAvgCnt : {1, 16, 32, 1024})
            {
                switch (measMode) {
                    case VI_MEASURE_AVERAGE:
                    {
                        FloatM1D resultM1D(numTestPins, 0.0);
                        auto ReadMeasure  = [&](PinSetupStruct pinStruct) { VI.ReadMeasureAverage(pinStruct.pins, resultM1D, static_cast<FloatM1D>(UTL_VOID)); };
                        std::stringstream title;
                        title << "TC.RMA." << testNum << "."<< ++subtestNum << ", ReadMeasureAverage "  << MeasTypeStr(measType) << " " << MeasModeStr(measMode)
                                << " pinStrategy:" << PinStrategyStr(mvdPinStrategy) << " samples:" << numSamples << " avgCount:" << numAvgCnt;
                        if(false == useFakeTime) {
                            VI.SetTimeout(GetMvdAcqTime(numSamples, numAvgCnt, measDelay, true, false));
                            VI.ClearMeasurements(testPins);
                            VI.StartMeasureDiff(testPins, testRefPins, measType, measMode, measRange, numSamples, measDelay, numAvgCnt);
                            VI.Wait(testPins);
                        }
                        StartTest(title.str().c_str(), mvdPinStrategy, useFakeTime, ReadMeasure);
                        break;
                    }
                    case VI_MEASURE_SAMPLES:
                    {
                        int resultSize(numSamples);
                        if (measType == VI_MEASURE_I_VDIFF) {
                            resultSize = numSamples * 2;
                        }
                        FloatM2D resultM2D(numTestPins, resultSize, 0.0);
                        auto ReadMeasure  = [&](PinSetupStruct pinStruct) { VI.ReadMeasureSamples(pinStruct.pins, resultM2D, static_cast<FloatM1D>(UTL_VOID)); };
                        std::stringstream title;
                        title << "TC.RMS." << testNum << "."<< ++subtestNum << ", ReadMeasureSamples "  << MeasTypeStr(measType) << " " << MeasModeStr(measMode)
                                << " pinStrategy:" << PinStrategyStr(mvdPinStrategy) << " samples:" << numSamples << " avgCount:" << numAvgCnt;
                        if(false == useFakeTime) {
                            VI.SetTimeout(GetMvdAcqTime(numSamples, numAvgCnt, measDelay, false, false));
                            VI.ClearMeasurements(testPins);
                            VI.StartMeasureDiff(testPins, testRefPins, measType, measMode, measRange, numSamples, measDelay, numAvgCnt);
                            VI.Wait(testPins);
                        }
                        StartTest(title.str().c_str(), mvdPinStrategy, useFakeTime, ReadMeasure);
                        break;
                    };
                }
            }
        }
        // Restore defaults
        VI.SetTimeout(VI100_DEF_TIMEOUT);
        VI.InitializeMeasure(testPins);
    }

    void DoReadMeasureGangedMVD(unsigned testNum, unsigned subtestNum, const VI_MEASURE_TYPE measType, int maxSamples, const vi100PinStrategy mvdPinStrategy)
    {
        PinML testPins;
        PinML testRefPins;
        GetPinsFromStrategy(mvdPinStrategy, testPins, testRefPins);
        const int numTestPins(testPins.GetNumPins());

        VI.InitializeMeasure(testPins);
        const double measDelay(5.0e-6);
        const double measRange(VI100_DEF_MEASURE_DIFF_VRANGE);

        for (int numSamples : {1, 16, 128, 1024, 8192})
        {
            bool useFakeTime(maxSamples < numSamples);
            for (int numAvgCnt : {1, 16, 32, 1024})
            {
                FloatM resultM;
                auto ReadMeasureGanged  = [&](PinSetupStruct pinStruct) { VI.ReadMeasureGanged(pinStruct.pins, resultM, static_cast<FloatM>(UTL_VOID)); };
                std::stringstream title;
                title << "TC.RMG." << testNum << "."<< ++subtestNum << ", ReadMeasureGanged "  << MeasTypeStr(measType) << " VI_MEASURE_AVERAGE "
                        << " pinStrategy:" << PinStrategyStr(mvdPinStrategy) << " samples:" << numSamples << " avgCount:" << numAvgCnt;
                if(false == useFakeTime) {
                    VI.SetTimeout(GetMvdAcqTime(numSamples, numAvgCnt, measDelay, true, false));
                    VI.ClearMeasurements(testPins);
                    VI.StartMeasureDiff(testPins, testRefPins, measType, VI_MEASURE_AVERAGE, measRange, numSamples, measDelay, numAvgCnt);
                    VI.Wait(testPins);
                }
                StartTest(title.str().c_str(), mvdPinStrategy, useFakeTime, ReadMeasureGanged);
            }
        }
        // Restore defaults
        VI.SetTimeout(VI100_DEF_TIMEOUT);
        VI.InitializeMeasure(testPins);
    }
    // -----------------------------------------------------------------------------------
    const std::vector<StringS> GenerateUniquely12CharNamedWaveformName(const unsigned numAllWaveforms, StringS waveformName)
    {
        vector<StringS> allWaveformNames;
        for (int numWaveform(1); numWaveform<=numAllWaveforms; numWaveform++) {
            int preWaveformNameLength(waveformName.Length());
            int replaceLength(CONV.IntToString(numWaveform).Length());
            waveformName.Replace(12-replaceLength, replaceLength, CONV.IntToString(numWaveform));
            allWaveformNames.push_back(waveformName);
        }
        return allWaveformNames;
    }

    void DoLoadWaveform(unsigned testNum, unsigned subtestNum)
    {
        PinML testPins;
        PinML testRefPins;
        GetPinsFromStrategy(NonDiffPins, testPins, testRefPins);

        bool useFakeTime(false);
        VI.DeleteAllWaveforms();
        VI.Initialize(testPins);
        const StringS waveformName("Waveform0001");
        auto LoadWaveform = [&](const PinSetupStruct pinStruct) {VI.LoadWaveform(waveformName);};
        auto PostDeletewaveform = [&](PinSetupStruct pinStruct) {VI.DeleteWaveform(waveformName);};

        for (VIWaveformTypeS waveformType: {VI_WAVEFORM_RAMP, VI_WAVEFORM_TRIANGLE}){
            for (int wfSamples : {10, 100, 1000, 10000}){
                for (bool isScalar : {true, false}){
                    for (bool isSetWaveformRange : {true, false}){
                        std::stringstream title;
                        title << "TC.W." << testNum << "."<< ++subtestNum << " Default state + DefineWaveform that WaveformType:" << WaveformTypeStr(waveformType)
                            << " wfSamples:" << wfSamples << " isScalar:" << isScalar << " isSetWaveformRange:" << isSetWaveformRange << " -> VI.LoadWaveform ";
                        if (isScalar) {
                            if (waveformType == VI_WAVEFORM_RAMP) {
                                auto PreLoadwaveformTest = [&](PinSetupStruct pinStruct) { VI.DefineRampWaveform(waveformName, testPins, 100e-9, -100e-9, wfSamples, VI_FORCE_I);
                                                                                           if (isSetWaveformRange) VI.SetWaveformRange(waveformName, 5e-6);};
                                StartTest(title.str().c_str(), NonDiffPins, useFakeTime, LoadWaveform, PreLoadwaveformTest, PostDeletewaveform);
                            }
                            else {
                                auto PreLoadwaveformTest = [&](PinSetupStruct pinStruct) { VI.DefineTriangleWaveform(waveformName, testPins, 100e-9, -100e-9, wfSamples, VI_FORCE_I);
                                                                                           if (isSetWaveformRange) VI.SetWaveformRange(waveformName, 5e-6);};
                                StartTest(title.str().c_str(), NonDiffPins, useFakeTime, LoadWaveform, PreLoadwaveformTest, PostDeletewaveform);
                            }
                        }
                        else {
                            bool isOddSite(true);
                            FloatM wfStartOrPeakValueM;
                            FloatM wfStopValueM;
                            UnsignedM wfSamplesM(wfSamples);
                            const Sites savedSites(ActiveSites);
                            for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
                                SITE site(sItr.GetValue());
                                SiteSetRestore siteSetRestore(site);
                                wfStartOrPeakValueM[site] = isOddSite ? 100e-9 : 200e-9;
                                wfStopValueM[site] = isOddSite ? -100e-9 : -200e-9;
                                isOddSite = !isOddSite;
                            }
                            if (waveformType == VI_WAVEFORM_RAMP) {
                                auto PreLoadwaveformTest = [&](PinSetupStruct pinStruct) { VI.DefineRampWaveform(waveformName, testPins, wfStartOrPeakValueM, wfStopValueM, wfSamplesM, VI_FORCE_I);
                                                                                           if (isSetWaveformRange) VI.SetWaveformRange(waveformName, 5e-6);};
                                StartTest(title.str().c_str(), NonDiffPins, useFakeTime, LoadWaveform, PreLoadwaveformTest, PostDeletewaveform);
                            }
                            else {
                                auto PreLoadwaveformTest = [&](PinSetupStruct pinStruct) { VI.DefineTriangleWaveform(waveformName, testPins, wfStartOrPeakValueM, wfStopValueM, wfSamplesM, VI_FORCE_I);
                                                                                           if (isSetWaveformRange) VI.SetWaveformRange(waveformName, 5e-6);};
                                StartTest(title.str().c_str(), NonDiffPins, useFakeTime, LoadWaveform, PreLoadwaveformTest, PostDeletewaveform);
                            }
                        }
                    }
                }
            }
        }
    }

    void DoPrepareWaveform(unsigned testNum, unsigned subtestNum)
    {
        PinML testPins;
        PinML testRefPins;
        GetPinsFromStrategy(NonDiffPins, testPins, testRefPins);
        PinML testOddPins;
        PinML testEvenPins;
        for(int pinIndex(0); pinIndex < testPins.GetNumPins(); pinIndex++){
            if(pinIndex%2 == 0) testOddPins += testPins[pinIndex];
            else testEvenPins += testPins[pinIndex];
        }

        bool useFakeTime(false);
        VI.Initialize(testPins);
        VI.DeleteAllWaveforms();
        const StringS waveformNameOne("Waveform0001");
        const StringS waveformNameTwo("Waveform0002");
        constexpr unsigned wfSamples(20);
        auto PrepareWaveform = [](const PinSetupStruct pinStruct) {VI.PrepareWaveform();};
        auto PostDeleteAllWaveforms = [&](PinSetupStruct pinStruct) {VI.DeleteAllWaveforms();};

        // Load the Sync Table in preparation for Trigger API related testing (no errors expected from the loading of this table)
        UnitTestSetupObjects setupObjects(vi100GangNum == 0 ? "SyncTable1_gang0" :
                                          vi100GangNum == 2 ? "SyncTable1_gang2" :
                                          vi100GangNum == 3 ? "SyncTable1_gang3" :
                                          vi100GangNum == 4 ? "SyncTable1_gang4" : "SyncTable1_gang0");

        StringS syncRef;
        const PinML& trigPin("sysTrigOutShared");

        switch (vi100GangNum) {
            case 0: syncRef = "SyncRef_gang0"; break;
            case 2: syncRef = "SyncRef_gang2"; break;
            case 3: syncRef = "SyncRef_gang3"; break;
            case 4: syncRef = "SyncRef_gang4"; break;
            default: syncRef = "SyncRef_gang0"; break;
        }

        SYS.ConnectSyncRef(trigPin, syncRef);
        VI.SetRailsV(testPins, 2.5, -2.5); // with expert mode rails.

        for (TRIGGER_TYPE triggerType: {NO_EXTERNAL_TRIGGER, TRIGGER_START, TRIGGER_STEP}){
            for (bool isOnePreparedWaveform : { true, false}){
                for (double wfSampleRate : {0, 2500}){
                    for (unsigned wfLoopCount : {0, 2}){
                        auto PrePreparewaveformTest = [&](PinSetupStruct pinStruct) { VI.DefineRampWaveform(waveformNameOne, testOddPins, 1, -1, wfSamples);
                                                                                      if (triggerType != NO_EXTERNAL_TRIGGER) VI.ConnectSourceTrigger (testOddPins, static_cast<VI_TRIGGER_TYPE>(triggerType), syncRef);
                                                                                      VI.LoadWaveform(waveformNameOne);
                                                                                      VI.SetWaveformSampleRate(waveformNameOne, wfSampleRate);
                                                                                      VI.SetWaveformLoopCount(waveformNameOne, wfLoopCount);
                                                                                      VI.SelectWaveform(waveformNameOne, testOddPins);
                                                                                      if (!isOnePreparedWaveform)
                                                                                      {
                                                                                          VI.DefineRampWaveform(waveformNameTwo, testEvenPins, 1, -1, wfSamples);
                                                                                          if (triggerType != NO_EXTERNAL_TRIGGER) VI.ConnectSourceTrigger (testEvenPins, static_cast<VI_TRIGGER_TYPE>(triggerType), syncRef);
                                                                                          VI.LoadWaveform(waveformNameTwo);
                                                                                          VI.SetWaveformSampleRate(waveformNameTwo, wfSampleRate);
                                                                                          VI.SetWaveformLoopCount(waveformNameTwo, wfLoopCount);
                                                                                          VI.SelectWaveform(waveformNameTwo, testEvenPins);
                                                                                      }};
                        std::stringstream title;
                        title << "TC.W." << testNum << "."<< ++subtestNum << " Default state + Define waveform - isOnePreparedWaveform:" << isOnePreparedWaveform
                            << " wfTriggerType:" << TriggerTypeEnumStr(triggerType) << " wfSampleRate:" << wfSampleRate << " wfLoopCount:" << wfLoopCount << " -> VI.PrepareWaveform ";
                        StartTest(title.str().c_str(), NonDiffPins, useFakeTime, PrepareWaveform, PrePreparewaveformTest, PostDeleteAllWaveforms);
                    }
                }
            }
            if (triggerType != NO_EXTERNAL_TRIGGER) VI.DisconnectSourceTrigger(testPins, static_cast<VI_TRIGGER_TYPE>(triggerType));
        }
        SYS.DisconnectSyncRef(trigPin);
        VI.SetRailsV(testPins, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN);
        VI.EnableAutomaticRails(testPins);
    }

    void DoStartWaveform(unsigned testNum, unsigned subtestNum)
    {
        PinML testPins;
        PinML testRefPins;
        GetPinsFromStrategy(NonDiffPins, testPins, testRefPins);

        bool useFakeTime(false);
        VI.Initialize(testPins);
        VI.DeleteAllWaveforms();
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
        // ActiveSettleControlRestore activeSettleControlRestore(testPins, 0);
#endif
        const StringS waveformName("Waveform0001");
        constexpr unsigned wfSamples(10);
        auto StartWaveform = [&](const PinSetupStruct pinStruct) { VI.StartWaveform(pinStruct.pins);};
        auto PostStopWaveform = [&](PinSetupStruct pinStruct) { VI.StopWaveform(pinStruct.pins);};

        // Load the Sync Table in preparation for Trigger API related testing (no errors expected from the loading of this table)
        UnitTestSetupObjects setupObjects(vi100GangNum == 0 ? "SyncTable1_gang0" :
                                          vi100GangNum == 2 ? "SyncTable1_gang2" :
                                          vi100GangNum == 3 ? "SyncTable1_gang3" :
                                          vi100GangNum == 4 ? "SyncTable1_gang4" : "SyncTable1_gang0");

        StringS syncRef;
        const PinML& trigPin("sysTrigOutShared");

        switch (vi100GangNum) {
            case 0: syncRef = "SyncRef_gang0"; break;
            case 2: syncRef = "SyncRef_gang2"; break;
            case 3: syncRef = "SyncRef_gang3"; break;
            case 4: syncRef = "SyncRef_gang4"; break;
            default: syncRef = "SyncRef_gang0"; break;
        }
        SYS.ConnectSyncRef(trigPin, syncRef);

        VI.ForceI(testPins, 0);
        VI.Gate(testPins, VI_GATE_ON);
        usleep(9000);
        VI.DefineRampWaveform(waveformName, testPins, 100e-9, -100e-9, wfSamples, VI_FORCE_I);
        VI.LoadWaveform(waveformName);

        for (TRIGGER_TYPE triggerType: {NO_EXTERNAL_TRIGGER, TRIGGER_START, TRIGGER_STEP}){
            auto PreStartWaveformTest = [&](PinSetupStruct pinStruct) { if (triggerType != NO_EXTERNAL_TRIGGER) VI.ConnectSourceTrigger (testPins, static_cast<VI_TRIGGER_TYPE>(triggerType), syncRef);
                                                                        VI.SelectWaveform(waveformName, testPins);
                                                                        VI.PrepareWaveform();};
            std::stringstream title;
            title << "TC.W." << testNum << "."<< ++subtestNum << " Default state + FI=0 mode + Gate On + define 1 FI ramp waveform of 10 samples + wfTriggerType:" << TriggerTypeEnumStr(triggerType)
                  << " + load it + select it + prepare it. -> VI.StartWaveform";
            StartTestWithFakePostDelayReport(title.str().c_str(), NonDiffPins, useFakeTime, StartWaveform, PreStartWaveformTest, PostStopWaveform);
            if (triggerType != NO_EXTERNAL_TRIGGER) VI.DisconnectSourceTrigger(testPins, static_cast<VI_TRIGGER_TYPE>(triggerType));
        }
        SYS.DisconnectSyncRef(trigPin);
        VI.ForceV(testPins, VI100_DEF_FORCEV);
        VI.Gate(testPins, VI_GATE_OFF_LOZ);
        VI.DeleteWaveform(waveformName);
    }

    // -----------------------------------------------------------------------------------
    void SetNonDefaultsByAPIs(const PinML pins, const char notDefSyncRef[], const StringS & waveform)
    {
        IMPORT_UT_CONTEXT();
        using namespace SEG1::VIC;
        using LTXC::VI100_SUP_LIB::constmin;
        using LTXC::VI100_SUP_LIB::constmax;

        int   const& gangFactor(vi100GangNum == 0 ? 1 : vi100GangNum);

        // This helper is focused on getting the properties and certain registers to their non-default state without
        // major concern for the correct HW ordering of the operations and without concern for successful active settling of the channel output.
        // The Benchmark execution is not guaranteed to be DUT SAFE!
        // The order of the API's should not violate instrument rules that protect the instrument from damage. Otherwise, they are ordered by area of functionality.
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
        // This helper will disable active settling during its execution and then restore the active settling setup to its prior state at the conclusion of its execution.
        // ActiveSettleControlRestore activeSettleControlRestore(pins, 0);
#endif

        // Ganging Configuration
        // double constexpr notDefConfigV(Lower(VI100_DEF_FORCE_VRANGE      ));
        // double const     notDefConfigI(Lower(defVector.forceIRange));
        // This is no-op
        // VI.SetConfig    (pins, notDefConfigV, notDefConfigI               );

        // Connection
        VI_CONNECT_PATH constexpr notDefConnectPath  (VI_TO_DUT      );
        VI_CONNECT_MODE constexpr notDefConnectMode  (VI_MODE_REMOTE );
        VI_CONNECT_MODE constexpr notDefConnectDZMode(VI_MODE_REMOTE );
        VI_GATE_STATE   constexpr notDefGateOffState (VI_GATE_OFF_HIZ);
        VI_GATE_STATE   constexpr notDefGateState    (VI_GATE_ON     );
        VI_SWITCH_MODE  constexpr notDefSwitchMode   (VI_SWITCH_HOT  );
        VI.SetSwitchMode(pins , notDefSwitchMode);
        VI.SetMeasureVRange(pins, VI100_DEF_MEASURE_VRANGE);  // Needed so don't get vRange < VClamp error from VI_GATE_OFF_HIZ
        VI.Gate         (pins , notDefGateOffState );
        CHECK(checkEqual(pins, false, WaitForConBsy(pins)));
        VI.Gate         (pins , notDefGateState );
        CHECK(checkEqual(pins, false, WaitForConBsy(pins)));
        VI.Connect      (pins , notDefConnectPath,   notDefConnectMode);
        CHECK(checkEqual(pins, false, WaitForConBsy(pins)));
        VI.ConnectDZ    (pins , notDefConnectDZMode);
        CHECK(checkEqual(pins, false, WaitForConBsy(pins)));

        // Trigger
        CHECK(notDefSyncRef != DefaultSyncRefName);
#if 0   // FIXME: test trigger delay API's with sprint 25
        double constexpr notDefMeasureTriggerDelay(Higher(VI100_DEF_MEASURE_TRIGGER_DELAY));
        VI.SetMeasureTriggerDelay(pins, notDefMeasureTriggerDelay );
#endif
        VI.ConnectMeasureTrigger(pins, TEST_NON_DEFAULT_TRIGGER_TYPE, notDefSyncRef);
        VI.ConnectSourceTrigger (pins, TEST_NON_DEFAULT_TRIGGER_TYPE, notDefSyncRef);

        // Clamp
        double const notDefClampIMax(VI100_DEF_CLAMPI_MAX - FI_REF_SET_VAL_LSB_arr[5]);
        double const notDefClampIMin(VI100_DEF_CLAMPI_MIN + FV_REF_SET_VAL_LSB_arr[5]);
        double const notDefClampVMax(VI100_DEF_CLAMPV_MAX - std::abs(VCL_REF_HI_LSB));
        double const notDefClampVMin(VI100_DEF_CLAMPV_MIN + std::abs(VCL_REF_LO_LSB));
        VI.SetMeasureIRange(pins, notDefClampIMax); // so that clampsI won't exceed Irange
        VI.SetClampsI   (pins, notDefClampIMax, notDefClampIMin);
        //VI.SetMeasureVRange(pins, notDefClampVMax); // so that clampsV won't exceed MVrange
        VI.SetClampsV   (pins, notDefClampVMax, notDefClampVMin);

        // Ammeter and Load Compensation
        bool                 constexpr notDefAmmeterCompensationState(!VI100_DEF_AMMETERCOMPENSATION_STATE );
        double               constexpr notDefBandwidth               (VI100_DEF_BANDWIDTH * 2              );
        double               const     notDefCompensationVCload      (Higher(VI100_DEF_COMPENSATION_VCLOAD));
        VI_COMPENSATION_TYPE constexpr notDefCompensationType        (VI_COMP_MIN_SETTLING_TIME            );
        VI.SetAmmeterCompensation(pins, notDefAmmeterCompensationState);
        VI.SetBandwidth          (pins, notDefBandwidth);
        VI.SetBandwidthV         (pins, notDefCompensationType, notDefCompensationVCload);

#if TEST_TRANSIENT // FIXME: Theses were deferred until Transient sprint
        // Transient Detect
        bool                constexpr notDefTransientEnable   (!VI100_DEF_TRANSIENT_ENABLE           );
        double              constexpr notDefTransientHighLimit(Lower (VI100_DEF_TRANSIENT_HIGH_LIMIT));
        double              constexpr notDefTransientLowLimit (Higher(VI100_DEF_TRANSIENT_LOW_LIMIT ));
        VI_TRANSIENT_STATUS constexpr notDefTransientMode     (VI_TRANSIENT_TRIP_BOTH               );
        VI_MEASURE_TYPE     constexpr notDefTransientType     (VI_MEASURE_I                         );
        if (notDefTransientEnable)
            VI.EnableTransientDetect(pins);
        else
            VI.DisableTransientDetect(pins);
        VI.SetTransientLimits(pins, notDefTransientType,      notDefTransientMode,            notDefTransientHighLimit, notDefTransientLowLimit);
#endif
        // Force
        double        const     notDefForceI     (FI_REF_SET_VAL_LSB_arr[5]                                    );
        double        const     notDefForceIRange(Higher(Higher(VI100_DEF_FORCE_IRANGE*gangFactor            )));
        double        const     expNotDefForceIRange(PromoteToHardwareFCMIRange(notDefForceIRange, gangFactor ));
        double        const     notDefForceV     (FV_REF_SET_VAL_LSB_arr[1]                                    );
        double        constexpr notDefForceVRange(Higher(Higher(VI100_DEF_FORCE_VRANGE)                       ));
        double        const     expForceVRange   (PromoteToHardwareForceVRange(notDefForceVRange)              );
        VI_FORCE_TYPE constexpr notDefForceType  (VI_FORCE_I      );
        VI.SetClampsV      (pins, VI100_MIN_CLAMPV_MAX, VI100_MAX_CLAMPV_MIN); // in VM mode or VI_GATE_OFF_HIZ the mvrangr will depends on the force value, if ForceV < ClampVMax will report error
        VI.ForceV          (pins, notDefForceV        , notDefForceVRange   );
        VI.SetMeasureVRange(pins, VI100_DEF_MEASURE_VRANGE                  ); // still use default MVrange here
        VI.ForceI          (pins, notDefForceI        , notDefForceIRange   );

        // Measurement
        double          const     notDefInvalidMeasValue(888.77e-3                                );
        double          constexpr notDefMeasDelay       (Higher(1e-06                             ));
        double          const     notDefMeasIRange      ( VI100_DEF_MEASURE_IRANGE / 10            );  // Needs to be a promoted value so check will pass.
        double          constexpr notDefMeasVRange      (VI100_DEF_MEASURE_VRANGE / 4              );  // Needs to be a promoted value so check will pass.
        unsigned        constexpr notDefMeasSamples     (Higher(VI100_DEF_MEASURE_SAMPLES         ));
        unsigned        constexpr notDefSamplesAvgCount (Higher(VI100_DEF_SAMPLES_AVG_COUNT       ));
        MEASURE_METHOD  constexpr notDefMeasMethod      (MEASURE_SERIAL                           );
        VI_MEASURE_MODE constexpr notDefMeasMode        (VI_MEASURE_SAMPLES                       );
        VI_MEASURE_TYPE constexpr notDefMeasType        (VI_MEASURE_I                             );
        VI.SetInvalidMeasureValue(pins, notDefInvalidMeasValue                                               );
        VI.SetMeasureDelay       (pins, notDefMeasDelay                                                      );
        VI.SetMeasureVRange      (pins, notDefMeasVRange                                                     );
        VI.SetMeasureMethod      (      notDefMeasMethod                                                     );
        VI.ClearMeasurements     (pins);
        VI.StartMeasure          (pins, notDefMeasType,         notDefMeasMode);
        VI.SetMeasureSamples     (pins, notDefMeasSamples                     );
        VI.SetSamplesAverageCount(pins, notDefSamplesAvgCount                 );

        // Miscellaneous
        bool             constexpr notDefAutoRailsState(!VI100_DEF_AUTO_RAILS_STATE );
        double           const     notDefRailVmax      (Higher(VI100_DEF_CLAMPV_MAX));
        double           const     notDefRailVmin      (Lower (VI100_DEF_CLAMPV_MIN));
        double           constexpr notDefTimeout       (100e-6                      ); //100us timeout for presetup StartMeasure.
        VI_ACCURACY_MODE constexpr notDefAccuracyMode  (VI_ACCURACY_LOW             );
        VI_RAILS_MODE    constexpr notDefRailsMode     (VI_RAILS_BALANCED           );
        double           const     notDefRailsModeVmax (VI100_BALANCED_RAIL_VMAX    );
        double           const     notDefRailsModeVmin (VI100_BALANCED_RAIL_VMIN    );

        const RailsPower railsPower(notDefRailsModeVmax, notDefRailsModeVmin);
        bool dummyValid(true);
        double clampImaxLimit(constmin(railsPower.GetClampImaxQ1(expNotDefForceIRange, gangFactor, dummyValid), railsPower.GetClampImaxQ2(expNotDefForceIRange, notDefForceV, gangFactor, dummyValid)));
        double clampIminLimit(constmax(railsPower.GetClampIminQ4(expNotDefForceIRange, notDefForceV, gangFactor, dummyValid), railsPower.GetClampIminQ3(expNotDefForceIRange, gangFactor, dummyValid)));

        VI.SetAccuracy  (pins, notDefAccuracyMode );
        VI.SetTimeout   (      notDefTimeout      );

        VI.ForceV          (pins, notDefForceV,    notDefForceVRange);
        VI.SetMeasureVRange(pins, notDefMeasVRange                  ); // keep MVrange unchanged
        // VI.SetRailsV    (pins, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN); // set rails back to defaults
        if (VI.GetClampImax(pins) <= clampImaxLimit && VI.GetClampImin(pins) >= clampIminLimit){
            VI.SetRailsV    (pins, notDefRailVmax, notDefRailVmin, notDefRailsMode); // set rails by rail mode
        }
        VI.SetRailsV    (pins, notDefRailVmax, notDefRailVmin    ); // set rails

        VI.ForceI       (pins, notDefForceI  , notDefForceIRange );

        // This needs to be performed after the Miscellaneous API's otherwise the Waveform Glitch Protection feature will cause errors
        // to be reported for VI.SetRailsV(), VI.ForceI() and VI.ForceV() calls in the section above.
        if (waveform.Length() != 0) {
            // pins are already in FI mode and gated on in prior steps.
            double const& notDefWaveformRange     (expNotDefForceIRange);
            double const& notDefWaveformSampleRate(VI100_MIN_WAVEFORM_SAMPLE_RATE);
            VI.DefineTriangleWaveform(waveform, pins, 0.5e-3, 1.0e-3, VI100_MAX_WAVEFORM_SAMPLE, VI_FORCE_I);
            VI.SetWaveformLoopCount  (waveform, Higher(VI100_DEF_WAVEFORM_LOOP_COUNT));
            VI.SetWaveformRange      (waveform, notDefWaveformRange);
            VI.SetWaveformSampleRate (waveform, notDefWaveformSampleRate);
            VI.LoadWaveform          (waveform);
            VI.SelectWaveform        (waveform, pins);
            VI.PrepareWaveform       ();
            VI.StartWaveform         (pins);
        }

        VI.Wait(pins); // for active settle down
    }

    // GetTheFirstVicRegisterBus
    // To get the first VIC segment. A COSMOS exception would be thrown if no VIC segment is detected.
    Core::RegisterBus& GetTheFirstVicRegisterBus()
    {
        static constexpr int VIC_SEG1_INDEX  = 1;
        static Core::RegisterBus* firstVicRegisterBus;

        if (firstVicRegisterBus != NULL) {
            return *firstVicRegisterBus;
        }

        const LTXC::Core::Resource vi100Rsrcs(getAllVI100Resources());
        for (Core::SlotRsrcIter slotItr(vi100Rsrcs); !slotItr.atEnd(); ++slotItr) {
            IntS slot = slotItr.getSlotId();
            Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
            firstVicRegisterBus = &(instr->getRegisterBusByIndex(VIC_SEG1_INDEX));
            return *firstVicRegisterBus;
        }

        COSMOS_THROW(Cosmos::RuntimeError, "VI100 registerBus access error", "No VIC segment is detected.");
    }
}

// -----------------------------------------------------------------------------------
TEST(AdapterBoardCheck)
{
    PrintTestName();

    doNotRunHUT = false;  // initialze back to false for opvar changes.

    const char* pnumBrds(getenv("vi100NumBoards"));
    const char* pnumSites(getenv("vi100NumSites"));
    const char* pgangNum(getenv("vi100GangNum"));

    if (pnumBrds)
        vi100NumBoards = atoi(pnumBrds);
    else
        vi100NumBoards = intVar("AdapterBoardCheck_NumBoards");

    if (pnumSites)
        vi100NumSites = atoi(pnumSites);
    else
        vi100NumSites = intVar("AdapterBoardCheck_NumSites");

    if (pgangNum)
        vi100GangNum = atoi(pgangNum);
    else
        vi100GangNum = intVar("AdapterBoardCheck_GangNum");

    // For the Adapterboard test the header information needs to come after boards, sites, and gang are set as global variables.
    PrintTestHeaderInformation();

    const int MAX_BRDS_TO_USE(2);
    int numVi10016Brds(0);
    int numVi10032Brds(0);
    int cnt(0);
    Core::Resource allRsrcs("AllSystemResources");
    for (Core::SlotRsrcIter rItr(allRsrcs); !rItr.atEnd(); ++rItr) {
        if (cnt < MAX_BRDS_TO_USE) {
            Core::InstrumentInfo const &iInfo(rItr.getInstrInfo());
            Core::InstrumentId const &id(iInfo.getId());
            const std::string &partNum(id.partNum());
            const std::string &varNum(id.variationId());
            // const std::string &revNum(id.revisionId());
            // std::cout<<"  Slot: " << rItr.getSlotId() << " partNum: " << partNum << " varNum: " << varNum << std::endl;
            if (partNum.compare(PHX_VI100::UTL_INSTRUMENT_PARTNUM_VI100_16) == 0) {
                ++numVi10016Brds;
                ++cnt;
            }
            else if (partNum.compare(PHX_VI100::UTL_INSTRUMENT_PARTNUM_VI100_32) == 0) {
                ++numVi10032Brds;
                ++cnt;
            }
        }
    }

    if (cnt == 0) {
        std::cout << "Skipping HUT run, no VI100 boards found." << std::endl;
        doNotRunHUT = true;
        return;
    }

    int maxSitesToTest(0);
    int maxBrdsToTest(0);
    if (numVi10016Brds) {
        if (vi100NumBoards < MAX_BRDS_TO_USE) {
            maxSitesToTest = 2;
            maxBrdsToTest = 1;
        }
        else if(numVi10016Brds >= MAX_BRDS_TO_USE) { // can either be 1 or 2 vi100_16 brds
            maxSitesToTest = 4;
            maxBrdsToTest = 2;
        }
        else if (numVi10032Brds) {
            maxSitesToTest = 4;
            maxBrdsToTest = 2;
        }
        else {
            maxSitesToTest = 2;
            maxBrdsToTest = 1;
        }
    }
    else if (numVi10032Brds >= MAX_BRDS_TO_USE) { // can either be 1 or 2 vi100_32 brds
        if (vi100NumBoards < MAX_BRDS_TO_USE) {
            maxSitesToTest = 4;
            maxBrdsToTest = 1;
        }
        else {
            maxSitesToTest = 8;
            maxBrdsToTest = 2;
        }
    }
    else { // single vi100_32
        maxSitesToTest = 4;
        maxBrdsToTest = 1;
    }

    std::cout << "maxBrdsToTest: " << maxBrdsToTest << " maxSitesToTest: " << maxSitesToTest << std::endl;
    if (vi100NumBoards > maxBrdsToTest) {
        std::cout << "Skipping HUT run, Too many boards requested. Requested boards: " << vi100NumBoards << " detected boards: " << maxBrdsToTest << std::endl;
        doNotRunHUT = true;
        return;
    }

    if (vi100NumSites > maxSitesToTest) {
        std::cout << "Skipping HUT run, Too many sites requested than resources available. Requested sites: " << vi100NumSites << " supported sites: " << maxSitesToTest << std::endl;
        doNotRunHUT = true;
        return;
    }

    if((numVi10032Brds == MAX_BRDS_TO_USE) && (MAX_BRDS_TO_USE == vi100NumBoards) && (numVi10016Brds != MAX_BRDS_TO_USE) && (4 == vi100NumSites)) {
        std::cout << "Skipping HUT run, Do not need to test VI100_32 (2 boards) with 4 sites." << std::endl;
        doNotRunHUT = true;
        return;
    }

    std::string defaultLB("brd1_1site_gang0");  // safe adapterboard to load in case a selected adapterboard has insufficient resources.

    std::stringstream needAdapterboard;
    needAdapterboard << "brd" << vi100NumBoards <<"_" << vi100NumSites << "site_gang" << vi100GangNum;
    // std::cout << "needAdapterboard: " << needAdapterboard.str() << std::endl;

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

    // Note: static ganging is being used and the PinType used by the adapterboard will determine ganging.
    // FIXME need to figure out how to support dynamic ganging testing. Focus on SetConfig and SetConfigIndependent APIs.

    UT_DEBUG::displayPins(TestProgram::GetActiveAdapterboard().GetPinList());

    const LTXC::Core::Resource vi100Rsrcs(getAllVI100Resources());
    Core::HWContext& hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register& reg(hwc.getRegister());

#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
    // Set Act_Settle
    ActiveSettleControl::GetInstance().SetIsUnitTestProgram(true);  // Tell the class this is coming from an HUT (not to be used for FUT or PUT).
#endif

    // FCM_CSR.CAL_BYPASS default is 0, set it to 1, because we don't want the CAL behavior to affect the HUT.
    LTXC::VI100_SUP_LIB::enableCalBypass();

    // override LB_PRESENT because HUT doesn't test with a loadboard
    VI100_CommonUtil::LbPresentBypass(vi100Rsrcs);

#ifdef XADC_AMUX_GND
    using namespace LTXC::PHX_VI100::SEG1::VIC;
    for (Core::SegmentRsrcIter segItr(vi100Rsrcs); !segItr.atEnd(); ++segItr) {
        const Core::ResourceItem& rsrcItem = segItr->getFirstResourceItem();
        if (IsO2Variant(rsrcItem)) {
            reg.setResource(rsrcItem);
            reg.write(XADC_CSR, XADC_CSR_DBG_AMUX_WE | XADC_CSR_DBG_AMUX_EN | (4 << XADC_CSR_DBG_AMUX_OFFSET));
        }
    }
#endif
}

//------------------------------------------------------------------------------
// Display Slot info
//------------------------------------------------------------------------------
TEST(InstrumentBoardInfo)
{
    PrintTestName();
    PrintTestHeaderInformation();

    if (doNotRunHUT) {
        std::cout << "Skipping HUT run" << std::endl;
        return;
    }

    PinML testPins;
    PinML testRefPins;
    GetPinsFromStrategy(NonDiffPins, testPins, testRefPins);

    const FpgaRev CPIn_FpgaRevMin   ("CPIn FPGA Revision", 1,6,3);
    const FpgaRev VIC_FpgaRevMin_16 ("SEG1-VIC-1855-FPGA Revision", 3,1,19);
    const FpgaRev VIC_FpgaRevMin_32_SEG1 ("SEG1-VIC-1854-FPGA Revision", 3,1,19);
    const FpgaRev VIC_FpgaRevMin_32_SEG2 ("SEG2-VIC-1854-FPGA Revision", 3,1,19);

    VERBOSE_TEXT(std::cout << "Minimum FPGA Revisions" << std::endl);
    CPIn_FpgaRevMin.Display();
    VIC_FpgaRevMin_16.Display();
    VIC_FpgaRevMin_32_SEG1.Display();
    VIC_FpgaRevMin_32_SEG2.Display();
    VERBOSE_TEXT(std::cout << std::endl);

    Core::Register& reg(Core::HWContext::getCurrentThreadHWContext().getRegister());

    // for each installed VI100_PN
    VERBOSE_TEXT(std::cout << "Actual FPGA Revisions" << std::endl);
    const utl_IPinML iPinML = UTL_GetInternalPinML(testPins);
    Core::SitelessHwResource sitelessPinRsrc(iPinML.GetFilteredTesterBusResource()); // NOTE: use site less resource in case site(s) is(are) disable in the first HUT run
    for (Core::SlotRsrcIter i_slot(sitelessPinRsrc); !i_slot.atEnd(); ++i_slot)
    {
        IntS slot = i_slot.getSlotId();
        Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
        bool isVI100_16(instr->getId().partNum() == PHX_VI100::UTL_INSTRUMENT_PARTNUM_VI100_16); // true: VI100_16, false: VI100_32
        BoolS slotValid(false);
        BoardInfoStruct brdInfo = SYS.TesterBoardInfo(TESTHEAD_CRATE, slot, slotValid);
        int instr_at_slot = brdInfo.PartNumber;
        CHECK_EQUAL(true, slotValid);

        // Display the board information similar to the way it appears in the cmiService log
        Core::InstrumentInfo const &iInfo(i_slot.getInstrInfo());
        std::cout << "  " << iInfo << ", PN# " << brdInfo.Prefix << "-" << brdInfo.PartNumber << ", SN# " << brdInfo.SerialNumber << ", VRev " << brdInfo.Variation << "." << brdInfo.Revision << std::endl;

        // For HW VI100_32 -02 version, VI100_16 -05 version, Measure Ovf/Uvf Alarm test should be skipped.
        if ((isVI100_16 && brdInfo.Variation == 5) || (!isVI100_16 && brdInfo.Variation == 2))
            isVi100_32v2_16v5 = true;

        {
            using namespace SEG0::CPIN;
            Core::RegisterBus &cpinRegBus(instr->getRegisterBusByName(SegmentInfo::CPIN_SEG_NAME));
            SegmentInfo::CacheCpinSegRegisterBus(slot, cpinRegBus);
            reg.setRegisterBus(cpinRegBus);
            const uint32_t cpinFpgaRev(reg.read(FPGA_REV));

            // Display and check the CPIn FPGA Rev info
            FpgaRev CPIn_FpgaRev("CPIn FPGA Revision",
                                 ((cpinFpgaRev & FPGA_REV_MAJOR) >> FPGA_REV_MAJOR_OFFSET),
                                 ((cpinFpgaRev & FPGA_REV_MINOR) >> FPGA_REV_MINOR_OFFSET),
                                 ((cpinFpgaRev & FPGA_REV_REV)   >> FPGA_REV_REV_OFFSET));

            CPIn_FpgaRev.Display(slot);
            CHECK(CPIn_FpgaRev >= CPIn_FpgaRevMin);
        }

        {
            using namespace SEG1::VIC;
            Core::RegisterBus &vicRegBus(instr->getRegisterBusByName(SegmentInfo::VIC_SEG1_NAME));
            SegmentInfo::CacheVicSeg1RegisterBus(slot, vicRegBus);
            reg.setRegisterBus(vicRegBus);
            regBusForTraceMark = &vicRegBus;
            const uint32_t vicFpgaRev(reg.read(FPGA_REV));
            std::string vicFpgaRevName(isVI100_16 ? "SEG1-VIC-1855-FPGA Revision" : "SEG1-VIC-1854-FPGA Revision");

            // Display and check the VIC FPGA Rev info
            FpgaRev VIC_FpgaRev(vicFpgaRevName,
                                ((vicFpgaRev & FPGA_REV_MAJOR) >> FPGA_REV_MAJOR_OFFSET),
                                ((vicFpgaRev & FPGA_REV_MINOR) >> FPGA_REV_MINOR_OFFSET),
                                ((vicFpgaRev & FPGA_REV_REV)   >> FPGA_REV_REV_OFFSET));

            VIC_FpgaRev.Display(slot);
            CHECK(VIC_FpgaRev >= (isVI100_16 ? VIC_FpgaRevMin_16 : VIC_FpgaRevMin_32_SEG1));
        }

        {
            // for VI100_32 Segment2
            if (!isVI100_16) {
                using namespace SEG1::VIC; // register FPGA_REV has the same name and address in segment1 and segment2
                Core::RegisterBus &vicRegBus(instr->getRegisterBusByName(SegmentInfo::VIC_SEG2_NAME));
                reg.setRegisterBus(vicRegBus);
                const uint32_t vicFpgaRev(reg.read(FPGA_REV));
                std::string vicFpgaRevName("SEG2-VIC-1854-FPGA Revision");

                // Display and check the VIC FPGA Rev info
                FpgaRev VIC_FpgaRev(vicFpgaRevName,
                                    ((vicFpgaRev & FPGA_REV_MAJOR) >> FPGA_REV_MAJOR_OFFSET),
                                    ((vicFpgaRev & FPGA_REV_MINOR) >> FPGA_REV_MINOR_OFFSET),
                                    ((vicFpgaRev & FPGA_REV_REV)   >> FPGA_REV_REV_OFFSET));

                VIC_FpgaRev.Display(slot);
                CHECK(VIC_FpgaRev >= VIC_FpgaRevMin_32_SEG2);

#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
                if (VIC_FpgaRev >= VIC_FpgaRevMin_32_SEG2) {
                    // Disable Act_Settle
                    ACT_SETTLE_Changed = true;
                    ActiveSettleControl::GetInstance().SetActiveSettle(0);
                }
#endif
            }
        }
    }
}

//------------------------------------------------------------------------------
// Setup high voltage. Report an error if the setup fails.
// Note: This test must be executed after the LoadBoardCheck and before any test that needs to produce high voltage and it must not be bypassed.
//------------------------------------------------------------------------------
TEST(HighVoltageSetup)
{
    PrintTestName();

    if (doNotRunHUT) {
        std::cout << "Skipping HUT run" << std::endl;
        return;
    }

    Core::HWContext& hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register& reg(hwc.getRegister());

    bool ret = true;
    bool EnableHighVoltageOverride(true);
    bool EnableHighVoltageOverrideStatusCheck(false);
    int HVPowerUpDelay_us(2000000);
    int HVPowerDownDelay_us(5000);
    CHECK((ret = hvHelper.Setup(reg, EnableHighVoltageOverride, HVPowerUpDelay_us, HVPowerDownDelay_us, EnableHighVoltageOverrideStatusCheck, verboseLevel() >= 5)));
    if (!ret) {
        VERBOSE_TEXT(std::cout << "The SoftwareHighVoltageOverride failed and HV testing will be skipped." << std::endl);
    }
}

TEST(EnableSimTrace)
{
    if (doNotRunHUT) {
        // std::cout << "Skipping HUT run" << std::endl;
        return;
    }

    enableSimTrace = false;
    PrintTestName();
    enableSimTrace = true;
    std::cout << "SimTrace has been enabled!\n";

    PinML testPins;
    PinML testRefPins;
    GetPinsFromStrategy(NonDiffPins, testPins, testRefPins);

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
// Cannot disable this test.  Needs to be the first test ran that uses StartTest.
TEST(NoOp)
{
    PrintTestName();
    PrintTestHeaderInformation();

    if (doNotRunHUT) {
        std::cout << "Skipping HUT run" << std::endl;
        return;
    }

    bool useFakeTime(false);
    auto NoOp = [](PinSetupStruct pinStruct){  };
    StartTest("TC.NoOp.1, NoOp ", NonDiffPins, useFakeTime, NoOp);
}

// -----------------------------------------------------------------------------------
#if 0
TEST(GangingConfig)
{
    PrintTestName();
    PrintTestHeaderInformation();

    if (doNotRunHUT) {
        std::cout << "Skipping HUT run" << std::endl;
        return;
    }
    bool useFakeTime(false);
}
#endif
// -----------------------------------------------------------------------------------

TEST(Connection)
{
    PrintTestName();
    PrintTestHeaderInformation();

    if (doNotRunHUT) {
        std::cout << "Skipping HUT run" << std::endl;
        return;
    }
    bool useFakeTime(false);

    PinML testPins;
    PinML testRefPins;
    GetPinsFromStrategy(NonDiffPins, testPins, testRefPins);

    auto ConnectToDUTRemote = [](PinSetupStruct pinStruct){ VI.Connect(pinStruct.pins, VI_TO_DUT, VI_MODE_REMOTE); };
    auto ConnectToDUTVM     = [](PinSetupStruct pinStruct){ VI.Connect(pinStruct.pins, VI_TO_DUT, VI_MODE_VM); };
    auto ConnectToDUTLocal  = [](PinSetupStruct pinStruct){ VI.Connect(pinStruct.pins, VI_TO_DUT, VI_MODE_LOCAL); };
    auto ConnectDZLocal     = [](PinSetupStruct pinStruct){ VI.ConnectDZ(pinStruct.pins, VI_MODE_LOCAL); };
    auto ConnectDZRemote    = [](PinSetupStruct pinStruct){ VI.ConnectDZ(pinStruct.pins, VI_MODE_REMOTE); };
    auto Disconnect         = [](PinSetupStruct pinStruct){ VI.Disconnect(pinStruct.pins); };
    auto DisconnectVM       = [](PinSetupStruct pinStruct){ VI.Disconnect(pinStruct.pins); VI.Gate(pinStruct.pins, VI_GATE_OFF_LOZ); };
    auto GateOffLozFromVM   = [](PinSetupStruct pinStruct){ VI.Gate(pinStruct.pins, VI_GATE_OFF_LOZ); };

    VI.Gate(testPins, VI_GATE_OFF_HIZ);
    StartTest("TC.CD.1, Disconnect -> Connect VI_TO_DUT mode VI_MODE_REMOTE", NonDiffPins, useFakeTime, ConnectToDUTRemote, Disconnect);
    StartTest("TC.CD.2, Connect -> Disconnect from VI_MODE_REMOTE", NonDiffPins, useFakeTime, Disconnect, ConnectToDUTRemote);
    StartTest("TC.CD.3, Disconnect -> Connect VI_TO_DUT mode VI_MODE_VM", NonDiffPins, useFakeTime, ConnectToDUTVM, DisconnectVM);
    VI.Disconnect(testPins);
    VI.Gate(testPins, VI_GATE_OFF_LOZ);
    StartTest("TC.CD.4, Connect -> Disconnect from VI_MODE_VM", NonDiffPins, useFakeTime, Disconnect, ConnectToDUTVM, GateOffLozFromVM);
    StartTest("TC.CD.5, Connect -> Connect from VI_TO_DUT to VI_TO_DUT VI_MODE_LOCAL No-Op", NonDiffPins, useFakeTime, ConnectToDUTLocal, ConnectToDUTLocal);
    StartTest("TC.CD.6, ConnectDZ -> ConnectDZ VI_from VI_MODE_LOCAL to VI_MODE_REMOTE", NonDiffPins, useFakeTime, ConnectDZRemote, ConnectDZLocal);
    StartTest("TC.CD.7, ConnectDZ -> ConnectDZ VI_MODE_REMOTE No-Op", NonDiffPins, useFakeTime, ConnectDZRemote, ConnectDZRemote); // Purposely redundant.
    StartTest("TC.CD.8, Disconnect -> Disconnect No-Op", NonDiffPins, useFakeTime, Disconnect, Disconnect);

    // Restore defaults
    VI.ConnectDZ(testPins, VI_MODE_LOCAL);
    // ConnectVM will change to FI mode and modify FI range, so need to restore
    VI.SetMeasureVRange(testPins, VI100_DEF_CLAMPV_MAX);
    VI.Force(testPins, VI_FORCE_I, VI100_DEF_FORCEI, VI100_DEF_FORCE_IRANGE, VI100_DEF_CLAMPV_MAX, VI100_DEF_CLAMPV_MIN);
    VI.Force(testPins, VI_FORCE_V, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE, VI100_DEF_CLAMPI_MAX, VI100_DEF_CLAMPI_MIN);
    VI.SetMeasureVRange(testPins, VI100_DEF_MEASURE_VRANGE);
    VI.Disconnect(testPins);
}

// -----------------------------------------------------------------------------------
TEST(Gate)
{
    PrintTestName();
    PrintTestHeaderInformation();

    if (doNotRunHUT) {
        std::cout << "Skipping HUT run" << std::endl;
        return;
    }
    bool useFakeTime(false);

    PinML testPins;
    PinML testRefPins;
    GetPinsFromStrategy(NonDiffPins, testPins, testRefPins);

    auto GateOffLoz = [](PinSetupStruct pinStruct){ VI.Gate(pinStruct.pins, VI_GATE_OFF_LOZ); };
    auto GateOffHiz = [](PinSetupStruct pinStruct){ VI.Gate(pinStruct.pins, VI_GATE_OFF_HIZ); };
    auto GateOn     = [](PinSetupStruct pinStruct){ VI.Gate(pinStruct.pins, VI_GATE_ON); };

    StartTest("TC.G.1, GATE_OFF_LOZ -> VI_GATE_ON", NonDiffPins, useFakeTime, GateOn, GateOffLoz);
    StartTest("TC.G.2, GATE_ON -> VI_GATE_OFF_LOZ", NonDiffPins, useFakeTime, GateOffLoz, GateOn);
    StartTest("TC.G.3, GATE_OFF_LOZ -> VI_GATE_OFF_HIZ", NonDiffPins, useFakeTime, GateOffHiz, GateOffLoz);
    // Enable FI mode before entering TC.G.4, as it will be more faster when the channel in FI mode for GangBy2
    VI.Force(testPins, VI_FORCE_I, VI100_DEF_FORCEI, VI100_DEF_FORCE_IRANGE, VI100_DEF_CLAMPV_MAX, VI100_MAX_CLAMPV_MIN);
    StartTest("TC.G.4, GATE_OFF_HIZ -> VI_GATE_ON", NonDiffPins, useFakeTime, GateOn, GateOffHiz);
    StartTest("TC.G.5, GATE_ON -> VI_GATE_OFF_HIZ", NonDiffPins, useFakeTime, GateOffHiz, GateOn);
    StartTest("TC.G.6, GATE_OFF_HIZ -> VI_GATE_OFF_LOZ", NonDiffPins, useFakeTime, GateOffLoz, GateOffHiz);
    StartTest("TC.G.7, GATE_OFF_LOZ -> VI_GATE_OFF_LOZ No-Op", NonDiffPins, useFakeTime, GateOffLoz, GateOffLoz);

    // Restore defaults
    VI.Gate(testPins, VI_GATE_OFF_LOZ);
}

TEST(Triggers)
{
    PrintTestName();
    PrintTestHeaderInformation();

    if (doNotRunHUT) {
        std::cout << "Skipping HUT run" << std::endl;
        return;
    }

    bool useFakeTime(false);
    PinML testPins;
    PinML testRefPins;
    GetPinsFromStrategy(NonDiffPins, testPins, testRefPins);

    // Load the Sync Table in preparation for Trigger API related testing (no errors expected from the loading of this table)
    UnitTestSetupObjects setupObjects(vi100GangNum == 0 ? "SyncTable1_gang0" :
                                      vi100GangNum == 2 ? "SyncTable1_gang2" :
                                      vi100GangNum == 3 ? "SyncTable1_gang3" :
                                      vi100GangNum == 4 ? "SyncTable1_gang4" : "SyncTable1_gang0");
    CHECK(setupObjects.Valid());

    StringS syncRef;
    const PinML& trigPin("sysTrigOutShared");

    switch (vi100GangNum) {
        case 0: syncRef  = "SyncRef_gang0"; break;
        case 2: syncRef  = "SyncRef_gang2"; break;
        case 3: syncRef  = "SyncRef_gang3"; break;
        case 4: syncRef  = "SyncRef_gang4"; break;
        default: syncRef = "SyncRef_gang0"; break;
    }
    SYS.ConnectSyncRef(trigPin, syncRef);

    auto DisconnectMeasureTriggerStart = [](PinSetupStruct pinStruct){ VI.DisconnectMeasureTrigger(pinStruct.pins, VI_TRIGGER_START); };
    auto DisconnectMeasureTriggerStep = [](PinSetupStruct pinStruct){ VI.DisconnectMeasureTrigger(pinStruct.pins, VI_TRIGGER_STEP); };
    auto ConnectMeasureTriggerStart = [=](PinSetupStruct pinStruct){ VI.ConnectMeasureTrigger(pinStruct.pins, VI_TRIGGER_START, syncRef); };
    auto ConnectMeasureTriggerStep = [=](PinSetupStruct pinStruct){ VI.ConnectMeasureTrigger(pinStruct.pins, VI_TRIGGER_STEP, syncRef); };

    auto DisconnectSourceTriggerStart = [](PinSetupStruct pinStruct){ VI.DisconnectSourceTrigger(pinStruct.pins, VI_TRIGGER_START); };
    auto DisconnectSourceTriggerStep = [](PinSetupStruct pinStruct){ VI.DisconnectSourceTrigger(pinStruct.pins, VI_TRIGGER_STEP); };
    auto ConnectSourceTriggerStart = [=](PinSetupStruct pinStruct){ VI.ConnectSourceTrigger(pinStruct.pins, VI_TRIGGER_START, syncRef); };
    auto ConnectSourceTriggerStep = [=](PinSetupStruct pinStruct){ VI.ConnectSourceTrigger(pinStruct.pins, VI_TRIGGER_STEP, syncRef); };

    // [1] No-Op#1: From default to DisconnectMeasureTrigger
    StartTest("TC.Trig.1.1, Default state -> DisconnectMeasureTrigger VI_TRIGGER_START No-Op", NonDiffPins, useFakeTime, DisconnectMeasureTriggerStart);
    // [2] From DisconnectMeasureTrigger for TRIGGER_START to ConnectMeasureTrigger for TRIGGER_START
    StartTest("TC.Trig.1.2, Default state -> ConnectMeasureTrigger VI_TRIGGER_START", NonDiffPins, useFakeTime, ConnectMeasureTriggerStart, DisconnectMeasureTriggerStart);
    // [3] From ConnectMeasureTrigger for TRIGGER_START to ConnectMeasureTrigger for TRIGGER_STEP
    StartTest("TC.Trig.1.3, ConnectMeasureTrigger VI_TRIGGER_START -> ConnectMeasureTrigger VI_TRIGGER_STEP", NonDiffPins, useFakeTime, ConnectMeasureTriggerStep, ConnectMeasureTriggerStart);
    // [4] No-Op#2: From Step trigger connected state to ConnectMeasureTrigger for TRIGGER_STEP
    StartTest("TC.Trig.1.4, ConnectMeasureTrigger VI_TRIGGER_STEP -> ConnectMeasureTrigger VI_TRIGGER_STEP No-Op", NonDiffPins, useFakeTime, ConnectMeasureTriggerStep, ConnectMeasureTriggerStep);
    // [5] From Step trigger connected state to DisconnectMeasureTrigger
    StartTest("TC.Trig.1.5, ConnectMeasureTrigger VI_TRIGGER_STEP -> DisconnectMeasureTrigger VI_TRIGGER_STEP", NonDiffPins, useFakeTime, DisconnectMeasureTriggerStep, ConnectMeasureTriggerStep);

    // [1] No-Op#3: From default to DisconnectSourceTrigger
    StartTest("TC.Trig.2.1, Default state -> DisconnectSourceTrigger VI_TRIGGER_START No-Op", NonDiffPins, useFakeTime, DisconnectSourceTriggerStart);
    // [2] From DisconnectSourceTrigger for TRIGGER_START to ConnectSourceTrigger for TRIGGER_START
    StartTest("TC.Trig.2.2, Default state -> ConnectSourceTrigger VI_TRIGGER_START", NonDiffPins, useFakeTime, ConnectSourceTriggerStart, DisconnectSourceTriggerStart);
    // [3] From ConnectSourceTrigger for TRIGGER_START to ConnectSourceTrigger for TRIGGER_STEP
    StartTest("TC.Trig.2.3, ConnectSourceTrigger VI_TRIGGER_START -> ConnectSourceTrigger VI_TRIGGER_STEP", NonDiffPins, useFakeTime, ConnectSourceTriggerStep, ConnectSourceTriggerStart);
    // [4] No-Op#4: From Step trigger connected state to ConnectSourceTrigger for TRIGGER_STEP
    StartTest("TC.Trig.2.4, ConnectSourceTrigger VI_TRIGGER_STEP -> ConnectSourceTrigger VI_TRIGGER_STEP No-Op", NonDiffPins, useFakeTime, ConnectSourceTriggerStep, ConnectSourceTriggerStep);
    // [5] From Step trigger connected state to DisconnectSourceTrigger
    StartTest("TC.Trig.2.5, ConnectSourceTrigger VI_TRIGGER_STEP -> DisconnectSourceTrigger VI_TRIGGER_STEP", NonDiffPins, useFakeTime, DisconnectSourceTriggerStep, ConnectSourceTriggerStep);

    // Restore defaults
    SYS.DisconnectSyncRef(trigPin);
}

TEST(Clamps)
{
    PrintTestName();
    PrintTestHeaderInformation();

    if (doNotRunHUT) {
        std::cout << "Skipping HUT run" << std::endl;
        return;
    }

    int const& gangFactor(vi100GangNum == 0 ? 1 : vi100GangNum);
    bool useFakeTime(false);
    PinML testPins;
    PinML testRefPins;
    GetPinsFromStrategy(NonDiffPins, testPins, testRefPins);

    // ClampsI
    auto SetClampsIDefault                 = [](PinSetupStruct pinStruct){ VI.SetClampsI(pinStruct.pins, VI100_DEF_CLAMPI_MAX, VI100_DEF_CLAMPI_MIN); };
    auto SetClampsIMinSpan                 = [](PinSetupStruct pinStruct){ VI.SetClampsI(pinStruct.pins, 0, 0); };
    auto SetClampsIMaxSpan                 = [](PinSetupStruct pinStruct){ VI.SetClampsI(pinStruct.pins, 0.005, -0.005); };
    auto SetClampsIHalfDefault             = [](PinSetupStruct pinStruct){ VI.SetClampsI(pinStruct.pins, VI100_DEF_CLAMPI_MAX/2, VI100_DEF_CLAMPI_MIN/2); };
    auto SetClampsIDefaultAndGateOn        = [](PinSetupStruct pinStruct){ VI.SetClampsI(pinStruct.pins, VI100_DEF_CLAMPI_MAX, VI100_DEF_CLAMPI_MIN);
                                                                           VI.Gate(pinStruct.pins, VI_GATE_ON); };
    auto SetClampsIMinSpanAndGateOn        = [](PinSetupStruct pinStruct){ VI.SetClampsI(pinStruct.pins, 0, 0);
                                                                           VI.Gate(pinStruct.pins, VI_GATE_ON); };
    auto SetClampsIDefaultAndGateOnAndFI0  = [](PinSetupStruct pinStruct){ VI.SetClampsI(pinStruct.pins, VI100_DEF_CLAMPI_MAX, VI100_DEF_CLAMPI_MIN);
                                                                           VI.Gate(pinStruct.pins, VI_GATE_ON);
                                                                           VI.ForceI(pinStruct.pins, 0, 0.005); };
    auto SetClampsIDefaultAndGateOffHiz    = [](PinSetupStruct pinStruct){ VI.SetClampsI(pinStruct.pins, VI100_DEF_CLAMPI_MAX, VI100_DEF_CLAMPI_MIN);
                                                                           VI.Gate(pinStruct.pins, VI_GATE_OFF_HIZ); };
    auto SetClampsIMaxGang                 = [&](PinSetupStruct pinStruct){ VI.SetClampsI(pinStruct.pins, VI100_MAX_CLAMPI_MAX * gangFactor, VI100_MIN_CLAMPI_MIN * gangFactor); };
    auto SetClampsIHalfMaxGang             = [&](PinSetupStruct pinStruct){ VI.SetClampsI(pinStruct.pins, VI100_MAX_CLAMPI_MAX * gangFactor /2, VI100_MIN_CLAMPI_MIN * gangFactor /2); };
    auto SetClampsIMaxGangAndGateOn        = [&](PinSetupStruct pinStruct){ VI.SetClampsI(pinStruct.pins, VI100_MAX_CLAMPI_MAX * gangFactor, VI100_MIN_CLAMPI_MIN * gangFactor);
                                                                           VI.Gate(pinStruct.pins, VI_GATE_ON); };
    // [1] From default + gate on state; set Iclamps to min span
    StartTest("TC.C.1.1, SetClampsI: Default+GateOn -> MinSpan", NonDiffPins, useFakeTime, SetClampsIMinSpan, SetClampsIDefaultAndGateOn);

    // [2] From default + gate on state + Iclamps @ min span; set Iclamps to max span
    StartTest("TC.C.1.2, SetClampsI: MinSpan+GateOn -> MaxSpan", NonDiffPins, useFakeTime, SetClampsIMaxSpan, SetClampsIMinSpanAndGateOn);

    // [3] SetClampsI No-Op: From default; set Iclamps to defaults
    StartTest("TC.C.1.3, SetClampsI: Default -> Default No-Op", NonDiffPins, useFakeTime, SetClampsIDefault, SetClampsIDefault);

    // [4] SetClampsI HW No-Op; From default + gate on + FI=0 mode; set Iclamps to defaults/2
    StartTest("TC.C.1.4, SetClampsI: Default+GateOn+FI=0 -> Default/2 HW No-Op", NonDiffPins, useFakeTime, SetClampsIHalfDefault, SetClampsIDefaultAndGateOnAndFI0);

    // [5] From default + gate off HiZ; set Iclamps to defaults/2
    {
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
        // ActiveSettleControlRestore activeSettleControlRestore(testPins, 0);
#endif
        VI.ForceV(testPins, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE); // TC.C.1.5 should in FV mode
        VI.SetClampsV(testPins, VI100_DEF_FORCEV, -VI100_DEF_FORCEV);  // in FI, voltmeter mode or gate off Hiz, the vclamps should be within mvrange, otherwise an error with be reported
        StartTest("TC.C.1.5, SetClampsI: Default+GateOffHiz -> Default/2", NonDiffPins, useFakeTime, SetClampsIHalfDefault, SetClampsIDefaultAndGateOffHiz);
    }

    if (gangFactor > 1)
    {
        VI.SetMeasureIRange(testPins, VI100_MAX_MEASURE_IRANGE);
        // [6] From default + gate on state; set Iclamps to max gang current
        StartTest("TC.C.1.6, SetClampsI: Default+GateOn -> MaxIGang", NonDiffPins, useFakeTime, SetClampsIMaxGang, SetClampsIDefaultAndGateOn);

        // [7] From Iclamps max gang current + gate on state; set default
        StartTest("TC.C.1.7, SetClampsI: MaxIGang+GateOn -> Default", NonDiffPins, useFakeTime, SetClampsIDefault, SetClampsIMaxGangAndGateOn);

        // [8] From default + gate off HiZ; set Iclamps to max gang current/2
        StartTest("TC.C.1.8, SetClampsI: Default+GateOffHiz -> MaxIGang", NonDiffPins, useFakeTime, SetClampsIHalfMaxGang, SetClampsIDefaultAndGateOffHiz);
    }

    // Restore defaults for ClampsI
    VI.SetClampsI(testPins, VI100_DEF_CLAMPI_MAX, VI100_DEF_CLAMPI_MIN);
    VI.SetMeasureIRange(testPins, VI100_DEF_MEASURE_IRANGE);
    VI.Gate(testPins, VI_GATE_OFF_LOZ);

    // ClampsV
    auto SetClampsVDefault                 = [](PinSetupStruct pinStruct){ VI.SetClampsV(pinStruct.pins, VI100_DEF_CLAMPV_MAX, VI100_DEF_CLAMPV_MIN); };
    auto SetClampsVMinSpan                 = [](PinSetupStruct pinStruct){ VI.SetClampsV(pinStruct.pins, 0, 0); };
    auto SetClampsVMaxSpan                 = [](PinSetupStruct pinStruct){ VI.SetClampsV(pinStruct.pins, 1.5, -1.5); };
    auto SetClampsVHalfDefault             = [](PinSetupStruct pinStruct){ VI.SetClampsV(pinStruct.pins, VI100_DEF_CLAMPV_MAX/2, VI100_DEF_CLAMPV_MIN/2); };
    auto SetClampsVDefaultAndGateOnAndFI0  = [](PinSetupStruct pinStruct){ VI.SetClampsV(pinStruct.pins, VI100_DEF_CLAMPV_MAX, VI100_DEF_CLAMPV_MIN);
                                                                           VI.Gate(pinStruct.pins, VI_GATE_ON);
                                                                           VI.ForceI(pinStruct.pins, 0, 0.005); };
    auto SetClampsVMinSpanAndGateOnAndFI0  = [](PinSetupStruct pinStruct){ VI.SetClampsV(pinStruct.pins, 0, 0);
                                                                           VI.Gate(pinStruct.pins, VI_GATE_ON);
                                                                           VI.ForceI(pinStruct.pins, 0, 0.005); };
    auto SetClampsVDefaultAndGateOnAndFV0  = [](PinSetupStruct pinStruct){ VI.SetClampsV(pinStruct.pins, VI100_DEF_CLAMPV_MAX, VI100_DEF_CLAMPV_MIN);
                                                                           VI.Gate(pinStruct.pins, VI_GATE_ON);
                                                                           VI.ForceV(pinStruct.pins, 0.0, 0.0); };
    auto SetClampsVDefaultAndGateOffHiz    = [](PinSetupStruct pinStruct){ VI.SetClampsV(pinStruct.pins, VI100_DEF_CLAMPV_MAX, VI100_DEF_CLAMPV_MIN);
                                                                           VI.Gate(pinStruct.pins, VI_GATE_OFF_HIZ); };
    auto ForceIMaxGangAndGateOn            = [&](PinSetupStruct pinStruct){ VI.ForceI(pinStruct.pins, VI100_MAX_FORCEI * gangFactor, VI100_MAX_FORCE_IRANGE * gangFactor);
                                                                            VI.Gate(pinStruct.pins, VI_GATE_ON); };
    auto ForceIMaxGangAndGateOffHiz        = [&](PinSetupStruct pinStruct){ VI.ForceI(pinStruct.pins, VI100_MAX_FORCEI * gangFactor, VI100_MAX_FORCE_IRANGE * gangFactor);
                                                                            VI.Gate(pinStruct.pins, VI_GATE_OFF_HIZ); };

    VI.SetMeasureVRange(testPins, VI100_DEF_CLAMPV_MAX); // in FI, voltmeter mode or gate off Hiz, the vclamps should be within mvrange, otherwise an error with be reported

    // [1] From default + gate on + FI=0 mode; set Vclamps to min span
    StartTest("TC.C.2.1, SetClampsV: Default+GateOn+FI=0 -> MinSpan", NonDiffPins, useFakeTime, SetClampsVMinSpan, SetClampsVDefaultAndGateOnAndFI0);

    // [2] From default + gate on + FI=0 mode + Vclamps @ min span; set Vclamps to max span
    {
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
        // ActiveSettleControlRestore activeSettleControlRestore(testPins, 0);
#endif
        StartTest("TC.C.2.2, SetClampsV: MinSpan+GateOn+FI=0 -> MaxSpan", NonDiffPins, useFakeTime, SetClampsVMaxSpan, SetClampsVMinSpanAndGateOnAndFI0);
    }

    // [3] SetClampsV No-Op: From default + gate on + FI=0 mode; set Vclamps to defaults
    StartTest("TC.C.2.3, SetClampsV: Default+GateOn+FI=0 -> Default No-Op", NonDiffPins, useFakeTime, SetClampsVDefault, SetClampsVDefaultAndGateOnAndFI0);

    // [4] SetClampsV HW No-Op: From default + gate on; set Vclamps to defaults/2
    StartTest("TC.C.2.4, SetClampsV: Default+GateOn -> Default/2 HW No-Op", NonDiffPins, useFakeTime, SetClampsVHalfDefault, SetClampsVDefaultAndGateOnAndFV0);

    // [5] From default + gate off HiZ; set Vclamps to defaults/2
    VI.ForceI(testPins, VI100_DEF_FORCEI, VI100_DEF_FORCE_IRANGE); // TC.C.2.5 should in FI mode
    VI.SetMeasureVRange(testPins, VI100_DEF_CLAMPV_MAX);           // in FI, voltmeter mode or gate off Hiz, the vclamps should be within mvrange, otherwise an error with be reported
    StartTest("TC.C.2.5, SetClampsV: Default+GateOffHiz -> Default/2", NonDiffPins, useFakeTime, SetClampsVHalfDefault, SetClampsVDefaultAndGateOffHiz);

    if (gangFactor == 2)//updated based on the new updated scenario for GangX2, need to re-check later wether the scenario also applicable for GangX3
    {
        // [6] From FI Max Gang + gate on; set Vclamps to defaults/2
        StartTest("TC.C.2.6, FI:maxGang+GateOn -> SetClampsV: Default/2", NonDiffPins, useFakeTime, SetClampsVHalfDefault, ForceIMaxGangAndGateOn);

        // [7] From FI Max Gang + gate off HiZ; set Vclamps to defaults/2
        StartTest("TC.C.2.7, FI:maxGang+GateOffHiz -> SetClampsV: Default/2", NonDiffPins, useFakeTime, SetClampsVHalfDefault, ForceIMaxGangAndGateOffHiz);
    }

    // Restore defaults for FI and ClampsV
    VI.SetMeasureVRange(testPins, VI100_DEF_CLAMPV_MAX);
    VI.ForceI(testPins, VI100_DEF_FORCEI, VI100_DEF_FORCE_IRANGE);
    VI.Force(testPins, VI_FORCE_V, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE, VI100_DEF_CLAMPI_MAX, VI100_DEF_CLAMPI_MIN);
    VI.SetMeasureVRange(testPins, VI100_DEF_MEASURE_VRANGE);
    VI.SetClampsV(testPins, VI100_DEF_CLAMPV_MAX, VI100_DEF_CLAMPV_MIN);
    VI.Gate(testPins, VI_GATE_OFF_LOZ);
}

TEST(Force)
{
    PrintTestName();
    PrintTestHeaderInformation();

    if (doNotRunHUT) {
        std::cout << "Skipping HUT run" << std::endl;
        return;
    }

    PinML testPins;
    PinML testRefPins;
    GetPinsFromStrategy(NonDiffPins, testPins, testRefPins);

    PinSetupStruct pinStructForNonTest;
    pinStructForNonTest.pins    += testPins;
    pinStructForNonTest.refPins += testRefPins;

    bool useFakeTime(false);

    auto ForceVDefault           = [](PinSetupStruct pinStruct) { VI.ForceV(pinStruct.pins, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE); };
    auto ForceI0AandIrng5mA      = [](PinSetupStruct pinStruct) { VI.ForceI(pinStruct.pins, 0_A, 5_mA); };
    auto ForceI5mAandIrng5mA     = [](PinSetupStruct pinStruct) { VI.ForceI(pinStruct.pins, 5_mA, 5_mA); };
    auto ForceI500nAandIrng500nA = [](PinSetupStruct pinStruct) { VI.ForceI(pinStruct.pins, 500_nA, 500_nA); };
    auto ForceI1AandIrng500mA    = [](PinSetupStruct pinStruct) { int const& gangFactor(vi100GangNum == 0 ? 1 : vi100GangNum);
                                                                  VI.ForceI(pinStruct.pins, 500_mA * gangFactor, 500_mA * gangFactor); };
    auto ForceIDefault           = [](PinSetupStruct pinStruct) { VI.ForceI(pinStruct.pins, VI100_DEF_FORCEI, VI100_DEF_FORCE_IRANGE); };
    // auto ForceVDefault_AMCtoTrue = [](PinSetupStruct pinStruct) {
    //     VI.ForceV(pinStruct.pins, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE);
    //     VI.SetAmmeterCompensation(pinStruct.pins, true);
    // };
    auto ForceI0AandIrng5mA_AMCtoTrue = [](PinSetupStruct pinStruct) {
        VI.ForceI(pinStruct.pins, 0_A, 5_mA);
        VI.SetAmmeterCompensation(pinStruct.pins, true);
    };
    auto AMCtoTrue               = [](PinSetupStruct pinStruct) { VI.SetAmmeterCompensation(pinStruct.pins, true); };
    auto AMCtoFalse              = [](PinSetupStruct pinStruct) { VI.SetAmmeterCompensation(pinStruct.pins, false); };
    auto ForceV0AndVrng2_5V_MeasVrng2_5V = [](PinSetupStruct pinStruct) {
        VI.ForceV(pinStruct.pins, 0_V, 2.5_V);
        VI.SetMeasureVRange(pinStruct.pins, 2.5_V);
    };
    auto ForceV0VandVrng2_5V     = [](PinSetupStruct pinStruct) { VI.ForceV(pinStruct.pins, 0_V, 2.5_V); };
    auto ForceV1_5VandVrng2_5V   = [](PinSetupStruct pinStruct) { VI.ForceV(pinStruct.pins, 1.5_V, 2.5_V); };
    auto ForceV1_5VandVrng5V     = [](PinSetupStruct pinStruct) { VI.ForceV(pinStruct.pins, 1.5_V, 5.0_V); };

    auto ForceCurrentDefault                = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_I, 0_A, 5_mA, 2.5_V); };
    auto ForceCurrentDefaultAndMVRng100V    = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_I, 0_A, 5_mA, 100.0_V, 2.5_V, -2.5_V, UTL_VOID); };
    auto ForceCurrentDefaultAndMVRng2_5V    = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_I, 0_A, 5_mA, 2.5_V, 2.5_V, -2.5_V, UTL_VOID); };
    auto ForceCurrentDefaultAndVclampMax46V  = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_I, 0_A, 5_mA, 46_V, -2.5_V); };
    auto ForceCurrentDefaultAndVclampMax1_5V = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_I, 0_A, 5_mA, 1.5_V, -2.5_V); };
    auto ForceCurrentDefaultAndVclamps1_5V   = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_I, 0_A, 5_mA, 1.5_V); };
    auto ForceCurrent600mAVclamps2_5V        = [](PinSetupStruct pinStruct) { int const& gangFactor(vi100GangNum == 0 ? 1 : vi100GangNum);
                                                                              VI.SetMeasureVRange(pinStruct.pins, 2.5_V);
                                                                              VI.Force(pinStruct.pins, VI_FORCE_I, 300_mA * gangFactor, 300_mA * gangFactor, 2.5_V); };
    auto Force3_8_preSetup = [](PinSetupStruct pinStruct) {
        VI.SetClampsI(pinStruct.pins, 0.0_A);
        VI.SetMeasureIRange(pinStruct.pins, 5_mA);
        VI.Force(pinStruct.pins, VI_FORCE_V, 1.5_V, 2.5_V, 0.5_A, 50_mA, -50_mA, UTL_VOID);
        VI.SetClampsI(pinStruct.pins, 0.0_A);
        VI.ForceV(pinStruct.pins, VI_FORCE_V, 0.0_V);
        VI.SetMeasureVRange(pinStruct.pins, 100_V); // Force3_8 will set the vclamps up to -45V, 100V; in FI, voltmeter mode or gate off Hiz, the vclamps should be within mvrange, otherwise an error with be reported
    };
    auto Force3_8                          = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_I, 500_nA, 500_nA, 100_V, -45_V); };

    auto ForceVoltageDefault                = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_V, 0_V, 2.5_V, 5_mA); };
    auto ForceVoltageDefaultAndMVRng2_5V    = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_V, 0_V, 2.5_V, 5_mA);
                                                                             VI.SetMeasureVRange(pinStruct.pins, 2.5_V); }; // in FI, voltmeter mode or gate off Hiz, the vclamps should be within mvrange, otherwise an error with be reported
    auto ForceVoltageDefaultAndMVRng50V     = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_V, 0_V, 2.5_V, 5_mA);
                                                                             VI.SetMeasureVRange(pinStruct.pins, 50_V); };  // in FI, voltmeter mode or gate off Hiz, the vclamps should be within mvrange, otherwise an error with be reported
    auto ForceVoltageDefaultAndMIRng5mA     = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_V, 0_V, 2.5_V, 5_mA, 5_mA, -5_mA, UTL_VOID); };
    auto ForceVoltageDefaultAndMIRng50mA    = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_V, 0_V, 2.5_V, 50_mA, 5_mA, -5_mA, UTL_VOID); };
    auto ForceVoltageDefaultAndIclampMax0A  = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_V, 0_V, 2.5_V, 0_A, -5_mA); };
    auto ForceVoltageDefaultAndIclampMax1A  = [](PinSetupStruct pinStruct) { int const& gangFactor(vi100GangNum == 0 ? 1 : vi100GangNum);
                                                                             VI.Force(pinStruct.pins, VI_FORCE_V, 0_V, 2.5_V, 500_mA * gangFactor, -5_mA); };
    auto ForceVoltageDefaultAndIclamps2_5mA = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_V, 0_V, 2.5_V, 2.5_mA); };
    auto ForceVoltageDefaultAndIclamps1A    = [](PinSetupStruct pinStruct) { int const& gangFactor(vi100GangNum == 0 ? 1 : vi100GangNum);
                                                                             VI.Force(pinStruct.pins, VI_FORCE_V, 0_V, 2.5_V, 500_mA * gangFactor); };
    auto ForceVoltageDefaultAndIclampMin0A  = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_V, 0_V, 2.5_V, 5_mA, -0_A); };
    auto ForceVoltageAndCurrentDefault = [](PinSetupStruct pinStruct) {
        VI.Force(pinStruct.pins, VI_FORCE_V, 0_V, 2.5_V, 5_mA, 5_mA, -5_mA, UTL_VOID);
        VI.SetMeasureVRange(pinStruct.pins, 2.5_V);
        VI.Force(pinStruct.pins, VI_FORCE_I, 0_A, 5_mA, 2.5_V);
    };

    auto GetForceVRange                     = [](PinSetupStruct pinStruct) { VI.GetForceVRange(pinStruct.pins); };

    const double mvrangeFordefaultFV(HwMVRangeInfo(VI100_DEF_FORCEV).GetRange()); // FV to 0V will cause the mvrange to 1.25V
    VI.SetClampsV(testPins, mvrangeFordefaultFV, -mvrangeFordefaultFV);           // in FI, voltmeter mode or gate off Hiz, the vclamps should be within mvrange, otherwise an error with be reported

    // TC.F.1.x ========================================================================================================================
    // TC.F.1.1, API: VI.ForceI, Port: A, PMVI Benchmarked: 53us-172us
    // from default + gate on state; change from FV to FI mode; using FI=0, IRange = 5mA
    VI.Gate  (testPins, VI_GATE_ON);
    VI.Wait  (testPins);
    StartTest("TC.F.1.1, ForceI -> change mode from FV to FI", NonDiffPins, useFakeTime, ForceI0AandIrng5mA, ForceVDefault);
    VI.Gate  (testPins, VI_GATE_OFF_LOZ);
    VI.Wait  (testPins);

    // TC.F.1.2, API: VI.ForceI, Port: A
    // ForceI No-Op: From default + FI=0 in Irng 5mA; set FI=0, Irange=0.005
    ForceVDefault(pinStructForNonTest);
    StartTest("TC.F.1.2, ForceI -> No-op", NonDiffPins, useFakeTime, ForceI0AandIrng5mA, ForceI0AandIrng5mA);

    // TC.F.1.3, API: VI.ForceI, Port: A
    // AMC only change: From default + FI=0 in Irng 5mA + AMC set to non-default value; set FI=0, Irange=0.005
    ForceVDefault(pinStructForNonTest);
    StartTest("TC.F.1.3, ForceI -> AMC only change", NonDiffPins, useFakeTime, ForceI0AandIrng5mA, ForceI0AandIrng5mA_AMCtoTrue, AMCtoFalse);

    // TC.F.1.4, API: VI.ForceI, Port: A
    // DAC only change: From default + FI=0 in Irng 5mA; set FI=0.005, Irange=0.005
    ForceVDefault(pinStructForNonTest);
    StartTest("TC.F.1.4, ForceI -> DAC only change", NonDiffPins, useFakeTime, ForceI5mAandIrng5mA, ForceI0AandIrng5mA);

    // TC.F.1.5, API: VI.ForceI, Port: A, PMVI Benchmarked: 52us-171us
    // DAC & Range change: From default + FI=0 in Irng 5mA; set FI=500nA, Irange=500nA
    ForceVDefault(pinStructForNonTest);
    StartTest("TC.F.1.5, ForceI -> DAC & Range change", NonDiffPins, useFakeTime, ForceI500nAandIrng500nA, ForceI0AandIrng5mA);

    if (vi100GangNum > 1) {
        // TC.F.1.6, API: VI.ForceI, Port: A
        // From default + gate on state; change from FV to FI=1A, Irange=500mA
        StartTest("TC.F_GP.1.6, ForceV -> DAC & Range change", NonDiffPins, useFakeTime, ForceI1AandIrng500mA, ForceVDefault);

        // TC.F.1.7, API: VI.ForceI, Port: A
        // DAC & Range change: From default + FI=0 in Irng 5mA; set FI=1A, Irange=500mA
        StartTest("TC.F_GP.1.7, ForceI -> DAC & Range change", NonDiffPins, useFakeTime, ForceI1AandIrng500mA, ForceI0AandIrng5mA);
    }

    // TC.F.2.x ========================================================================================================================
    // TC.F.2.1, API: VI.ForceV, Port: A
    // From default state + FI mode; change to FV mode
    ForceVDefault(pinStructForNonTest);
    StartTest("TC.F.2.1, ForceV -> change mode from FI to FV", NonDiffPins, useFakeTime, ForceV0VandVrng2_5V, ForceIDefault);

    // TC.F.2.2, API: VI.ForceV, Port: A
    // ForceV No-Op: From default; set FV=0, Vrange=2.5
    StartTest("TC.F.2.2, ForceV -> No-op", NonDiffPins, useFakeTime, ForceV0VandVrng2_5V, ForceVDefault);

    // TC.F.2.3, API: VI.ForceV, Port: A
    // AMC only change: From default + AMC set to non-default value; set FV=0, Vrange=2.5
    ForceVDefault(pinStructForNonTest);
    StartTest("TC.F.2.3, ForceV -> AMC only change", NonDiffPins, useFakeTime, ForceV0VandVrng2_5V, AMCtoTrue, AMCtoFalse);

    // TC.F.2.4, API: VI.ForceV, Port: A, PMVI Benchmarked: 38us-118us
    // DAC only change: From default + SetMeasureVrange=2.5; set FV=1.5, Vrange=2.5
    StartTest("TC.F.2.4, ForceV -> DAC only change", NonDiffPins, useFakeTime, ForceV1_5VandVrng2_5V, ForceV0AndVrng2_5V_MeasVrng2_5V);

    // TC.F.2.5, API: VI.ForceV, Port: A, PMVI Benchmarked: 42us-119us
    // DAC & Range change: From default + SetMeasureVrange=2.5; set FV=1.5, Vrange=5.0
    StartTest("TC.F.2.5, ForceV -> DAC & Range change", NonDiffPins, useFakeTime, ForceV1_5VandVrng5V, ForceV0AndVrng2_5V_MeasVrng2_5V);

    // TC.F.2.6, API: VI.ForceV, Port: A
    // DAC & MVRange change first: From default; set FV=1.5, Vrange=5.0
    StartTest("TC.F.2.6, ForceV -> DAC & MVRange change first", NonDiffPins, useFakeTime, ForceV1_5VandVrng5V, ForceVDefault);

    // TC.F.2.7, API: VI.ForceV, Port: A
    // DAC & MVRange change last: From FV=1.5, Vrange=5.0; set FV=0, Vrange=2.5
    StartTest("TC.F.2.7, ForceV -> DAC & MVRange change last", NonDiffPins, useFakeTime, ForceVDefault, ForceV1_5VandVrng5V);

    // TC.F.3.x ========================================================================================================================
    // TC.F.3.1, API: VI.Force, Port: A
    // Force FI No-Op #1: From default + gate on state + FI=0 in Irng 5mA; call VI.Force(pins, VI_FORCE_I, 0, 0.005, 2.5)
    ForceVoltageDefaultAndMVRng2_5V(pinStructForNonTest);
    StartTest("TC.F.3.1, Force FI -> No-Op #1", NonDiffPins, useFakeTime, ForceCurrentDefault, ForceCurrentDefault);

    // TC.F.3.2, API: VI.Force, Port: A
    // Force FI No-Op #2: From default + gate on state + FI=0 in Irng 5mA; call VI.Force(pins, VI_FORCE_I, 0, 0.005, 100.0, 2.5, -2.5, UTL_VOID)
    ForceVoltageDefaultAndMVRng2_5V(pinStructForNonTest);
    StartTest("TC.F.3.2, Force FI -> No-Op #2", NonDiffPins, useFakeTime, ForceCurrentDefaultAndMVRng100V, ForceCurrentDefaultAndMVRng100V);

    // TC.F.3.3, API: VI.Force, Port: A
    // Force FI only change MVrange: From default + gate on state + FI=0 in Irng 5mA; call VI.Force(pins, VI_FORCE_I, 0, 0.005, 2.5, 2.5, -2.5, UTL_VOID)
    ForceVoltageDefaultAndMVRng2_5V(pinStructForNonTest);
    StartTest("TC.F.3.3, Force FI -> MVrange only change", NonDiffPins, useFakeTime, ForceCurrentDefaultAndMVRng2_5V, ForceCurrentDefaultAndMVRng100V);

    // TC.F.3.4, API: VI.Force, Port: A
    // Force FI only change VclampMax (increase to be > 45): From default + gate on state + FI=0 in Irng 5mA; call VI.Force(pins, VI_FORCE_I, 0, 0.005, 46, -2.5)
    // VCL_REF will be changed and Automatic Rails with this VclampMax change will cause RAIL_REF to become EN100 RailVmax RAIL_REF.POS changed and RailVmin unchanged.
    ForceVoltageDefaultAndMVRng50V(pinStructForNonTest);
    StartTest("TC.F.3.4, Force FI -> VclampMax only change(increase)", NonDiffPins, useFakeTime, ForceCurrentDefaultAndVclampMax46V, ForceCurrentDefault);

    // TC.F.3.5, API: VI.Force, Port: A
    // Force FI only change VclampMax (decrease to be < 45): From default + gate on state + VI.Force(pins, VI_FORCE_I, 0, 0.005, 46, -2.5); call VI.Force(pins, VI_FORCE_I, 0, 0.005, 2.5, -2.5)
    // VCL_REF will be changed and Automatic Rails with this VclampMax change will cause RAIL_REF to become EN100 disabled, RailVmax RAIL_REF.POS changed and RailVmin unchanged.
    ForceVoltageDefaultAndMVRng50V(pinStructForNonTest);
    StartTest("TC.F.3.5, Force FI -> VclampMax only change(decrease)", NonDiffPins, useFakeTime, ForceCurrentDefault, ForceCurrentDefaultAndVclampMax46V);

    // TC.F.3.6, API: VI.Force, Port: A
    // Force FI only change both Vclamps: From default + gate on state + FI=0 in Irng 5mA; call VI.Force(pins, VI_FORCE_I, 0, 0.005, 1.5)
    // VCL_REF will be changed and Automatic Rails with this VclampMax and VclampMin change will cause RAIL_REF EN100 unchanged, RailVmax RAIL_REF.POS changed and RailVmin RAIL_REF.NEG changed.
    ForceVoltageDefaultAndMVRng2_5V(pinStructForNonTest);
    StartTest("TC.F.3.6, Force FI -> both Vclamps change", NonDiffPins, useFakeTime, ForceCurrentDefaultAndVclamps1_5V, ForceCurrentDefault);

    // TC.F.3.7, API: VI.Force, Port: A
    // Force FI only change VclampMin: From default + gate on state + VI.Force(pins, VI_FORCE_I, 0, 0.005, 1.5); call VI.Force(pins, VI_FORCE_I, 0, 0.005, 1.5, -2.5)
    // VCL_REF will be changed and Automatic Rails with this VclampMax and VclampMin change will cause RAIL_REF EN100 unchanged, RailVmax RAIL_REF.POS unchanged and RailVmin RAIL_REF.NEG changed.
    ForceVoltageDefaultAndMVRng2_5V(pinStructForNonTest);
    StartTest("TC.F.3.7, Force FI -> VclampMin only change", NonDiffPins, useFakeTime, ForceCurrentDefaultAndVclampMax1_5V, ForceCurrentDefaultAndVclamps1_5V);

    // TC.F.3.8, API: VI.Force, Port: A
    // Force FI downgrade Irng: From default + gate on + preSetup shown in cell note; do testSetup shown in cell note.
    // VCL_REF will be changed and Automatic Rails with this VclampMax and VclampMin change will cause RAIL_REF EN100 unchanged, RailVmax RAIL_REF.POS unchanged and RailVmin RAIL_REF.NEG changed.
    ForceVoltageDefaultAndMVRng2_5V(pinStructForNonTest);
    StartTest("TC.F.3.8, Force FI -> Downgrade Irng", NonDiffPins, useFakeTime, Force3_8, Force3_8_preSetup);

    // TC.F.4.x ========================================================================================================================
    // TC.F.4.1, API: VI.Force, Port: A
    // Force FV No-Op #1: From default + gate on state + SetMeasureVrange=1.25; call VI.Force(pins, VI_FORCE_V, 0, 2.5, 0.005)
    StartTest("TC.F.4.1, Force FV -> No-Op #1", NonDiffPins, useFakeTime, ForceVoltageDefault, ForceVoltageDefault);

    // TC.F.4.2, API: VI.Force, Port: A
    // Force FV No-Op #2: From default + gate on state + SetMeasureVrange=1.25; call VI.Force(pins, VI_FORCE_V, 0, 2.5, 0.005, 0.005, -0.005, UTL_VOID)
    StartTest("TC.F.4.2, Force FV -> No-Op #2", NonDiffPins, useFakeTime, ForceVoltageDefaultAndMIRng5mA, ForceVoltageDefaultAndMIRng5mA);

    // TC.F.4.3, API: VI.Force, Port: A
    // Force FV only change MIrange: From default + gate on state + SetMeasureVrange=1.25; call VI.Force(pins, VI_FORCE_V, 0, 2.5, 0.050, 0.005, -0.005, UTL_VOID)
    StartTest("TC.F.4.3, Force FV -> MIrange only change", NonDiffPins, useFakeTime, ForceVoltageDefaultAndMIRng50mA, ForceVoltageDefaultAndMIRng5mA);

    // TC.F.4.4, API: VI.Force, Port: A
    // Force FV only change IclampMax: From default + gate on state + SetMeasureVrange=1.25; call VI.Force(pins, VI_FORCE_V, 0, 2.5, 0, -0.005)
    StartTest("TC.F.4.4, Force FV -> IclampMax only change", NonDiffPins, useFakeTime, ForceVoltageDefaultAndIclampMax0A, ForceVoltageDefaultAndMIRng5mA);

    // TC.F.4.5, API: VI.Force, Port: A
    // Force FV only change both Iclamps: From default + gate on state + SetMeasureVrange=1.25; call VI.Force(pins, VI_FORCE_V, 0, 2.5, 0.0025)
    StartTest("TC.F.4.5, Force FV -> both Iclamps change", NonDiffPins, useFakeTime, ForceVoltageDefaultAndIclamps2_5mA, ForceVoltageDefault);

    // TC.F.4.6, API: VI.Force, Port: A
    // Force FV only change IclampMin: From default + gate on state + SetMeasureVrange=1.25; call VI.Force(pins, VI_FORCE_V, 0, 2.5, 0.005, 0)
    StartTest("TC.F.4.6, Force FV -> IclampMin only change", NonDiffPins, useFakeTime, ForceVoltageDefaultAndIclampMin0A, ForceVoltageDefault);

    // TC.F.4.7, API: VI.Force, Port: A
    // Force FI to FV & only change MIrange: From default + gate on state + FI=0 in Irng 5mA + SetMeasureVrange=1.25; call VI.Force(pins, VI_FORCE_V, 0, 2.5, 0.050, 0.005, -0.005, UTL_VOID)
    StartTest("TC.F.4.7, Force FI -> FV & MIrange only change", NonDiffPins, useFakeTime, ForceVoltageDefaultAndMIRng50mA, ForceVoltageAndCurrentDefault);

    // TC.F.4.8, API: VI.Force, Port: A
    // Force FI to FV & only change IclampMax: From default + gate on state + FI=0 in Irng 5mA + SetMeasureVrange=1.25; call VI.Force(pins, VI_FORCE_V, 0, 2.5, 0, -0.005)
    StartTest("TC.F.4.8, Force FI -> FV & IclampMax only change", NonDiffPins, useFakeTime, ForceVoltageDefaultAndIclampMax0A, ForceVoltageAndCurrentDefault);

    // TC.F.4.9, API: VI.Force, Port: A
    // Force FI to FV & only change both Iclamps: From default + gate on state + FI=0 in Irng 5mA + SetMeasureVrange=1.25; call VI.Force(pins, VI_FORCE_V, 0, 2.5, 0.0025)
    StartTest("TC.F.4.9, Force FI -> FV & both Iclamps change", NonDiffPins, useFakeTime, ForceVoltageDefaultAndIclamps2_5mA, ForceVoltageAndCurrentDefault);

    // TC.F.4.10, API: VI.Force, Port: A
    // Force FI to FV & only change IclampMin: From default + gate on state + FI=0 in Irng 5mA + SetMeasureVrange=1.25; call VI.Force(pins, VI_FORCE_V, 0, 2.5, 0.005, 0)
    StartTest("TC.F.4.10, Force FI -> FV & IclampMin only change", NonDiffPins, useFakeTime, ForceVoltageDefaultAndIclampMin0A, ForceVoltageAndCurrentDefault);

    if (vi100GangNum > 1) {
        // TC.F.4.11, API: VI.Force, Port: A
        // Force FV only change IclampMax to 1A: From default + gate on state + SetMeasureVrange=1.25; call VI.Force(pins, VI_FORCE_V, 0, 2.5, 1, -0.005)
        StartTest("TC.F_GP.4.11, Force FV -> IclampMax only change", NonDiffPins, useFakeTime, ForceVoltageDefaultAndIclampMax1A, ForceVoltageDefault);

        // TC.F.4.12, API: VI.Force, Port: A
        // Force FV only change both Iclamps: From default + gate on state + SetMeasureVrange=1.25; call VI.Force(pins, VI_FORCE_V, 0, 2.5, 1)
        StartTest("TC.F_GP.4.12, Force FV -> both Iclamps change", NonDiffPins, useFakeTime, ForceVoltageDefaultAndIclamps1A, ForceVoltageDefault);

        // TC.F.4.13, API: VI.Force, Port: A
        // Force FI to FV & only change IclampMax: From default + gate on state + FI=0 in Irng 5mA + SetMeasureVrange=1.25; call VI.Force(pins, VI_FORCE_V, 0, 2.5, 1, -0.005)
        StartTest("TC.F_GP.4.13, Force FI -> FV & IclampMax only change", NonDiffPins, useFakeTime, ForceVoltageDefaultAndIclampMax1A, ForceVoltageAndCurrentDefault);

        // TC.F.4.14, API: VI.Force, Port: A
        // Force FI to FV & only change both Iclamps: From default + gate on state + FI=0 in Irng 5mA + SetMeasureVrange=1.25; call VI.Force(pins, VI_FORCE_V, 0, 2.5, 1)
        StartTest("TC.F_GP.4.14, Force FI -> FV & both Iclamps change", NonDiffPins, useFakeTime, ForceVoltageDefaultAndIclamps1A, ForceVoltageAndCurrentDefault);

        // TC.F.4.15, API: VI.Force, Port: A
        // Force FV to FI & only change force value: From default + FV=0 in Vrng 2.5V + SetMeasureVrange=1.25; call VI.Force(pins, VI_FORCE_I, 1, 1, 2.5)
        StartTest("TC.F_GP.4.15, Force FI -> FV & IclampMin only change", NonDiffPins, useFakeTime, ForceCurrent600mAVclamps2_5V, ForceVoltageDefault);
    }

    // TC.F.5, API: VI.Force, Port: A
    StartTest("TC.F.5, GetForceVRange", NonDiffPins, useFakeTime, GetForceVRange);

    // restore to default state
    VI.SetMeasureVRange(testPins, VI100_DEF_CLAMPV_MAX);
    VI.Force(testPins, VI_FORCE_I, VI100_DEF_FORCEI, VI100_DEF_FORCE_IRANGE, VI100_DEF_CLAMPV_MAX, VI100_DEF_CLAMPV_MIN);
    VI.Force(testPins, VI_FORCE_V, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE, VI100_DEF_CLAMPI_MAX, VI100_DEF_CLAMPI_MIN);
    VI.SetMeasureVRange(testPins, VI100_DEF_MEASURE_VRANGE);
    VI.SetRailsV(testPins, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN);
    VI.EnableAutomaticRails(testPins);
    VI.Gate(testPins, VI_GATE_OFF_LOZ);
}

// -----------------------------------------------------------------------------------
TEST(MeasureMisc)
{
    PrintTestName();
    PrintTestHeaderInformation();

    if (doNotRunHUT) {
        std::cout << "Skipping HUT run" << std::endl;
        return;
    }

    bool useFakeTime(false);

    PinML testPins;
    PinML testRefPins;
    GetPinsFromStrategy(NonDiffPins, testPins, testRefPins);

    PinML testPins2;
    PinML testRefPins2;
    GetPinsFromStrategy(VDiffAboveStackPins, testPins2, testRefPins2);

    UnsignedM1D resultM1D(testPins.GetNumPins(), 0);
    UnsignedM1D resultDiffM1D(testPins2.GetNumPins(), 0);

    const double measIRangDef   (VI100_DEF_FORCE_IRANGE*(vi100GangNum == 0 ? vi100GangNum+1 : vi100GangNum));
    const double measIRangNonDef(50e-3                 *(vi100GangNum == 0 ? vi100GangNum+1 : vi100GangNum));
    const double measDelayNonDef(VI100_DEF_MEASURE_DELAY*2);
    const double measDelayMVDNonDef(VI100_DEF_MEASURE_DELAY_MVD*2);

    UnitTestSetupObjects setupObjects(vi100GangNum == 0 ? "SyncTable1_gang0" :
                                      vi100GangNum == 2 ? "SyncTable1_gang2" :
                                      vi100GangNum == 3 ? "SyncTable1_gang3" :
                                      vi100GangNum == 4 ? "SyncTable1_gang4" : "SyncTable1_gang0");
    const PinML  trigPinStart("sysTrigOutShared");
    StringS syncRefStart;

    switch (vi100GangNum) {
        case 0: syncRefStart  = "SyncRef_gang0"; break;
        case 2: syncRefStart  = "SyncRef_gang2"; break;
        case 3: syncRefStart  = "SyncRef_gang3"; break;
        case 4: syncRefStart  = "SyncRef_gang4"; break;
        default: syncRefStart = "SyncRef_gang0"; break;
    }

    VI.SetTimeout(50.0);
    VI.InitializeMeasure(testPins);

    auto ClearMeasurement                    = [](PinSetupStruct pinStruct){ VI.ClearMeasurements(pinStruct.pins); };
    auto StartMeasureDefault                 = [](PinSetupStruct pinStruct){
        VI.ClearMeasurements(pinStruct.pins);
        VI.StartMeasure(pinStruct.pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, VI100_DEF_MEASURE_VRANGE, VI100_DEF_MEASURE_SAMPLES, VI100_DEF_MEASURE_DELAY, VI100_DEF_SAMPLES_AVG_COUNT);
    };
    auto StartMeasureDiffDefault             = [](PinSetupStruct pinStruct){
        VI.ClearMeasurements(pinStruct.refPins);
        VI.StartMeasureDiff(pinStruct.refPins, pinStruct.pins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE, VI100_DEF_MEASURE_DIFF_VRANGE, VI100_DEF_MEASURE_SAMPLES, VI100_DEF_MEASURE_DELAY_MVD, VI100_DEF_SAMPLES_AVG_COUNT);
    };
    auto NotWaitStartMeasure                 = [](PinSetupStruct pinStruct){
        VI.ClearMeasurements(pinStruct.pins);
        VI.StartMeasure(pinStruct.pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, VI100_DEF_MEASURE_VRANGE, 500, 20.0e-3, 1);  // Make the capture take 10s to complete if not aborted.
    };
    auto WaitStartMeasure                    = [](PinSetupStruct pinStruct){
        VI.ClearMeasurements(pinStruct.pins);
        VI.StartMeasure(pinStruct.pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, VI100_DEF_MEASURE_VRANGE, 128, VIC_RTC_TICK*1024, 1024);
    };
    auto MeasureTriggerError                 = [&](PinSetupStruct pinStruct){
        VI.ConnectMeasureTrigger(pinStruct.pins, VI_TRIGGER_START, syncRefStart);
        SYS.ConnectSyncRef(trigPinStart, syncRefStart);
        VI.ClearMeasurements(pinStruct.pins);
        VI.StartMeasure(pinStruct.pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, VI100_DEF_MEASURE_VRANGE, 128, VIC_RTC_TICK*1024, 1024);
        // VicDigTrStatSim::BUSY
        SYS.GenerateTrigger(trigPinStart);
        SYS.GenerateTrigger(trigPinStart);
    };
    auto MeasureTriggerDisconnect            = [&](PinSetupStruct pinStruct){
        VI.DisconnectMeasureTrigger(pinStruct.pins, VI_TRIGGER_START);
        SYS.DisconnectSyncRef(trigPinStart);
    };
    auto GetMeasureIRange                    = [](PinSetupStruct pinStruct){ VI.GetMeasureIRange (pinStruct.pins); };
    auto GetMeasureSamples                   = [](PinSetupStruct pinStruct){ VI.GetMeasureSamples(pinStruct.pins); };
    auto InitializeMeasure                   = [](PinSetupStruct pinStruct){ VI.InitializeMeasure(pinStruct.pins); };
    auto ReadMeasureCount                    = [&](PinSetupStruct pinStruct){
        VI.ReadMeasureCount(pinStruct.pins, resultM1D, static_cast<UnsignedM1D>(UTL_VOID));
    };
    auto ReadMeasureCountDiff                    = [&](PinSetupStruct pinStruct){
        VI.ReadMeasureCount(pinStruct.pins, resultDiffM1D, static_cast<UnsignedM1D>(UTL_VOID));
    };
    auto MeasureDelayDefault                 = [](PinSetupStruct pinStruct){ VI.SetMeasureDelay  (pinStruct.pins, VI100_DEF_MEASURE_DELAY); };
    auto MeasureDelayUTLVOID                 = [](PinSetupStruct pinStruct){ VI.SetMeasureDelay  (pinStruct.pins, static_cast<FloatM>(UTL_VOID)); };
    auto MeasureDelayDefault_MinDelayUTLVOID = [](PinSetupStruct pinStruct){ VI.SetMeasureDelay  (pinStruct.pins, VI100_DEF_MEASURE_DELAY, static_cast<FloatM>(UTL_VOID), VI_MEASURE_V); };
    auto MeasureDelayUTLVOID_MinDelayUTLVOID = [](PinSetupStruct pinStruct){ VI.SetMeasureDelay  (pinStruct.pins, static_cast<FloatM>(UTL_VOID), static_cast<FloatM>(UTL_VOID), VI_MEASURE_V); };
    auto MeasureDelayNonDefault              = [&](PinSetupStruct pinStruct){ VI.SetMeasureDelay  (pinStruct.pins, measDelayNonDef); };
    auto MeasureDelayDiffDefault             = [](PinSetupStruct pinStruct){ VI.SetMeasureDelay  (pinStruct.pins, VI100_DEF_MEASURE_DELAY_MVD, static_cast<FloatM>(UTL_VOID), VI_MEASURE_I_VDIFF); };
    auto MeasureDelayDiffNonDefault          = [&](PinSetupStruct pinStruct){ VI.SetMeasureDelay  (pinStruct.pins, measDelayMVDNonDef, static_cast<FloatM>(UTL_VOID), VI_MEASURE_I_VDIFF); };
    auto MeasureFilterDefault                = [](PinSetupStruct pinStruct){ VI.SetMeasureFilter (pinStruct.pins, VI_FILTER_BYPASS, VI100_DEF_MEASURE_FILTER_FREQUENCY); };
    auto MeasureFilterUTLVOID                = [](PinSetupStruct pinStruct){ VI.SetMeasureFilter (pinStruct.pins, VI_FILTER_BYPASS, static_cast<FloatM>(UTL_VOID)); };
    auto MeasureIRangeDefault                = [&](PinSetupStruct pinStruct){ VI.SetMeasureIRange (pinStruct.pins, measIRangDef); };
    auto MeasureIRange50mA                   = [&](PinSetupStruct pinStruct){ VI.SetMeasureIRange (pinStruct.pins, measIRangNonDef); };
    auto MeasureMethodParallel               = [](PinSetupStruct pinStruct){ VI.SetMeasureMethod (MEASURE_PARALLEL); };
    auto MeasureSamplesDefault               = [](PinSetupStruct pinStruct){ VI.SetMeasureSamples(pinStruct.pins, VI100_DEF_MEASURE_SAMPLES); };
    auto MeasureSamplesMax                   = [](PinSetupStruct pinStruct){ VI.SetMeasureSamples(pinStruct.pins, VI100_MAX_MEASURE_SAMPLES); };
    auto MeasureVRangeDefault                = [](PinSetupStruct pinStruct){ VI.SetMeasureVRange (pinStruct.pins, VI100_DEF_MEASURE_VRANGE); };
    auto MeasureVRangeDiffDefault            = [](PinSetupStruct pinStruct){ VI.SetMeasureVRange (pinStruct.pins, pinStruct.refPins, VI100_DEF_MEASURE_DIFF_VRANGE); };
    auto MeasureVRangeMin                    = [](PinSetupStruct pinStruct){ VI.SetMeasureVRange (pinStruct.pins, VI100_MIN_MEASURE_VRANGE); };
    auto MeasureVRangeU3V                    = [](PinSetupStruct pinStruct){ VI.SetMeasureVRange (pinStruct.pins, pinStruct.refPins, 3.0); };
    auto SamplesAvgCountDefault              = [](PinSetupStruct pinStruct){ VI.SetSamplesAverageCount(pinStruct.pins, VI100_DEF_SAMPLES_AVG_COUNT); };
    auto SamplesAvgCountMax                  = [](PinSetupStruct pinStruct){ VI.SetSamplesAverageCount(pinStruct.pins, VI100_MAX_SAMPLES_AVG_COUNT); };

    // No-op: From default
    StartTest("TC.Meas.1.1, ClearMeasurement -> No-op", NonDiffPins, useFakeTime, ClearMeasurement, ClearMeasurement);

    // Abort active SE measure
    VI.SetTimeout(10e-6);  // Very quick timeout for presetup StartMeasure.
    StartTest("TC.Meas.1.2, ClearMeasurement -> Abort active SE measure", NonDiffPins, useFakeTime, ClearMeasurement, NotWaitStartMeasure);
    VI.SetTimeout(50.0);  // Back to timeout for this test..

    // After SE measure complete
    StartTest("TC.Meas.1.3, ClearMeasurement -> After SE measure complete", NonDiffPins, useFakeTime, ClearMeasurement, WaitStartMeasure);

    StartTest("TC.Meas.1.4, ClearMeasurement -> After measure trigger error", NonDiffPins, useFakeTime, ClearMeasurement, MeasureTriggerError, MeasureTriggerDisconnect);

    StartTest("TC.Meas.2, GetMeasureIRange", NonDiffPins, useFakeTime, GetMeasureIRange);

    StartTest("TC.Meas.3, GetMeasureSamples", NonDiffPins, useFakeTime, GetMeasureSamples);

    // No-op: From default
    StartTest("TC.Meas.4.1, InitializeMeasure -> No-op", NonDiffPins, useFakeTime, InitializeMeasure, InitializeMeasure);

    // Abort active SE measure
    VI.SetTimeout(10e-6);  // Very quick timeout for presetup StartMeasure.
    StartTest("TC.Meas.4.2, InitializeMeasure -> Abort active SE measure", NonDiffPins, useFakeTime, InitializeMeasure, NotWaitStartMeasure);
    VI.SetTimeout(50.0);  // Back to timeout for this test..

    // After SE measure complete
    StartTest("TC.Meas.4.3, InitializeMeasure -> After SE measure complete", NonDiffPins, useFakeTime, InitializeMeasure, WaitStartMeasure);

    StartTest("TC.Meas.4.4, InitializeMeasure -> After measure trigger error", NonDiffPins, useFakeTime, InitializeMeasure, MeasureTriggerError, MeasureTriggerDisconnect);

    // For pin in SE measure type
    StartTest("TC.Meas.5.1, ReadMeasureCount -> For pin in SE measure type", NonDiffPins, useFakeTime, ReadMeasureCount, StartMeasureDefault);

    // For pin in measure type VI_MEASURE_VDIFF with refChan=testChan-1
    StartTest("TC.Meas.5.2, ReadMeasureCount -> For AboveStackPins in measure type VI_MEASURE_VDIFF", VDiffAboveStackPins, useFakeTime, ReadMeasureCountDiff, StartMeasureDiffDefault);
    VI.InitializeMeasure(testPins);

    // No-Op #1: From default;
    StartTest("TC.Meas.6.1, SetMeasureDelay -> Default MeasureDelay No-Op", NonDiffPins, useFakeTime, MeasureDelayDefault, MeasureDelayDefault);

    // No-Op #2: From default;
    StartTest("TC.Meas.6.2, SetMeasureDelay -> UTL_VOID MeasureDelay No-Op", NonDiffPins, useFakeTime, MeasureDelayUTLVOID, MeasureDelayDefault);

    // No-Op #3: From default;
    StartTest("TC.Meas.6.3, SetMeasureDelay -> Default MeasureDelay with UTL_VOID MinDelay No-Op", NonDiffPins, useFakeTime, MeasureDelayDefault_MinDelayUTLVOID, MeasureDelayDefault);

    // No-Op #4: From default;
    StartTest("TC.Meas.6.4, SetMeasureDelay -> UTL_VOID MeasureDelay with UTL_VOID MinDelay No-Op", NonDiffPins, useFakeTime, MeasureDelayUTLVOID_MinDelayUTLVOID, MeasureDelayDefault);

    // Non-default SE value: From default;
    StartTest("TC.Meas.6.5, SetMeasureDelay -> Non-Default MeasureDelay", NonDiffPins, useFakeTime, MeasureDelayNonDefault, MeasureDelayDefault);

    // Non-default VDIFF value: From default;
    StartTest("TC.Meas.6.6, SetMeasureDelay MVD -> Non-Default MVD MeasureDelay", NonDiffPins, useFakeTime, MeasureDelayDiffNonDefault, MeasureDelayDiffDefault);

    StartTest("TC.Meas.7, SetMeasureFilter -> Frequency UTL_VOID", NonDiffPins, useFakeTime, MeasureFilterUTLVOID, MeasureFilterDefault);

    // No-Op: From default
    StartTest("TC.Meas.8.1, SetMeasureIRange -> Default MeasureIRange No-Op", NonDiffPins, useFakeTime, MeasureIRangeDefault, MeasureIRangeDefault);

    // Non-default: From default + gate on; set MIRange to 50mA*gangFactor
    VI.Gate(testPins, VI_GATE_ON);
    StartTest("TC.Meas.8.2, SetMeasureIRange -> 50mA MeasureIRange", NonDiffPins, useFakeTime, MeasureIRange50mA, MeasureIRangeDefault);
    VI.Gate(testPins, VI_GATE_OFF_LOZ);

    StartTest("TC.Meas.9, SetMeasureMethod with MEASURE_PARALLEL", NonDiffPins, useFakeTime, MeasureMethodParallel, MeasureMethodParallel);

    // No-Op: From default; set default number of samples
    StartTest("TC.Meas.10.1, SetMeasureSamples -> Default MeasureSamples No-Op", NonDiffPins, useFakeTime, MeasureSamplesDefault, MeasureSamplesDefault);

    // Non-default: From default; set max number of samples
    StartTest("TC.Meas.10.2, SetMeasureSamples -> Max MeasureSamples", NonDiffPins, useFakeTime, MeasureSamplesMax, MeasureSamplesDefault);

    // No-Op #1 SE: From default; set default MVRange
    StartTest("TC.Meas.11.1, SetMeasureVRange -> Default MeasureVRange No-Op", NonDiffPins, useFakeTime, MeasureVRangeDefault, MeasureVRangeDefault);

    // No-Op #2 MVD: From default; set default MVDRange
    StartTest("TC.Meas.11.2, SetMeasureVRange MVD -> Default MVD MeasureVRange No-Op", VDiffBelowStackPins, useFakeTime, MeasureVRangeDiffDefault, MeasureVRangeDiffDefault);

    // Non-default SE: From default; set min MVRange
    StartTest("TC.Meas.11.3, SetMeasureVRange -> Min MeasureVRange", NonDiffPins, useFakeTime, MeasureVRangeMin, MeasureVRangeDefault);

    // Non-default MVD: From default; set U3V MVDRange
    StartTest("TC.Meas.11.4, SetMeasureVRange MVD -> U3V MeasureVRange", VDiffBelowStackPins, useFakeTime, MeasureVRangeU3V, MeasureVRangeDiffDefault);

    // No-Op: From default; set default number of averages
    StartTest("TC.Meas.12.1, SetSamplesAverageCount -> Default SamplesAverageCount No-Op", NonDiffPins, useFakeTime, SamplesAvgCountDefault, SamplesAvgCountDefault);

    // Non-default: From default; set max number of averages
    StartTest("TC.Meas.12.2, SetSamplesAverageCount -> Max SamplesAverageCount", NonDiffPins, useFakeTime, SamplesAvgCountMax, SamplesAvgCountDefault);

    // Restore defaults
    VI.SetTimeout(VI100_DEF_TIMEOUT);
    VI.InitializeMeasure(testPins);
}

// -----------------------------------------------------------------------------------
TEST(MeasureAverage)
{
    PrintTestName();
    PrintTestHeaderInformation();

    if (doNotRunHUT) {
        std::cout << "Skipping HUT run" << std::endl;
        return;
    }

    int maxSamples = intVar("MeasureAverage_maxSamples", 128);

     // MeasureVAverage
    {
        unsigned testNum(1);
        unsigned subtestStartNum(0);
        bool doVMeasure(true);
        DoMeasureAverage(testNum, subtestStartNum, maxSamples, doVMeasure);
    }

    // MeasureIAverage
    {
        unsigned testNum(2);
        unsigned subtestStartNum(0);
        bool doVMeasure(false);
        DoMeasureAverage(testNum, subtestStartNum, maxSamples, doVMeasure);
    }
}

// -----------------------------------------------------------------------------------
TEST(MeasureSamples)
{
    PrintTestName();
    PrintTestHeaderInformation();

    if (doNotRunHUT) {
        std::cout << "Skipping HUT run" << std::endl;
        return;
    }

    int maxSamples = intVar("MeasureSamples_maxSamples", 128);

    // MeasureVSamples
    {
        unsigned testNum(1);
        unsigned subtestStartNum(0);
        bool doVMeasure(true);
        DoMeasureSamples(testNum, subtestStartNum, maxSamples, doVMeasure);
    }

    // MeasureISamples
    {
        unsigned testNum(2);
        unsigned subtestStartNum(0);
        bool doVMeasure(false);
        DoMeasureSamples(testNum, subtestStartNum, maxSamples, doVMeasure);
    }
}

// -----------------------------------------------------------------------------------
TEST(MeasureVdiffAverage)
{
    PrintTestName();
    PrintTestHeaderInformation();

    if (doNotRunHUT) {
        std::cout << "Skipping HUT run" << std::endl;
        return;
    }

    int maxSamples = intVar("MeasureVdiffAverage_maxSamples", 128);

    unsigned testNum(0);
    constexpr bool doVMeasureVdiffAverage(true);

    for (vi100PinStrategy mvdPinStrategy : {VDiffBelowPins, VDiffBelowStackPins, VDiffAbovePins, VDiffAboveStackPins})
    {
        unsigned subtestStartNum(0);
        DoMeasureVdiff(++testNum, subtestStartNum, doVMeasureVdiffAverage, maxSamples, mvdPinStrategy);
    }
}

// -------------------------------- testing---------------------------------------------------
TEST(MeasureVdiffSamples)
{
    PrintTestName();
    PrintTestHeaderInformation();

    if (doNotRunHUT) {
        std::cout << "Skipping HUT run" << std::endl;
        return;
    }

    int maxSamples = intVar("MeasureVdiffSamples_maxSamples", 128);

    unsigned testNum(0);
    constexpr bool doVMeasureVdiffAverage(false);

    for (vi100PinStrategy mvdPinStrategy : {VDiffBelowPins, VDiffBelowStackPins, VDiffAbovePins, VDiffAboveStackPins})
    {
        unsigned subtestStartNum(0);
        DoMeasureVdiff(++testNum, subtestStartNum, doVMeasureVdiffAverage, maxSamples, mvdPinStrategy);
    }
}

// -----------------------------------------------------------------------------------
TEST(StartMeasure)
{
    PrintTestName();
    PrintTestHeaderInformation();

    if (doNotRunHUT) {
        std::cout << "Skipping HUT run" << std::endl;
        return;
    }

    unsigned testNum(0);
    unsigned subtestStartNum(0);
    DoStartMeasure(++testNum, subtestStartNum, VI_MEASURE_AVERAGE, VI_MEASURE_V);
    //DoStartMeasure(++testNum, subtestStartNum, VI_MEASURE_AVERAGE, VI_MEASURE_I);
    DoStartMeasure(++testNum, subtestStartNum, VI_MEASURE_AVERAGE, VI_MEASURE_V_I);
    DoStartMeasureTrigger(++testNum, subtestStartNum, VI_MEASURE_AVERAGE, VI_MEASURE_V, VI_TRIGGER_START);
    DoStartMeasureTrigger(++testNum, subtestStartNum, VI_MEASURE_AVERAGE, VI_MEASURE_V, VI_TRIGGER_STEP);
}

// -----------------------------------------------------------------------------------
TEST(StartMeasureDiff)
{
    PrintTestName();
    PrintTestHeaderInformation();

    if (doNotRunHUT) {
        std::cout << "Skipping HUT run" << std::endl;
        return;
    }

    unsigned testNum(0);
    unsigned subtestStartNum(0);
    DoStartMeasureDiff(++testNum, subtestStartNum, VI_MEASURE_AVERAGE, VI_MEASURE_VDIFF,   VDiffBelowPins      );
    DoStartMeasureDiff(++testNum, subtestStartNum, VI_MEASURE_AVERAGE, VI_MEASURE_VDIFF,   VDiffBelowStackPins );
    DoStartMeasureDiff(++testNum, subtestStartNum, VI_MEASURE_AVERAGE, VI_MEASURE_VDIFF,   VDiffAbovePins      );
    DoStartMeasureDiff(++testNum, subtestStartNum, VI_MEASURE_AVERAGE, VI_MEASURE_I_VDIFF, VDiffAbovePins      );
    DoStartMeasureDiff(++testNum, subtestStartNum, VI_MEASURE_AVERAGE, VI_MEASURE_VDIFF,   VDiffAboveStackPins );
    DoStartMeasureDiff(++testNum, subtestStartNum, VI_MEASURE_AVERAGE, VI_MEASURE_I_VDIFF, VDiffAboveStackPins );
    DoStartMeasureDiffTrigger(++testNum, subtestStartNum, VI_MEASURE_AVERAGE, VI_MEASURE_VDIFF,   VDiffBelowPins, VI_TRIGGER_START);
    DoStartMeasureDiffTrigger(++testNum, subtestStartNum, VI_MEASURE_AVERAGE, VI_MEASURE_VDIFF,   VDiffBelowPins, VI_TRIGGER_STEP );
    DoStartMeasureDiffTrigger(++testNum, subtestStartNum, VI_MEASURE_AVERAGE, VI_MEASURE_I_VDIFF, VDiffBelowPins, VI_TRIGGER_START);
    DoStartMeasureDiffTrigger(++testNum, subtestStartNum, VI_MEASURE_AVERAGE, VI_MEASURE_I_VDIFF, VDiffBelowPins, VI_TRIGGER_STEP );
}

// -----------------------------------------------------------------------------------
TEST(ReadMeasureAverage)
{
    PrintTestName();
    PrintTestHeaderInformation();

    if (doNotRunHUT) {
        std::cout << "Skipping HUT run" << std::endl;
        return;
    }

    int maxSamples = intVar("ReadMeasureAverage_maxSamples", 128);

    unsigned testNum(0);
    unsigned subtestStartNum(0);
    DoReadMeasure   (++testNum, subtestStartNum, VI_MEASURE_AVERAGE, VI_MEASURE_V,       maxSamples                      );
    DoReadMeasure   (++testNum, subtestStartNum, VI_MEASURE_AVERAGE, VI_MEASURE_V_I,     maxSamples                      );
    DoReadMeasureMVD(++testNum, subtestStartNum, VI_MEASURE_AVERAGE, VI_MEASURE_VDIFF,   maxSamples, VDiffBelowPins      );
    DoReadMeasureMVD(++testNum, subtestStartNum, VI_MEASURE_AVERAGE, VI_MEASURE_I_VDIFF, maxSamples, VDiffBelowPins      );
    DoReadMeasureMVD(++testNum, subtestStartNum, VI_MEASURE_AVERAGE, VI_MEASURE_VDIFF,   maxSamples, VDiffBelowStackPins );
    DoReadMeasureMVD(++testNum, subtestStartNum, VI_MEASURE_AVERAGE, VI_MEASURE_I_VDIFF, maxSamples, VDiffBelowStackPins );
    DoReadMeasureMVD(++testNum, subtestStartNum, VI_MEASURE_AVERAGE, VI_MEASURE_VDIFF,   maxSamples, VDiffAbovePins      );
    DoReadMeasureMVD(++testNum, subtestStartNum, VI_MEASURE_AVERAGE, VI_MEASURE_I_VDIFF, maxSamples, VDiffAbovePins      );
    DoReadMeasureMVD(++testNum, subtestStartNum, VI_MEASURE_AVERAGE, VI_MEASURE_VDIFF,   maxSamples, VDiffAboveStackPins );
    DoReadMeasureMVD(++testNum, subtestStartNum, VI_MEASURE_AVERAGE, VI_MEASURE_I_VDIFF, maxSamples, VDiffAboveStackPins );
}

// -----------------------------------------------------------------------------------
TEST(ReadMeasureGanged)
{
    PrintTestName();
    PrintTestHeaderInformation();

    if (doNotRunHUT) {
        std::cout << "Skipping HUT run" << std::endl;
        return;
    }

    int maxSamples = intVar("ReadMeasureGanged_maxSamples", 128);

    unsigned testNum(0);
    unsigned subtestStartNum(0);
    DoReadMeasureGanged   (++testNum, subtestStartNum, VI_MEASURE_V,       maxSamples                      );
    DoReadMeasureGanged   (++testNum, subtestStartNum, VI_MEASURE_V_I,     maxSamples                      );
    DoReadMeasureGangedMVD(++testNum, subtestStartNum, VI_MEASURE_VDIFF,   maxSamples, VDiffBelowPins      );
    DoReadMeasureGangedMVD(++testNum, subtestStartNum, VI_MEASURE_I_VDIFF, maxSamples, VDiffBelowPins      );
    DoReadMeasureGangedMVD(++testNum, subtestStartNum, VI_MEASURE_VDIFF,   maxSamples, VDiffBelowStackPins );
    DoReadMeasureGangedMVD(++testNum, subtestStartNum, VI_MEASURE_I_VDIFF, maxSamples, VDiffBelowStackPins );
    DoReadMeasureGangedMVD(++testNum, subtestStartNum, VI_MEASURE_VDIFF,   maxSamples, VDiffAbovePins      );
    DoReadMeasureGangedMVD(++testNum, subtestStartNum, VI_MEASURE_I_VDIFF, maxSamples, VDiffAbovePins      );
    DoReadMeasureGangedMVD(++testNum, subtestStartNum, VI_MEASURE_VDIFF,   maxSamples, VDiffAboveStackPins );
    DoReadMeasureGangedMVD(++testNum, subtestStartNum, VI_MEASURE_I_VDIFF, maxSamples, VDiffAboveStackPins );
}

// -----------------------------------------------------------------------------------
TEST(ReadMeasureSamples)
{
    PrintTestName();
    PrintTestHeaderInformation();

    if (doNotRunHUT) {
        std::cout << "Skipping HUT run" << std::endl;
        return;
    }

    int maxSamples = intVar("ReadMeasureSamples_maxSamples", 128);

    unsigned testNum(0);
    unsigned subtestStartNum(0);
    DoReadMeasure   (++testNum, subtestStartNum, VI_MEASURE_SAMPLES, VI_MEASURE_V,       maxSamples                      );
    DoReadMeasure   (++testNum, subtestStartNum, VI_MEASURE_SAMPLES, VI_MEASURE_V_I,     maxSamples                      );
    DoReadMeasureMVD(++testNum, subtestStartNum, VI_MEASURE_SAMPLES, VI_MEASURE_VDIFF,   maxSamples, VDiffBelowPins      );
    DoReadMeasureMVD(++testNum, subtestStartNum, VI_MEASURE_SAMPLES, VI_MEASURE_I_VDIFF, maxSamples, VDiffBelowPins      );
    DoReadMeasureMVD(++testNum, subtestStartNum, VI_MEASURE_SAMPLES, VI_MEASURE_VDIFF,   maxSamples, VDiffBelowStackPins );
    DoReadMeasureMVD(++testNum, subtestStartNum, VI_MEASURE_SAMPLES, VI_MEASURE_I_VDIFF, maxSamples, VDiffBelowStackPins );
    DoReadMeasureMVD(++testNum, subtestStartNum, VI_MEASURE_SAMPLES, VI_MEASURE_VDIFF,   maxSamples, VDiffAbovePins      );
    DoReadMeasureMVD(++testNum, subtestStartNum, VI_MEASURE_SAMPLES, VI_MEASURE_I_VDIFF, maxSamples, VDiffAbovePins      );
    DoReadMeasureMVD(++testNum, subtestStartNum, VI_MEASURE_SAMPLES, VI_MEASURE_VDIFF,   maxSamples, VDiffAboveStackPins );
    DoReadMeasureMVD(++testNum, subtestStartNum, VI_MEASURE_SAMPLES, VI_MEASURE_I_VDIFF, maxSamples, VDiffAboveStackPins );
}

TEST(AmmeterAndLoadCompensation)
{
    PrintTestName();
    PrintTestHeaderInformation();

    if (doNotRunHUT) {
        std::cout << "Skipping HUT run" << std::endl;
        return;
    }

    PinML testPins;
    PinML testRefPins;
    GetPinsFromStrategy(NonDiffPins, testPins, testRefPins);
    bool useFakeTime(false);

    auto AmmeterCompensationDefault = [](PinSetupStruct pinStruct){ VI.SetAmmeterCompensation(pinStruct.pins, VI100_DEF_AMMETERCOMPENSATION_STATE); };
    auto AmmeterCompensationNonDefault = [](PinSetupStruct pinStruct){ VI.SetAmmeterCompensation(pinStruct.pins, true); };
    auto BandwidthDefault = [](PinSetupStruct pinStruct){ VI.SetBandwidth(pinStruct.pins, VI100_DEF_BANDWIDTH); };
    auto Bandwidth160KHz = [](PinSetupStruct pinStruct){ VI.SetBandwidth(pinStruct.pins, 160e3); };
    auto BandwidthVDefault = [](PinSetupStruct pinStruct){ VI.SetBandwidthV(pinStruct.pins, VI100_DEF_COMPENSATION_TYPE, VI100_DEF_COMPENSATION_VCLOAD); };
    auto BandwidthVMinRise = [](PinSetupStruct pinStruct){ VI.SetBandwidthV(pinStruct.pins, VI_COMP_MIN_RISE_TIME, VI100_DEF_COMPENSATION_VCLOAD); };
    auto BandwidthVMinSettle = [](PinSetupStruct pinStruct){ VI.SetBandwidthV(pinStruct.pins, VI_COMP_MIN_SETTLING_TIME, VI100_DEF_COMPENSATION_VCLOAD); };
    auto SetNonDefaultBandwidth = [](PinSetupStruct pinStruct){ VI.SetBandwidthV(pinStruct.pins, VI_COMP_MIN_SETTLING_TIME, VI100_MAX_COMPENSATION_VCLOAD); };
    auto SetDefaultBandwidth = [](PinSetupStruct pinStruct){ VI.SetDefaultBandwidth(pinStruct.pins); };

    // From default; Set non-default value
    StartTest("TC.ALC.1.1, SetAmmeterCompensation FALSE -> TRUE", NonDiffPins, useFakeTime, AmmeterCompensationNonDefault, AmmeterCompensationDefault);
    // From default; Set the default value (no change)
    VI.SetAmmeterCompensation(testPins, VI100_DEF_AMMETERCOMPENSATION_STATE);
    StartTest("TC.ALC.1.2, SetAmmeterCompensation FALSE -> FALSE (no-change)", NonDiffPins, useFakeTime, AmmeterCompensationDefault);
    // From default; Set non-default value of 160kHz
    StartTest("TC.ALC.2.1, SetBandwidth 5KHz -> 160KHz", NonDiffPins, useFakeTime, Bandwidth160KHz, BandwidthDefault);
    // From default; Set default value of 5kHz (no-change)
    VI.SetBandwidth(testPins, VI100_DEF_BANDWIDTH);
    StartTest("TC.ALC.2.2, SetBandwidth 5KHz -> 5KHz (no-change)", NonDiffPins, useFakeTime, BandwidthDefault, BandwidthDefault);
    // From default; Set VI_COMP_MIN_RISE_TIME
    StartTest("TC.ALC.3.1, SetBandwidthV VI_COMP_MIN_OVERSHOOT -> VI_COMP_MIN_RISE_TIME", NonDiffPins, useFakeTime, BandwidthVMinRise, BandwidthVDefault);
    // From default; Set VI_COMP_MIN_SETTLING_TIME
    StartTest("TC.ALC.3.2, SetBandwidthV VI_COMP_MIN_OVERSHOOT -> VI_COMP_MIN_SETTLING_TIME", NonDiffPins, useFakeTime, BandwidthVMinSettle, BandwidthVDefault);
    // From non-default bandwidth
    StartTest("TC.ALC.4.1, SetNonDefaultBandwidth -> SetDefaultBandwith", NonDiffPins, useFakeTime, SetDefaultBandwidth, SetNonDefaultBandwidth);
    // From default bandwidth (no change)
    VI.SetDefaultBandwidth(testPins);
    StartTest("TC.ALC.4.2, SetDefaultBandwidth -> SetDefaultBandwith (no-change)", NonDiffPins, useFakeTime, SetDefaultBandwidth, SetDefaultBandwidth);

    // Restore defaults
    VI.SetBandwidth(testPins, VI100_DEF_BANDWIDTH);
    VI.SetAmmeterCompensation(testPins, VI100_DEF_AMMETERCOMPENSATION_STATE);
}

TEST(Waveform)
{
    PrintTestName();
    PrintTestHeaderInformation();

    if (doNotRunHUT) {
        std::cout << "Skipping HUT run" << std::endl;
        return;
    }

    bool useFakeTime(false);
    PinML testPins;
    PinML testRefPins;
    GetPinsFromStrategy(NonDiffPins, testPins, testRefPins);

    const vector<StringS> fvRampWf10Names(GenerateUniquely12CharNamedWaveformName(10, "FvRampWf0000"));
    const vector<StringS> fvTriWf10Names(GenerateUniquely12CharNamedWaveformName(10, "FvTriWf00000"));
    const vector<StringS> fvRampWf100Names(GenerateUniquely12CharNamedWaveformName(100, "FvRampWf0000"));

    auto DeleteAllWaveforms                 = [](PinSetupStruct pinStruct){ VI.DeleteAllWaveforms(); };

    auto DefineRampWaveformWith10Samples    = [](PinSetupStruct pinStruct){ VI.DefineRampWaveform("FvRampWf0001", pinStruct.pins, 1, -1, 10); };
    auto DefineRampWaveformWith100Samples   = [](PinSetupStruct pinStruct){ VI.DefineRampWaveform("FvRampWf0001", pinStruct.pins, 1, -1, 100); };
    auto DefineRampWaveformWith1000Samples  = [](PinSetupStruct pinStruct){ VI.DefineRampWaveform("FvRampWf0001", pinStruct.pins, 1, -1, 1000); };
    auto DefineRampWaveformWith10000Samples = [](PinSetupStruct pinStruct){ VI.DefineRampWaveform("FvRampWf0001", pinStruct.pins, 1, -1, 10000); };
    auto Define10RampWaveformWith100Samples = [](PinSetupStruct pinStruct){ VI.DefineRampWaveform("FvRampWf0001", pinStruct.pins, 1, -1, 100);
                                                                            VI.DefineRampWaveform("FvRampWf0002", pinStruct.pins, 1, -1, 100);
                                                                            VI.DefineRampWaveform("FvRampWf0003", pinStruct.pins, 1, -1, 100);
                                                                            VI.DefineRampWaveform("FvRampWf0004", pinStruct.pins, 1, -1, 100);
                                                                            VI.DefineRampWaveform("FvRampWf0005", pinStruct.pins, 1, -1, 100);
                                                                            VI.DefineRampWaveform("FvRampWf0006", pinStruct.pins, 1, -1, 100);
                                                                            VI.DefineRampWaveform("FvRampWf0007", pinStruct.pins, 1, -1, 100);
                                                                            VI.DefineRampWaveform("FvRampWf0008", pinStruct.pins, 1, -1, 100);
                                                                            VI.DefineRampWaveform("FvRampWf0009", pinStruct.pins, 1, -1, 100);
                                                                            VI.DefineRampWaveform("FvRampWf0010", pinStruct.pins, 1, -1, 100);};
    auto PreDefineFvRampWaveformWith100Samples = [](PinSetupStruct pinStruct){ VI.DeleteAllWaveforms();
                                                                               VI.DefineRampWaveform("FvRampWf0001", pinStruct.pins, 1, -1,   100); };
    auto RedefineFvRampWaveformWith100Samples = [](PinSetupStruct pinStruct){ VI.DefineRampWaveform("FvRampWf0001", pinStruct.pins, 2, -2, 100); };
    auto PreDefineFiRampWaveformWith100Samples = [](PinSetupStruct pinStruct){ VI.DeleteAllWaveforms();
                                                                               VI.DefineRampWaveform("FiRampWf0001", pinStruct.pins, 100e-9, -100e-9, 100, VI_FORCE_I); };
    auto RedefineFiRampWaveformWith100Samples = [](PinSetupStruct pinStruct){ VI.DefineRampWaveform("FiRampWf0001", pinStruct.pins, 200e-9, -200e-9, 100, VI_FORCE_I); };

    auto DefineTriangleWaveformWith10Samples    = [](PinSetupStruct pinStruct){ VI.DefineTriangleWaveform("FvTriWf00001", pinStruct.pins, 1, -1, 10); };
    auto DefineTriangleWaveformWith100Samples   = [](PinSetupStruct pinStruct){ VI.DefineTriangleWaveform("FvTriWf00001", pinStruct.pins, 1, -1, 100); };
    auto DefineTriangleWaveformWith1000Samples  = [](PinSetupStruct pinStruct){ VI.DefineTriangleWaveform("FvTriWf00001", pinStruct.pins, 1, -1, 1000); };
    auto DefineTriangleWaveformWith10000Samples = [](PinSetupStruct pinStruct){ VI.DefineTriangleWaveform("FvTriWf00001", pinStruct.pins, 1, -1, 10000); };
    auto Define10TriangleWaveformWith100Samples = [](PinSetupStruct pinStruct){ VI.DefineTriangleWaveform("FvTriWf00001", pinStruct.pins, 1, -1, 100);
                                                                                VI.DefineTriangleWaveform("FvTriWf00002", pinStruct.pins, 1, -1, 100);
                                                                                VI.DefineTriangleWaveform("FvTriWf00003", pinStruct.pins, 1, -1, 100);
                                                                                VI.DefineTriangleWaveform("FvTriWf00004", pinStruct.pins, 1, -1, 100);
                                                                                VI.DefineTriangleWaveform("FvTriWf00005", pinStruct.pins, 1, -1, 100);
                                                                                VI.DefineTriangleWaveform("FvTriWf00006", pinStruct.pins, 1, -1, 100);
                                                                                VI.DefineTriangleWaveform("FvTriWf00007", pinStruct.pins, 1, -1, 100);
                                                                                VI.DefineTriangleWaveform("FvTriWf00008", pinStruct.pins, 1, -1, 100);
                                                                                VI.DefineTriangleWaveform("FvTriWf00009", pinStruct.pins, 1, -1, 100);
                                                                                VI.DefineTriangleWaveform("FvTriWf00010", pinStruct.pins, 1, -1, 100);};
    auto PreDefineFvTriangleWaveformWith100Samples = [](PinSetupStruct pinStruct){ VI.DeleteAllWaveforms();
                                                                                   VI.DefineTriangleWaveform("FvTriWf00001", pinStruct.pins, 1, -1,   100); };
    auto RedefineFvTriangleWaveformWith100Samples = [](PinSetupStruct pinStruct){ VI.DefineTriangleWaveform("FvTriWf00001", pinStruct.pins, 2, -2, 100); };
    auto PreDefineFiTriangleWaveformWith100Samples = [](PinSetupStruct pinStruct){ VI.DeleteAllWaveforms();
                                                                                   VI.DefineTriangleWaveform("FiTriWf00001", pinStruct.pins, 100e-7, -100e-9, 100, VI_FORCE_I); };
    auto RedefineFiTriangleWaveformWith100Samples = [](PinSetupStruct pinStruct){ VI.DefineTriangleWaveform("FiTriWf00001", pinStruct.pins, 200e-9, -200e-9, 100, VI_FORCE_I); };

    auto PreDefine10RampWaveformWith10Samples = [&](PinSetupStruct pinStruct){ VI.DeleteAllWaveforms();
                                                                               for (StringS waveformName : fvRampWf10Names) {
                                                                                   VI.DefineRampWaveform(waveformName, pinStruct.pins, 1, -1, 10);
                                                                               }};
    auto DeleteLastRampWaveform = [&](PinSetupStruct pinStruct){ VI.DeleteWaveform(fvRampWf10Names[fvRampWf10Names.size()-1]);};
    auto Delete5thRampWaveform  = [&](PinSetupStruct pinStruct){ VI.DeleteWaveform(fvRampWf10Names[4]);};
    auto Delete1stRampWaveform  = [&](PinSetupStruct pinStruct){ VI.DeleteWaveform(fvRampWf10Names[0]);};
    auto GetLastRampWaveformStartLevel = [&](PinSetupStruct pinStruct){ VI.GetRampWaveformStartLevel(fvRampWf10Names[fvRampWf10Names.size()-1]);};
    auto Get5thRampWaveformStartLevel  = [&](PinSetupStruct pinStruct){ VI.GetRampWaveformStartLevel(fvRampWf10Names[4]);};
    auto Get1stRampWaveformStartLevel  = [&](PinSetupStruct pinStruct){ VI.GetRampWaveformStartLevel(fvRampWf10Names[0]);};
    auto PreDefine10TriangleWaveformWith10Samples = [&](PinSetupStruct pinStruct){ VI.DeleteAllWaveforms();
                                                                                  for (StringS waveformName : fvTriWf10Names) {
                                                                                      VI.DefineTriangleWaveform(waveformName, pinStruct.pins, 1, -1, 10);
                                                                                  }};
    auto GetLastTriangleWaveformPeakLevel = [&](PinSetupStruct pinStruct){ VI.GetTriangleWaveformPeakLevel(fvTriWf10Names[fvTriWf10Names.size()-1]);};
    auto Get5thTriangleWaveformPeakLevel  = [&](PinSetupStruct pinStruct){ VI.GetTriangleWaveformPeakLevel(fvTriWf10Names[4]);};
    auto Get1stTriangleWaveformPeakLevel  = [&](PinSetupStruct pinStruct){ VI.GetTriangleWaveformPeakLevel(fvTriWf10Names[0]);};
    auto GetLastWaveformForceType = [&](PinSetupStruct pinStruct){ VI.GetWaveformForceType(fvRampWf10Names[fvRampWf10Names.size()-1]);};
    auto Get5thWaveformForceType  = [&](PinSetupStruct pinStruct){ VI.GetWaveformForceType(fvRampWf10Names[4]);};
    auto Get1stWaveformForceType  = [&](PinSetupStruct pinStruct){ VI.GetWaveformForceType(fvRampWf10Names[0]);};
    auto GetLastWaveformLoopCount = [&](PinSetupStruct pinStruct){ VI.GetWaveformLoopCount(fvRampWf10Names[fvRampWf10Names.size()-1]);};
    auto Get5thWaveformLoopCount  = [&](PinSetupStruct pinStruct){ VI.GetWaveformLoopCount(fvRampWf10Names[4]);};
    auto Get1stWaveformLoopCount  = [&](PinSetupStruct pinStruct){ VI.GetWaveformLoopCount(fvRampWf10Names[0]);};
    auto GetLastWaveformSamples = [&](PinSetupStruct pinStruct){ VI.GetWaveformSamples(fvRampWf10Names[fvRampWf10Names.size()-1]);};
    auto Get5thWaveformSamples  = [&](PinSetupStruct pinStruct){ VI.GetWaveformSamples(fvRampWf10Names[4]);};
    auto Get1stWaveformSamples  = [&](PinSetupStruct pinStruct){ VI.GetWaveformSamples(fvRampWf10Names[0]);};
    auto GetWaveformName = [&](PinSetupStruct pinStruct){ VI.GetWaveformNames(pinStruct.pins[0]);};
    auto PreDefine100RampWaveformWith10Samples = [&](PinSetupStruct pinStruct){ VI.DeleteAllWaveforms();
                                                                               for (StringS waveformName : fvRampWf100Names) {
                                                                                   VI.DefineRampWaveform(waveformName, pinStruct.pins, 1, -1, 10);
                                                                               }};

    auto GetWaveformRange = [](PinSetupStruct pinStruct){ VI.GetWaveformRange("FiRampWf0001", pinStruct.pins);};
    auto GetWaveformSampleRate = [](PinSetupStruct pinStruct){ VI.GetWaveformSampleRate("FiRampWf0001", pinStruct.pins);};

    auto PreDefineFiRampWaveformWith10SamplesAndLoad = [](PinSetupStruct pinStruct){ VI.DeleteAllWaveforms();
                                                                                     VI.DefineRampWaveform("FiRampWf0001", pinStruct.pins, 100e-9, -100e-9, 10, VI_FORCE_I);
                                                                                     VI.LoadWaveform("FiRampWf0001"); };
    auto PreDefineFiRampWaveformWith10SamplesAndSetWaveformRangeAndLoad = [](PinSetupStruct pinStruct){ VI.DeleteAllWaveforms();
                                                                                                        VI.ForceI(pinStruct.pins, 0);
                                                                                                        VI.DefineRampWaveform("FiRampWf0001", pinStruct.pins, 100e-9, -100e-9, 10, VI_FORCE_I);
                                                                                                        VI.SetWaveformRange("FiRampWf0001", 5e-6);
                                                                                                        VI.LoadWaveform("FiRampWf0001"); };
    auto PreDefineFiRampWaveformWith10SamplesAndLoadSelectPrepare = [](PinSetupStruct pinStruct){ VI.DeleteAllWaveforms();
                                                                                                  VI.ForceI(pinStruct.pins, 0);
                                                                                                  VI.DefineRampWaveform("FiRampWf0001", pinStruct.pins, 100e-9, -100e-9, 10, VI_FORCE_I);
                                                                                                  VI.LoadWaveform("FiRampWf0001");
                                                                                                  VI.SelectWaveform("FiRampWf0001", pinStruct.pins);
                                                                                                  VI.PrepareWaveform(); };
    auto PreDefineFiRampWaveformWith10SamplesAndSetWaveformSampleRateAndLoad = [](PinSetupStruct pinStruct){ VI.DeleteAllWaveforms();
                                                                                                             VI.ForceI(pinStruct.pins, 0);
                                                                                                             VI.DefineRampWaveform("FiRampWf0001", pinStruct.pins, 100e-9, -100e-9, 10, VI_FORCE_I);
                                                                                                             VI.SetWaveformSampleRate("FiRampWf0001", 5.9604);
                                                                                                             VI.LoadWaveform("FiRampWf0001"); };
    auto SetLastWaveformLoopCount = [&](PinSetupStruct pinStruct){ VI.SetWaveformLoopCount(fvRampWf10Names[fvRampWf10Names.size()-1], 2);};
    auto Set5thWaveformLoopCount  = [&](PinSetupStruct pinStruct){ VI.SetWaveformLoopCount(fvRampWf10Names[4], 2);};
    auto Set1stWaveformLoopCount  = [&](PinSetupStruct pinStruct){ VI.SetWaveformLoopCount(fvRampWf10Names[0], 2);};
    auto PreDefineFvRampWaveformWith10Samples  = [](PinSetupStruct pinStruct){ VI.DeleteAllWaveforms();
                                                                               VI.DefineRampWaveform("FvRampWf0001", pinStruct.pins, 1, -1, 10); };
    auto SetWaveformLoopCountToDefault = [](PinSetupStruct pinStruct){ VI.SetWaveformLoopCount("FvRampWf0001", 0);};

    auto SetLastWaveformRange = [&](PinSetupStruct pinStruct){ VI.SetWaveformRange(fvRampWf10Names[fvRampWf10Names.size()-1], 5);};
    auto Set5thWaveformRange  = [&](PinSetupStruct pinStruct){ VI.SetWaveformRange(fvRampWf10Names[4], 5);};
    auto Set1stWaveformRange  = [&](PinSetupStruct pinStruct){ VI.SetWaveformRange(fvRampWf10Names[0], 5);};
    auto SetLastWaveformSampleRate = [&](PinSetupStruct pinStruct){ VI.SetWaveformSampleRate(fvRampWf10Names[fvRampWf10Names.size()-1], 2500);};
    auto Set5thWaveformSampleRate  = [&](PinSetupStruct pinStruct){ VI.SetWaveformSampleRate(fvRampWf10Names[4], 2500);};
    auto Set1stWaveformSampleRate  = [&](PinSetupStruct pinStruct){ VI.SetWaveformSampleRate(fvRampWf10Names[0], 2500);};
    auto SetWaveformSampleRateToDefault = [](PinSetupStruct pinStruct){ VI.SetWaveformSampleRate("FvRampWf0001", 0);};

    auto PreDefineFvRampWaveformWith100SamplesAndLoad  = [](PinSetupStruct pinStruct){ VI.DeleteAllWaveforms();
                                                                                       VI.DefineRampWaveform("FvRampWf0001", pinStruct.pins, 1, -1, 100);
                                                                                       VI.LoadWaveform("FvRampWf0001"); };
    auto LoadWaveform  = [](PinSetupStruct pinStruct){ VI.LoadWaveform("FvRampWf0001"); };

    auto SelectLastWaveform = [&](PinSetupStruct pinStruct){ VI.SelectWaveform(fvRampWf10Names[fvRampWf10Names.size()-1], pinStruct.pins);};
    auto Select5thWaveform  = [&](PinSetupStruct pinStruct){ VI.SelectWaveform(fvRampWf10Names[4], pinStruct.pins);};
    auto Select1stWaveform  = [&](PinSetupStruct pinStruct){ VI.SelectWaveform(fvRampWf10Names[0], pinStruct.pins);};
    auto PreDefineFvRampWaveformWith100SamplesAndSelect  = [](PinSetupStruct pinStruct){ VI.DeleteAllWaveforms();
                                                                                         VI.DefineRampWaveform("FvRampWf0001", pinStruct.pins, 1, -1, 100);
                                                                                         VI.SelectWaveform("FvRampWf0001", pinStruct.pins);};
    auto SelectWaveform  = [](PinSetupStruct pinStruct){ VI.SelectWaveform("FvRampWf0001", pinStruct.pins);};
    auto PrepareWaveform  = [](PinSetupStruct pinStruct){ VI.PrepareWaveform();};
    auto StopWaveform = [](PinSetupStruct pinStruct){ VI.StopWaveform(pinStruct.pins);};

    // [1] From default state, define a ramp waveform with 10 samples
    StartTest("TC.W.1.1, Default state -> DefineRampWaveform with    10 samples", NonDiffPins, useFakeTime, DefineRampWaveformWith10Samples, DeleteAllWaveforms);
    // [2] From default state, define a ramp waveform with 100 samples
    StartTest("TC.W.1.2, Default state -> DefineRampWaveform with   100 samples", NonDiffPins, useFakeTime, DefineRampWaveformWith100Samples, DeleteAllWaveforms);
    // [3] From default state, define a ramp waveform with 1000 samples
    StartTest("TC.W.1.3, Default state -> DefineRampWaveform with  1000 samples", NonDiffPins, useFakeTime, DefineRampWaveformWith1000Samples, DeleteAllWaveforms);
    // [4] From default state, define a ramp waveform with 10000 samples
    StartTest("TC.W.1.4, Default state -> DefineRampWaveform with 10000 samples", NonDiffPins, useFakeTime, DefineRampWaveformWith10000Samples, DeleteAllWaveforms);
    // [5] From default state, define 10 uniquely named ramp waveform with 100 samples
    StartTest("TC.W.1.5, Default state -> DefineRampWaveform 10 times with 100 samples", NonDiffPins, useFakeTime, Define10RampWaveformWith100Samples, DeleteAllWaveforms);
    // [6] From default state + 1 Fv ramp waveform of 100 samples defined, redefine the Fv ramp waveform of 100 samples.
    StartTest("TC.W.1.6, Default state + 1 Fv ramp waveform of 100 samples -> DefineRampWaveform a new Fv waveform 2 times with 100 samples", NonDiffPins, useFakeTime, RedefineFvRampWaveformWith100Samples, PreDefineFvRampWaveformWith100Samples);
    // [7] From default state + 1 Fi ramp waveform of 100 samples defined, redefine the Fi ramp waveform of 100 samples.
    StartTest("TC.W.1.7, Default state + 1 Fi ramp waveform of 100 samples -> DefineRampWaveform a new Fi waveform 2 times with 100 samples", NonDiffPins, useFakeTime, RedefineFiRampWaveformWith100Samples, PreDefineFiRampWaveformWith100Samples);

    // [1] From default state, define a triangle waveform with 10 samples
    StartTest("TC.W.2.1, Default state -> DefineTriangleWaveform with    10 samples", NonDiffPins, useFakeTime, DefineTriangleWaveformWith10Samples, DeleteAllWaveforms);
    // [2] From default state, define a triangle waveform with 100 samples
    StartTest("TC.W.2.2, Default state -> DefineTriangleWaveform with   100 samples", NonDiffPins, useFakeTime, DefineTriangleWaveformWith100Samples, DeleteAllWaveforms);
    // [3] From default state, define a triangle waveform with 1000 samples
    StartTest("TC.W.2.3, Default state -> DefineTriangleWaveform with  1000 samples", NonDiffPins, useFakeTime, DefineTriangleWaveformWith1000Samples, DeleteAllWaveforms);
    // [4] From default state, define a triangle waveform with 10000 samples
    StartTest("TC.W.2.4, Default state -> DefineTriangleWaveform with 10000 samples", NonDiffPins, useFakeTime, DefineTriangleWaveformWith10000Samples, DeleteAllWaveforms);
    // [5] From default state, define 10 uniquely named triangle waveform with 100 samples
    StartTest("TC.W.2.5, Default state -> DefineTriangleWaveform 10 times with 100 samples", NonDiffPins, useFakeTime, Define10TriangleWaveformWith100Samples, DeleteAllWaveforms);
    // [6] From default state + 1 Fv triangle waveform of 100 samples defined, redefine the Fv triangle waveform of 100 samples.
    StartTest("TC.W.2.6, Default state + 1 Fv triangle waveform of 100 samples -> DefineTriangleWaveform a new Fv waveform 2 times with 100 samples", NonDiffPins, useFakeTime, RedefineFvTriangleWaveformWith100Samples, PreDefineFvTriangleWaveformWith100Samples);
    // [7] From default state + 1 Fi triangle waveform of 100 samples defined, redefine the Fi triangle waveform of 100 samples.
    StartTest("TC.W.2.7, Default state + 1 Fi triangle waveform of 100 samples -> DefineTriangleWaveform a new Fi waveform 2 times with 100 samples", NonDiffPins, useFakeTime, RedefineFiTriangleWaveformWith100Samples, PreDefineFiTriangleWaveformWith100Samples);

    // [1] From default state + define 10 uniquely named ramp waveforms of 10 samples; delete the last ramp waveform.
    StartTest("TC.W.3.1, Default state + 10 uniquely named ramp waveforms of 10 samples -> DeleteWaveform with the last one", NonDiffPins, useFakeTime, DeleteLastRampWaveform, PreDefine10RampWaveformWith10Samples);
    // [2] From default state + define 10 uniquely named ramp waveforms of 10 samples; delete the 5th ramp waveform.
    StartTest("TC.W.3.2, Default state + 10 uniquely named ramp waveforms of 10 samples -> DeleteWaveform with the 5th one", NonDiffPins, useFakeTime, Delete5thRampWaveform, PreDefine10RampWaveformWith10Samples);
    // [3] From default state + define 10 uniquely named ramp waveforms of 10 samples; delete the first ramp waveform.
    StartTest("TC.W.3.3, Default state + 10 uniquely named ramp waveforms of 10 samples -> DeleteWaveform with the 1st one", NonDiffPins, useFakeTime, Delete1stRampWaveform, PreDefine10RampWaveformWith10Samples);

    // [1] From default state + define 10 uniquely named ramp waveforms of 10 samples; call VI.DeleteAllWaveforms.
    StartTest("TC.W.4, Default state + 10 uniquely named ramp waveforms of 10 samples -> DeleteAllWaveforms", NonDiffPins, useFakeTime, DeleteAllWaveforms, PreDefine10RampWaveformWith10Samples);

    // [1] From default state + define 10 uniquely named ramp waveforms of 10 samples; get the start level of the last ramp waveform.
    StartTest("TC.W.5.1, Default state + 10 uniquely named ramp waveforms of 10 samples -> GetRampWaveformStartLevel with the last one", NonDiffPins, useFakeTime, GetLastRampWaveformStartLevel, PreDefine10RampWaveformWith10Samples);
    // [2] From default state + define 10 uniquely named ramp waveforms of 10 samples; get the start level of the 5th ramp waveform.
    StartTest("TC.W.5.2, Default state + 10 uniquely named ramp waveforms of 10 samples -> GetRampWaveformStartLevel with the 5th one", NonDiffPins, useFakeTime, Get5thRampWaveformStartLevel, PreDefine10RampWaveformWith10Samples);
    // [3] From default state + define 10 uniquely named ramp waveforms of 10 samples; get the start level of the first ramp waveform.
    StartTest("TC.W.5.3, Default state + 10 uniquely named ramp waveforms of 10 samples -> GetRampWaveformStartLevel with the 1st one", NonDiffPins, useFakeTime, Get1stRampWaveformStartLevel, PreDefine10RampWaveformWith10Samples);

    // [1] From default state + define 10 uniquely named triangle waveforms of 10 samples; get the peak level of the last triangle waveform.
    StartTest("TC.W.6.1, Default state + 10 uniquely named triangle waveforms of 10 samples -> VI.GetTriangleWaveformPeakLevel with the last one", NonDiffPins, useFakeTime, GetLastTriangleWaveformPeakLevel, PreDefine10TriangleWaveformWith10Samples);
    // [2] From default state + define 10 uniquely named triangle waveforms of 10 samples; get the peak level of the 5th triangle waveform.
    StartTest("TC.W.6.2, Default state + 10 uniquely named triangle waveforms of 10 samples -> VI.GetTriangleWaveformPeakLevel with the 5th one", NonDiffPins, useFakeTime, Get5thTriangleWaveformPeakLevel, PreDefine10TriangleWaveformWith10Samples);
    // [3] From default state + define 10 uniquely named triangle waveforms of 10 samples; get the peak level of the 1st triangle waveform.
    StartTest("TC.W.6.3, Default state + 10 uniquely named triangle waveforms of 10 samples -> VI.GetTriangleWaveformPeakLevel with the 1st one", NonDiffPins, useFakeTime, Get1stTriangleWaveformPeakLevel, PreDefine10TriangleWaveformWith10Samples);

    // [1] From default state + define 10 uniquely named ramp waveforms of 10 samples; get the force type of the last ramp waveform.
    StartTest("TC.W.7.1, Default state + 10 uniquely named ramp waveforms of 10 samples -> VI.GetWaveformForceType with the last one", NonDiffPins, useFakeTime, GetLastWaveformForceType, PreDefine10RampWaveformWith10Samples);
    // [2] From default state + define 10 uniquely named ramp waveforms of 10 samples; get the force type of the 5th ramp waveform.
    StartTest("TC.W.7.2, Default state + 10 uniquely named ramp waveforms of 10 samples -> VI.GetWaveformForceType with the 5th one", NonDiffPins, useFakeTime, Get5thWaveformForceType, PreDefine10RampWaveformWith10Samples);
    // [3] From default state + define 10 uniquely named ramp waveforms of 10 samples; get the force type of the 1st ramp waveform.
    StartTest("TC.W.7.3, Default state + 10 uniquely named ramp waveforms of 10 samples -> VI.GetWaveformForceType with the 1st one", NonDiffPins, useFakeTime, Get1stWaveformForceType, PreDefine10RampWaveformWith10Samples);

    // [1] From default state + define 10 uniquely named ramp waveforms of 10 samples; get the loop count of the last ramp waveform.
    StartTest("TC.W.8.1, Default state + 10 uniquely named ramp waveforms of 10 samples -> VI.GetWaveformLoopCount with the last one", NonDiffPins, useFakeTime, GetLastWaveformLoopCount, PreDefine10RampWaveformWith10Samples);
    // [2] From default state + define 10 uniquely named ramp waveforms of 10 samples; get the loop count of the 5th ramp waveform.
    StartTest("TC.W.8.2, Default state + 10 uniquely named ramp waveforms of 10 samples -> VI.GetWaveformLoopCount with the 5th one", NonDiffPins, useFakeTime, Get5thWaveformLoopCount, PreDefine10RampWaveformWith10Samples);
    // [3] From default state + define 10 uniquely named ramp waveforms of 10 samples; get the loop count of the 1st ramp waveform.
    StartTest("TC.W.8.3, Default state + 10 uniquely named ramp waveforms of 10 samples -> VI.GetWaveformLoopCount with the 1st one", NonDiffPins, useFakeTime, Get1stWaveformLoopCount, PreDefine10RampWaveformWith10Samples);

    // [1] From default state + define 10 uniquely named ramp waveforms of 10 samples; get the samples count of the last ramp waveform.
    StartTest("TC.W.9.1, Default state + 10 uniquely named ramp waveforms of 10 samples -> VI.GetWaveformSamples with the last one", NonDiffPins, useFakeTime, GetLastWaveformSamples, PreDefine10RampWaveformWith10Samples);
    // [2] From default state + define 10 uniquely named ramp waveforms of 10 samples; get the samples count of the 5th ramp waveform.
    StartTest("TC.W.9.2, Default state + 10 uniquely named ramp waveforms of 10 samples -> VI.GetWaveformSamples with the 5th one", NonDiffPins, useFakeTime, Get5thWaveformSamples, PreDefine10RampWaveformWith10Samples);
    // [3] From default state + define 10 uniquely named ramp waveforms of 10 samples; get the samples count of the 1st ramp waveform.
    StartTest("TC.W.9.3, Default state + 10 uniquely named ramp waveforms of 10 samples -> VI.GetWaveformSamples with the 1st one", NonDiffPins, useFakeTime, Get1stWaveformSamples, PreDefine10RampWaveformWith10Samples);

    // [1] From default state + define 10 uniquely named ramp waveforms of 10 samples; get waveform name
    StartTest("TC.W.10.1, Default state + 10 uniquely named ramp waveforms of 10 samples -> VI.GetWaveformName with the last one", NonDiffPins, useFakeTime, GetWaveformName, PreDefine10RampWaveformWith10Samples);
    // [1] From default state + define 100 uniquely named ramp waveforms of 10 samples.; get waveform name
    StartTest("TC.W.10.2, Default state + 10 uniquely named ramp waveforms of 10 samples -> VI.GetWaveformName with the last one", NonDiffPins, useFakeTime, GetWaveformName, PreDefine100RampWaveformWith10Samples);

    // [1] From default state + define 1 FI ramp waveform of 10 samples + load it; get waveform range
    StartTest("TC.W.11.1, Default state + define 1 FI ramp waveform of 10 samples + VI.LoadWaveform -> VI.GetWaveformRange", NonDiffPins, useFakeTime, GetWaveformRange, PreDefineFiRampWaveformWith10SamplesAndLoad);
    // [2] From default state + define 1 FI ramp waveform of 10 samples + set the waveform range + load it; get waveform range
    StartTest("TC.W.11.2, Default state + define 1 FI ramp waveform of 10 samples + VI.SetWaveformRange + VI.LoadWaveform -> VI.GetWaveformRange", NonDiffPins, useFakeTime, GetWaveformRange, PreDefineFiRampWaveformWith10SamplesAndSetWaveformRangeAndLoad);
    // [3] From default state + define 1 FI ramp waveform of 10 samples + load it + select it + prepare it; get waveform range
    StartTest("TC.W.11.3, Default state + define 1 FI ramp waveform of 10 samples + VI.LoadWaveform + VI.SelectWaveform + VI.PrepareWaveform-> VI.GetWaveformRange", NonDiffPins, useFakeTime, GetWaveformRange, PreDefineFiRampWaveformWith10SamplesAndLoadSelectPrepare);

    // [1] From default state + define 1 FI ramp waveform of 10 samples + load it; get waveform sample rate
    StartTest("TC.W.12.1, Default state + define 1 FI ramp waveform of 10 samples + VI.LoadWaveform -> VI.GetWaveformSampleRate", NonDiffPins, useFakeTime, GetWaveformSampleRate, PreDefineFiRampWaveformWith10SamplesAndLoad);
    // [2] From default state + define 1 FI ramp waveform of 10 samples + set the waveform sample rate to min valid non-zero value + load it; get waveform sample rate
    StartTest("TC.W.12.2, Default state + define 1 FI ramp waveform of 10 samples + VI.SetWaveformSampleRate to min valid non-zero value + VI.LoadWaveform -> VI.GetWaveformSampleRate", NonDiffPins, useFakeTime, GetWaveformSampleRate, PreDefineFiRampWaveformWith10SamplesAndSetWaveformSampleRateAndLoad);
    // [3] From default state + define 1 FI ramp waveform of 10 samples + load it + select it + prepare it; get waveform sample rate
    StartTest("TC.W.12.3, Default state + define 1 FI ramp waveform of 10 samples + VI.LoadWaveform + VI.SelectWaveform + VI.PrepareWaveform-> VI.GetWaveformSampleRate", NonDiffPins, useFakeTime, GetWaveformSampleRate, PreDefineFiRampWaveformWith10SamplesAndLoadSelectPrepare);

    // [1] From default state + define 10 uniquely named ramp waveforms of 10 samples; set the loop count of the last ramp waveform to a non-default value.
    StartTest("TC.W.13.1, Default state + 10 uniquely named ramp waveforms of 10 samples -> VI.SetWaveformLoopCount with the last ramp waveform", NonDiffPins, useFakeTime, SetLastWaveformLoopCount, PreDefine10RampWaveformWith10Samples);
    // [2] From default state + define 10 uniquely named ramp waveforms of 10 samples; set the loop count of the 5th ramp waveform to a non-default value.
    StartTest("TC.W.13.2, Default state + 10 uniquely named ramp waveforms of 10 samples -> VI.SetWaveformLoopCount with the 5th ramp waveform", NonDiffPins, useFakeTime, Set5thWaveformLoopCount, PreDefine10RampWaveformWith10Samples);
    // [3] From default state + define 10 uniquely named ramp waveforms of 10 samples; set the loop count of the 1st ramp waveform to a non-default value.
    StartTest("TC.W.13.3, Default state + 10 uniquely named ramp waveforms of 10 samples -> VI.SetWaveformLoopCount with the 1st ramp waveform", NonDiffPins, useFakeTime, Set1stWaveformLoopCount, PreDefine10RampWaveformWith10Samples);
    // [4] From default state + define 1 FV ramp waveforms of 10 samples; set the loop count to the default value (0).
    StartTest("TC.W.13.4, Default state + define 1 FV ramp waveforms of 10 samples -> VI.SetWaveformLoopCount with the default value (0)", NonDiffPins, useFakeTime, SetWaveformLoopCountToDefault, PreDefineFvRampWaveformWith10Samples);

    // [1] From default state + define 10 uniquely named ramp waveforms of 10 samples; set the waveform range of the last ramp waveform.
    StartTest("TC.W.14.1, Default state + 10 uniquely named ramp waveforms of 10 samples -> VI.SetWaveformRange with the last ramp waveform", NonDiffPins, useFakeTime, SetLastWaveformRange, PreDefine10RampWaveformWith10Samples);
    // [2] From default state + define 10 uniquely named ramp waveforms of 10 samples; set the waveform range of the 5th ramp waveform.
    StartTest("TC.W.14.2, Default state + 10 uniquely named ramp waveforms of 10 samples -> VI.SetWaveformRange with the 5th ramp waveform", NonDiffPins, useFakeTime, Set5thWaveformRange, PreDefine10RampWaveformWith10Samples);
    // [3] From default state + define 10 uniquely named ramp waveforms of 10 samples; set the waveform range of the 1st ramp waveform.
    StartTest("TC.W.14.3, Default state + 10 uniquely named ramp waveforms of 10 samples -> VI.SetWaveformRange with the 1st ramp waveform", NonDiffPins, useFakeTime, Set1stWaveformRange, PreDefine10RampWaveformWith10Samples);

    // [1] From default state + define 10 uniquely named ramp waveforms of 10 samples; set the sample rate of the last ramp waveform to a non-default value.
    StartTest("TC.W.15.1, Default state + 10 uniquely named ramp waveforms of 10 samples -> VI.SetWaveformSampleRate with the last ramp waveform", NonDiffPins, useFakeTime, SetLastWaveformSampleRate, PreDefine10RampWaveformWith10Samples);
    // [2] From default state + define 10 uniquely named ramp waveforms of 10 samples; set the sample rate of the 5th ramp waveform to a non-default value.
    StartTest("TC.W.15.2, Default state + 10 uniquely named ramp waveforms of 10 samples -> VI.SetWaveformSampleRate with the 5th ramp waveform", NonDiffPins, useFakeTime, Set5thWaveformSampleRate, PreDefine10RampWaveformWith10Samples);
    // [3] From default state + define 10 uniquely named ramp waveforms of 10 samples; set the sample rate of the 1st ramp waveform to a non-default value.
    StartTest("TC.W.15.3, Default state + 10 uniquely named ramp waveforms of 10 samples -> VI.SetWaveformSampleRate with the 1st ramp waveform", NonDiffPins, useFakeTime, Set1stWaveformSampleRate, PreDefine10RampWaveformWith10Samples);
    // [4] From default state + define 1 FV ramp waveforms of 10 samples; set the sample rate to the default value (0).
    StartTest("TC.W.15.4, Default state + define 1 FV ramp waveforms of 10 samples -> VI.SetWaveformSampleRate with the default value (0)", NonDiffPins, useFakeTime, SetWaveformSampleRateToDefault, PreDefineFvRampWaveformWith10Samples);

    // [1] Redundant Load: From default state + define 1 FV ramp waveform of 100 samples + load it. Load it again.
    StartTest("TC.W.16, Redundant Load: From default state + define 1 FV ramp waveform of 100 samples + VI.LoadWaveform -> VI.LoadWaveform", NonDiffPins, useFakeTime, LoadWaveform, PreDefineFvRampWaveformWith100SamplesAndLoad);

    // From default state + define 1 FI waveform using various attributes + load it.
    DoLoadWaveform(17, 0);

    // [1] From default state + define 10 uniquely named ramp waveforms of 10 samples; select the last ramp waveform.
    StartTest("TC.W.18.1, Default state + 10 uniquely named ramp waveforms of 10 samples + VI.LoadWaveform -> VI.SelectWaveform with the last ramp waveform", NonDiffPins, useFakeTime, SelectLastWaveform, PreDefine10RampWaveformWith10Samples);
    // [2] From default state + define 10 uniquely named ramp waveforms of 10 samples; select the 5th ramp waveform.
    StartTest("TC.W.18.2, Default state + 10 uniquely named ramp waveforms of 10 samples + VI.LoadWaveform -> VI.SelectWaveform with the 5th ramp waveform", NonDiffPins, useFakeTime, Select5thWaveform, PreDefine10RampWaveformWith10Samples);
    // [3] From default state + define 10 uniquely named ramp waveforms of 10 samples; select the 1st ramp waveform.
    StartTest("TC.W.18.3, Default state + 10 uniquely named ramp waveforms of 10 samples + VI.LoadWaveform -> VI.SelectWaveform with the 1st ramp waveform", NonDiffPins, useFakeTime, Select1stWaveform, PreDefine10RampWaveformWith10Samples);
    // [4] Redundant Select: From default state + define 1 FV ramp waveform of 100 samples + select it. Select it again.
    StartTest("TC.W.18.4, Redundant Select: Default state + define 1 FV ramp waveform of 100 samples + VI.LoadWaveform + VI.SelectWaveform -> VI.SelectWaveform again", NonDiffPins, useFakeTime, SelectWaveform, PreDefineFvRampWaveformWith100SamplesAndSelect);

    // [1] Redundant Prepare: From default state + define 1 FI ramp waveform of 10 samples + load it + select it + prepare it. Prepare it again.
    StartTest("TC.W.19, Redundant Prepare: Default state + define 1 FI ramp waveform of 10 samples + VI.LoadWaveform + VI.SelectWaveform + VI.PrepareWaveform -> VI.PrepareWaveform again", NonDiffPins, useFakeTime, PrepareWaveform, PreDefineFiRampWaveformWith10SamplesAndLoadSelectPrepare);

    // Follow BKP to setup source trigger style, define, load, select and prepare waveform(s) with extended validation disabled and expert mode rails.
    DoPrepareWaveform(20, 0);

    // From default state + FI=0 mode + Gate On + define 1 FI ramp waveform of 10 samples + setup source trigger style + load it + select it + prepare it.
    DoStartWaveform(21, 0);

    // [1] No pre-setup required.
    StartTest("TC.W.22, Default state -> VI.StopWaveform", NonDiffPins, useFakeTime, StopWaveform, DeleteAllWaveforms);

    VI.Initialize(testPins);
    VI.DeleteAllWaveforms();
}

// -----------------------------------------------------------------------------------
#if 0
TEST(TransientDetect)
{
    PrintTestName();
    PrintTestHeaderInformation();

    if (doNotRunHUT) {
        std::cout << "Skipping HUT run" << std::endl;
        return;
    }
    bool useFakeTime(false);
}
#endif // FIXME: remove #endif in next sprint MS35 Base VI TTR.

// NOTE: TC.Misc.3.x may take longer than 1 hour. Please be patient.
// If pressing RESET button during running TC.Misc.3.x, Deadbad might happen!!
TEST(Miscellaneous)
{
    PrintTestName();
    PrintTestHeaderInformation();

    if (doNotRunHUT) {
        std::cout << "Skipping HUT run" << std::endl;
        return;
    }

    PinML testPins;
    PinML testRefPins;
    GetPinsFromStrategy(NonDiffPins, testPins, testRefPins);
    int numPins(testPins.GetNumPins());
    PinML testMVDPins;
    PinML testMVDRefPins;
    GetPinsFromStrategy(VDiffBelowPins, testMVDPins, testMVDRefPins);
    int numMVDPins(testMVDPins.GetNumPins());

    UnitTestSetupObjects setupObjects(vi100GangNum == 0 ? "SyncTable1_gang0" :
                                      vi100GangNum == 2 ? "SyncTable1_gang2" :
                                      vi100GangNum == 3 ? "SyncTable1_gang3" :
                                      vi100GangNum == 4 ? "SyncTable1_gang4" : "SyncTable1_gang0");
    const PinML  trigPinStart("sysTrigOutShared");
    StringS syncRefStart;

    switch (vi100GangNum) {
        case 0: syncRefStart  = "SyncRef_gang0"; break;
        case 2: syncRefStart  = "SyncRef_gang2"; break;
        case 3: syncRefStart  = "SyncRef_gang3"; break;
        case 4: syncRefStart  = "SyncRef_gang4"; break;
        default: syncRefStart = "SyncRef_gang0"; break;
    }

    bool useFakeTime(false);

    FloatS1D maxFloatS1D(testPins.GetNumPins());
    FloatS1D minFloatS1D(testPins.GetNumPins());
    FloatS1D maxFloatM1D(testPins.GetNumPins());
    FloatS1D minFloatM1D(testPins.GetNumPins());
    FloatS1D maxMVDFloatS1D(testMVDPins.GetNumPins());
    FloatS1D minMVDFloatS1D(testMVDPins.GetNumPins());

    double safePosV(24.0);  // Not exact safe numbers but good enough for this test.
    double safeNegV(-45.0); // Not exact safe numbers but good enough for this test.
    StringS waveform("MyWaveform");

    // Declare stuff for HVAuthorize
    uint32_t vicStatHvAuthzd(0);
    int HVPowerUpDelay_us(2000000); // from HUT opvar
    const LTXC::Core::Resource vi100Rsrcs(getAllVI100Resources());
    Core::HWContext& hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register& reg(hwc.getRegister());
    Core::RegisterBus& firstVicRegBus(GetTheFirstVicRegisterBus());

    auto EnableAutoRails = [](PinSetupStruct pinStruct){ VI.EnableAutomaticRails(pinStruct.pins); };

    auto GetConstraintVForce = [&](PinSetupStruct pinStruct){ VI.GetConstraints(pinStruct.pins, VI_CONSTR_VFORCE, maxFloatS1D, minFloatS1D); };
    auto GetConstraintIForce = [&](PinSetupStruct pinStruct){ VI.GetConstraints(pinStruct.pins, VI_CONSTR_IFORCE, maxFloatS1D, minFloatS1D); };

    auto GetConstraintMeasDelay    = [&](PinSetupStruct pinStruct){ VI.GetConstraints(pinStruct.pins, VI_CONSTR_MEASURE_DELAY, maxFloatS1D, minFloatS1D); };
    auto GetConstraintMVDMeasDelay = [&](PinSetupStruct pinStruct){ VI.GetConstraints(pinStruct.pins, VI_CONSTR_MEASURE_DELAY, maxMVDFloatS1D, minMVDFloatS1D); };
    auto GetConstraintVMeasure     = [&](PinSetupStruct pinStruct){ VI.GetConstraints(pinStruct.pins, VI_CONSTR_VMEASURE, maxFloatS1D, minFloatS1D); };
    auto GetConstraintMVDVMeasure  = [&](PinSetupStruct pinStruct){ VI.GetConstraints(pinStruct.pins, VI_CONSTR_VMEASURE, maxMVDFloatS1D, minMVDFloatS1D); };
    auto GetConstraintVCLampMin    = [&](PinSetupStruct pinStruct){ VI.GetConstraints(pinStruct.pins, VI_CONSTR_VCLAMP_MIN, maxFloatS1D, minFloatS1D); };

    auto PreInitialize = [&](PinSetupStruct pinStruct){ SetNonDefaultsByAPIs(pinStruct.pins, syncRefStart, waveform); };
    auto Initialize    = [](PinSetupStruct pinStruct){ VI.Initialize(pinStruct.pins); };
    auto MeasureTriggerError = [&](PinSetupStruct pinStruct){
        SetNonDefaultsByAPIs(pinStruct.pins, syncRefStart, waveform);
        VI.StopWaveform(pinStruct.pins);  // if a waveform armed or busy, an error "Cannot start a waveform while the waveform is armed or busy." will be reported in VI.InitializeMeasure().
        VI.ConnectMeasureTrigger(pinStruct.pins, VI_TRIGGER_START, syncRefStart);
        SYS.ConnectSyncRef(trigPinStart, syncRefStart);
        VI.ClearMeasurements(pinStruct.pins);
        VI.StartMeasure(pinStruct.pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, VI100_DEF_MEASURE_VRANGE, 128, VIC_RTC_TICK*1024, 1024);
        // VicDigTrStatSim::BUSY
        SYS.GenerateTrigger(trigPinStart);
        SYS.GenerateTrigger(trigPinStart);
    };
    auto SourceTriggerError = [&](PinSetupStruct pinStruct){
        SetNonDefaultsByAPIs(pinStruct.pins, syncRefStart, waveform);
        VI.StopWaveform(pinStruct.pins);
        SYS.ConnectSyncRef(trigPinStart, syncRefStart);
        VI.DefineRampWaveform("Waveform_1", pinStruct.pins,  2e-3, 1e-3, 10, VI_FORCE_I);
        VI.ConnectSourceTrigger(pinStruct.pins, VI_TRIGGER_START, syncRefStart);
        VI.SetWaveformSampleRate("Waveform_1", 500000);
        VI.SetWaveformLoopCount("Waveform_1", 0);
        VI.LoadWaveform("Waveform_1");
        VI.SelectWaveform("Waveform_1", pinStruct.pins);
        VI.PrepareWaveform();
        VI.Gate(pinStruct.pins, VI_GATE_ON);
        SYS.GenerateTrigger(trigPinStart);
    };
    auto SetRailsVMinSpan  = [](PinSetupStruct pinStruct){ VI.SetRailsV(pinStruct.pins, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN); };
    auto SetRailsVMaxSpan  = [](PinSetupStruct pinStruct){ VI.SetRailsV(pinStruct.pins, VI100_MAX_RAIL_VMAX, VI100_MIN_RAIL_VMIN); };
    auto SetRailsVDefault  = [](PinSetupStruct pinStruct){ VI.SetRailsV(pinStruct.pins, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN); };
    auto SetRailsVHwSafe   = [&](PinSetupStruct pinStruct){ VI.SetRailsV(pinStruct.pins, safePosV, safeNegV); };
    auto SetRailsVBal      = [](PinSetupStruct pinStruct){ VI.SetRailsV(pinStruct.pins, VI100_BALANCED_RAIL_VMAX, VI100_BALANCED_RAIL_VMIN, VI_RAILS_BALANCED); };
    auto SetRailsVNeg      = [](PinSetupStruct pinStruct){ VI.SetRailsV(pinStruct.pins, VI100_MAX_RAIL_VMIN, VI100_MIN_RAIL_VMIN, VI_RAILS_NEGATIVE); };
    auto SetRailsVPosMinor = [](PinSetupStruct pinStruct){ VI.SetRailsV(pinStruct.pins, VI100_POSITIVE_RAIL_VMAX, VI100_MIN_RAIL_VMAX, VI_RAILS_POSITIVE); };
    auto SetRailsVPosMajor = [](PinSetupStruct pinStruct){ VI.SetRailsV(pinStruct.pins, VI100_MAX_RAIL_VMAX, VI100_MIN_RAIL_VMAX, VI_RAILS_POSITIVE); };

    auto TimeoutDefault = [](PinSetupStruct pinStruct){ VI.SetTimeout(VI100_DEF_TIMEOUT); };
    auto TimeoutMax     = [](PinSetupStruct pinStruct){ VI.SetTimeout(VI100_MAX_TIMEOUT); };

    auto Wait = [](PinSetupStruct pinStruct){ VI.Wait(pinStruct.pins); };

    StartTest("TC.Misc.1, EnableAutomaticRails", NonDiffPins, useFakeTime, EnableAutoRails, SetRailsVDefault);

    StartTest("TC.Misc.2.1, GetConstraints VI_CONSTR_VFORCE", NonDiffPins, useFakeTime, GetConstraintVForce);
    StartTest("TC.Misc.2.2, GetConstraints VI_CONSTR_IFORCE", NonDiffPins, useFakeTime, GetConstraintIForce);
    StartTest("TC.Misc.2.3, GetConstraints VI_CONSTR_MEASURE_DELAY (SE)", NonDiffPins, useFakeTime, GetConstraintMeasDelay);

    VI.ClearMeasurements(testMVDPins);
    VI.StartMeasureDiff(testMVDPins, testMVDRefPins, VI_MEASURE_VDIFF, VI_MEASURE_SAMPLES); // Put into MVD mode
    std::stringstream title;
    title << "TC.Misc.2.4, GetConstraints VI_CONSTR_MEASURE_DELAY (VDIFF) " << PinStrategyStr(VDiffBelowPins);
    StartTest(title.str().c_str(), VDiffBelowPins, useFakeTime, GetConstraintMVDMeasDelay);
    VI.ClearMeasurements(testMVDPins);

    VI.ClearMeasurements(testPins);
    VI.StartMeasure(testPins, VI_MEASURE_V, VI_MEASURE_SAMPLES);  // Put into SE mode
    StartTest("TC.Misc.2.5, GetConstraints VI_CONSTR_MEASURE (SE)", NonDiffPins, useFakeTime, GetConstraintVMeasure);
    VI.ClearMeasurements(testPins);

    VI.ClearMeasurements(testMVDPins);
    VI.StartMeasureDiff(testMVDPins, testMVDRefPins, VI_MEASURE_VDIFF, VI_MEASURE_SAMPLES); // Put into MVD mode
    title.str(""); title.clear();
    title << "TC.Misc.2.6, GetConstraints VI_CONSTR_MEASURE (VDIFF)" << PinStrategyStr(VDiffBelowPins);
    StartTest(title.str().c_str(), VDiffBelowPins, useFakeTime, GetConstraintMVDVMeasure);
    VI.ClearMeasurements(testMVDPins);

    StartTest("TC.Misc.2.7, GetConstraints VI_CONSTR_VCLAMP_MIN", NonDiffPins, useFakeTime, GetConstraintVCLampMin);

    VI.ClearMeasurements(testPins);
    VI.StartMeasure(testPins, VI_MEASURE_V, VI_MEASURE_SAMPLES);  // Put into SE mode PreInitialize expects SE mode.
    VI.ClearMeasurements(testPins);
    StartTest("TC.Misc.3.1, Initialize from non-default state", NonDiffPins, useFakeTime, Initialize, PreInitialize);
    StartTest("TC.Misc.3.2, Initialize from non-default state including measure trigger error occurred", NonDiffPins, useFakeTime, Initialize, MeasureTriggerError);
    StartTest("TC.Misc.3.3, Initialize from non-default state including Source trigger error occurred", NonDiffPins, useFakeTime, Initialize, SourceTriggerError);

    // Enable HVAuthorize if not already enabled.
    const HVHelper::HvAuthzdOvrState priorHVAuthOvrState = hvHelper.GetHvAuthzdOvrState();
    hvHelper.EnableHvAuthorized(reg, HVHelper::OvrDrive1);

    StartTest("TC.Misc.4.1, SetRailsV from min span to BALANCE", NonDiffPins, useFakeTime, SetRailsVBal, SetRailsVMinSpan);
    StartTest("TC.Misc.4.2, SetRailsV from min span to NEGATIVE", NonDiffPins, useFakeTime, SetRailsVNeg, SetRailsVMinSpan);
    StartTest("TC.Misc.4.3, SetRailsV from min span to POSITIVE with Vmax <= 45V", NonDiffPins, useFakeTime, SetRailsVPosMinor, SetRailsVMinSpan);
    StartTest("TC.Misc.4.4, SetRailsV from min span to POSITIVE with Vmax > 45V", NonDiffPins, useFakeTime, SetRailsVPosMajor, SetRailsVMinSpan);
    StartTest("TC.Misc.4.5, SetRailsV from min span to max span", NonDiffPins, useFakeTime, SetRailsVMaxSpan, SetRailsVMinSpan);
    StartTest("TC.Misc.4.6, SetRailsV from max span to min span", NonDiffPins, useFakeTime, SetRailsVMinSpan, SetRailsVMaxSpan);
    StartTest("TC.Misc.4.7, SetRailsV from min span to hw safe", NonDiffPins, useFakeTime, SetRailsVHwSafe, SetRailsVMinSpan);

    // Put back HVAuthorize
    hvHelper.EnableHvAuthorized(reg, priorHVAuthOvrState);

    StartTest("TC.Misc.5.1, Timeout from default to set non-default", NonDiffPins, useFakeTime, TimeoutMax, TimeoutDefault);
    StartTest("TC.Misc.5.2, Timeout from default to set default No-Op", NonDiffPins, useFakeTime, TimeoutDefault, TimeoutDefault);

    VI.Initialize(testPins);    // put all back to default
    BoolM1D busyM1D(VI.Wait(testPins));          // Wait for things to get done
    StartTest("TC.Misc.6, Wait with nothing active", NonDiffPins, busyM1D.AnyEqual(true), Wait);  // print out fake time if timeout occurred.

    // Alarms

#ifdef ALARM_DEBUG
    IntM1D alarmResults3M1D = VI.ReadAlarms(testPins, VI_ALARM_NONE);
    std::cout << "before alarm test alarmResultsM1D: ";
    alarmResults3M1D.Print();
    std::cout << endl;
#endif

    VI.SetTimeout(50);

    // variables
    unsigned maskBits(static_cast<unsigned>(VI_ALARM_CLAMP_MAX | VI_ALARM_MEASURE_OVERFLOW | VI_ALARM_MEASURE_TRIGGER | VI_ALARM_OVERCURRENT));
    unsigned maskBitsOdd(static_cast<unsigned>(VI_ALARM_CLAMP_MAX | VI_ALARM_MEASURE_TRIGGER | VI_ALARM_OVERCURRENT));
    unsigned maskBitsEven(static_cast<unsigned>(VI_ALARM_CLAMP_MIN | VI_ALARM_MEASURE_UNDERFLOW | VI_ALARM_SOURCE_TRIGGER));
    unsigned maskAll(static_cast<unsigned>(VI_ALARM_ALLBITS & (~VI_ALARM_GATE))); // gate not maskable
    UnsignedM1D alarmMaskResultM1D(numPins, 0);
    UnsignedM1D alarmUnmaskResultM1D(numPins, 0);
    UnsignedM1D alarmMaskZeroM1D(numPins, 0);
    UnsignedM1D alarmUnmaskZeroM1D(numPins, 0);
    UnsignedM1D alarmMaskScalarM1D(numPins, maskBits);
    UnsignedM1D alarmUnmaskScalarM1D(numPins, maskBits);
    UnsignedM1D alarmMaskNonScalarM1D(numPins, maskBits);
    UnsignedM1D alarmUnmaskNonScalarM1D(numPins, maskBits);
    UnsignedM1D alarmMaskAllM1D(numPins, maskAll);
    UnsignedM1D alarmUnmaskAllM1D(numPins, maskAll);
    IntM1D alarmTypeClampMaxM1D(numPins, VI_ALARM_CLAMP_MAX);
    UnsignedM1D alarmConditionM1D(numPins);
    StringM1D alarmDlogStringM1D(numPins);
    UnsignedS testidS(100);

    bool isOddSite(true);
    const Sites savedSites(ActiveSites);
    for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
        SITE site(sItr.GetValue());
        for(int pin(0); pin < numPins; ++pin) {
            alarmMaskNonScalarM1D[site][pin] = isOddSite ? maskBitsOdd : maskBitsEven;
            alarmUnmaskNonScalarM1D[site][pin] = isOddSite ? maskBitsOdd : maskBitsEven;
        }
        isOddSite = !isOddSite;
    }
    // alarmMaskNonScalarM1D.Print();
    // alarmUnmaskNonScalarM1D.Print();

    std::ostringstream dummyStream;
    streambuf *oldcout;

    auto RedirectCoutDisplayReport = [&]() {
        dummyStream.str().clear();      // clear the contents on each run so the internal buffer doesn't grow.
        dummyStream.str().reserve(50);  // make buffer large enough so the "Alarms Detected - LtxUnitTestProgram" will fit.
        // redirect cout to ostringstream to discard
        oldcout = std::cout.rdbuf(dummyStream.rdbuf());
    };

    auto RestoreCoutDisplayReport = [&]() {
       std::cout.rdbuf(oldcout);
    };

    auto GetAlarmMaskDefault    = [](PinSetupStruct pinStruct){ VI.GetAlarmMask(pinStruct.pins); };

    auto ManageAlarms_VI_ALARM_ACTION_GET_MASKING   = [&](PinSetupStruct pinStruct){ VI.ManageAlarms(pinStruct.pins, VI_ALARM_ACTION_GET_MASKING, alarmMaskResultM1D, alarmUnmaskResultM1D); };
    auto ManageAlarms_VI_ALARM_ACTION_ALTER_MASKING_SET_ZERO   = [&](PinSetupStruct pinStruct){ VI.ManageAlarms(pinStruct.pins, VI_ALARM_ACTION_ALTER_MASKING, alarmMaskZeroM1D, alarmUnmaskZeroM1D); };
    auto ManageAlarms_VI_ALARM_ACTION_ALTER_MASKING_ALARM_MASK_SCALAR   = [&](PinSetupStruct pinStruct){ VI.ManageAlarms(pinStruct.pins, VI_ALARM_ACTION_ALTER_MASKING, alarmMaskScalarM1D, alarmUnmaskZeroM1D); };
    auto ManageAlarms_VI_ALARM_ACTION_ALTER_MASKING_ALARM_UNMASK_SCALAR     = [&](PinSetupStruct pinStruct){ VI.ManageAlarms(pinStruct.pins, VI_ALARM_ACTION_ALTER_MASKING, alarmMaskZeroM1D, alarmUnmaskScalarM1D); };
    auto ManageAlarms_VI_ALARM_ACTION_ALTER_MASKING_ALARM_MASK_NONSCALAR    = [&](PinSetupStruct pinStruct){ VI.ManageAlarms(pinStruct.pins, VI_ALARM_ACTION_ALTER_MASKING, alarmMaskNonScalarM1D, alarmUnmaskZeroM1D); };
    auto ManageAlarms_VI_ALARM_ACTION_ALTER_MASKING_ALARM_UNMASK_NONSCALAR  = [&](PinSetupStruct pinStruct){ VI.ManageAlarms(pinStruct.pins, VI_ALARM_ACTION_ALTER_MASKING, alarmMaskZeroM1D, alarmUnmaskNonScalarM1D); };
    auto ManageAlarms_VI_ALARM_ACTION_GET_CONDITION = [&](PinSetupStruct pinStruct){ VI.ManageAlarms(pinStruct.pins, VI_ALARM_ACTION_GET_CONDITION, alarmTypeClampMaxM1D, alarmConditionM1D); };
    auto ManageAlarms_VI_ALARM_ACTION_GET_DLOG_STR  = [&](PinSetupStruct pinStruct){ VI.ManageAlarms(pinStruct.pins, VI_ALARM_ACTION_GET_DLOG_STR, alarmTypeClampMaxM1D, alarmDlogStringM1D); };
    auto ManageAlarms_VI_ALARM_ACTION_DISPLAY_REPORT_notestid   = [&](PinSetupStruct pinStruct){ VI.ManageAlarms(pinStruct.pins, VI_ALARM_ACTION_DISPLAY_REPORT, UTL_VOID); };
    auto ManageAlarms_VI_ALARM_ACTION_DISPLAY_REPORT            = [&](PinSetupStruct pinStruct){ VI.ManageAlarms(pinStruct.pins, VI_ALARM_ACTION_DISPLAY_REPORT, testidS); };
    // auto ManageAlarms_VI_ALARM_ACTION_ALTER_MASKING_ALARM_MASK_ALL  = [&](PinSetupStruct pinStruct){ VI.ManageAlarms(pinStruct.pins, VI_ALARM_ACTION_ALTER_MASKING, alarmMaskAllM1D, alarmUnmaskZeroM1D); };
    // auto ManageAlarms_VI_ALARM_ACTION_ALTER_MASKING_ALARM_UNMASK_ALL    = [&](PinSetupStruct pinStruct){ VI.ManageAlarms(pinStruct.pins, VI_ALARM_ACTION_ALTER_MASKING, alarmMaskZeroM1D, alarmUnmaskAllM1D); };

    auto ContainerRestoreCoutDisplayReport = [&](PinSetupStruct pinStruct) {   // needed to pass not used pinStruct thru StartTest.
        RestoreCoutDisplayReport();
    };

    auto ReadAlarms_AlarmNone_redirect = [&](PinSetupStruct pinStruct) {
        RedirectCoutDisplayReport();
        VI.ReadAlarms(pinStruct.pins, VI_ALARM_NONE);
    };
    auto ReadAlarms_AlarmNone = [&](PinSetupStruct pinStruct){ VI.ReadAlarms(pinStruct.pins, VI_ALARM_NONE); };
    auto ReadAlarms = [&](PinSetupStruct pinStruct){ VI.ReadAlarms(pinStruct.pins); };

    // Start from known initialized condition.
    VI.Initialize(testPins);

    // GetAlarmMask from default state
    StartTest("TC.Misc.7, GetAlarmMask from default state", NonDiffPins, useFakeTime, GetAlarmMaskDefault);

    // ManageAlarms action = VI_ALARM_ACTION_GET_MASKING from default state.
    StartTest("TC.Misc.8.1, ManageAlarms VI_ALARM_ACTION_GET_MASKING from default state", NonDiffPins, useFakeTime, ManageAlarms_VI_ALARM_ACTION_GET_MASKING);

    // ManageAlarms action = VI_ALARM_ACTION_ALTER_MASKING from default state to zero.
    StartTest("TC.Misc.8.2, ManageAlarms VI_ALARM_ACTION_ALTER_MASKING from default state to zero", NonDiffPins, useFakeTime, ManageAlarms_VI_ALARM_ACTION_ALTER_MASKING_SET_ZERO);

    // ManageAlarms action = VI_ALARM_ACTION_ALTER_MASKING from default state to alarmMask scalar non-zero.
    StartTest("TC.Misc.8.3, ManageAlarms VI_ALARM_ACTION_ALTER_MASKING from default state to alarmMask scalar non-zero", NonDiffPins, useFakeTime,
                ManageAlarms_VI_ALARM_ACTION_ALTER_MASKING_ALARM_MASK_SCALAR, ManageAlarms_VI_ALARM_ACTION_ALTER_MASKING_SET_ZERO);

    // ManageAlarms action = VI_ALARM_ACTION_ALTER_MASKING from 8.3 end state to alarmUnmask scalar non-zero.
    // should finish in default state
    StartTest("TC.Misc.8.4, ManageAlarms VI_ALARM_ACTION_ALTER_MASKING from 8.3 end state to alarmUnmask scalar non-zero", NonDiffPins, useFakeTime,
                ManageAlarms_VI_ALARM_ACTION_ALTER_MASKING_ALARM_UNMASK_SCALAR, ManageAlarms_VI_ALARM_ACTION_ALTER_MASKING_ALARM_MASK_SCALAR);

    // ManageAlarms action = VI_ALARM_ACTION_ALTER_MASKING from default state to alarmMask non-scalar non-zero.
    StartTest("TC.Misc.8.5, ManageAlarms VI_ALARM_ACTION_ALTER_MASKING from default state to alarmMask non-scalar non-zero", NonDiffPins, useFakeTime,
                ManageAlarms_VI_ALARM_ACTION_ALTER_MASKING_ALARM_MASK_NONSCALAR, ManageAlarms_VI_ALARM_ACTION_ALTER_MASKING_SET_ZERO);

    // ManageAlarms action = VI_ALARM_ACTION_ALTER_MASKING from 8.5 end state to alarmUnmask non-scalar non-zero.
    // should finish in default state
    StartTest("TC.Misc.8.6, ManageAlarms VI_ALARM_ACTION_ALTER_MASKING from 8.5 end state to alarmUnmask non-scalar non-zero", NonDiffPins, useFakeTime,
                ManageAlarms_VI_ALARM_ACTION_ALTER_MASKING_ALARM_UNMASK_NONSCALAR, ManageAlarms_VI_ALARM_ACTION_ALTER_MASKING_ALARM_MASK_NONSCALAR);

    // ManageAlarms action = VI_ALARM_ACTION_GET_CONDITION for VI_ALARM_CLAMP_MAX from default state + ReadAlarms.
    StartTest("TC.Misc.8.7, ManageAlarms VI_ALARM_ACTION_GET_CONDITION for VI_ALARM_CLAMP_MAX from default + ReadAlarms", NonDiffPins, useFakeTime,
                ManageAlarms_VI_ALARM_ACTION_GET_CONDITION, ReadAlarms_AlarmNone);

    // ManageAlarms action = VI_ALARM_ACTION_GET_DLOG_STR for VI_ALARM_CLAMP_MAX from default state + ReadAlarms.
    StartTest("TC.Misc.8.8, ManageAlarms VI_ALARM_ACTION_GET_DLOG_STR for VI_ALARM_CLAMP_MAX from default + ReadAlarms", NonDiffPins, useFakeTime,
                ManageAlarms_VI_ALARM_ACTION_GET_DLOG_STR, ReadAlarms_AlarmNone);

     // ManageAlarms action = VI_ALARM_ACTION_DISPLAY_REPORT no testid from default state + ReadAlarms.
    StartTest("TC.Misc.8.9, ManageAlarms VI_ALARM_ACTION_DISPLAY_REPORT no testid from default + ReadAlarms", NonDiffPins, useFakeTime,
                ManageAlarms_VI_ALARM_ACTION_DISPLAY_REPORT_notestid, ReadAlarms_AlarmNone_redirect, ContainerRestoreCoutDisplayReport);

    // ManageAlarms action = VI_ALARM_ACTION_DISPLAY_REPORT with testid from default state + ReadAlarms.
    StartTest("TC.Misc.8.10, ManageAlarms VI_ALARM_ACTION_DISPLAY_REPORT with testid from default + ReadAlarms", NonDiffPins, useFakeTime,
                ManageAlarms_VI_ALARM_ACTION_DISPLAY_REPORT, ReadAlarms_AlarmNone_redirect, ContainerRestoreCoutDisplayReport);

    // ReadAlarms from default state.
    StartTest("TC.Misc.9.1, ReadAlarms from default state", NonDiffPins, useFakeTime, ReadAlarms);

    // ReadAlarms with Alarm None from default state.
    StartTest("TC.Misc.9.2, ReadAlarms clear Alarm None from default state", NonDiffPins, useFakeTime, ReadAlarms_AlarmNone);

    // Mask all maskable alarms.
    VI.ManageAlarms(testPins, VI_ALARM_ACTION_ALTER_MASKING, alarmMaskAllM1D, alarmUnmaskZeroM1D);

    // ReadAlarms from default state with all maskable alarms masked
    StartTest("TC.Misc.9.3, ReadAlarms from default state with all maskable alarms masked", NonDiffPins, useFakeTime, ReadAlarms);

    // ReadAlarms with Alarm None from default state with all maskable alarms masked
    StartTest("TC.Misc.9.4, ReadAlarms clear Alarm None from default state with all maskable alarms masked", NonDiffPins, useFakeTime, ReadAlarms_AlarmNone);

    // Unmask all maskable alarms.
    VI.ManageAlarms(testPins, VI_ALARM_ACTION_ALTER_MASKING, alarmMaskZeroM1D, alarmUnmaskAllM1D);

#ifdef ALARM_DEBUG
    VI.ReadAlarms(testPins);
    IntM1D alarmResults2M1D = VI.ReadAlarms(testPins, VI_ALARM_NONE);
    std::cout << "before setting alarm alarmResultsM1D: ";
    alarmResults2M1D.Print();
    std::cout << endl;
#endif

    // -----------------------------------------------------------------------------------
    // TC.Misc10.x.x and TC.11.x.x are done within DoActiveAlarm.
    // constants used below in DoActiveAlarm
    const unsigned measSamples(100);
    const unsigned avgCount(1);
    const double measDelay(2.0e-6);
    const double measRange(1.0);

    PinSetupStruct pinStructLocal;
    pinStructLocal.pins = testPins;

    auto DoActiveAlarm = [&](unsigned testNum, unsigned alarmIdx, VI_ALARMS alarm, bool doMask)
    {
        unsigned subtestNum(0);
        IntM1D alarmTypeM1D(numPins, alarm);
        std::string maskStr(doMask ? "masked" : "unmasked");

        // mask alarm if doMask is true
        if (doMask) {
            UnsignedM1D alarmMaskM1D(numPins, alarm);
            VI.ManageAlarms(testPins, VI_ALARM_ACTION_ALTER_MASKING, alarmMaskM1D, alarmUnmaskZeroM1D);
        }

        // Force condition to test given alarm
        switch (alarm) {
            case VI_ALARM_CLAMP_MAX:
            {
                // Kelvin resistor should cause enough current to cause clamp alarm
                VI.SetClampsI(testPins, 0);  // avoid violation of ClampsI < MeasureIRange
                VI.SetMeasureIRange(testPins, 500e-9);
                VI.SetClampsI(testPins, 100e-9);
                VI.ForceV(testPins, 3.0);
                VI.Gate(testPins, VI_GATE_ON);
                usleep(5000);  // force for a bit of time for alarm to occur
                VI.Gate(testPins, VI_GATE_OFF_LOZ);
                break;
            }
            case VI_ALARM_GATE:
            {
                // enable HV
                // ForceV 50V
                // gate on
                // disable HV override  should cause gate alarm
                hvHelper.EnableHvAuthorized(reg, HVHelper::OvrDrive1);
                VI.SetRailsV(testPins, 70.0, 0.0);
                VI.ForceV(testPins, 50.0);
                VI.Gate(testPins, VI_GATE_ON);
                hvHelper.EnableHvAuthorized(reg, HVHelper::OvrDrive0);
                break;
            }
            case VI_ALARM_MEASURE_OVERFLOW:
            {
                if (isVi100_32v2_16v5) {
                    useFakeTime = true;
                }
                else {
                    VI.ForceV(testPins, 3.0);
                    VI.Gate(testPins, VI_GATE_ON);
                    VI.StartMeasure(testPins, VI_MEASURE_V, VI_MEASURE_AVERAGE, measRange, measSamples, measDelay, avgCount);
                    VI.Gate(testPins, VI_GATE_OFF_LOZ);
                }
                break;
            }
            case VI_ALARM_MEASURE_TRIGGER:
            {
                if (isVi100_32v2_16v5) {
                    useFakeTime = true;
                }
                else {
                    MeasureTriggerError(pinStructLocal);
                }
                break;
            }
            case VI_ALARM_SOURCE_TRIGGER:
            {
                SourceTriggerError(pinStructLocal);
                VI.Gate(testPins, VI_GATE_OFF_LOZ);
                break;
            }
            default:
                CHECK(false);
                std::cout << "UNKNOWN ALARM" << std::endl;
                break;
        };

#ifdef ALARM_DEBUG
        // debug to check that alarm is set
        IntM1D alarmResultsM1D = VI.ReadAlarms(testPins, VI_ALARM_NONE);
        std::cout << "alarmResultsM1D: ";
        alarmResultsM1D.Print();
        std::cout << endl;
#endif
        std::stringstream title;
        title << "TC.Misc." << testNum << "."<< alarmIdx << "." << ++subtestNum << ", ReadAlarms clear Alarm None for " << ViAlarmStr(alarm) << " " << maskStr;
        StartTest(title.str().c_str(), NonDiffPins, useFakeTime, ReadAlarms_AlarmNone);

        auto ManageAlarms_VI_ALARM_ACTION_GET_CONDITION_VAR = [&](PinSetupStruct pinStruct){ VI.ManageAlarms(pinStruct.pins, VI_ALARM_ACTION_GET_CONDITION, alarmTypeM1D, alarmConditionM1D); };
        title.str(""); title.clear();
        title << "TC.Misc." << testNum << "."<< alarmIdx << "." << ++subtestNum << ", ManageAlarms VI_ALARM_ACTION_GET_CONDITION for " << ViAlarmStr(alarm) << " " << maskStr;
        StartTest(title.str().c_str(), NonDiffPins, useFakeTime, ManageAlarms_VI_ALARM_ACTION_GET_CONDITION_VAR);

        auto ManageAlarms_VI_ALARM_ACTION_GET_DLOG_STR_VAR = [&](PinSetupStruct pinStruct){ VI.ManageAlarms(pinStruct.pins, VI_ALARM_ACTION_GET_DLOG_STR, alarmTypeM1D, alarmDlogStringM1D); };
        title.str(""); title.clear();
        title << "TC.Misc." << testNum << "."<< alarmIdx << "." << ++subtestNum << ", ManageAlarms VI_ALARM_ACTION_GET_DLOG_STR for " << ViAlarmStr(alarm) << " " << maskStr;
        StartTest(title.str().c_str(), NonDiffPins, useFakeTime, ManageAlarms_VI_ALARM_ACTION_GET_DLOG_STR_VAR);

        auto ContainerRedirectCoutDisplayReport = [&](PinSetupStruct pinStruct) { RedirectCoutDisplayReport(); };  // needed to pass not used pinStruct thru StartTest.
        auto ManageAlarms_VI_ALARM_ACTION_DISPLAY_REPORT_VAR = [&](PinSetupStruct pinStruct){ VI.ManageAlarms(pinStruct.pins, VI_ALARM_ACTION_DISPLAY_REPORT, testidS); };
        title.str(""); title.clear();
        title << "TC.Misc." << testNum << "."<< alarmIdx << "." << ++subtestNum << ", ManageAlarms VI_ALARM_ACTION_DISPLAY_REPORT for " << ViAlarmStr(alarm) << " " << maskStr;
        StartTest(title.str().c_str(), NonDiffPins, useFakeTime, ManageAlarms_VI_ALARM_ACTION_DISPLAY_REPORT_VAR, ContainerRedirectCoutDisplayReport, ContainerRestoreCoutDisplayReport);

        auto ReadAlarms_VAR = [&](PinSetupStruct pinStruct){ VI.ReadAlarms(pinStruct.pins, alarm); };
        title.str(""); title.clear();
        title << "TC.Misc." << testNum << "."<< alarmIdx << "." << ++subtestNum << ", ReadAlarms clear alarm for " << ViAlarmStr(alarm) << " " << maskStr;
        StartTest(title.str().c_str(), NonDiffPins, useFakeTime, ReadAlarms_VAR);

        // Reset condition that causes the alarm
        switch (alarm) {
            case VI_ALARM_CLAMP_MAX:
            {
                VI.Force(testPins, VI_FORCE_V, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE, VI100_DEF_CLAMPI_MAX);
                break;
            }
            case VI_ALARM_GATE:
            {
                // ForceV to default and
                // Gate off
                // MeasureRange to default
                // restore HV override
                const LTXC::Core::Resource vi100Rsrcs(getAllVI100Resources());
                VI.ForceV(testPins, VI100_DEF_FORCEV);
                VI.SetMeasureVRange(testPins, VI100_DEF_MEASURE_VRANGE);
                VI.SetRailsV(testPins, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN);
                VI.EnableAutomaticRails(testPins);
                VI.Gate(testPins, VI_GATE_OFF_LOZ);
                hvHelper.EnableHvAuthorized(reg, priorHVAuthOvrState);
                break;
            }
            case VI_ALARM_MEASURE_OVERFLOW:
            {
                if (isVi100_32v2_16v5) {
                    useFakeTime = false;
                }
                else {
                    VI.Force(testPins, VI_FORCE_V, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE, VI100_DEF_CLAMPI_MAX);
                    VI.InitializeMeasure(testPins);
                }
                break;
            }
            case VI_ALARM_MEASURE_TRIGGER:
            {
                VI.InitializeMeasure(testPins);
                VI.DisconnectMeasureTrigger(testPins, VI_TRIGGER_START);
                SYS.DisconnectSyncRef(trigPinStart);
                break;
            }
            case VI_ALARM_SOURCE_TRIGGER:
            {
                VI.InitializeMeasure(testPins);
                VI.DisconnectMeasureTrigger(testPins, VI_TRIGGER_START);
                SYS.DisconnectSyncRef(trigPinStart);
                VI.DeleteAllWaveforms();
                break;
            }
            default:
                CHECK(false);
                std::cout << "UNKNOWN ALARM" << std::endl;
                break;
        };

        // unmask alarm at end if doMask is true
        if (doMask) {
            UnsignedM1D alarmUnmaskM1D(numPins, alarm);
            VI.ManageAlarms(testPins, VI_ALARM_ACTION_ALTER_MASKING, alarmMaskZeroM1D, alarmUnmaskM1D);
        }

        VI.ReadAlarms(testPins, alarm); // clear alarm after alarm condition is removed.
#ifdef ALARM_DEBUG
        alarmResultsM1D = VI.ReadAlarms(testPins, VI_ALARM_NONE); // should return 0 alarms active.
        std::cout << "cleared alarmResultsM1D: ";
        alarmResultsM1D.Print();
        std::cout << endl;
#endif
    };

    // -----------------------------------------------------------------------------------

    unsigned testNum(10);
    bool doMask(false);
#if 1
    DoActiveAlarm(testNum, 1, VI_ALARM_CLAMP_MAX, doMask);
    DoActiveAlarm(testNum, 2, VI_ALARM_MEASURE_OVERFLOW, doMask);
    DoActiveAlarm(testNum, 3, VI_ALARM_MEASURE_TRIGGER, doMask);
    DoActiveAlarm(testNum, 4, VI_ALARM_SOURCE_TRIGGER, doMask);
#endif
    DoActiveAlarm(testNum, 5, VI_ALARM_GATE, doMask);
#if 1
    testNum = 11;
    doMask = true;
    DoActiveAlarm(testNum, 1, VI_ALARM_CLAMP_MAX, doMask);
    DoActiveAlarm(testNum, 2, VI_ALARM_MEASURE_OVERFLOW, doMask);
    DoActiveAlarm(testNum, 3, VI_ALARM_MEASURE_TRIGGER, doMask);
    DoActiveAlarm(testNum, 4, VI_ALARM_SOURCE_TRIGGER, doMask);
#endif

    // Restore defaults
    VI.SetTimeout(VI100_DEF_TIMEOUT);
    VI.Initialize(testPins);

#ifdef ALARM_DEBUG
    BREAKPOINT("AfterTest", "Misc at end of Alarm", 1);
    IntM1D alarmResults5M1D = VI.ReadAlarms(testPins, VI_ALARM_NONE); // should return 0 alarms active.
    std::cout << "cleared alarmResultsM1D: ";
    alarmResults5M1D.Print();
    std::cout << endl;
#endif
}

TEST(MCL)
{
    PrintTestName();
    PrintTestHeaderInformation();

    if (doNotRunHUT) {
        std::cout << "Skipping HUT run" << std::endl;
        return;
    }

    PinML testPins;
    PinML testRefPins;
    GetPinsFromStrategy(NonDiffPins, testPins, testRefPins);

    PinSetupStruct pinStructForNonTest;
    pinStructForNonTest.pins    += testPins;
    pinStructForNonTest.refPins += testRefPins;

    bool useFakeTime(false);

    // auto ForceCurrentDefault                   = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_I, 0A, 5mA, 2.5V); };
    auto LevelForceCurrentDefault                 = [](PinSetupStruct pinStruct) { UnitTestSetupObjects setupObjects("Level_ForceCurrentDefault"); };
    // auto ForceCurrentDefaultAndMVRng100V       = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_I, 0A, 5mA, 100.0V, 2.5V, -2.5V, UTL_VOID); };
    auto LevelForceCurrentDefaultAndMVRng100V     = [](PinSetupStruct pinStruct) { UnitTestSetupObjects setupObjects("Level_ForceCurrentDefaultAndMVRng100V"); };
    // auto ForceCurrentDefaultAndMVRng2_5V       = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_I, 0A, 5mA, 2.5V, 2.5V, -2.5V, UTL_VOID); };
    auto LevelForceCurrentDefaultAndMVRng2_5V     = [](PinSetupStruct pinStruct) { UnitTestSetupObjects setupObjects("Level_ForceCurrentDefaultAndMVRng2_5V"); };
   //  auto ForceCurrentDefaultAndVclampMax46V    = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_I, 0A, 5mA, 46V, -2.5V); };
    auto LevelForceCurrentDefaultAndVclampMax46V  = [](PinSetupStruct pinStruct) { UnitTestSetupObjects setupObjects("Level_ForceCurrentDefaultAndVclampMax46V"); };
    // auto ForceCurrentDefaultAndVclampMax1_5V   = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_I, 0A, 5mA, 1.5V, -2.5V); };
    auto LevelForceCurrentDefaultAndVclampMax1_5V = [](PinSetupStruct pinStruct) { UnitTestSetupObjects setupObjects("Level_ForceCurrentDefaultAndVclampMax1_5V"); };
    // auto ForceCurrentDefaultAndVclamps1_5V     = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_I, 0A, 5mA, 1.5V); };
    auto LevelForceCurrentDefaultAndVclamps1_5V   = [](PinSetupStruct pinStruct) { UnitTestSetupObjects setupObjects("Level_ForceCurrentDefaultAndVclamps1_5V"); };
    // auto Force1_8                              = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_I, 500nA, 500nA, 100V, -45V); };
    auto LevelForce_1_8                           = [](PinSetupStruct pinStruct) { UnitTestSetupObjects setupObjects("Level_Force1_8"); };

    auto ForceCurrentDefault_1_1_Presetup                = [](PinSetupStruct pinStruct) {
        VI.Force(pinStruct.pins, VI_FORCE_I, 0_A, 5_mA, 2.5_V);
        LevelsPinGroupSupport(pinStruct.pins, "Level_ForceCurrentDefault");
    };
    auto ForceCurrentDefaultAndMVRng100V_1_2_Presetup    = [](PinSetupStruct pinStruct) {
        VI.Force(pinStruct.pins, VI_FORCE_I, 0_A, 5_mA, 100.0_V, 2.5_V, -2.5_V, UTL_VOID);
        LevelsPinGroupSupport(pinStruct.pins, "Level_ForceCurrentDefaultAndMVRng100V");
    };
    auto ForceCurrentDefaultAndMVRng100V_1_3_Presetup    = [](PinSetupStruct pinStruct) {
        VI.Force(pinStruct.pins, VI_FORCE_I, 0_A, 5_mA, 100.0_V, 2.5_V, -2.5_V, UTL_VOID);
        LevelsPinGroupSupport(pinStruct.pins, "Level_ForceCurrentDefaultAndMVRng2_5V");
    };
    auto ForceCurrentDefault_1_4_Presetup                = [](PinSetupStruct pinStruct) {
        VI.Force(pinStruct.pins, VI_FORCE_I, 0_A, 5_mA, 2.5_V);
        LevelsPinGroupSupport(pinStruct.pins, "Level_ForceCurrentDefaultAndVclampMax46V");
    };
    auto ForceCurrentDefaultAndVclampMax46V_1_5_Presetup = [](PinSetupStruct pinStruct) {
        VI.Force(pinStruct.pins, VI_FORCE_I, 0_A, 5_mA, 46_V, -2.5_V);
        LevelsPinGroupSupport(pinStruct.pins, "Level_ForceCurrentDefault");
    };
    auto ForceCurrentDefault_1_6_Presetup                = [](PinSetupStruct pinStruct) {
        VI.Force(pinStruct.pins, VI_FORCE_I, 0_A, 5_mA, 2.5_V);
        LevelsPinGroupSupport(pinStruct.pins, "Level_ForceCurrentDefaultAndVclamps1_5V");
    };
    auto ForceCurrentDefaultAndVclamps1_5V_1_7_Presetup  = [](PinSetupStruct pinStruct) {
        VI.Force(pinStruct.pins, VI_FORCE_I, 0_A, 5_mA, 1.5_V);
        LevelsPinGroupSupport(pinStruct.pins, "Level_ForceCurrentDefaultAndVclampMax1_5V");
    };
    auto Force_1_8_Presetup                             = [](PinSetupStruct pinStruct) {
        VI.SetClampsI(pinStruct.pins, 0.0_A);
        VI.SetMeasureIRange(pinStruct.pins, 5_mA);
        VI.Force(pinStruct.pins, VI_FORCE_V, 1.5_V, 2.5_V, 0.5_A, 50_mA, -50_mA, UTL_VOID);
        VI.SetClampsI(pinStruct.pins, 0.0_A);
        VI.ForceV(pinStruct.pins, VI_FORCE_V, 0.0_V);
        VI.SetMeasureVRange(pinStruct.pins, 100_V); // Force3_8 will set the vclamps up to -45V, 100V; in FI, voltmeter mode or gate off Hiz, the vclamps should be within mvrange, otherwise an error with be reported
        LevelsPinGroupSupport(pinStruct.pins, "Level_Force1_8");
    };

    // auto ForceVoltageDefault                  = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_V, 0V, 2.5V, 5mA); };
    auto ForceVoltageDefaultAndMVRng2_5V         = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_V, 0_V, 2.5_V, 5_mA);
                                                                             VI.SetMeasureVRange(pinStruct.pins, 2.5_V); }; // in FI, voltmeter mode or gate off Hiz, the vclamps should be within mvrange, otherwise an error with be reported
    auto ForceVoltageDefaultAndMVRng50V          = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_V, 0_V, 2.5_V, 5_mA);
                                                                             VI.SetMeasureVRange(pinStruct.pins, 50_V); };  // in FI, voltmeter mode or gate off Hiz, the vclamps should be within mvrange, otherwise an error with be reported
    auto LevelForceVoltageDefault                = [](PinSetupStruct pinStruct) { UnitTestSetupObjects setupObjects("Level_ForceVoltageDefault"); };
    // auto ForceVoltageDefaultAndMIRng5mA       = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_V, 0V, 2.5V, 5mA, 5mA, -5mA, UTL_VOID); };
    auto LevelForceVoltageDefaultAndMIRng5mA     = [](PinSetupStruct pinStruct) { UnitTestSetupObjects setupObjects("Level_ForceVoltageDefaultAndMIRng5mA"); };
    // auto ForceVoltageDefaultAndMIRng50mA      = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_V, 0V, 2.5V, 50mA, 5mA, -5mA, UTL_VOID); };
    auto LevelForceVoltageDefaultAndMIRng50mA    = [](PinSetupStruct pinStruct) { UnitTestSetupObjects setupObjects("Level_ForceVoltageDefaultAndMIRng50mA"); };
    // auto ForceVoltageDefaultAndIclampMax0A    = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_V, 0V, 2.5V, 0A, -5mA); };
    auto LevelForceVoltageDefaultAndIclampMax0A  = [](PinSetupStruct pinStruct) { UnitTestSetupObjects setupObjects("Level_ForceVoltageDefaultAndIclampMax0A"); };
    // auto ForceVoltageDefaultAndIclamps2_5mA   = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_V, 0V, 2.5V, 2.5mA); };
    auto LevelForceVoltageDefaultAndIclamps2_5mA = [](PinSetupStruct pinStruct) { UnitTestSetupObjects setupObjects("Level_ForceVoltageDefaultAndIclamps2_5mA"); };
    // auto ForceVoltageDefaultAndIclampMin0A    = [](PinSetupStruct pinStruct) { VI.Force(pinStruct.pins, VI_FORCE_V, 0V, 2.5V, 5mA, -0A); };
    auto LevelForceVoltageDefaultAndIclampMin0A  = [](PinSetupStruct pinStruct) { UnitTestSetupObjects setupObjects("Level_ForceVoltageDefaultAndIclampMin0A"); };

    auto ForceVoltageDefault_2_1_Presetup                = [](PinSetupStruct pinStruct) {
        VI.Force(pinStruct.pins, VI_FORCE_V, 0_V, 2.5_V, 5_mA);
        LevelsPinGroupSupport(pinStruct.pins, "Level_ForceVoltageDefault");
    };
    auto ForceVoltageDefaultAndMIRng5mA_2_2_Presetup     = [](PinSetupStruct pinStruct) {
        VI.Force(pinStruct.pins, VI_FORCE_V, 0_V, 2.5_V, 5_mA, 5_mA, -5_mA, UTL_VOID);
        LevelsPinGroupSupport(pinStruct.pins, "Level_ForceVoltageDefaultAndMIRng5mA");
    };
    auto ForceVoltageDefaultAndMIRng5mA_2_3_Presetup     = [](PinSetupStruct pinStruct) {
        VI.Force(pinStruct.pins, VI_FORCE_V, 0_V, 2.5_V, 5_mA, 5_mA, -5_mA, UTL_VOID);
        LevelsPinGroupSupport(pinStruct.pins, "Level_ForceVoltageDefaultAndMIRng50mA");
    };
    auto ForceVoltageDefaultAndMIRng5mA_2_4_Presetup     = [](PinSetupStruct pinStruct) {
        VI.Force(pinStruct.pins, VI_FORCE_V, 0_V, 2.5_V, 5_mA, 5_mA, -5_mA, UTL_VOID);
        LevelsPinGroupSupport(pinStruct.pins, "Level_ForceVoltageDefaultAndIclampMax0A");
    };
    auto ForceVoltageDefault_2_5_Presetup                = [](PinSetupStruct pinStruct) {
        VI.Force(pinStruct.pins, VI_FORCE_V, 0_V, 2.5_V, 5_mA);
        LevelsPinGroupSupport(pinStruct.pins, "Level_ForceVoltageDefaultAndIclamps2_5mA");
    };
    auto ForceVoltageDefault_2_6_Presetup                = [](PinSetupStruct pinStruct) {
        VI.Force(pinStruct.pins, VI_FORCE_V, 0_V, 2.5_V, 5_mA);
        LevelsPinGroupSupport(pinStruct.pins, "Level_ForceVoltageDefaultAndIclampMin0A");
    };
    auto ForceVoltageAndCurrentDefault_2_7_Presetup = [](PinSetupStruct pinStruct) {
        VI.Force(pinStruct.pins, VI_FORCE_V, 0_V, 2.5_V, 5_mA, 5_mA, -5_mA, UTL_VOID);
        VI.SetMeasureVRange(pinStruct.pins, 2.5_V);
        VI.Force(pinStruct.pins, VI_FORCE_I, 0_A, 5_mA, 2.5_V);
        LevelsPinGroupSupport(pinStruct.pins, "Level_ForceVoltageDefaultAndMIRng50mA");
    };
    auto ForceVoltageAndCurrentDefault_2_8_Presetup = [](PinSetupStruct pinStruct) {
        VI.Force(pinStruct.pins, VI_FORCE_V, 0_V, 2.5_V, 5_mA, 5_mA, -5_mA, UTL_VOID);
        VI.SetMeasureVRange(pinStruct.pins, 2.5_V);
        VI.Force(pinStruct.pins, VI_FORCE_I, 0_A, 5_mA, 2.5_V);
        LevelsPinGroupSupport(pinStruct.pins, "Level_ForceVoltageDefaultAndIclampMax0A");
    };
    auto ForceVoltageAndCurrentDefault_2_9_Presetup = [](PinSetupStruct pinStruct) {
        VI.Force(pinStruct.pins, VI_FORCE_V, 0_V, 2.5_V, 5_mA, 5_mA, -5_mA, UTL_VOID);
        VI.SetMeasureVRange(pinStruct.pins, 2.5_V);
        VI.Force(pinStruct.pins, VI_FORCE_I, 0_A, 5_mA, 2.5_V);
        LevelsPinGroupSupport(pinStruct.pins, "Level_ForceVoltageDefaultAndIclamps2_5mA");
    };
    auto ForceVoltageAndCurrentDefault_2_10_Presetup = [](PinSetupStruct pinStruct) {
        VI.Force(pinStruct.pins, VI_FORCE_V, 0_V, 2.5_V, 5_mA, 5_mA, -5_mA, UTL_VOID);
        VI.SetMeasureVRange(pinStruct.pins, 2.5_V);
        VI.Force(pinStruct.pins, VI_FORCE_I, 0_A, 5_mA, 2.5_V);
        LevelsPinGroupSupport(pinStruct.pins, "Level_ForceVoltageDefaultAndIclampMin0A");
    };

    // TC.MCL.1.x ========================================================================================================================
    // Same as TF.F.3.x except testing Levels Object to do the Force instead of the API.
    // TC.MCL.1.1, API: VI.Force, Port: A
    // Force FI No-Op #1: From default + gate on state + FI=0 in Irng 5mA; call VI.Force(pins, VI_FORCE_I, 0, 0.005, 2.5)
    ForceVoltageDefaultAndMVRng2_5V(pinStructForNonTest);
    StartTest("TC.MCL.1.1, Force FI -> No-Op #1", NonDiffPins, useFakeTime, LevelForceCurrentDefault, ForceCurrentDefault_1_1_Presetup);

    // TC.MCL.1.2, API: VI.Force, Port: A
    // Force FI No-Op #2: From default + gate on state + FI=0 in Irng 5mA; call VI.Force(pins, VI_FORCE_I, 0, 0.005, 100.0, 2.5, -2.5, UTL_VOID)
    ForceVoltageDefaultAndMVRng2_5V(pinStructForNonTest);
    StartTest("TC.MCL.1.2, Force FI -> No-Op #2", NonDiffPins, useFakeTime, LevelForceCurrentDefaultAndMVRng100V, ForceCurrentDefaultAndMVRng100V_1_2_Presetup);

    // TC.MCL.1.3, API: VI.Force, Port: A
    // Force FI only change MVrange: From default + gate on state + FI=0 in Irng 5mA; call VI.Force(pins, VI_FORCE_I, 0, 0.005, 2.5, 2.5, -2.5, UTL_VOID)
    ForceVoltageDefaultAndMVRng2_5V(pinStructForNonTest);
    StartTest("TC.MCL.1.3, Force FI -> MVrange only change", NonDiffPins, useFakeTime, LevelForceCurrentDefaultAndMVRng2_5V, ForceCurrentDefaultAndMVRng100V_1_3_Presetup);

    // TC.MCL.1.4, API: VI.Force, Port: A
    // Force FI only change VclampMax (increase to be > 45): From default + gate on state + FI=0 in Irng 5mA; call VI.Force(pins, VI_FORCE_I, 0, 0.005, 46, -2.5)
    // VCL_REF will be changed and Automatic Rails with this VclampMax change will cause RAIL_REF to become EN100 RailVmax RAIL_REF.POS changed and RailVmin unchanged.
    ForceVoltageDefaultAndMVRng50V(pinStructForNonTest);
    StartTest("TC.MCL.1.4, Force FI -> VclampMax only change(increase)", NonDiffPins, useFakeTime, LevelForceCurrentDefaultAndVclampMax46V, ForceCurrentDefault_1_4_Presetup);

    // TC.MCL.1.5, API: VI.Force, Port: A
    // Force FI only change VclampMax (decrease to be < 45): From default + gate on state + VI.Force(pins, VI_FORCE_I, 0, 0.005, 46, -2.5); call VI.Force(pins, VI_FORCE_I, 0, 0.005, 2.5, -2.5)
    // VCL_REF will be changed and Automatic Rails with this VclampMax change will cause RAIL_REF to become EN100 disabled, RailVmax RAIL_REF.POS changed and RailVmin unchanged.
    ForceVoltageDefaultAndMVRng50V(pinStructForNonTest);
    StartTest("TC.MCL.1.5, Force FI -> VclampMax only change(decrease)", NonDiffPins, useFakeTime, LevelForceCurrentDefault, ForceCurrentDefaultAndVclampMax46V_1_5_Presetup);

    // TC.MCL.1.6, API: VI.Force, Port: A
    // Force FI only change both Vclamps: From default + gate on state + FI=0 in Irng 5mA; call VI.Force(pins, VI_FORCE_I, 0, 0.005, 1.5)
    // VCL_REF will be changed and Automatic Rails with this VclampMax and VclampMin change will cause RAIL_REF EN100 unchanged, RailVmax RAIL_REF.POS changed and RailVmin RAIL_REF.NEG changed.
    ForceVoltageDefaultAndMVRng2_5V(pinStructForNonTest);
    StartTest("TC.MCL.1.6, Force FI -> both Vclamps change", NonDiffPins, useFakeTime, LevelForceCurrentDefaultAndVclamps1_5V, ForceCurrentDefault_1_6_Presetup);

    // TC.MCL.1.7, API: VI.Force, Port: A
    // Force FI only change VclampMin: From default + gate on state + VI.Force(pins, VI_FORCE_I, 0, 0.005, 1.5); call VI.Force(pins, VI_FORCE_I, 0, 0.005, 1.5, -2.5)
    // VCL_REF will be changed and Automatic Rails with this VclampMax and VclampMin change will cause RAIL_REF EN100 unchanged, RailVmax RAIL_REF.POS unchanged and RailVmin RAIL_REF.NEG changed.
    ForceVoltageDefaultAndMVRng2_5V(pinStructForNonTest);
    StartTest("TC.MCL.1.7, Force FI -> VclampMin only change", NonDiffPins, useFakeTime, LevelForceCurrentDefaultAndVclampMax1_5V, ForceCurrentDefaultAndVclamps1_5V_1_7_Presetup);

    // TC.MCL.1.8, API: VI.Force, Port: A
    // Force FI downgrade Irng: From default + gate on + preSetup shown in cell note; do testSetup shown in cell note.
    // VCL_REF will be changed and Automatic Rails with this VclampMax and VclampMin change will cause RAIL_REF EN100 unchanged, RailVmax RAIL_REF.POS unchanged and RailVmin RAIL_REF.NEG changed.
    ForceVoltageDefaultAndMVRng2_5V(pinStructForNonTest);
    StartTest("TC.MCL.1.8, Force FI -> Downgrade Irng", NonDiffPins, useFakeTime, LevelForce_1_8, Force_1_8_Presetup);

    // TC.MCL.2.x ========================================================================================================================
    // Same as TF.F.4.x except testing Levels Object to do the Force instead of the API.
    // TC.MCL.2.1, API: VI.Force, Port: A
    // Force FV No-Op #1: From default + gate on state + SetMeasureVrange=1.25; call VI.Force(pins, VI_FORCE_V, 0, 2.5, 0.005)
    StartTest("TC.MCL.2.1, Force FV -> No-Op #1", NonDiffPins, useFakeTime, LevelForceVoltageDefault, ForceVoltageDefault_2_1_Presetup);

    // TC.MCL.2.2, API: VI.Force, Port: A
    // Force FV No-Op #2: From default + gate on state + SetMeasureVrange=1.25; call VI.Force(pins, VI_FORCE_V, 0, 2.5, 0.005, 0.005, -0.005, UTL_VOID)
    StartTest("TC.MCL.2.2, Force FV -> No-Op #2", NonDiffPins, useFakeTime, LevelForceVoltageDefaultAndMIRng5mA, ForceVoltageDefaultAndMIRng5mA_2_2_Presetup);

    // TC.MCL.2.3, API: VI.Force, Port: A
    // Force FV only change MIrange: From default + gate on state + SetMeasureVrange=1.25; call VI.Force(pins, VI_FORCE_V, 0, 2.5, 0.050, 0.005, -0.005, UTL_VOID)
    StartTest("TC.MCL.2.3, Force FV -> MIrange only change", NonDiffPins, useFakeTime, LevelForceVoltageDefaultAndMIRng50mA, ForceVoltageDefaultAndMIRng5mA_2_3_Presetup);

    // TC.MCL.2.4, API: VI.Force, Port: A
    // Force FV only change IclampMax: From default + gate on state + SetMeasureVrange=1.25; call VI.Force(pins, VI_FORCE_V, 0, 2.5, 0, -0.005)
    StartTest("TC.MCL.2.4, Force FV -> IclampMax only change", NonDiffPins, useFakeTime, LevelForceVoltageDefaultAndIclampMax0A, ForceVoltageDefaultAndMIRng5mA_2_4_Presetup);

    // TC.MCL.2.5, API: VI.Force, Port: A
    // Force FV only change both Iclamps: From default + gate on state + SetMeasureVrange=1.25; call VI.Force(pins, VI_FORCE_V, 0, 2.5, 0.0025)
    StartTest("TC.MCL.2.5, Force FV -> both Iclamps change", NonDiffPins, useFakeTime, LevelForceVoltageDefaultAndIclamps2_5mA, ForceVoltageDefault_2_5_Presetup);

    // TC.MCL.2.6, API: VI.Force, Port: A
    // Force FV only change IclampMin: From default + gate on state + SetMeasureVrange=1.25; call VI.Force(pins, VI_FORCE_V, 0, 2.5, 0.005, 0)
    StartTest("TC.MCL.2.6, Force FV -> IclampMin only change", NonDiffPins, useFakeTime, LevelForceVoltageDefaultAndIclampMin0A, ForceVoltageDefault_2_6_Presetup);

    // TC.MCL.2.7, API: VI.Force, Port: A
    // Force FI to FV & only change MIrange: From default + gate on state + FI=0 in Irng 5mA + SetMeasureVrange=1.25; call VI.Force(pins, VI_FORCE_V, 0, 2.5, 0.050, 0.005, -0.005, UTL_VOID)
    StartTest("TC.MCL.2.7, Force FI -> FV & MIrange only change", NonDiffPins, useFakeTime, LevelForceVoltageDefaultAndMIRng50mA, ForceVoltageAndCurrentDefault_2_7_Presetup);

    // TC.MCL.2.8, API: VI.Force, Port: A
    // Force FI to FV & only change IclampMax: From default + gate on state + FI=0 in Irng 5mA + SetMeasureVrange=1.25; call VI.Force(pins, VI_FORCE_V, 0, 2.5, 0, -0.005)
    StartTest("TC.MCL.2.8, Force FI -> FV & IclampMax only change", NonDiffPins, useFakeTime, LevelForceVoltageDefaultAndIclampMax0A, ForceVoltageAndCurrentDefault_2_8_Presetup);

    // TC.MCL.2.9, API: VI.Force, Port: A
    // Force FI to FV & only change both Iclamps: From default + gate on state + FI=0 in Irng 5mA + SetMeasureVrange=1.25; call VI.Force(pins, VI_FORCE_V, 0, 2.5, 0.0025)
    StartTest("TC.MCL.2.9, Force FI -> FV & both Iclamps change", NonDiffPins, useFakeTime, LevelForceVoltageDefaultAndIclamps2_5mA, ForceVoltageAndCurrentDefault_2_9_Presetup);

    // TC.MCL.2.10, API: VI.Force, Port: A
    // Force FI to FV & only change IclampMin: From default + gate on state + FI=0 in Irng 5mA + SetMeasureVrange=1.25; call VI.Force(pins, VI_FORCE_V, 0, 2.5, 0.005, 0)
    StartTest("TC.MCL.2.10, Force FI -> FV & IclampMin only change", NonDiffPins, useFakeTime, LevelForceVoltageDefaultAndIclampMin0A, ForceVoltageAndCurrentDefault_2_10_Presetup);

    // restore to default state
    VI.SetMeasureVRange(testPins, VI100_DEF_CLAMPV_MAX);
    VI.Force(testPins, VI_FORCE_I, VI100_DEF_FORCEI, VI100_DEF_FORCE_IRANGE, VI100_DEF_CLAMPV_MAX, VI100_DEF_CLAMPV_MIN);
    VI.Force(testPins, VI_FORCE_V, VI100_DEF_FORCEV, VI100_DEF_FORCE_VRANGE, VI100_DEF_CLAMPI_MAX, VI100_DEF_CLAMPI_MIN);
    VI.SetMeasureVRange(testPins, VI100_DEF_MEASURE_VRANGE);
    VI.SetRailsV(testPins, VI100_DEF_RAIL_VMAX, VI100_DEF_RAIL_VMIN);
    VI.EnableAutomaticRails(testPins);
    VI.Gate(testPins, VI_GATE_OFF_LOZ);
}

TEST(SysConnect)
{
    PrintTestName();
    PrintTestHeaderInformation();

    if (doNotRunHUT) {
        std::cout << "Skipping HUT run" << std::endl;
        return;
    }

    bool useFakeTime(false);

    const Sites savedSites = ActiveSites;
    RunTime.SetActiveSites(SITE_1); // SYS.Connect() scenarios are only support a single resource for VI100 and DMM pin

    auto SysDisconnect        = [](PinSetupStruct pinStruct){ SYS.Disconnect(pinStruct.pins[0], pinStruct.dmmPins); };
    auto SysDisconnectAll     = [](PinSetupStruct pinStruct){ SYS.DisconnectAll(); };
    auto SysGetConnectState   = [](PinSetupStruct pinStruct){ SYS.GetConnectState(pinStruct.dmmPins); };
    auto SysConnectSE = [](PinSetupStruct pinStruct){
        SYS.Connect(pinStruct.pins[0], SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_SE,
                    pinStruct.dmmPins, SYS_PATH_INSTRUMENT        , SYS_DMM_MODE_MEASURE_V);
    };
    auto SysConnectDiffHigh = [](PinSetupStruct pinStruct){
        SYS.Connect(pinStruct.pins[0], SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_DIFF_HIGH ,
                    pinStruct.dmmPins, SYS_PATH_INSTRUMENT        , SYS_DMM_MODE_MEASURE_V, pinStruct.refPins[0]);
    };
    auto SysConnectDiffCmeHigh = [](PinSetupStruct pinStruct){
        SYS.Connect(pinStruct.pins[0], SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_DIFF_CME_HIGH,
                    pinStruct.dmmPins, SYS_PATH_INSTRUMENT        , SYS_DMM_MODE_MEASURE_V, pinStruct.pins[0]);
    };
    const PinML pin02("pin02");
    const PinML pin03("pin03");
    auto SysConnectDiffHigh_ch2_3 = [&pin02, &pin03](PinSetupStruct pinStruct){
        SYS.Connect(pin02            , SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_DIFF_HIGH ,
                    pinStruct.dmmPins, SYS_PATH_INSTRUMENT        , SYS_DMM_MODE_MEASURE_V, pin03);
    };

    StartTest("TC.SYS.1.1, Disconnect() -> No-Op #1", VDiffWithDmmPins, useFakeTime, SysDisconnect);
    StartTest("TC.SYS.1.2, DisconnectAll -> No-Op #2", VDiffWithDmmPins, useFakeTime, SysDisconnectAll);
    StartTest("TC.SYS.1.3, GetConnectState when nothing is connected", VDiffWithDmmPins, useFakeTime, SysGetConnectState);
    StartTest("TC.SYS.1.4, DMM disconnected to connected VI100 SE", VDiffWithDmmPins, useFakeTime, SysConnectSE, SysDisconnect);
    StartTest("TC.SYS.1.5, Disconnect from SE", VDiffWithDmmPins, useFakeTime, SysDisconnect, SysConnectSE);
    StartTest("TC.SYS.1.6, DMM disconnected to connected VI100 Diff High", VDiffWithDmmPins, useFakeTime, SysConnectDiffHigh, SysDisconnect);
    StartTest("TC.SYS.1.7, Disconnect from Diff High", VDiffWithDmmPins, useFakeTime, SysDisconnect, SysConnectDiffHigh);
    StartTest("TC.SYS.1.8, DMM disconnected to connected VI100 Diff CME High", VDiffWithDmmPins, useFakeTime, SysConnectDiffCmeHigh, SysDisconnect);
    StartTest("TC.SYS.1.9, Disconnect from Diff CME High", VDiffWithDmmPins, useFakeTime, SysDisconnect, SysConnectDiffCmeHigh);
    StartTest("TC.SYS.1.10, DMM connected VI100 SE to connected VI100 Diff CME High", VDiffWithDmmPins, useFakeTime, SysConnectDiffCmeHigh, SysConnectSE);
    StartTest("TC.SYS.1.11, DMM connected VI100 Diff CME High to connected VI100 Diff High", VDiffWithDmmPins, useFakeTime, SysConnectDiffHigh, SysConnectDiffCmeHigh);
    StartTest("TC.SYS.1.12, DMM connected VI100 Diff High to connected VI100 SE", VDiffWithDmmPins, useFakeTime, SysConnectSE, SysConnectDiffHigh);
    StartTest("TC.SYS.1.13, DMM connected VI100 SE to connected VI100 Diff High", VDiffWithDmmPins, useFakeTime, SysConnectDiffHigh, SysConnectSE);
    StartTest("TC.SYS.1.14, DMM connected VI100 Diff High to connected VI100 Diff High -> No-Op #3", VDiffWithDmmPins, useFakeTime, SysConnectDiffHigh);
    StartTest("TC.SYS.1.15, DMM connected VI100 Diff High Ch1:2 to connected VI100 Diff High Ch2:3", VDiffWithDmmPins, useFakeTime, SysConnectDiffHigh_ch2_3, SysConnectDiffHigh);
    StartTest("TC.SYS.1.16, GetConnectState when connected VI100 Diff High", VDiffWithDmmPins, useFakeTime, SysGetConnectState);
    SYS.DisconnectAll();

    RunTime.SetActiveSites(savedSites);
}

TEST(FocusCalibration)
{
    PrintTestName();
    PrintTestHeaderInformation();

    if (doNotRunHUT) {
        std::cout << "Skipping HUT run" << std::endl;
        return;
    }

    bool useFakeTime(false);
    PinML testMVDPins;
    PinML testMVDRefPins;
    GetPinsFromStrategy(VDiffWithDmmPins, testMVDPins, testMVDRefPins);
    PinML allPins(testMVDPins + testMVDRefPins);
    const PinM dmmPin("dmm_pin1");
    dmmPin.Valid();

    // general pre-setup
    VI.SetAccuracy(allPins, VI_ACCURACY_LOW);
    VI.SetBandwidth(allPins, 80e3);
    VI.Gate(allPins, VI_GATE_ON);
    VI.Wait(allPins);

    // CalCxt names for TC.FC.1, TC.FC.2, and TC.FC.3
    StringS alreadyCalCxt_3V("alreadyCalCxt_3V");
    StringS alreadyCalCxt_4V("alreadyCalCxt_4V");

    // The number of test pins are incrementally added during the loop in StartTest,
    // so that the calibration context can't keep the same. They needs to be defined before each test and then after, needs to be deleted.
    auto DefineAndFirstCalCxt4V = [&alreadyCalCxt_4V](PinSetupStruct pinStruct){
        static PinML lastPinML;
        if (pinStruct.pins != lastPinML) {
            lastPinML = pinStruct.pins;
            if (VI.IsCalibrationValid(alreadyCalCxt_4V)) {
                VI.DeleteCalibration(alreadyCalCxt_4V);
            }
            VI.DefineCalibration(alreadyCalCxt_4V, pinStruct.dmmPins[0]);
            VI.AddCalibrationRow(alreadyCalCxt_4V, pinStruct.pins, pinStruct.refPins, VI_CALIBRATION_MODE_MVD, 3.98, 4.02);
            VI.AddCalibrationRow(alreadyCalCxt_4V, pinStruct.pins,                    VI_CALIBRATION_MODE_FV,  3.98, 4.02);
            VI.AddCalibrationRow(alreadyCalCxt_4V, pinStruct.pins,                    VI_CALIBRATION_MODE_MV,  3.98, 4.02);
            VI.EndCalibration(alreadyCalCxt_4V);
        }
        VI.SetActiveCalibration(alreadyCalCxt_4V);
    };
    auto SwitchToCalCxt3VBeforeSwitchingBackToCalCxt4V = [DefineAndFirstCalCxt4V, &alreadyCalCxt_3V, &alreadyCalCxt_4V](PinSetupStruct pinStruct){
        DefineAndFirstCalCxt4V(pinStruct);

        static PinML lastPinML;
        if (pinStruct.pins != lastPinML) {
            lastPinML = pinStruct.pins;
            if (VI.IsCalibrationValid(alreadyCalCxt_3V)) {
                VI.DeleteCalibration(alreadyCalCxt_3V);
            }
            VI.DefineCalibration(alreadyCalCxt_3V, pinStruct.dmmPins[0]);
            VI.AddCalibrationRow(alreadyCalCxt_3V, pinStruct.pins, pinStruct.refPins, VI_CALIBRATION_MODE_MVD, 2.98, 3.02);
            VI.AddCalibrationRow(alreadyCalCxt_3V, pinStruct.pins,                    VI_CALIBRATION_MODE_FV,  2.98, 3.02);
            VI.AddCalibrationRow(alreadyCalCxt_3V, pinStruct.pins,                    VI_CALIBRATION_MODE_MV,  2.98, 3.02);
            VI.EndCalibration(alreadyCalCxt_3V);
        }

        VI.ForceV(pinStruct.pins, 3.0);
        VI.Wait(pinStruct.pins);
        VI.SetActiveCalibration(alreadyCalCxt_3V, VI_CALIBRATION_CHECK_AND_EXECUTE);
        VI.ForceV(pinStruct.pins, 4.0);
        VI.Wait(pinStruct.pins);
    };
    auto CalCheck = [](PinSetupStruct& pinStruct, const StringS& calCxt){
        VI.SetActiveCalibration(calCxt, VI_CALIBRATION_CHECK);
    };
    auto CalExecute = [](PinSetupStruct& pinStruct, const StringS& calCxt){
        VI.SetActiveCalibration(calCxt, VI_CALIBRATION_EXECUTE);
    };
    auto CalCheckAndExecute = [](PinSetupStruct& pinStruct, const StringS& calCxt){
        VI.SetActiveCalibration(calCxt, VI_CALIBRATION_CHECK_AND_EXECUTE);
    };
    auto DeleteCalCxt = [](PinSetupStruct& pinStruct, const StringS& calCxt){
        VI.DeleteCalibration(calCxt);
    };

    // pre-setup for alreadyCalCxt_4V
    VI.ForceV(testMVDPins, 4.0);
    VI.Wait(allPins);

    StartTest("TC.FC.1, Already cal'ed Check -> no cal performed", VDiffWithDmmPins, useFakeTime,
        [&CalCheck, &alreadyCalCxt_4V](PinSetupStruct pinStruct){ CalCheck(pinStruct, alreadyCalCxt_4V); },
        DefineAndFirstCalCxt4V);
    StartTest("TC.FC.2, Already cal'ed Check&Execute -> no cal performed", VDiffWithDmmPins, useFakeTime,
        [&CalCheckAndExecute, &alreadyCalCxt_4V](PinSetupStruct pinStruct){ CalCheckAndExecute(pinStruct, alreadyCalCxt_4V); },
        DefineAndFirstCalCxt4V);
    StartTest("TC.FC.3, Switch between 2 cal'ed calCxt, Check&Execute -> no cal performed", VDiffWithDmmPins, useFakeTime,
        [&CalCheckAndExecute, &alreadyCalCxt_4V](PinSetupStruct pinStruct){ CalCheckAndExecute(pinStruct, alreadyCalCxt_4V); },
        SwitchToCalCxt3VBeforeSwitchingBackToCalCxt4V);

    // need to delete the context the last test left
    VI.DeleteCalibration(alreadyCalCxt_3V);
    VI.DeleteCalibration(alreadyCalCxt_4V);

    //
    StringS cxtMVD("cxtMVD");
    StringS cxtFV("cxtFV");
    StringS cxtMV("cxtMV");
    auto DefineCalCxtMVD = [&cxtMVD](PinSetupStruct pinStruct){
        VI.DefineCalibration(cxtMVD, pinStruct.dmmPins[0]);
        VI.AddCalibrationRow(cxtMVD, pinStruct.pins, pinStruct.refPins, VI_CALIBRATION_MODE_MVD, 3.98, 4.02);
        VI.EndCalibration(cxtMVD);
    };
    auto DefineCalCxtFV = [&cxtFV](PinSetupStruct pinStruct){
        VI.DefineCalibration(cxtFV, pinStruct.dmmPins[0]);
        VI.AddCalibrationRow(cxtFV, pinStruct.pins, VI_CALIBRATION_MODE_FV, 3.98, 4.02);
        VI.EndCalibration(cxtFV);
    };
    auto DefineCalCxtMV = [&cxtMV](PinSetupStruct pinStruct){
        VI.DefineCalibration(cxtMV, pinStruct.dmmPins[0]);
        VI.AddCalibrationRow(cxtMV, pinStruct.pins, VI_CALIBRATION_MODE_MV, 3.98, 4.02);
        VI.EndCalibration(cxtMV);
    };

    // pre-setup for cxtMVD, cxtFV, and cxtMV
    VI.ForceV(testMVDPins, 4.0);
    VI.Wait(allPins);

    // StartTest runs the test scenario many time.
    // So that, to perform the 1st cal every time, the cal-context needs to be defined and then deleted every time.
    StartTest("TC.FC.4, MVD 1st cal Execute -> cal", VDiffWithDmmPins, useFakeTime,
        [&CalExecute, &cxtMVD](PinSetupStruct pinStruct){ CalExecute(pinStruct, cxtMVD); },
        DefineCalCxtMVD,
        [&DeleteCalCxt, &cxtMVD](PinSetupStruct pinStruct){ DeleteCalCxt(pinStruct, cxtMVD); });
    StartTest("TC.FC.5, MVD 1st cal Check&Execute -> cal", VDiffWithDmmPins, useFakeTime,
        [&CalCheckAndExecute, &cxtMVD](PinSetupStruct pinStruct){ CalCheckAndExecute(pinStruct, cxtMVD); },
        DefineCalCxtMVD,
        [&DeleteCalCxt, &cxtMVD](PinSetupStruct pinStruct){ DeleteCalCxt(pinStruct, cxtMVD); });

    StartTest("TC.FC.6, FV 1st cal Execute -> cal", VDiffWithDmmPins, useFakeTime,
        [&CalExecute, &cxtFV](PinSetupStruct pinStruct){ CalExecute(pinStruct, cxtFV); },
        DefineCalCxtFV,
        [&DeleteCalCxt, &cxtFV](PinSetupStruct pinStruct){ DeleteCalCxt(pinStruct, cxtFV); });
    StartTest("TC.FC.7, FV 1st cal Check&Execute -> cal", VDiffWithDmmPins, useFakeTime,
        [&CalCheckAndExecute, &cxtFV](PinSetupStruct pinStruct){ CalCheckAndExecute(pinStruct, cxtFV); },
        DefineCalCxtFV,
        [&DeleteCalCxt, &cxtFV](PinSetupStruct pinStruct){ DeleteCalCxt(pinStruct, cxtFV); });

    StartTest("TC.FC.8, MV 1st cal Execute -> cal", VDiffWithDmmPins, useFakeTime,
        [&CalExecute, &cxtMV](PinSetupStruct pinStruct){ CalExecute(pinStruct, cxtMV); },
        DefineCalCxtMV,
        [&DeleteCalCxt, &cxtMV](PinSetupStruct pinStruct){ DeleteCalCxt(pinStruct, cxtMV); });
    StartTest("TC.FC.9, MV 1st cal Check&Execute -> cal", VDiffWithDmmPins, useFakeTime,
        [&CalCheckAndExecute, &cxtMV](PinSetupStruct pinStruct){ CalCheckAndExecute(pinStruct, cxtMV); },
        DefineCalCxtMV,
        [&DeleteCalCxt, &cxtMV](PinSetupStruct pinStruct){ DeleteCalCxt(pinStruct, cxtMV); });

    // Define cxtMVDTrigOnDeviation, cxtFVTrigOnDeviation, cxtMVTrigOnDeviation
    StringS cxtMVDTrigOnDev("cxtMVDTrigOnDeviation");
    StringS cxtFVTrigOnDev("cxtFVTrigOnDeviation");
    StringS cxtMVTrigOnDev("cxtMVTrigOnDeviation");
    // The number of test pins are incrementally added during the loop in StartTest,
    // so that the calibration context can't keep the same. They needs to be defined before each test and then after, needs to be deleted.
    auto DefineAndFirstCalCxtMVDTrigOnDev = [&cxtMVDTrigOnDev](PinSetupStruct pinStruct){
        static PinML lastPinML;
        if (pinStruct.pins != lastPinML) {
            lastPinML = pinStruct.pins;
            if (VI.IsCalibrationValid(cxtMVDTrigOnDev)) {
                VI.DeleteCalibration(cxtMVDTrigOnDev);
            }
            VI.DefineCalibration(cxtMVDTrigOnDev, pinStruct.dmmPins[0]);
            // to measure the FAIL time, the deviation needs to be very small
            VI.AddCalibrationRow(cxtMVDTrigOnDev, pinStruct.pins, pinStruct.refPins, VI_CALIBRATION_MODE_MVD, 3.98, 4.02, UTL_VOID, UTL_VOID, UTL_VOID, 1e-9);
            VI.EndCalibration(cxtMVDTrigOnDev);
        }
        VI.SetActiveCalibration(cxtMVDTrigOnDev);
    };
    auto DefineAndFirstCalCxtFVTrigOnDev = [&cxtFVTrigOnDev](PinSetupStruct pinStruct){
        static PinML lastPinML;
        if (pinStruct.pins != lastPinML) {
            lastPinML = pinStruct.pins;
            if (VI.IsCalibrationValid(cxtFVTrigOnDev)) {
                VI.DeleteCalibration(cxtFVTrigOnDev);
            }
            VI.DefineCalibration(cxtFVTrigOnDev, pinStruct.dmmPins[0]);
            // to measure the FAIL time, the deviation needs to be very small
            VI.AddCalibrationRow(cxtFVTrigOnDev, pinStruct.pins, VI_CALIBRATION_MODE_FV, 3.98, 4.02, UTL_VOID, UTL_VOID, UTL_VOID, 1e-9);
            VI.EndCalibration(cxtFVTrigOnDev);
        }
        VI.SetActiveCalibration(cxtFVTrigOnDev);
    };
    auto DefineAndFirstCalCxtMVTrigOnDev = [&cxtMVTrigOnDev](PinSetupStruct pinStruct){
        static PinML lastPinML;
        if (pinStruct.pins != lastPinML) {
            lastPinML = pinStruct.pins;
            if (VI.IsCalibrationValid(cxtMVTrigOnDev)) {
                VI.DeleteCalibration(cxtMVTrigOnDev);
            }
            VI.DefineCalibration(cxtMVTrigOnDev, pinStruct.dmmPins[0]);
            // to measure the FAIL time, the deviation needs to be very small
            VI.AddCalibrationRow(cxtMVTrigOnDev, pinStruct.pins, VI_CALIBRATION_MODE_MV, 3.98, 4.02, UTL_VOID, UTL_VOID, UTL_VOID, 1e-9);
            VI.EndCalibration(cxtMVTrigOnDev);
        }
        VI.SetActiveCalibration(cxtMVTrigOnDev);
    };

    StartTest("TC.FC.10, MVD cal'ed; Check failed with trigOnDeviation -> check", VDiffWithDmmPins, useFakeTime,
        [&CalCheck, &cxtMVDTrigOnDev](PinSetupStruct pinStruct){ CalCheck(pinStruct, cxtMVDTrigOnDev); },
        DefineAndFirstCalCxtMVDTrigOnDev);
    StartTest("TC.FC.11, MVD cal'ed; Check&Execute failed with trigOnDeviation -> recal", VDiffWithDmmPins, useFakeTime,
        [&CalCheckAndExecute, &cxtMVDTrigOnDev](PinSetupStruct pinStruct){ CalCheckAndExecute(pinStruct, cxtMVDTrigOnDev); },
        DefineAndFirstCalCxtMVDTrigOnDev);

    StartTest("TC.FC.12, FV cal'ed; Check failed with trigOnDeviation -> check", VDiffWithDmmPins, useFakeTime,
        [&CalCheck, &cxtFVTrigOnDev](PinSetupStruct pinStruct){ CalCheck(pinStruct, cxtFVTrigOnDev); },
        DefineAndFirstCalCxtFVTrigOnDev);
    StartTest("TC.FC.13, FV cal'ed; Check&Execute failed with trigOnDeviation -> recal", VDiffWithDmmPins, useFakeTime,
        [&CalCheckAndExecute, &cxtFVTrigOnDev](PinSetupStruct pinStruct){ CalCheckAndExecute(pinStruct, cxtFVTrigOnDev); },
        DefineAndFirstCalCxtFVTrigOnDev);

    StartTest("TC.FC.14, MV cal'ed; Check failed with trigOnDeviation -> check", VDiffWithDmmPins, useFakeTime,
        [&CalCheck, &cxtMVTrigOnDev](PinSetupStruct pinStruct){ CalCheck(pinStruct, cxtMVTrigOnDev); },
        DefineAndFirstCalCxtMVTrigOnDev);
    StartTest("TC.FC.15, MV cal'ed; Check&Execute failed with trigOnDeviation -> recal", VDiffWithDmmPins, useFakeTime,
        [&CalCheckAndExecute, &cxtMVTrigOnDev](PinSetupStruct pinStruct){ CalCheckAndExecute(pinStruct, cxtMVTrigOnDev); },
        DefineAndFirstCalCxtMVTrigOnDev);

    // need to delete the context the last test left
    VI.DeleteCalibration(cxtMVDTrigOnDev);
    VI.DeleteCalibration(cxtFVTrigOnDev);
    VI.DeleteCalibration(cxtMVTrigOnDev);

    // Define cxtMVDTrigOnExp, cxtFVTrigOnExp, cxtMVTrigOnExp
    StringS cxtMVDTrigOnExp("cxtMVDTrigOnExp");
    StringS cxtFVTrigOnExp("cxtFVTrigOnExp");
    StringS cxtMVTrigOnExp("cxtMVTrigOnExp");
    // The number of test pins are incrementally added during the loop in StartTest,
    // so that the calibration context can't keep the same. They needs to be defined before each test and then after, needs to be deleted.
    auto DefineAndFirstCalCxtMVDTrigOnExp = [&cxtMVDTrigOnExp](PinSetupStruct pinStruct){
        static PinML lastPinML;
        if (pinStruct.pins != lastPinML) {
            lastPinML = pinStruct.pins;
            if (VI.IsCalibrationValid(cxtMVDTrigOnExp)) {
                VI.DeleteCalibration(cxtMVDTrigOnExp);
            }
            VI.DefineCalibration(cxtMVDTrigOnExp, pinStruct.dmmPins[0]);
            VI.AddCalibrationRow(cxtMVDTrigOnExp, pinStruct.pins, pinStruct.refPins, VI_CALIBRATION_MODE_MVD, 3.98, 4.02, UTL_VOID, UTL_VOID, 1, UTL_VOID);
            VI.EndCalibration(cxtMVDTrigOnExp);
        }
        VI.SetActiveCalibration(cxtMVDTrigOnExp);
        sleep(2);
    };
    auto DefineAndFirstCalCxtFVTrigOnExp = [&cxtFVTrigOnExp](PinSetupStruct pinStruct){
        static PinML lastPinML;
        if (pinStruct.pins != lastPinML) {
            lastPinML = pinStruct.pins;
            if (VI.IsCalibrationValid(cxtFVTrigOnExp)) {
                VI.DeleteCalibration(cxtFVTrigOnExp);
            }
            VI.DefineCalibration(cxtFVTrigOnExp, pinStruct.dmmPins[0]);
            VI.AddCalibrationRow(cxtFVTrigOnExp, pinStruct.pins, VI_CALIBRATION_MODE_FV, 3.98, 4.02, UTL_VOID, UTL_VOID, 1, UTL_VOID);
            VI.EndCalibration(cxtFVTrigOnExp);
        }
        VI.SetActiveCalibration(cxtFVTrigOnExp);
        sleep(2);
    };
    auto DefineAndFirstCalCxtMVTrigOnExp = [&cxtMVTrigOnExp](PinSetupStruct pinStruct){
        static PinML lastPinML;
        if (pinStruct.pins != lastPinML) {
            lastPinML = pinStruct.pins;
            if (VI.IsCalibrationValid(cxtMVTrigOnExp)) {
                VI.DeleteCalibration(cxtMVTrigOnExp);
            }
            VI.DefineCalibration(cxtMVTrigOnExp, pinStruct.dmmPins[0]);
            VI.AddCalibrationRow(cxtMVTrigOnExp, pinStruct.pins, VI_CALIBRATION_MODE_MV, 3.98, 4.02, UTL_VOID, UTL_VOID, 1, UTL_VOID);
            VI.EndCalibration(cxtMVTrigOnExp);
        }
        VI.SetActiveCalibration(cxtMVTrigOnExp);
        sleep(2);
    };

    StartTest("TC.FC.16, MVD cal'ed; Check passed with triggerOnExpiration -> check", VDiffWithDmmPins, useFakeTime,
        [&CalCheck, &cxtMVDTrigOnExp](PinSetupStruct pinStruct){ CalCheck(pinStruct, cxtMVDTrigOnExp); },
        DefineAndFirstCalCxtMVDTrigOnExp);
    StartTest("TC.FC.17, MVD cal'ed; Check&Execute passed with triggerOnExpiration -> recal", VDiffWithDmmPins, useFakeTime,
        [&CalCheckAndExecute, &cxtMVDTrigOnExp](PinSetupStruct pinStruct){ CalCheckAndExecute(pinStruct, cxtMVDTrigOnExp); },
        DefineAndFirstCalCxtMVDTrigOnExp);

    StartTest("TC.FC.18, FV cal'ed; Check passed with triggerOnExpiration -> check", VDiffWithDmmPins, useFakeTime,
        [&CalCheck, &cxtFVTrigOnExp](PinSetupStruct pinStruct){ CalCheck(pinStruct, cxtFVTrigOnExp); },
        DefineAndFirstCalCxtFVTrigOnExp);
    StartTest("TC.FC.19, FV cal'ed; Check&Execute passed with triggerOnExpiration -> recal", VDiffWithDmmPins, useFakeTime,
        [&CalCheckAndExecute, &cxtFVTrigOnExp](PinSetupStruct pinStruct){ CalCheckAndExecute(pinStruct, cxtFVTrigOnExp); },
        DefineAndFirstCalCxtFVTrigOnExp);

    StartTest("TC.FC.20, MV cal'ed; Check passed with triggerOnExpiration -> check", VDiffWithDmmPins, useFakeTime,
        [&CalCheck, &cxtMVTrigOnExp](PinSetupStruct pinStruct){ CalCheck(pinStruct, cxtMVTrigOnExp); },
        DefineAndFirstCalCxtMVTrigOnExp);
    StartTest("TC.FC.21, MV cal'ed; Check&Execute passed with triggerOnExpiration -> recal", VDiffWithDmmPins, useFakeTime,
        [&CalCheckAndExecute, &cxtMVTrigOnExp](PinSetupStruct pinStruct){ CalCheckAndExecute(pinStruct, cxtMVTrigOnExp); },
        DefineAndFirstCalCxtMVTrigOnExp);

    // need to delete the context the last test left
    VI.DeleteCalibration(cxtMVDTrigOnExp);
    VI.DeleteCalibration(cxtFVTrigOnExp);
    VI.DeleteCalibration(cxtMVTrigOnExp);

    // Restore Defaults
    VI.ForceV(allPins, 0.0);
    VI.SetMeasureVRange(allPins, VI100_DEF_MEASURE_VRANGE);
    VI.SetMeasureVRange(testMVDPins, testMVDRefPins, VI100_DEF_MEASURE_DIFF_VRANGE);
    VI.SetBandwidth(allPins, VI100_DEF_BANDWIDTH);
    VI.ClearMeasurements(allPins);
    VI.Gate(allPins, VI_GATE_OFF_LOZ);
}

//------------------------------------------------------------------------------
// Note: This must be the last test executed and must not be bypassed.
//------------------------------------------------------------------------------
TEST(LastTest)
{
    PrintTestName();

    Core::HWContext& hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register& reg(hwc.getRegister());
    const LTXC::Core::Resource vi100Rsrcs(getAllVI100Resources());

    bool ret = true;
    CHECK((ret = hvHelper.Reset(reg)));
    if (!ret) {
        VERBOSE_TEXT(std::cout << "The disabling of the high voltage override failed." << std::endl);
    }

#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
    // Set Act_Settle
    if (ACT_SETTLE_Changed) {
        unsigned ActSettleReset_us(40);
        ActiveSettleControl::GetInstance().SetActiveSettle(ActSettleReset_us);
    }
#endif

    // set FCM_CSR.CAL_BYPASS back to 0(default value).
    LTXC::VI100_SUP_LIB::disableCalBypass();

    // reset LB_PRESENT
    VI100_CommonUtil::LbPresentReset(vi100Rsrcs);

#ifdef XADC_AMUX_GND
    using namespace LTXC::PHX_VI100::SEG1::VIC;
    for (Core::SegmentRsrcIter segItr(vi100Rsrcs); !segItr.atEnd(); ++segItr) {
        const Core::ResourceItem& rsrcItem = segItr->getFirstResourceItem();
        if (IsO2Variant(rsrcItem)) {
            reg.setResource(rsrcItem);
            reg.write(XADC_CSR, XADC_CSR_DBG_AMUX_WE);
        }
    }
#endif
}
