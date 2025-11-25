// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "Rf16PinCXr.h"


//#include "C:\TestScape\AppsLib\MathUtilLib\mathConstants.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API void Noise() 
{   //Test Program Start 
    // Start writing your test program here.

	double			Phot, Pcold, freq;
	char			tStr[200];
	int				tNum;
	float			noise_pwr_watts;
	float waitTime = 100;
	//float waitTime = 50;
	const char*		version;
	PowerUp();
	if (abortTest)						// Power up failure
		return;
	tester->WaitmSec(10); 

	rf16->IsolatePort(RF16_PORT1);
	rf16->IsolatePort(RF16_PORT2);
	rf16->IsolatePort(RF16_PORT3);
	rf16->IsolatePort(RF16_PORT4);
	version = tester->GetGParmString("Version");						// get I2C Test Parameter from TestScape
	// VLADS CODE 01/24/05
	//Noise Tests for RF16 PIN
	//****************  B-side ************************************************************************
	tNum = 1000;
	freq = 1100.0e6;  // Changed freq from 1.6 to 1.1 GHz rer 04-16-07
	

	Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_NOISE_OFF, RF16_R1_NONE, RF16_R2_NONE, 0.0);
	WaitmSec(waitTime);
	
	rf16->MeasureSetupNoise(RF16_PORT1,freq);
	WaitmSec( waitTime ); 
	Pcold = rf16->MeasureNoisePower( RF16_PORT1 ); 

	Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_NOISE_ON, RF16_R1_NONE, RF16_R2_NONE, 0.0);

	WaitmSec(waitTime ); 
	Phot = rf16->MeasureNoisePower( RF16_PORT1 ); 

	noise_pwr_watts = 10*log10((Phot/Pcold-1)*13); // Should be about 18dB
	// ENR=(Phot/Pcold-1)*Fmsr/S21 (S21 ~ 1) Fmsr @ 1.0GHz 13 Typical

	sprintf(tStr,"Noise Source B On/Off"); 

	if ( !strcmp(version,"00") )
		tester->DLog(tNum++, tStr, noise_pwr_watts, 16.0, 25.0, U_dB);
	else if ( !strcmp(version,"01")|| !strcmp(version,"02") || !strcmp(version,"12" ))
		tester->DLog(tNum++, tStr, noise_pwr_watts, 15.5, 20.0, U_dB);

	//	****************  A-side ************************************************************************
	tNum = 1100;
	freq = 1100.0e6;  // Changed freq from 1.6 to 1.1 GHz rer 04-16-07

	Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_NOISE_OFF, RF16_R1_NONE, RF16_R2_NONE, 0.0);
	WaitmSec(waitTime);

	rf16->MeasureSetupNoise(RF16_PORT3,freq);
	WaitmSec( waitTime ); 
	Pcold = rf16->MeasureNoisePower( RF16_PORT3 ); 


	Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_NOISE_ON, RF16_R1_NONE, RF16_R2_NONE, 0.0);

	WaitmSec( waitTime ); 
	Phot = rf16->MeasureNoisePower( RF16_PORT3 ); 

	noise_pwr_watts = 10*log10((Phot/Pcold-1)*13); // Should be about 18dB
	// ENR=(Phot/Pcold-1)*Fmsr/S21 (S21 ~ 1) Fmsr @ 1.0GHz 13 Typical

	sprintf(tStr,"Noise Source A On/Off");
	if ( !strcmp(version,"00") )
		tester->DLog(tNum++, tStr, noise_pwr_watts, 16.0, 25.0, U_dB);
	else if ( !strcmp(version,"01") || !strcmp(version,"02")|| !strcmp(version,"12" ))
		tester->DLog(tNum++, tStr, noise_pwr_watts, 15.5, 20.0, U_dB);
	//tester->DLog(tNum++, tStr, noise_pwr_watts, 15.5, 20.0, U_dB);

	Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 0.0);
	Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 0.0);

	rf16->Source(RF16_PORT1,-100,99e6);
	rf16->Source(RF16_PORT3,-100,99e6);

}

