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

static void NewDelete (int size)
{
	char* x;
	GetXTime();
	for (int i = 0 ; i < ITERATIONS ; i++)
	{
		x = new char [size];
		delete [] x;
	}
	double xTime = GetXTime();
	char name[80];
	sprintf(name,"Malloc %d bytes", size);
	tester->DLog(AUTONUM, name, xTime / ITERATIONS, 0.1 us, (size / 4) * SPEEDFACTOR us, U_us);
}

static void DoubleMath ()
{
	double results[ITERATIONS];
	short rawResults[ITERATIONS];
	int i;
	for (i = 0 ; i < ITERATIONS ; i++)
		rawResults[i] = i;

	double unitsPerBit = 0.00005;
	double gain = 1.01;
	double offset = 0.003;

	GetXTime();
	for (i = 0 ; i < ITERATIONS ; i++)
	{
        results[i] = (short) rawResults[i] * unitsPerBit;
        results[i] -= offset;
        results[i] *= gain;
	}
	double xTime = GetXTime();
	tester->DLog(AUTONUM, "1024 double operations", xTime, 1 us, 40 * SPEEDFACTOR us, U_us);
}

static void FloatMath ()
{
	float fresults[ITERATIONS];
	short rawResults[ITERATIONS];
	int i;
	for (i = 0 ; i < ITERATIONS ; i++)
		rawResults[i] = i;

	float funitsPerBit = 0.00005f;
	float fgain = 1.01f;
	float foffset = 0.003f;

	GetXTime();
	for (i = 0 ; i < ITERATIONS ; i++)
	{
        fresults[i] = (short) rawResults[i] * funitsPerBit;
        fresults[i] -= foffset;
        fresults[i] *= fgain;
	}
	double xTime = GetXTime();
	tester->DLog(AUTONUM, "1024 float operations", xTime, 1 us, 30 * SPEEDFACTOR us, U_us);
}

void MeasureVCPlusPlus ()
{
    tester->DLog(100, "VC++ Measurements", NOLIMIT, U_NULL); 
    DoubleMath();
    FloatMath();
    NewDelete(4096);
    NewDelete(8192);
    NewDelete(16384);
    NewDelete(65536);
    NewDelete(131072);
}
