// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: REDDRAGONCalCleanup.cpp
// Description: REDDRAGON DCV source file
//

#include "REDDRAGONCalCleanup.h"
#include "REDDRAGONCalTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;


void REDDRAGONCalCleanup::InitParams()               // Used to initialize Task data
{
    REDDRAGON_TRACE("REDDRAGONCalCleanup::InitParams", "ENTER")

    // characterization parameters added here.

    REDDRAGON_TRACE("REDDRAGONCalCleanup::InitParams", "EXIT")
}

void REDDRAGONCalCleanup::TaskSetup()                // Hardware setup
{
    REDDRAGON_TRACE("REDDRAGONCalCleanup::TaskSetup", "ENTER")

    // Hardware setup should be done here.

    REDDRAGON_TRACE("REDDRAGONCalCleanup::TaskSetup", "EXIT")
}

void REDDRAGONCalCleanup::DCVTaskExecute()        // Used to execute a Task
{
    REDDRAGON_TRACE("REDDRAGONCalCleanup::DCVTaskExecute", "ENTER")

    // task start time
    StartTaskTimeTrace();

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);

    // Dummy datalog so that the REDDRAGONCalCleanup is not designated as untested ( SMC+ was showing the triangle result symbol)
    pDatalogger->DLogTestTitle("REDDRAGONCalCleanup");
    for( int brickNum = 1; brickNum <= 2; ++brickNum )
    {
        IntS slotNum = RFDIAG.GetBrickSlot((RF_BRICK)brickNum);
        if(slotNum < 0 || !isBrickSelected(brickNum))
           continue;
        
        pDatalogger->DLogPassMessage((int)slotNum, 0, 0, "", "");
    }

    // mark task end time
    EndTaskTimeTrace();

    REDDRAGON_TRACE("REDDRAGONCalCleanup::DCVTaskExecute", "EXIT")
}


void REDDRAGONCalCleanup::TaskCleanup(bool is_reset) // Cleanup hardware setup
{
    REDDRAGON_TRACE("REDDRAGONCalCleanup::TaskCleanup", "ENTER")

    // Undo your hardware cleanup here. This function will be called in case of a user reset.

    REDDRAGONBase::TaskGroupCleanup(is_reset, REDDRAGON_DIAG_TYPE_CAL);

    REDDRAGON_TRACE("REDDRAGONCalCleanup::TaskCleanup", "EXIT")
}

void REDDRAGONCalCleanup::UpdateCharParams()         // Used to update Char parameters
{
    REDDRAGON_TRACE("REDDRAGONCalCleanup::UpdateCharParams", "ENTER")

    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.

    REDDRAGON_TRACE("REDDRAGONCalCleanup::UpdateCharParams", "EXIT")
}


UDSTASK_CLASS(REDDRAGONCalCleanup)


