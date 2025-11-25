/*************************************************************************\
* (c) Copyright 2011-2012 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

// =========================================================================
// Dvm Calibration Tests Program file
// ========================================================================= 
// 20130323 - SPR 147454 arhovsep
//    File created
////////////////////////////////////////////////////////////

#include "LbSupport.h"
#include "genericDlog.h"
#include "DcvMeter.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static bool g_passFlag = false;
static bool g_initPassed = false;
// To store the status per slot. The initialize will happen once per slot at
// the begining of the tasks.
static std::map< UINT /*slot*/, bool > g_passFlagBySlot;
static std::map< UINT /*slot*/, bool > g_initPassedBySlot;

UINT g_slot = 0;

extern CCV_STATE DvmRegistry();
extern CCV_STATE DvmCheck(int slot);

//------------------------------------------------------------------------------


static UINT GetSlotNumber()
{
	//g_slot always initialized
	return g_slot;
}


//------------------------------------
// DVM Calibration
//------------------------------------

extern "C" TESTAPP_API CCV_STATE InitializeTask() 
{ 
  // Per task Initialize.
  // Anything to initialize before every task needs to go here.
  int  slot = GetSlotNumber();   
  g_passFlag   = g_passFlagBySlot[slot];
  g_initPassed = g_initPassedBySlot[slot];

  return CCV_PASSED;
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
			prompt = tester->PromptBox("HP3458A DMM Not Found On GPIB.\nTurn unit on or connect cable to continue.");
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
			   prompt = tester->PromptBox("HP3458A DMM Terminals Are FRONT Connected.\nConnect REAR Terminals To Continue.");
         }
		}
	}
	return testPassed;
}

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{
	testExec = testExecutive;
	tester = new StiTesterApi(*testExec, *sba);
}

extern "C" TESTAPP_API void InitializeTest() 
{
	// Call function from dvm_registry.cxx.
	DvmRegistry();
	g_passFlag = false;
	g_slot = GetSlotNumber();
	g_passFlagBySlot[g_slot] = false;
	g_initPassedBySlot[g_slot] = false;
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

extern "C" TESTAPP_API void Cleanup() 
{
	DCV::GenericDlog::DLogTestTitle("DVM 3458A Cleanup");
	DCV::GenericDlog::DLogPassMessage(GetSlotNumber(), -1, 100, "DVM 3458A Cleanup", "");
}

extern "C" TESTAPP_API CCV_STATE DvmCal()
{
	CCV_STATE testState = DvmCheck(GetSlotNumber());
	g_passFlag = (testState != CCV_FAILED);
	
	return testState;
}
