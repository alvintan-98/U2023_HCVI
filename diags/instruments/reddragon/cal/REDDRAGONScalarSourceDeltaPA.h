// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: 12 7 2018
// File: REDDRAGONCalScalarSourceDeltaPA.h
// Description: REDDRAGON DCV source file
//

#pragma once

#include "REDDRAGONBase.h"


class REDDRAGONCalScalarSourceDeltaPA : public REDDRAGONBase
{
public:
    REDDRAGONCalScalarSourceDeltaPA();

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


class REDDRAGONCalScalarSourceDeltaPA_VrfMode : public REDDRAGONCalScalarSourceDeltaPA
{
    public:
    REDDRAGONCalScalarSourceDeltaPA_VrfMode(){};
    ~REDDRAGONCalScalarSourceDeltaPA_VrfMode(){};

    void InitParams();               // Used to initialize VrfMode Task data
};
