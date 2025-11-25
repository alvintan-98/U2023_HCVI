/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//---------------------------------------------------------------------------
// Test speed of step DLL calls.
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

#define ITERATIONS 1024
#define CBITS	0x4b


static void MeasureOverhead ()
{
    int i;
	double xTime = 0.0;
	GetXTime();
	for (i = 0 ; i < ITERATIONS ; i++)
    	GetXTime(2);
	xTime = GetXTime();
	xTime /= ITERATIONS;
	tester->DLog(AUTONUM, "Measure Overhead", xTime, U_us);
}

static void WaitTime (UINT usec)
{
	char buffer[255];
	double xTime = 0.0;
	GetXTime();
	sba->WaituSec(usec);
	xTime = GetXTime();
	sprintf(buffer,"WaituSec %d us",usec);
	tester->DLog(AUTONUM, buffer, xTime, U_us);
}

static void WriteTime ()
{
	int i;
	double xTime = 0.0;
	GetXTime();
	for (i = 0 ; i < ITERATIONS ; i++)
	{
		IDriver::WriteRegister(2, CBITS, 0);
	}
	xTime = GetXTime();
	xTime /= ITERATIONS;
	tester->DLog(AUTONUM, "Write Register", xTime, 1 us, 2 * SPEEDFACTOR us, U_us);
}

static void ReadTime ()
{
    STEPREG reg;
	double xTime = 0.0;
	GetXTime();
	int i;
	for (i = 0 ; i < ITERATIONS ; i++)
	{
		IDriver::ReadRegister(2, CBITS, &reg, TRUE);
	}
	xTime = GetXTime();
	xTime /= ITERATIONS;
	tester->DLog(AUTONUM, "Read Register", xTime, 2 us, 6 * SPEEDFACTOR us, U_us);
}

static void ReadSingleTime ()
{
    STEPREG reg;
	double xTime = 0.0;
	GetXTime();
	int i;
	for (i = 0 ; i < ITERATIONS ; i++)
	{
		IDriver::ReadRegister(2, CBITS, &reg, FALSE);
	}
	xTime = GetXTime();
	xTime /= ITERATIONS;
	tester->DLog(AUTONUM, "Read Single Register", xTime, 1 us, 3 * SPEEDFACTOR us, U_us);
}

static void WriteBoxWrite ()
{
	double xTime = 0.0;
    STEPREG data = 0;
	GetXTime();
	for (int i = 0 ; i < ITERATIONS ; i++)
	{
        boxWrite(0x0F, 0, 0x0661, data);
	}
	xTime = GetXTime();
	xTime /= ITERATIONS;
	tester->DLog(AUTONUM, "Box Write", xTime, 1 us, 2 * SPEEDFACTOR us, U_us);
}

static void ReadBoxRead ()
{
	double xTime = 0.0;
    STEPREG data = 0;
	GetXTime();
	for (int i = 0 ; i < ITERATIONS ; i++)
	{
        boxRead(0x0F, 0, 0x0661, &data);
	}
	xTime = GetXTime();
	xTime /= ITERATIONS;
	tester->DLog(AUTONUM, "Box Read", xTime, 1 us, 3 * SPEEDFACTOR us, U_us);
}

static void Write0Time ()
{
    ULONG data = 0;
	int i;
	double xTime = 0.0;
	GetXTime();
	for (i = 0 ; i < ITERATIONS ; i++)
	{
        REG_0_WRITE(0, 0x0200, 1, &data);
	}
	xTime = GetXTime();
	xTime /= ITERATIONS;
	tester->DLog(AUTONUM, "Write Page 0 Register", xTime, 0.2 us, 2 * SPEEDFACTOR us, U_us);
}

static void Read0Time ()
{
    ULONG data = 0;
	double xTime = 0.0;
	GetXTime();
	int i;
	for (i = 0 ; i < ITERATIONS ; i++)
	{
        REG_0_READ(0, 0x0014, 1, &data);
	}
	xTime = GetXTime();
	xTime /= ITERATIONS;
	tester->DLog(AUTONUM, "Read Page 0 Register", xTime, 1 us, 5 * SPEEDFACTOR us, U_us);
}

static void RecordSimplestSequence ()
{
    double xTime = 0.0;
	GetXTime();
	int i;
	for (i = 0 ; i < ITERATIONS ; i++)
	{
        tester->StartSequenceRecording("PerfTest");
        UINT handle = tester->EndSequenceRecording();
	}
	xTime = GetXTime();
	xTime /= ITERATIONS;
	tester->DLog(AUTONUM, "Record Sequence", xTime, 1 us, 50 * SPEEDFACTOR us, U_us);
}

static void RunSimplestSequence ()
{
    tester->StartSequenceRecording("PerfTest");
    UINT handle = tester->EndSequenceRecording();
    double xTime = 0.0;
	GetXTime();
	int i;
	for (i = 0 ; i < ITERATIONS ; i++)
	{
        tester->StartSequence(handle);
        tester->WaitForSequencer();
	}
	xTime = GetXTime();
	xTime /= ITERATIONS;
	tester->DLog(AUTONUM, "Run Sequence", xTime, 1 us, 50 * SPEEDFACTOR us, U_us);
}

void MeasureStepBus1()
{
    if (sba->IsNotSsba(1))  // But is SBA
    {
        tester->DLog(10, "Step Bus 1 Measurements", NOLIMIT, U_NULL);
        MeasureOverhead();
		WaitTime(5);
		WaitTime(100);
		WaitTime(5000);
		WaitTime(100000);
        WriteTime();
        ReadTime();
        ReadSingleTime();
        WriteBoxWrite();
        ReadBoxRead();

        Write0Time();
        Read0Time();
        RecordSimplestSequence();
        RunSimplestSequence();
    }
}
