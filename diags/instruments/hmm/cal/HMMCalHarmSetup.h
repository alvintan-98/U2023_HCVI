 // Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: July 17,2014
// File: HMMCalHarmSetup.h
// Description: HMM DCV source file
// 

#pragma once

#include "HMMBase.h"


class HMMCalHarmSetup : public HMMBase
{
    void InitParams();                  // Used to initialize Task data
   
    void TaskSetup();                   // Hardware setup
   
    void DCVTaskExecute();              // Used to execute a Task
   
    void TaskCleanup(bool is_reset);    // Cleanup hardware setup
    
    void UpdateCharParams();            // Used to update Char parameters
     
};
