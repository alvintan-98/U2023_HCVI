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
#include "Modulation_Spectrum.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

// ------------------------------------------------------------------------
// Modulation Spectrum  # 800
// ------------------------------------------------------------------------
void Modulation_Spectrum(void)
{
	const int MAX_SUB_TEST	= 4;

	float	result[MAX_SUB_TEST+1];
	float	fftLength;
	float	rfdClk;
	float	systemNoise;
	float	lowerNoise;
	float	upperNoise;
	float	gain;

	STISTATUS stat;


//	--------------------------
//  SETUP
//	--------------------------
	if ( !dutPowerOn ) {
		powerUpDut(3 V);
		setupIQoffset(1.5 V);
	}

	// Relay Close for PORT5
	ovi ->SetCBits(3, 6, OVI_RELAY_CLOSE);


//	---------------------------------
//  GSM Modulation Spectrum 801,802
//	---------------------------------

	// ICC Setup
	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T801, ICC_PTS, AWG_TRIGGER_CPU, 1);	// 1:Single Run
//	awg->Start(16, AWG_DUAL_CHAN, T801, ICC_PTS, AWG_TRIGGER_CPU, 0);	// 0:Loop Forever
	awg->Wait(16, AWG_DUAL_CHAN, 50);
	awg->DisableMarker(16,AWG_DUAL_CHAN, AWG_MARKER_BOTH );
	Wait(5 ms);

//	setupAwgWaveform(4.333333 MHz, 1.0 V,  0 V);	// For eval.  board
	setupAwgWaveform(4.333333 MHz, 250 mV, 0 V);	// For Katana board
	stat = awg->Start(16, AWG_DUAL_CHAN, GMSK_START, GMSK_PTS, AWG_TRIGGER_CPU, 0 );	// 0:Loop Forever

	// Apply IF LO input source
	rf->Source(RF_PORT1, -5 dBm,  975 MHz);
//	rf->Source(RF_PORT1, 0 dBm,  975 MHz);

	fftLength	= 8192;
	rfdClk		= (13/3) MHz;
	systemNoise = 0.0;
	gain		= 0;
//	gain		= 16;

	phaseNoiseSSB_v(RF_PORT5, 195 MHz, 400 KHz, 30 KHz, fftLength, rfdClk, systemNoise, gain, &lowerNoise, &upperNoise);

	result[1] = lowerNoise;		// 801
	result[2] = upperNoise;		// 802

	tester->DLog(801, "GSM -400KHz", result[1], minLimit[1], maxLimit[1], U_dB);
	tester->DLog(802, "GSM +400KHz", result[2], minLimit[2], maxLimit[2], U_dB);

	stat = awg->Stop( 16, AWG_DUAL_CHAN);


//	----------------------------------
//  DCS Modulation Spectrum 803,804
//	----------------------------------

	// ICC Setup
	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T803, ICC_PTS, AWG_TRIGGER_CPU, 1);	// 1:Single Run
//	awg->Start(16, AWG_DUAL_CHAN, T803, ICC_PTS, AWG_TRIGGER_CPU, 0);	// 0:Loop Forever
	awg->Wait(16, AWG_DUAL_CHAN, 50);
	awg->DisableMarker(16,AWG_DUAL_CHAN, AWG_MARKER_BOTH );
	Wait(5 ms);

//	setupAwgWaveform(4.333333 MHz, 1.0 V,  0 V);	// For eval.  board
	setupAwgWaveform(4.333333 MHz, 250 mV, 0 V);	// For Katana board
	stat = awg->Start(16, AWG_DUAL_CHAN, GMSK_START, GMSK_PTS, AWG_TRIGGER_CPU, 0 );	// 0:Loop Forever
	
	phaseNoiseSSB_v(RF_PORT5, 325 MHz, 400 KHz, 30 KHz, fftLength, rfdClk, systemNoise, gain, &lowerNoise, &upperNoise);

	result[3] = lowerNoise;		// 803
	result[4] = upperNoise;		// 804

	tester->DLog(803, "DCS -400KHz", result[3], minLimit[3], maxLimit[3], U_dB);
	tester->DLog(804, "DCS +400KHz", result[4], minLimit[4], maxLimit[4], U_dB);

	stat = awg->Stop( 16, AWG_DUAL_CHAN);

	// Relay Open for PORT5
	ovi ->SetCBits(3, 6, OVI_RELAY_OPEN);
}