/*
 * @file RF32VerifyP1dB.h
 * @par  Package: RF32
 * @par  Project: RF32
 * @par  Copyright (c) 2023, Cohu,  Inc.
 *
 *        Author                Date                Description of change
 *===========================================================================
 *@author MK                10/07/2024              Copied from MB's PME p1dB vrf
 *
 */

#pragma once

#include "RF32Base.h"
namespace Plottable {
    struct LevelList;
}


struct MeasSetup {
    double loOffset;
    bool   doDDC;
    double basebandFreq;
    double ifFilterFreq;
    double diplexerFreq;
    double converterRate;
    unsigned decimation;
    unsigned samples;
    int filterComboIdx;
};


class RF32VerifyP1dB : public RF32Base
{
public:
    RF32VerifyP1dB();

private:

    // Characterization Parameter Variable Declarations
    IntS GeneratorOption;
    IntS SelectedSourceMode;
    IntS SelectedPerformanceMode;
    FloatS FreqStart;
    FloatS FreqStop;
    FloatS FreqStep;
    FloatS LevelStart;
    FloatS LevelStop;
    FloatS LevelStep;
    FloatS LevelBackoff;
    IntS DebugTraces;
    IntS UsePowerSensor;
    
    void InitParams();               // Used to initialize Task data
    void TaskSetup();                // Hardware setup
    void DCVTaskExecute();        // Used to execute a Task
    void TaskCleanup(bool is_reset); // Cleanup hardware setup
    void UpdateCharParams();         // Used to update Char parameters

    void DoVerifyP1dB();
    void buildFreqList(std::vector<double> &freqList, const TestFreqPortStructure &calStruct);
    void buildLevelList(Plottable::LevelList &levelList);
    void readPower(PinML msrPins, PinML srcPins, FloatM1D& point, const char* pointName, const MeasSetup& ms, double freq, double level, BoolS usePowerSensor);
    FloatM1D makeCompressionMeasurement(const PinML& msrPins, const PinML& srcPins, const std::set<RF_GENERATOR>& gens, const MeasSetup& ms, double freq, double level, FloatM1D& srcError, IntS genOpt = 1, BoolS usePowerSensor = false);
    static bool isPortSelected(int port);
};