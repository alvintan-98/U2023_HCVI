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
#include "DSQVerify.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static CCV_STATE g_ccvStatus = CCV_ABORTED;

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{
    testExec = testExecutive;
    tester = new StiTesterApi(*testExec, *sba);
}

extern "C" TESTAPP_API CCV_STATE CheckCalVerify(int slot, VERIFY_TYPE type) 
{   // Test Head board check/calibration/verify code goes here.
    // Ignor or delete if this is not a check / cal program.
    return g_ccvStatus;
}

extern "C" TESTAPP_API CCV_STATE RunTest() 
{   // Main Test Program Start 
    // Start writing your test program here.
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE EndTest() 
{   // Executed when RunTest ends
	return g_ccvStatus;
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
}

