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

extern "C" TESTAPP_API void IFSweep() 
{   //Test Program Start 
    // Start writing your test program here.

	double			result, loLevel;
	double			srcLevel[8] = {-3,-12,-32,-42,-62,5,5,-23 };
	float			convGain[100];
	char			tStr[200];
	int				tNum;
	RF16_PORT		srcPort, loPort, measPort;
	int				i;
	char			modeStr[5][2][8];
	strcpy(modeStr[RF16_R1_REFL][RF16_R2_PAD],"REFL_PAD");
	strcpy(modeStr[RF16_R1_PAD][RF16_R2_PAD],"PAD_PAD");
	strcpy(modeStr[RF16_R1_PAD][RF16_R2_AMP],"PAD_AMP");
	strcpy(modeStr[RF16_R1_AMP][RF16_R2_PAD],"AMP_PAD");
	strcpy(modeStr[RF16_R1_AMP][RF16_R2_AMP],"AMP_AMP");
	strcpy(modeStr[RF16_R1_FWD][RF16_R2_PAD],"FWD_PAD");
	strcpy(modeStr[RF16_R1_FWD][RF16_R2_AMP],"FWD_AMP");
	strcpy(modeStr[RF16_R1_REFL][RF16_R2_AMP],"REFL_AMP");

	const char*		version;

	PowerUp();
	if (abortTest)														// Power up failure
		return;
	tester->WaitmSec(10);

	readIFFrequencies();												// Read in IF freq list and limits

	//  *************************************** Sweep IF Path  **********************************************

	tNum = 900;	
	
	version = tester->GetGParmString("Version");						// get I2C Test Parameter from TestScape

	// A Side
	
//	loPort = RF16_PORT10;
	loPort = RF16_PORT14;
	loLevel = 0.0;

	measPort = RF16_PORT8;
	srcPort = RF16_PORT3;

	for ( i = 0; i < numFreqs; i++ )
	{
		rf16->Source(loPort,loLevel,1000e6+ifFreq[i]);
		if ( !strcmp(version,"00") )
			rf16->Source(srcPort,-30.0,1000e6);
		else if ( !strcmp(version,"01") || !strcmp(version,"02")|| !strcmp(version,"12" ))
			rf16->Source(srcPort,-26.0,1000e6);
//			rf16->Source(srcPort,-36.0,1000e6);
				
		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_MEASURE, RF16_R1_PAD, RF16_R2_AMP, 1000e6);

///		rf16->WriteRegister(101,0x40,0x0);						// clear MSB relays
///	  	rf16->WriteRegister(101,0x41,0x0);
///	    Rf16ConnectMSBInput(101,RF16_MSB_IN4);					// MUT IF to Port 8 IF Input
///		Rf16ConnectMSBOutput(101,RF16_IFA);						// MSB IF A to Port 9

		rf16->MeasureSetup(measPort,-50.0,ifFreq[i],RF16_3KHZ_BW,RF16_SCALAR);
		WaitmSec(100);
		result = rf16->Measure(measPort);
	
		convGain[i] = result;					
	
		sprintf(tStr,"Measured IF, A, Low Freq, IF @ %8.3f MHz, %s Path", ifFreq[i]/1e6,modeStr[3] );

		tester->DLog(tNum++, tStr, convGain[i], ifLimit[RF16_R1_PAD][RF16_R2_AMP][LOWLIM][i], ifLimit[RF16_R1_PAD][RF16_R2_AMP][HIGHLIM][i], U_dB);
	}

	rf16->MeasureSetup(RF16_PORT9,0,99e6,RF16_3KHZ_BW,RF16_SCALAR);

	Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_SOURCE_ATTEN, RF16_R1_NONE, RF16_R2_NONE, 99e6);
	Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 99e6);
	tester->WaitmSec(100);

	rf16->Source(RF16_PORT1,-100.0,99e6);
	rf16->Source(RF16_PORT2,-100.0,99e6);

//	rf16->WriteRegister(101,0x40,0x0);						
//	rf16->WriteRegister(101,0x41,0x0);
//	Rf16ConnectMSBInput(101,RF16_MSB_IN_NONE);					
//	Rf16ConnectMSBOutput(101,RF16_NONE);
	

/*	  if ( graph )
	  {
	  	ClearGraphs();

	 	MakeGraph (convGain, numFreqs, "IF Sweep");
		OverlayGraph (ifLimit[RF16_R1_AMP][RF16_R2_PAD][LOWLIM], numFreqs, "IF Sweep");
		OverlayGraph (ifLimit[RF16_R1_AMP][RF16_R2_PAD][HIGHLIM], numFreqs, "IF Sweep");
	  }
*/
}

