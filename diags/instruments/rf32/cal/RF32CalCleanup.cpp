// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32CalCleanup.cpp
// Description: RF32 DCV source file
// 

#include "RF32CalCleanup.h"
#include "RF32CalTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;
using namespace std;


void RF32CalCleanup::InitParams()               // Used to initialize Task data
{
    // characterization parameters added here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
 }

void RF32CalCleanup::TaskSetup()                // Hardware setup
{
    // Hardware setup should be done here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
}

void RF32CalCleanup::DCVTaskExecute()        // Used to execute a Task
{ 
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

    // task start time
    StartTaskTimeTrace();

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);

    // Dummy datalog so that the RF32CalCleanup is not designated as untested ( SMC+ was showing the triangle result symbol)
    pDatalogger->DLogTestTitle( "RF32CalCleanup" );
    for( int brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); brickNum++ )
    {
        IntS slotNum = RFDIAG.GetBrickSlot( (RF_BRICK)brickNum );
        pDatalogger->DLogPassMessage((int)slotNum, 0, 0, "", "");
    }

    // mark task end time
    EndTaskTimeTrace();

    // Don't actually do anything here ... TaskGroupCleanup is done in TaskCleanup
}


void RF32CalCleanup::TaskCleanup(bool is_reset) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

    RF32Base::TaskGroupCleanup( is_reset, RF32_DIAG_TYPE_CAL );

    if( DCVTrace ) cout << "Exiting -> " << GetInternalName() << "::TaskCleanup()" << endl;

}

void RF32CalCleanup::UpdateCharParams()         // Used to update Char parameters
{
    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.
    if( DCVTrace ) std::cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}


UDSTASK_CLASS(RF32CalCleanup)


