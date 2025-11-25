// Copyright (C) COHU 2023
// All Rights Reserved
// Author: MC
// Date: June 14, 2023
// File: RFMUXCheckSetup.h
// Description: RFMUX DCV source file

#pragma once
#include "../RFMUXBase.h"

class RFMUXCheckSetup : public RFMUXBase
{
    void InitParams();                  // Used to initialize Task data
    void TaskSetup();                   // Hardware setup
    void DCVTaskExecute();              // Used to execute a Task
    void TaskCleanup(bool is_reset);    // Cleanup hardware setu
    void UpdateCharParams();            // Used to update Char parameters
};

