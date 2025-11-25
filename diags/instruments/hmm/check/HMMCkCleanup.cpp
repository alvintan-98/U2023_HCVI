// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: July 21, 2014
// File: HMMCkCleanup.cpp
// Description: HMM DCV source file
// 

#include "HMMCk.h"
#include "HMMCkTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;

// This method is where parameters are initialized.
void HMMCkCleanup::InitParams()               
{
    HMM_TRACE_BEGIN("InitParams")

    // Add characterization parameters here.

    HMM_TRACE_END("InitParams")
}

// This method is where Hardware setup is done.
void HMMCkCleanup::TaskSetup()               
{
    HMM_TRACE_BEGIN("TaskSetup")

    RFDIAG.SetRFSystem(RF_SYSTEM_HMM);

    // Get TaskParameters, CharParameters and Opvars here

    HMM_TRACE_END("TaskSetup")
}

// This method is where the task is performed.
void HMMCkCleanup::DCVTaskExecute()       
{
    HMM_TRACE_BEGIN("DCVTaskExecute")

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);
    pDatalogger->DLogTestTitle( "HMMCkCleanup" );
    TaskPass = true; // and with DLog return value to keep track of Pass/Fail status

    // Perform the task here

    // Dummy datalog so that the RF32CalCleanup is not designated as untested ( SMC+ was showing the triangle result symbol)
	IntS slotNum = RFDIAG.GetBrickSlot( (RF_BRICK)3); // TODO: change to RF32_CONFIG::GetHmmBrick();
    pDatalogger->DLogPassMessage( slotNum, 0, 0, "", "");

    HMM_TRACE_END("DCVTaskExecute")
}

// This method is where Hardware cleanup is done (also called when user presses reset).
void HMMCkCleanup::TaskCleanup(bool is_reset) 
{
    HMM_TRACE_BEGIN("TaskCleanup")
    HMM_TRACE("is_reset",is_reset)

    HMMBase::TaskGroupCleanup( is_reset, HMM_DIAG_TYPE_CHECK);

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
void HMMCkCleanup::UpdateCharParams()         
{
    HMM_TRACE_BEGIN("UpdateCharParams")

    // Validate and respond to Characterization Parameter updates

    HMM_TRACE_END("UpdateCharParams")
}



UDSTASK_CLASS(HMMCkCleanup)
