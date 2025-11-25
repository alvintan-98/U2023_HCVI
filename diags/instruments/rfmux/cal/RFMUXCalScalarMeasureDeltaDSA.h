// Copyright (C) COHU 2023
//               All Rights Reserved
// Author: MK
// Date: May 11, 2023
// File: RFMUXCalScalarMeasureDeltaDSA.h
// Description: PME DCV header file
//

#pragma once

#include "../RFMUXBase.h"


class RFMUXCalScalarMeasureDeltaDSA : public RFMUXBase
{
public:
    RFMUXCalScalarMeasureDeltaDSA();

private:

    // Characterization Parameter Variable Declarations
    FloatS SettlingTime;
    FloatS SelectedFreq;
    FloatS LevelBelowNomCal;
    BoolS EnablePlot;
    BoolS DoDDC;

    BoolS TaskIsInCalMode;            // true=calibration, false=verification

    void InitParams();               // Used to initialize Task data
    void TaskSetup();                // Hardware setup
    void DCVTaskExecute();        // Used to execute a Task
    void TaskCleanup(bool is_reset); // Cleanup hardware setup
    void UpdateCharParams();         // Used to update Char parameters
};