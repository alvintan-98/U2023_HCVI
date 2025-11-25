
/*
 * Copyright (c) 2011 LTXC Corporation.
 * All Rights Reserved
 */

// =========================================================================
// Qtmu Calibration and Verification Tests Program file
// ========================================================================= 
// 20110523 - SPR 135014 vkurkchi
//    File created
////////////////////////////////////////////////////////////

#include "QtmuCalVrf.h"
#include "DcvMeter.h"

#include "SetDcvDlog.h"             // for setDcvDlogPntrs()
#include "LbSupport.h"              // for DcvLoadboardInterface::

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static bool      g_passFlag = false;

UINT g_slot = 0;

DiagRegistry localRegistry[]
= {
//////////////////////////////////////////////////////////////////////////
// Description                                         First  Last+1
// ------------------------------------------          -----  ------

// QTMU calibration & verify
// Reserve a wide range here; offsets are computed in the program
{ "QTMU DC Calibration",                                   0, 2100000000 },
{ "QTMU DC Verify",                                        0, 2100000000 },

//////////////////////////////////////////////////////////////////////////
{ "", 0, 0 } // Array terminator
};

//------------------------------------------------------------------------------

static UINT GetSlotNumber()
{
	//g_slot always initialized
	return g_slot;
}

BOOL InitializeMeter (void)
{
	BOOL		testPassed = FALSE;
	STISTATUS	status = STISTATUS_ERROR;
	int			prompt = PBR_YES;
   
	while (status == STISTATUS_ERROR && prompt == PBR_YES)
	{
      if ( g_dcv_meter->meter_reset()) 
         status = STISTATUS_OK;
		else
      {
         status = STISTATUS_ERROR;
			prompt = tester->PromptBox("HP34401A DMM Not Found On GPIB.\nTurn unit on or connect cable to continue.");
      }
	} 

	if (prompt == PBR_YES && status == STISTATUS_OK)
	{
		while (testPassed == FALSE && prompt == PBR_YES)	
		{
         if (g_dcv_meter->rear_terminals_connected())
            testPassed =  TRUE;
         else
         {   
            testPassed = FALSE;
			   prompt = tester->PromptBox("HP34401A DMM Terminals Are FRONT Connected.\nConnect REAR Terminals To Continue.");
         }
		}
	}
	return testPassed;
}

//------------------------------------
// QTMU Calibration and Verify
//------------------------------------

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{
	testExec = testExecutive;
	tester = new StiTesterApi(*testExec, *sba);
}

extern "C" TESTAPP_API void InitializeTest() 
{
	setDcvDlogPntrs(localRegistry);
	DcvLoadboardInterface::Initialize();
}

extern "C" TESTAPP_API void SetupCheckCalVerify(int slot, VERIFY_TYPE type) 
{
	g_slot = slot;
}


extern "C" TESTAPP_API CCV_STATE EndTest() 
{
	return (g_passFlag) ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API void UnLoadTest() 
{
	delete tester;
}

extern "C" TESTAPP_API CCV_STATE QtmuCalVrf() 
{
	UINT slot = GetSlotNumber();
	CCV_STATE testState = QtmuCalibration(slot);
	g_passFlag = (testState != CCV_FAILED);
	return testState;
}

