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
#include "Pie.h"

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

extern "C" TESTAPP_API BOOL EndTest() 
{   // Executed when RunTest ends
	return TRUE;
}

extern "C" TESTAPP_API void InitializeTest() 
{   // Executed before RunTest.
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
}

static int MakeRandomNumber ()
{   // Simple single site
    int numberOfBins = tester->ActiveBins();
    LARGE_INTEGER timeCount;
    QueryPerformanceCounter(&timeCount);
    ULONGLONG qTimeCount = timeCount.QuadPart;
    int modulus = qTimeCount % numberOfBins;
    modulus++;
    return modulus;
}

static void SetBinMsFunc (SITES site, int slot, int pin)
{   // auto multisite
    int numberOfBins = tester->ActiveBins();
    int modulus = MakeRandomNumber();
    tester->SetBin (modulus, site);
    DLog (AUTONUM, "SetBin", modulus, 1, numberOfBins, U_INT, "", site);
}

static void DisqualifyBinMsFunc (SITES site, int slot, int pin)
{   // auto multisite
    int modulus = MakeRandomNumber();
    int numberOfBins = tester->ActiveBins();

    for (int i = 1 ; i < numberOfBins ; i++)
    {
        tester->DisqualifyBin(i);
        if (modulus == i)
            SetFailed(site);
        DLog (AUTONUM, "Disqualify", modulus, U_INT, "", site);
    }
}

static void MakeRandomNumber (MultiSiteInt& multiInt)
{   // Manual multisite
    for (int i = 0 ; i < testExec->GetNumberOfSites() ; i++)
    {
        int modulus = MakeRandomNumber();
        multiInt.SetValue((SITES) i, modulus);
    }
}

extern "C" TESTAPP_API void DisqualifyBin() 
{   //Test Program Start 
    // Start writing your test program here.
    tester->SetBin(1);
    MultiSiteFunction(DisqualifyBinMsFunc, "Fake");
}

extern "C" TESTAPP_API void SetBin() 
{   //Test Program Start 
    // Start writing your test program here.
    tester->SetBin(1);
    MultiSiteFunction(SetBinMsFunc, "Fake");
}

extern "C" TESTAPP_API void LimitBin() 
{   //Test Program Start 
    // Start writing your test program here.
    tester->SetBin(1);

    MultiSiteInt    multiInt;
    MakeRandomNumber(multiInt);
    DLog ("Four",   multiInt);
    DLog ("Three",  multiInt);
    DLog ("Two",    multiInt);
    DLog ("One",    multiInt);
}

