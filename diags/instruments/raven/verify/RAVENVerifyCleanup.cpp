// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: RAVENVerifyCleanup.cpp
// Description: RAVEN DCV source file
//

#include "RAVENVerifyCleanup.h"
#include "RAVENVerifyTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;


void RAVENVerifyCleanup::InitParams()               // Used to initialize Task data
{
    // characterization parameters added here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
}

void RAVENVerifyCleanup::TaskSetup()                // Hardware setup
{
    // Hardware setup should be done here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
}

void RAVENVerifyCleanup::DCVTaskExecute()        // Used to execute a Task
{
    // Basic task attributes
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

    // task start time
    StartTaskTimeTrace();

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);

    int numBricks = RFDIAG.GetNumBricks();
    
    // Dummy datalog so that the RAVENVerifyCleanup is not designated as untested ( SMC+ was showing the triangle result symbol)
    pDatalogger->DLogTestTitle("RAVENVerifyCleanup");
    for( int brickNum = 1, ravenBrick = 3-numBricks; brickNum <= numBricks; ++brickNum, ++ravenBrick )
    {
        IntS slotNum = RFDIAG.GetBrickSlot((RF_BRICK)ravenBrick);
        pDatalogger->DLogPassMessage((int)slotNum, 0, 0, "", "");
        if(RavenTrace) cout << "\ravenBrick = " << ravenBrick  << ", slotNum = " << slotNum << endl;
    }

    // mark task end time
    EndTaskTimeTrace();

    // Don't actually do anything here ... TaskGroupCleanup is done in TaskCleanup
}


void RAVENVerifyCleanup::TaskCleanup(bool is_reset) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

    RAVENBase::TaskGroupCleanup(is_reset, RAVEN_DIAG_TYPE_VERIFY);

    if(DCVTrace) cout << endl << "Exiting -> " << GetInternalName() << "::TaskCleanup()" << endl;

}

void RAVENVerifyCleanup::UpdateCharParams()         // Used to update Char parameters
{
    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.
    if(DCVTrace) std::cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}


UDSTASK_CLASS(RAVENVerifyCleanup)


