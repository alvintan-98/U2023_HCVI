// Copyright (C) COHU 2023
// All Rights Reserved
// Author: MC
// Date: June 14, 2023
// File: RFMUXCheckSourcePath.h
// Description: RFMUX DCV source file

#pragma once
#include "RFMUXBase.h"
#include "UnisonDlog.h"
#include <UDIAGS_ControlLayer.h>

class RFMUXCheckSourcePath : public RFMUXBase
{
    PinML srcAllPinList;

    void InitParams();               // Used to initialize Task data
    void TaskSetup();                // Hardware setup
    void DCVTaskExecute();   // Used to execute a Task
    void TaskCleanup(bool is_reset); // Cleanup hardware setup
    void UpdateCharParams();         // Used to update Char parameters
    void GetCharParameters();
    void CheckSource();
    void CheckSourceSplit();
}; 
