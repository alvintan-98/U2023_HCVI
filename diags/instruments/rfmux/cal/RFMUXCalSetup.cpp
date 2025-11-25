// Copyright (C) COHU 2023
//               All Rights Reserved
// Author: MK
// Date: Mar 22, 2023
// File: RFMUXCalSetup.cpp
// Description: RFMUX DCV source file
//

#include "RFMUXCalSetup.h"
#include "RFMUXCalTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;


void RFMUXCalSetup::InitParams()               // Used to initialize Task data
{
    RFMUX_TRACE("RFMUXCalSetup::InitParams", "ENTER")

    // characterization parameters added here.
    AddCharParameter("DoSerialMeasure", "For all Tasks in Group(where possible), TRUE = measure serially, FALSE = measurement in Parallel.", BoolS(true));
    AddCharParameter("AlwaysSaveCalFile", "TRUE=Save a failing calfile ( original file is renamed with _Backup suffix), FALSE=failing calfile is saved with _Fail suffix.", BoolS(false));

    AddCharParameter("useAlb", "TRUE = Send Task Trace statements to dataviewer.", BoolS(true));
    AddCharParameter("RfmuxTrace", "TRUE = Send Task Trace statements to dataviewer.", BoolS(false));
    AddCharParameter("RFDumpTrace", "TRUE = Send RFDump Info Trace statements to dataviewer.", BoolS(false));
    AddCharParameter("DebugReadDelay", "Units in Seconds", FloatS(0.0));
    AddCharParameter("TimeTrace", "TRUE = Send Time Trace statements to dataviewer.", BoolS(false));
    AddCharParameter("Override_DownConvertCaptureSize", "Val>0 overrides the programmed value", UnsignedS(0));
    AddCharParameter("Override_DownConvertIfFreq", "Val>0.0 overrides the programmed value", FloatS(0.0));
    AddCharParameter("Override_DownConvertSampleFreq", "Val>0.0 overrides the programmed value", FloatS(0.0));
    AddCharParameter("Override_DownConvertNumUtps", "Val>0 overrides the programmed value", UnsignedS(0));
    AddCharParameter("Override_DownConvertCapturesPerLoop", "Val>0 overrides the programmed value", UnsignedS(0));
    AddCharParameter("Override_DownConvertLevelSettleTime", "Val>0.0 overrides the programmed value", FloatS(0.0));
    AddCharParameter("DownConvertEnabled", "FALSE = Disable DownConversion and use ReadPower instead.", BoolS(false));
    AddCharParameter("IgnoreHSBCalibrationState", "TRUE = Run with uncalibrated HSB(s). FALSE = Do not run if any HSB is uncalibrated.", BoolS(false));
    AddCharParameter("ForceExternalSourceCal", "TRUE = Force run External Source cal.", BoolS(false));
    AddCharParameter("PlotExternalSourceCalFactors", "TRUE = Plot External Source calfactors.", BoolS(false));

    RFMUX_TRACE("RFMUXCalSetup::InitParams", "EXIT")
}

void RFMUXCalSetup::TaskSetup()                // Hardware setup
{
    RFMUX_TRACE("RFMUXCalSetup::TaskSetup", "ENTER")

    // Hardware setup should be done here.

    //Note: DoSerialMeasure and ReddragonTrace characterization parameters are read in TaskGroupSetup()
    RFMUXBase::TaskGroupSetup(RFMUX_DIAG_TYPE_CAL);

    RFMUX_TRACE("RFMUXCalSetup::TaskSetup", "EXIT")
}

void RFMUXCalSetup::DCVTaskExecute()        // Used to execute a Task
{
    RFMUX_TRACE("RFMUXCalSetup::DCVTaskExecute", "ENTER")
    
    // task start time
    StartTaskTimeTrace();
    
    TaskSetupPassed = true;
    
    TaskGroupHardwareChecks(RFMUX_DIAG_TYPE_CAL);
    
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

    RFMUX_TRACE("RFMUXCalSetup::DCVTaskExecute", "EXIT")
}


// The parameter is commented out to avoid compiler warnings re: unused args.
void RFMUXCalSetup::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    RFMUX_TRACE("RFMUXCalSetup::TaskCleanup", "ENTER")

    // Undo your hardware cleanup here. This function will be called in case of a user reset.

    RFMUX_TRACE("RFMUXCalSetup::TaskCleanup", "EXIT")
}

void RFMUXCalSetup::UpdateCharParams()         // Used to update Char parameters
{
    RFMUX_TRACE("RFMUXCalSetup::UpdateCharParams", "ENTER")

    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.

    RFMUX_TRACE("RFMUXCalSetup::UpdateCharParams", "EXIT")
}



UDSTASK_CLASS(RFMUXCalSetup)

