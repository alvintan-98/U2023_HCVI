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
#include "Digital_crosstalk.h"


#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

DWORD procId;			// needed to connect to the plotter

int	g_firstBoardSlot;

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{   // Executed once when this Program is loaded.
    testExec = testExecutive;   // Do not remove this line.
	procId = GetCurrentProcessId();		// needed to connect to the plotter
    tester = new StiTesterApi(*testExec, *sba); // API
	ddp->Init();

// Find the first DPC board and store slot number
	for (int i = 0 ; i < ACTUAL_TESTHEAD_SLOTS ; i++)
		if (! g_firstBoardSlot)
			if (dpc->IsDpc(i))
				g_firstBoardSlot = i;
}

extern "C" TESTAPP_API void RunTest() 
{   // Main Test Program Start 
    // Start writing your test program here.

	if (g_firstBoardSlot)
		CheckDigitalCrossTalk(g_firstBoardSlot);
	return ;

}

extern "C" TESTAPP_API BOOL EndTest() 
{   // Executed when RunTest ends
	return TRUE;
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
}

