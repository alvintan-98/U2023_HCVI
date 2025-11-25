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

extern "C" TESTAPP_API void SourceTests() 
{   //Test Program Start 
    // Start writing your test program here.

	double			result,srcLevel; //, noiseOff, noiseOn;
	float			gainA[100], gainB[100];
	char			tStr[200];
	int				i;
	int				tNum;
	RF16_PORT		srcPort, measPort;


	PowerUp();
	if (abortTest)						// Power up failure
		return;
	tester->WaitmSec(10);

// ************************************  A and B Source Paths  *******************************************

	tNum = 400;

	readFrequencies();												// Read in freq list and limits
																	
	srcPort = RF16_PORT4;													
	srcLevel = -20.0;

	measPort = RF16_PORT3;

	rf16->IsolatePort(RF16_PORT2);									// Term Src B Input
		
	for ( i = 0; i < numFreqs; i++ )
	{
		rf16->Source(srcPort,srcLevel, cgFreq[i]);
																	// A Side Source Mode
		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_SOURCE, RF16_R1_NONE, RF16_R2_NONE, 0.0);

		rf16->MeasureSetup(measPort,srcLevel+7.0,cgFreq[i],RF16_3KHZ_BW,RF16_SCALAR);
		WaitmSec(100);
		result = rf16->Measure(measPort);

		gainA[i] = result-srcLevel;					

		sprintf(tStr,"Measured Gain, SRC A,  %8.3f MHz",cgFreq[i]/1e6);
		tester->DLog(tNum++, tStr, gainA[i], cgLimit[RF16_R1_NONE][0][LOWLIM][i], cgLimit[RF16_R1_NONE][0][HIGHLIM][i], U_dB);
	}

	for ( i = 4; i < numFreqs; i++ )  //Skip 1,10,50,100 MHz (P1dB System spec is +10dBm min >150MHz derating to 0.06dB/MHz < 150MHz)
	{
		rf16->Source(srcPort,11.0-gainA[i], cgFreq[i]);

		rf16->MeasureSetup(measPort,11.0+2.0,cgFreq[i],RF16_3KHZ_BW,RF16_SCALAR);
		WaitmSec(100);
		result = rf16->Measure(measPort);

		sprintf(tStr,"Measured +11dBm Output Power, SRC A,  %8.3f MHz",cgFreq[i]/1e6);
		tester->DLog(tNum++, tStr, result, 10.0, 12.0, U_dB);
	}

		rf16->Source(srcPort,-100, 99e6);

		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 0.0);
		tester->WaitmSec(100);


	tNum = 500;

	srcPort = RF16_PORT2;
	measPort = RF16_PORT1;

	rf16->IsolatePort(RF16_PORT4);									// Term Input

	for ( i = 0; i < numFreqs; i++ )
	{
		rf16->Source(srcPort, srcLevel, cgFreq[i]);
																	// B Side Source Mode
		Rf16SetPort(MSB_TEST_SLOT,pinPortB,RF16_SOURCE,RF16_R1_NONE, RF16_R2_NONE,0.0);			

		rf16->MeasureSetup(measPort,srcLevel+7.0,cgFreq[i],RF16_3KHZ_BW,RF16_SCALAR);
		WaitmSec(100);
		result = rf16->Measure(measPort);

		gainB[i] = result-srcLevel;					

		sprintf(tStr,"Measured Gain, SRC B,  %8.3f MHz",cgFreq[i]/1e6);
		tester->DLog(tNum++, tStr, gainB[i], cgLimit[RF16_R1_NONE][0][LOWLIM][i], cgLimit[RF16_R1_NONE][0][HIGHLIM][i], U_dB);
	}

	for ( i = 4; i < numFreqs; i++ )  //Skip 1,10,50,100 MHz (P1dB System spec is +10dBm min >150MHz derating to 0.06dB/MHz < 150MHz)
	{
		rf16->Source(srcPort,11.0-gainB[i], cgFreq[i]);
		
		rf16->MeasureSetup(measPort,11.0+2.0,cgFreq[i],RF16_3KHZ_BW,RF16_SCALAR);
		WaitmSec(100);
		result = rf16->Measure(measPort);

		sprintf(tStr,"Measured +11dBm Output Power, SRC B,  %8.3f MHz",cgFreq[i]/1e6);
		tester->DLog(tNum++, tStr, result, 10.0, 12.0, U_dB);
	}

	rf16->Source(srcPort,-100, 99e6);

	rf16->MeasureSetup(RF16_PORT4,0,100e6,RF16_3KHZ_BW,RF16_SCALAR);
	rf16->MeasureSetup(RF16_PORT3,0,100e6,RF16_3KHZ_BW,RF16_SCALAR);
	
	Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_SOURCE_ATTEN, RF16_R1_NONE, RF16_R2_NONE, 99e6);
	Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 0.0);
	tester->WaitmSec(100);


/*	if ( graph )
	{
		ClearGraphs();

		MakeGraph (gainA, numFreqs, "Gain A");
		OverlayGraph (cgLimit[RF16_R1_NONE][0][LOWLIM], numFreqs, "Gain A");
		OverlayGraph (cgLimit[RF16_R1_NONE][0][HIGHLIM], numFreqs, "Gain A");

		MakeGraph (gainB, numFreqs, "Gain B");
		OverlayGraph (cgLimit[RF16_R1_NONE][0][LOWLIM], numFreqs, "Gain B");
		OverlayGraph (cgLimit[RF16_R1_NONE][0][HIGHLIM], numFreqs, "Gain B");
	}
*/
}

