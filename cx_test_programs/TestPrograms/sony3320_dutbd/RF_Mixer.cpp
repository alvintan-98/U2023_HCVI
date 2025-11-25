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
#include "RF_Mixer.h"

#include "C:\\StepTech\\Include\\stidsp2.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


// -------------------------------------------------------------
// RF_Mixer Test #100
// -------------------------------------------------------------
void	RF_Mixer(void)
{
const int	MAX_SUB_TEST    = 4;
const int	noiseAvgs	    = 10;
const int	IF_OFFSET		= 12 dB;

	float	result[MAX_SUB_TEST+1];
	int		i, j;
	int		startBin;
	int		stopBin;
	float	carrier_dBm;
	float	mixerGainGSM;
	float	mixerGainDCS;
	float	noiseArray[1024];
	float	calFactor;
	float	avgNoise;
	float	rawNoise;
	float	sumNoise;
	float	dutNoise;
	float	noiseFigure;
	float	systemNoise;

//	--------------------------
//  SETUP
//	--------------------------

	if ( !dutPowerOn ) 
	{
		powerUpDut(3 V);
		setupIQoffset(1.5 V);
	}


//	USHORT tmp1[1024], tmp2[1024], tmp3[1024];
//	awg->ReadMarker (16,1,0, 545,  AWG_MARKER_2,    tmp1);
//	awg->ReadMarker (16,2,0, 545,  AWG_MARKER_BOTH, tmp2, tmp3);

	// ICC Setup
	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T101, ICC_PTS, AWG_TRIGGER_CPU, 1);	// 1:Single Run
//	awg->Start(16, AWG_DUAL_CHAN, T101, ICC_PTS, AWG_TRIGGER_CPU, 0);	// 0:Loop Forever
	awg->Wait(16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16, AWG_CHAN1, AWG_MARKER_BOTH );
	awg->DisableMarker(16, AWG_CHAN2, AWG_MARKER_BOTH );
	Wait(5 ms);

//	-----------------------------------------
//  RF Mixer Voltage Gain GSM      Test# 101
//	-----------------------------------------
	ovi->SetCBits(3, 2, OVI_RELAY_CLOSE);	// GSM

	// Apply RF IN GSM input source
	rf->Source(RF_PORT3, -35 dBm + PAT_PORT3,  942.5 MHz);

	// Apply RF LO input source
	rf->SourceAuxiliary(RF_PORT7,  -5 dBm, 1382.5 MHz);

	rf->MeasureSetup(RF_PORT5, -30 dBm, 440 MHz, RF_25KLPF, RF_SCALAR);
	Wait(15 ms);

	carrier_dBm = rf->MeasureAverage(RF_PORT5, 5);
	result[1]   = mixerGainGSM = carrier_dBm - (-35 dBm) + IF_OFFSET;	// Input signal is -35dBm
	tester->DLog(101, "V Gain GSM", result[1], minLimit[1], maxLimit[1], U_dB);


//	---------------------------------------
//  RF Mixer NOISE FIGURE GSM	Test# 108
//	---------------------------------------

//	systemNoise = 2.88e-8;			// Measured into 50ohm term, vector port, 512KHz of noise
	systemNoise = 0;

	// Shutdown RF IN GSM input source
	rf->Source		(RF_PORT3, -100 dBm,  50 MHz);
	rf->IsolatePort (RF_PORT3);

	rf->MeasureSetup(RF_PORT5, -60.0, 440.0 MHz, RF_125KLPF, RF_FREQ);	// Filter:512K?
	calFactor = rf->GetCalFactor(RF_PORT5);

	avgNoise = 0.0;
	sumNoise = 0.0;
	startBin = 1;
	stopBin	 = 125;

	Wait(50 ms);					

	for (i=0; i < noiseAvgs; i++)
	{
		rawNoise = 0.0;
		Wait(2 ms);

		rf->Measure(RF_PORT5, noiseArray);
//		rawNoise = noiseArray[76] * noiseArray[76] / 50;	// Watts,  76 ??
		noiseArray[0] = 0.0;		// DC bin

		for (j=startBin; j < stopBin; j++)
		{
			rawNoise += noiseArray[j] * noiseArray[j] / 50;
			noiseArray[j] = 10.0*log10(20.0*noiseArray[j]*noiseArray[j]);	//log plot
		}
		noiseArray[0] = noiseArray[1];	// set dc bin to first bin
	    sumNoise = sumNoise + rawNoise;
	}

	avgNoise = sumNoise/noiseAvgs - systemNoise;
	dutNoise = 10.0*log10(avgNoise/(1 mW)) + calFactor;

	result[2] = noiseFigure = 174 + dutNoise - mixerGainGSM - 10*log10((stopBin - startBin) * 1 KHz) - IF_OFFSET;
	tester->DLog(108, "Noise Fig. GSM", result[2], minLimit[2], maxLimit[2], U_dB);

	ovi->SetCBits(3, 2, OVI_RELAY_OPEN);	// GSM

//	--------------------------------------
//  RF Mixer Voltage Gain DCS	Test# 109
//	--------------------------------------
	ovi->SetCBits(3, 1, OVI_RELAY_CLOSE);	// PCN

	// ICC Setup
	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T109, ICC_PTS, AWG_TRIGGER_CPU, 1);	// 1:Single Run
//	awg->Start(16, AWG_DUAL_CHAN, T109, ICC_PTS, AWG_TRIGGER_CPU, 0);	// 0:Loop Forever
	awg->Wait(16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16,AWG_DUAL_CHAN, AWG_MARKER_BOTH );
	Wait(5 ms);

	// Apply RF IN DCS input source
	rf->Source(RF_PORT4, -35 dBm + PAT_PORT4, 1842.5 MHz);
//	rf->Source(RF_PORT4, -20 dBm + PAT_PORT4, 1842.5 MHz);

	// Apply RF LO input source
	// slm was here squelch aux source
	rf->SourceAuxiliary(RF_PORT7,  -5 dBm, 1402.5 MHz);

//	rf->MeasureSetup(RF_PORT5, -20 dBm, 440 MHz, RF_25KLPF, RF_SCALAR);
	rf->MeasureSetup(RF_PORT5, -40 dBm, 440 MHz, RF_25KLPF, RF_SCALAR);
	Wait(15 ms);

	carrier_dBm = rf->MeasureAverage(RF_PORT5, 5);
	result[3]   = mixerGainDCS = carrier_dBm - (-35 dBm) + IF_OFFSET;	// Input signal is -35dBm
	tester->DLog(109, "V Gain DCS", result[3], minLimit[3], maxLimit[3], U_dB);


//	--------------------------------------
//  RF Mixer NOISE FIGURE DCS	Test# 116
//	--------------------------------------
	rf->Source (RF_PORT4, -100 dBm,  500 MHz);
	rf->IsolatePort(RF_PORT4);

	rf->MeasureSetup(RF_PORT5, -60.0 dBm, 440.0   MHz, RF_125KLPF, RF_FREQ);	// Filter:512K?
	avgNoise = 0.0;
	sumNoise = 0.0;
	startBin = 1;
	stopBin	 = 125;
	Wait(50 ms);

	for (i=0; i < noiseAvgs; i++)
	{
		rawNoise = 0.0;
		Wait(2 ms);

		rf->Measure(RF_PORT5, noiseArray);
		noiseArray[0] = 0.0;		// DC bin

		for (j=startBin; j < stopBin; j++)
		{
			rawNoise += noiseArray[j] * noiseArray[j] / 50;
			noiseArray[j] = 10.0*log10(20.0 * noiseArray[j] * noiseArray[j]);	//log plot
		}
		noiseArray[0] = noiseArray[1];	// set dc bin to first bin
	    sumNoise = sumNoise + rawNoise;
	}

	avgNoise = sumNoise/noiseAvgs - systemNoise;
	dutNoise = 10.0*log10(avgNoise/(1 mW)) + calFactor;

	result[4] = noiseFigure = 174 + dutNoise - mixerGainDCS - 10*log10((stopBin - startBin) * 1 KHz) - IF_OFFSET;
	tester->DLog(116, "Noise Fig. DCS", result[4], minLimit[4], maxLimit[4], U_dB);


//	--------------------------
//  CLEANUP
//	--------------------------
//  Turn off RF IN DCS input source
    rf->Source(RF_PORT4, -100 dBm, 1842.5 MHz);
	rf->SourceAuxiliary(RF_PORT7,  -100 dBm, 500 MHz);
	rf->SetAuxiliarySourceOff(RF_PORT7);

//	Open Relays for Pin43-44 and Pin40-41
	ovi->SetCBits(3, 1, OVI_RELAY_OPEN);
	ovi->SetCBits(3, 2, OVI_RELAY_OPEN);
}
