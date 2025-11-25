// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32CalSetup.cpp
// Description: RF32 DCV source file
// 

#include "RF32CalSetup.h"
#include "RF32CalTestIDRegistry.h"      // for localRegistry[]
#include "registers/THCTL.h"  //for THCTL XDB info
#include "testerbus/manager/TesterBusIf.h"

using namespace DCV;
using namespace LTXC::THCTL::SEG2::THC;  //for TH_MISC
using namespace std;


void RF32CalSetup::InitParams()               // Used to initialize Task data
{
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

    // characterization parameters added here.
    AddCharParameter( "DoSerialMeasure", "For all Tasks in Group(where possible), TRUE = measure serially, FALSE = measurement in Parallel.", BoolS(false));
    AddCharParameter( "AlwaysSaveCalFile", "TRUE=Save a failing calfile ( original file is renamed with _Backup suffix, FALSE=failing calfile is saved with _Fail suffix.", BoolS(false));

    AddCharParameter( "TaskTrace", "TRUE = Send Task Trace statements to dataviewer.", BoolS(false));
    AddCharParameter( "RFDumpTrace", "TRUE = Send RFDump Info Trace statements to dataviewer.", BoolS(false));
    AddCharParameter( "TimeTrace", "TRUE = Send Time Trace statements to dataviewer.", BoolS(false));
    AddCharParameter( "Override_DownConvertCaptureSize", "Val>0 overrides the programmed value", UnsignedS(0));
    AddCharParameter( "Override_DownConvertIfFreq", "Val>0.0 overrides the programmed value", FloatS(0.0));
	AddCharParameter( "Override_DownConvertSampleFreq", "Val>0.0 overrides the programmed value", FloatS(0.0));
	AddCharParameter( "Override_DownConvertNumUtps", "Val>0 overrides the programmed value", UnsignedS(0));
	AddCharParameter( "Override_DownConvertCapturesPerLoop", "Val>0 overrides the programmed value", UnsignedS(0));
	AddCharParameter( "Override_DownConvertLevelSettleTime", "Val>0.0 overrides the programmed value", FloatS(0.0));
	AddCharParameter( "DownConvertEnabled", "FALSE = Disable DownConversion and use ReadPower instead.", BoolS(true));
	AddCharParameter( "IgnoreHSBCalibrationState", "TRUE = Run with uncalibrated HSB(s). FALSE = Do not run if any HSB is uncalibrated.", BoolS(false));
    AddCharParameter( "EnableDIGHBStep3", "TRUE = Step3(EnableConverter2). FALSE = Step2(HSB Equiv.).", BoolS(true));
    AddCharParameter( "ScaSrc_LimitFocusedFrequenciesTo6GHz", "TRUE = Limit Focused Frequencies To 6GHz. FALSE = Allow Focused Frequencies Above 6GHz.", BoolS(true));

}

void RF32CalSetup::TaskSetup()                // Hardware setup
{
    // Hardware setup should be done here.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;

    //Note: DoSerialMeasure and TaskTrace characterization parameters are read in TaskGroupSetup()
    RF32Base::TaskGroupSetup(RF32_DIAG_TYPE_CAL);
}

void RF32CalSetup::DCVTaskExecute()        // Used to execute a Task
{
    TaskSetupPassed = true;

    // Basic task attributes
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

    // task start time
    StartTaskTimeTrace();

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);
    pDatalogger->DLogTestTitle( "RF32CalSetup" );
    int           dlogTestID = 0;
    StringS     commentString;

    // For Phoenix only - check that the 10MHz on the THCTL is set to external
    std::string const &systemType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
    if( systemType.compare("PHX") == 0 )
    {

        StringS       instrumentName;
        int           thctl_slot;
        LTXC::Core::Resource thcRsrc("_PHX_THCTL");

        for( int bucket = 0; bucket < MAX_BUCKET; bucket++ )
        {
            if( bucket == 0 )
                thctl_slot    = FIRST_THCTL_SLOT;
            else if( bucket == 1 )
                thctl_slot    = SECOND_THCTL_SLOT;

            if (!thcRsrc.constructMask(false)[thctl_slot]) continue;

            //Check for CLK_SEL bit being received by THCTL
            UnsignedS readData = 0;
            UnsignedS expectedData = 0;

            expectedData = TH_MISC_CLK_SEL;
            readData = UTL_SYSTEMDIAG::ReadRegister(TH_MISC, thctl_slot, 2);
            readData &= expectedData;

            dlogTestID += 10;
            if( readData == expectedData || using_sim)
            {
                IO.Print(commentString, "THCTL TH_MISC_CLK_SEL Read: 0x%x, Expected: 0x%x, external cable 10MHz connected", readData, expectedData );
                TaskPass &= pDatalogger->DLogPassMessage((int)thctl_slot, 0, dlogTestID, commentString, "");
            }
            else
            {
                IO.Print(commentString, "THCTL TH_MISC_CLK_SEL Read: 0x%x, Expected: 0x%x, external cable 10MHz NOT connected", readData, expectedData );
                TaskPass &= pDatalogger->DLogFailMessage((int)thctl_slot, 0, dlogTestID, commentString, "");
                TaskSetupPassed = false;
            }
        } // if ( systemType.compare("PHX")

    } // for (int bucket = 0

	// Check if the AutoCalLoadBoard is open
    for( int brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); brickNum++ )
    {
        dlogTestID += 10;
        IntS slotNum = RFDIAG.GetBrickSlot( (RF_BRICK)brickNum );

        if( AutoCalLbStatus==RF_AUTOCAL_OK || using_sim)
        {
            TaskPass &= pDatalogger->DLogPassMessage((int)slotNum, 0, dlogTestID, "PASSED: Auto Cal Loadboard Open", "");
        }
        else
        {
            TaskPass &= pDatalogger->DLogFailMessage((int)slotNum, 0, dlogTestID, "FAILED: Auto Cal Loadboard Open", "");
            TaskSetupPassed = false;
        }
    }
    if( TaskTrace ) cout << endl << "AutoCalLbStatus= " << AutoCalLbStatus << endl;

	// Check if the SWGs are installed
    if (SWGsAreInstalled || using_sim)
    {
        // Check if the SWGs are calibrated
    	for( int brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); brickNum++ )
    	{
    		dlogTestID += 10;
    		IntS slotNum = RFDIAG.GetBrickSlot( (RF_BRICK)brickNum );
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
        }//for brickNum.
    }

	if( IsDIGHB )
	{
		// DIGHB does not require calibration
	}
	else
	{
	// Check if the DIGHSBs are calibrated
	for( int brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); brickNum++ )
	{
		dlogTestID += 10;
		IntS slotNum = RFDIAG.GetBrickSlot( (RF_BRICK)brickNum );
			if(DIGHSBsAreCalibrated || using_sim)
		{
			TaskPass &= pDatalogger->DLogPassMessage((int)slotNum, 0, dlogTestID, "PASSED: DIGHSB Calibration", "");
		}
		else
		{
			if(IgnoreHSBCalibrationState)
			{
					TaskPass &= pDatalogger->DLogPassMessage((int)slotNum, 0, dlogTestID, "FAILED: DIGHSB Calibration, But the user has chosen to ignore the failure", "");
			}
			else
			{
				TaskPass &= pDatalogger->DLogFailMessage((int)slotNum, 0, dlogTestID, "FAILED: DIGHSB Calibration", "");
				TaskSetupPassed = false;
			}
		}
	}
	}


    
    // Check the 10MHz cable to the Autoloadboard
    bool AutoLB10MHzCablePresent = CheckAutoLB10MHzCable();
    dlogTestID += 10;
    if( AutoLB10MHzCablePresent || using_sim )
    {
        TaskPass &= pDatalogger->DLogPassMessage( -1, 0, dlogTestID, "PASSED: RF32 AutoLoadBoard 10MHz Cable Check", "");
    }
    else
    {
        TaskPass &= pDatalogger->DLogFailMessage( -1, 0, dlogTestID, "FAILED: RF32 AutoLoadBoard 10MHz Cable Check. Make sure that 10Mhz Reference Clock Cable is connected to RF32 Autoloadboard.", "");
        TaskSetupPassed = false;
    }

    // Check the module monitors
    CheckTempMonitors();  
   
    // Check the SGS Kernal Version
    CheckSGSKernalVersion();         


    // Don't actually do anything else here ... See TaskGroupSetup which is done in TaskSetup 
    TaskSetupPassed==true;

    // mark task end time
    EndTaskTimeTrace();
}


// The parameter is commented out to avoid compiler warnings re: unused args.
void RF32CalSetup::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if( DCVTrace ) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;
}

void RF32CalSetup::UpdateCharParams()         // Used to update Char parameters
{
    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.
    if( DCVTrace ) std::cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}



UDSTASK_CLASS(RF32CalSetup)

