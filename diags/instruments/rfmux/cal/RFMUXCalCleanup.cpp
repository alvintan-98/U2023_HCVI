// Copyright (C) COHU 2023
//               All Rights Reserved
// Author: MK
// Date: Aug 16, 2016
// File: RFMUXCalCleanup.cpp
// Description: RFMUX DCV source file
//

#include "RFMUXCalCleanup.h"
#include "RFMUXCalTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;


void RFMUXCalCleanup::InitParams()               // Used to initialize Task data
{
    RFMUX_TRACE("RFMUXCalCleanup::InitParams", "ENTER")

    // characterization parameters added here.

    RFMUX_TRACE("RFMUXCalCleanup::InitParams", "EXIT")
}

void RFMUXCalCleanup::TaskSetup()                // Hardware setup
{
    RFMUX_TRACE("RFMUXCalCleanup::TaskSetup", "ENTER")

    // Hardware setup should be done here.

    RFMUX_TRACE("RFMUXCalCleanup::TaskSetup", "EXIT")
}

void RFMUXCalCleanup::DCVTaskExecute()        // Used to execute a Task
{
    RFMUX_TRACE("RFMUXCalCleanup::DCVTaskExecute", "ENTER")
    // task start time
    StartTaskTimeTrace();

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);

    // Dummy datalog so that the RFMUXCalCleanup is not designated as untested ( SMC+ was showing the triangle result symbol)
    pDatalogger->DLogTestTitle("RFMUXCalCleanup");

    
//    IF_TESTER RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
//
//    for( int brickNum = 1; brickNum <= 2; ++brickNum )
//    {
//        IntS slotNum = RFDIAG.GetBrickSlot((RF_BRICK)brickNum);
//        if(slotNum < 0 || !isBrickSelected(brickNum))
//           continue;
//        
//        pDatalogger->DLogPassMessage((int)slotNum, 0, 0, "", "");
//    }
//    
//    IF_TESTER RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
    pDatalogger->DLogPassMessage(230, 0, 0, "", "");
    // mark task end time
    EndTaskTimeTrace();

    RFMUX_TRACE("RFMUXCalCleanup::DCVTaskExecute", "EXIT")
}


void RFMUXCalCleanup::TaskCleanup(bool is_reset) // Cleanup hardware setup
{
    RFMUX_TRACE("RFMUXCalCleanup::TaskCleanup", "ENTER")

    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    RFMUXBase::TaskGroupCleanup(is_reset, RFMUX_DIAG_TYPE_CAL);

    RFMUX_TRACE("RFMUXCalCleanup::TaskCleanup", "EXIT")
}

void RFMUXCalCleanup::UpdateCharParams()         // Used to update Char parameters
{
    RFMUX_TRACE("RFMUXCalCleanup::UpdateCharParams", "ENTER")

    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.

    RFMUX_TRACE("RFMUXCalCleanup::UpdateCharParams", "EXIT")
}


UDSTASK_CLASS(RFMUXCalCleanup)

