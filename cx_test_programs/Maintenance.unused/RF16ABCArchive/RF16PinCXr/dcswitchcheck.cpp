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

extern "C" TESTAPP_API void DCSwitchCheck() 
{   // Checks DC Control Pins
//{ TestScape Parameters Auto Generated
//} TestScape Parameters

// Start writing your test function here.

	char			tStr[200];
	int				tNum1,waitTime;

	const char*		version;

	double			cur[16],init_cur, delta_cur;


	PowerUp();
	if (abortTest)						// Power up failure
		return;
	version = tester->GetGParmString("Version");					// get I2C Test Parameter( Mode Variable )from TestScape

	tNum1 = 200;

	tester->WaitmSec(10);

	waitTime = 50;

	if ( !strcmp(version,"00") )
	{
		/*   // Problems with HMC344 Hittite switch (4way) Fix at Future date
		///ovi->SetVoltage( SLOT2, VI_CHAN6, -7.0, 0.050, -0.050, VI_RANGE_AUTO );
		ovi->SetVoltage( SLOT2, VI_CHAN6, -7.0, 0.050, -0.050, VI_RANGE_50MA );
		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_SOURCE, RF16_R1_NONE, RF16_R2_NONE, 99e6);	// to take out of SOURCE_ATTEN mode if previously set
		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_SOURCE, RF16_R1_NONE, RF16_R2_NONE, 99e6);

		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 99);
		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 99);
		tester->WaitmSec(waitTime);
		cur[0] = ovi->MeasureAverageCurrent(SLOT2,VI_CHAN6,1000);
		
		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_SOURCE, RF16_R1_NONE, RF16_R2_NONE, 99);
		tester->WaitmSec(waitTime);
		cur[1] = ovi->MeasureAverageCurrent(SLOT2,VI_CHAN6,1000);
		delta_cur = cur[1] - cur[0];

		sprintf(tStr,"Measured Current delta -7V, Source A (U14/U18)");
		tester->DLog(tNum1++, tStr, delta_cur, -100e-6, 100e-6, U_uA);

		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 99);

		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_NOISE_ON, RF16_R1_NONE, RF16_R2_NONE, 99);
		tester->WaitmSec(waitTime);
		cur[2] = ovi->MeasureAverageCurrent(SLOT2,VI_CHAN6,1000);
		delta_cur = cur[2] - cur[0];

		sprintf(tStr,"Measured Current delta -7V, Noise A (U19/U32)");
		tester->DLog(tNum1++, tStr, delta_cur, -100e-6, 100e-6, U_uA);

		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 99);

		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_SOURCE, RF16_R1_NONE, RF16_R2_NONE, 99);
		tester->WaitmSec(waitTime);
		cur[3] = ovi->MeasureAverageCurrent(SLOT2,VI_CHAN6,1000);
		delta_cur = cur[3] - cur[0];

		sprintf(tStr,"Measured Current delta -7V, Source B (U6)");
		tester->DLog(tNum1++, tStr, delta_cur, -100e-6, 100e-6, U_uA);
		
		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 99);

		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_MEASURE, RF16_R1_FWD, RF16_R2_PAD, 99);		
		tester->WaitmSec(waitTime);
		cur[4] = ovi->MeasureAverageCurrent(SLOT2,VI_CHAN6,1000);
		delta_cur = cur[4] - cur[0];

		sprintf(tStr,"Measured Current delta -7V, Measure B FWD/Pad/Low (U1/U15)");
		tester->DLog(tNum1++, tStr, delta_cur,-100e-6, 100e-6, U_uA);

		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 99);

		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_MEASURE, RF16_R1_REFL, RF16_R2_PAD, 99);
		tester->WaitmSec(waitTime);
		cur[5] = ovi->MeasureAverageCurrent(SLOT2,VI_CHAN6,1000);
		delta_cur = cur[5] - cur[0];
		//delta_cur = cur[5] - cur[4];
		//sprintf(tStr,"Measured Current delta -7V, Measure B REFL/None/Low (U1/U15)");
		sprintf(tStr,"Measured Current delta -7V, Measure B REFL/Pad/Low (U1)");
		tester->DLog(tNum1++, tStr, delta_cur,-100e-6, 100e-6, U_uA);

		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 99);

		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_MEASURE, RF16_R1_PAD, RF16_R2_PAD, 99);
		tester->WaitmSec(waitTime);
		cur[7] = ovi->MeasureAverageCurrent(SLOT2,VI_CHAN6,1000);
		delta_cur = cur[7] - cur[0];

		sprintf(tStr,"Measured Current delta -7V, Measure B Pad/Pad/Low (U7/U15)");
		tester->DLog(tNum1++, tStr, delta_cur,-100e-6, 100e-6, U_uA);

		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 99);

		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_MEASURE, RF16_R1_AMP, RF16_R2_PAD, 99);
		tester->WaitmSec(waitTime);
		cur[8] = ovi->MeasureAverageCurrent(SLOT2,VI_CHAN6,1000);
		delta_cur = cur[8] - cur[0];

		sprintf(tStr,"Measured Current delta -7V, Measure B Amp/Pad/Low (U1/U7/U15)");
		tester->DLog(tNum1++, tStr, delta_cur,-100e-6, 100e-6, U_uA);

		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 99);

		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_MEASURE, RF16_R1_FWD, RF16_R2_AMP, 99);
		tester->WaitmSec(waitTime);
		cur[9] = ovi->MeasureAverageCurrent(SLOT2,VI_CHAN6,1000);
		delta_cur = cur[9] - cur[0];

		sprintf(tStr,"Measured Current delta -7V, Measure B FWD/Amp/Low (U1/U9/U15/U16)");
		tester->DLog(tNum1++, tStr, delta_cur,-100e-6, 100e-6, U_uA);

		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 99);

		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_MEASURE, RF16_R1_FWD, RF16_R2_PAD, 3000e6);
		tester->WaitmSec(waitTime);
		cur[10] = ovi->MeasureAverageCurrent(SLOT2,VI_CHAN6,1000);
		delta_cur = cur[10] - cur[0];

		sprintf(tStr,"Measured Current delta -7V, Measure A FWD/Pad/High (U4/U10/U17/U23)");
		tester->DLog(tNum1++, tStr, delta_cur,-100e-6, 100e-6, U_uA);

		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 99);

		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_MEASURE, RF16_R1_FWD, RF16_R2_PAD, 99);		
		tester->WaitmSec(waitTime);
		cur[11] = ovi->MeasureAverageCurrent(SLOT2,VI_CHAN6,1000);
		delta_cur = cur[11] - cur[0];

		sprintf(tStr,"Measured Current delta -7V, Measure A FWD/Pad/Low (U23)");
		tester->DLog(tNum1++, tStr, delta_cur,-100e-6, 100e-6, U_uA);

		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 99);

		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_MEASURE, RF16_R1_REFL, RF16_R2_PAD, 99);
		tester->WaitmSec(waitTime);
		cur[12] = ovi->MeasureAverageCurrent(SLOT2,VI_CHAN6,1000);
		delta_cur = cur[12] - cur[0];
		//delta_cur = cur[12] - cur[11];

		sprintf(tStr,"Measured Current delta -7V, Measure A REFL/Pad/Low (U23)");
		tester->DLog(tNum1++, tStr, delta_cur,-100e-6, 100e-6, U_uA);

		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 99);

		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_MEASURE, RF16_R1_PAD, RF16_R2_PAD, 99);
		tester->WaitmSec(waitTime);
		cur[14] = ovi->MeasureAverageCurrent(SLOT2,VI_CHAN6,1000);
		delta_cur = cur[14] - cur[0];

		sprintf(tStr,"Measured Current delta -7V, Measure A Pad/Pad/Low (U15/U19)");
		tester->DLog(tNum1++, tStr, delta_cur,-100e-6, 100e-6, U_uA);

		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 99);

		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_MEASURE, RF16_R1_AMP, RF16_R2_PAD, 99);
		tester->WaitmSec(waitTime);
		cur[15] = ovi->MeasureAverageCurrent(SLOT2,VI_CHAN6,1000);
		delta_cur = cur[15] - cur[0];

		sprintf(tStr,"Measured Current delta -7V, Measure A Amp/Pad/Low (U19)");
		tester->DLog(tNum1++, tStr, delta_cur,-100e-6, 100e-6, U_uA);
*/
	}
	else if ( !strcmp(version,"01") || !strcmp(version,"02")|| !strcmp(version,"12" ))
	{
		ovi->SetVoltage( SLOT2, VI_CHAN6, -7.0, 0.050, -0.050, VI_RANGE_50MA );

//typedef enum {RF16_ISOLATION, RF16_MEASURE, RF16_SOURCE, RF16_SOURCE_ATTEN, RF16_NOISE_ON, RF16_NOISE_OFF}RF16_PORTMODE;
//typedef enum {RF16_R1_REFL, RF16_R1_SPLITTER, RF16_R1_PAD, RF16_R1_AMP, RF16_R1_FWD, RF16_R1_NONE} RF16_PORT_RANGE1;
//typedef enum {RF16_R2_PAD, RF16_R2_AMP, RF16_R2_NONE} RF16_PORT_RANGE2;

		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_SOURCE, RF16_R1_NONE, RF16_R2_NONE, 99e6);	// to take out of SOURCE_ATTEN mode if previously set
		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_SOURCE, RF16_R1_NONE, RF16_R2_NONE, 99e6);

		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 99);
		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 99);
		tester->WaitmSec(10);
		cur[0] = ovi->MeasureAverageCurrent(SLOT2,VI_CHAN6,1000);

		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_SOURCE, RF16_R1_NONE, RF16_R2_NONE, 99);
		tester->WaitmSec(10);
		cur[1] = ovi->MeasureAverageCurrent(SLOT2,VI_CHAN6,1000);
		delta_cur = cur[1] - cur[0];

		sprintf(tStr,"Measured Current delta -7V, Source A (U19/U25/U27)");
		tester->DLog(tNum1++, tStr, delta_cur, -100e-6, 100e-6, U_uA);

		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 99);

		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_NOISE_ON, RF16_R1_NONE, RF16_R2_NONE, 99);
		tester->WaitmSec(10);
		cur[2] = ovi->MeasureAverageCurrent(SLOT2,VI_CHAN6,1000);
		delta_cur = cur[2] - cur[0];

		sprintf(tStr,"Measured Current delta -7V, Noise A (U21/U27/U34)");
		tester->DLog(tNum1++, tStr, delta_cur, -100e-6, 100e-6, U_uA);

		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 99);

		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_SOURCE, RF16_R1_NONE, RF16_R2_NONE, 99);
		tester->WaitmSec(10);
		cur[3] = ovi->MeasureAverageCurrent(SLOT2,VI_CHAN6,1000);
		delta_cur = cur[3] - cur[0];

		sprintf(tStr,"Measured Current delta -7V, Source B (U8/U11)");
		tester->DLog(tNum1++, tStr, delta_cur, -100e-6, 100e-6, U_uA);
		
		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 99);

		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_MEASURE, RF16_R1_FWD, RF16_R2_NONE, 99);		
		tester->WaitmSec(10);
		cur[4] = ovi->MeasureAverageCurrent(SLOT2,VI_CHAN6,1000);
		delta_cur = cur[4] - cur[0];

		sprintf(tStr,"Measured Current delta -7V, Measure B FWD/None/Low (U2/U11/U21)");
		tester->DLog(tNum1++, tStr, delta_cur,-100e-6, 100e-6, U_uA);

		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 99);

		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_MEASURE, RF16_R1_REFL, RF16_R2_NONE, 99);
		tester->WaitmSec(10);
		cur[5] = ovi->MeasureAverageCurrent(SLOT2,VI_CHAN6,1000);
		delta_cur = cur[5] - cur[0];

		sprintf(tStr,"Measured Current delta -7V, Measure B REFL/None/Low (U1/U2/U11/U21)");
		tester->DLog(tNum1++, tStr, delta_cur,-100e-6, 100e-6, U_uA);

		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 99);

		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_MEASURE, RF16_R1_SPLITTER, RF16_R2_NONE, 99);
		tester->WaitmSec(10);
		cur[6] = ovi->MeasureAverageCurrent(SLOT2,VI_CHAN6,1000);
		delta_cur = cur[6] - cur[0];

		sprintf(tStr,"Measured Current delta -7V, Measure B Splitter/None/Low (U3/U11/U21)");
		tester->DLog(tNum1++, tStr, delta_cur,-100e-6, 100e-6, U_uA);

		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 99);

		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_MEASURE, RF16_R1_PAD, RF16_R2_NONE, 99);
		tester->WaitmSec(10);
		cur[7] = ovi->MeasureAverageCurrent(SLOT2,VI_CHAN6,1000);
		delta_cur = cur[7] - cur[0];

		sprintf(tStr,"Measured Current delta -7V, Measure B Pad/None/Low (U3/U12/U21)");
		tester->DLog(tNum1++, tStr, delta_cur,-100e-6, 100e-6, U_uA);

		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 99);

		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_MEASURE, RF16_R1_AMP, RF16_R2_NONE, 99);
		tester->WaitmSec(10);
		cur[8] = ovi->MeasureAverageCurrent(SLOT2,VI_CHAN6,1000);
		delta_cur = cur[8] - cur[0];

		sprintf(tStr,"Measured Current delta -7V, Measure B Amp/None/Low (U9/U11/U21)");
		tester->DLog(tNum1++, tStr, delta_cur,-100e-6, 100e-6, U_uA);

		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 99);

		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_MEASURE, RF16_R1_FWD, RF16_R2_AMP, 99);
		tester->WaitmSec(10);
		cur[9] = ovi->MeasureAverageCurrent(SLOT2,VI_CHAN6,1000);
		delta_cur = cur[9] - cur[0];

		sprintf(tStr,"Measured Current delta -7V, Measure B Fwd/Amp/Low (U2/U11/U21/U23/U30)");
		tester->DLog(tNum1++, tStr, delta_cur,-100e-6, 100e-6, U_uA);

		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 99);

		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_MEASURE, RF16_R1_FWD, RF16_R2_NONE, 3000e6);
		tester->WaitmSec(10);
		cur[10] = ovi->MeasureAverageCurrent(SLOT2,VI_CHAN6,1000);
		delta_cur = cur[10] - cur[0];

		sprintf(tStr,"Measured Current delta -7V, Measure A FWD/None/High (U2/U6/U15/U21/U24)");
		tester->DLog(tNum1++, tStr, delta_cur,-100e-6, 100e-6, U_uA);

		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 99);

//Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_SOURCE, RF16_R1_NONE, RF16_R2_NONE, 99);
		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 99);

		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_MEASURE, RF16_R1_FWD, RF16_R2_NONE, 99);		
		tester->WaitmSec(10);
		cur[11] = ovi->MeasureAverageCurrent(SLOT2,VI_CHAN6,1000);
		delta_cur = cur[11] - cur[0];

		sprintf(tStr,"Measured Current delta -7V, Measure A FWD/None/Low (U22/U27/U33)");
		tester->DLog(tNum1++, tStr, delta_cur,-100e-6, 100e-6, U_uA);

		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 99);

		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_MEASURE, RF16_R1_REFL, RF16_R2_NONE, 99);
		tester->WaitmSec(10);
		cur[12] = ovi->MeasureAverageCurrent(SLOT2,VI_CHAN6,1000);
		delta_cur = cur[12] - cur[0];

		sprintf(tStr,"Measured Current delta -7V, Measure A REFL/None/Low (U22/U27/U31/U33)");
		tester->DLog(tNum1++, tStr, delta_cur,-100e-6, 100e-6, U_uA);

		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 99);

		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_MEASURE, RF16_R1_SPLITTER, RF16_R2_NONE, 99);
		tester->WaitmSec(10);
		cur[13] = ovi->MeasureAverageCurrent(SLOT2,VI_CHAN6,1000);
		delta_cur = cur[13] - cur[0];

		sprintf(tStr,"Measured Current delta -7V, Measure A Splitter/None/Low (U22/U27/U35)");
		tester->DLog(tNum1++, tStr, delta_cur,-100e-6, 100e-6, U_uA);

		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 99);

		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_MEASURE, RF16_R1_PAD, RF16_R2_NONE, 99);
		tester->WaitmSec(10);
		cur[14] = ovi->MeasureAverageCurrent(SLOT2,VI_CHAN6,1000);
		delta_cur = cur[14] - cur[0];

		sprintf(tStr,"Measured Current delta -7V, Measure A Pad/None/Low (U22/U34/U35)");
		tester->DLog(tNum1++, tStr, delta_cur,-100e-6, 100e-6, U_uA);

		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 99);

		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_MEASURE, RF16_R1_AMP, RF16_R2_NONE, 99);
		tester->WaitmSec(10);
		cur[15] = ovi->MeasureAverageCurrent(SLOT2,VI_CHAN6,1000);
		delta_cur = cur[15] - cur[0];

		sprintf(tStr,"Measured Current delta -7V, Measure A Amp/None/Low (U22/U26/U27)");
		tester->DLog(tNum1++, tStr, delta_cur,-100e-6, 100e-6, U_uA);

	}
}

