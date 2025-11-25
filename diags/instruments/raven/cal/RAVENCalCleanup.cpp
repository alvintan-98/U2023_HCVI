// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: RAVENCalCleanup.cpp
// Description: RAVEN DCV source file
//

#include "RAVENCalCleanup.h"
#include "RAVENCalTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;


void RAVENCalCleanup::InitParams()               // Used to initialize Task data
{
    RAVEN_TRACE("RAVENCalCleanup::InitParams", "ENTER")

    // characterization parameters added here.

    RAVEN_TRACE("RAVENCalCleanup::InitParams", "EXIT")
}

void RAVENCalCleanup::TaskSetup()                // Hardware setup
{
    RAVEN_TRACE("RAVENCalCleanup::TaskSetup", "ENTER")

    // Hardware setup should be done here.

    RAVEN_TRACE("RAVENCalCleanup::TaskSetup", "EXIT")
}

void RAVENCalCleanup::DCVTaskExecute()        // Used to execute a Task
{
    RAVEN_TRACE("RAVENCalCleanup::DCVTaskExecute", "ENTER")

    // task start time
    StartTaskTimeTrace();

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);

    int numBricks = RFDIAG.GetNumBricks();

    // Dummy datalog so that the RAVENCalCleanup is not designated as untested ( SMC+ was showing the triangle result symbol)
    pDatalogger->DLogTestTitle("RAVENCalCleanup");
    for( int brickNum = 1, ravenBrick = 3-numBricks; brickNum <= numBricks; ++brickNum, ++ravenBrick )
    {
        IntS slotNum = RFDIAG.GetBrickSlot((RF_BRICK)ravenBrick);
        pDatalogger->DLogPassMessage((int)slotNum, 0, 0, "", "");
    }

    // mark task end time
    EndTaskTimeTrace();

    RAVEN_TRACE("RAVENCalCleanup::DCVTaskExecute", "EXIT")
}


void RAVENCalCleanup::TaskCleanup(bool is_reset) // Cleanup hardware setup
{
    RAVEN_TRACE("RAVENCalCleanup::TaskCleanup", "ENTER")

    // Undo your hardware cleanup here. This function will be called in case of a user reset.

    RAVENBase::TaskGroupCleanup(is_reset, RAVEN_DIAG_TYPE_CAL);

    RAVEN_TRACE("RAVENCalCleanup::TaskCleanup", "EXIT")
}

void RAVENCalCleanup::UpdateCharParams()         // Used to update Char parameters
{
    RAVEN_TRACE("RAVENCalCleanup::UpdateCharParams", "ENTER")

    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.

    RAVEN_TRACE("RAVENCalCleanup::UpdateCharParams", "EXIT")
}


UDSTASK_CLASS(RAVENCalCleanup)


