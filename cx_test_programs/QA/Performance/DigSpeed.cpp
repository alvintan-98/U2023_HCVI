/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//---------------------------------------------------------------------------
// DIG API performance tests.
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

#define ITERATIONS 10

#define minSize 1024
#define maxSize 4096

static void MeasureWaveReadTime (UINT slot)
{
    float  waveData[maxSize];
	double xTime = 0.0;
	int i,j;
	int startAddr = 0;
	int chan = 1;
	char lbuf[128];

	for (i=0; i < maxSize; i++) 
	{
		waveData[i] = 0;
	}

	for (j= minSize; j <= maxSize; j = j*2)
	{
		GetXTime();
		for (int i = 0 ; i < ITERATIONS ; i++)
		{
		    dig->ReadWaveform (slot, chan, startAddr, j, waveData);
		}
	
		xTime = GetXTime();
		xTime /= ITERATIONS;
		sprintf (lbuf, "Read waveform %d points, per point ", j);
		tester->DLog (AUTONUM, lbuf, xTime/j, 2 us, 3 * SPEEDFACTOR us, U_us);
	}
}

void MeasureDig ()
{
    UINT firstDigSlot = 0;
    for (int i = 1 ; i < OEM_TOTAL_SLOTS ; i++)
        if (! firstDigSlot)
            if (dig->IsDig(i))
                firstDigSlot = i;

    if (! firstDigSlot)
        tester->SetFailed();
    tester->DLog(500, "Dig API Measurements", NOLIMIT, U_NULL, "Board Detect");

    if (firstDigSlot)
    {
		MeasureWaveReadTime (firstDigSlot);
    }
}

