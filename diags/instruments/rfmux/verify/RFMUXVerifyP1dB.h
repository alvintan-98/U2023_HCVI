/*
 * @file RFMUXVerifyP1dB.h
 * @par  Package: RFMUX
 * @par  Project: RFMUX
 * @par  Copyright (c) 2023, Cohu,  Inc.
 *
 *        Author                    Date                Description of change
 *===========================================================================
 *@author Matt Begg                 08/08/2023          Created.
 *
 */

#pragma once

#include "RFMUXBase.h"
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


class RFMUXVerifyP1dB : public RFMUXBase
{
public:
    RFMUXVerifyP1dB();

private:

    // Characterization Parameter Variable Declarations
    IntS SelectedSourceMode;
    IntS SelectedPerformanceMode;
    FloatS FreqStart;
    FloatS FreqStop;
    FloatS FreqStep;
    FloatS LevelStart;
    FloatS LevelStop;
    FloatS LevelStep;

    void InitParams();               // Used to initialize Task data
    void TaskSetup();                // Hardware setup
    void DCVTaskExecute();        // Used to execute a Task
    void TaskCleanup(bool is_reset); // Cleanup hardware setup
    void UpdateCharParams();         // Used to update Char parameters

    void DoVerifyP1dB();
    void buildFreqList(std::vector<double> &freqList, const TestFreqPortStructure &calStruct);
    void buildLevelList(Plottable::LevelList &levelList);
    void readPower(PinML srcPins, FloatM1D& point, const char* pointName, const MeasSetup& ms, double freq, double level);
    FloatM1D makeCompressionMeasurement(const PinML& msrPins, const PinML& scrPins, const std::set<RF_GENERATOR>& gens, const MeasSetup& ms, double freq, double level);
};
