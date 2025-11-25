// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: REDDRAGONCalScalarSource.h
// Description: REDDRAGON DCV source file
//

#pragma once

#include "REDDRAGONBase.h"


class REDDRAGONCalScalarSource : public REDDRAGONBase
{
public:
    REDDRAGONCalScalarSource();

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

