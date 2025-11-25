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

extern "C" TESTAPP_API void OutputPower() 
{   //Test Program Start 
    // Start writing your test program here.

	double			result, result3, srcLevel, linGain, gain, ampGain[50];
	char			tStr[200];
	int				i;
	int				tNum1;

//	RF16_PORT		srcPort, measPort;
	unsigned short	pot1, pot2;
	char		buffer[512];


//*******************************************************************************
//*																				*
//*																				*
//*    This test was written to collect P1dB using an external amplifier		*
//*																				*
//*																				*
//*******************************************************************************



//	ReadFreqFile();
	readFrequencies();

	PowerUp();
	if (abortTest)						// Power up failure
		return;

	tNum1 = 999;

	// Cal External Amp

	for ( i = 0; i < numFreqs; i++ )
		{
/*			srcLevel = -30.0;

//			Rf16SetSource( 5, srcLevel, cgFreq[i] );		// external gen direct
			rf16->Source(RF16_PORT4,srcLevel, cgFreq[i]);
			rf16->MeasureSetup(RF16_PORT3,srcLevel+20.0,cgFreq[i],RF16_3KHZ_BW,RF16_SCALAR);
			WaitmSec(100);
			result = rf16->Measure(RF16_PORT3);

			ampGain[i] = result - srcLevel;
*/
ampGain[i] = 0.0;
/*
			sprintf(tStr,"External Amp Gain @ %8.3f MHz", cgFreq[i]/1e6 );
			tester->DLog(tNum1++, tStr, ampGain[i], 5.0, 20.0, U_dBm);
*/
		}

	// Pout 1dB

///	FILE * fnum;

///	char 		*fname = "P1DB_DATA.txt";

///	strcpy(buffer,tester->GetFilePath(fname));
///	fnum = fopen(buffer,"w");

// breakpoint next line; re-cable module
		rf16->Source(RF16_PORT4,-100.0, 100e6);
	//	Rf16SetPort(MSB_TEST_SLOT,pinPortA,SOURCE,99e6);
		Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_SOURCE, RF16_R1_NONE, RF16_R2_NONE, 99e6);



Rf16ReadPots(MSB_TEST_SLOT, pinPortA,&pot1,&pot2);		// 40, 39


//pot1 = 38;
//pot2 = 38;

int p;


ovi->SetMeasure(SLOT2, VI_CHAN3, VI_MODE_VOLTAGE, VI_RANGE_AUTO);
ovi->Connect( SLOT2, VI_CHAN3, VI_REMOTE);

///for (p = 40; p > 34; p--)
///{
///	rf16->Source(RF16_PORT4,-100.0, 100e6);
///	pot1 = pot2 = p;
	Rf16SetPots(MSB_TEST_SLOT, pinPortA, pot1, pot2);

	tester->WaitmSec(1000);
	result3 = ovi->MeasureVoltage( SLOT2, VI_CHAN3);
//p = p;
		for ( i = 0; i < numFreqs; i++ )
		{

			srcLevel = -20.0;

//			Rf16SetSource( 5, srcLevel, cgFreq[i] );			// using external gen direct
			rf16->Source(RF16_PORT4,srcLevel, cgFreq[i]);

///			rf16->MeasureSetup(RF16_PORT3,srcLevel+20.0,cgFreq[i],RF16_3KHZ_BW,RF16_SCALAR);
			rf16->MeasureSetup(RF16_PORT3,srcLevel+5.0,cgFreq[i],RF16_3KHZ_BW,RF16_SCALAR);
			WaitmSec(100);
			result = rf16->Measure(RF16_PORT3);

			linGain = result - srcLevel;
			gain = linGain;

 			while ( (linGain - gain) < 1.0 )
			{
//				Rf16SetSource( 5, srcLevel, cgFreq[i] );
				rf16->Source(RF16_PORT4,srcLevel, cgFreq[i]);

///				rf16->MeasureSetup(RF16_PORT3,srcLevel+20.0,cgFreq[i],RF16_3KHZ_BW,RF16_SCALAR);
				rf16->MeasureSetup(RF16_PORT3,srcLevel+5.0,cgFreq[i],RF16_3KHZ_BW,RF16_SCALAR);
				WaitmSec(100);
				result = rf16->Measure(RF16_PORT3);

				gain = result - srcLevel;

				srcLevel = srcLevel + 1.0;
			}

result3 = ovi->MeasureVoltage( SLOT2, VI_CHAN3);

			sprintf(tStr,"Source Path P1dB Out @ %8.3f MHz, %8.3f,Amp Gain %8.3f dB, Pot 1 %d, Pot 2 %d, Cal V %8.3fV", cgFreq[i]/1e6, result, ampGain[i], pot1, pot2, result3 );
//			fprintf(fnum,"%s\n",tStr);
			tester->DLog(tNum1++, tStr, result, 5.0, 15.0, U_dBm);
		}
///}
///		fclose (fnum);	
		rf16->Source(RF16_PORT4,-100.0, 100e6);
	//	Rf16SetPort(MSB_TEST_SLOT,pinPortA,ISOLATION,99e6);
		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_SOURCE_ATTEN, RF16_R1_NONE, RF16_R2_NONE, 99e6);
		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 99e6);
		tester->WaitmSec(100);

/*

	// **************  Source ( Triquint ) Amp Bias Current Cal ****************

	Rf16SetPort(MSB_TEST_SLOT, pinPortA, SOURCE, 99e6);
	Rf16SetPots(MSB_TEST_SLOT, pinPortA, pot1, pot2);								// sets WCR and Stores in Reg

	ovi->SetMeasure(SLOT2, VI_CHAN3, VI_MODE_VOLTAGE, VI_RANGE_AUTO);
	ovi->Connect( SLOT2, VI_CHAN3, VI_REMOTE);
	tester->WaitmSec(10);
	result3 = ovi->MeasureVoltage( SLOT2, VI_CHAN3);

	while ( pot1 < 55 )
	{
		Rf16SetPots(MSB_TEST_SLOT,pinPortA,++pot1,pot2);
		tester->WaitmSec(10);
		result3 = ovi->MeasureVoltage( SLOT2, VI_CHAN3);
		if ( (result3 > 2.78) && (result3 < 2.85) )
			break;
		Rf16SetPots(MSB_TEST_SLOT,pinPortA,pot1,++pot2);
		tester->WaitmSec(10);
		result3 = ovi->MeasureVoltage( SLOT2, VI_CHAN3);
		if ( (result3 > 2.78) && (result3 < 2.85) )
			break;
	}

	Rf16SetPort(MSB_TEST_SLOT, pinPortA, ISOLATION, 99e6);

	Rf16ReadPots(MSB_TEST_SLOT, pinPortA,&pot1,&pot2);				// read stored pot vals

	sprintf(tStr,"Digipot 1");
	tester->DLog(tNum1++, tStr, pot1, 35, 50, U_NULL);

	sprintf(tStr,"Digipot 2");
	tester->DLog(tNum1++, tStr, pot2, 35, 50, U_NULL);

	sprintf(tStr,"Power Amplifier Monitor Voltage");
	tester->DLog(tNum1++, tStr, result3, 2.7, 2.9, U_V);

*/


}

