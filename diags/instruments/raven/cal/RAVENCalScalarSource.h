// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: RAVENCalScalarSource.h
// Description: RAVEN DCV source file
//

#pragma once

#include "RAVENBase.h"


class RAVENCalScalarSource : public RAVENBase
{
public:
    RAVENCalScalarSource();

private:
// Characterization Parameter Variable Declarations
    BoolS EnablePlot;
    IntS NumDebugFreqs;
    IntS SelectedPort;
    IntS SelectedLevel;
    FloatS DebugFreq;
    FloatS LevelBelowNomCal;

    BoolS FactoryMode;              // assigned to the FactoryMode OpVar
    BoolS ResumeCal;                // assigned to the ResumeCal OpVar
    BoolS ForceFullCal;             // assigned to the ForceFullCal OpVar
    StringS UserCalModeString;      // assigned based on forceFullCal OpVar, FULL or SMART
    RFCalibrationScopeS UserCalMode; // assigned based on forceFullCal OpVar
    BoolS SeqentialBool;            // assigned to Sequential Characterization Parameter
    StringS EngineeringCalModeString;                   // assigned based on Sequential Characterization Parameter, SERIAL or PARALLEL
    RFEngineeringCalibrationModeS EngineeringCalMode;   // assigned based on Sequential Characterization Parameter
    IntS OverrideCalMode;           // characterization parameter
    BoolS AdjacentPortsActive;      // when true activates the adjacent ports at the same level as the source port

    BoolS CoefficientPassed;
    StringS AutoLoadBoardModeText;

    double SrcPathNomGain;
    double SrcPathNomOutPwr;
    double m_AutoLoadBoardOrCouplerGain;

    FloatM levelM;
    RFRcvPathS m_ReceivePath;
    RFSrcPathS m_SourcePath;
    PinML m_Digitizers;
    StringS SetupModeString;
    StringS m_PlotFileNameString;
    StringS m_PlotTitleString;
    StringS m_PlotTitleSetupModeString;
    StringS m_PlotTitleAdjacentPortModuleStateString;
    IntS m_GeneratorUnderCalNumbers;
    IntS m_GeneratorConnectedButOffNumbers;
    RFMeasureModeS m_RFMeasureMode;
    FloatS m_FrequencyFloatS;
    UnsignedS m_GeneratorOption;
    double m_DelayAfterPrepare;
    double m_DelayBetweenSetSourceAndMeasurePowerMeter;
    double m_AutoLoadBoardRelayDelay;
    bool m_FirstMeasure;

    BoolS TaskIsInCalMode;            // true=calibration, false=verification

    void InitParams();               // Used to initialize Task data
    void TaskSetup();                // Hardware setup
    void DCVTaskExecute();        // Used to execute a Task
    void TaskCleanup(bool is_reset); // Cleanup hardware setup
    void UpdateCharParams();         // Used to update Char parameters


    void ScalarSourceCal();

    double GetSrcPathNomGain( double freq);


}; 


class RAVENCalScalarSource_VrfMode : public RAVENCalScalarSource
{
    public:
    RAVENCalScalarSource_VrfMode(){};
    ~RAVENCalScalarSource_VrfMode(){};

    void InitParams();               // Used to initialize VrfMode Task data
};
