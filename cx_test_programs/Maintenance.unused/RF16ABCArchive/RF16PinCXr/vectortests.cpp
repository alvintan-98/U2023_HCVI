// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "Rf16PinCXr.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API void VectorTests() 
{   // S11 Tests
//{ TestScape Parameters Auto Generated
//} TestScape Parameters

// Start writing your test function here.

	double			result1;
	char			tStr[200];
	int				i;
	int				tNum;
	const char*		version;

	RF16_PORT		loPort;

	PowerUp();
	if (abortTest)													// Power up failure
		return;

	version = tester->GetGParmString("Version");					// get I2C Test Parameter ( Mode Variable ) from TestScape

	// Read in freq list and limits

	readFrequencies();

	tNum = 3000;

//	{RF16_VSWR,RF16_RLDB,RF16_REFL}RF16_RL_FORMAT
	float rl[2];
//	Rf16SetReflectionMeasureMode(RF16_MEASURE_RAW);
	float s11[100];

//		if ( !strcmp(version,"00") )
//			Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_SOURCE, RF16_R1_NONE, RF16_R2_NONE, 0.0);
//		else if ( !strcmp(version,"01") )
//			Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_SOURCE, RF16_R1_NONE, RF16_R2_NONE, 0.0);

//	loPort = RF16_PORT10;
	loPort = RF16_PORT14;

	rf16->IsolatePort(RF16_PORT2);									// Term Src B Input

	for ( i = 3; i < numFreqs; i++ )
	{
		// Source Input Impedance
		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_SOURCE, RF16_R1_NONE, RF16_R2_NONE, 0.0);

/******		rf16->MeasureReturnLossSetup(RF16_PORT4, -15.0, cgFreq[i]);
		WaitmSec(100);
		rf16->MeasureReturnLoss(RF16_PORT4, RF16_RLDB, rl);
		s11[i] = rl[0];
		result1 = rl[0];

		sprintf(tStr,"SRC A (J3) S11                                    @ %8.3f MHz", cgFreq[i]/1e6 );
		tester->DLog(tNum++, tStr, result1, -50, -10, U_dB);
******/
		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 0.0);

		// Port A ( J4 ) Input Impedance ( into Split/Pad Low Mixer )
		//Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_MEASURE, RF16_R1_SPLITTER, RF16_R2_PAD, 0.0);
		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_MEASURE, RF16_R1_PAD, RF16_R2_PAD, 0.0);
		rf16->MeasureReturnLossSetup(RF16_PORT3, -15.0, cgFreq[i]);
		WaitmSec(100);
		rf16->MeasureReturnLoss(RF16_PORT3, RF16_RLDB, rl);
		s11[i] = rl[0];
		result1 = rl[0];

		//sprintf(tStr,"Port A (J4) S11 ( Split/Pad Low Mixer ) @ %8.3f MHz", cgFreq[i]/1e6 );
		sprintf(tStr,"Port A (J4) S11 ( Pad/Pad Low Mixer ) @ %8.3f MHz", cgFreq[i]/1e6 );
		tester->DLog(tNum++, tStr, result1, -50, -10, U_dB);

		// Port B ( J1 ) Input Impedance ( into Split/Pad Low Mixer )
		//Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_MEASURE, RF16_R1_SPLITTER, RF16_R2_PAD, 0.0);
		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_MEASURE, RF16_R1_PAD, RF16_R2_PAD, 0.0);
		rf16->MeasureReturnLossSetup(RF16_PORT1, -15.0, cgFreq[i]);
		WaitmSec(100);
		rf16->MeasureReturnLoss(RF16_PORT1, RF16_RLDB, rl);
		s11[i] = rl[0];
		result1 = rl[0];

		//sprintf(tStr,"Port B (J1) S11 ( Split/Pad Low Mixer ) @ %8.3f MHz", cgFreq[i]/1e6 );
		sprintf(tStr,"Port B (J1) S11 ( Pad/Pad Low Mixer ) @ %8.3f MHz", cgFreq[i]/1e6 );
		tester->DLog(tNum++, tStr, result1, -50, -10, U_dB);
/******
		// LO ( J5 ) Input Impedance ( into Pad/Pad Low Mixer )
		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_MEASURE, RF16_R1_SPLITTER, RF16_R2_PAD, 0.0);

		rf16->MeasureReturnLossSetup(loPort, -15.0, cgFreq[i]);
		WaitmSec(100);
		rf16->MeasureReturnLoss(loPort, RF16_RLDB, rl);
		s11[i] = rl[0];
		result1 = rl[0];

		sprintf(tStr,"LO      (J5) S11 ( Pad/Pad Low Mixer ) @ %8.3f MHz", cgFreq[i]/1e6 );
		tester->DLog(tNum++, tStr, result1, -50, -10, U_dB);
	
		// LO ( J5 ) Input Impedance ( into Pad/Pad High Mixer )
		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_MEASURE, RF16_R1_SPLITTER, RF16_R2_PAD, 3000e6);

		rf16->MeasureReturnLossSetup(loPort, -15.0, cgFreq[i]);
		WaitmSec(100);
		rf16->MeasureReturnLoss(loPort, RF16_RLDB, rl);
		s11[i] = rl[0];
		result1 = rl[0];

		sprintf(tStr,"LO      (J5) S11 ( Pad/Pad High Mixer ) @ %8.3f MHz", cgFreq[i]/1e6 );
		tester->DLog(tNum++, tStr, result1, -50, -10, U_dB);
	*///////	
	}

	Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 0.0);
	Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 0.0);

	rf16->Source(RF16_PORT1,-100,99e6);
	rf16->Source(RF16_PORT2,-100,99e6);

		//Rf16SetReflectionMeasureMode(RF16_MEASURE_CAL);
}

