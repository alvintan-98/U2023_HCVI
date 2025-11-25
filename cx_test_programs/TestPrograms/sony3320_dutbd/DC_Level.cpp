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
#include "DC_Level.h"


#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

// --------------------------------------------------------------------------
// DC_Level  Test # 1000
// --------------------------------------------------------------------------
void DC_Level(void)
{
//	const int MAX_SUB_TEST	= 128;
	const int RXmode		=  20;
	const int TXmode		=  11;

	double	resultRX300[RXmode+1];
	double	resultRX265[RXmode+1];
	double	resultRX365[RXmode+1];
	double	resultRXCalc[16+1];

	double	resultTX300[TXmode+1];
	double	resultTX265[TXmode+1];
	double	resultTX365[TXmode+1];
	double	resultTXCalc[11+1];

	double	resultSleep300 [2+1];
	double	resultSleep265 [2+1];
	double	resultSleep365 [2+1];
	double	resultSleepCalc[2+1];


//	--------------------------
//  SETUP
//	--------------------------

	if ( !dutPowerOn ) 
	{
		powerUpDut(3 V);
		setupIQoffset(1.5 V);
	}

	dutPowerOn = false;

	// --------------------------------------
	// Set OVI Current for Voltage Measurement
	// --------------------------------------
	ovi->SetCurrent( 3, 8, 0.0 uA, 5 V, -5 V, OVI_RANGE_5UA);	//  7 pin
	ovi->SetCurrent( 3, 7, 0.0 uA, 5 V, -5 V, OVI_RANGE_5UA);	//  8 pin
	ovi->SetCurrent( 3, 6, 0.0 uA, 5 V, -5 V, OVI_RANGE_5UA);	// 11 pin
	ovi->SetCurrent( 3, 5, 0.0 uA, 5 V, -5 V, OVI_RANGE_5UA);	// 12 pin
	ovi->SetCurrent( 3, 4, 0.0 uA, 5 V, -5 V, OVI_RANGE_5UA);	// 19 pin
	ovi->SetCurrent( 3, 3, 0.0 uA, 5 V, -5 V, OVI_RANGE_5UA);	// 20 pin
	ovi->SetCurrent( 3, 2, 0.0 uA, 5 V, -5 V, OVI_RANGE_5UA);	// 21 pin
	ovi->SetCurrent( 3, 1, 0.0 uA, 5 V, -5 V, OVI_RANGE_5UA);	// 22 pin
	ovi->SetCurrent(20, 1, 0.0 uA, 5 V, -5 V, OVI_RANGE_5UA);	// 25 pin
	ovi->SetCurrent(20, 2, 0.0 uA, 5 V, -5 V, OVI_RANGE_5UA);	// 26 pin
	ovi->SetCurrent(20, 3, 0.0 uA, 5 V, -5 V, OVI_RANGE_5UA);	// 27 pin
	ovi->SetCurrent(20, 4, 0.0 uA, 5 V, -5 V, OVI_RANGE_5UA);	// 28 pin
	ovi->SetCurrent(19, 1, 0.0 uA, 5 V, -5 V, OVI_RANGE_5UA);	// 35 pin
	ovi->SetCurrent(19, 2, 0.0 uA, 5 V, -5 V, OVI_RANGE_5UA);	// 36 pin
	ovi->SetCurrent(19, 6, 0.0 uA, 5 V, -5 V, OVI_RANGE_5UA);	// 40 pin
	ovi->SetCurrent(19, 7, 0.0 uA, 5 V, -5 V, OVI_RANGE_5UA);	// 41 pin
	ovi->SetCurrent(19, 8, 0.0 uA, 5 V, -5 V, OVI_RANGE_5UA);	// 43 pin
	ovi->SetCurrent( 4, 6, 0.0 uA, 5 V, -5 V, OVI_RANGE_5UA);	// 44 pin
	ovi->SetCurrent( 4, 4, 0.0 uA, 5 V, -5 V, OVI_RANGE_5UA);	// 46 pin
	ovi->SetCurrent( 4, 3,-1.0 uA, 5 V, -5 V, OVI_RANGE_5UA);	// 47 pin
	ovi->SetCurrent( 4, 2,-1.0 uA, 5 V, -5 V, OVI_RANGE_5UA);	// 48 pin


	// --------------------------------------
	// Close OVI Force & Sence Relays
	ovi->SetRelays( 3, 8, OVI_RELAY_CLOSE, OVI_RELAY_OUTPUT);	//  7 pin
	ovi->SetRelays( 3, 7, OVI_RELAY_CLOSE, OVI_RELAY_OUTPUT);	//  8 pin
	ovi->SetRelays( 3, 6, OVI_RELAY_CLOSE, OVI_RELAY_OUTPUT);	// 11 pin
	ovi->SetRelays( 3, 5, OVI_RELAY_CLOSE, OVI_RELAY_OUTPUT);	// 12 pin
	ovi->SetRelays( 3, 4, OVI_RELAY_CLOSE, OVI_RELAY_OUTPUT);	// 19 pin
	ovi->SetRelays( 3, 3, OVI_RELAY_CLOSE, OVI_RELAY_OUTPUT);	// 20 pin
	ovi->SetRelays( 3, 2, OVI_RELAY_CLOSE, OVI_RELAY_OUTPUT);	// 21 pin
	ovi->SetRelays( 3, 1, OVI_RELAY_CLOSE, OVI_RELAY_OUTPUT);	// 22 pin
	ovi->SetRelays(20, 1, OVI_RELAY_CLOSE, OVI_RELAY_OUTPUT);	// 25 pin
	ovi->SetRelays(20, 2, OVI_RELAY_CLOSE, OVI_RELAY_OUTPUT);	// 26 pin
	ovi->SetRelays(20, 3, OVI_RELAY_CLOSE, OVI_RELAY_OUTPUT);	// 27 pin
	ovi->SetRelays(20, 4, OVI_RELAY_CLOSE, OVI_RELAY_OUTPUT);	// 28 pin
	ovi->SetRelays(19, 1, OVI_RELAY_CLOSE, OVI_RELAY_OUTPUT);	// 35 pin
	ovi->SetRelays(19, 2, OVI_RELAY_CLOSE, OVI_RELAY_OUTPUT);	// 36 pin
	ovi->SetRelays(19, 6, OVI_RELAY_CLOSE, OVI_RELAY_OUTPUT);	// 40 pin
	ovi->SetRelays(19, 7, OVI_RELAY_CLOSE, OVI_RELAY_OUTPUT);	// 41 pin
	ovi->SetRelays(19, 8, OVI_RELAY_CLOSE, OVI_RELAY_OUTPUT);	// 43 pin
	ovi->SetRelays( 4, 6, OVI_RELAY_CLOSE, OVI_RELAY_OUTPUT);	// 44 pin
	ovi->SetRelays( 4, 4, OVI_RELAY_CLOSE, OVI_RELAY_OUTPUT);	// 46 pin
	ovi->SetRelays( 4, 3, OVI_RELAY_CLOSE, OVI_RELAY_OUTPUT);	// 47 pin
	ovi->SetRelays( 4, 2, OVI_RELAY_CLOSE, OVI_RELAY_OUTPUT);	// 48 pin
	// --------------------------------------

	// --------------------------------------
	// Setting Relays for DC Level measurement
	ovi->SetCBits(3, 1, OVI_RELAY_OPEN);	// K1C
	ovi->SetCBits(3, 2, OVI_RELAY_OPEN);	// K2C

	ovi->SetCBits(3, 3, OVI_RELAY_CLOSE);	// K3C
	ovi->SetCBits(3, 4, OVI_RELAY_CLOSE);	// K4C
	ovi->SetCBits(3, 5, OVI_RELAY_CLOSE);	// K5C
	// --------------------------------------


//	==========================================
//	RX
//	==========================================
//	------------------------------------------
//  DC Level Test (RX) Vcc=3V
//	------------------------------------------

	// ICC Setup
	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T1000RX, ICC_PTS, AWG_TRIGGER_CPU, 1);
	awg->Wait( 16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16,AWG_DUAL_CHAN, AWG_MARKER_BOTH );
	Wait(15 ms);

	ovi->MeasureVoltage( 3, 8, resultRX300+1);	//  7 pin
	tester->DLog(1007, "PIN  7 DC Level (RX) Vcc:3V",    resultRX300[ 1], minRX300[ 1], maxRX300[ 1], U_V);

	ovi->MeasureVoltage( 3, 7, resultRX300+2);	//  8 pin
	tester->DLog(1008, "PIN  8 DC Level (RX) Vcc:3V",    resultRX300[ 2], minRX300[ 2], maxRX300[ 2], U_V);

	ovi->MeasureVoltage( 3, 6, resultRX300+3);	// 11 pin
	tester->DLog(1011, "PIN 11 DC Level (RX) Vcc:3V",    resultRX300[ 3], minRX300[ 3], maxRX300[ 3], U_V);

	ovi->MeasureVoltage( 3, 5, resultRX300+4);	// 12 pin
	tester->DLog(1012, "PIN 12 DC Level (RX) Vcc:3V",    resultRX300[ 4], minRX300[ 4], maxRX300[ 4], U_V);

	ovi->MeasureVoltage( 3, 4, resultRX300+5);	// 19 pin
	tester->DLog(1019, "PIN 19 DC Level (RX) Vcc:3V",    resultRX300[ 5], minRX300[ 5], maxRX300[ 5], U_V);

	ovi->MeasureVoltage( 3, 3, resultRX300+6);	// 20 pin
	tester->DLog(1020, "PIN 20 DC Level (RX) Vcc:3V",    resultRX300[ 6], minRX300[ 6], maxRX300[ 6], U_V);

	ovi->MeasureVoltage( 3, 2, resultRX300+7);	// 21 pin
	tester->DLog(1021, "PIN 21 DC Level (RX) Vcc:3V",    resultRX300[ 7], minRX300[ 7], maxRX300[ 7], U_V);

	ovi->MeasureVoltage( 3, 1, resultRX300+8);	// 22 pin
	tester->DLog(1022, "PIN 22 DC Level (RX) Vcc:3V",    resultRX300[ 8], minRX300[ 8], maxRX300[ 8], U_V);

	ovi->MeasureVoltage(20, 1, resultRX300+9);	// 25 pin
	tester->DLog(1025, "PIN 25 DC Level (RX) Vcc:3V",    resultRX300[ 9], minRX300[ 9], maxRX300[ 9], U_V);

	ovi->MeasureVoltage(20, 2, resultRX300+10);	// 26 pin
	tester->DLog(1026, "PIN 26 DC Level (RX) Vcc:3V",    resultRX300[10], minRX300[10], maxRX300[10], U_V);

	ovi->MeasureVoltage(20, 3, resultRX300+11);	// 27 pin
	tester->DLog(1027, "PIN 27 DC Level (RX) Vcc:3V",    resultRX300[11], minRX300[11], maxRX300[11], U_V);

	ovi->MeasureVoltage(20, 4, resultRX300+12);	// 28 pin
	tester->DLog(1028, "PIN 28 DC Level (RX) Vcc:3V",    resultRX300[12], minRX300[12], maxRX300[12], U_V);

	ovi->MeasureVoltage(19, 1, resultRX300+13);	// 35 pin
	tester->DLog(1035, "PIN 35 DC Level (RX) Vcc:3V",    resultRX300[13], minRX300[13], maxRX300[13], U_V);

	ovi->MeasureVoltage(19, 2, resultRX300+14);	// 36 pin
	tester->DLog(1036, "PIN 36 DC Level (RX) Vcc:3V",    resultRX300[14], minRX300[14], maxRX300[14], U_V);

	ovi->MeasureVoltage(19, 6, resultRX300+15);	// 40 pin
	tester->DLog(1040, "PIN 40 DC Level (RX) Vcc:3V",    resultRX300[15], minRX300[15], maxRX300[15], U_mV);

	ovi->MeasureVoltage(19, 7, resultRX300+16);	// 41 pin
	tester->DLog(1041, "PIN 41 DC Level (RX) Vcc:3V",    resultRX300[16], minRX300[16], maxRX300[16], U_mV);

	ovi->MeasureVoltage(19, 8, resultRX300+17);	// 43 pin
	tester->DLog(1043, "PIN 43 DC Level (RX) Vcc:3V",    resultRX300[17], minRX300[17], maxRX300[17], U_V);

	ovi->MeasureVoltage( 4, 6, resultRX300+18);	// 44 pin
	tester->DLog(1044, "PIN 44 DC Level (RX) Vcc:3V",    resultRX300[18], minRX300[18], maxRX300[18], U_V);

	ovi->MeasureVoltage( 4, 3, resultRX300+19);	// 47 pin
	tester->DLog(1047, "PIN 47 DC Level (RX) Vcc:3V",    resultRX300[19], minRX300[19], maxRX300[19], U_V);

	ovi->MeasureVoltage( 4, 2, resultRX300+20);	// 48 pin
	tester->DLog(1048, "PIN 48 DC Level (RX) Vcc:3V",    resultRX300[20], minRX300[20], maxRX300[20], U_V);


//	------------------------------------------
//  DC Level Test (RX) Vcc=2.65
//	------------------------------------------
	powerUpDut(2.65 V);
	dutPowerOn = false;
	Wait(15 ms);

	ovi->MeasureVoltage( 3, 8, resultRX265+1);	//  7 pin
//	ovi->MeasureVoltage( 3, 8, resultRX265+1, 20, SAMPLE_PERIOD_MINIMUM);	//  7 pin
	tester->DLog(1107, "PIN  7 DC Level (RX) Vcc:2.65V", resultRX265[ 1], minRX265[ 1], maxRX265[ 1], U_V);

	ovi->MeasureVoltage( 3, 7, resultRX265+2);	//  8 pin
//	ovi->MeasureVoltage( 3, 7, resultRX265+2, 20, SAMPLE_PERIOD_MINIMUM);	//,  1, 5 mS);	//  8 pin
	tester->DLog(1108, "PIN  8 DC Level (RX) Vcc:2.65V", resultRX265[ 2], minRX265[ 2], maxRX265[ 2], U_V);

	ovi->MeasureVoltage( 3, 6, resultRX265+3);	// 11 pin
	tester->DLog(1111, "PIN 11 DC Level (RX) Vcc:2.65V", resultRX265[ 3], minRX265[ 3], maxRX265[ 3], U_V);

	ovi->MeasureVoltage( 3, 5, resultRX265+4);	// 12 pin
	tester->DLog(1112, "PIN 12 DC Level (RX) Vcc:2.65V", resultRX265[ 4], minRX265[ 4], maxRX265[ 4], U_V);

	ovi->MeasureVoltage( 3, 4, resultRX265+5);	// 19 pin
	tester->DLog(1119, "PIN 19 DC Level (RX) Vcc:2.65V", resultRX265[ 5], minRX265[ 5], maxRX265[ 5], U_V);

	ovi->MeasureVoltage( 3, 3, resultRX265+6);	// 20 pin
	tester->DLog(1120, "PIN 20 DC Level (RX) Vcc:2.65V", resultRX265[ 6], minRX265[ 6], maxRX265[ 6], U_V);

	ovi->MeasureVoltage( 3, 2, resultRX265+7);	// 21 pin
	tester->DLog(1121, "PIN 21 DC Level (RX) Vcc:2.65V", resultRX265[ 7], minRX265[ 7], maxRX265[ 7], U_V);

	ovi->MeasureVoltage( 3, 1, resultRX265+8);	// 22 pin
	tester->DLog(1122, "PIN 22 DC Level (RX) Vcc:2.65V", resultRX265[ 8], minRX265[ 8], maxRX265[ 8], U_V);

	ovi->MeasureVoltage(20, 1, resultRX265+9);	// 25 pin
	tester->DLog(1125, "PIN 25 DC Level (RX) Vcc:2.65V", resultRX265[ 9], minRX265[ 9], maxRX265[ 9], U_V);

	ovi->MeasureVoltage(20, 2, resultRX265+10);	// 26 pin
	tester->DLog(1126, "PIN 26 DC Level (RX) Vcc:2.65V", resultRX265[10], minRX265[10], maxRX265[10], U_V);

	ovi->MeasureVoltage(20, 3, resultRX265+11);	// 27 pin
	tester->DLog(1127, "PIN 27 DC Level (RX) Vcc:2.65V", resultRX265[11], minRX265[11], maxRX265[11], U_V);

	ovi->MeasureVoltage(20, 4, resultRX265+12);	// 28 pin
	tester->DLog(1128, "PIN 28 DC Level (RX) Vcc:2.65V", resultRX265[12], minRX265[12], maxRX265[12], U_V);

	ovi->MeasureVoltage(19, 1, resultRX265+13);	// 35 pin
	tester->DLog(1135, "PIN 35 DC Level (RX) Vcc:2.65V", resultRX265[13], minRX265[13], maxRX265[13], U_V);

	ovi->MeasureVoltage(19, 2, resultRX265+14);	// 36 pin
	tester->DLog(1136, "PIN 36 DC Level (RX) Vcc:2.65V", resultRX265[14], minRX265[14], maxRX265[14], U_V);

	ovi->MeasureVoltage(19, 6, resultRX265+15);	// 40 pin
	tester->DLog(1140, "PIN 40 DC Level (RX) Vcc:2.65V", resultRX265[15], minRX265[15], maxRX265[15], U_mV);

	ovi->MeasureVoltage(19, 7, resultRX265+16);	// 41 pin
	tester->DLog(1141, "PIN 41 DC Level (RX) Vcc:2.65V", resultRX265[16], minRX265[16], maxRX265[16], U_mV);

	ovi->MeasureVoltage(19, 8, resultRX265+17);	// 43 pin
	tester->DLog(1143, "PIN 43 DC Level (RX) Vcc:2.65V", resultRX265[17], minRX265[17], maxRX265[17], U_V);

	ovi->MeasureVoltage( 4, 6, resultRX265+18);	// 44 pin
	tester->DLog(1144, "PIN 44 DC Level (RX) Vcc:2.65V", resultRX265[18], minRX265[18], maxRX265[18], U_V);

	ovi->MeasureVoltage( 4, 3, resultRX265+19);	// 47 pin
	tester->DLog(1147, "PIN 47 DC Level (RX) Vcc:2.65V", resultRX265[19], minRX265[19], maxRX265[19], U_V);

	ovi->MeasureVoltage( 4, 2, resultRX265+20);	// 48 pin
	tester->DLog(1148, "PIN 48 DC Level (RX) Vcc:2.65V", resultRX265[20], minRX265[20], maxRX265[20], U_V);

//	------------------------------------------
//  DC Level Test (RX) Vcc=3.65
//	------------------------------------------
	powerUpDut(3.65 V);
	dutPowerOn = false;
	Wait(15 ms);

	ovi->MeasureVoltage( 3, 8, resultRX365+1);	//  7 pin
//	ovi->MeasureVoltage( 3, 8, resultRX365+1, 20, SAMPLE_PERIOD_MINIMUM);	//  7 pin
	tester->DLog(1207, "PIN  7 DC Level (RX) Vcc:3.65V", resultRX365[ 1], minRX365[ 1], maxRX365[ 1], U_V);

	ovi->MeasureVoltage( 3, 7, resultRX365+2);	//  8 pin
//	ovi->MeasureVoltage( 3, 7, resultRX365+2, 20, SAMPLE_PERIOD_MINIMUM);	//  8 pin
	tester->DLog(1208, "PIN  8 DC Level (RX) Vcc:3.65V", resultRX365[ 2], minRX365[ 2], maxRX365[ 2], U_V);

	ovi->MeasureVoltage( 3, 6, resultRX365+3);	// 11 pin
	tester->DLog(1211, "PIN 11 DC Level (RX) Vcc:3.65V", resultRX365[ 3], minRX365[ 3], maxRX365[ 3], U_V);

	ovi->MeasureVoltage( 3, 5, resultRX365+4);	// 12 pin
	tester->DLog(1212, "PIN 12 DC Level (RX) Vcc:3.65V", resultRX365[ 4], minRX365[ 4], maxRX365[ 4], U_V);

	ovi->MeasureVoltage( 3, 4, resultRX365+5);	// 19 pin
	tester->DLog(1219, "PIN 19 DC Level (RX) Vcc:3.65V", resultRX365[ 5], minRX365[ 5], maxRX365[ 5], U_V);

	ovi->MeasureVoltage( 3, 3, resultRX365+6);	// 20 pin
	tester->DLog(1220, "PIN 20 DC Level (RX) Vcc:3.65V", resultRX365[ 6], minRX365[ 6], maxRX365[ 6], U_V);

	ovi->MeasureVoltage( 3, 2, resultRX365+7);	// 21 pin
	tester->DLog(1221, "PIN 21 DC Level (RX) Vcc:3.65V", resultRX365[ 7], minRX365[ 7], maxRX365[ 7], U_V);

	ovi->MeasureVoltage( 3, 1, resultRX365+8);	// 22 pin
	tester->DLog(1222, "PIN 22 DC Level (RX) Vcc:3.65V", resultRX365[ 8], minRX365[ 8], maxRX365[ 8], U_V);

	ovi->MeasureVoltage(20, 1, resultRX365+9);	// 25 pin
	tester->DLog(1225, "PIN 25 DC Level (RX) Vcc:3.65V", resultRX365[ 9], minRX365[ 9], maxRX365[ 9], U_V);

	ovi->MeasureVoltage(20, 2, resultRX365+10);	// 26 pin
	tester->DLog(1226, "PIN 26 DC Level (RX) Vcc:3.65V", resultRX365[10], minRX365[10], maxRX365[10], U_V);

	ovi->MeasureVoltage(20, 3, resultRX365+11);	// 27 pin
	tester->DLog(1227, "PIN 27 DC Level (RX) Vcc:3.65V", resultRX365[11], minRX365[11], maxRX365[11], U_V);

	ovi->MeasureVoltage(20, 4, resultRX365+12);	// 28 pin
	tester->DLog(1228, "PIN 28 DC Level (RX) Vcc:3.65V", resultRX365[12], minRX365[12], maxRX365[12], U_V);

	ovi->MeasureVoltage(19, 1, resultRX365+13);	// 35 pin
	tester->DLog(1235, "PIN 35 DC Level (RX) Vcc:3.65V", resultRX365[13], minRX365[13], maxRX365[13], U_V);

	ovi->MeasureVoltage(19, 2, resultRX365+14);	// 36 pin
	tester->DLog(1236, "PIN 36 DC Level (RX) Vcc:3.65V", resultRX365[14], minRX365[14], maxRX365[14], U_V);

	ovi->MeasureVoltage(19, 6, resultRX365+15);	// 40 pin
	tester->DLog(1240, "PIN 40 DC Level (RX) Vcc:3.65V", resultRX365[15], minRX365[15], maxRX365[15], U_mV);

	ovi->MeasureVoltage(19, 7, resultRX365+16);	// 41 pin
	tester->DLog(1241, "PIN 41 DC Level (RX) Vcc:3.65V", resultRX365[16], minRX365[16], maxRX365[16], U_mV);

	ovi->MeasureVoltage(19, 8, resultRX365+17);	// 43 pin
	tester->DLog(1243, "PIN 43 DC Level (RX) Vcc:3.65V", resultRX365[17], minRX365[17], maxRX365[17], U_V);

	ovi->MeasureVoltage( 4, 6, resultRX365+18);	// 44 pin
	tester->DLog(1244, "PIN 44 DC Level (RX) Vcc:3.65V", resultRX365[18], minRX365[18], maxRX365[18], U_V);

	ovi->MeasureVoltage( 4, 3, resultRX365+19);	// 47 pin
	tester->DLog(1247, "PIN 47 DC Level (RX) Vcc:3.65V", resultRX365[19], minRX365[19], maxRX365[19], U_V);

	ovi->MeasureVoltage( 4, 2, resultRX365+20);	// 48 pin
	tester->DLog(1248, "PIN 48 DC Level (RX) Vcc:3.65V", resultRX365[20], minRX365[20], maxRX365[20], U_V);

//	------------------------------------------
//  DC Level Test (RX) Calculation Value
//	------------------------------------------
/*
	// (3.65-T1207)/(2.65-T1107)	-- 1
	resultRXCalc[1] = (3.65 - resultRX365[1]) / (2.65 - resultRX265[1] + 1 ps);
	// (3.65-T1208)/(2.65-T1108)	-- 2
	resultRXCalc[2] = (3.65 - resultRX365[2]) / (2.65 - resultRX265[2] + 1 ps);
	// (3.65-T1211)/(2.65-T1111)	-- 3
	resultRXCalc[3] = (3.65 - resultRX365[3]) / (2.65 - resultRX265[3] + 1 ps);
	// (3.65-T1212)/(2.65-T1112)	-- 4
	resultRXCalc[4] = (3.65 - resultRX365[4]) / (2.65 - resultRX265[4] + 1 ps);
	// (T1219)/(T1119)				-- 5
	resultRXCalc[5] = resultRX365[5] / (resultRX265[5] + 1 ps);
	// (T1220)/(T1120)				-- 6
	resultRXCalc[6] = resultRX365[6] / (resultRX265[6] + 1 ps);
	// (T1221)/(T1121)				-- 7
	resultRXCalc[7] = resultRX365[7] / (resultRX265[7] + 1 ps);
	// (3.65-T1222)/(2.65-T1122)	-- 8
	resultRXCalc[8] = (3.65 - resultRX365[8])   / (2.65 - resultRX265[8]  + 1 ps);
	// (3.65-T1225)/(2.65-T1125)	-- 9
	resultRXCalc[9] = (3.65 - resultRX365[9])   / (2.65 - resultRX265[9]  + 1 ps);
	// (3.65-T1226)/(2.65-T1126)	-- 10
	resultRXCalc[10] = (3.65 - resultRX365[10]) / (2.65 - resultRX265[10] + 1 ps);
	// (3.65-T1227)/(2.65-T1127)	-- 11
	resultRXCalc[11] = (3.65 - resultRX365[11]) / (2.65 - resultRX265[11] + 1 ps);
	// (3.65-T1228)/(2.65-T1128)	-- 12
	resultRXCalc[12] = (3.65 - resultRX365[12]) / (2.65 - resultRX265[12] + 1 ps);
	// (3.65-T1235)/(2.65-T1135)	-- 13
	resultRXCalc[13] = (3.65 - resultRX365[13]) / (2.65 - resultRX265[13] + 1 ps);
	// (3.65-T1236)/(2.65-T1136)	-- 14
	resultRXCalc[14] = (3.65 - resultRX365[14]) / (2.65 - resultRX265[14] + 1 ps);
	// (3.65-T1247)/(2.65-T1147)	-- 19
	resultRXCalc[15] = (3.65 - resultRX365[19]) / (2.65 - resultRX265[19] + 1 ps);
	// (3.65-T1248)/(2.65-T1148)	-- 20
	resultRXCalc[16] = (3.65 - resultRX365[20]) / (2.65 - resultRX265[20] + 1 ps);
*/
	resultRXCalc[1] = (3.65 - resultRX365[3]) / (2.65 - resultRX265[3] + 1 ps);
	// (3.65-T1212)/(2.65-T1112)	-- 4
	resultRXCalc[2] = (3.65 - resultRX365[4]) / (2.65 - resultRX265[4] + 1 ps);
	// (T1219)/(T1119)				-- 5
	resultRXCalc[3] = resultRX365[5] / (resultRX265[5] + 1 ps);
	// (T1220)/(T1120)				-- 6
	resultRXCalc[4] = resultRX365[6] / (resultRX265[6] + 1 ps);
	// (T1221)/(T1121)				-- 7
	resultRXCalc[5] = resultRX365[7] / (resultRX265[7] + 1 ps);
	// (3.65-T1222)/(2.65-T1122)	-- 8
	resultRXCalc[6] = (3.65 - resultRX365[8])   / (2.65 - resultRX265[8]  + 1 ps);
	// (3.65-T1225)/(2.65-T1125)	-- 9
	resultRXCalc[7] = (3.65 - resultRX365[9])   / (2.65 - resultRX265[9]  + 1 ps);
	// (3.65-T1226)/(2.65-T1126)	-- 10
	resultRXCalc[8] = (3.65 - resultRX365[10]) / (2.65 - resultRX265[10] + 1 ps);
	// (3.65-T1227)/(2.65-T1127)	-- 11
	resultRXCalc[9] = (3.65 - resultRX365[11]) / (2.65 - resultRX265[11] + 1 ps);
	// (3.65-T1228)/(2.65-T1128)	-- 12
	resultRXCalc[10] = (3.65 - resultRX365[12]) / (2.65 - resultRX265[12] + 1 ps);
	// (3.65-T1235)/(2.65-T1135)	-- 13
	resultRXCalc[11] = (3.65 - resultRX365[13]) / (2.65 - resultRX265[13] + 1 ps);
	// (3.65-T1236)/(2.65-T1136)	-- 14
	resultRXCalc[12] = (3.65 - resultRX365[14]) / (2.65 - resultRX265[14] + 1 ps);
	// (3.65-T1243)/(2.65-T1143)	-- 17
	resultRXCalc[13] = resultRX365[17] / (resultRX265[17] + 1 ps);
	// (3.65-T1244)/(2.65-T1144)	-- 18
	resultRXCalc[14] = resultRX365[18] / (resultRX265[18] + 1 ps);
	// (3.65-T1247)/(2.65-T1147)	-- 19
	resultRXCalc[15] = (3.65 - resultRX365[19]) / (2.65 - resultRX265[19] + 1 ps);
	// (3.65-T1248)/(2.65-T1148)	-- 20
	resultRXCalc[16] = (3.65 - resultRX365[20]) / (2.65 - resultRX265[20] + 1 ps);

	// (3.65-T1207)/(2.65-T1107)
	tester->DLog(1250, "PIN 11 (RX) Calc 2.65V and 3.65V", resultRXCalc[ 1], minRXCalc[ 1], maxRXCalc[ 1], U_NULL);
	// (3.65-T1208)/(2.65-T1108)
	tester->DLog(1251, "PIN 12 (RX) Calc 2.65V and 3.65V", resultRXCalc[ 2], minRXCalc[ 2], maxRXCalc[ 2], U_NULL);
	// (3.65-T1211)/(2.65-T1111)
	tester->DLog(1252, "PIN 19 (RX) Calc 2.65V and 3.65V", resultRXCalc[ 3], minRXCalc[ 3], maxRXCalc[ 3], U_NULL);
	// (3.65-T1212)/(2.65-T1112)
	tester->DLog(1253, "PIN 20 (RX) Calc 2.65V and 3.65V", resultRXCalc[ 4], minRXCalc[ 4], maxRXCalc[ 4], U_NULL);
	// (T1219)/(T1119)
	tester->DLog(1254, "PIN 21 (RX) Calc 2.65V and 3.65V", resultRXCalc[ 5], minRXCalc[ 5], maxRXCalc[ 5], U_NULL);
	// (T1220)/(T1120)
	tester->DLog(1255, "PIN 22 (RX) Calc 2.65V and 3.65V", resultRXCalc[ 6], minRXCalc[ 6], maxRXCalc[ 6], U_NULL);
	// (T1221)/(T1121)
	tester->DLog(1256, "PIN 25 (RX) Calc 2.65V and 3.65V", resultRXCalc[ 7], minRXCalc[ 7], maxRXCalc[ 7], U_NULL);
	// (3.65-T1222)/(2.65-T1122)
	tester->DLog(1257, "PIN 26 (RX) Calc 2.65V and 3.65V", resultRXCalc[ 8], minRXCalc[ 8], maxRXCalc[ 8], U_NULL);
	// (3.65-T1225)/(2.65-T1125)
	tester->DLog(1258, "PIN 27 (RX) Calc 2.65V and 3.65V", resultRXCalc[ 9], minRXCalc[ 9], maxRXCalc[ 9], U_NULL);
	// (3.65-T1226)/(2.65-T1126)
	tester->DLog(1259, "PIN 28 (RX) Calc 2.65V and 3.65V", resultRXCalc[10], minRXCalc[10], maxRXCalc[10], U_NULL);
	// (3.65-T1227)/(2.65-T1127)
	tester->DLog(1260, "PIN 35 (RX) Calc 2.65V and 3.65V", resultRXCalc[11], minRXCalc[11], maxRXCalc[11], U_NULL);
	// (3.65-T1228)/(2.65-T1128)
	tester->DLog(1261, "PIN 36 (RX) Calc 2.65V and 3.65V", resultRXCalc[12], minRXCalc[12], maxRXCalc[12], U_NULL);
	// (3.65-T1235)/(2.65-T1135)
	tester->DLog(1262, "PIN 43 (RX) Calc 2.65V and 3.65V", resultRXCalc[13], minRXCalc[13], maxRXCalc[13], U_NULL);
	// (3.65-T1236)/(2.65-T1136)
	tester->DLog(1263, "PIN 44 (RX) Calc 2.65V and 3.65V", resultRXCalc[14], minRXCalc[14], maxRXCalc[14], U_NULL);
	// (3.65-T1247)/(2.65-T1147)
	tester->DLog(1265, "PIN 47 (RX) Calc 2.65V and 3.65V", resultRXCalc[15], minRXCalc[15], maxRXCalc[15], U_NULL);
	// (3.65-T1248)/(2.65-T1148)
	tester->DLog(1266, "PIN 48 (RX) Calc 2.65V and 3.65V", resultRXCalc[16], minRXCalc[16], maxRXCalc[16], U_NULL);

/*	// (3.65-T1207)/(2.65-T1107)
	tester->DLog(1250, "PIN  7 (RX) Calc 2.65V and 3.65V", resultRXCalc[ 1], minRXCalc[ 1], maxRXCalc[ 1], U_NULL);
	// (3.65-T1208)/(2.65-T1108)
	tester->DLog(1251, "PIN  8 (RX) Calc 2.65V and 3.65V", resultRXCalc[ 2], minRXCalc[ 2], maxRXCalc[ 2], U_NULL);
	// (3.65-T1211)/(2.65-T1111)
	tester->DLog(1252, "PIN 11 (RX) Calc 2.65V and 3.65V", resultRXCalc[ 3], minRXCalc[ 3], maxRXCalc[ 3], U_NULL);
	// (3.65-T1212)/(2.65-T1112)
	tester->DLog(1253, "PIN 12 (RX) Calc 2.65V and 3.65V", resultRXCalc[ 4], minRXCalc[ 4], maxRXCalc[ 4], U_NULL);
	// (T1219)/(T1119)
	tester->DLog(1254, "PIN 19 (RX) Calc 2.65V and 3.65V", resultRXCalc[ 5], minRXCalc[ 5], maxRXCalc[ 5], U_NULL);
	// (T1220)/(T1120)
	tester->DLog(1255, "PIN 20 (RX) Calc 2.65V and 3.65V", resultRXCalc[ 6], minRXCalc[ 6], maxRXCalc[ 6], U_NULL);
	// (T1221)/(T1121)
	tester->DLog(1256, "PIN 21 (RX) Calc 2.65V and 3.65V", resultRXCalc[ 7], minRXCalc[ 7], maxRXCalc[ 7], U_NULL);
	// (3.65-T1222)/(2.65-T1122)
	tester->DLog(1257, "PIN 22 (RX) Calc 2.65V and 3.65V", resultRXCalc[ 8], minRXCalc[ 8], maxRXCalc[ 8], U_NULL);
	// (3.65-T1225)/(2.65-T1125)
	tester->DLog(1258, "PIN 25 (RX) Calc 2.65V and 3.65V", resultRXCalc[ 9], minRXCalc[ 9], maxRXCalc[ 9], U_NULL);
	// (3.65-T1226)/(2.65-T1126)
	tester->DLog(1259, "PIN 26 (RX) Calc 2.65V and 3.65V", resultRXCalc[10], minRXCalc[10], maxRXCalc[10], U_NULL);
	// (3.65-T1227)/(2.65-T1127)
	tester->DLog(1260, "PIN 27 (RX) Calc 2.65V and 3.65V", resultRXCalc[11], minRXCalc[11], maxRXCalc[11], U_NULL);
	// (3.65-T1228)/(2.65-T1128)
	tester->DLog(1261, "PIN 28 (RX) Calc 2.65V and 3.65V", resultRXCalc[12], minRXCalc[12], maxRXCalc[12], U_NULL);
	// (3.65-T1235)/(2.65-T1135)
	tester->DLog(1262, "PIN 35 (RX) Calc 2.65V and 3.65V", resultRXCalc[13], minRXCalc[13], maxRXCalc[13], U_NULL);
	// (3.65-T1236)/(2.65-T1136)
	tester->DLog(1263, "PIN 36 (RX) Calc 2.65V and 3.65V", resultRXCalc[14], minRXCalc[14], maxRXCalc[14], U_NULL);
	// (3.65-T1247)/(2.65-T1147)
	tester->DLog(1265, "PIN 47 (RX) Calc 2.65V and 3.65V", resultRXCalc[15], minRXCalc[15], maxRXCalc[15], U_NULL);
	// (3.65-T1248)/(2.65-T1148)
	tester->DLog(1266, "PIN 48 (RX) Calc 2.65V and 3.65V", resultRXCalc[16], minRXCalc[16], maxRXCalc[16], U_NULL);
*/

//	==========================================
//	TX
//	==========================================
//	------------------------------------------
//  DC Level Test (TX) Vcc=3V
//	------------------------------------------
	powerUpDut(3 V);
	dutPowerOn = false;

	// ICC Setup
	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T1000TX, ICC_PTS, AWG_TRIGGER_CPU, 1);
	awg->Wait (16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16,AWG_DUAL_CHAN, AWG_MARKER_BOTH );
	Wait(15 ms);

	ovi->MeasureVoltage( 3, 8, resultTX300+1);	//  7 pin;
	tester->DLog(1307, "PIN  7 DC Level (TX) Vcc:3V",    resultTX300[ 1], minTX300[ 1], maxTX300[ 1], U_V);

	ovi->MeasureVoltage( 3, 7, resultTX300+2);	//  8 pin;
	tester->DLog(1308, "PIN  8 DC Level (TX) Vcc:3V",    resultTX300[ 2], minTX300[ 2], maxTX300[ 2], U_V);
	
	ovi->MeasureVoltage( 3, 4, resultTX300+3);	// 19 pin;
	tester->DLog(1319, "PIN 19 DC Level (TX) Vcc:3V",    resultTX300[ 3], minTX300[ 3], maxTX300[ 3], U_V);
	
	ovi->MeasureVoltage( 3, 3, resultTX300+4);	// 20 pin;
	tester->DLog(1320, "PIN 20 DC Level (TX) Vcc:3V",    resultTX300[ 4], minTX300[ 4], maxTX300[ 4], U_V);
	
	ovi->MeasureVoltage( 3, 2, resultTX300+5);	// 21 pin;
	tester->DLog(1321, "PIN 21 DC Level (TX) Vcc:3V",    resultTX300[ 5], minTX300[ 5], maxTX300[ 5], U_V);
	
	ovi->MeasureVoltage( 3, 1, resultTX300+6);	// 22 pin;
	tester->DLog(1322, "PIN 22 DC Level (TX) Vcc:3V",    resultTX300[ 6], minTX300[ 6], maxTX300[ 6], U_V);
	
	ovi->MeasureVoltage(19, 1, resultTX300+7);	// 35 pin;
	tester->DLog(1335, "PIN 35 DC Level (TX) Vcc:3V",    resultTX300[ 7], minTX300[ 7], maxTX300[ 7], U_V);
	
	ovi->MeasureVoltage(19, 2, resultTX300+8);	// 36 pin;
	tester->DLog(1336, "PIN 36 DC Level (TX) Vcc:3V",    resultTX300[ 8], minTX300[ 8], maxTX300[ 8], U_V);
	
	ovi->MeasureVoltage( 4, 4, resultTX300+9);	// 46 pin;
	tester->DLog(1346, "PIN 46 DC Level (TX) Vcc:3V",    resultTX300[ 9], minTX300[ 9], maxTX300[ 9], U_V);
	
	ovi->MeasureVoltage( 4, 3, resultTX300+10);	// 47 pin;
	tester->DLog(1347, "PIN 47 DC Level (TX) Vcc:3V",    resultTX300[10], minTX300[10], maxTX300[10], U_V);
	
	ovi->MeasureVoltage( 4, 2, resultTX300+11);	// 48 pin;
	tester->DLog(1348, "PIN 48 DC Level (TX) Vcc:3V",    resultTX300[11], minTX300[11], maxTX300[11], U_V);


//	------------------------------------------
//  DC Level Test (TX) Vcc=2.65
//	------------------------------------------
	powerUpDut(2.65 V);
	dutPowerOn = false;
	Wait(15 ms);

//	ovi->MeasureVoltage( 3, 8, resultTX265+1, 20, SAMPLE_PERIOD_MINIMUM);	//  7 pin;
	ovi->MeasureVoltage( 3, 8, resultTX265+1);	//  7 pin;
	tester->DLog(1407, "PIN  7 DC Level (TX) Vcc:2.65V", resultTX265[ 1], minTX265[ 1], maxTX265[ 1], U_V);
	
//	ovi->MeasureVoltage( 3, 7, resultTX265+2, 20, SAMPLE_PERIOD_MINIMUM);	//  8 pin;
	ovi->MeasureVoltage( 3, 7, resultTX265+2);	//  8 pin;
	tester->DLog(1408, "PIN  8 DC Level (TX) Vcc:2.65V", resultTX265[ 2], minTX265[ 2], maxTX265[ 2], U_V);
	
	ovi->MeasureVoltage( 3, 4, resultTX265+3);	// 19 pin;
	tester->DLog(1419, "PIN 19 DC Level (TX) Vcc:2.65V", resultTX265[ 3], minTX265[ 3], maxTX265[ 3], U_V);
	
	ovi->MeasureVoltage( 3, 3, resultTX265+4);	// 20 pin;
	tester->DLog(1420, "PIN 20 DC Level (TX) Vcc:2.65V", resultTX265[ 4], minTX265[ 4], maxTX265[ 4], U_V);
	
	ovi->MeasureVoltage( 3, 2, resultTX265+5);	// 21 pin;
	tester->DLog(1421, "PIN 21 DC Level (TX) Vcc:2.65V", resultTX265[ 5], minTX265[ 5], maxTX265[ 5], U_V);
	
	ovi->MeasureVoltage( 3, 1, resultTX265+6);	// 22 pin;
	tester->DLog(1422, "PIN 22 DC Level (TX) Vcc:2.65V", resultTX265[ 6], minTX265[ 6], maxTX265[ 6], U_V);
	
	ovi->MeasureVoltage(19, 1, resultTX265+7);	// 35 pin;
	tester->DLog(1435, "PIN 35 DC Level (TX) Vcc:2.65V", resultTX265[ 7], minTX265[ 7], maxTX265[ 7], U_V);
	
	ovi->MeasureVoltage(19, 2, resultTX265+8);	// 36 pin;
	tester->DLog(1436, "PIN 36 DC Level (TX) Vcc:2.65V", resultTX265[ 8], minTX265[ 8], maxTX265[ 8], U_V);
	
	ovi->MeasureVoltage( 4, 4, resultTX265+9);	// 46 pin;
	tester->DLog(1446, "PIN 46 DC Level (TX) Vcc:2.65V", resultTX265[ 9], minTX265[ 9], maxTX265[ 9], U_V);
	
	ovi->MeasureVoltage( 4, 3, resultTX265+10);	// 47 pin;
	tester->DLog(1447, "PIN 47 DC Level (TX) Vcc:2.65V", resultTX265[10], minTX265[10], maxTX265[10], U_V);
	
	ovi->MeasureVoltage( 4, 2, resultTX265+11);	// 48 pin;
	tester->DLog(1448, "PIN 48 DC Level (TX) Vcc:2.65V", resultTX265[11], minTX265[11], maxTX265[11], U_V);



//	------------------------------------------
//  DC Level Test (TX) Vcc=3.65
//	------------------------------------------
	powerUpDut(3.65 V);
	dutPowerOn = false;
	Wait(15 ms);

	ovi->MeasureVoltage( 3, 8, resultTX365+1);	//  7 pin;
	tester->DLog(1507, "PIN  7 DC Level (TX) Vcc:3.65V", resultTX365[ 1], minTX365[ 1], maxTX365[ 1], U_V);
	
	ovi->MeasureVoltage( 3, 7, resultTX365+2);	//  8 pin;
	tester->DLog(1508, "PIN  8 DC Level (TX) Vcc:3.65V", resultTX365[ 2], minTX365[ 2], maxTX365[ 2], U_V);
	
	ovi->MeasureVoltage( 3, 4, resultTX365+3);	// 19 pin;
	tester->DLog(1519, "PIN 19 DC Level (TX) Vcc:3.65V", resultTX365[ 3], minTX365[ 3], maxTX365[ 3], U_V);
	
	ovi->MeasureVoltage( 3, 3, resultTX365+4);	// 20 pin;
	tester->DLog(1520, "PIN 20 DC Level (TX) Vcc:3.65V", resultTX365[ 4], minTX365[ 4], maxTX365[ 4], U_V);
	
	ovi->MeasureVoltage( 3, 2, resultTX365+5);	// 21 pin;
	tester->DLog(1521, "PIN 21 DC Level (TX) Vcc:3.65V", resultTX365[ 5], minTX365[ 5], maxTX365[ 5], U_V);
	
	ovi->MeasureVoltage( 3, 1, resultTX365+6);	// 22 pin;
	tester->DLog(1522, "PIN 22 DC Level (TX) Vcc:3.65V", resultTX365[ 6], minTX365[ 6], maxTX365[ 6], U_V);
	
	ovi->MeasureVoltage(19, 1, resultTX365+7);	// 35 pin;
	tester->DLog(1535, "PIN 35 DC Level (TX) Vcc:3.65V", resultTX365[ 7], minTX365[ 7], maxTX365[ 7], U_V);
	
	ovi->MeasureVoltage(19, 2, resultTX365+8);	// 36 pin;
	tester->DLog(1536, "PIN 36 DC Level (TX) Vcc:3.65V", resultTX365[ 8], minTX365[ 8], maxTX365[ 8], U_V);
	
	ovi->MeasureVoltage( 4, 4, resultTX365+9);	// 46 pin;
	tester->DLog(1546, "PIN 46 DC Level (TX) Vcc:3.65V", resultTX365[ 9], minTX365[ 9], maxTX365[ 9], U_V);
	
	ovi->MeasureVoltage( 4, 3, resultTX365+10);	// 47 pin;
	tester->DLog(1547, "PIN 47 DC Level (TX) Vcc:3.65V", resultTX365[10], minTX365[10], maxTX365[10], U_V);
	
	ovi->MeasureVoltage( 4, 2, resultTX365+11);	// 48 pin;
	tester->DLog(1548, "PIN 48 DC Level (TX) Vcc:3.65V", resultTX365[11], minTX365[11], maxTX365[11], U_V);


//	------------------------------------------
//  DC Level Test (TX) Calculation Value
//	------------------------------------------

	// (3.65-T1507)/(2.65-T1407)	-- 1
	resultTXCalc[1] = (3.65 - resultTX365[1]) / (2.65 - resultTX265[1] + 1 ps);
	// (3.65-T1508)/(2.65-T1408)	-- 2
	resultTXCalc[2] = (3.65 - resultTX365[2]) / (2.65 - resultTX265[2] + 1 ps);
	// (T1519)/(T1419)				-- 3
	resultTXCalc[3] = resultTX365[3] / (resultTX265[3] + 1 ps);
	// (T1520)/(T1420)				-- 4
	resultTXCalc[4] = resultTX365[4] / (resultTX265[4] + 1 ps);
	// (T1521)/(T1421)				-- 5
	resultTXCalc[5] = resultTX365[5] / (resultTX265[5] + 1 ps);
	// (3.65-T1522)/(2.65-T1422)	-- 6
	resultTXCalc[6] = (3.65 - resultTX365[6]) / (2.65 - resultTX265[6] + 1 ps);
	// (3.65-T1535)/(2.65-T1435)	-- 7
	resultTXCalc[7] = (3.65 - resultTX365[7]) / (2.65 - resultTX265[7] + 1 ps);
	// (3.65-T1536)/(2.65-T1436)	-- 8
	resultTXCalc[8] = (3.65 - resultTX365[8]) / (2.65 - resultTX265[8] + 1 ps);
	// (T1546)/(T1446)				-- 9
	resultTXCalc[9] = resultTX365[9] / (resultTX265[9] + 1 ps);
	// (3.65-T1547)/(2.65-T1447)	-- 10
	resultTXCalc[10] = (3.65 - resultTX365[10]) / (2.65 - resultTX265[10] + 1 ps);
	// (3.65-T1548)/(2.65-T1448)	-- 11
	resultTXCalc[11] = (3.65 - resultTX365[11]) / (2.65 - resultTX265[11] + 1 ps);

	// (3.65-T1507)/(2.65-T1407)
	tester->DLog(1550, "PIN  7 (TX) Calc 2.65V and 3.65V", resultTXCalc[ 1], minTXCalc[ 1], maxTXCalc[ 1], U_NULL);
	// (3.65-T1508)/(2.65-T1408)
	tester->DLog(1551, "PIN  8 (TX) Calc 2.65V and 3.65V", resultTXCalc[ 2], minTXCalc[ 2], maxTXCalc[ 2], U_NULL);
	// (T1519)/(T1419)
	tester->DLog(1552, "PIN 19 (TX) Calc 2.65V and 3.65V", resultTXCalc[ 3], minTXCalc[ 3], maxTXCalc[ 3], U_NULL);
	// (T1520)/(T1420)
	tester->DLog(1552, "PIN 20 (TX) Calc 2.65V and 3.65V", resultTXCalc[ 4], minTXCalc[ 4], maxTXCalc[ 4], U_NULL);
	// (T1521)/(T1421)
	tester->DLog(1553, "PIN 21 (TX) Calc 2.65V and 3.65V", resultTXCalc[ 5], minTXCalc[ 5], maxTXCalc[ 5], U_NULL);
	// (3.65-T1522)/(2.65-T1422)
	tester->DLog(1555, "PIN 22 (TX) Calc 2.65V and 3.65V", resultTXCalc[ 6], minTXCalc[ 6], maxTXCalc[ 6], U_NULL);
	// (3.65-T1535)/(2.65-T1435)
	tester->DLog(1560, "PIN 35 (TX) Calc 2.65V and 3.65V", resultTXCalc[ 7], minTXCalc[ 7], maxTXCalc[ 7], U_NULL);
	// (3.65-T1536)/(2.65-T1436)
	tester->DLog(1561, "PIN 36 (TX) Calc 2.65V and 3.65V", resultTXCalc[ 8], minTXCalc[ 8], maxTXCalc[ 8], U_NULL);
	// (T1546)/(T1446)
	tester->DLog(1562, "PIN 46 (TX) Calc 2.65V and 3.65V", resultTXCalc[ 9], minTXCalc[ 9], maxTXCalc[ 9], U_NULL);
	// (3.65-T1547)/(2.65-T1447)
	tester->DLog(1563, "PIN 47 (TX) Calc 2.65V and 3.65V", resultTXCalc[10], minTXCalc[10], maxTXCalc[10], U_NULL);
	// (3.65-T1548)/(2.65-T1448)
	tester->DLog(1564, "PIN 48 (TX) Calc 2.65V and 3.65V", resultTXCalc[11], minTXCalc[11], maxTXCalc[11], U_NULL);


//	==========================================
//	SLEEP
//	==========================================
//	------------------------------------------
//  DC Level Test (SLEEP) Vcc=3.0
//	------------------------------------------

	powerUpDut(3 V);
	dutPowerOn = false;

	// ICC Setup
	setupAwgMarker(MKR_CLK_FREQ, 4 V, 0 V);
	awg->Start(16, AWG_DUAL_CHAN, T1000SLEEP, ICC_PTS, AWG_TRIGGER_CPU, 1);
	awg->Wait( 16, AWG_DUAL_CHAN, 1);
	awg->DisableMarker(16, AWG_DUAL_CHAN, AWG_MARKER_BOTH );

	// Set Power Enable pin to lo.
	ovi->SetVoltage (4, 7, 0.0 V, 100 mA, -100 mA, OVI_RANGE_1A );	// 17 pin

	Wait(10 ms);

	ovi->MeasureVoltage( 4, 3, resultSleep300+1);	// 47 pin;	// #1647
	tester->DLog(1647, "PIN 47 DC Level (SLEEP) Vcc:3V",    resultSleep300[1], minSleep300[1], maxSleep300[1], U_V);

	ovi->MeasureVoltage( 4, 2, resultSleep300+2);	// 48 pin;	// #1648
	tester->DLog(1648, "PIN 48 DC Level (SLEEP) Vcc:3V",    resultSleep300[2], minSleep300[2], maxSleep300[2], U_V);

//	------------------------------------------
//  DC Level Test (SLEEP) Vcc=2.65
//	------------------------------------------
	powerUpDut(2.65 V);
	dutPowerOn = false;
	Wait(10 ms);

	ovi->MeasureVoltage( 4, 3, resultSleep265+1);	// 47 pin;	// #1747
	tester->DLog(1747, "PIN 47 DC Level (SLEEP) Vcc:2.65V", resultSleep265[1], minSleep265[1], maxSleep265[1], U_V);
	
	ovi->MeasureVoltage( 4, 2, resultSleep265+2);	// 48 pin;	// #1748
	tester->DLog(1748, "PIN 48 DC Level (SLEEP) Vcc:2.65V", resultSleep265[2], minSleep265[2], maxSleep265[2], U_V);

//	------------------------------------------
//  DC Level Test (SLEEP) Vcc=3.65
//	------------------------------------------
	powerUpDut(3.65 V);
	dutPowerOn = false;
	Wait(10 ms);
	
	ovi->MeasureVoltage( 4, 3, resultSleep365+1);	// 47 pin;	// #1847
	tester->DLog(1847, "PIN 47 DC Level (SLEEP) Vcc:3.65V", resultSleep365[1], minSleep365[1], maxSleep365[1], U_V);
	
	ovi->MeasureVoltage( 4, 2, resultSleep365+2);	// 48 pin;	// #1848
	tester->DLog(1848, "PIN 48 DC Level (SLEEP) Vcc:3.65V", resultSleep365[2], minSleep365[2], maxSleep365[2], U_V);

//	------------------------------------------
//  DC Level Test (SLEEP) Calculation Value
//	------------------------------------------
	// TEST1747 / TEST1847
	resultSleepCalc[1] = (3.65 V - resultSleep365[1]) / (2.65 V - resultSleep265[1]);
//	resultSleepCalc[1] = resultSleep265[1] / (resultSleep365[1] + 1 ps);
	// TEST1748 / TEST1848
	resultSleepCalc[2] = (3.65 V - resultSleep365[2]) / (2.65 V - resultSleep265[2]);
//	resultSleepCalc[2] = resultSleep265[2] / (resultSleep365[2] + 1 ps);

	// (T1747/T1847)
	tester->DLog(1863, "PIN 47 (SLEEP) Calc 2.65V and 3.65V", resultSleepCalc[1], minSleepCalc[1], maxSleepCalc[1], U_NULL);
	// (T1748/T1848)
	tester->DLog(1864, "PIN 48 (SLEEP) Calc 2.65V and 3.65V", resultSleepCalc[2], minSleepCalc[2], maxSleepCalc[2], U_NULL);

	
	
	// --------------------------------------------------
	// Set dutPowerOn flag to false for next test brick.
	dutPowerOn = false;

	// --------------------------------------------------
	// Open OVI Force & Sense Relays
	ovi->SetRelays( 3, 8, OVI_RELAY_OPEN, OVI_RELAY_OUTPUT);	//  7 pin
	ovi->SetRelays( 3, 7, OVI_RELAY_OPEN, OVI_RELAY_OUTPUT);	//  8 pin
	ovi->SetRelays( 3, 6, OVI_RELAY_OPEN, OVI_RELAY_OUTPUT);	// 11 pin
	ovi->SetRelays( 3, 5, OVI_RELAY_OPEN, OVI_RELAY_OUTPUT);	// 12 pin
	ovi->SetRelays( 3, 4, OVI_RELAY_OPEN, OVI_RELAY_OUTPUT);	// 19 pin
	ovi->SetRelays( 3, 3, OVI_RELAY_OPEN, OVI_RELAY_OUTPUT);	// 20 pin
	ovi->SetRelays( 3, 2, OVI_RELAY_OPEN, OVI_RELAY_OUTPUT);	// 21 pin
	ovi->SetRelays( 3, 1, OVI_RELAY_OPEN, OVI_RELAY_OUTPUT);	// 22 pin
	ovi->SetRelays(20, 1, OVI_RELAY_OPEN, OVI_RELAY_OUTPUT);	// 25 pin
	ovi->SetRelays(20, 2, OVI_RELAY_OPEN, OVI_RELAY_OUTPUT);	// 26 pin
	ovi->SetRelays(20, 3, OVI_RELAY_OPEN, OVI_RELAY_OUTPUT);	// 27 pin
	ovi->SetRelays(20, 4, OVI_RELAY_OPEN, OVI_RELAY_OUTPUT);	// 28 pin
	ovi->SetRelays(19, 1, OVI_RELAY_OPEN, OVI_RELAY_OUTPUT);	// 35 pin
	ovi->SetRelays(19, 2, OVI_RELAY_OPEN, OVI_RELAY_OUTPUT);	// 36 pin
	ovi->SetRelays(19, 6, OVI_RELAY_OPEN, OVI_RELAY_OUTPUT);	// 40 pin
	ovi->SetRelays(19, 7, OVI_RELAY_OPEN, OVI_RELAY_OUTPUT);	// 41 pin
	ovi->SetRelays(19, 8, OVI_RELAY_OPEN, OVI_RELAY_OUTPUT);	// 43 pin
	ovi->SetRelays( 4, 6, OVI_RELAY_OPEN, OVI_RELAY_OUTPUT);	// 44 pin
	ovi->SetRelays( 4, 4, OVI_RELAY_OPEN, OVI_RELAY_OUTPUT);	// 46 pin
	ovi->SetRelays( 4, 3, OVI_RELAY_OPEN, OVI_RELAY_OUTPUT);	// 47 pin
	ovi->SetRelays( 4, 2, OVI_RELAY_OPEN, OVI_RELAY_OUTPUT);	// 48 pin
	// --------------------------------------------------

	// --------------------------------------------------
	// Setting Relays for DC Level measurement
	ovi->SetCBits(3, 1, OVI_RELAY_CLOSE);	// K1C
	ovi->SetCBits(3, 2, OVI_RELAY_CLOSE);	// K2C

	ovi->SetCBits(3, 3, OVI_RELAY_OPEN);	// K3C
	ovi->SetCBits(3, 4, OVI_RELAY_OPEN);	// K4C
	ovi->SetCBits(3, 5, OVI_RELAY_OPEN);	// K5C
	// --------------------------------------------------
}