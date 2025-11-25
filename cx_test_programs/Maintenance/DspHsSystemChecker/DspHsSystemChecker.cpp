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
#include "DspHsSystemChecker.h"

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

UINT g_firstAwgHsBoardSlot	= 0;
UINT g_firstDigHsBoardSlot	= 0;
CCV_STATE g_ccvState = CCV_ABORTED;

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{
    testExec = testExecutive;
    tester = new StiTesterApi(*testExec, *sba);
}

extern "C" TESTAPP_API void InitializeTest() 
{   // Executed before RunTest.
	g_initialized = false;
    for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++) {
        if (! g_firstAwgHsBoardSlot)
            if (awghs->IsAwgHs(i))
                g_firstAwgHsBoardSlot = i;
        if (! g_firstDigHsBoardSlot)
            if (dighs->IsDigHs(i))
                g_firstDigHsBoardSlot = i;
	}
}

extern "C" TESTAPP_API CCV_STATE RunTest() 
{   // Main Test Program Start 
    // Start writing your test program here.
}

extern "C" TESTAPP_API CCV_STATE EndTest() 
{   // Executed when RunTest ends
	return g_ccvState;
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
}

