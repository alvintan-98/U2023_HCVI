// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: 12 7 2018
// File: RAVENCalScalarSourceDeltaDSA.h
// Description: RAVEN DCV source file
//

#pragma once

#include "RAVENBase.h"


class RAVENCalScalarSourceDeltaDSA : public RAVENBase
{
public:
    RAVENCalScalarSourceDeltaDSA();

private:
// Characterization Parameter Variable Declarations
    IntS SelectedPort;
    IntS SelectedFreq;
    FloatS LevelBelowNomCal;
    BoolS EnablePlot;
    FloatS DebugFreq;
    IntS NumDebugFreqs;
    BoolS EnableMuxInDSA;
    BoolS EnablePortInDSA;
    BoolS EnablePortDutDSA;
    BoolS EnableCalMode;
    IntS MeterTypeNum;

    BoolS FactoryMode;              // assigned to the FactoryMode OpVar
    BoolS ResumeCal;                // assigned to the ResumeCal OpVar
    BoolS ForceFullCal;             // assigned to the ForceFullCal OpVar

    RFCalibrationScopeS UserCalMode; // assigned based on forceFullCal OpVar

    RFEngineeringCalibrationModeS EngineeringCalMode;   // assigned based on Sequential Characterization Parameter

    BoolS TaskIsInCalMode;            // true=calibration, false=verification

    void InitParams();               // Used to initialize Task data
    void TaskSetup();                // Hardware setup
    void DCVTaskExecute();        // Used to execute a Task
    void TaskCleanup(bool is_reset); // Cleanup hardware setup
    void UpdateCharParams();         // Used to update Char parameters

}; 


class RAVENCalScalarSourceDeltaDSA_VrfMode : public RAVENCalScalarSourceDeltaDSA
{
    public:
    RAVENCalScalarSourceDeltaDSA_VrfMode(){};
    ~RAVENCalScalarSourceDeltaDSA_VrfMode(){};

    void InitParams();               // Used to initialize VrfMode Task data
};
