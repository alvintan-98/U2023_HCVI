#include <UnisonDiag.h>

#include "RF32.h"

#include "GpibIDriver.h"

#include "DiagCommonSupport.h"    //New include files from Jim/Aaren

#include "TesterApi.h"
#include "StiUnits.h"
#include <iostream>
#include <iomanip>
using namespace std;
/*
const BoolS BS(bool v = true) { BoolS s(v); return s; }
const FloatS FS(double v = 1.0) { FloatS s(v); return s; }
const UnsignedS US(unsigned int v = 1) { UnsignedS s(v); return s; }
const StringS SS(const char* v = "command") { StringS s(v); return s; }
const FloatS1D FS1D(double v1 = 1.1, double v2 = 2.2) { FloatS1D s1d(2); s1d[0] = v1; s1d[1] = v2; return s1d; }
const FloatM FM(double v1 = 1.0) { FloatM m; m[SITE_1] = v1; return m; }
const UnsignedM UM(unsigned int v1 = 1) { UnsignedM m; m[SITE_1] = v1; return m; }
const FloatM1D FM1D(double d11 = 1.0, double d12 = 2.0) { FloatM1D m1d(2); m1d[SITE_1][0] = d11; m1d[SITE_1][1] = d12; return m1d; }
const UnsignedM1D UM1D(unsigned u11 = 1, unsigned u12 = 2) { UnsignedM1D m1d(2); m1d[SITE_1][0] = u11; m1d[SITE_1][1] = u12; return m1d; }
const FloatM2D FM2D(double d111 = 1.0, double d112 = 2.0, double d121 = 3.0, double d122 = 4.0) { FloatM2D fm2d(2, 2); fm2d[SITE_1][0][0] = d111; fm2d[SITE_1][0][1] = d112; fm2d[SITE_1][1][0] = d121; fm2d[SITE_1][1][1] = d122; return fm2d; }
*/


BoolS ContinueMessagePrompt(StringS OperatorString, BoolS NoNeedToPromptUser, BoolS& PreviousQuit)
{
	StringS 	MyReturnString;
	BoolS 		ContinueStatus = true;

	if(PreviousQuit)    /// NO NEED to Ask again if already quit
	{
		ContinueStatus = false;
		return ContinueStatus;
	}

	if (NoNeedToPromptUser)
	{
		ContinueStatus = true;
		return ContinueStatus;
	}

	IO.Flush(IO.Stdout);
	IO.Flush(IO.Stdin);

	DLOG.Text("\n");
	DLOG.Text(OperatorString);

	IO.Flush(IO.Stdout);
	
	IO.Scan(IO.Stdin, "%s",MyReturnString);
	
	if(MyReturnString == "q" || MyReturnString == "Q")
	{
		IO.Print(IO.Stdout, "Program Quit by Operator");
		ContinueStatus = false;
		PreviousQuit = true;
	}

	IO.Flush(IO.Stdout);
	IO.Flush(IO.Stdin);
	
	return ContinueStatus;
}


double * readSRCFrequencies(int numCWFreqs, double startFreq, double stepFreq, double firstStepFreq,double  * cwFreq)
{
	static double tempFreq;
	int	i;

	for (i = 0; i < numCWFreqs; ++i)    // Build cwFreq list
	{		
		if (i == 0)
		{
			tempFreq = startFreq;   
			cwFreq[i] = tempFreq;
		}	
		//else if (i ==1) 
		//{
		//tempFreq= tempFreq + firstStepFreq;
		// cwFreq[i] = tempFreq;
		// }
		else
			tempFreq= tempFreq + stepFreq;

		cwFreq[i] = tempFreq;         
	}
	cout << "readSRCFrequencies should be converted to Globals::ReadSrcFreqs()" << endl;
    return  cwFreq;
}

/***********************************************
void RF_ModTest_Reset_RFTester()
{
	if(0)
		cout << "Resetting RXRACK RF Instrument" << endl;
	TIME.Wait(0.0);
	Rf16BoardInit(228);
	Rf16BoardInit(229);
	Rf16Source(RF16_PORT1, -100.0, 100e3);
	Rf16Source(RF16_PORT2, -100.0, 100e3);
	Rf16Source(RF16_PORT3, -100.0, 100e3);
	Rf16Source(RF16_PORT4, -100.0, 100e3);
	Rf16Source(RF16_PORT5, -100.0, 100e3);
	Rf16Source(RF16_PORT6, -100.0, 100e3);
	Rf16Source(RF16_PORT7, -100.0, 100e3);
	Rf16Source(RF16_PORT8, -100.0, 100e3);
	Rf16Source(RF16_PORT9, -100.0, 100e3);
	Rf16Source(RF16_PORT10, -100.0, 100e3);
	Rf16Source(RF16_PORT11, -100.0, 100e3);
	Rf16Source(RF16_PORT12, -100.0, 100e3);
	Rf16Source(RF16_PORT13, -100.0, 100e3);
	Rf16Source(RF16_PORT14, -100.0, 100e3);
	Rf16Source(RF16_PORT15, -100.0, 100e3);
	Rf16Source(RF16_PORT16, -100.0, 100e3);
	TIME.Wait(200.0msec);

	//Rf16AllBoardInit(1);

	return;
}
************************************************/

void RF_ModTest_Reset_RF32Tester()
{
  // HMB skip for now until we have a fix for the crash
#if 0
printf("in RF_ModTest_Reset_RF32Tester()\n");
int numBricks = RFDIAG.GetNumBricks();
printf("numBricks = %d\n", numBricks);
  for ( int brickNum = 1; brickNum <= RFDIAG.GetNumBricks(); brickNum++)
        {
        printf ("brick %d input A\n", brickNum);
            // set input A and B of Mux A source to low power level - this will set all possible generator options
            RFDIAG.SetSourceMux( brickNum, 1, 10e6, -120.0, RF_MUX_INPUT_B);
            TIME.Wait(200.0msec);
          printf ("brick %d input B\n", brickNum);
          RFDIAG.SetSourceMux( brickNum, 1, 10e6, -120.0, RF_MUX_INPUT_A);
            TIME.Wait(200.0msec);
        }
        
printf("\n\nleaving RF_ModTest_Reset_RF32Tester()\n");
#endif
	return;
}


void IFMatrixDebug(UnsignedS in, UnsignedS out, BoolS gain, UnsignedS port, UnsignedS portOff)
{
  RFDIAG.SetDebug(RF_DEBUG_REGISTERS);
  //RFDIAG.DisconnectIFMatrixOutput (3, out);
  RFDIAG.SetIFMatrix(4, in, out, gain, port);
  RFDIAG.SetDebug(RF_DEBUG_OFF);
}
/*
void SyntaxDiag()
{
  // debug
  RFDIAG.SetDebug(RF_DEBUG_OFF);
  RFDIAG.SetDebug(RF_DEBUG_ON);
  RFDIAG.SetDebug(RF_DEBUG_REGISTERS);


  // brick
  RFDIAG.GetFPGARevision(1);

  RFDIAG.ReadBrickMonitor(1, RF_BRICK_P3_3V);
  RFDIAG.ReadBrickMonitor(1, RF_BRICK_P2_5V_FPGA);
  RFDIAG.ReadBrickMonitor(1, RF_BRICK_P1_2V_FPGA);
  RFDIAG.ReadBrickMonitor(1, RF_BRICK_P10V_GALI);
  RFDIAG.ReadBrickMonitor(1, RF_BRICK_MONITOR_IN4);
  RFDIAG.ReadBrickMonitor(1, RF_BRICK_MONITOR_IN5);
  RFDIAG.ReadBrickMonitor(1, RF_BRICK_MONITOR_IN6);
  RFDIAG.ReadBrickMonitor(1, RF_BRICK_MONITOR_MUX);


  // module
  RFDIAG.EraseFlash(1, 1);
  RFDIAG.EraseFlash(US(), US());

  RFDIAG.WriteFlash(1, 1, 32, 0x1234);
  RFDIAG.WriteFlash(US(), US(), US(), US());

  RFDIAG.ReadFlash(1, 1, 32);
  RFDIAG.ReadFlash(US(), US(), US());


  // mux module
  RFDIAG.ResetMux(1, 1);
  RFDIAG.ResetMux(US(), US());

  RFDIAG.SetMux(2, 2, RF_MUX_INPUT_A, 12dB, 3, 7dB, true);
  RFDIAG.SetMux(US(), US(), RF_MUX_2TONE, FS(), US(), FS(), BS());


  // port moduleDSA-OutputRange.txt
}
*/

BoolS BreakpointHere()
/*
AEL:  This function simply allows turning on a breakpoint during runtime so
    tester doesn't crash, while not requiring to open every single cpp file
    
   To USE:
        1 - start debugger when running long list of test modules
        2 - open RF32.cpp file (containing this module)
        3 - If you need to stop program in mid-run, set breakpoint on line below
*/
{


        TIME.Wait(0.0);
        if(0)
        {
                return true;
        }
        return false;
}

void QuietMode()
{

RF.SetQuietMode(false);

}
