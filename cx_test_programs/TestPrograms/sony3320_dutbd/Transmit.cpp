/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */


#include "stdafx.h"
#include "TestExecApi.h"
#include "sony3320_dutbd.h"
#include "user.h"
#include "math.h"
#include "time.h"
#include "Transmit.h"


#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


static double		offset_1 = 0.017    / 10.0;		// 0.1  deg
static double		offset_2 = offset_1 / 10.0;		// 0.01 deg
static double		d_val    = 0.0;


// ---------------------------------------------------------------------------
// Transmit    Test # 600
// ---------------------------------------------------------------------------
void Transmit(void)
{
const int	MAX_SUB_TEST =     4;
const int	MAXSAMPLES	 =  8192;

#define		msrAvgs			5

	float	result		[MAX_SUB_TEST+1];
	float	msrArray	[MAXSAMPLES];
	float	nullArray	[MAXSAMPLES];
	float	logArray	[MAXSAMPLES];
	int		n;	

	STISTATUS stat;
	

/*
	// get the magic number.
	double d;
	d = offset_1 * d_val + offset_2;
	loadSineWave (2, INV_IQSINE_START, d);
	d_val -= 1.0;

//	loadSineWave (2, INV_IQSINE_START, 0.0);
*/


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

	// ICC Setup
	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T606, ICC_PTS, AWG_TRIGGER_CPU, 1);	// 1:Single Run
//	awg->Start(16, AWG_DUAL_CHAN, T606, ICC_PTS, AWG_TRIGGER_CPU, 0);	// 0:Loop Forever
	awg->Wait(16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16,AWG_DUAL_CHAN, AWG_MARKER_BOTH );
	Wait(5 ms);

//	setupAwgWaveform(17.152 MHz, 1.0 V,  0 V);	// For eval.  board
	setupAwgWaveform(17.152 MHz, 250 mV, 0 V);	// For Katana board
	// -----------------------------------------------------------------------
	stat = awg->SetFS      (16, AWG_CHAN1, AWG_RANGE_1V, 279 mV + d_val, AWG_50OHM );
	stat = awg->SetFS      (16, AWG_CHAN1, AWG_RANGE_1V, 279 mV + 2 mV + d_val, AWG_50OHM );
	stat = awg->SetOffset  (16, AWG_CHAN1, 0 V, AWG_50OHM );
	stat = awg->SetFS      (16, AWG_CHAN2, AWG_RANGE_1V, 274 mV, AWG_50OHM );
	stat = awg->SetOffset  (16, AWG_CHAN2, 0 V, AWG_50OHM );
	// -----------------------------------------------------------------------

//IMAGCAL = 1.1332304403692;
//QMAGCAL = 1.1056523074818;
	
	stat = awg->SetFS      (16, AWG_CHAN1, AWG_RANGE_1V, 0.25 V * IMAGCAL, AWG_50OHM );
	stat = awg->SetFS      (16, AWG_CHAN2, AWG_RANGE_1V, 0.25 V * QMAGCAL, AWG_50OHM );

	stat = awg->Start(16, AWG_DUAL_CHAN, INV_IQSINE_START, IQSINE_PTS, AWG_TRIGGER_CPU, 0 );	// 0:Loop Forever
	Wait(5 ms);

float dummy = 0.25 V * IMAGCAL;
float dummy2 = 279 mV + 2 mV + d_val;
float dummy3 = 0.25 V * QMAGCAL;
float dummy4 = 274 mV;

	// Decrease RF signal to IF IN
	rf->IsolatePort(RF_PORT2);

//	----------------------------
//  Carrier GSM  Test # 606,607
//	----------------------------

	// Apply IF LO input source
	rf->Source(RF_PORT1, -10 dBm,  975 MHz);
//	rf->Source(RF_PORT1,  0 dBm,  975 MHz);

//	rf->MeasureSetup(RF_PORT5, -15 dBm, 195 MHz, RF_NO_FILTER, RF_FREQ);
//	rf->MeasureSetup(RF_PORT5, -25 dBm, 195 MHz, RF_250KLPF,   RF_FREQ);
	rf->MeasureSetup(RF_PORT5, -25 dBm, 195 MHz, RF_NO_FILTER, RF_FREQ);

	rf->SetDigClock(RF_PORT5, 8.192 MHz);
	rf->DigMeasureSetup(RFD_FREQ, 86,  MAXSAMPLES, RFD_INT_TRIG);

//	dig->SetRange(6, 1, DIG_RANGE_1V);
	Wait(20 ms);

	rf->DigStart(RFD_CHAN1);
	rf->DigReadArray(RFD_CHAN1, msrArray, nullArray);

//	For debug only -- logarithmic plotting
//	for (n = 0; n < MAXSAMPLES; n++)
//		logArray[n] = 10.0*log10(20.0*msrArray[n]*msrArray[n]);

    result[1] = 20.0 * (float)log10(msrArray[19] / msrArray[86]);	// Carrier / Lower side-band
    result[2] = 20.0 * (float)log10(msrArray[48] / msrArray[86]);	// Upper side-band / Lower side-band

	tester->DLog(606, "Carrier Leak GSM", result[1], minLimit[1], maxLimit[1], U_dB);
	tester->DLog(607, "L1 (67.7KHz) GSM", result[2], minLimit[2], maxLimit[2], U_dB);

	stat = awg->Stop(16, AWG_DUAL_CHAN);

//	----------------------------
//  Carrier DCS  Test # 634,635
//	----------------------------

	// ICC Setup
	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T634, ICC_PTS, AWG_TRIGGER_CPU, 1);	// 0:Loop Forever
//	awg->Start(16, AWG_DUAL_CHAN, T634, ICC_PTS, AWG_TRIGGER_CPU, 0);	// 0:Loop Forever
	awg->Wait(16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16,AWG_DUAL_CHAN, AWG_MARKER_BOTH );
	Wait(5 ms);

//	setupAwgWaveform(17.152 MHz, 1.0 V,  0 V);	// For eval.  board
	setupAwgWaveform(17.152 MHz, 250 mV, 0 V);	// For Katana board
	// -----------------------------------------------------------------------
	stat = awg->SetFS      (16, AWG_CHAN1, AWG_RANGE_1V, 279 mV + 2 mV, AWG_50OHM );
	stat = awg->SetOffset  (16, AWG_CHAN1, 0 V, AWG_50OHM );
	stat = awg->SetFS      (16, AWG_CHAN2, AWG_RANGE_1V, 274 mV, AWG_50OHM );
	stat = awg->SetOffset  (16, AWG_CHAN2, 0 V, AWG_50OHM );
	// -----------------------------------------------------------------------
	stat = awg->Start(16, AWG_DUAL_CHAN, INV_IQSINE_START, IQSINE_PTS, AWG_TRIGGER_CPU, 0 );	// 0:Loop Forever

//	rf->MeasureSetup(RF_PORT5, -15 dBm, 325 MHz, RF_NO_FILTER, RF_FREQ);
//	rf->MeasureSetup(RF_PORT5, -25 dBm, 325 MHz, RF_250KLPF,   RF_FREQ);
	rf->MeasureSetup(RF_PORT5, -25 dBm, 325 MHz, RF_NO_FILTER, RF_FREQ);

	rf->SetDigClock(RF_PORT5, 8.192 MHz);
	rf->DigMeasureSetup(RFD_FREQ, 86, MAXSAMPLES, RFD_INT_TRIG);
//	dig->SetRange(6, 1, DIG_RANGE_1V);
	Wait(20 ms);	
	rf->DigStart	(RFD_CHAN1);
	rf->DigReadArray(RFD_CHAN1, msrArray, nullArray);

//	For debug only -- logarithmic plotting
//	for (n = 0; n < MAXSAMPLES; n++)
//		logArray[n] = 10.0*log10(20.0*msrArray[n]*msrArray[n]);

	result[3] = 20.0 * (float)log10(msrArray[19] / msrArray[86]);	// Carrier / Lower side-band
	result[4] = 20.0 * (float)log10(msrArray[48] / msrArray[86]);	// Upper side-band / Lower side-band

	tester->DLog(634, "Carrier Leak DCS", result[3], minLimit[3], maxLimit[3], U_dB);
	tester->DLog(635, "L1 (67.7KHz) DCS", result[4], minLimit[4], maxLimit[4], U_dB);

	stat = awg->Stop(16, AWG_DUAL_CHAN);


//	--------------------------
//  CLEANUP
//	--------------------------
	// Relay Open for PORT5
	ovi ->SetCBits(3, 6, OVI_RELAY_OPEN);

	// Disconnect RFD CHAN1
	rf->DigDisconnect(RFD_CHAN1);
}