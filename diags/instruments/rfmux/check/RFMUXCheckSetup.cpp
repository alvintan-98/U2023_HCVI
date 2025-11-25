// Copyright (C) COHU 2023
// All Rights Reserved
// Author: MC
// Date: June 14, 2023
// File: RFMUXCheckSetup.cpp
// Description: RFMUX DCV source file

#include "RFMUXCheckSetup.h"
#include "RFMUXCheckTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;
using namespace RFMUX;


void RFMUXCheckSetup::InitParams()               // Used to initialize Task data
{
    // characterization parameters added here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
    AddCharParameter("useAlb", "True = Use AutoCal, False = User defined LB", BoolS(true));
    AddCharParameter("ContinueOnCheckSetupFail", "TRUE = Continue Checker Tests on REDDRAGONCheckSetup fail.", BoolS(false));
    AddCharParameter("RfmuxTrace", "TRUE = Send Task Trace statements to dataviewer.", BoolS(false));
    AddCharParameter("RFDumpTrace", "TRUE = Send RFDump Info Trace statements to dataviewer.", BoolS(false));
    AddCharParameter("DebugReadDelay", "Units in Seconds", FloatS(0.0));
    AddCharParameter("TimeTrace", "TRUE = Send Time Trace statements to dataviewer.", BoolS(false));
    AddCharParameter("IgnoreHSBCalibrationState", "TRUE = Run with uncalibrated HSB(s). FALSE = Do not run if any HSB is uncalibrated.", BoolS(false));
    AddCharParameter("ForceExternalSourceCal", "TRUE = Force run External Source cal.", BoolS(false));
    AddCharParameter("PlotExternalSourceCalFactors", "TRUE = Plot External Source calfactors.", BoolS(false));
}

void RFMUXCheckSetup::TaskSetup()                // Hardware setup
{  
    RFMUX_TRACE("RFMUXCalSetup::TaskSetup", "ENTER")
    
    //Note: DoSerialMeasure and ReddragonTrace characterization parameters are read in TaskGroupSetup()
    RFMUXBase::TaskGroupSetup(RFMUX_DIAG_TYPE_CHECK);
//    AutoCalLbStatus = RF.OpenAutoCalLoadBoard(); 
//    X_Series_Inventory();
    RFMUX_TRACE("RFMUXCalSetup::TaskSetup", "EXIT")
}

void RFMUXCheckSetup::DCVTaskExecute()        // Used to execute a Task
{
    RFMUX_TRACE("RFMUXCheckSetup::DCVTaskExecute", "ENTER")
    
    // task start time
    StartTaskTimeTrace();
    
    TaskSetupPassed = true;
    
    TaskGroupHardwareChecks(RFMUX_DIAG_TYPE_CHECK);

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

    RFMUX_TRACE("RFMUXCheckSetup::DCVTaskExecute", "EXIT")
}


// The parameter is commented out to avoid compiler warnings re: unused args.
void RFMUXCheckSetup::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    RFMUX_TRACE("RFMUXCheckSetup::TaskCleanup", "ENTER")

    // Undo your hardware cleanup here. This function will be called in case of a user reset.

    RFMUX_TRACE("RFMUXCheckSetup::TaskCleanup", "EXIT")

}

void RFMUXCheckSetup::UpdateCharParams()         // Used to update Char parameters
{
    RFMUX_TRACE("RFMUXCheckSetup::UpdateCharParams", "ENTER")

    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.

    RFMUX_TRACE("RFMUXCheckSetup::UpdateCharParams", "EXIT")
}


UDSTASK_CLASS(RFMUXCheckSetup)

