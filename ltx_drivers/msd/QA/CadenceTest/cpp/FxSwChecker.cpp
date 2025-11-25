/*
 * Copyright (c) 2004 LTX Corporation.
 * All Rights Reserved
 */

// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 

#include "StdAfx.h"
#include "Resource.h"
#include "TestExecApi.h"
#include "FxSqaCommon.h"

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
    g_ccvStatus = TRUE;
    if (!fx1)
        return;

    SetDefaultMap();
    g_firstBoardSlot = 0;

    allSelectedPins = fx1->AllocatePgid();
    fx1->UnlockPgid(allSelectedPins);
	for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++) {
        if (pecfx->IsPecfx(i)) {
            if (g_firstBoardSlot == 0) {
                g_firstBoardSlot = i;
            }

            allSelectedPins += fx1->GetPinsForSlot(i);
        }
    }
    fx1->LockPgid(allSelectedPins);

    ClearTestFails();
}

extern "C" TESTAPP_API BOOL SetupCheckCalVerify(int slot, VERIFY_TYPE type) 
{   // Setup for when slot is specified, and mode variable can be ignored.
    // Ignore or delete if this is not a check / cal program.
	g_slot = slot;

	if (!fx1)
		return FALSE;

    allSelectedPins = fx1->AllocatePgid();
    fx1->UnlockPgid(allSelectedPins);
    if (slot!=0) {
        allSelectedPins += fx1->GetPinsForSlot(slot);
    }
	else {
        g_firstBoardSlot = 0;
        for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++) {
            if (pecfx->IsPecfx(i)) {
                if (g_firstBoardSlot == 0) {
                    g_firstBoardSlot = i;
                }
                allSelectedPins += fx1->GetPinsForSlot(i);
            }
        }
	}
    fx1->LockPgid(allSelectedPins);
	TraceMessage("FX Digital Setup",MESSAGE_TYPE_INFO);
	return FALSE;
}

extern "C" TESTAPP_API BOOL CheckCalVerify(int slot, VERIFY_TYPE type) 
{   // Test Head board check/calibration/verify code goes here.
    // Ignor or delete if this is not a check / cal program.
	TraceMessage("FX Digital Check.",MESSAGE_TYPE_INFO);
	if (!fx1) {
		TraceMessage("FX Digital subsystem is not present.",MESSAGE_TYPE_ERROR);
		return FALSE;
	}
	return g_ccvStatus;
}

extern "C" TESTAPP_API void RunTest() 
{
	TraceMessage("FX Digital RunTest.",MESSAGE_TYPE_INFO);
}

extern "C" TESTAPP_API BOOL EndTest() 
{   // Executed when RunTest ends
    PrintTestFails();
	return g_ccvStatus;
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    fx1->DeallocatePgid(allSelectedPins);
    delete tester;
}

static UINT GetSlotNumber ()
{   // logic required to determine wheather slot number has been set by system or mode variable.
	if (!fx1)
		return 0;

    if (g_slot)
        return g_slot;
    char message[128];
    UINT slot = 0;
    slot = tester->GetGParmInt("Slot");
    if (slot < 2) {
        slot = g_firstBoardSlot;
        sprintf (message, "Slot not specified, using first xxx board found in slot %d.", slot);
        TraceMessage(message, MESSAGE_TYPE_INFO);
    }
    return slot;
    sprintf (message, "Slot %d is not an xxx board.", slot);
    TraceMessage(message);
    return 0;
}
