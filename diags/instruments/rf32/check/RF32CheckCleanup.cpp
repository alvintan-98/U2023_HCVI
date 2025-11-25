// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32CheckCleanup.cpp
// Description: RF32 DCV source file
// 

#include "RF32CheckCleanup.h"
#include "RF32CheckTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;
using namespace std;



void RF32CheckCleanup::InitParams() // Used to initialize Task data
{
    // characterization parameters added here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
 }

void RF32CheckCleanup::TaskSetup() // Hardware setup
{
    // Hardware setup should be done here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
}

void RF32CheckCleanup::DCVTaskExecute() // Used to execute a Task
{
    // Basic task attributes
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

	// Use generic datalogger
	pDatalogger->useRegistry(localRegistry);

    // Dummy datalog so that the RF32CheckCleanup is not designated as untested ( SMC+ was showing the triangle result symbol)
    pDatalogger->DLogTestTitle( "RF32CheckCleanup" );
    for( int brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); brickNum++ )
    {
        IntS slotNum = RFDIAG.GetBrickSlot( (RF_BRICK)brickNum );
        pDatalogger->DLogPassMessage((int)slotNum, 0, 0, "", "");
    }

    // Don't actually do anything here .. TaskGroupCleanup is done in TaskCleanup  
}


void RF32CheckCleanup::TaskCleanup(bool is_reset) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

    RF32Base::TaskGroupCleanup( is_reset, RF32_DIAG_TYPE_CHECK );

    if( DCVTrace ) cout << endl << "Exiting -> " << GetInternalName() << "::TaskCleanup()" << endl;

}

void RF32CheckCleanup::UpdateCharParams() // Used to update Char parameters
{
    // This function is called when the characterization parameters are modified and 
    // should be used to validate the input values for the characterization parameters.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}


UDSTASK_CLASS(RF32CheckCleanup)


