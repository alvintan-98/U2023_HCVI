// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: RAVENCheckCleanup.cpp
// Description: RAVEN DCV source file
//

#include "RAVENCheckCleanup.h"
#include "RAVENCheckTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;



void RAVENCheckCleanup::InitParams() // Used to initialize Task data
{
    // characterization parameters added here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
}

void RAVENCheckCleanup::TaskSetup() // Hardware setup
{
    // Hardware setup should be done here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
}

void RAVENCheckCleanup::DCVTaskExecute() // Used to execute a Task
{
    // Basic task attributes
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);

    int numBricks = RFDIAG.GetNumBricks();

    // Dummy datalog so that the RAVENCheckCleanup is not designated as untested ( SMC+ was showing the triangle result symbol)
    pDatalogger->DLogTestTitle("RAVENCheckCleanup");
    for( int brickNum = 1, ravenBrick = 3-numBricks; brickNum <= numBricks; ++brickNum, ++ravenBrick )
    {
        IntS slotNum = RFDIAG.GetBrickSlot((RF_BRICK)ravenBrick);
        pDatalogger->DLogPassMessage((int)slotNum, 0, 0, "", "");
    }

    // Don't actually do anything here .. TaskGroupCleanup is done in TaskCleanup
}


void RAVENCheckCleanup::TaskCleanup(bool is_reset) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

    RAVENBase::TaskGroupCleanup(is_reset, RAVEN_DIAG_TYPE_CHECK);

    if(DCVTrace) cout << endl << "Exiting -> " << GetInternalName() << "::TaskCleanup()" << endl;

}

void RAVENCheckCleanup::UpdateCharParams() // Used to update Char parameters
{
    // This function is called when the characterization parameters are modified and
    // should be used to validate the input values for the characterization parameters.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}


UDSTASK_CLASS(RAVENCheckCleanup)


