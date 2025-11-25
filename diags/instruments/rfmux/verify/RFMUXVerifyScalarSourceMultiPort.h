// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
/*
 * @file RFMUXVerifyScalarSourceMultiPort.h
 * @par  Package: RFMUX
 * @par  Project: RFMUX
 * @par  Copyright (c) 2023, Cohu,  Inc.
 *
 *        Author                    Date                Description of change
 *===========================================================================
 *@author Hussain Vali Uddin        10/24/2023           Created.
 *
 */
#pragma once

#include "RFMUXBase.h"
#include "RFMUXVerifyTestIDRegistry.h"


class RFMUXVerifyScalarSourceMultiPort : public RFMUXBase
{

enum SRC_MODES
{
    SRC_MODE_GEN_SPLIT_ADJ,//SRC_MODE_GEN_PP,
    SRC_MODE_GEN_SPLIT
};

public:

    //CHAR params
    FloatS SelectedFreq;
    FloatS FreqStart;        
    FloatS FreqStop;        
    FloatS FreqStep;
    IntS Selected_SrcMode;
    IntS Selected_PerfMode;
    IntS Selected_Tone;
    BoolS EnablePlot;
    FloatS OuterLevelSweepStart;
    FloatS OuterLevelSweepRange;
    FloatS OuterLevelSweepStep;
    FloatS InnerLevelSweepRange;
    FloatS InnerLevelSweepStep;
    BoolS AdjacentPortsActive;
    BoolS EngCharacterization;
    BoolS TestOnlyMaxLevel;
    BoolS EnableCovMode;
    BoolS HighFreqOnly;

    // properties
    FloatS1D ScalarSourceVerifyLevels;
    FloatS1D ScalarSourceVerifyInnerLevels;
    FloatM2D refMeasurements;

    FloatM m_Freq2ToneSpaceFM;

    // constructor
    RFMUXVerifyScalarSourceMultiPort();

private:
    // methods
    void InitParams();               // Used to initialize Task data
    void TaskSetup();                // Hardware setup
    void DCVTaskExecute();        // Used to execute a Task
    void TaskCleanup(bool is_reset); // Cleanup hardware setup
    void UpdateCharParams();         // Used to update Char parameters

    void VerifyScalarSourceSplit();

//    void ScalarSourceMaxLevelSyntax();  //Max Level syntax regression coverage, requires DIAG code access, so Verify is best place to test
    unsigned int GetTestID(FloatS freqS, IntS srcMode, IntS toneMode, IntS perfMode, IntS maxLvlMode, IntS outerLvl, IntS innerLvl, IntS absPower);
    FloatM1D MeasureALBPowerSensors(const PinML &pins, const FloatM1D &level, const FloatM1D &frequency);
    FloatM1D MeasureDig(const PinML &srcPins, const PinML &msrPins, const FloatM1D &frequency, const FloatM1D &digError);
    FloatM1D MeasureDigError(const PinML &srcPins, const PinML &msrPins, const FloatM1D &frequency);

    BoolM1D CheckForOverrange(const PinML &msrPins);


};