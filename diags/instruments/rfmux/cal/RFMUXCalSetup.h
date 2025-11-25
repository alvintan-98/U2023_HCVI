// Copyright (C) COHU 2023
//               All Rights Reserved
// Author: MK
// Date: Mar 22, 2023
// File: RFMUXCalSetup.h
// Description: RFMUX DCV source file
// 

#pragma once

#include "../RFMUXBase.h"


class RFMUXCalSetup : public RFMUXBase
{
    void InitParams();                  // Used to initialize Task data
   
    void TaskSetup();                   // Hardware setup
   
    void DCVTaskExecute();              // Used to execute a Task
   
    void TaskCleanup(bool is_reset);    // Cleanup hardware setup
    
    void UpdateCharParams();            // Used to update Char parameters
     
};

