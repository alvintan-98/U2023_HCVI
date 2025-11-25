// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: RAVENVerifyNoiseSource.cpp
// Description: RAVEN DCV source file
//

#include "RAVENVerifyNoiseSource.h"
#include "RAVENVerifyTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;


void RAVENVerifyNoiseSource::InitParams()               // Used to initialize Task data
{
    // characterization parameters added here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
}

void RAVENVerifyNoiseSource::TaskSetup()                // Hardware setup
{
    // Hardware setup should be done here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
}

void RAVENVerifyNoiseSource::DCVTaskExecute()        // Used to execute a Task
{
    // SPR139307: RAVEN diagnostics must fail if the AutoLoadBoard fails it's Open API - RAVEN Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if(TaskSetupPassed == false) return;

    // Basic task attributes
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

    // task start time
    StartTaskTimeTrace();

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);

    // mark task end time
    EndTaskTimeTrace();
}


// The parameter is commented out to avoid compiler warnings re: unused args.
void RAVENVerifyNoiseSource::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{

    DSP.DeleteAllWaveforms();
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;
}

void RAVENVerifyNoiseSource::UpdateCharParams()         // Used to update Char parameters
{
    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}


UDSTASK_CLASS(RAVENVerifyNoiseSource)


