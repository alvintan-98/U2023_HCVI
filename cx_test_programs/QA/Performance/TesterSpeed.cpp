/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//---------------------------------------------------------------------------
// Test Scape software performance tests.
//---------------------------------------------------------------------------

#include "StdAfx.h"
#include "TestExecApi.h"
#include "Performance.h"
#include "StepDll.h"

#ifdef WIN32
#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
#endif

#define ITERATIONS 100

static void TraceOffTime ()
{
    TRACE_MODE mode = testExec->GetTestProperties().GetTraceMode();
    UINT filter = testExec->GetTestProperties().GetTraceFilter();
    tester->TraceMode(TRACE_MODE_OFF, filter);
	GetXTime();
    for (int i = 1 ; i < 9 ; i++)
        TraceMessage("Trace Message Test", "Trace Test", (TRACE_MESSAGE_TYPE)i);
	double xTime = GetXTime();
	DLog(AUTONUM, "Trace off Time", xTime / 8, NOLIMIT, 3 * SPEEDFACTOR us, U_us);
    tester->TraceMode(mode, filter);
}

static void TraceQueuedTime ()
{
    TRACE_MODE mode = testExec->GetTestProperties().GetTraceMode();
    UINT filter = testExec->GetTestProperties().GetTraceFilter();
    tester->TraceMode(TRACE_MODE_QUEUED, MESSAGE_FILTER_ALL);
	GetXTime();
    for (int i = 1 ; i < 9 ; i++)
        TraceMessage("Trace Message Test", "Trace Test", (TRACE_MESSAGE_TYPE)i);
	double xTime = GetXTime();
	DLog(AUTONUM, "Trace Queued Time", xTime / 8, 1 us, 20 * SPEEDFACTOR us, U_us);
    tester->TraceMode(mode, filter);
}

static void TraceImmediateTime ()
{
    TRACE_MODE mode = testExec->GetTestProperties().GetTraceMode();
    UINT filter = testExec->GetTestProperties().GetTraceFilter();
    tester->TraceMode(TRACE_MODE_IMMEDIATE, MESSAGE_FILTER_ALL);
	GetXTime();
    for (int i = 1 ; i < 9 ; i++)
        TraceMessage("Trace Message Test", "Trace Test", (TRACE_MESSAGE_TYPE)i);
	double xTime = GetXTime();
	DLog(AUTONUM, "Trace Immediate Time", xTime / 8, NOLIMIT, 4 * SPEEDFACTOR ms, U_ms);
    tester->TraceMode(mode, filter);
}

static void DLogTime ()
{
	GetXTime();
	for (int i = 0 ; i < 10 ; i++)
	{
    	DLog(AUTONUM, "Dlog Test", 5.0, 4.0, 6.0, U_NULL);
	}
	double xTime = GetXTime();
	DLog(AUTONUM, "Dlog Time", xTime / 10, 1 us, 6 * SPEEDFACTOR us, U_us);
}

static void ModeVariableTime ()
{
	GetXTime();
	for (int i = 0 ; i < ITERATIONS ; i++)
	{
    	GetModeVarInt("TestVar");
	}
	double xTime = GetXTime();
	DLog(AUTONUM, "Mode Variable Time", xTime / ITERATIONS, NOLIMIT, 6 * SPEEDFACTOR us, U_us);
}

static void ParameterTime ()
{
	GetXTime();
	for (int i = 0 ; i < ITERATIONS ; i++)
	{
    	GetGParmFloat("TestParm");
	}
	double xTime = GetXTime();
	DLog(AUTONUM, "Global Parameter Time", xTime / ITERATIONS, NOLIMIT, 6 * SPEEDFACTOR us, U_us);
}

void MeasureTester ()
{
    DLog(200, "Tester Software API Measurements", NOLIMIT, U_NULL); 
    DLogTime();
    TraceOffTime();
    TraceImmediateTime();
    TraceQueuedTime();
    ModeVariableTime();
    ParameterTime();
}