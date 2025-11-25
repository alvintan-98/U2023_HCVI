// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: July 21, 2014
// File: HMMCalHarmSetup.cpp
// Description: HMM DCV source file
// 

#include "HMMCalHarmSetup.h"
#include "HMMCalHarmTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;

// This method is where parameters are initialized.
void HMMCalHarmSetup::InitParams()               
{
    HMM_TRACE_BEGIN("InitParams")

    // Add characterization parameters here.
    AddCharParameter( "AlwaysSaveCalFile", "TRUE=Save a failing calfile ( original file is renamed with _Backup suffix, FALSE=failing calfile is saved with _Fail suffix.", BoolS(false));
    AddCharParameter( "HMMTrace", "TRUE = Send HMMTrace statements to dataviewer. ", BoolS(false));
    AddCharParameter( "DRVTrace", "TRUE = Sets RF32_DEBUG_INFO and RF32_DEBUG_TRACE. ", BoolS(false));
    AddCharParameter( "DoSerialMeasure", "For all Tasks in Group, TRUE = Where possible do measurements serially vs parallel. ", BoolS(false));
    AddCharParameter( "Override_DownConvertCaptureSize", "Val>0 overrides the programmed value", UnsignedS(0));
    AddCharParameter( "Override_DownConvertIfFreq", "Val>0.0 overrides the programmed value", FloatS(0.0));
    AddCharParameter( "Override_DownConvertSampleFreq", "Val>0.0 overrides the programmed value", FloatS(0.0));
    AddCharParameter( "Override_DownConvertNumUtps", "Val>0 overrides the programmed value", UnsignedS(0));
    AddCharParameter( "Override_DownConvertCapturesPerLoop", "Val>0 overrides the programmed value", UnsignedS(0));
    AddCharParameter( "Override_DownConvertLevelSettleTime", "Val>0.0 overrides the programmed value", FloatS(0.0));
    AddCharParameter( "DownConvertEnabled", "FALSE = Disable DownConversion and use ReadPower instead.", BoolS(true));
    AddCharParameter( "ContinueOnSetupFail", "TRUE = Continue Tests when the Setup Task fails.", BoolS(false));

    HMM_TRACE_END("InitParams")
}

// This method is where Hardware setup is done.
void HMMCalHarmSetup::TaskSetup()               
{
    HMM_TRACE_BEGIN("TaskSetup")

    RFDIAG.SetRFSystem(RF_SYSTEM_HMM);

    // Get TaskParameters, CharParameters and Opvars here

    UseOpToolOpVars = !IsSequencerSMCPlus(); //false;
    HMM_TRACE("UseOpToolOpVars",UseOpToolOpVars)

    HMMTrace = false;
    if( !GetCharParameter("HMMTrace", HMMTrace) ) cout << "HMMTrace CharParam Not Found: Default to  " << HMMTrace << endl;
    if( UseOpToolOpVars ) { OpVarName = "HMM_TRACE"; HMMTrace = GetBoolOpVar(OpVarName); }

    HMMBase::TaskGroupSetup(HMM_DIAG_TYPE_CAL);

    HMM_TRACE_END("TaskSetup")
}

// This method is where the task is performed.
void HMMCalHarmSetup::DCVTaskExecute()       
{
    HMM_TRACE_BEGIN("DCVTaskExecute")

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);
    pDatalogger->DLogTestTitle( "HMMCalHarmSetup" );
    TaskPass = true; // and with DLog return value to keep track of Pass/Fail status

    // Perform the task here
    int dlogTestID = 0;
    const UnsignedS slotNum = RFDIAG.GetBrickSlot( (RF_BRICK)3);
    
    // Check if the AutoCalLoadBoard is open
    dlogTestID += 10;

    HMM_TRACE_VAL(CalLbStatus)
    if( CalLbStatus==RF_AUTOCAL_OK || IS_SIM)
    {
        TaskPass &= pDatalogger->DLogPassMessage((int)slotNum, 0, dlogTestID+1, "PASSED: HMM Cal Loadboard Open", "");
    }
    else
    {
        TaskPass &= pDatalogger->DLogFailMessage((int)slotNum, 0, dlogTestID+1, "FAILED: HMM Cal Loadboard Open", "");
    }

     //Check 10Mhz reference
    HMM_TRACE_STR("Check 10Mhz reference")
    IF_TESTER RFDIAG.SendGeneratorCommand( RF_GENERATOR_HMM, RF_GENERATOR_SYSTEM_ERROR_ALL);
    IF_TESTER TIME.Wait(0.1); 
    StringS retString = "";
    IF_TESTER retString = RFDIAG.ReadGeneratorResponse( RF_GENERATOR_HMM);

    IF_TESTER RFDIAG.SendGeneratorCommand( RF_GENERATOR_HMM, RF_GENERATOR_SYSTEM_ERROR_STATIC);
    IF_TESTER TIME.Wait(0.1);

    IF_TESTER retString = RFDIAG.ReadGeneratorResponse( RF_GENERATOR_HMM);
    IF_TESTER TIME.Wait(0.1);
    if( HMMTrace ) cout << "\tGen return string: " << retString << endl; 

    if ((retString.Find("Reference PLL unlocked") < 0) || (IS_SIM))
    {
       TaskPass = pDatalogger->DLogPassMessage( (int)slotNum, 0,  dlogTestID, "Passed. HMM LB 10Mhz Reference detected.", "");
    }
    else
    {
       TaskPass = pDatalogger->DLogFailMessage( (int)slotNum, 0,  dlogTestID, "Failed. HMM LB 10Mhz Reference not detected.", "");
    }

	// Check if the DragonRF is calibrated
    HMM_TRACE_STR("Check if the DragonRF is calibrated")

    dlogTestID += 10;
    StringS dlogMessage;
    
    if( (GetRFCalFileStatus(dlogMessage) == DRAGONRF_CALFILE_OK) || IS_SIM)
    {
        dlogMessage = StringS("PASSED: ") + dlogMessage;
        TaskPass &= pDatalogger->DLogPassMessage((int)slotNum, 0, dlogTestID, dlogMessage, "");
    }
    else
    {
        dlogMessage = StringS("FAILED: ") + dlogMessage;
        TaskPass &= pDatalogger->DLogFailMessage((int)slotNum, 0, dlogTestID, dlogMessage, "");
    }
    
    TaskSetupPass = ContinueOnSetupFail ? true : TaskPass;

    HMM_TRACE_END("DCVTaskExecute")
}

// This method is where Hardware cleanup is done (also called when user presses reset).
void HMMCalHarmSetup::TaskCleanup(bool is_reset) 
{
    HMM_TRACE_BEGIN("TaskCleanup")
    HMM_TRACE("is_reset",is_reset)

    HMM_TRACE_END("TaskCleanup")
}

// This method is called when the characterization parameters are modified and should be used to validate 
// the input values for the characterization parameters.
void HMMCalHarmSetup::UpdateCharParams()         
{
    HMM_TRACE_BEGIN("UpdateCharParams")


   if( !GetCharParameter("HMMTrace", HMMTrace) ) cout << "HMMTrace CharParam Not Found: Default to  " << HMMTrace << endl;

    // Validate and respond to Characterization Parameter updates

    HMM_TRACE_END("UpdateCharParams")
}

UDSTASK_CLASS(HMMCalHarmSetup)
