// Copyright (C) COHU 2023
//               All Rights Reserved
// Author: MK
// Date: Mar 20, 2023
// File: RFMUXCalScalarSource.h
// Description: PME DCV header file
//

#pragma once

#include "../RFMUXBase.h"


class RFMUXCalScalarSource : public RFMUXBase
{
public:
    RFMUXCalScalarSource();

private:
    // Characterization Parameter Variable Declarations
    IntS SelectedRFMUXpath;
    IntS SelectedPath;
    IntS SelectedToneMode;    
    IntS SelectedGenOpt; 
    IntS SelectedLevel;   
    FloatS SelectedFreq;        
    BoolS DatalogTemperature;
    
    void InitParams();               // Used to initialize Task data
    void TaskSetup();                // Hardware setup
    void DCVTaskExecute();        // Used to execute a Task
    void TaskCleanup(bool is_reset); // Cleanup hardware setup
    void UpdateCharParams();         // Used to update Char parameters
    
    void RunSourceCal(bool splitMode = false);
	std::vector<double> GetInputSourceLevels(double freq, bool isSNR, bool splitMode = false);

};
