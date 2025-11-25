// Copyright (C) Cohu 2023
//               All Rights Reserved
// Author: MK
// Date: 10 25 2025
// File: RFMUXCalScalarSourceDeltaPA.h
// Description: RFMUX DCV source file
//

#pragma once

#include "RFMUXBase.h"


class RFMUXCalScalarSourceDeltaPA : public RFMUXBase
{
public:
    RFMUXCalScalarSourceDeltaPA();

private:
    // Task Parameter Variable Declarations
    BoolS AdjacentPortsActive;      // when true activates the adjacent ports at the same level as the source port

    // Characterization Parameter Variable Declarations
    IntS SelectedFreq;
    IntS SelectedLevel;
    FloatS LevelBelowNomCal;
    BoolS EnablePlot;
    FloatS DebugFreq;
    IntS NumDebugFreqs;
    BoolS EnableCalMode;
    BoolS DoDDC;
    FloatS MeterDelay;
    
    IntS ToneMode;
    IntS GenOpt;
    IntS StartDigipotCode;
    IntS StopDigipotCode;

    RFEngineeringCalibrationModeS EngineeringCalMode;   // assigned based on Sequential Characterization Parameter

    BoolS TaskIsInCalMode;            // true=calibration, false=verification

    void InitParams();               // Used to initialize Task data
    void TaskSetup();                // Hardware setup
    void DCVTaskExecute();        // Used to execute a Task
    void TaskCleanup(bool is_reset); // Cleanup hardware setup
    void UpdateCharParams();         // Used to update Char parameters

}; 

