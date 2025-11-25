// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: REDDRAGONCheckCleanup.cpp
// Description: REDDRAGON DCV source file
//

#include "REDDRAGONCheckCleanup.h"
#include "REDDRAGONCheckTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;



void REDDRAGONCheckCleanup::InitParams() // Used to initialize Task data
{
    // characterization parameters added here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
}

void REDDRAGONCheckCleanup::TaskSetup() // Hardware setup
{
    // Hardware setup should be done here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
}

void REDDRAGONCheckCleanup::DCVTaskExecute() // Used to execute a Task
{
    // Basic task attributes
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);

    // Dummy datalog so that the REDDRAGONCheckCleanup is not designated as untested ( SMC+ was showing the triangle result symbol)
    pDatalogger->DLogTestTitle("REDDRAGONCheckCleanup");
    for( int brickNum = 1; brickNum <= 2; ++brickNum )
    {
        IntS slotNum = RFDIAG.GetBrickSlot((RF_BRICK)brickNum);
        if (slotNum < 0)
            continue;
        if(!isBrickSelected(brickNum))
            continue;

        pDatalogger->DLogPassMessage((int)slotNum, 0, 0, "", "");
    }

    // Don't actually do anything here .. TaskGroupCleanup is done in TaskCleanup
}


void REDDRAGONCheckCleanup::TaskCleanup(bool is_reset) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

    REDDRAGONBase::TaskGroupCleanup(is_reset, REDDRAGON_DIAG_TYPE_CHECK);

    if(DCVTrace) cout << endl << "Exiting -> " << GetInternalName() << "::TaskCleanup()" << endl;

}

void REDDRAGONCheckCleanup::UpdateCharParams() // Used to update Char parameters
{
    // This function is called when the characterization parameters are modified and
    // should be used to validate the input values for the characterization parameters.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}


UDSTASK_CLASS(REDDRAGONCheckCleanup)


