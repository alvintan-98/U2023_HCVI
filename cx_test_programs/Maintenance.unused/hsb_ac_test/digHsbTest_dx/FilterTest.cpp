// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "digHsbTest.h"
#include "DspHsbCommon.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


extern "C" TESTAPP_API void FilterTest() 
{	
	char  fileSave[30];
	char  buff[128];
	char  promptBuff[128];
	unsigned int result = 0;
	unsigned int startAddr = 0x0000;
	CString str;

    CString strNote = tester->GetModeVarString("NOTE");
	CString strName = tester->GetParmString("TESTNAME");
	BOOL  dualChan  = tester->GetParmBool("DUAL_CHAN");
	BOOL  debug     = tester->GetParmBool("DEBUG");

	int digSlot	= GetSlotNumber(DIGHSB);
	int awgSlot = GetSlotNumber(AWGHSB);
 	int awgChan = tester->GetParmInt("AWG_CHANNEL");
	int digChan = tester->GetParmInt("DIG_CHANNEL");

	// get SBA and OVI slots
	int sbaSlot = SbaSlotForCageSlot(digSlot);
	int oviSlot = OviSlotForCageSlot(digSlot);
	int synLine = 1;
	// setup sba
	sba->SyncBusMasterEnable(sbaSlot, (SYNCBUS_LINE)(SYNCBUS_LINE_1+synLine));
	sba->WaitmSec(10);    

	double startFreq = 1e6* (tester->GetParmFloat("START_FREQ"));
	double stopFreq  = 1e6* (tester->GetParmFloat("STOP_FREQ"));
	double stepFreq  = 1e6* (tester->GetParmFloat("STEP_FREQ"));
	
	int resolution = 1000;
	int N = 51200;
	double	sampleFreq  = 75e6;

	for(int i = 3 ; i<(VER_DUT -2) ; i++) //SE_B+ only
	{
		// Prompt User 
		sprintf(promptBuff, "Connect signal source to %s on channel %d",DUT_CONNECTION[i],digChan);
		result = tester->PromptBox(promptBuff, PB_YESNO);
		if (result == PBR_YES)
		{
			//Awg setup---------------------------------------------
			double awgFs      = 131.072e6;//65.536e6;//
			unsigned int awgN = awgFs/resolution; ////65.536e3;//
			AWGHSB_CONN_TYPE awgConnect = AWGHSB_CONN_COAX_USER;//AWGHSB_CONN_DUT_DIFF_A;//AWGHSB_CONN_COAX_USER;//AWGHSB_CONN_COAX_SYS;//AWGHSB_CONN_DUT_DIFF_A;
			AWGHSB_FILTER    awgFilter  = AWGHSB_FILTER_70MHZ;
			double awgRange             = 0.5;	//user for coax path

			awghsb->SetClock(awgSlot,AWGHSB_CLKSEL_DDS, awgFs);
			awghsb->SetOffsetReference(awgSlot, awgChan,AWGHSB_OFFSET_GND,0.0);
			awghsb->Connect(awgSlot,awgChan,awgConnect,awgRange,awgFilter); //AWGHSB_FILTER_50MHZ //AWGHSB_CONN_DUT_DIFF_A
			
			//Create multi sinewave--------------------------------- 
			int numTones = 2048;
			float Jfloat = 0.0;
			float ang    = DSP_PI * 2.0/ (float)awgN;  
			float alpha  = (float)(numTones)/ (float)(awgN)/2;
			int *toneSet = new int[numTones];
			float *waveform = new float[awgN];
			int j = 0; int k = 1;
		/*	for(j = 0; j <awgN; j++)
			{
				Jfloat = float(j-1);
				waveform[j]   = cos(ang*(1.0+alpha*Jfloat)*Jfloat);
			}
		*/	for(j = 0; j<numTones ; j++)
			{ 
				toneSet[j] = j*10;
			}
			MultitoneGen(awgN, numTones, toneSet , waveform);
			
			float *MagTempAwg  = new float[awgN/2];  
			LogdBm(awgN,50, waveform, MagTempAwg);
			delete []MagTempAwg;
			//Awg load waveform--------------------------------------
			awghsb->LoadWaveform(awgSlot, awgChan, startAddr, awgN, 0 ,waveform);//overide function will load 	
			tester->WaitmSec(50);
			double awgTOut = 50.0e-3; //50ms
			awgTOut = ((double)awgN/awgFs) * 2.0;
			bool awgcheckTimeout = false;
			awgcheckTimeout = (awghsb->Wait(awgSlot,awgChan, awgTOut) != STISTATUS_OK);
			if(awgcheckTimeout == true)
			{
				str.Format("%s%d%s", "awgChan", awgChan, "capture time out");
				tester->DLog(AUTONUM, str);
			}	
			//user driver for syn AWGHSB_TRIGGER_SYNC_x
			//awghsb->ConnectSyncTrigger(awgSlot, awgChan,AWGHSB_SYNC_TRIGGER, (SYNCBUS_LINE)(SYNCBUS_LINE_1+synLine));
			//awghsb->Start(awgSlot, awgChan, startAddr, awgN, 1, true); //start wag on syn trigger
			awghsb->Start(awgSlot, awgChan, startAddr, awgN, 0, AWGHSB_TRIGGER_CPU, 0);
			tester->WaitmSec(10);
			//---Dig setup----------------------------------------------
			sampleFreq = 102.4e6; // sets the internal sample clock
			N = sampleFreq/resolution;
			unsigned int digNtemp    = N;
			unsigned int offSetPoint = 0;//1024;
							//N		 = digNtemp + offSetPoint; 	
			dighsb->SetClock(digSlot,DIGHSB_CLKSEL_DDS, sampleFreq);
			DIGHSB_RANGE	 range   = DIGHSB_RANGE_1_25V;   //gain x1
			DIGHSB_CONN_TYPE connect = DIGHSB_CONN_COAX_USER;//DIGHSB_CONN_DUT_DIFF_A; //DIGHSB_COAX_MAP[0];
			DIGHSB_FILTER digFilter  = DIGHSB_FILTER_22MHZ;//DIGHSB_FILTER_BYPASS; 
			dighsb->Connect(digSlot,digChan,connect,range,digFilter);
			tester->WaitmSec(100);			
			//---Dig capture-----------------------------------------------
			dighsb->DefineWaveform(digSlot, digChan, "Wave",startAddr, N, 1);
			//start on syn trigger
			//dighsb->ConnectSyncTrigger(digSlot, digChan,DIGHSB_SYNC_TRIGGER, (SYNCBUS_LINE)(SYNCBUS_LINE_1+synLine)); 
			//dighsb->Start(digSlot, digChan, "Wave",1, 0);
			//start on CPU
			//dighsb->Start(digSlot, digChan, "Wave", false);
			//generate SSBA trigger
			//sba->SyncBusCPUTrigger(sbaSlot, (SYNCBUS_LINE)(SYNCBUS_LINE_1+ synLine));
			tester->WaitmSec(10);
			dighsb->Start(digSlot, digChan, "Wave",0, 0);

			tester->WaitmSec(100);
			
			float tOut = 50.0e-3; //50ms
			tOut = ((float)N/sampleFreq) * 5.0;
			bool checkTimeout = (dighsb->Wait(digSlot, digChan, tOut) != STISTATUS_OK);
			if(checkTimeout == true)
			{
				str.Format("%s%", "chan%d capture time out", digChan);
				tester->DLog(AUTONUM, str);
			}
			//---Read out samples from memory using driver-------------------
			bool sixteenBits = true;
			if(digChan == 2)
			{
				dighsb->ReadWaveform(digSlot, digChan, "Wave", NULL, fArray,  N, startAddr, sixteenBits);
			}
			else
				dighsb->ReadWaveform(digSlot, digChan, "Wave", fArray, NULL,  N, startAddr, sixteenBits);
			
			//---Calculate FFT---------------------
			float *timeArray = new float[digNtemp];
			int startDex = offSetPoint;
			int stopDex  = N - 1; 
			int stepDex  = 1;
			float *MagTemp  = new float[N/2];  
			//ArrayGetVals(N, startDex, stopDex, stepDex, fArray ,timeArray);
			//LogdBm((digNtemp),50, timeArray ,MagTemp);
			LogdBm(N,50, fArray ,MagTemp);

			//---Get phase of the capture waveform----
			//startDex = 0; stopDex = 2048;
			//ArrayGetVals(N, startDex, stopDex, stepDex, fArray ,timeArray);
			bool degree = true; bool unWrap = true;
			float *multiPhase   = new float[numTones];
			float *arrayFreq    = new float[numTones];
			float *outFreqDelta = new float[numTones+1]; 
			float *outGroupDelay= new float[numTones+1];
			//double toneFreq   = 0;
			//int		M	      = 0;
			//for(int n = 0; n <numTones; n++)
			//{
			//	toneFreq = (double)n*(double)resolution;
			//	M  = CalculateBin(N, sampleFreq, &toneFreq);
			//	multiPhase[n] = singleTonePhase(digNtemp, M, fArray  , degree, unWrap);
			//}
			multiTonePhase(digNtemp, numTones, sampleFreq,  fArray, multiPhase, arrayFreq, degree, unWrap);
			groupDelay(numTones, multiPhase, arrayFreq, outGroupDelay, outFreqDelta);
			delete [] arrayFreq;		
			delete [] multiPhase;
			delete [] outGroupDelay;
			delete [] outFreqDelta;

			delete [] toneSet;
			delete []timeArray;
			delete []MagTemp;

			awghsb->Stop(awgSlot,awgChan, 0);
			dighsb->Stop(digSlot, digChan);
			delete []waveform;
		}
		else
		{
			sprintf (buff,"...Skip Test %s on channel %d in SLOT %d", DUT_CONNECTION[i], digChan, digSlot);
			ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
		}
	}

}
	

