/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//---------------------------------------------------------------------------
// RF API performance tests.
//---------------------------------------------------------------------------

#include "StdAfx.h"
#include "TestExecApi.h"
#include "Performance.h"
#include "Rf16/Rf16IDriver.h"
#include "Rf16/Rf16Reg.h"

#ifdef WIN32
#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
#endif

#define ITERATIONS 100

void MeasureRf16()
{
    if (!rf16->IsRf16(RF16SLOT))
        tester->SetFailed();
    tester->DLog(650, "Rf16 API Measurements", NOLIMIT, U_NULL, "Subsystem Detect");

    if (!rf16->IsRf16(RF16SLOT))
		return;

	RF16_BANDWIDTH bw = RF16_3KHZ_BW;
	RF16_MEASTYPE type = RF16_SCALAR;
	RF16_MEASMODE mode = RF16_INCIDENT_MODE;
	unsigned int i;
	float level = -10.0, level2 = -12.0, farr[65536];
	double xTime = 0.0, freq = 2e8, freq2 = 2.1e8;
	char buf[128];
 
	GetXTime();
	for ( i = 0 ; i < ITERATIONS ; i++)
		rf16->Source( RF16_PORT1, level, freq );

	xTime = GetXTime();
	xTime /= ITERATIONS;
	tester->DLog (AUTONUM, "Source", xTime, U_ms);
 
	GetXTime();
	for ( i = 0 ; i < ITERATIONS ; i++)
		rf16->Source( RF16_PORT1, level, freq, level2, freq2 );

	xTime = GetXTime();
	xTime /= ITERATIONS;
	tester->DLog (AUTONUM, "SourceTwoTone", xTime, U_ms);
 
	GetXTime();
	for ( i = 0 ; i < ITERATIONS ; i++)
		rf16->MeasureSetup( RF16_PORT1, level, freq, bw, type, mode );

	xTime = GetXTime();
	xTime /= ITERATIONS;
	tester->DLog (AUTONUM, "MeasureSetup", xTime, U_ms);
 
	GetXTime();
	for ( i = 0 ; i < ITERATIONS ; i++)
		float result = Rf16Measure( RF16_PORT1 );

	xTime = GetXTime();
	xTime /= ITERATIONS;
	tester->DLog (AUTONUM, "Measure", xTime, U_ms);
 
	GetXTime();
	unsigned int count = 15;
	for ( i = 0 ; i < ITERATIONS ; i++)
		float result = Rf16MeasureAvg( RF16_PORT1, count );

	xTime = GetXTime();
	xTime /= ITERATIONS;
	sprintf( buf, "MeasureAvg (%d measurements)", count );
	tester->DLog (AUTONUM, buf, xTime, U_ms);
 
	type = RF16_TIME;
	rf16->MeasureSetup( RF16_PORT1, level, freq, bw, type, mode );
	int pnts = rf16->GetDigitizerPoints();
	GetXTime();
	for ( i = 0 ; i < ITERATIONS ; i++)
		rf16->Measure( RF16_PORT1, farr );

	xTime = GetXTime();
	xTime /= ITERATIONS;
	sprintf( buf, "MeasureArray (%d points)", pnts );
	tester->DLog (AUTONUM, buf, xTime, U_ms);
}
