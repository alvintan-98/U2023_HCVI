// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Craig Vieira
// Date: November 6, 2019
// File: REDDRAGONVerifyScalarSourcePa.h
// Description: REDDRAGON DCV source PA file
//


#ifndef REDDRAGONVERIFYSCALARSOURCEPA_H
#define REDDRAGONVERIFYSCALARSOURCEPA_H

#include "REDDRAGONBase.h"

class REDDRAGONVerifyScalarSourcePa : public REDDRAGONBase
{

enum SRC_MODES
{
    SRC_MODE_GEN_PP,
    SRC_MODE_GEN_SPLIT,
    SRC_MODE_GEN_SPLIT_ADJ
};

public:

    //CHAR params
    IntS SelectedFreq;
    IntS SelectedPa_SrcMode;
    IntS SelectedPa_PerfMode;
    IntS SelectedPa_Tone;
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
//    BoolS HighFreqOnly;

    // properties
    FloatS1D ScalarSourceVerifyLevels;
    FloatS1D ScalarSourceVerifyInnerLevels;
    FloatM m_Level;
    unsigned int m_RFSetupModeTestIDIndex;
    unsigned int m_GeneratorOptionTestIDIndex;
    unsigned int m_AdjacentPortModuleStateTestIDIndex;
    unsigned int m_LevelTestIDIndex;
    unsigned int m_GeneratorTestIDIndex;
    unsigned int m_BrickTestIDIndex;
    int m_PathTestIDIndex;
    StringS m_setupModeString;
    UnsignedS m_GeneratorOption;
    StringS m_AdjacentPortModuleStateText;
    FloatM m_FreqTone1FM;
    FloatM m_FreqTone2FM;
    FloatM m_Freq2ToneSpaceFM;
    unsigned int m_FrequencyTestIDIndex;
    float m_DelayBetweenSetSourceAndMeasurePowerMeter;
    float m_AutoLoadBoardRelayDelay;
    unsigned int m_TestedQuantityTestIDIndex;
    StringS m_PlotFileNameString;
    StringS m_PlotTitleString;
    StringS m_PlotTitleSetupModeString;
    StringS m_PlotTitleAdjacentPortModuleStateString;
    IntS m_PlotTitleGeneratorUnderCalNumber;
    IntS m_PlotTitleTone1GeneratorNumber;
    IntS m_PlotTitleTone2GeneratorNumber;

    // constructor
    REDDRAGONVerifyScalarSourcePa();

    // methods
    void InitParams();               // Used to initialize Task data

    void TaskSetup();                // Hardware setup

    void DCVTaskExecute();   // Used to execute a Task

    void TaskCleanup(bool is_reset); // Cleanup hardware setup

    void UpdateCharParams();         // Used to update Char parameters

    void ScalarSourceVerifyPaCore();
    void ScalarSourceMaxLevelSyntax();  //Max Level syntax regression coverage, requires DIAG code access, so Verify is best place to test
    
    void GetCharParameters();

    unsigned int GetTestID(FloatS freqS, IntS srcMode, IntS toneMode, IntS perfMode, IntS maxLvlMode, IntS outerLvl, IntS innerLvl, IntS absPower);

    BoolM1D CheckForOverrange(const PinML &msrPins);

};

#endif