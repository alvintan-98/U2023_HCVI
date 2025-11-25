/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 

#include "stdafx.h"
#include "TestExecApi.h"
#include "StiDataEditing.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

DWORD procId;			// needed to connect to the plotter

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{   // Executed once when this Program is loaded.
    testExec = testExecutive;   // Do not remove this line.
	procId = GetCurrentProcessId();		// needed to connect to the plotter
    tester = new StiTesterApi(*testExec, *sba); // API
}

extern "C" TESTAPP_API void RunTest() 
{   // Main Test Program Start 
    // Start writing your test program here.
    SetBin(1);
    DisqualifyBin(1);

    if (GetModeVarBool("DoModeVar"))
    {
        DLog (1,       "Int Mode Variable",   GetModeVarInt  ("IntValue"),   4, 6, U_INT);
        DLog (AUTONUM, "Float Mode Variable", GetModeVarFloat("FloatValue"), 4, 6, U_NULL);
        DLog (AUTONUM, "Bool Mode Variable",  GetModeVarBool ("BoolValue"),  TRUE, TRUE, U_BOOL);
    }

    if (GetModeVarBool("DoPinMap"))
    {
        DLog (10,      "Pin Map Slot", GetPinMap("SlotPin").GetSlot(), 3, 6, U_INT);
        DLog (AUTONUM, "Pin Map Pin",  GetPinMap("SlotPin").GetPin(),  4, 6, U_INT);
    }
}

extern "C" TESTAPP_API BOOL EndTest() 
{   // Executed when RunTest ends
	return TRUE;
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
}

