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
#include "DigAcCal.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

void DigAcCal::AcquireEdgesoverInterval (char * chmap, schmooParams scmoop)
{
	long **scmooGridX = new long * [scmoop.TstepsOverInterval]; 
	for (long j=0; j < scmoop.TstepsOverInterval; j++) 
	scmooGridX[j] = new long[scmoop.VstepsOverInterval];
	// Do a quick assesment as to where edge boundries are
	double voltage, edge;
	double vi = fabs(scmoop.VInterval.HiV - scmoop.VInterval.LoV) / scmoop.VstepsOverInterval;
	double ti = fabs(scmoop.TInterval.startTime - scmoop.TInterval.endTime) / scmoop.TstepsOverInterval; 
	unsigned long chanCounter[16];
	long Tindex=0 , Vindex=0;
	for (Vindex = 0; Vindex <scmoop.VstepsOverInterval; Vindex++)
	{	
		voltage = (Vindex * vi) + scmoop.VInterval.LoV;
		ddp-> SetRef(chmap, DDP_VOH, voltage); tester->WaitmSec(5);
		for (Tindex = 0; Tindex < scmoop.TstepsOverInterval; Tindex++) 	
		{
			edge = (Tindex * ti) + scmoop.TInterval.startTime;
			ddp->Delays (chmap, "Tset2", DDP_COMPARE, edge, edge + 5e-9);
			ddp->BurstEnableAt( "burst_self" );
			while (ddp->BurstInProgress());
			ddp->ReadFailCounter (chmap, chanCounter);
			scmooGridX[Tindex][Vindex] = chanCounter[0];
		
		}
	}
	FILE *realTimeDie=NULL;
	realTimeDie =fopen ("c:\\ passFail.txt", "w+");
	fprintf (realTimeDie, "Time Spacing %e  Voltage Spacing %e\n", ti, vi);
	for (Vindex = 0; Vindex <scmoop.VstepsOverInterval; Vindex++)
	{	
		for (Tindex = 0; Tindex < scmoop.TstepsOverInterval; Tindex++) 	
			fprintf (realTimeDie, "%i\t", scmooGridX[Tindex][Vindex]);
		fprintf (realTimeDie, "\n");
	}
}
	