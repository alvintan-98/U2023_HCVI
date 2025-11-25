// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: 12 7 2018
// File: REDDRAGONCalScalarSourceDeltaDSA.h
// Description: REDDRAGON DCV source file
//

#pragma once

#include "REDDRAGONBase.h"


class REDDRAGONCalScalarSourceDeltaDSA : public REDDRAGONBase
{
public:
    REDDRAGONCalScalarSourceDeltaDSA();

private:
// Characterization Parameter Variable Declarations
    IntS SelectedFreq;
    FloatS LevelBelowNomCal;
    FloatS SrcLevel;
    BoolS EnablePlot;
    IntS SelectedToneMode;
    IntS SelectedGenOpt;
    BoolS EnableMuxModInDsa;
    BoolS EnablePortModInDsa;
    BoolS EnablePortModDUTDsa;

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

