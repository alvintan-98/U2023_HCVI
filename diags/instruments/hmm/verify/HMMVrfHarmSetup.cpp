// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: July 21, 2014
// File: HMMVrfHarmSetup.cpp
// Description: HMM DCV source file
// 

#include "HMMVrfHarmSetup.h"
#include "HMMVrfHarmTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;

// This method is where parameters are initialized.
void HMMVrfHarmSetup::InitParams()               
{
    HMM_TRACE_BEGIN("InitParams")

    // Add characterization parameters here.
    AddCharParameter( "HMMTrace", "TRUE = Send HMMTrace statements to dataviewer. ", BoolS(false));
    AddCharParameter( "DRVTrace", "TRUE = Sets RF32_DEBUG_INFO and RF32_DEBUG_TRACE. ", BoolS(false));
    AddCharParameter( "DoSerialMeasure", "For all Tasks in Group, TRUE = Where possible do measurements serially vs parallel. ", BoolS(false));
	AddCharParameter( "ContinueOnSetupFail", "TRUE = Continue Tests when the Setup Task fails.", BoolS(false));

    HMM_TRACE_END("InitParams")
}

// This method is where Hardware setup is done.
void HMMVrfHarmSetup::TaskSetup()               
{

    HMM_TRACE_BEGIN("TaskSetup")

    RFDIAG.SetRFSystem(RF_SYSTEM_HMM);

    // Get TaskParameters, CharParameters and Opvars here

    UseOpToolOpVars = !IsSequencerSMCPlus(); //false;
    HMM_TRACE("UseOpToolOpVars",UseOpToolOpVars)

    HMMTrace = false;
    if( !GetCharParameter("HMMTrace", HMMTrace) ) cout << "HMMTrace CharParam Not Found: Default to  " << HMMTrace << endl;
    if( UseOpToolOpVars ) { OpVarName = "HMM_TRACE"; HMMTrace = GetBoolOpVar(OpVarName); }

    HMMBase::TaskGroupSetup(HMM_DIAG_TYPE_VERIFY);

    HMM_TRACE_END("TaskSetup")
}

// This method is where the task is performed.
void HMMVrfHarmSetup::DCVTaskExecute()       
{
    HMM_TRACE_BEGIN("DCVTaskExecute")

    TaskSetupPass = true;

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);
    pDatalogger->DLogTestTitle( "HMMVrfHarmSetup" );
    TaskPass = true; // and with DLog return value to keep track of Pass/Fail status

    // Perform the task here
	int dlogTestID = 0;
	UnsignedS slotNum = RFDIAG.GetBrickSlot( (RF_BRICK)3); // TODO: change to RF32_CONFIG::GetHmmBrick();

	// Check if the AutoCalLoadBoard is open
	dlogTestID += 10;
 
	if( HMMBase::CalLbStatus==RF_AUTOCAL_OK || IS_SIM)
	{
		TaskPass &= pDatalogger->DLogPassMessage((int)slotNum, 0, dlogTestID, "PASSED: HMM Cal Loadboard Open", "");
	}
	else
	{
		TaskPass &= pDatalogger->DLogFailMessage((int)slotNum, 0, dlogTestID, "FAILED: HMM Cal Loadboard Open", "");
	}




               //Check 10Mhz reference
              IF_TESTER RFDIAG.SendGeneratorCommand( RF_GENERATOR_HMM, RF_GENERATOR_SYSTEM_ERROR_ALL);
              IF_TESTER TIME.Wait(0.1); 
              StringS retString = RFDIAG.ReadGeneratorResponse( RF_GENERATOR_HMM);

              IF_TESTER RFDIAG.SendGeneratorCommand( RF_GENERATOR_HMM, RF_GENERATOR_SYSTEM_ERROR_STATIC);
              IF_TESTER TIME.Wait(0.1);

              IF_TESTER retString = RFDIAG.ReadGeneratorResponse( RF_GENERATOR_HMM);
              IF_TESTER TIME.Wait(0.1);
              if( HMMTrace ) cout << "\tGen return string: " << retString << endl; 

              if ((retString.Find("Reference PLL unlocked") < 0) || (IS_SIM))
              {
                 TaskPass = pDatalogger->DLogPassMessage( (int)slotNum, 0,  dlogTestID+1, "Passed. HMM LB 10Mhz Reference detected.", "");
              }
              else
              {
                 TaskPass = pDatalogger->DLogFailMessage( (int)slotNum, 0,  dlogTestID+1, "Failed. HMM LB 10Mhz Reference not detected.", "");
              }








        // Check if the DragonRF is calibrated

	dlogTestID += 10;
	StringS dlogMessage;

	if( GetRFCalFileStatus(dlogMessage) == DRAGONRF_CALFILE_OK) // || IS_SIM)
	{
		dlogMessage = StringS("PASSED: ") + dlogMessage;
		pDatalogger->DLogPassMessage((int)slotNum, 0, dlogTestID, dlogMessage, "");
	}
	else
	{
		dlogMessage = StringS("WARNING: ") + dlogMessage;
		pDatalogger->DLogTestMessage(1, dlogMessage);// SPR179623. don't want to fail if a cal issue on RF32. Just print a message.
	}

	// SPR179623. If only "Cal Loadboard Open" or "LB 10Mhz Reference detected" fails, then subsequent tasks will abort execution. 
	// This "TaskSetupPass" flag is used to determine if the rest of the DCV tasks will continue execution or abort.
	TaskSetupPass = ContinueOnSetupFail ? true : TaskPass;


    HMM_TRACE_END("DCVTaskExecute")
}

// This method is where Hardware cleanup is done (also called when user presses reset).
void HMMVrfHarmSetup::TaskCleanup(bool is_reset) 
{
    HMM_TRACE_BEGIN("TaskCleanup")
    HMM_TRACE("is_reset",is_reset)

    // Undo your hardware here. 
    if( is_reset )
    {
    }
    else
    {
    }

    HMM_TRACE_END("TaskCleanup")
}

// This method is called when the characterization parameters are modified and should be used to validate 
// the input values for the characterization parameters.
void HMMVrfHarmSetup::UpdateCharParams()         
{
    HMM_TRACE_BEGIN("UpdateCharParams")

    // Validate and respond to Characterization Parameter updates

    HMM_TRACE_END("UpdateCharParams")
}



UDSTASK_CLASS(HMMVrfHarmSetup)



