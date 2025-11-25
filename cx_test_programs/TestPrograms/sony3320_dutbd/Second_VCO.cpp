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
#include "Second_VCO.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


// --------------------------------------------------------------------------
// Second VCO  Test # 400
// --------------------------------------------------------------------------
void Second_VCO(void)
{
	const int MAX_SUB_TEST	= 7;
	double	result[MAX_SUB_TEST+1];


//	--------------------------
//  SETUP
//	--------------------------

	if ( !dutPowerOn ) 
	{
		powerUpDut(3 V);
		setupIQoffset(1.5 V);
	}

//	USHORT tmp1[1024], tmp2[1024], tmp3[1024];
//	awg->ReadMarker (16,1,0, 545,  AWG_MARKER_2, tmp1);
//	awg->ReadMarker (16,2,0, 545,  AWG_MARKER_BOTH, tmp2, tmp3);

//	------------------------------------------
//  LO Output Level TX 1 (975MHz)	Test# 402
//	------------------------------------------

	// ICC Setup
	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);

	awg->Start(16, AWG_DUAL_CHAN, T402, ICC_PTS, AWG_TRIGGER_CPU, 1);	// 1:Single Run
//	awg->Start(16, AWG_DUAL_CHAN, T402, ICC_PTS, AWG_TRIGGER_CPU, 0);	// 0:Loop Forever
	awg->Wait(16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16,AWG_DUAL_CHAN, AWG_MARKER_BOTH );

	// Apply IF LO input source
    rf->Source(RF_PORT1, -10 dBm,  975 MHz);
	rf->MeasureSetup(RF_PORT8, -20 dBm, 975 MHz, RF_25KLPF, RF_SCALAR);
	Wait(10 ms);

	result[1] = rf->MeasureAverage(RF_PORT8, 5);
	tester->DLog(402, "LO Level TX1", result[1], minLimit[1], maxLimit[1], U_dB);
	
//	------------------------------------------
//  LO Output Level TX 2 (195MHz)	Test# 403
//	------------------------------------------

	// ICC Setup
	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T403, ICC_PTS, AWG_TRIGGER_CPU, 1);	// 1:Single Run
//	awg->Start(16, AWG_DUAL_CHAN, T403, ICC_PTS, AWG_TRIGGER_CPU, 0);	// 0:Loop Forever
	awg->Wait(16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16,AWG_DUAL_CHAN, AWG_MARKER_BOTH );

	rf->MeasureSetup(RF_PORT8, -10 dBm, 195 MHz, RF_25KLPF, RF_SCALAR);
	Wait(5 ms);

	result[2] = rf->Measure(RF_PORT8);
	tester->DLog(403, "LO Level TX2", result[2], minLimit[2], maxLimit[2], U_dB);


//	------------------------------------------
//  LO Output Level TX 3 (176MHz)	Test# 404
//	------------------------------------------

	// Apply IF LO input source
    rf->Source(RF_PORT1, -10 dBm,  880 MHz);
	rf->MeasureSetup(RF_PORT8, -10 dBm, 176 MHz, RF_25KLPF, RF_SCALAR);
	Wait(2 ms);

	result[3] = rf->Measure(RF_PORT8);

	tester->DLog(404, "LO Level TX3", result[3], minLimit[3], maxLimit[3], U_dB);


//	------------------------------------------
//	LNA BIAS TESTS
//	------------------------------------------

	// Set OVI Current for Voltage Measurement
	ovi->SetCurrent( 19, 4, 0.0 uA, 5 V, -5 V, OVI_RANGE_5UA);	     // 38 pin
	ovi->SetRelays ( 19, 4, OVI_RELAY_CLOSE, OVI_RELAY_OUTPUT);
	ovi->SetCurrent( 19, 3, 0.0 uA, 5 V, -5 V, OVI_RANGE_5UA);	     // 37 pin
	ovi->SetRelays ( 19, 3, OVI_RELAY_CLOSE, OVI_RELAY_OUTPUT);


	// Close OVI Force & Sense Relays	// 39 pin
	ovi->SetVoltageRange(19, 5, OVI_RANGE_16V );
	ovi->SetVoltage     (19, 5, (3 V - 50 mV), 40 mA, -40 mA, OVI_RANGE_AUTO);
	ovi->SetRelays      (19, 5, OVI_RELAY_CLOSE, OVI_RELAY_OUTPUT);

//	------------------------------------------
//  LNA for BIAS GSM   Test# 501
//	------------------------------------------

	// ICC Setup
	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T501, ICC_PTS, AWG_TRIGGER_CPU, 1);	// 1:Single Run
//	awg->Start(16, AWG_DUAL_CHAN, T501, ICC_PTS, AWG_TRIGGER_CPU, 0);	// 0:Loop Forever
	awg->Wait (16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16,AWG_DUAL_CHAN, AWG_MARKER_BOTH );
	Wait(5 ms);

	ovi->MeasureVoltage( 19, 4, result+4);
	tester->DLog(501, "LNA for BIAS GSM VCC-50mV", result[4], minLimit[4], maxLimit[4], U_V);


//	------------------------------------------
//  LNA for BIAS GSM   Test# 502
//	------------------------------------------
	ovi->SetVoltage     (19, 5, (3 V - 300 mV), 40 mA, -40 mA, OVI_RANGE_AUTO);
	Wait(5 ms);

	ovi->MeasureVoltage( 19, 4, result+5);
	tester->DLog(501, "LNA for BIAS GSM VCC-300mV", result[5], minLimit[5], maxLimit[5], U_mV);


//	------------------------------------------
//  LNA for BIAS DCS   Test# 503
//	------------------------------------------

	// ICC Setup
	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T503, ICC_PTS, AWG_TRIGGER_CPU, 1);	// 1:Single Run
//	awg->Start(16, AWG_DUAL_CHAN, T503, ICC_PTS, AWG_TRIGGER_CPU, 0);	// 0:Loop Forever
	awg->Wait (16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16,AWG_DUAL_CHAN, AWG_MARKER_BOTH );

	ovi->SetVoltage     (19, 5, (3 V - 50 mV), 40 mA, -40 mA, OVI_RANGE_AUTO);
	Wait(5 ms);

	ovi->MeasureVoltage( 19, 3, result+6);
	tester->DLog(503, "LNA for BIAS GSM VCC-50mV", result[6], minLimit[6], maxLimit[6], U_V);


//	------------------------------------------
//  LNA for BIAS DCS   Test# 504
//	------------------------------------------
	ovi->SetVoltage     (19, 5, (3 V - 300 mV), 40 mA, -40 mA, OVI_RANGE_AUTO);
	Wait(5 ms);

	ovi->MeasureVoltage( 19, 3, result+7);
	tester->DLog(504, "LNA for BIAS GSM VCC-300mV", result[7], minLimit[7], maxLimit[7], U_mV);


//	--------------------------------------
//  CLEAN UP
//	--------------------------------------
	// Open OVI Force & Sense Relays
	ovi->SetRelays(  19, 3, OVI_RELAY_OPEN, OVI_RELAY_OUTPUT);	// 37 pin
	ovi->SetRelays(  19, 4, OVI_RELAY_OPEN, OVI_RELAY_OUTPUT);	// 38 pin
	ovi->SetRelays(  19, 5, OVI_RELAY_OPEN, OVI_RELAY_OUTPUT);	// 39 pin
}
