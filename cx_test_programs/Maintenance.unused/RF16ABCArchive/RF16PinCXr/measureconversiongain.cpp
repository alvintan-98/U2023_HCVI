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

extern "C" TESTAPP_API void MeasureConversionGain() 
{   //Test Program Start 
    // Start writing your test program here.

	double			result, loLevel;
	double			srcLevel[5][2];
	float			convGain[100],plotFreq[100];
	char			tStr[200];
	int				tNum;
	RF16_PORT		srcPort, loPort, measPort;
	int				i;
	char			modeStr[5][2][10];
	RF16_PORT_RANGE1 range1;
	RF16_PORT_RANGE2 range2;
	const char*		version;
	
	version = tester->GetGParmString("Version");						// get I2C Test Parameter from TestScape

	if ( !strcmp(version,"00") )
	{
		srcLevel[RF16_R1_REFL][RF16_R2_PAD] = -3;
		srcLevel[RF16_R1_SPLITTER][RF16_R2_PAD] = -10;
		srcLevel[RF16_R1_SPLITTER][RF16_R2_AMP] = -25;
		srcLevel[RF16_R1_PAD][RF16_R2_PAD] = -12;
		srcLevel[RF16_R1_PAD][RF16_R2_AMP] = -32;
		srcLevel[RF16_R1_AMP][RF16_R2_PAD] = -42;
		srcLevel[RF16_R1_AMP][RF16_R2_AMP] = -62;
		srcLevel[RF16_R1_FWD][RF16_R2_PAD] = 5;
		srcLevel[RF16_R1_FWD][RF16_R2_AMP] = 5;
		srcLevel[RF16_R1_REFL][RF16_R2_AMP] = -23;

		strcpy(modeStr[RF16_R1_REFL][RF16_R2_PAD],"REFL_PAD");
		strcpy(modeStr[RF16_R1_SPLITTER][RF16_R2_PAD],"SPLIT_PAD");
		strcpy(modeStr[RF16_R1_SPLITTER][RF16_R2_AMP],"SPLIT_AMP");
		strcpy(modeStr[RF16_R1_PAD][RF16_R2_PAD],"PAD_PAD");
		strcpy(modeStr[RF16_R1_PAD][RF16_R2_AMP],"PAD_AMP");
		strcpy(modeStr[RF16_R1_AMP][RF16_R2_PAD],"AMP_PAD");
		strcpy(modeStr[RF16_R1_AMP][RF16_R2_AMP],"AMP_AMP");
		strcpy(modeStr[RF16_R1_FWD][RF16_R2_PAD],"FWD_PAD");
		strcpy(modeStr[RF16_R1_FWD][RF16_R2_AMP],"FWD_AMP");
		strcpy(modeStr[RF16_R1_REFL][RF16_R2_AMP],"REFL_AMP");
	}
	else if ( !strcmp(version,"01") || !strcmp(version,"02")|| !strcmp(version,"12" ))
	{
/*		srcLevel[RF16_R1_REFL][RF16_R2_PAD] = 5;
		srcLevel[RF16_R1_REFL][RF16_R2_AMP] = -15;
		srcLevel[RF16_R1_SPLITTER][RF16_R2_PAD] = -17;
		srcLevel[RF16_R1_SPLITTER][RF16_R2_AMP] = -37;
		srcLevel[RF16_R1_PAD][RF16_R2_PAD] = -22;
		srcLevel[RF16_R1_PAD][RF16_R2_AMP] = -42;
		srcLevel[RF16_R1_AMP][RF16_R2_PAD] = -42;
		srcLevel[RF16_R1_AMP][RF16_R2_AMP] = -62;
		srcLevel[RF16_R1_FWD][RF16_R2_PAD] = 5;
		srcLevel[RF16_R1_FWD][RF16_R2_AMP] = -15;
*/
		srcLevel[RF16_R1_REFL][RF16_R2_PAD] = 5;			// same levels as Bench
		srcLevel[RF16_R1_REFL][RF16_R2_AMP] = -15;
		srcLevel[RF16_R1_SPLITTER][RF16_R2_PAD] = -5;
		srcLevel[RF16_R1_SPLITTER][RF16_R2_AMP] = -25;
		srcLevel[RF16_R1_PAD][RF16_R2_PAD] = -11;
		srcLevel[RF16_R1_PAD][RF16_R2_AMP] = -31;
		srcLevel[RF16_R1_AMP][RF16_R2_PAD] = -27;
		srcLevel[RF16_R1_AMP][RF16_R2_AMP] = -45;
//		srcLevel[RF16_R1_FWD][RF16_R2_PAD] = 5;
//		srcLevel[RF16_R1_FWD][RF16_R2_AMP] = -15;
		srcLevel[RF16_R1_FWD][RF16_R2_PAD] = -5;
		srcLevel[RF16_R1_FWD][RF16_R2_AMP] = -25;

		strcpy(modeStr[RF16_R1_REFL][RF16_R2_PAD],"REFL_PAD");
		strcpy(modeStr[RF16_R1_REFL][RF16_R2_AMP],"REFL_AMP");
		strcpy(modeStr[RF16_R1_SPLITTER][RF16_R2_PAD],"SPLIT_PAD");
		strcpy(modeStr[RF16_R1_SPLITTER][RF16_R2_AMP],"SPLIT_AMP");
		strcpy(modeStr[RF16_R1_PAD][RF16_R2_PAD],"PAD_PAD");
		strcpy(modeStr[RF16_R1_PAD][RF16_R2_AMP],"PAD_AMP");
		strcpy(modeStr[RF16_R1_AMP][RF16_R2_PAD],"AMP_PAD");
		strcpy(modeStr[RF16_R1_AMP][RF16_R2_AMP],"AMP_AMP");
		strcpy(modeStr[RF16_R1_FWD][RF16_R2_PAD],"FWD_PAD");
		strcpy(modeStr[RF16_R1_FWD][RF16_R2_AMP],"FWD_AMP");	
	}

	PowerUp();
	if (abortTest)						// Power up failure
		return;
	tester->WaitmSec(10);

//	loPort = RF16_PORT10;
	loPort = RF16_PORT14;
	loLevel = 0.0;
	if (!BGen)
	{
		loLevel = 6.0;  // +6dB for External Splitter
		rf16->IsolatePort(RF16_PORT13);  // when using Ext Splitter
	}

	srcPort = RF16_PORT3;
	measPort = RF16_PORT8;

	readFrequencies();														// Read in freq list and limits

	//  *************************************** Conversion Gain  **********************************************

	tNum = 1000;															// A Side

	srcPort = RF16_PORT3;
//
//if (graph)
//ClearGraphs();
//
	for (range1 = RF16_R1_REFL; range1 < RF16_R1_NONE; range1 = RF16_PORT_RANGE1(range1+1))
	{
		for (range2 = RF16_R2_PAD; range2 < RF16_R2_NONE; range2 = RF16_PORT_RANGE2(range2+1))
		{
			if (range1 == RF16_R1_SPLITTER && (!strcmp(version,"00")))	
			{
				//old port, no splitter
				continue;
			}

			if ( range1 == RF16_R1_FWD && newFWDTest )				// new FWD path test
			{
				if ( BGen )
					rf16->ConnectSource(RF16_SOURCEB,loPort);		// use Even B Gen for Port10
				else
				{
					rf16->IsolatePort(loPort);						// term Port10
					loPort = RF16_PORT13;							// use Port13
				}

				srcPort = RF16_PORT4;
				rf16->IsolatePort(RF16_PORT3);

				Rf16SetPort(MSB_TEST_SLOT,pinPortA,RF16_SOURCE,range1,range2,0);
			}

			if ( range2 == RF16_R2_AMP && range1 != RF16_R1_SPLITTER )
			{
				// only need to test range2 AMP w/range1 Splitter
				continue;
			}

								

			for ( i = 0; i < numFreqs; i++ )
			{
				if ( (range1 == RF16_R1_FWD && i < 3) || (range1 == RF16_R1_REFL && i <3)) 
				{
				i = 3; // Start REFL or FWD at 100 MHz
				}
///				rf16->Source(loPort,loLevel,cgFreq[i]+1.101e6);
				rf16->Source(loPort,loLevel,cgFreq[i]+1.0e6);

				rf16->Source(srcPort,srcLevel[range1][range2],cgFreq[i]);
				
				Rf16SetPort(MSB_TEST_SLOT,pinPortA,RF16_MEASURE,range1,range2,cgFreq[i]);

///				rf16->MeasureSetup(measPort,-25.0,1.101e6,RF16_3KHZ_BW,RF16_SCALAR);
				rf16->MeasureSetup(measPort,-20.0,1.0e6,RF16_3KHZ_BW,RF16_SCALAR);
	
				WaitmSec(100);
				result = rf16->Measure(measPort); 
				
				convGain[i] = result;					
				
				if ( cgFreq[i] < 2000e6 )
					sprintf(tStr,"Measured IF, A, Low Freq, %8.3f MHz @ %3.1f dBm, %s Path", cgFreq[i]/1e6, srcLevel[range1][range2], modeStr[range1][range2] );
				else
					sprintf(tStr,"Measured IF, A, High Freq, %8.3f MHz @ %3.1f dBm, %s Path", cgFreq[i]/1e6, srcLevel[range1][range2],modeStr[range1][range2] );

				tester->DLog(tNum++, tStr, convGain[i], cgLimit[range1][range2][LOWLIM][i], cgLimit[range1][range2][HIGHLIM][i], U_dB);
			}

/*			if (graph)
			{
				sprintf(tStr,"Conversion Gain A %s", modeStr[range1][range2]  );

				MakeGraph (convGain, numFreqs, tStr);
				OverlayGraph (cgLimit[range1][range2][LOWLIM], numFreqs, tStr);
				OverlayGraph (cgLimit[range1][range2][HIGHLIM], numFreqs, tStr);
			}
*/
		}
	}

	Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_SOURCE_ATTEN, RF16_R1_NONE, RF16_R2_NONE, 99e6);
	Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, cgFreq[i]);
	tester->WaitmSec(100);

rf16->ConnectSource(RF16_SOURCEA,loPort);

if ( !BGen )
{
	rf16->IsolatePort(loPort);  // term Port13
//	loPort = RF16_PORT10;		// use Port10
	loPort = RF16_PORT14;
}
srcPort = RF16_PORT3;
Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 0);
	

	tNum = 2000;														// B Side

	srcPort = RF16_PORT1;

	for (range1 = RF16_R1_REFL; range1 < RF16_R1_NONE; range1 = RF16_PORT_RANGE1(range1+1))
	{
		for (range2 = RF16_R2_PAD; range2 < RF16_R2_NONE; range2 = RF16_PORT_RANGE2(range2+1))
		{
			if (range1 == RF16_R1_SPLITTER && (!strcmp(version,"00")))	
			{
				//old port don't have splitter
				continue;
			}

			if ( range1 == RF16_R1_FWD && newFWDTest )
			{
				if ( BGen )
                    rf16->ConnectSource(RF16_SOURCEB,loPort);		// use Even B Gen for Port10
				else
				{
					rf16->IsolatePort(loPort);  // term Port10
					loPort = RF16_PORT13;		// use Port13
				}

				///srcPort = RF16_PORT2;
				 srcPort = RF16_PORT4;  // can't source on Port2, use Port10 as LO - 2/10 same mod
				 rf16->IsolatePort(RF16_PORT2); // term Port2 for combiner
				rf16->IsolatePort(RF16_PORT1);

				Rf16SetPort(MSB_TEST_SLOT,pinPortB,RF16_SOURCE,range1,range2,0);
			}

			if ( range2 == RF16_R2_AMP && range1 != RF16_R1_SPLITTER )
			{
				// only need to test range2 AMP w/range1 Splitter
				continue;
			}

			for ( i = 0; i < numFreqs; i++ )
			{
				if ( (range1 == RF16_R1_FWD && i < 3) || (range1 == RF16_R1_REFL && i <3)) 
				{
				i = 3; // Start REFL or FWD at 100 MHz
				}
///				rf16->Source(loPort,loLevel,cgFreq[i]+1.101e6);
				rf16->Source(loPort,loLevel,cgFreq[i]+1.0e6);

				rf16->Source(srcPort,srcLevel[range1][range2],cgFreq[i]);
				
				Rf16SetPort(MSB_TEST_SLOT,pinPortB,RF16_MEASURE,range1,range2,cgFreq[i]);

///				rf16->MeasureSetup(measPort,-25.0,1.101e6,RF16_3KHZ_BW,RF16_SCALAR);
				rf16->MeasureSetup(measPort,-20.0,1.0e6,RF16_3KHZ_BW,RF16_SCALAR);
				WaitmSec(100);
				result = rf16->Measure(measPort);
		
				convGain[i] = result;					
		
				if ( cgFreq[i] < 2000e6 )
					sprintf(tStr,"Measured IF, B, Low Freq, %8.3f MHz @ %3.1f dBm, %s Path", cgFreq[i]/1e6, srcLevel[range1][range2],modeStr[range1][range2] );
				else
					sprintf(tStr,"Measured IF, B, High Freq, %8.3f MHz @ %3.1f dBm, %s Path", cgFreq[i]/1e6, srcLevel[range1][range2],modeStr[range1][range2] );

				tester->DLog(tNum++, tStr, convGain[i], cgLimit[range1][range2][LOWLIM][i], cgLimit[range1][range2][HIGHLIM][i], U_dB);
			}


/*			if (graph)
			{
				sprintf(tStr,"Conversion Gain B %s", modeStr[range1][range2]  );

				MakeGraph (convGain, numFreqs, tStr);
				OverlayGraph (cgLimit[range1][range2][LOWLIM], numFreqs, tStr);
				OverlayGraph (cgLimit[range1][range2][HIGHLIM], numFreqs, tStr);
			}
*/
		}
	}

	rf16->MeasureSetup(measPort,0,99e6,RF16_3KHZ_BW,RF16_SCALAR);

	Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_SOURCE_ATTEN, RF16_R1_NONE, RF16_R2_NONE, 99e6);
	Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, cgFreq[i]);
	tester->WaitmSec(100);

	rf16->Source(RF16_PORT1,-100,99e6);
	rf16->Source(RF16_PORT2,-100,99e6);

}



