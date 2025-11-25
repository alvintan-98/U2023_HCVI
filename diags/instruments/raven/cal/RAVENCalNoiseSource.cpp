// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: RAVENCalNoiseSource.cpp
// Description: RAVEN DCV source file
//

#include "RAVENCalNoiseSource.h"
#include "RAVENCalTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;


void RAVENCalNoiseSource::InitParams()               // Used to initialize Task data
{
    RAVEN_TRACE("RAVENCalNoiseSource::InitParams", "ENTER")

    // characterization parameters added here.

    RAVEN_TRACE("RAVENCalNoiseSource::InitParams", "EXIT")
}

void RAVENCalNoiseSource::TaskSetup()                // Hardware setup
{
    RAVEN_TRACE("RAVENCalNoiseSource::TaskSetup", "ENTER")

    // Hardware setup should be done here.

    RAVEN_TRACE("RAVENCalNoiseSource::TaskSetup", "EXIT")
}

void RAVENCalNoiseSource::DCVTaskExecute()        // Used to execute a Task
{
    RAVEN_TRACE("RAVENCalNoiseSource::DCVTaskExecute", "ENTER")

    // SPR139307: RAVEN diagnostics must fail if the AutoLoadBoard fails it's Open API - RAVEN Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if(TaskSetupPassed == false) return;

    // task start time
    StartTaskTimeTrace();

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);

    StringS rfTitle = "RAVEN Noise Source Calibration";
    cout << "test -1" << endl;
    // pDatalogger->DLogTestTitle( rfTitle);
    cout << "test 0" << endl;

    //TODO enable when it does not hang
    RAVENCal_NoiseSource();
    test();

    // mark task end time
    EndTaskTimeTrace();

    RAVEN_TRACE("RAVENCalNoiseSource::DCVTaskExecute", "EXIT")
}


// The parameter is commented out to avoid compiler warnings re: unused args.
void RAVENCalNoiseSource::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    RAVEN_TRACE("RAVENCalNoiseSource::TaskCleanup", "ENTER")

    // Undo your hardware cleanup here. This function will be called in case of a user reset.
     DSP.DeleteAllWaveforms();

    RAVEN_TRACE("RAVENCalNoiseSource::TaskCleanup", "EXIT")
}

void RAVENCalNoiseSource::UpdateCharParams()         // Used to update Char parameters
{
    RAVEN_TRACE("RAVENCalNoiseSource::UpdateCharParams", "ENTER")

    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.

    RAVEN_TRACE("RAVENCalNoiseSource::UpdateCharParams", "EXIT")
}


void RAVENCalNoiseSource::test()
{
    RAVEN_TRACE("RAVENCalNoiseSource::test", "ENTER")
    cout << "In side Test" << endl;
    RAVEN_TRACE("RAVENCalNoiseSource::test", "EXIT")
}

void RAVENCalNoiseSource::RAVENCal_NoiseSource()
{
    RAVEN_TRACE("RAVENCalNoiseSource::RAVENCal_NoiseSource", "ENTER")

    RAVEN_TRACE("RAVENCalNoiseSource::RAVENCal_NoiseSource", "EXIT")
}

UDSTASK_CLASS(RAVENCalNoiseSource)


