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
#include "sony3320_dutbd.h"
#include "user.h"
#include "math.h"
#include "time.h"
#include "stdlib.h"
#include "ChargePump.h"

#include "C:\\StepTech\\Include\\stidsp2.h"
//#include "C:\\StepTech\\src\\stidsp2.cpp"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

// -------------------------------------------------------------
// ChargePump Test #601-605,624-628
// -------------------------------------------------------------
void	ChargePump(void)
{
const int	MAX_SUB_TEST = 10;
/*
const int	MAXSAMPLES	 = 4098;
const float sampleClock  = 12.8 MHz;
const int	points		 = 128;
const int   numberOftone =  32;
*/
const int	MAXSAMPLES	 = 1024;
const float sampleClock  = 12.8 MHz;
const int	points		 = 128;
const int   numberOftone =   8;

	float	result   [MAX_SUB_TEST+1];
	float	msrArray [MAXSAMPLES];
	float	nullArray[MAXSAMPLES];
	float	avgArray [points];
	float	gain;
	int		i;
	int		n;

//	--------------------------
//  SETUP
//	--------------------------

	if ( !dutPowerOn ) 
	{
		powerUpDut(3 V);
		setupIQoffset(1.5 V);
	}

	// Relay Close for PORT5
	ovi ->SetCBits(3, 6, OVI_RELAY_CLOSE);

	// Apply 1.5 V at Pin 4
	ovi->SetVoltage (4, 1, 1.5 V, 100 mA, -100 mA, OVI_RANGE_1A );
	ovi->SetRelays  (4, 1, OVI_RELAY_CLOSE, OVI_RELAY_OUTPUT);



//  == GSM === //	
//	----------------------------------------------------
//  Charge Pump Output Current 0.6mA(Positive) Test# 601
//	----------------------------------------------------

	// ICC Setup
	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T601, ICC_PTS, AWG_TRIGGER_CPU, 1);
	awg->Wait( 16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16,AWG_CHAN1, AWG_MARKER_BOTH );
	awg->DisableMarker(16,AWG_CHAN2, AWG_MARKER_BOTH );
	
	// Apply Sum Loop IN source
	rf->Source(RF_PORT6,  0 dBm,  880.1 MHz);

	// Apply IF_MON input source
	rf->Source(RF_PORT5, -5 dBm + PAT_PORT5, 195 MHz);

	// Apply LO/RF input source
	rf->SourceAuxiliary(RF_PORT7,  -5 dBm, 1370 MHz);

	rf->DigConnect		(RFD_CHAN3, 1 V, RFD_NO_FILTER, RFD_LOCALGS, sampleClock);
	rf->DigMeasureSetup (RFD_TIME, 19, MAXSAMPLES, RFD_INT_TRIG);
	Wait(20 ms);

	rf->DigStart	(RFD_CHAN3);
	rf->DigReadArray(RFD_CHAN3, msrArray, nullArray);

	memset( avgArray, 0x00, sizeof(avgArray) );	
	for( n= 0; n < numberOftone; n++ ) 
	{
		for( i = 0; i < points; i++)
			avgArray[i] += (msrArray[i + (n * points)] / numberOftone);
	}
	qsort( (void *)avgArray, points, sizeof(float), fcmp );

	result[1] = (avgArray[points-1] - avgArray[0]) / 1000.0;
	tester->DLog(601, "Charge Pump 0.6mA(Pos) GSM", result[1], minLimit[1], maxLimit[1], U_uA);

//	-----------------------------------------------------
//  Charge Pump Output Current 0.15mA(Positive) Test# 602
//	-----------------------------------------------------

	// ICC Setup
	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T602, ICC_PTS, AWG_TRIGGER_CPU, 1);
	awg->Wait( 16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16,AWG_CHAN1, AWG_MARKER_BOTH );
	awg->DisableMarker(16,AWG_CHAN2, AWG_MARKER_BOTH );

	rf->DigConnect		(RFD_CHAN3, 400 mV, RFD_NO_FILTER, RFD_LOCALGS, sampleClock);
	dig->SetRange(6, RFD_CHAN3, DIG_RANGE_1V);
	rf->DigMeasureSetup (RFD_TIME, 19, MAXSAMPLES, RFD_INT_TRIG);
	Wait(20 ms);

	rf->DigStart	(RFD_CHAN3);
	rf->DigReadArray(RFD_CHAN3, msrArray, nullArray);

	memset( avgArray, 0x00, sizeof(avgArray) );	
	for( n= 0; n < numberOftone; n++ ) {
		for( i = 0; i < points; i++)
			avgArray[i] += (msrArray[i + (n * points)] / numberOftone);
	}
	qsort( (void *)avgArray, points, sizeof(float), fcmp );

	result[2] = (avgArray[points-1] - avgArray[0]) / 1000.0;
	tester->DLog(602, "Charge Pump 0.15mA(Pos) GSM", result[2], minLimit[2], maxLimit[2], U_uA);

//	-----------------------------------------------------
//  Charge Pump Output Current 0.3mA(Positive) Test# 603
//	-----------------------------------------------------

	// ICC Setup
	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T603, ICC_PTS, AWG_TRIGGER_CPU, 1);
	awg->Wait( 16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16,AWG_CHAN1, AWG_MARKER_BOTH );
	awg->DisableMarker(16,AWG_CHAN2, AWG_MARKER_BOTH );

	rf->DigConnect		(RFD_CHAN3, 1 V, RFD_NO_FILTER, RFD_LOCALGS, sampleClock);
	rf->DigMeasureSetup (RFD_TIME, 19, MAXSAMPLES, RFD_INT_TRIG);
	Wait(20 ms);

	rf->DigStart	(RFD_CHAN3);
	rf->DigReadArray(RFD_CHAN3, msrArray, nullArray);

	memset( avgArray, 0x00, sizeof(avgArray) );	
	for( n= 0; n < numberOftone; n++ ) {
		for( i = 0; i < points; i++)
			avgArray[i] += (msrArray[i + (n * points)] / numberOftone);
	}
	qsort( (void *)avgArray, points, sizeof(float), fcmp );

	result[3] = (avgArray[points-1] - avgArray[0]) / 1000.0;
	tester->DLog(603, "Charge Pump 0.3mA(Pos) GSM", result[3], minLimit[3], maxLimit[3], U_uA);

//	-----------------------------------------------------
//  Charge Pump Output Current 0.45mA(Positive) Test# 604
//	-----------------------------------------------------

	// ICC Setup
	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T604, ICC_PTS, AWG_TRIGGER_CPU, 1);
	awg->Wait( 16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16,AWG_CHAN1, AWG_MARKER_BOTH );
	awg->DisableMarker(16,AWG_CHAN2, AWG_MARKER_BOTH );

	rf->DigConnect		(RFD_CHAN3, 1 V, RFD_NO_FILTER, RFD_LOCALGS, sampleClock);
	rf->DigMeasureSetup (RFD_TIME, 19, MAXSAMPLES, RFD_INT_TRIG);
	Wait(20 ms);

	rf->DigStart	(RFD_CHAN3);
	rf->DigReadArray(RFD_CHAN3, msrArray, nullArray);

	memset( avgArray, 0x00, sizeof(avgArray) );	
	for( n= 0; n < numberOftone; n++ ) {
		for( i = 0; i < points; i++)
			avgArray[i] += (msrArray[i + (n * points)] / numberOftone);
	}
	qsort( (void *)avgArray, points, sizeof(float), fcmp );

	result[4] = (avgArray[points-1] - avgArray[0]) / 1000.0;
	tester->DLog(604, "Charge Pump 0.45mA(Pos) GSM", result[4], minLimit[4], maxLimit[4], U_uA);

//	-----------------------------------------------------
//  Charge Pump Output Current 0.6mA(Negative) Test# 605
//	-----------------------------------------------------

	// ICC Setup
	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T605, ICC_PTS, AWG_TRIGGER_CPU, 1);
	awg->Wait( 16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16,AWG_CHAN1, AWG_MARKER_BOTH );
	awg->DisableMarker(16,AWG_CHAN2, AWG_MARKER_BOTH );

	rf->DigConnect		(RFD_CHAN3, 1 V, RFD_NO_FILTER, RFD_LOCALGS, sampleClock);
	rf->DigMeasureSetup (RFD_TIME, 19, MAXSAMPLES, RFD_INT_TRIG);
	Wait(20 ms);

	rf->DigStart	(RFD_CHAN3);
	rf->DigReadArray(RFD_CHAN3, msrArray, nullArray);

	memset( avgArray, 0x00, sizeof(avgArray) );	
	for( n= 0; n < numberOftone; n++ ) {
		for( i = 0; i < points; i++)
			avgArray[i] += (msrArray[i + (n * points)] / numberOftone);
	}
	qsort( (void *)avgArray, points, sizeof(float), fcmp );

	result[5] = (avgArray[points-1] - avgArray[0]) / 1000.0;
	result[5] *= -1.0;
	tester->DLog(605, "Charge Pump 0.6mA(Neg) GSM", result[5], minLimit[5], maxLimit[5], U_uA);


//  == DCS === //	
//	-----------------------------------------------------
//  Charge Pump Output Current 0.15mA(Positive) Test# 624
//	-----------------------------------------------------

	// ICC Setup
	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T624, ICC_PTS, AWG_TRIGGER_CPU, 1);
	awg->Wait( 16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16,AWG_CHAN1, AWG_MARKER_BOTH );
	awg->DisableMarker(16,AWG_CHAN2, AWG_MARKER_BOTH );
	
	// Apply Sum Loop IN source
	rf->Source(RF_PORT6,  0 dBm, 1710.1 MHz);

	// Apply IF_MON input source
	rf->Source(RF_PORT5, -5 dBm + PAT_PORT5, 325 MHz);

	// Apply LO/RF input source
	rf->SourceAuxiliary(RF_PORT7,  -5 dBm, 1385 MHz);

	rf->DigConnect		(RFD_CHAN3, 500 mV, RFD_NO_FILTER, RFD_LOCALGS, sampleClock);
	rf->DigMeasureSetup (RFD_TIME, 19, MAXSAMPLES, RFD_INT_TRIG);
	Wait(20 ms);
	rf->DigStart	(RFD_CHAN3);
	rf->DigReadArray(RFD_CHAN3, msrArray, nullArray);
	
	memset( avgArray, 0x00, sizeof(avgArray) );	
	for( n= 0; n < numberOftone; n++ ) {
		for( i = 0; i < points; i++)
			avgArray[i] += (msrArray[i + (n * points)] / numberOftone);
	}
	qsort( (void *)avgArray, points, sizeof(float), fcmp );

	result[6] = (avgArray[points-1] - avgArray[0]) / 1000.0;
	tester->DLog(624, "Charge Pump 0.15mA(Pos) DCS", result[6], minLimit[6], maxLimit[6], U_uA);

//	-----------------------------------------------------
//  Charge Pump Output Current 0.3mA(Positive) Test# 625
//	-----------------------------------------------------

	// ICC Setup
	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T625, ICC_PTS, AWG_TRIGGER_CPU, 1);
	awg->Wait( 16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16,AWG_CHAN1, AWG_MARKER_BOTH );
	awg->DisableMarker(16,AWG_CHAN2, AWG_MARKER_BOTH );
	
	rf->DigConnect		(RFD_CHAN3, 1 V, RFD_NO_FILTER, RFD_LOCALGS, sampleClock);
	rf->DigMeasureSetup (RFD_TIME, 19, MAXSAMPLES, RFD_INT_TRIG);
	Wait(20 ms);
	rf->DigStart	(RFD_CHAN3);
	rf->DigReadArray(RFD_CHAN3, msrArray, nullArray);
	
	memset( avgArray, 0x00, sizeof(avgArray) );	
	for( n= 0; n < numberOftone; n++ ) {
		for( i = 0; i < points; i++)
			avgArray[i] += (msrArray[i + (n * points)] / numberOftone);
	}
	qsort( (void *)avgArray, points, sizeof(float), fcmp );

	result[7] = (avgArray[points-1] - avgArray[0]) / 1000.0;
	tester->DLog(625, "Charge Pump 0.3mA(Pos) DCS", result[7], minLimit[7], maxLimit[7], U_uA);

//	-----------------------------------------------------
//  Charge Pump Output Current 0.45mA(Positive) Test# 626
//	-----------------------------------------------------

	// ICC Setup
	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T626, ICC_PTS, AWG_TRIGGER_CPU, 1);
	awg->Wait( 16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16,AWG_CHAN1, AWG_MARKER_BOTH );
	awg->DisableMarker(16,AWG_CHAN2, AWG_MARKER_BOTH );
	
	rf->DigConnect		(RFD_CHAN3, 1 V, RFD_NO_FILTER, RFD_LOCALGS, sampleClock);
	rf->DigMeasureSetup (RFD_TIME, 19, MAXSAMPLES, RFD_INT_TRIG);
	Wait(20 ms);
	rf->DigStart	(RFD_CHAN3);
	rf->DigReadArray(RFD_CHAN3, msrArray, nullArray);
	
	memset( avgArray, 0x00, sizeof(avgArray) );	
	for( n= 0; n < numberOftone; n++ ) {
		for( i = 0; i < points; i++)
			avgArray[i] += (msrArray[i + (n * points)] / numberOftone);
	}
	qsort( (void *)avgArray, points, sizeof(float), fcmp );

	result[8] = (avgArray[points-1] - avgArray[0]) / 1000.0;
	tester->DLog(626, "Charge Pump 0.45mA(Pos) DCS", result[8], minLimit[8], maxLimit[8], U_uA);

//	-----------------------------------------------------
//  Charge Pump Output Current 0.6mA(Positive) Test# 627
//	-----------------------------------------------------

	// ICC Setup
	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T627, ICC_PTS, AWG_TRIGGER_CPU, 1);
	awg->Wait( 16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16,AWG_CHAN1, AWG_MARKER_BOTH );
	awg->DisableMarker(16,AWG_CHAN2, AWG_MARKER_BOTH );
	
	rf->DigConnect		(RFD_CHAN3, 1 V, RFD_NO_FILTER, RFD_LOCALGS, sampleClock);
	rf->DigMeasureSetup (RFD_TIME, 19, MAXSAMPLES, RFD_INT_TRIG);
	Wait(20 ms);
	rf->DigStart	(RFD_CHAN3);
	rf->DigReadArray(RFD_CHAN3, msrArray, nullArray);
	
	memset( avgArray, 0x00, sizeof(avgArray) );	
	for( n= 0; n < numberOftone; n++ ) {
		for( i = 0; i < points; i++)
			avgArray[i] += (msrArray[i + (n * points)] / numberOftone);
	}
	qsort( (void *)avgArray, points, sizeof(float), fcmp );

	result[9] = (avgArray[points-1] - avgArray[0]) / 1000.0;
	tester->DLog(627, "Charge Pump 0.6mA(Pos) DCS", result[9], minLimit[9], maxLimit[9], U_uA);

//	-----------------------------------------------------
//  Charge Pump Output Current 0.6mA(Negative) Test# 628
//	-----------------------------------------------------

	// ICC Setup
	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T628, ICC_PTS, AWG_TRIGGER_CPU, 1);
	awg->Wait( 16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16,AWG_CHAN1, AWG_MARKER_BOTH );
	awg->DisableMarker(16,AWG_CHAN2, AWG_MARKER_BOTH );
	
	rf->DigConnect		(RFD_CHAN3, 1 V, RFD_NO_FILTER, RFD_LOCALGS, sampleClock);
	rf->DigMeasureSetup (RFD_TIME, 19, MAXSAMPLES, RFD_INT_TRIG);
	Wait(20 ms);
	rf->DigStart	(RFD_CHAN3);
	rf->DigReadArray(RFD_CHAN3, msrArray, nullArray);
	
	memset( avgArray, 0x00, sizeof(avgArray) );	
	for( n= 0; n < numberOftone; n++ ) {
		for( i = 0; i < points; i++)
			avgArray[i] += (msrArray[i + (n * points)] / numberOftone);
	}
	qsort( (void *)avgArray, points, sizeof(float), fcmp );

	result[10] = (avgArray[points-1] - avgArray[0]) / 1000.0;
	result[10] *= -1.0;
	tester->DLog(628, "Charge Pump 0.6mA(Neg) DCS", result[10], minLimit[10], maxLimit[10], U_uA);


//	--------------------------
//  CLEANUP
//	--------------------------
	// Disconnect RDF Chan3
	rf->DigDisconnect(RFD_CHAN3);
	// Relay Open  for PORT5
	ovi ->SetCBits(3, 6, OVI_RELAY_OPEN);
	// Relay Open  for Pin 4
	ovi->SetRelays(4, 1, OVI_RELAY_OPEN, OVI_RELAY_OUTPUT);
	
	rf->SourceAuxiliary(RF_PORT7,  -100 dBm, 500 MHz);
	rf->SetAuxiliarySourceOff(RF_PORT7);
}