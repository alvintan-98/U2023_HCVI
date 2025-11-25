// Date: July 17,2014
// File: HMMCalHarmCleanup.h
// Description: HMM DCV source file
// 

#pragma once

#include "HMMBase.h"


class HMMCalHarmCleanup : public HMMBase
{
    void InitParams();                  // Used to initialize Task data
   
    void TaskSetup();                   // Hardware setup
   
    void DCVTaskExecute();              // Used to execute a Task
   
    void TaskCleanup(bool is_reset);    // Cleanup hardware setup
    
    void UpdateCharParams();            // Used to update Char parameters
     
};
