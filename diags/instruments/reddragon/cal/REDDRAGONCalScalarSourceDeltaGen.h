// Copyright (C) LTX-Credence Corporation 2020
//               All Rights Reserved
// Author: Dennis Lia
// Date: Oct 28, 2020
// File: REDDRAGONCalScalarSourceDeltaGen.h
// Description: REDDRAGON DCV source file
//

#pragma once

#include "REDDRAGONBase.h"


class REDDRAGONCalScalarSourceDeltaGen : public REDDRAGONBase
{
public:
    REDDRAGONCalScalarSourceDeltaGen();

private:

    // Task Parameter Variable Declarations
    BoolS AdjacentPortsActive;      // when true activates the adjacent ports at the same level as the source port

    // Characterization Parameter Variable Declarations
    IntS SelectedPath;
    IntS SelectedToneMode;    
    IntS SelectedGenOpt; 
    IntS SelectedLevel;   
    IntS SelectedFreq;        
    FloatS LevelBelowNomCal;
    BoolS EnablePlot;
    BoolS InCalMode;  
    BoolS SetNominalDSACalfactors;              

    void InitParams();               // Used to initialize Task data
    void TaskSetup();                // Hardware setup
    void DCVTaskExecute();        // Used to execute a Task
    void TaskCleanup(bool is_reset); // Cleanup hardware setup
    void UpdateCharParams();         // Used to update Char parameters

}; 

