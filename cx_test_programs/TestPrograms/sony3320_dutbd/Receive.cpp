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
#include "Receive.h"

#include "C:\\StepTech\\Include\\stidsp2.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

// ------------------------------------------------------------------
// Receive    Test # 300
// ------------------------------------------------------------------
void Receive(void)
{
const int	MAX_SUB_TEST	= 15;
#define		MAXSAMPLES		4096

	float	result[MAX_SUB_TEST+1];
	float	array    [MAXSAMPLES];
	float	fftArray [MAXSAMPLES];
	float	iArray   [MAXSAMPLES];
	float	qArray   [MAXSAMPLES];
	float	ifftArray[MAXSAMPLES];
	float	qfftArray[MAXSAMPLES];
	float	nullArray[MAXSAMPLES];
	float	magnitude;
	double	iPhase, qPhase, phaseCal;

	float	ifLvl;
	float	DBM0 = sqrt(1e-3f * 50.0);
	float	maxGainI;
	float	maxGainQ;
	float	minGainI;
	float	minGainQ;

	float	answer;

//	--------------------------
//  SETUP
//	--------------------------
	if ( !dutPowerOn ) 
	{
		powerUpDut(3 V);
		setupIQoffset(1.5 V);
	}


//	------------------------------------------------------
//  Minimum Voltage Gain I  (Input = -20dBm)	Test# 302
//  Minimum Voltage Gain Q  (Input = -20dBm)	Test# 310
//	------------------------------------------------------

//	USHORT tmp1[1024], tmp2[1024], tmp3[1024];
//	awg->ReadMarker (16,1,0, 545,  AWG_MARKER_2, tmp1);
//	awg->ReadMarker (16,2,0, 545,  AWG_MARKER_BOTH, tmp2, tmp3);

	// ICC Setup
	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T302, ICC_PTS, AWG_TRIGGER_CPU, 1);	// 1:Single Run
//	awg->Start(16, AWG_DUAL_CHAN, T302, ICC_PTS, AWG_TRIGGER_CPU, 0);	// 0:Loop Forever
	awg->Wait( 16, AWG_DUAL_CHAN, 3);
	awg->DisableMarker(16,AWG_DUAL_CHAN, AWG_MARKER_BOTH );

	// Apply IF IN input source,
	rf->Source(RF_PORT2, -20 dBm + PAT_PORT2,  440.067 MHz);

	// Apply IF LO input source
	rf->Source(RF_PORT1, -10 dBm,  880 MHz);
//	rf->Source(RF_PORT1,  -7 dBm,  880 MHz);
 
	// Measure with RFD.
	rf->DigConnect(RFD_CHAN1, 30 mV, RFD_NO_FILTER, RFD_LOCALGS, 4.096 MHz);
	rf->DigConnect(RFD_CHAN2, 30 mV, RFD_NO_FILTER, RFD_LOCALGS, 4.096 MHz);

	rf->DigMeasureSetup(RFD_FREQ, 67, 4096, RFD_INT_TRIG);
	Wait(20 ms);

	rf->DigStart	(RFD_DUAL_CHAN);
	rf->DigReadArray(RFD_DUAL_CHAN, iArray, qArray);

	// I
	result[2] = minGainI = 20.0 * (float)log10(iArray[67] / DBM0) - (-20 dBm);
	tester->DLog(302, "Min Gain I", result[2], minLimit[2], maxLimit[2], U_dB);

	// Q
	result[4] = minGainQ = 20.0 * (float)log10(qArray[67] / DBM0) - (-20 dBm);
	tester->DLog(310, "Min Gain Q", result[4], minLimit[4], maxLimit[4], U_dB);


//	------------------------------------------------------
//  Maximum Voltage Gain I  (Input = -60dBm)	Test# 301
//  Maximum Voltage Gain Q  (Input = -60dBm)	Test# 309
//	------------------------------------------------------

	ifLvl = -60 dBm;

	// ICC Setup
	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T301, ICC_PTS, AWG_TRIGGER_CPU, 1);	// 1:Single Run
//	awg->Start(16, AWG_DUAL_CHAN, T301, ICC_PTS, AWG_TRIGGER_CPU, 0);	// 0:Loop Forever
	awg->Wait( 16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16,AWG_DUAL_CHAN, AWG_MARKER_BOTH );

	// Apply IF IN input source
	rf->Source(RF_PORT2, ifLvl + PAT_PORT2,  440.067 MHz);

	// Measure with RF Digitizer.   
	rf->DigConnect(RFD_CHAN1,  500 mV, RFD_NO_FILTER, RFD_LOCALGS, 4.096 MHz);
	rf->DigConnect(RFD_CHAN2,  500 mV, RFD_NO_FILTER, RFD_LOCALGS, 4.096 MHz);
	Wait(10 ms);

	rf->DigStart(RFD_DUAL_CHAN);
	rf->DigReadArray(RFD_DUAL_CHAN, iArray, qArray);

	// I
	result[1] = maxGainI = 20.0 * (float)log10(iArray[67] / DBM0) - ifLvl;
	tester->DLog(301, "Max Gain I", result[1], minLimit[1], maxLimit[1], U_dB);

	// Q
	result[3] = maxGainQ = 20.0 * (float)log10(qArray[67] / DBM0) - ifLvl;
	tester->DLog(309, "Max Gain Q", result[3], minLimit[3], maxLimit[3], U_dB);


//	--------------------------------------------------------------
//  Gain Mismatch (1) test#309 - test#301	Test# 359
//	--------------------------------------------------------------
	result[15] = result[3] - result[1];
	tester->DLog(359, "I/Q Gain  Mismatch(1)", result[15], minLimit[15], maxLimit[15], U_dB);


//	--------------------------------------
//	I to Q Phase Mismatch		Test# 358
//	--------------------------------------
	// start sampling	
	dig->Start		 (6, DIG_DUAL_CHAN, 0, 4096, DIG_TRIGGER_CPU);
	dig->ReadWaveform(6, DIG_DUAL_CHAN,	0, 4096, iArray, qArray);

	stiRfft (iArray, ifftArray, MAXSAMPLES);
	stiRfft (qArray, qfftArray, MAXSAMPLES);

	// Get angle of I
	iPhase = atan2(ifftArray[135], ifftArray[134]);

	// Get angle of Q
	qPhase = atan2(qfftArray[135], qfftArray[134]);

	result[14] = (qPhase - iPhase) - (pi / 2.0);	// Subtract 90 deg for I/Q

	if (result[14] < (-pi))
		result[14] += (2.0 * pi);
	
	// use Cal Factor
//	result[14] -= digPhaseCal;

	tester->DLog(358, "I/Q Phase Mismatch", result[14], minLimit[14], maxLimit[14], U_deg);

	
//	----------------------------------------------------------------------
//  Base Band Filter I ATT. 200KHz -> 100KHz  (Input = -60dBm)	Test# 324
//  Base Band Filter Q ATT. 200KHz -> 100KHz  (Input = -60dBm)	Test# 327
//	----------------------------------------------------------------------

	// Apply IF IN input source
	rf->Source(RF_PORT2, -60 dBm + PAT_PORT2,  440.100 MHz);
	Wait(5 ms);

	// Measure with RFx Digitizer.   
	rf->DigStart(RFD_DUAL_CHAN);
	rf->DigReadArray(RFD_DUAL_CHAN, iArray, qArray);

	// I
	result[10] = 20.0 * (float)log10(iArray[100] / DBM0) - ifLvl;
	result[10] -= maxGainI; 
	tester->DLog(324, "Filter I 100kHz", result[10], minLimit[10], maxLimit[10], U_dB);

	// Q
	result[12] = 20.0 * (float)log10(qArray[100] / DBM0) - ifLvl;
	result[12] -= maxGainQ; 
	tester->DLog(327, "Filter Q 100kHz", result[12], minLimit[12], maxLimit[12], U_dB);


//	--------------------------------------------------------------
//  Base Band Filter I ATT. 400KHz  (Input = -60dBm)	Test# 325
//  Base Band Filter Q ATT. 400KHz  (Input = -60dBm)	Test# 328
//	--------------------------------------------------------------

	// Apply IF IN input source
    rf->Source(RF_PORT2, -60 dBm + PAT_PORT2,  440.400 MHz);
	Wait(5 ms);

	// Measure with RFx Digitizer.   
	rf->DigStart(RFD_DUAL_CHAN);
	rf->DigReadArray(RFD_DUAL_CHAN, iArray, qArray);

	// I
	result[11] = 20.0 * (float)log10(iArray[400] / DBM0) - ifLvl;
	result[11] -= maxGainI; 
	tester->DLog(325, "Filter I 400kHz", result[11], minLimit[11], maxLimit[11], U_dB);

	// Q
	result[13] = 20.0 * (float)log10(qArray[400] / DBM0) - ifLvl;
	result[13] -= maxGainQ; 
	tester->DLog(328, "Filter Q 400kHz", result[13], minLimit[13], maxLimit[13], U_dB);


//	------------------------------------------------------
//  Gain Set Accuracy I 2dB  (Input = -20dBm)	Test# 319
//	------------------------------------------------------

	// ICC Setup
	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T319, ICC_PTS, AWG_TRIGGER_CPU, 1);	// 0:Loop Forever
//	awg->Start(16, AWG_DUAL_CHAN, T319, ICC_PTS, AWG_TRIGGER_CPU, 0);	// 0:Loop Forever
	awg->Wait( 16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16,AWG_DUAL_CHAN, AWG_MARKER_BOTH );

	// Apply IF IN input source
    rf->Source(RF_PORT2, -20 dBm + PAT_PORT2,  440.067 MHz);

	// Measure with RF Digitizer. (MAG)
	rf->DigConnect		(RFD_CHAN1, 100 mV, RFD_NO_FILTER, RFD_LOCALGS, 4.096 MHz);
	rf->DigMeasureSetup (RFD_MAG, 67, 4096, RFD_INT_TRIG);
	Wait(10 ms);

	rf->DigStart(RFD_CHAN1);
	answer = rf->DigRead(RFD_CHAN1);

	result[5] = 20.0 * (float)log10(answer / DBM0) - (-20 dBm);
	result[5] -= (minGainI + 2 dBm);
	tester->DLog(319, "Gain 2dB I", result[5], minLimit[5], maxLimit[5], U_dB);


//	------------------------------------------------------
//  Gain Set Accuracy I 4dB  (Input = -20dBm)	Test# 320
//	------------------------------------------------------

	// ICC Setup
	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T320, ICC_PTS, AWG_TRIGGER_CPU, 1);	// 0:Loop Forever
//	awg->Start(16, AWG_DUAL_CHAN, T320, ICC_PTS, AWG_TRIGGER_CPU, 0);	// 0:Loop Forever
	awg->Wait( 16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16,AWG_DUAL_CHAN, AWG_MARKER_BOTH );
	Wait(5 ms);

	// Measure with RF Digitizer. (MAG)
	rf->DigStart(RFD_CHAN1);
	answer = rf->DigRead(RFD_CHAN1);

	result[6] = 20.0 * (float)log10(answer / DBM0) - (-20 dBm);
	result[6] -= (minGainI + 4 dBm);
	tester->DLog(320, "Gain 4dB I", result[6], minLimit[6], maxLimit[6], U_dB);

//	------------------------------------------------------
//  Gain Set Accuracy I 8dB  (Input = -20dBm)	Test# 321
//	------------------------------------------------------

	// ICC Setup
	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T321, ICC_PTS, AWG_TRIGGER_CPU, 1);	// 0:Loop Forever
//	awg->Start(16, AWG_DUAL_CHAN, T321, ICC_PTS, AWG_TRIGGER_CPU, 0);	// 0:Loop Forever
	awg->Wait( 16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16,AWG_DUAL_CHAN, AWG_MARKER_BOTH );

	// Measure with RF Digitizer. (MAG)
	rf->DigConnect(RFD_CHAN1, 300 mV, RFD_NO_FILTER, RFD_LOCALGS, 4.096 MHz);
	Wait(5 ms);

	rf->DigStart(RFD_CHAN1);
	answer = rf->DigRead(RFD_CHAN1);

	result[7] = 20.0 * (float)log10(answer / DBM0) - (-20 dBm);
	result[7] -= (minGainI + 8 dBm);
	tester->DLog(321, "Gain 8dB I", result[7], minLimit[7], maxLimit[7], U_dB);

//	------------------------------------------------------
//  Gain Set Accuracy I 16dB  (Input = -20dBm)	Test# 322
//	------------------------------------------------------

	// ICC Setup
	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T322, ICC_PTS, AWG_TRIGGER_CPU, 1);	// 1:Single Run
//	awg->Start(16, AWG_DUAL_CHAN, T322, ICC_PTS, AWG_TRIGGER_CPU, 0);	// 0:Loop Forever
	awg->Wait( 16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16,AWG_DUAL_CHAN, AWG_MARKER_BOTH );

	// Measure with RF Digitizer. (MAG)
	rf->DigConnect(RFD_CHAN1, 500 mV, RFD_NO_FILTER, RFD_LOCALGS, 4.096 MHz);
	Wait(5 ms);

	rf->DigStart(RFD_CHAN1);
	answer = rf->DigRead(RFD_CHAN1);

	result[8] = 20.0 * (float)log10(answer / DBM0) - (-20 dBm);
	result[8] -= (minGainI + 16 dBm);
	tester->DLog(322, "Gain 16dB I", result[8], minLimit[8], maxLimit[8], U_dB);

//	------------------------------------------------------
//  Gain Set Accuracy I 32dB  (Input = -40dBm)	Test# 323
//	------------------------------------------------------

	// Apply IF IN input source
    rf->Source(RF_PORT2, -40 dBm + PAT_PORT2,  440.067 MHz);

	// ICC Setup
	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T323, ICC_PTS, AWG_TRIGGER_CPU, 1);	// 1:Single Run
//	awg->Start(16, AWG_DUAL_CHAN, T323, ICC_PTS, AWG_TRIGGER_CPU, 0);	// 0:Loop Forever
	awg->Wait( 16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16,AWG_DUAL_CHAN, AWG_MARKER_BOTH );

	// Measure with RF Digitizer. (MAG)
	rf->DigConnect(RFD_CHAN1, 200 mV, RFD_NO_FILTER, RFD_LOCALGS, 4.096 MHz);
	Wait(15 ms);

	rf->DigStart(RFD_CHAN1);
	answer = rf->DigRead(RFD_CHAN1);

	result[9] = 20.0 * (float)log10(answer / DBM0) - (-40 dBm);
	result[9] -= (minGainI + 32 dBm);
	tester->DLog(323, "Gain 32dB I", result[9], minLimit[9], maxLimit[9], U_dB);

//    dlog_results(323,"GAIN SET ACCURACY I 32DB",md,-1.17dB,0.43dB,XDB)

//	--------------------------
//  CLEANUP
//  PORT2 NOT USE AFTER TEST
//  --------------------------
	rf->IsolatePort(RF_PORT2);

	dig->Disconnect(6, 1);
	dig->Disconnect(6, 2);
	rf->DigDisconnect(RFD_CHAN1);
	rf->DigDisconnect(RFD_CHAN2);
}