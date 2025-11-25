// Copyright (C) COHU 2023
// All Rights Reserved
// Author: MC
// Date: June 14, 2023
// File: RFMUXCheckSrcMsrPath.h
// Description: RFMUX DCV source file

#pragma once


#include "RFMUXBase.h"
#include "UnisonDlog.h"
#include <UDIAGS_ControlLayer.h>



class RFMUXCheckSrcMsrPath : public RFMUXBase
{
    PinML srcPinList;
    PinML msrPinList;
    PinML srcByPassPinList;   
    PinML msrByPassPinList;
    PinML srcAllPinList;
    PinML msrAllPinList; 

    void InitParams();               // Used to initialize Task data
    void TaskSetup();                // Hardware setup
    void DCVTaskExecute();   // Used to execute a Task
    void TaskCleanup(bool is_reset); // Cleanup hardware setup
    void UpdateCharParams();         // Used to update Char parameters
    void GetCharParameters();
    void CheckSourceMeasure();
}; 
