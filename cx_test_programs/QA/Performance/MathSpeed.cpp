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
#include "MathLib.h"
#include "StepDll.h"

#ifdef WIN32
#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
#endif

#define ITERATIONS 10


#define minSize 256
#define maxSize 65536*4

static void MeasureRealFftTime ()
{
	float  *timeData, *freqData;
	double xTime = 0.0;
	int i,j;
	int startAddr = 0;
	int chan = 1;
	char lbuf[128];

	for (j= minSize; j <= maxSize; j = j*2)
	{
		timeData = new float[j];
		freqData = new float[j];

		for (i=0; i < j; i++) 
		{
			timeData[i] = 0;
		}
		timeData[1] = 1.0;

		// generate coefficients
		MathLib::Rfft (timeData, freqData, j);
		GetXTime();
		for ( i = 0 ; i < ITERATIONS ; i++)
		{
			MathLib::Rfft (timeData, freqData, j);
		}
	
		xTime = GetXTime();
		xTime /= ITERATIONS;
		sprintf (lbuf, "Real forward fft %d points \n", j );
		tester->DLog (AUTONUM, lbuf, xTime, U_ms);

		GetXTime();
		for ( i = 0 ; i < ITERATIONS ; i++)
		{
			MathLib::Rift (timeData, freqData, j);
		}
	
		xTime = GetXTime();
		xTime /= ITERATIONS;
		sprintf (lbuf, "Real Inverse fft %d points \n", j );
		tester->DLog (AUTONUM, lbuf, xTime, U_ms);

		delete[] timeData;
		delete[] freqData;

	}



	for (j= minSize; j <= maxSize; j = j*2)
	{
		timeData = new float[2*j];
		freqData = new float[2*j];
		for (i=0; i < 2*j; i++) 
		{
			timeData[i] = 0;
		}
		// generate coefficients
		MathLib::Cfft (timeData, freqData, j);
		GetXTime();
		for ( i = 0 ; i < ITERATIONS ; i++)
		{
			MathLib::Cfft (timeData, freqData, j);
		}
	
		xTime = GetXTime();
		xTime /= ITERATIONS;
		sprintf (lbuf, "Complex forward fft %d points \n", j );
		tester->DLog (AUTONUM, lbuf, xTime, U_ms);

		GetXTime();
		for (i = 0 ; i < ITERATIONS ; i++)
		{
			MathLib::Cift (freqData, timeData, j);
		}
	
		xTime = GetXTime();
		xTime /= ITERATIONS;
		sprintf (lbuf, "Complex Inverse fft %d points \n", j );
		tester->DLog (AUTONUM, lbuf, xTime, U_ms);

		delete[] timeData;
		delete[] freqData;
	}


}

void MeasureMath ()
{
	MeasureRealFftTime ();
}
