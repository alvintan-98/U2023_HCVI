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
#include "MultiSiteTest.h"
#include "Multipliers.h"
#include "LineGraph.h"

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
	tester->ClearSequencer();
}

extern "C" TESTAPP_API void RunTest() 
{   // Main Test Program Start 
}

extern "C" TESTAPP_API BOOL EndTest() 
{   // Executed when RunTest ends
	return TRUE;
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
}

static char* modes[3] = {"Internal", "Asynchronous Trigger", "Synchronous"};

extern "C" TESTAPP_API void WaveTest() 
{   //Test Program Start 
    // Start writing your test program here.
    OVI_MEASURE_MODE measureMode = (OVI_MEASURE_MODE) GetGParmInt("MeasureMode");
	double startVoltage = GetGParmFloat ("StartVoltage");
	double endVoltage   = GetGParmFloat ("EndVoltage");
	BOOL   readResults  = GetGParmBool  ("ReadResults");
	UINT trigStream = 0; //tester->SequenceLoaded("TriggerStream");
	if (measureMode == OVI_SYNC && trigStream == 0)
	{
	    double triggerDelay = GetGParmFloat("Mode3TriggerDelay");
		if (triggerDelay == INVALID_FLOAT)
			triggerDelay = 5 us;
		tester->StartSequenceRecording("TriggerStream");
        for (int i = 0 ; i < 2000 ; i++)
		{
    		sba->SyncBusCPUTrigger(SBASLOT, SYNCBUS_LINE_1);
			tester->SequenceWait(triggerDelay);
		}
		trigStream = tester->EndSequenceRecording();
	}

    WaitmSec(100);
    MultiSiteArrayDouble msResult;
	ovi->GateOn("vPin");
	ovi->MeasureSetup("vPin", OVI_MODE_VOLTAGE, measureMode, 2000, SAMPLE_PERIOD_MINIMUM * 5, SYNCBUS_LINE_1);
    ovi->SetVoltage ("vPin", startVoltage, 0.0000004, -0.0000004, OVI_RANGE_5UA);
	WaitmSec (20);
    ovi->SetVoltage ("vPin", endVoltage, 0.0000004, -0.0000004, OVI_RANGE_5UA);
	if (measureMode == OVI_ASYNC_TRIGGER)
		sba->SyncBusCPUTrigger(SBASLOT, SYNCBUS_LINE_1);
	else if (measureMode == OVI_SYNC && trigStream)
	{
		tester->StartSequence(trigStream);
		tester->WaitForSequencer();
	}
	if (measureMode != VI_SYNC)
		Wait (2000 * SAMPLE_PERIOD_MINIMUM * 5);
	ovi->GateOff("vPin");
	if (readResults)
	{
	    ovi->ReadMeasured ("vPin", msResult, 2000);
		int i, j;
	    char comment[128], name[128];
		ClearGraphs();
	    for (i = 0 ; i < testExec->GetNumberOfSites() ; i++)
		{
	        sprintf (comment, "Site %d, mode %d.", i + 1, measureMode);
//		      MakeGraph (msResult[(SITES) i], msResult.GetSize(), modes[measureMode]);
	        OverlayGraph (msResult[(SITES)  i], msResult.GetSize(), modes[measureMode]);
			if (tester->GetParmBool("DLogWaveForm"))
				for (j = 0 ; j < msResult.GetSize() ; j++)
				{
				    sprintf (name, "Point %d", j);
		    		if (msResult[(SITES) i][j+1] <= msResult[(SITES) i][j] )
			    		tester->SetFailed((SITES) i);
	    			tester->DLog(testExec->GetDataLog().GetCurrentDut((SITES) i).GetNumber(), name, msResult[(SITES) i][j], U_V, comment, (SITES) i);
				}
		}
	}
}

extern "C" TESTAPP_API void AverageTest() 
{   //Test Program Start 
    // Start writing your test program here.
    OVI_MEASURE_MODE measureMode = (OVI_MEASURE_MODE) GetGParmInt("MeasureMode");
	double startVoltage = GetGParmFloat ("StartVoltage");
	double endVoltage   = GetGParmFloat ("EndVoltage");
	BOOL   readResults  = GetGParmBool  ("ReadResults");
    char comment[128];
    sprintf (comment, "Average of Waveform, mode %d", measureMode);
    MultiSiteDouble msResult;
	ovi->GateOn("vPin");
	ovi->MeasureSetup("vPin", OVI_MODE_VOLTAGE, measureMode, 2000, SAMPLE_PERIOD_MINIMUM * 5, SYNCBUS_LINE_1);
    ovi->SetVoltage ("vPin", startVoltage, 0.0000004, -0.0000004, OVI_RANGE_5UA);
	WaitmSec (20);
    ovi->SetVoltage ("vPin", endVoltage, 0.0000004, -0.0000004, OVI_RANGE_5UA);
	if (measureMode == OVI_ASYNC_TRIGGER)
		sba->SyncBusCPUTrigger(SBASLOT, SYNCBUS_LINE_1);
	else if (measureMode == OVI_SYNC)
        for (int i = 0 ; i < 2000 ; i++)
    		sba->SyncBusCPUTrigger(SBASLOT, SYNCBUS_LINE_1);
	ovi->GateOff("vPin");
	if (readResults)
	{
	    ovi->ReadMeasuredAverage ("vPin", msResult);
   		tester->DLog(10000, "Average", msResult, U_V, comment);
	}
}

static void MeasurePoint (SITES site, int slot, int pin)
{
    ovi->SetVoltage (slot, pin, 5.0, 0.0000004, -0.0000004, OVI_RANGE_5UA);
    WaitmSec(20);
    double result = ovi->MeasureVoltage(slot, pin);
    tester->DLog(AUTONUM, "MultiSite Function", result, 4.9, 5.1, U_V, "MF", site);
}

extern "C" TESTAPP_API void MultiSiteTest() 
{   //Test Program Start 
    // Start writing your test program here.
    MultiSiteDouble msDouble;
	ovi->GateOn("vPin");
    ovi->SetVoltage ("vPin", -4.0, 0.0000004, -0.0000004, OVI_RANGE_5UA);
    WaitmSec(20);
    ovi->MeasureVoltage("vPin", msDouble);
    tester->DLog(20000, "MultiSite", msDouble, -4.1, -3.9, U_V);
    MultiSiteFunction(MeasurePoint, "vPin");
    ovi->GateOff("vPin");
}

