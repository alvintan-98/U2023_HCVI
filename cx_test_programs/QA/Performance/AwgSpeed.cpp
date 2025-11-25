/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//---------------------------------------------------------------------------
// AWG API performance tests.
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

static void MeasureWaveLoadTime (UINT slot)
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
		    awg->LoadWaveform (slot, chan, startAddr, j, waveData);
		}
	
		xTime = GetXTime();
		xTime /= ITERATIONS;
		sprintf (lbuf, "Load waveform %d points, per point ", j);
		tester->DLog (AUTONUM, lbuf, xTime/j, 1 us, 2 * SPEEDFACTOR us, U_us);
	}
}

void MeasureAwg ()
{
    UINT firstAwgSlot = 0;
    for (int i = 1 ; i < OEM_TOTAL_SLOTS ; i++)
        if (! firstAwgSlot)
            if (awg->IsAwg(i))
                firstAwgSlot = i;

    if (! firstAwgSlot)
        tester->SetFailed();
    tester->DLog(400, "Awg API Measurements", NOLIMIT, U_NULL, "Board Detect");

    if (firstAwgSlot)
    {
		MeasureWaveLoadTime (firstAwgSlot);
    }
}

