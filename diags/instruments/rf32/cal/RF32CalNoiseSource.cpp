// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32CalNoiseSource.cpp
// Description: RF32 DCV source file
// 

#include "RF32CalNoiseSource.h"
#include "RF32CalTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;
using namespace std;


void RF32CalNoiseSource::InitParams()               // Used to initialize Task data
{
    // characterization parameters added here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
 }

void RF32CalNoiseSource::TaskSetup()                // Hardware setup
{
    
    // Hardware setup should be done here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
}

void RF32CalNoiseSource::DCVTaskExecute()        // Used to execute a Task
{   
    // Basic task attributes
    if( DCVTrace )  cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

    // SPR139307: RF32 diagnostics must fail if the AutoLoadBoard fails it's Open API - RF32 Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if( TaskSetupPassed==false ) return;

    // task start time
    StartTaskTimeTrace();

	// Use generic datalogger
	pDatalogger->useRegistry(localRegistry);

    if( DCVTrace ) 
    {
        cout << endl << "\tBASIC TASK ATTRIBUTES" << endl;
        cout << "\tInternalName: " << GetInternalName() << endl;
        cout << "\tExternalName: " << GetExternalName() << endl;
        cout << "\tDescription: " << GetDescription() << endl;
        cout << "\tStdfName: " << GetSTDFName() << endl;
    }

    StringS rfTitle = "RF32 Noise Source Calibration";
cout<<"test -1"<<endl;
   // pDatalogger->DLogTestTitle( rfTitle);
cout<<"test 0"<<endl;

    //TODO enable when it does not hang
     RF32Cal_NoiseSource(); 
    test();

    // mark task end time
    EndTaskTimeTrace();
}


// The parameter is commented out to avoid compiler warnings re: unused args.
void RF32CalNoiseSource::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;
}

void RF32CalNoiseSource::UpdateCharParams()         // Used to update Char parameters
{
    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}


void RF32CalNoiseSource::test()
{
    cout<<"In side Test"<<endl;
}

void RF32CalNoiseSource::RF32Cal_NoiseSource()
{

   
}

UDSTASK_CLASS(RF32CalNoiseSource)


