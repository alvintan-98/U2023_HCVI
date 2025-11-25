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
#include "TesterApi.h"
#include "sony3320_dutbd.h"
#include "user.h"
#include "math.h"
#include "time.h"

#include "C:\\StepTech\\Include\\stidsp2.h"
#include "C:\\StepTech\\src\\stidsp2.cpp"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

DWORD procId;							// needed to connect to the plotter

bool		dutPowerOn;
double		MKR_CLK_FREQ = 25.0 MHz;	// Clock Frequency is 25Mhz.
//float		MKR_CLK_FREQ =  1.0 MHz;	// Clock Frequency is 25Mhz.

double		PAT_PORT2	 = 20.0 dBm;
double		PAT_PORT3	 = 20.0 dBm;
double		PAT_PORT4	 = 20.0 dBm;
double		PAT_PORT5	 = 10.0 dBm;

double		offset_1 = 0.017    / 10.0;		// 0.1  deg
double		offset_2 = offset_1 / 10.0;		// 0.01 deg
double		d_val    = 0.0;



extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{   // Executed once when this Program is loaded.
    testExec = testExecutive;			// Do not remove this line.
	procId   = GetCurrentProcessId();	// needed to connect to the plotter
	tester	 = new StiTesterApi(*testExec, *sba);

	dutPowerOn	= false;

	dig->BoardInit( 6);
	awg->BoardInit(16);
	ovi->BoardInit( 3);
	ovi->BoardInit( 4);
	ovi->BoardInit(19);
	ovi->BoardInit(20);

	tester->EnableCheckPoints(TRUE);

	int code = tester->CheckPoint("CALIBRATE?");

	if (code == TP_CONTINUE)
	{
		calDigMagPhase();

	//	Load Sine Wave, PN9 for GMSK and ICC for data bus
		loadSineWave (3, CAL_IQSINE_START, 0.0);	// for I/Q phase -90 deg

		calAwgMagPhase();

		IMAGCAL		= iMagCal;
		QMAGCAL		= qMagCal;
		AWGPHASECAL	= awgPhaseCal;

		loadSineWave (1,     IQSINE_START, AWGPHASECAL);	// for I/Q phase +90 deg
		loadSineWave (2, INV_IQSINE_START, AWGPHASECAL);	// for I/Q phase -90 deg
		loadSineWave (3, CAL_IQSINE_START, AWGPHASECAL);	// for I/Q phase -90 deg

		calAwgMagPhase();		// Re-check
	}

	if (code == TP_SKIP)
	{
		loadSineWave (1,     IQSINE_START, 0.0);	// for I/Q phase +90 deg
		loadSineWave (2, INV_IQSINE_START, 0.0);	// for I/Q phase -90 deg
		loadSineWave (3, CAL_IQSINE_START, 0.0);	// for I/Q phase -90 deg
	}

//	awgPhaseCal = -0.000475928393;
//	awgPhaseCal = -0.00475928393;
//	loadSineWave (1,     IQSINE_START, awgPhaseCal);	// for I/Q phase +90 deg
//	loadSineWave (2, INV_IQSINE_START, awgPhaseCal);	// for I/Q phase -90 deg
//	loadSineWave (2, INV_IQSINE_START, 4.0 * offset_1 + 3.0 * offset_2);

	loadAwgWaveform("c:\\TestScape\\TestPrograms\\sony3320_dutbd\\gmsk.pat", GMSK_START);
	loadAwgMarker  ("c:\\TestScape\\TestPrograms\\sony3320_dutbd\\ICC.pat",  ICC_START);	// Clock Frequency is 25Mhz.

	// CALIBRATE DIGITIZER PHASE DIFFERENCE (CH1/CH2)
//	getDigPhaseDiff();
//	loadSineWave (1,     IQSINE_START, digPhaseCal);	// for I/Q phase +90 deg
//	loadSineWave (2, INV_IQSINE_START, digPhaseCal);	// for I/Q phase -90 deg
}

extern "C" TESTAPP_API void RunTest() 
{   // Main Test Program Start 
    // Start writing your test program here.


//	awgPhaseCal = -0.00805928393;
//	awgPhaseCal = double(4.0*atan(1.0))/-2.0;
//	loadSineWave (2, INV_IQSINE_START, awgPhaseCal);	// for I/Q phase -90 deg
//	loadAwgWaveform("c:\\OEM\\TestPrograms\\sony3320_dutbd\\gmsk.pat", GMSK_START);
//	loadAwgMarker  ("c:\\OEM\\TestPrograms\\sony3320_dutbd\\ICC.pat",  ICC_START);	// Clock Frequency is 25Mhz.


double t1, t2, t3, t4, t5, t6, t7, t8;

	tester->GetXTime();

	// Current				Test #1-#99
	Current();
	t1 = tester->GetXTime();

	// DC_Level				Test #1000
	DC_Level();
	t2 = tester->GetXTime();

	// RF_Mixer				Test #100
	RF_Mixer();
	t3 = tester->GetXTime();

	// Receive				Test #300
	Receive();
	t4 = tester->GetXTime();

	// Second_VCO			Test #400
	Second_VCO();
	t5 = tester->GetXTime();

	// Transmit				Test #600
	Transmit();
	t6 = tester->GetXTime();

	// ChargePump			Test #601-605,624-628
	ChargePump();
	t7 = tester->GetXTime();

	// Modulation_Spectrum	Test #800
	Modulation_Spectrum();
	t8 = tester->GetXTime();


	tester->DLog(10000, "Current Test Time",  t1, 0, 5000, U_NULL);
	tester->DLog(20000, "DC_Level Test Time", t2, 0, 5000, U_NULL);
	tester->DLog(30000, "RF_Mixer Test Time", t3, 0, 5000, U_NULL);
	tester->DLog(40000, "Receive Test Time",  t4, 0, 5000, U_NULL);
	tester->DLog(50000, "Second_VCO Test Time", t5, 0, 5000, U_NULL);
	tester->DLog(60000, "Transmit Test Time", t6, 0, 5000, U_NULL);
	tester->DLog(70000, "ChargePump Test Time", t7, 0, 5000, U_NULL);
	tester->DLog(80000, "Modulation_Spectrum Test Time", t8, 0, 5000, U_NULL);
	tester->DLog(90000, "Total Test Time", t1+t2+t3+t4+t5+t6+t7+t8, 0, 5000, U_NULL);
}


extern "C" TESTAPP_API BOOL EndTest() 
{   // Executed when RunTest ends
	// VCC
	ovi->SetRelays  ( 4, 5, OVI_RELAY_OPEN, OVI_RELAY_OUTPUT);
	// Power Enable
	ovi->SetRelays  ( 4, 7, OVI_RELAY_OPEN, OVI_RELAY_OUTPUT);
	// TX I&Q
	ovi->SetRelays  (20, 5, OVI_RELAY_OPEN, OVI_RELAY_OUTPUT);
	ovi->SetRelays  (20, 6, OVI_RELAY_OPEN, OVI_RELAY_OUTPUT);
	ovi->SetRelays  (20, 7, OVI_RELAY_OPEN, OVI_RELAY_OUTPUT);
	ovi->SetRelays  (20, 8, OVI_RELAY_OPEN, OVI_RELAY_OUTPUT);

	awg->Stop       (16, AWG_DUAL_CHAN);
	dig->Stop       ( 6, DIG_DUAL_CHAN);
	rf->Init();
	rf->Init();		// Need two init's

	dutPowerOn	= false;

	tester->EnableCheckPoints(FALSE);

	return TRUE;
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
	delete tester;
}

