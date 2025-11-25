/*
 * @file RFMUXVerifyCleanup.cpp
 * @par  Package: RFMUX
 * @par  Project: RFMUX
 * @par  Copyright (c) 2023, Cohu,  Inc.
 *
 *        Author                    Date                Description of change
 *===========================================================================
 *@author Venkat Kandasamy          04/27/2023           Created.
 *
 */

#include "RFMUXVerifyCleanup.h"
#include "RFMUXVerifyTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;


void RFMUXVerifyCleanup::InitParams()               // Used to initialize Task data
{
    RFMUX_TRACE("RFMUXVerifyCleanup::InitParams", "ENTER")

    // characterization parameters added here.

    RFMUX_TRACE("RFMUXVerifyCleanup::InitParams", "EXIT")
}

void RFMUXVerifyCleanup::TaskSetup()                // Hardware setup
{
    RFMUX_TRACE("RFMUXVerifyCleanup::TaskSetup", "ENTER")

    // Hardware setup should be done here.

    RFMUX_TRACE("RFMUXVerifyCleanup::TaskSetup", "EXIT")
}

void RFMUXVerifyCleanup::DCVTaskExecute()        // Used to execute a Task
{
    RFMUX_TRACE("RFMUXVerifyCleanup::DCVTaskExecute", "ENTER")


    RFMUX_TRACE("RFMUXVerifyCleanup::DCVTaskExecute", "EXIT")
}


void RFMUXVerifyCleanup::TaskCleanup(bool is_reset) // Cleanup hardware setup
{
    RFMUX_TRACE("RFMUXVerifyCleanup::TaskCleanup", "ENTER")

    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    RFMUXBase::TaskGroupCleanup(is_reset, RFMUX_DIAG_TYPE_VERIFY);
    
    RFMUX_TRACE("RFMUXVerifyCleanup::TaskCleanup", "EXIT")
}

void RFMUXVerifyCleanup::UpdateCharParams()         // Used to update Char parameters
{
    RFMUX_TRACE("RFMUXVerifyCleanup::UpdateCharParams", "ENTER")

    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.

    RFMUX_TRACE("RFMUXVerifyCleanup::UpdateCharParams", "EXIT")
}


UDSTASK_CLASS(RFMUXVerifyCleanup)

