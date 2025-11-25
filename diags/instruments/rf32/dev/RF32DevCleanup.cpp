// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32DevCleanup.cpp
// Description: RF32 DCV source file
// 


#include "RF32DevCleanup.h"
#include "RF32DevTestIDRegistry.h"      // for localRegistry[]

using namespace std;

void RF32DevCleanup::InitParams()               // Used to initialize Task data
{
    // characterization parameters added here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
 }

void RF32DevCleanup::TaskSetup()                // Hardware setup
{
    // Hardware setup should be done here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
}

void RF32DevCleanup::DCVTaskExecute()        // Used to execute a Task
{

    // Basic task attributes
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

    IntS argInt = 1;
    PrintArg( argInt );

    ++RF32Base::S_RF32BaseVal;
    PrintArg( RF32Base::S_RF32BaseVal );

    if( DCVTrace ) 
    {
        cout << endl << "\tBASIC TASK ATTRIBUTES" << endl;
        cout << "\tInternalName: " << GetInternalName() << endl;
        cout << "\tExternalName: " << GetExternalName() << endl;
        cout << "\tDescription: " << GetDescription() << endl;
        cout << "\tStdfName: " << GetSTDFName() << endl;
    }

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);

    // Dummy datalog so that the RF32DevCleanup is not designated as untested ( SMC+ was showing the triangle result symbol)
    pDatalogger->DLogTestTitle( "RF32DevCleanup" );
    for( int brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); brickNum++ )
    {
        IntS slotNum = RFDIAG.GetBrickSlot( (RF_BRICK)brickNum );
        pDatalogger->DLogPassMessage((int)slotNum, 0, 0, "", "");
    }


    // Don't actually do anything here ... TaskGroupCleanup is done in TaskCleanup

}


void RF32DevCleanup::TaskCleanup(bool is_reset) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

    RF32Base::TaskGroupCleanup( is_reset, RF32_DIAG_TYPE_DEV);

    if( DCVTrace ) cout << endl << "Exiting -> " << GetInternalName() << "::TaskCleanup()" << endl;

}

void RF32DevCleanup::UpdateCharParams()         // Used to update Char parameters
{
    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}


UDSTASK_CLASS(RF32DevCleanup)


