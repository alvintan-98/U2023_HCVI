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
#include "DSQCalibration.h"
#include "DSQCalibrate.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

DWORD procId;			// needed to connect to the plotter
UINT g_ccvStatus = CCV_ABORTED;
UINT g_firstBoardSlot;
unsigned long * abortFlag;

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{   // Executed once when this Program is loaded.
    testExec = testExecutive;   // Do not remove this line.
	procId = GetCurrentProcessId();		// needed to connect to the plotter
    tester = new StiTesterApi(*testExec, *sba); // API
	ddp->Init();
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
}


extern int DPCSlotNum[ACTUAL_TESTHEAD_SLOTS];

extern "C" TESTAPP_API void InitializeTest() 
{   // Executed before RunTest.
    // WatchDog Thread.
    for (int i = 0 ; i < ACTUAL_TESTHEAD_SLOTS ; i++)
        if (! g_firstBoardSlot)
            if (dsq->IsDsq(i))
                g_firstBoardSlot = i;
	ddp->Init();
}

extern "C" TESTAPP_API BOOL CheckCalVerify(int slot, VERIFY_TYPE type) 
{   // Test Head board check/calibration/verify code goes here.
    // Ignor or delete if this is not a check / cal program.
    int i;
    int slot_num;

	g_ccvStatus = DSQCalibrate (slot);
	for (i = 0; i < dpc_count; i++) 
    {
		slot_num = DPCSlotNum[i];
		if (slot_num)
		{
			StiDpcBoard& dpcBoard = (StiDpcBoard&) *dpc->GetBoard(slot_num);
			if (&dpcBoard)
				dpcBoard.SetLastCalTime();						
			tester->UpdateCalibration (slot_num);
		}
	}
    return g_ccvStatus;
}

extern "C" TESTAPP_API void RunTest() 
{   // Main Test Program Start 
    // Start writing your test program here.
    if (g_firstBoardSlot)
        CheckCalVerify(g_firstBoardSlot, CCV_CALIBRATION);
}

extern "C" TESTAPP_API BOOL EndTest() 
{   // Executed when RunTest ends
	return g_ccvStatus;
}

