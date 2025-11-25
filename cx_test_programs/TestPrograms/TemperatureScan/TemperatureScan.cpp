/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "TemperatureScan.h"

#include "TempScanExtern.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

DWORD procId;			// needed to connect to the plotter
static UINT g_ccvStatus = CCV_ABORTED;
static UINT g_firstBoardSlot = 0;
static UINT g_slot = 0;

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{   // Executed once when this Program is loaded.
    testExec = testExecutive;   // Do not remove this line.
	procId = GetCurrentProcessId();		// needed to connect to the plotter
    tester = new StiTesterApi(*testExec, *sba); // API
}

extern "C" TESTAPP_API void InitializeTest() 
{   // Executed before RunTest.
    // WatchDog Thread.
    for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
        if (! g_firstBoardSlot)
            if (sba->IsSba(i))
                g_firstBoardSlot = i;
}

extern "C" TESTAPP_API BOOL SetupCheckCalVerify(int slot, VERIFY_TYPE type) 
{   // Setup for when slot is specified, and mode variable can be ignored.
    // Ignor or delete if this is not a check / cal program.
    g_slot = slot;
	return FALSE;
}

extern "C" TESTAPP_API BOOL CheckCalVerify(int slot, VERIFY_TYPE type) 
{   // Test Head board check/calibration/verify code goes here.
    g_ccvStatus = CheckTempScan (slot);
    return g_ccvStatus;
}

extern "C" TESTAPP_API void RunTest() 
{   // Main Test Program Start 
    g_ccvStatus = CheckTempScan (g_slot);
}

extern "C" TESTAPP_API BOOL EndTest() 
{   // Executed when RunTest ends
	return g_ccvStatus;
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
}

static UINT GetSlotNumber ()
{   // logic required to determine wheather slot number has been set by system or mode variable.
    if (g_slot)
        return g_slot;
    char message[128];
    UINT slot = 0;
    slot = tester->GetGParmInt("Slot");
    if (slot < 2)
    {
        slot = g_firstBoardSlot;
        sprintf (message, "Slot not specified, using first xxx board found in slot %d.", slot);
        TraceMessage(message, MESSAGE_TYPE_INFO);
    }
//  if (xxx->IsThis))
        return slot;
    sprintf (message, "Slot %d is not an xxx board.", slot);
    TraceMessage(message);
    return 0;
}

extern "C" TESTAPP_API void CheckTempScan() 
{   //Test Program Start 
    g_ccvStatus = CheckTempScan (0);
}

extern "C" TESTAPP_API void CheckTempScan_Initialize() 
{   //Test Program Start 
  char	buff[128];
  int	i;

	SbaSlot1Temperature.slot = 0;
	SbaSlot1Temperature.temperature = 0.0;
	for (i = 0 ; i < OEM_TOTAL_SLOTS ; i++) {
		temperatureAWG[i].slot = 0;
		temperatureAWGHR[i].slot = 0;
		temperatureDIG[i].slot = 0;
		temperatureDIGHR[i].slot = 0;
		temperatureDIGHS[i].slot = 0;
		temperatureDPC[i].slot = 0;
		temperatureDSP[i].slot = 0;
		temperatureDSPHR[i].slot = 0;
		temperatureDSQ[i].slot = 0;
		temperatureHVDP[i].slot = 0;
		temperatureOVI[i].slot = 0;
		temperaturePPVI[i].slot = 0;
		temperatureRF16[i].slot = 0;
		temperatureSBA[i].slot = 0;

		temperatureAWG[i].temperature = 0.0;
		temperatureAWGHR[i].temperature = 0.0;
		temperatureDIG[i].temperature = 0.0;
		temperatureDIGHR[i].temperature = 0.0;
		temperatureDIGHS[i].temperature = 0.0;
		temperatureDPC[i].temperature = 0.0;
		temperatureDSP[i].temperature = 0.0;
		temperatureDSPHR[i].temperature = 0.0;
		temperatureDSQ[i].temperature = 0.0;
		temperatureHVDP[i].temperature = 0.0;
		temperatureOVI[i].temperature = 0.0;
		temperaturePPVI[i].temperature = 0.0;
		temperatureRF16[i].temperature = 0.0;
		temperatureSBA[i].temperature = 0.0;
	}
	sprintf (buff, "Rev. %s", TEMPSCANCHECKERVERSION);
	tester->DLog (0, "TSChecker", buff);
	t_low_limit = tester->GetModeVarFloat ("Temperature_Low_Limit");
	t_mid_limit = tester->GetModeVarFloat ("Temperature_Mid_Limit");
	t_high_limit = tester->GetModeVarFloat ("Temperature_High_Limit");
	g_testStatus = CCV_PASSED;
}

extern "C" TESTAPP_API void CheckTempScan_Finish() 
{   //Test Program Start 
	if (g_testStatus == CCV_PASSED)
		tester->DLog (0, "Temperature Scan Test", "PASSED");
	else {
		tester->SetFailed ();
		tester->DLog (0, "Temperature Scan Test", "PASSED");
	}
}

