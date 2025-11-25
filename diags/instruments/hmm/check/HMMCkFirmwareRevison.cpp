/*************************************************************************\
* (c) Copyright 2014-2014 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

///////////////////////////////////////////////////////////////////////////////////
//
// Module: HMMCkFirmwareRevision.cpp
//
// Purpose: Checks the FPGA revision of the HMM MSB board and each of the four modules.
//
// History:
//   20140905 - Created
//
///////////////////////////////////////////////////////////////////////////////////

#include "HMMCk.h"
#include "HMMCkTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;

// This method is where parameters are initialized.
void HMMCkFirmwareRevision::InitParams()               
{
    HMM_TRACE_BEGIN("InitParams")

    // Add characterization parameters here.

    HMM_TRACE_END("InitParams")
}

// This method is where Hardware setup is done.
void HMMCkFirmwareRevision::TaskSetup()               
{
    HMM_TRACE_BEGIN("TaskSetup")

    RFDIAG.SetRFSystem(RF_SYSTEM_HMM);

    // Get TaskParameters, CharParameters and Opvars here

    HMM_TRACE_END("TaskSetup")
}

// This method is where the task is performed.
void HMMCkFirmwareRevision::DCVTaskExecute()       
{
    HMM_TRACE_BEGIN("DCVTaskExecute")
    if( TaskSetupPass==false ) return;

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);
    pDatalogger->DLogTestTitle( "HMMCkFirmwareRevision" );
    TaskPass = true; // and with DLog return value to keep track of Pass/Fail status

    // Perform the task here

	const int HmmBrick = 3;
	PinML	hmmPins("ALL_HMM"); // All pins from adapter board.
	PinM hmmPin; 
	UnsignedS rev;          
	UnsignedS expected;        
	UnsignedS loLimit;         
	UnsignedS hiLimit;         
	StringS commentString = "";
	int     testID = HmmBrick;

	//std::cout << hmmPins << std::endl;

	//--------------------------------------------------------------------------------------------------------
	// FPGA Revision
	//--------------------------------------------------------------------------------------------------------
	hmmPin = "HMM1";
	GetTaskLimits("HMMCkFirmwareRevision_FPGA", expected, loLimit, hiLimit, expected, loLimit, hiLimit);
	rev = expected;
	IF_TESTER rev = RFDIAG.GetFPGARevision(HmmBrick);
	IO.Print(commentString, "FPGA Revision %u, Brick%u ", rev, (UnsignedS)HmmBrick );
	TaskPass &= pDatalogger->DLog( testID++, hmmPin, rev, expected, loLimit, hiLimit, DLOG_SCALE_NONE, DLOG_UNIT_INT, commentString );

	//--------------------------------------------------------------------------------------------------------
	// CPLD Revisions
	//--------------------------------------------------------------------------------------------------------
	int numModules = hmmPins.GetNumPins() / 2;
	for (int moduleNum = 1; moduleNum <= numModules; ++moduleNum )
	{
		hmmPin = hmmPins[(moduleNum - 1) * 2];

		rev = RFDIAG.GetHmmCPLDRevision( HmmBrick, moduleNum);

		// Dlog
		testID = HmmBrick*10000;
		GetTaskLimits("HMMCkFirmwareRevision_CPLD", expected, loLimit, hiLimit, expected, loLimit, hiLimit);
		if (IS_SIM) rev = expected;
		IO.Print(commentString, "CPLD Revision %u, Module%u, Brick%u ", rev, (UnsignedS)moduleNum, (UnsignedS)HmmBrick );
		TaskPass &= pDatalogger->DLog( testID, hmmPin, rev, expected, loLimit, hiLimit, DLOG_SCALE_NONE, DLOG_UNIT_INT, commentString );
	}

    HMM_TRACE_END("DCVTaskExecute")
}

// This method is where Hardware cleanup is done (also called when user presses reset).
void HMMCkFirmwareRevision::TaskCleanup(bool is_reset) 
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
void HMMCkFirmwareRevision::UpdateCharParams()         
{
    HMM_TRACE_BEGIN("UpdateCharParams")

    // Validate and respond to Characterization Parameter updates

    HMM_TRACE_END("UpdateCharParams")
}



UDSTASK_CLASS(HMMCkFirmwareRevision)
