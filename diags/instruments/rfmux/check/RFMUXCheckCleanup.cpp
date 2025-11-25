// Copyright (C) COHU 2023
// All Rights Reserved
// Author: MC
// Date: June 14, 2023
// File: RFMUXCheckCleanup.cpp
// Description: RFMUX DCV source file


#include "RFMUXCheckCleanup.h"
#include "RFMUXCheckTestIDRegistry.h" 
#include "DcvDlogControl.h"

using namespace DCV;

void RFMUXCheckCleanup::InitParams()               // Used to initialize Task data
{
}

void RFMUXCheckCleanup::TaskSetup()                // Hardware setup
{
}

void RFMUXCheckCleanup::DCVTaskExecute()        // Used to execute a Task
{
    // Use generic datalogger
    pDatalogger->useRegistry(RFMUXCheckRegistry);
    pDatalogger->DLogTestTitle("RFMUXCheckCleanup");
    pDatalogger->DLogPassMessage(230, 0, 0, "", "");
    TIME.DisableSystemDelays();  //Default DCV mode
    RF.Initialize();
}


void RFMUXCheckCleanup::TaskCleanup(bool is_reset) // Cleanup hardware setup
{
    RFMUXBase::TaskGroupCleanup(is_reset, RFMUX_DIAG_TYPE_CHECK);
}

void RFMUXCheckCleanup::UpdateCharParams()         // Used to update Char parameters
{
}


UDSTASK_CLASS(RFMUXCheckCleanup)

