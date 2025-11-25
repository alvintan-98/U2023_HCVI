/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//---------------------------------------------------------------------------
// Performance test for TestScape.
//---------------------------------------------------------------------------

#include "StdAfx.h"
#include "TestExecApi.h"
#include "Performance.h"
#include "StepDll.h"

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

static char* diags[4] = 
{
    "DIAGS_CHECK_SHADOW ",
    "DIAGS_REG_WRITE ",
    "DIAGS_IDRIVER ",
    "DIAGS_NO_READ_SHADOW"
};

extern "C" TESTAPP_API void BuildType() 
{   // Main Test Program Start 
    // Start writing your test program here.
#ifdef NDEBUG
    DLog(1, "Release Build Performance", NOLIMIT, U_NULL);
#else
    DLog(1, "Debug Build Performance", NOLIMIT, U_NULL);
#endif
    if (StiIDriver::GetBoardType(1) == TH_SLOT_SSBA)
        DLog(AUTONUM, "StepBus 2", NOLIMIT, U_NULL);
    else
        DLog(AUTONUM, "StepBus 1", NOLIMIT, U_NULL);

    UINT flags = testExec->GetTestProperties().GetDiagnosticFlags();
    CString comment;
    int index = 0;
    if (flags)
        for (int i = 1 ; i <= 8 ; i<<=1)
        {
            if (flags & i)
            comment += diags[index];
            index++;
        }
    else
        comment = "Fully Optimized";
    DLog(AUTONUM, "Diagnostic Flags", flags, U_HEX32, comment);
}

extern "C" TESTAPP_API void RunTest() 
{   // Main Test Program Start 
    // Start writing your test program here.
}

extern "C" TESTAPP_API BOOL EndTest() 
{   // Executed when RunTest ends
	return TRUE;
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
}

