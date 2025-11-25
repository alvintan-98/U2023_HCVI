/*
 * @file RFMUXVerifySetup.cpp
 * @par  Package: RFMUX
 * @par  Project: RFMUX
 * @par  Copyright (c) 2023, Cohu,  Inc.
 *
 *        Author                    Date                Description of change
 *===========================================================================
 *@author Venkat Kandasamy          04/27/2023           Created.
 *
 */


#include "RFMUXVerifySetup.h"
#include "RFMUXVerifyTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;

void RFMUXVerifySetup::InitParams()               // Used to initialize Task data
{
    RFMUX_TRACE("RFMUXVerifySetup::InitParams", "ENTER")

    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

    // characterization parameters added here.
    AddCharParameter("useAlb", "TRUE = Use AutoCal, False = User Defined LB", BoolS(true));
    AddCharParameter("DoSerialMeasure", "TRUE=Override default Parallel measurements and perform Serial measurements instead for the Group of Tasks.", BoolS(false));
    AddCharParameter("RfmuxTrace",   "TRUE = Send Task Trace statements to dataviewer.", BoolS(false));
    AddCharParameter("RFDumpTrace", "TRUE = Send RFDump Info Trace statements to dataviewer.", BoolS(false));
    AddCharParameter("DebugReadDelay", "Units in Seconds", FloatS(0.0));
    AddCharParameter("TimeTrace", "TRUE = Send Time Trace statements to dataviewer.", BoolS(false));
    AddCharParameter("IgnoreHSBCalibrationState", "TRUE = Run with uncalibrated HSB(s). FALSE = Do not run if any HSB is uncalibrated.", BoolS(false));
    AddCharParameter("Enable_HIGH_SNR", "TRUE = RF_PERFORMANCE_HIGH_SNR. FALSE = RF_PERFORMANCE_HIGH_LINEARITY.", BoolS(false));
    AddCharParameter("ForceExternalSourceCal", "TRUE = Force run External Source cal.", BoolS(false));
    AddCharParameter("PlotExternalSourceCalFactors", "TRUE = Plot External Source calfactors.", BoolS(false));    

    RFMUX_TRACE("RFMUXVerifySetup::InitParams", "EXIT")
}

void RFMUXVerifySetup::TaskSetup()                // Hardware setup
{
    RFMUX_TRACE("RFMUXVerifySetup::TaskSetup", "ENTER")

    // Hardware setup should be done here.
    // task start time
    StartTaskTimeTrace();

    RFMUXBase::TaskGroupSetup(RFMUX_DIAG_TYPE_VERIFY);

    // mark task end time
    EndTaskTimeTrace();

    RFMUX_TRACE("RFMUXVerifySetup::TaskSetup", "EXIT")
}

void RFMUXVerifySetup::DCVTaskExecute()        // Used to execute a Task
{
    RFMUX_TRACE("RFMUXVerifySetup::DCVTaskExecute", "ENTER")
    
    // task start time
    StartTaskTimeTrace();
    
    TaskSetupPassed = true;
    
    TaskGroupHardwareChecks(RFMUX_DIAG_TYPE_VERIFY);

    // Check the module monitors
    TaskPass &= CheckTempMonitors();
    // datalogs the inventory information presented from X_Series_Inventory().
    RFMUXBase::dlog_inventory();

    // Don't actually do anything else here ... See TaskGroupSetup which is done in TaskSetup
	if (!TaskPass) 
		TaskSetupPassed = false;

    IF_TESTER RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX); 

    // mark task end time
    EndTaskTimeTrace();

    RFMUX_TRACE("RFMUXVerifySetup::DCVTaskExecute", "EXIT")
}


void RFMUXVerifySetup::TaskCleanup(bool is_reset) // Cleanup hardware setup
{
    RFMUX_TRACE("RFMUXVerifySetup::TaskCleanup", "ENTER")

    // Undo your hardware cleanup here. This function will be called in case of a user reset.

    RFMUX_TRACE("RFMUXVerifySetup::TaskCleanup", "EXIT")
}

void RFMUXVerifySetup::UpdateCharParams()         // Used to update Char parameters
{
    RFMUX_TRACE("RFMUXVerifySetup::UpdateCharParams", "ENTER")

    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.

    RFMUX_TRACE("RFMUXVerifySetup::UpdateCharParams", "EXIT")
}


UDSTASK_CLASS(RFMUXVerifySetup)

