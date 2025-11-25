// Copyright (C) COHU 2023
//               All Rights Reserved
// Author: MK
// Date: Mar 20, 2023
// File: RFMUXCalScalarSourceDeltaDSA.h
// Description: PME DCV header file
//

#pragma once

#include "../RFMUXBase.h"


class RFMUXCalScalarSourceDeltaDSA : public RFMUXBase
{
public:
    RFMUXCalScalarSourceDeltaDSA();

private:

    // Characterization Parameter Variable Declarations
    FloatS SettlingTime;
    FloatS SelectedFreq;
    FloatS LevelBelowNomCal;
    BoolS EnablePlot;
    IntS SelectedToneMode;
    IntS SelectedRFMUXpath;
    BoolS EnableRFMUXdsa;       //RF_PORTEXP_DSA;
//    BoolS EnableMuxModInDsa;
//    BoolS EnablePortModInDsa;
    BoolS EnablePortModDUTdsa;

    BoolS EnableCalMode;
    BoolS UsePowerSensor;
    BoolS DoDDC;

    BoolS TaskIsInCalMode;            // true=calibration, false=verification

    void InitParams();               // Used to initialize Task data
    void TaskSetup();                // Hardware setup
    void DCVTaskExecute();        // Used to execute a Task
    void TaskCleanup(bool is_reset); // Cleanup hardware setup
    void UpdateCharParams();         // Used to update Char parameters
};
