// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: July 1, 2019
// File: REDDRAGONVerifyScalarSource.h
// Description: REDDRAGON DCV source file
//


#ifndef REDDRAGONVERIFYSCALARSOURCE_H
#define REDDRAGONVERIFYSCALARSOURCE_H

#include "REDDRAGONBase.h"

enum RF_SCALAR_SOURCE_VERIFY_TESTED_QUANTITY
{
    RF_SCALAR_SOURCE_VERIFY_TEST_POWER,
    RF_CAL_TESTED_QUANTITY_LAST,
};


class REDDRAGONVerifyScalarSource : public REDDRAGONBase
{
public:

    // properties
    FloatS1D ScalarSourceVerifyLevels;
    FloatS1D ScalarSourceVerifyLevelsAboveFreqSpec;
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
    FloatS SelectedFreq;
    IntS NumDebugFreqs;
    FloatS DebugFreq;
    BoolS UseDebugFreq;
    BoolS LimitLevelsAtNonDiagnosticFrequencies;

    // path correction
    FloatS SelectedMaxCorrectionLevel;
    FloatM RefLevel1;
    FloatM RefLevel2;
    FloatM RefLevel3;
    FloatS Correction1;
    FloatS Correction2;
    FloatS Correction3;

    //put these in measure setup function
    FloatS digSampleRate;
    IntS digNumSamples;
    IntS numAverages;
    FloatS  digFilter;
    FloatS  msrFilter;
    FloatS  LoOffset;
    IntS    loBin;
    IntS    loBinTone1;
    IntS    loBinTone2;

    // constructor
    REDDRAGONVerifyScalarSource();

    // methods
    void ScaSrcSetMuxOutputDSAsTo0(IntS numPorts);

    void InitParams();               // Used to initialize Task data

    void TaskSetup();                // Hardware setup

    void DCVTaskExecute();   // Used to execute a Task

    void TaskCleanup(bool is_reset); // Cleanup hardware setup

    void UpdateCharParams();         // Used to update Char parameters

    void ScalarSourceVerifyCore(RFPortListRestrictionS  FreqRestriction);

    unsigned int GetTestID();

    BoolS ResolveSuccessful(bool printResolveErrorMessages, const char* fileName, unsigned line);

    void PathCorrection(
        RFSetupModeS RFSetup,
        PinML srcPin, 
        PinML msrPin, 
        FloatS srcFrequency, 
        FloatS refLevel1, 
        FloatS refLevel2, 
        FloatS refLevel3
        );
        
    FloatS MeasureSourceLowLevels(
        RFSetupModeS RFSetup,
        PinML srcPin, 
        PinML msrPin, 
        FloatS srcFrequency, 
        FloatS level
        );

    IntS BinNumberReal(const FloatS& signal_freq, const FloatS& sample_rate, const UnsignedS& num_samples);
    
    void MeasurementSetup(const PinML &msrPins, const FloatS &srcFrequency, const RFSetupModeS RFSetup , const int NumAvgs = 1);
    FloatM CalculatePower(const FloatM1D &timeDomainIn,const RFSetupModeS RFSetup);
    BoolM1D CheckForOverrange(const PinML &msrPins);

};

#endif

