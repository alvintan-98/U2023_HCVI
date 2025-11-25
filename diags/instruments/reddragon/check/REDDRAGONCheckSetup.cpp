// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: REDDRAGONCheckSetup.cpp
// Description: REDDRAGON DCV source file
//

#include "REDDRAGONCheckSetup.h"
#include "REDDRAGONCheckTestIDRegistry.h"      // for localRegistry[]
#include "registers/THCTL.h"  //for THCTL XDB info
#include "testerbus/manager/TesterBusIf.h"

using namespace DCV;
using namespace LTXC::THCTL::SEG2::THC;  //for TH_MISC



void REDDRAGONCheckSetup::InitParams() // Used to initialize Task data
{
    // characterization parameters added here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
    AddCharParameter("useAlb", "True = Use AutoCal, False = User defined LB", BoolS(true));
    AddCharParameter("ContinueOnCheckSetupFail", "TRUE = Continue Checker Tests on REDDRAGONCheckSetup fail.", BoolS(false));
    AddCharParameter("ReddragonTrace", "TRUE = Send Task Trace statements to dataviewer.", BoolS(false));
    AddCharParameter("RFDumpTrace", "TRUE = Send RFDump Info Trace statements to dataviewer.", BoolS(false));
    AddCharParameter("DebugReadDelay", "Units in Seconds", FloatS(0.0));
    AddCharParameter("TimeTrace", "TRUE = Send Time Trace statements to dataviewer.", BoolS(false));
    AddCharParameter("IgnoreHSBCalibrationState", "TRUE = Run with uncalibrated HSB(s). FALSE = Do not run if any HSB is uncalibrated.", BoolS(false));
    AddCharParameter("ForceExternalSourceCal", "TRUE = Force run External Source cal.", BoolS(false));
    AddCharParameter("PlotExternalSourceCalFactors", "TRUE = Plot External Source calfactors.", BoolS(false));
}

void REDDRAGONCheckSetup::TaskSetup() // Hardware setup
{
    // Hardware setup should be done here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;

    REDDRAGONBase::TaskGroupSetup(REDDRAGON_DIAG_TYPE_CHECK);

}

void REDDRAGONCheckSetup::DCVTaskExecute() // Used to execute a Task
{
    TaskSetupPassed = true;

    // Basic task attributes
    if(DCVTrace)
    {
        cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;
        cout << endl << "\tBASIC TASK ATTRIBUTES" << endl;
        cout << "\tInternalName: " << GetInternalName() << endl;
        cout << "\tExternalName: " << GetExternalName() << endl;
        cout << "\tDescription: " << GetDescription() << endl;
        cout << "\tStdfName: " << GetSTDFName() << endl;
    }

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);
    StringS     commentString;
    pDatalogger->DLogTestTitle("REDDRAGONCheckSetup");
    int         dlogTestID = 0;
    

    // For Phoenix only - check that the 10MHz on the THCTL is set to external
    std::string const& systemType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
    if(systemType.compare("PHX") == 0)
    {

        StringS       instrumentName;
        int           thctl_slot;
        LTXC::Core::Resource thcRsrc("_PHX_THCTL");

        for( int bucket = 0; bucket < MAX_BUCKET; bucket++ )
        {
            if(bucket == 0) thctl_slot    = FIRST_THCTL_SLOT;
            else if(bucket == 1) thctl_slot    = SECOND_THCTL_SLOT;

            if (!thcRsrc.constructMask(false)[thctl_slot]) continue;

            //Check for CLK_SEL bit being received by THCTL
            UnsignedS readData = 0;
            UnsignedS expectedData = 0;

            expectedData = TH_MISC_CLK_SEL;
            readData = UTL_SYSTEMDIAG::ReadRegister(TH_MISC, thctl_slot, 2);
            readData &= expectedData;

            dlogTestID += 10;
            if(readData == expectedData || using_sim)
            {
                IO.Print(commentString, "THCTL TH_MISC_CLK_SEL Read: 0x%x, Expected: 0x%x, external cable 10MHz connected", readData, expectedData);
                TaskPass &= pDatalogger->DLogPassMessage((int)thctl_slot, 0, dlogTestID, commentString, "");
            }
            else
            {
                IO.Print(commentString, "THCTL TH_MISC_CLK_SEL Read: 0x%x, Expected: 0x%x, external cable 10MHz NOT connected", readData, expectedData);
                TaskPass &= pDatalogger->DLogFailMessage((int)thctl_slot, 0, dlogTestID, commentString, "");
                TaskSetupPassed = false;
            }
        } // if ( systemType.compare("PHX")

    } // for (int bucket = 0

    // Check if the AutoCalLoadBoard is open
    for( int brickNum = 1; brickNum <= 2; ++brickNum )
    {
        dlogTestID += 10;
        IntS slotNum = RFDIAG.GetBrickSlot((RF_BRICK)brickNum);
        if (slotNum < 0)
            continue;
        if(!isBrickSelected(brickNum))
            continue;
        if(AutoCalLbStatus == RF_AUTOCAL_OK || using_sim)
        {
            TaskPass &= pDatalogger->DLogPassMessage((int)slotNum, 0, dlogTestID, "PASSED: Auto Cal Loadboard Open", "");
        }
        else
        {
            TaskPass &= pDatalogger->DLogFailMessage((int)slotNum, 0, dlogTestID, "FAILED: Auto Cal Loadboard Open", "");
            TaskSetupPassed = false;
        }
    
    }
    REDDRAGON_TRACE( "AutoCalLbStatus", AutoCalLbStatus)

    // Check if the SWGs are calibrated
    for( int brickNum = 1; brickNum <= 2; ++brickNum )
    {
        dlogTestID += 10;
        IntS slotNum = RFDIAG.GetBrickSlot((RF_BRICK)brickNum);
        PinM rfPin = GetFirstPinForBrick(brickNum);
        if (slotNum < 0)
            continue;
        if(!isBrickSelected(brickNum))
            continue;
        if(SWGsAreCalibrated || using_sim)
        {
            TaskPass &= pDatalogger->DLogPassMessage((int)slotNum, 0, dlogTestID, "PASSED: SWG Calibration", "");
        }
        else
        {
            if(IgnoreHSBCalibrationState)
            {
                TaskPass &= pDatalogger->DLogPassMessage((int)slotNum, 0, dlogTestID, "FAILED: SWG Calibration but the user has chosen to ignore the failure", "");
            }
            else
            {
                TaskPass &= pDatalogger->DLogFailMessage((int)slotNum, 0, dlogTestID, "FAILED: SWG Calibration", "");
                TaskSetupPassed = false;
            }
        }

        // Check the SGS Kernal Version
        TaskPass &= CheckSGSKernalVersion(rfPin);
    }
    
    // Check the 10MHz cable to the Autoloadboard
    bool is8GHzMeasure = false;
    FloatS maxMsrFreq = RFDIAG.GetMaxMeasureFrequency();
    if( maxMsrFreq == 8.0e9)
        is8GHzMeasure = true;

    if( is8GHzMeasure || using_sim )
    {
        for( int brickNum = 1; brickNum <= 2; ++brickNum )
        {
            IntS slotNum = RFDIAG.GetBrickSlot((RF_BRICK)brickNum);
            if (slotNum < 0)
                continue;
            if(!isBrickSelected(brickNum))
                continue;

            bool AutoLB10MHzCablePresent = CheckAutoLB10MHzCable();
            int testID10MHz = 5000;
            if( AutoLB10MHzCablePresent || using_sim )
            {
                TaskPass &= pDatalogger->DLogPassMessage((int)slotNum, 0, testID10MHz, "PASSED: RF32 AutoLoadBoard 10MHz Cable Check", "");
            }
            else
            {
                TaskPass &= pDatalogger->DLogFailMessage((int)slotNum, 0, testID10MHz, "FAILED: RF32 AutoLoadBoard 10MHz Cable Check. Make sure that 10Mhz Reference Clock Cable is connected to RF32 Autoloadboard.", "");
                TaskSetupPassed = false;
            }
        }
    }

    // Check the module monitors
    TaskPass &= CheckTempMonitors();
    
    // datalogs the inventory information presented from X_Series_Inventory().
    REDDRAGONBase::dlog_inventory();

	if (!TaskPass) 
		TaskSetupPassed = false;

    // Don't actually do anything setup here .. TaskGroupSetup is called in TaskSetup
}


// The parameter is commented out to avoid compiler warnings re: unused args.
void REDDRAGONCheckSetup::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;
}

void REDDRAGONCheckSetup::UpdateCharParams() // Used to update Char parameters
{
    // This function is called when the characterization parameters are modified and
    // should be used to validate the input values for the characterization parameters.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}


UDSTASK_CLASS(REDDRAGONCheckSetup)


