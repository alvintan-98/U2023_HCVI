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

//void DigipotCalibration(void);
//void SourceAttenuationCalibration(void);

extern "C" TESTAPP_API void DCTests() 
{   //Test Program Start 
	// Start writing your test program here.

	double			result1i, result2i, result3i, InitCur10v;
	double			result1v, result2v, result3v, result3vlast;
	char			tStr[200];
	int				tNum1;

	unsigned short	pot1, pot2;

	const char*		version;

#define			POT1 0
#define			POT2 1
#define			REG0 0
#define			REG1 1
	float			expectAtten = 20;
	float			level = -30.0;  //about 0 dB cal'ed
	double			freq = 1e9;
	unsigned short	pot1Data,pot2Data;
	float			zero;
	unsigned short	dpot1[2],dpot2[2];
	float			measuredAtten;
	double			result;


	tNum1 = 200;

	version = tester->GetGParmString("Version");						// get I2C Test Parameter from TestScape

	PowerUp();
	if (abortTest)														// Power up failure
		return;
	tester->WaitmSec(10);

	Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_SOURCE_ATTEN, RF16_R1_NONE, RF16_R2_NONE, 99e6);
	Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 99e6);
	tester->WaitmSec(100);

	// **************  Main Supplies Init State  *******************************

	tNum1 = 350;

	result1i = ovi->MeasureCurrent( SLOT2, VI_CHAN7);				
	result2i = ovi->MeasureCurrent( SLOT2, VI_CHAN6);
	result3i = ovi->MeasureCurrent( SLOT2, VI_CHAN5);

	result1v = ovi->MeasureVoltage( SLOT2, VI_CHAN7);				
	result2v = ovi->MeasureVoltage( SLOT2, VI_CHAN6);
	result3v = ovi->MeasureVoltage( SLOT2, VI_CHAN5);

	InitCur10v = (result3i+CH4_F_CUR);								// 10V Init State Current CH5 Meas + CH4 Forcing

	sprintf(tStr,"Measured Voltage +5.0V   Supply, Init State");
	tester->DLog(tNum1++, tStr, result1v, 4.9, 5.1, U_V);

	sprintf(tStr,"Measured Current +5.0V   Supply, Init State");
	tester->DLog(tNum1++, tStr, result1i, 0.015, 0.025, U_mA);

	sprintf(tStr,"Measured Voltage -7.0V    Supply, Init State");
	tester->DLog(tNum1++, tStr, result2v, -7.1, -6.9, U_V);

	sprintf(tStr,"Measured Current -7.0V    Supply, Init State");
	if ( !strcmp(version,"00") )
		tester->DLog(tNum1++, tStr, result2i, -0.025, -0.015, U_mA);
	else if ( !strcmp(version,"01")|| !strcmp(version,"02") || !strcmp(version,"12" ))
		tester->DLog(tNum1++, tStr, result2i, -0.013, -0.003, U_mA);

	sprintf(tStr,"Measured Voltage +10.0V Supply, Init State");
	tester->DLog(tNum1++, tStr, result3v, 9.9, 10.1, U_V);

	sprintf(tStr,"Measured Current +10.0V Supply, Init State");
	if ( !strcmp(version,"00") )
		//tester->DLog(tNum1++, tStr, InitCur10v, 0.158, 0.178, U_mA);
		tester->DLog(tNum1++, tStr, InitCur10v, 0.140, 0.160, U_mA);
	else if (!strcmp(version,"01"))
		tester->DLog(tNum1++, tStr, InitCur10v, 0.060, 0.080, U_mA);
	else if (!strcmp(version,"02")|| !strcmp(version,"12" )) 
		tester->DLog(tNum1++, tStr, InitCur10v, 0.080, 0.095, U_mA);  //added to support RF16C module typical I = 88mA
																	  // rer 10/13/06	

	//	tester->DLog(tNum1++, tStr, InitCur10v, 0.020, 0.030, U_mA);	//  Rev BA, no 301s
	//	tester->DLog(tNum1++, tStr, InitCur10v, 0.175, 0.200, U_mA);		// REV 4 LIMIT

	// **************  RF Amp Bias  *************************************************

	if ( !strcmp(version,"00") )
	{
		// A-Side

		tNum1 = 300;

		// A SRC ON
		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_SOURCE, RF16_R1_NONE, RF16_R2_NONE, 99e6);
		tester->WaitmSec(10);
		result1i = ovi->MeasureCurrent( SLOT2, VI_CHAN5);

		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 99e6);

		sprintf(tStr,"Measured Current +10.0V Supply, Source A ON");
		//tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, InitCur10v+0.017, InitCur10v+0.027 , U_mA);
		tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, 0.170, 0.190 , U_mA);
		// A Noise ON
		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_NOISE_ON, RF16_R1_NONE, RF16_R2_NONE, 99e6);
		tester->WaitmSec(10);
		result1i = ovi->MeasureCurrent( SLOT2, VI_CHAN5);
		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_NOISE_OFF, RF16_R1_NONE, RF16_R2_NONE, 99e6);

		sprintf(tStr,"Measured Current +10.0V Supply, Noise A ON");
		//tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, InitCur10v+0.052, InitCur10v+0.062, U_mA);
		tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, 0.210, 0.230, U_mA);
		// A Meas Pad/Thru ON, Low Freq
		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_MEASURE, RF16_R1_PAD, RF16_R2_PAD, 99e6);
		tester->WaitmSec(10);
		result1i = ovi->MeasureCurrent( SLOT2, VI_CHAN5);

		sprintf(tStr,"Measured Current +10.0V Supply, A Meas Pad/Thru, Low Freq");
		//tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, InitCur10v+0.108, InitCur10v+.118, U_mA);		
		tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, 0.265, 0.285, U_mA);
		// A Meas Pad/Amp ON, Low Freq
		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_MEASURE, RF16_R1_PAD, RF16_R2_AMP, 99e6);
		tester->WaitmSec(10);
		result1i = ovi->MeasureCurrent( SLOT2, VI_CHAN5);

		sprintf(tStr,"Measured Current +10.0V Supply, A Meas Pad/Amp, Low Freq");
		//tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, InitCur10v+.163, InitCur10v+.173, U_mA);
		tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, 0.320, 0.340, U_mA);
		// A Meas Amp/Thru ON, Low Freq
		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_MEASURE, RF16_R1_AMP, RF16_R2_PAD, 99e6);
		tester->WaitmSec(10);
		result1i = ovi->MeasureCurrent( SLOT2, VI_CHAN5);

		sprintf(tStr,"Measured Current +10.0V Supply, A Meas Amp/Thru, Low Freq");
		tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, 0.320, 0.340, U_mA);

		// A Meas Amp/Amp ON, Low Freq
		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_MEASURE, RF16_R1_AMP, RF16_R2_AMP, 99e6);
		tester->WaitmSec(10);
		result1i = ovi->MeasureCurrent( SLOT2, VI_CHAN5);

		sprintf(tStr,"Measured Current +10.0V Supply, A Meas Amp/Amp, Low Freq");
		//tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, InitCur10v+.219, InitCur10v+.239, U_mA);
		tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, 0.370, 0.390, U_mA);
		// A Meas Pad/Thru ON, High Freq
		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_MEASURE, RF16_R1_PAD, RF16_R2_PAD, 2999e6);
		tester->WaitmSec(10);
		result1i = ovi->MeasureCurrent( SLOT2, VI_CHAN5);

		sprintf(tStr,"Measured Current +10.0V Supply, A Meas Pad/Thru, High Freq");
		//tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, InitCur10v+0.163, InitCur10v+.173, U_mA);
		tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, 0.320, 0.340, U_mA);
		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 99e6);


		// B-Side

		tNum1 = 350;

		// B SRC ON
		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_SOURCE, RF16_R1_NONE, RF16_R2_NONE, 99e6);
		tester->WaitmSec(10);
		result1i = ovi->MeasureCurrent( SLOT2, VI_CHAN5);

		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 99e6);

		sprintf(tStr,"Measured Current +10.0V Supply, Source B ON");
		//tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, InitCur10v+0.017, InitCur10v+0.027 , U_mA);
		tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, 0.170, 0.190 , U_mA);
		// B Noise ON
		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_NOISE_ON, RF16_R1_NONE, RF16_R2_NONE, 99e6);
		tester->WaitmSec(10);
		result1i = ovi->MeasureCurrent( SLOT2, VI_CHAN5);

		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_NOISE_OFF, RF16_R1_NONE, RF16_R2_NONE, 99e6);

		sprintf(tStr,"Measured Current +10.0V Supply, Noise B ON");
		//tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, InitCur10v+0.052, InitCur10v+0.062, U_mA);
		tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, 0.210, 0.230, U_mA);
		// B Meas Pad/Thru ON, Low Freq
		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_MEASURE, RF16_R1_PAD, RF16_R2_PAD, 99e6);
		tester->WaitmSec(10);
		result1i = ovi->MeasureCurrent( SLOT2, VI_CHAN5);

		sprintf(tStr,"Measured Current +10.0V Supply, B Meas Pad/Thru, Low Freq");
		//tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, InitCur10v+0.108, InitCur10v+.118, U_mA);
		tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR,0.265, 0.285, U_mA);
		// B Meas Pad/Amp ON, Low Freq
		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_MEASURE, RF16_R1_PAD, RF16_R2_AMP, 99e6);
		tester->WaitmSec(10);
		result1i = ovi->MeasureCurrent( SLOT2, VI_CHAN5);

		sprintf(tStr,"Measured Current +10.0V Supply, B Meas Pad/Amp, Low Freq");
		//tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, InitCur10v+.163, InitCur10v+.173, U_mA);
		tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, 0.320, 0.340, U_mA);
		// B Meas Amp/Thru ON, Low Freq
		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_MEASURE, RF16_R1_AMP, RF16_R2_PAD, 99e6);
		tester->WaitmSec(10);
		result1i = ovi->MeasureCurrent( SLOT2, VI_CHAN5);

		sprintf(tStr,"Measured Current +10.0V Supply, B Meas Amp/Thru, Low Freq");
		//tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, InitCur10v+.163, InitCur10v+.173, U_mA);
		tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, 0.320,0.340, U_mA);
		// B Meas Amp/Amp ON, Low Freq
		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_MEASURE, RF16_R1_AMP, RF16_R2_AMP, 99e6);
		tester->WaitmSec(10);
		result1i = ovi->MeasureCurrent( SLOT2, VI_CHAN5);

		sprintf(tStr,"Measured Current +10.0V Supply, B Meas Amp/Amp, Low Freq");
		//tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, InitCur10v+.163, InitCur10v+.173, U_mA);
		tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, 0.370, 0.390, U_mA);
		// B Meas Pad/Thru ON, High Freq
		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_MEASURE, RF16_R1_PAD, RF16_R2_PAD, 2999e6);
		tester->WaitmSec(10);
		result1i = ovi->MeasureCurrent( SLOT2, VI_CHAN5);

		sprintf(tStr,"Measured Current +10.0V Supply, B Meas Pad/Thru, High Freq");

		//tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, InitCur10v+0.163, InitCur10v+.173, U_mA);
		tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, 0.320, 0.340, U_mA);
		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 99e6);
	}
	else if ( !strcmp(version,"01") || !strcmp(version,"02" ) || !strcmp(version,"12" ))
	{
		// A-Side

		tNum1 = 300;

		// A SRC ON
		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_SOURCE, RF16_R1_NONE, RF16_R2_NONE, 99e6);
		tester->WaitmSec(10);
		result1i = ovi->MeasureCurrent( SLOT2, VI_CHAN5);

		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_SOURCE_ATTEN, RF16_R1_NONE, RF16_R2_NONE, 99e6);
		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 99e6);
		tester->WaitmSec(100);

		sprintf(tStr,"Measured Current +10.0V Supply, Source A ON");
		if ( !strcmp(version,"01") )
			tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, 0.210, 0.240 , U_mA);  // REV BA, no 301s
		else if ( !strcmp(version,"02")|| !strcmp(version,"12" ) )
			tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, 0.230, 0.260 , U_mA);  //-02 module
        //tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, InitCur10v+0.155, InitCur10v+0.175 , U_mA);  // REV BA, no 301s
		// A Noise ON
		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_NOISE_ON, RF16_R1_NONE, RF16_R2_NONE, 99e6);
		tester->WaitmSec(10);
		result1i = ovi->MeasureCurrent( SLOT2, VI_CHAN5);

		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_NOISE_OFF, RF16_R1_NONE, RF16_R2_NONE, 99e6);

		sprintf(tStr,"Measured Current +10.0V Supply, Noise A ON");
		if ( !strcmp(version,"01") )
			tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, InitCur10v+0.060, InitCur10v+0.080, U_mA);  // REV BA, no 301s
		else if ( !strcmp(version,"02")|| !strcmp(version,"12" ) )
			tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, 0.135, 0.155, U_mA);  // added for -02 rer 10/13/06
		// A Meas Pad/Thru ON, Low Freq
		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_MEASURE, RF16_R1_PAD, RF16_R2_PAD, 99e6);
		tester->WaitmSec(10);
		result1i = ovi->MeasureCurrent( SLOT2, VI_CHAN5);

		sprintf(tStr,"Measured Current +10.0V Supply, A Meas Pad/Thru, Low Freq");
		if ( !strcmp(version,"01") )
			tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, InitCur10v+0.090, InitCur10v+.110, U_mA);		
		else if ( !strcmp(version,"02") || !strcmp(version,"12" ))
			tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, 0.165, 0.205, U_mA);// added for -02 rer 10/13/06

		// A Meas Pad/Amp ON, Low Freq
		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_MEASURE, RF16_R1_PAD, RF16_R2_AMP, 99e6);
		tester->WaitmSec(10);
		result1i = ovi->MeasureCurrent( SLOT2, VI_CHAN5);
		
		sprintf(tStr,"Measured Current +10.0V Supply, A Meas Pad/Amp, Low Freq");
		if ( !strcmp(version,"01") )
			tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, InitCur10v+.123, InitCur10v+.153, U_mA);
		else if ( !strcmp(version,"02")|| !strcmp(version,"12" ) )
			tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, 0.210, 0.240, U_mA);
		//		tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, InitCur10v+.145, InitCur10v+.165, U_mA);

		// A Meas Amp/Thru ON, Low Freq
		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_MEASURE, RF16_R1_AMP, RF16_R2_PAD, 99e6);
		tester->WaitmSec(10);
		result1i = ovi->MeasureCurrent( SLOT2, VI_CHAN5);
		sprintf(tStr,"Measured Current +10.0V Supply, A Meas Amp/Thru, Low Freq");
		if ( !strcmp(version,"01") )
			tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, InitCur10v+.123, InitCur10v+.153, U_mA);
		else if ( !strcmp(version,"02")|| !strcmp(version,"12" ) )
			tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, 0.210, 0.240, U_mA);
		//		tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, InitCur10v+.145, InitCur10v+.165, U_mA);

		// A Meas Amp/Amp ON, Low Freq
		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_MEASURE, RF16_R1_AMP, RF16_R2_AMP, 99e6);
		tester->WaitmSec(10);
		result1i = ovi->MeasureCurrent( SLOT2, VI_CHAN5);

		sprintf(tStr,"Measured Current +10.0V Supply, A Meas Amp/Amp, Low Freq");

		if ( !strcmp(version,"01") )
			tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, InitCur10v+.163, InitCur10v+.193, U_mA);
		else if ( !strcmp(version,"02")|| !strcmp(version,"12" ) )
			tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, 0.240, 0.280, U_mA);
		//		tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, InitCur10v+.200, InitCur10v+.225, U_mA);

		// A Meas Pad/Thru ON, High Freq
		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_MEASURE, RF16_R1_PAD, RF16_R2_PAD, 2999e6);
		tester->WaitmSec(10);
		result1i = ovi->MeasureCurrent( SLOT2, VI_CHAN5);

		sprintf(tStr,"Measured Current +10.0V Supply, A Meas Pad/Thru, High Freq");
		if ( !strcmp(version,"01") )
			tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, InitCur10v+0.145, InitCur10v+.165, U_mA);
		else if ( !strcmp(version,"02") || !strcmp(version,"12" ))
			tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, 0.210, 0.250, U_mA);

		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_SOURCE_ATTEN, RF16_R1_NONE, RF16_R2_NONE, 99e6);
		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 99e6);
		tester->WaitmSec(100);


		// B-Side

		tNum1 = 350;

		// B SRC ON
		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_SOURCE, RF16_R1_NONE, RF16_R2_NONE, 99e6);
		tester->WaitmSec(10);
		result1i = ovi->MeasureCurrent( SLOT2, VI_CHAN5);

		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_SOURCE_ATTEN, RF16_R1_NONE, RF16_R2_NONE, 99e6);
		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 99e6);
		tester->WaitmSec(100);

		sprintf(tStr,"Measured Current +10.0V Supply, Source B ON");
		if ( !strcmp(version,"01") )
			tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, 0.210, 0.240 , U_mA);  // REV BA, no 301s
		else if ( !strcmp(version,"02")|| !strcmp(version,"12" ) )
			tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, 0.230, 0.260 , U_mA);  //-02 module
		//tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, 0.210, 0.240 , U_mA);
		//tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, InitCur10v+0.155, InitCur10v+0.175 , U_mA);   // REV BA, no 301s

		// B Noise ON
		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_NOISE_ON, RF16_R1_NONE, RF16_R2_NONE, 99e6);
		tester->WaitmSec(10);
		result1i = ovi->MeasureCurrent( SLOT2, VI_CHAN5);

		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_NOISE_OFF, RF16_R1_NONE, RF16_R2_NONE, 99e6);

		sprintf(tStr,"Measured Current +10.0V Supply, Noise B ON");
		if ( !strcmp(version,"01") )
			tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, InitCur10v+0.060, InitCur10v+0.080 , U_mA);  // REV BA, no 301s
		else if ( !strcmp(version,"02")|| !strcmp(version,"12" ) )
			tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, 0.135, 0.155, U_mA);  // added for -02 rer 10/13/06
			//tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, InitCur10v+0.060, InitCur10v+0.080, U_mA);

		// B Meas Pad/Thru ON, Low Freq
		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_MEASURE, RF16_R1_PAD, RF16_R2_PAD, 99e6);
		tester->WaitmSec(10);
		result1i = ovi->MeasureCurrent( SLOT2, VI_CHAN5);

		sprintf(tStr,"Measured Current +10.0V Supply, B Meas Pad/Thru, Low Freq");
		if ( !strcmp(version,"01") )
			tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, InitCur10v+0.090, InitCur10v+.110, U_mA);		
		else if ( !strcmp(version,"02")|| !strcmp(version,"12" ) )
			tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, 0.165, 0.205, U_mA);// added for -02 rer 10/13/06

		// B Meas Pad/Amp ON, Low Freq
		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_MEASURE, RF16_R1_PAD, RF16_R2_AMP, 99e6);
		tester->WaitmSec(10);
		result1i = ovi->MeasureCurrent( SLOT2, VI_CHAN5);

		sprintf(tStr,"Measured Current +10.0V Supply, B Meas Pad/Amp, Low Freq");
		if ( !strcmp(version,"01") )
			tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, InitCur10v+.123, InitCur10v+.153, U_mA);
		else if ( !strcmp(version,"02") || !strcmp(version,"12" ))
			tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, 0.210, 0.240, U_mA);
		//		tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, InitCur10v+.145, InitCur10v+.165, U_mA);

		// B Meas Amp/Thru ON, Low Freq
		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_MEASURE, RF16_R1_AMP, RF16_R2_PAD, 99e6);
		tester->WaitmSec(10);
		result1i = ovi->MeasureCurrent( SLOT2, VI_CHAN5);

		sprintf(tStr,"Measured Current +10.0V Supply, B Meas Amp/Thru, Low Freq");
		
		if ( !strcmp(version,"01") )
			tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, InitCur10v+.123, InitCur10v+.153, U_mA);
		else if ( !strcmp(version,"02") || !strcmp(version,"12" ))
			tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, 0.210, 0.240, U_mA);
		//tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, InitCur10v+.123, InitCur10v+.153, U_mA);
		//		tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, InitCur10v+.145, InitCur10v+.165, U_mA);

		// B Meas Amp/Amp ON, Low Freq
		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_MEASURE, RF16_R1_AMP, RF16_R2_AMP, 99e6);
		tester->WaitmSec(10);
		result1i = ovi->MeasureCurrent( SLOT2, VI_CHAN5);

		sprintf(tStr,"Measured Current +10.0V Supply, B Meas Amp/Amp, Low Freq");
		
		if ( !strcmp(version,"01") )
			tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, InitCur10v+.163, InitCur10v+.193, U_mA);
		else if ( !strcmp(version,"02")|| !strcmp(version,"12" ) )
			tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, 0.240, 0.280, U_mA);
		//		tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, InitCur10v+.200, InitCur10v+.225, U_mA);

		// B Meas Pad/Thru ON, High Freq
		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_MEASURE, RF16_R1_PAD, RF16_R2_PAD, 2999e6);
		tester->WaitmSec(10);
		result1i = ovi->MeasureCurrent( SLOT2, VI_CHAN5);

		sprintf(tStr,"Measured Current +10.0V Supply, B Meas Pad/Thru, High Freq");
		if ( !strcmp(version,"01") )
			tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, InitCur10v+0.145, InitCur10v+.165, U_mA);
		else if ( !strcmp(version,"02")|| !strcmp(version,"12" ) )
			tester->DLog(tNum1++, tStr, result1i+CH4_F_CUR, 0.210, 0.250, U_mA);
		
		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_SOURCE_ATTEN, RF16_R1_NONE, RF16_R2_NONE, 99e6);
		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 99e6);
		tester->WaitmSec(100);
	}

}









