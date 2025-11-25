// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: REDDRAGONCalSetup.cpp
// Description: REDDRAGON DCV source file
//

#include "REDDRAGONCalSetup.h"
#include "REDDRAGONCalTestIDRegistry.h"      // for localRegistry[]
#include "registers/THCTL.h"  //for THCTL XDB info
#include "testerbus/manager/TesterBusIf.h"

using namespace DCV;
using namespace LTXC::THCTL::SEG2::THC;  //for TH_MISC


void REDDRAGONCalSetup::InitParams()               // Used to initialize Task data
{
    REDDRAGON_TRACE("REDDRAGONCalSetup::InitParams", "ENTER")

    // characterization parameters added here.
    AddCharParameter("DoSerialMeasure", "For all Tasks in Group(where possible), TRUE = measure serially, FALSE = measurement in Parallel.", BoolS(true));
    AddCharParameter("AlwaysSaveCalFile", "TRUE=Save a failing calfile ( original file is renamed with _Backup suffix), FALSE=failing calfile is saved with _Fail suffix.", BoolS(false));

    AddCharParameter("useAlb", "TRUE = Send Task Trace statements to dataviewer.", BoolS(true));
    AddCharParameter("ReddragonTrace", "TRUE = Send Task Trace statements to dataviewer.", BoolS(false));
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

    REDDRAGON_TRACE("REDDRAGONCalSetup::InitParams", "EXIT")
}

void REDDRAGONCalSetup::TaskSetup()                // Hardware setup
{
    REDDRAGON_TRACE("REDDRAGONCalSetup::TaskSetup", "ENTER")

    // Hardware setup should be done here.

    //Note: DoSerialMeasure and ReddragonTrace characterization parameters are read in TaskGroupSetup()
    REDDRAGONBase::TaskGroupSetup(REDDRAGON_DIAG_TYPE_CAL);

    REDDRAGON_TRACE("REDDRAGONCalSetup::TaskSetup", "EXIT")
}

void REDDRAGONCalSetup::DCVTaskExecute()        // Used to execute a Task
{
    REDDRAGON_TRACE("REDDRAGONCalSetup::DCVTaskExecute", "ENTER")

    TaskSetupPassed = true;

    // task start time
    StartTaskTimeTrace();

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);
    pDatalogger->DLogTestTitle("REDDRAGONCalSetup");
    int           dlogTestID = 0;
    StringS     commentString;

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
    if(ReddragonTrace) cout << endl << "AutoCalLbStatus= " << AutoCalLbStatus << endl;

    // Check if the SWGs are installed
    if(SWGsAreInstalled || using_sim)
    {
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
        } //for brickNum.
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

    // Don't actually do anything else here ... See TaskGroupSetup which is done in TaskSetup
	if (!TaskPass) 
		TaskSetupPassed = false;

    // mark task end time
    EndTaskTimeTrace();

    REDDRAGON_TRACE("REDDRAGONCalSetup::DCVTaskExecute", "EXIT")
}


// The parameter is commented out to avoid compiler warnings re: unused args.
void REDDRAGONCalSetup::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    REDDRAGON_TRACE("REDDRAGONCalSetup::TaskCleanup", "ENTER")

    // Undo your hardware cleanup here. This function will be called in case of a user reset.

    REDDRAGON_TRACE("REDDRAGONCalSetup::TaskCleanup", "EXIT")
}

void REDDRAGONCalSetup::UpdateCharParams()         // Used to update Char parameters
{
    REDDRAGON_TRACE("REDDRAGONCalSetup::UpdateCharParams", "ENTER")

    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.

    REDDRAGON_TRACE("REDDRAGONCalSetup::UpdateCharParams", "EXIT")
}



UDSTASK_CLASS(REDDRAGONCalSetup)

