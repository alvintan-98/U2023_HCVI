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
#include "Current.h"

#include "C:\\StepTech\\Include\\stidsp2.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

// -------------------------------------------------------------
// Current Test #1-#99
// -------------------------------------------------------------
void	Current(void)
{
const int	MAX_SUB_TEST = 28;

	double	result   [MAX_SUB_TEST+1];


//	--------------------------
//  SETUP
//	--------------------------
	if ( !dutPowerOn ) 
	{
		powerUpDut(3 V);
		setupIQoffset(1.5 V);
	}

	dutPowerOn = false;

//	====================================================
//  VCC = 2.65 V
//	====================================================

//	----------------------------------------------------
//  CURRENT (RX GSM MIN Gain) Test #1
//	----------------------------------------------------
	// ICC Setup
	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T1, ICC_PTS, AWG_TRIGGER_CPU, 1);
	awg->Wait( 16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16,AWG_CHAN1, AWG_MARKER_BOTH );
	awg->DisableMarker(16,AWG_CHAN2, AWG_MARKER_BOTH );
//	Wait(5 ms);
	
	powerUpDut(2.65 V);	dutPowerOn = false;
	Wait(10 ms);

	ovi->MeasureCurrent(4, 5, result+1);
	tester->DLog(1, "CURRENT (RX GSM, MIN Gain) Vcc:2.65V", result[1], minLimit[1], maxLimit[1], U_mA);

//	----------------------------------------------------
//  CURRENT (RX GSM MAX Gain) Test #2
//	----------------------------------------------------
	// ICC Setup
	powerUpDut(3 V);	dutPowerOn = false;

	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T2, ICC_PTS, AWG_TRIGGER_CPU, 1);
	awg->Wait( 16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16,AWG_CHAN1, AWG_MARKER_BOTH );
	awg->DisableMarker(16,AWG_CHAN2, AWG_MARKER_BOTH );
//	Wait(5 ms);

	powerUpDut(2.65 V);	dutPowerOn = false;
	Wait(10 ms);

	ovi->MeasureCurrent(4, 5, result+2);
	tester->DLog(2, "CURRENT (RX GSM, MAX Gain) Vcc:2.65V", result[2], minLimit[2], maxLimit[2], U_mA);


//	----------------------------------------------------
//  CURRENT (RX DCS MAX Gain)  Test #3
//	----------------------------------------------------
	// ICC Setup
	powerUpDut(3 V);	dutPowerOn = false;

	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T3, ICC_PTS, AWG_TRIGGER_CPU, 1);
	awg->Wait( 16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16,AWG_CHAN1, AWG_MARKER_BOTH );
	awg->DisableMarker(16,AWG_CHAN2, AWG_MARKER_BOTH );
//	Wait(5 ms);

	powerUpDut(2.65 V);	dutPowerOn = false;
	Wait(10 ms);

	ovi->MeasureCurrent(4, 5, result+3);
	tester->DLog(3, "CURRENT (RX DCS, MAX Gain) Vcc:2.65V", result[3], minLimit[3], maxLimit[3], U_mA);

//	----------------------------------------------------
//  CURRENT (TX GSM MAX Gain)  Test #4
//	----------------------------------------------------
	// ICC Setup
	powerUpDut(3 V);	dutPowerOn = false;

	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T4, ICC_PTS, AWG_TRIGGER_CPU, 1);
	awg->Wait( 16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16,AWG_CHAN1, AWG_MARKER_BOTH );
	awg->DisableMarker(16,AWG_CHAN2, AWG_MARKER_BOTH );
//	Wait(5 ms);
	
	powerUpDut(2.65 V);	dutPowerOn = false;
	Wait(10 ms);

	ovi->MeasureCurrent(4, 5, result+4);
	tester->DLog(4, "CURRENT (TX GSM, MAX Gain) Vcc:2.65V", result[4], minLimit[4], maxLimit[4], U_mA);

//	----------------------------------------------------
//  CURRENT (TX DCS MAX Gain)  Test #5
//	----------------------------------------------------
	// ICC Setup
	powerUpDut(3 V);	dutPowerOn = false;

	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T5, ICC_PTS, AWG_TRIGGER_CPU, 1);
	awg->Wait( 16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16,AWG_CHAN1, AWG_MARKER_BOTH );
	awg->DisableMarker(16,AWG_CHAN2, AWG_MARKER_BOTH );
//	Wait(5 ms);
	
	powerUpDut(2.65 V);	dutPowerOn = false;
	Wait(10 ms);

	ovi->MeasureCurrent(4, 5, result+5);
	tester->DLog(5, "CURRENT (TX DCS, MAX Gain) Vcc:2.65V", result[5], minLimit[5], maxLimit[5], U_mA);

//	----------------------------------------------------
//  CURRENT (PD all 0)        Test #6
//	----------------------------------------------------
	
	// ICC Setup
	powerUpDut(3 V);	dutPowerOn = false;

	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T6, ICC_PTS, AWG_TRIGGER_CPU, 1);
	awg->Wait( 16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16,AWG_CHAN1, AWG_MARKER_BOTH );
	awg->DisableMarker(16,AWG_CHAN2, AWG_MARKER_BOTH );
//	Wait(5 ms);
	
	powerUpDut(2.65 V);	dutPowerOn = false;
//	Wait(5 ms);

	// Set Current Range
	ovi->SetCurrentRange(4, 5, OVI_RANGE_50UA);
	Wait(10 ms);

	ovi->MeasureCurrent(4, 5, result+6);
	tester->DLog(6, "CURRENT (PD all 0) Vcc:2.65V", result[6], minLimit[6], maxLimit[6], U_uA);

//	----------------------------------------------------
//  CURRENT (PD all 1)        Test #7
//	----------------------------------------------------
	// ICC Setup
	powerUpDut(3 V);	dutPowerOn = false;

	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T7, ICC_PTS, AWG_TRIGGER_CPU, 1);
	awg->Wait( 16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16,AWG_CHAN1, AWG_MARKER_BOTH );
	awg->DisableMarker(16,AWG_CHAN2, AWG_MARKER_BOTH );
//	Wait(5 ms);

	powerUpDut(2.65 V);	dutPowerOn = false;
//	Wait(5 ms);

	// Set Current Range
	ovi->SetCurrentRange(4, 5, OVI_RANGE_50UA);
	Wait(10 ms);

	ovi->MeasureCurrent(4, 5, result+7);
	tester->DLog(7, "CURRENT (PD all 1) Vcc:2.65V", result[7], minLimit[7], maxLimit[7], U_uA);


//	====================================================
//  VCC = 3.0 V
//	====================================================

	powerUpDut(3 V);	dutPowerOn = false;
//	Wait(5 ms);

//	----------------------------------------------------
//  CURRENT (RX GSM MIN Gain) Test #21
//	----------------------------------------------------
	// ICC Setup
	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T21, ICC_PTS, AWG_TRIGGER_CPU, 1);
	awg->Wait( 16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16,AWG_CHAN1, AWG_MARKER_BOTH );
	awg->DisableMarker(16,AWG_CHAN2, AWG_MARKER_BOTH );
	Wait(5 ms);
	
	ovi->MeasureCurrent(4, 5, result+8);
	tester->DLog(21, "CURRENT (RX GSM, MIN Gain) Vcc:3V", result[8], minLimit[8], maxLimit[8], U_mA);

//	----------------------------------------------------
//  CURRENT (RX GSM MAX Gain) Test #22
//	----------------------------------------------------
	// ICC Setup
	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T22, ICC_PTS, AWG_TRIGGER_CPU, 1);
	awg->Wait( 16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16,AWG_CHAN1, AWG_MARKER_BOTH );
	awg->DisableMarker(16,AWG_CHAN2, AWG_MARKER_BOTH );
	Wait(5 ms);
	
	ovi->MeasureCurrent(4, 5, result+9);
	tester->DLog(22, "CURRENT (RX GSM, MAX Gain) Vcc:3V", result[9], minLimit[9], maxLimit[9], U_mA);

//	----------------------------------------------------
//  CURRENT (RX DCS MAX Gain)  Test #23
//	----------------------------------------------------
	// ICC Setup
	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T23, ICC_PTS, AWG_TRIGGER_CPU, 1);
	awg->Wait( 16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16,AWG_CHAN1, AWG_MARKER_BOTH );
	awg->DisableMarker(16,AWG_CHAN2, AWG_MARKER_BOTH );
	Wait(5 ms);
	
	ovi->MeasureCurrent(4, 5, result+10);
	tester->DLog(23, "CURRENT (RX DCS, MAX Gain) Vcc:3V", result[10], minLimit[10], maxLimit[10], U_mA);

//	----------------------------------------------------
//  CURRENT (TX GSM MAX Gain)  Test #24
//	----------------------------------------------------
	// ICC Setup
	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T24, ICC_PTS, AWG_TRIGGER_CPU, 1);
	awg->Wait( 16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16,AWG_CHAN1, AWG_MARKER_BOTH );
	awg->DisableMarker(16,AWG_CHAN2, AWG_MARKER_BOTH );
	Wait(5 ms);
	
	ovi->MeasureCurrent(4, 5, result+11);
	tester->DLog(24, "CURRENT (TX GSM, MAX Gain) Vcc:3V", result[11], minLimit[11], maxLimit[11], U_mA);

//	----------------------------------------------------
//  CURRENT (TX DCS)          Test #25
//	----------------------------------------------------
	// ICC Setup
	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T25, ICC_PTS, AWG_TRIGGER_CPU, 1);
	awg->Wait( 16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16,AWG_CHAN1, AWG_MARKER_BOTH );
	awg->DisableMarker(16,AWG_CHAN2, AWG_MARKER_BOTH );
	Wait(5 ms);
	
	ovi->MeasureCurrent(4, 5, result+12);
	tester->DLog(25, "CURRENT (TX DCS, MAX Gain) Vcc:3V", result[12], minLimit[12], maxLimit[12], U_mA);

//	----------------------------------------------------
//  CURRENT (PD all 0)        Test #26
//	----------------------------------------------------

	// ICC Setup
	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T26, ICC_PTS, AWG_TRIGGER_CPU, 1);
	awg->Wait( 16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16,AWG_CHAN1, AWG_MARKER_BOTH );
	awg->DisableMarker(16,AWG_CHAN2, AWG_MARKER_BOTH );
//	Wait(5 ms);

	// Set Current Range
	ovi->SetCurrentRange(4, 5, OVI_RANGE_50UA);
	Wait(10 ms);

	ovi->MeasureCurrent(4, 5, result+13);
	tester->DLog(26, "CURRENT (PD all 0) Vcc:3V", result[13], minLimit[13], maxLimit[13], U_uA);

//	----------------------------------------------------
//  CURRENT (PD all 1)        Test #27
//	----------------------------------------------------
	// ICC Setup
	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T27, ICC_PTS, AWG_TRIGGER_CPU, 1);
	awg->Wait( 16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16,AWG_CHAN1, AWG_MARKER_BOTH );
	awg->DisableMarker(16,AWG_CHAN2, AWG_MARKER_BOTH );
//	Wait(5 ms);
	
	// Set Current Range
	ovi->SetCurrentRange(4, 5, OVI_RANGE_50UA);
	Wait(10 ms);

	ovi->MeasureCurrent(4, 5, result+14);
	tester->DLog(27, "CURRENT (PD all 1) Vcc:3V", result[14], minLimit[14], maxLimit[14], U_uA);


//	====================================================
//  VCC = 4.5 V
//	====================================================

//	----------------------------------------------------
//  CURRENT (RX GSM MIN Gain) Test #61
//	----------------------------------------------------
	// ICC Setup
	powerUpDut(3 V);	dutPowerOn = false;

	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T61, ICC_PTS, AWG_TRIGGER_CPU, 1);
	awg->Wait( 16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16,AWG_CHAN1, AWG_MARKER_BOTH );
	awg->DisableMarker(16,AWG_CHAN2, AWG_MARKER_BOTH );
//	Wait(5 ms);
	
	powerUpDut(4.5 V);	dutPowerOn = false;
	Wait(10 ms);

	ovi->MeasureCurrent(4, 5, result+15);
	tester->DLog(61, "CURRENT (RX GSM, MIN Gain) Vcc:4.5V", result[15], minLimit[15], maxLimit[15], U_mA);

//	----------------------------------------------------
//  CURRENT (RX GSM MAX Gain) Test #62
//	----------------------------------------------------
	// ICC Setup
	powerUpDut(3 V);	dutPowerOn = false;

	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T62, ICC_PTS, AWG_TRIGGER_CPU, 1);
	awg->Wait( 16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16,AWG_CHAN1, AWG_MARKER_BOTH );
	awg->DisableMarker(16,AWG_CHAN2, AWG_MARKER_BOTH );
//	Wait(5 ms);
	
	powerUpDut(4.5 V);	dutPowerOn = false;
	Wait(10 ms);

	ovi->MeasureCurrent(4, 5, result+16);
	tester->DLog(62, "CURRENT (RX GSM, MAX Gain) Vcc:4.5V", result[16], minLimit[16], maxLimit[16], U_mA);

//	----------------------------------------------------
//  CURRENT (RX DCS MAX Gain)  Test #63
//	----------------------------------------------------
	// ICC Setup
	powerUpDut(3 V);	dutPowerOn = false;

	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T63, ICC_PTS, AWG_TRIGGER_CPU, 1);
	awg->Wait( 16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16,AWG_CHAN1, AWG_MARKER_BOTH );
	awg->DisableMarker(16,AWG_CHAN2, AWG_MARKER_BOTH );
//	Wait(5 ms);
	
	powerUpDut(4.5 V);	dutPowerOn = false;
	Wait(10 ms);

	ovi->MeasureCurrent(4, 5, result+17);
	tester->DLog(63, "CURRENT (RX DCS, MAX Gain) Vcc:4.5V", result[17], minLimit[17], maxLimit[17], U_mA);

//	----------------------------------------------------
//  CURRENT (TX GSM MAX Gain)  Test #64
//	----------------------------------------------------
	// ICC Setup
	powerUpDut(3 V);	dutPowerOn = false;

	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T64, ICC_PTS, AWG_TRIGGER_CPU, 1);
	awg->Wait( 16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16,AWG_CHAN1, AWG_MARKER_BOTH );
	awg->DisableMarker(16,AWG_CHAN2, AWG_MARKER_BOTH );
//	Wait(5 ms);
	
	powerUpDut(4.5 V);	dutPowerOn = false;
	Wait(10 ms);

	ovi->MeasureCurrent(4, 5, result+18);
	tester->DLog(64, "CURRENT (TX GSM, MAX Gain) Vcc:4.5V", result[18], minLimit[18], maxLimit[18], U_mA);

//	----------------------------------------------------
//  CURRENT (TX DCS MAX Gain)  Test #65
//	----------------------------------------------------
	// ICC Setup
	powerUpDut(3 V);	dutPowerOn = false;

	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T65, ICC_PTS, AWG_TRIGGER_CPU, 1);
	awg->Wait( 16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16,AWG_CHAN1, AWG_MARKER_BOTH );
	awg->DisableMarker(16,AWG_CHAN2, AWG_MARKER_BOTH );
//	Wait(5 ms);
	
	powerUpDut(4.5 V);	dutPowerOn = false;
	Wait(10 ms);

	ovi->MeasureCurrent(4, 5, result+19);
	tester->DLog(65, "CURRENT (TX DCS, MAX Gain) Vcc:4.5V", result[19], minLimit[19], maxLimit[19], U_mA);


	//-------------------------------------------------------------------
	// Calculation Values
	//-------------------------------------------------------------------
	// Test #81 -- Test 1 / 21
	result[20] = result[1] / (result[ 8] + 1 ps);
	// Test #82 -- Test 2 / 22
	result[21] = result[2] / (result[ 9] + 1 ps);
	// Test #83 -- test 3 / 23
	result[22] = result[3] / (result[10] + 1 ps);
	// Test #84 -- Test 4 / 24
	result[23] = result[4] / (result[11] + 1 ps);
	// Test #85 -- Test 5 / 25
	result[24] = result[5] / (result[12] + 1 ps);

	// Test #91 -- Test 61 / 21
	result[25] = result[15] / (result[ 8] + 1 ps);
	// Test #92 -- Test 62 / 22 
	result[26] = result[16] / (result[ 9] + 1 ps);
	// Test #93 -- test 63 / 23
	result[27] = result[17] / (result[10] + 1 ps);
	// Test #94 -- Test 64 / 24
	result[28] = result[18] / (result[11] + 1 ps);
	// Test #95 -- Test 65 / 25
	result[29] = result[19] / (result[12] + 1 ps);

	tester->DLog(81, "CURRENT (RX GSM, MIN Gain) 1/21", result[20], minLimit[20], maxLimit[20], U_NULL);
	tester->DLog(82, "CURRENT (RX GSM, MAX Gain) 2/22", result[21], minLimit[21], maxLimit[21], U_NULL);
	tester->DLog(83, "CURRENT (RX DCS, MAX Gain) 3/23", result[22], minLimit[22], maxLimit[22], U_NULL);
	tester->DLog(84, "CURRENT (TX GSM, MAX Gain) 4/24", result[23], minLimit[23], maxLimit[23], U_NULL);
	tester->DLog(85, "CURRENT (TX DCS, MAX Gain) 5/25", result[24], minLimit[24], maxLimit[24], U_NULL);
	tester->DLog(91, "CURRENT (RX GSM, MIN Gain) 61/21", result[25], minLimit[25], maxLimit[25], U_NULL);
	tester->DLog(92, "CURRENT (RX GSM, MAX Gain) 62/22", result[26], minLimit[26], maxLimit[26], U_NULL);
	tester->DLog(93, "CURRENT (RX DCS, MAX Gain) 63/23", result[27], minLimit[27], maxLimit[27], U_NULL);
	tester->DLog(94, "CURRENT (TX GSM, MAX Gain) 64/24", result[28], minLimit[28], maxLimit[28], U_NULL);
	tester->DLog(95, "CURRENT (TX DCS, MAX Gain) 65/25", result[29], minLimit[29], maxLimit[29], U_NULL);


	// -------------------------------------------------------------------
	// Set dutPowerOn flag to false for next test brick.
	dutPowerOn = false;
}
