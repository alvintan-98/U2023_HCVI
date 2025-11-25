// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "awgHsbTest.h"
#include "DspHsbCommon.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//=========================================================

//bool DigHsbTriggerLocal (UINT digSlot,UINT pin, int digLoop, int synLine);
//==========================================================
extern "C" TESTAPP_API void MarkerSynBusTest() 
{  
	UINT  sbaSlot, oviSlot;
	CString strNote = tester->GetModeVarString("NOTE");
	CString strName = tester->GetParmString("TESTNAME");
	CString strType = tester->GetModeVarString("SOURCE_TYPE");
	//int chan = tester->GetParmInt("CHANNEL");	
	
	int awgSlot = GetSlotNumber(AWGHSB);
	int digSlot = GetSlotNumber(DIGHSB);
	int digChan = tester->GetParmInt("DIGCHANNEL");
	int awgChan  = tester->GetParmInt("AWGCHANNEL");; 
	BOOL dualChan = tester->GetParmBool("DUAL_CHAN");
    int binResolution   = tester->GetParmInt("BIN_RESOLUTION");//300;

	
	//awg coax path did not have valid cal factor yet, use norminal
	BOOL awgboardCal = TRUE; //tester->GetParmBool("AWGBOARD_CAL");
	BOOL digboardCal = TRUE;//tester->GetParmBool("DIGBOARD_CAL");

	if(awgboardCal == FALSE)
	{
		StiAwgHsbBoard *awgBoard = NULL;
		awgBoard = awghsb->GetBoard(awgSlot);
		awgBoard->SetCalibrated(CCV_NOT_RUN);
	}

	if(digboardCal == FALSE)
	{
		StiDigHsbBoard *board = NULL;
		(dighsb->GetBoard(digSlot))->SetCalibrated(CCV_NOT_RUN);
	}

	CString chStr = "Channel 1 ";
	CString str;
	bool  pass = true;
	double sampleFreq = 0.0 ;
	unsigned int startAddr = 0;  
	float hiLimit = 12.0;//3.0;//with cal //
	float loLimit = 8.0;//-3.0; //with cal //
	float snhrHiLimit = 80.0;
	float snhrLoLimit = 50.0;
	if(digboardCal == TRUE)
	{
		//hiLimit = 3.0;
		//loLimit = -3.0;
	}
	 
	if (digChan == 2)
	{
		chStr = "Channel 2 ";
	}
	if (dualChan == TRUE)
	{
		digChan = awgChan = 3;
	}
	// get SBA and OVI slots
	sbaSlot = SbaSlotForCageSlot(awgSlot);
	oviSlot = OviSlotForCageSlot(awgSlot);
	//sba->BoardInit(sbaSlot);
	
 	//setup AWG to source waveform
	double awgFs      = 131.072e6; //245.76e6;
	unsigned int awgN = awgFs/binResolution ;//(240 * 1024);
	AWGHSB_CONN_TYPE awgConnect = AWGHSB_CONN_COAX_USER;//AWGHSB_CONN_DUT_SE_P_A;//;//AWGHSB_CONN_DUT_DIFF_A; //AWGHSB_CONN_COAX_USER;
	AWGHSB_FILTER    awgFilter  = AWGHSB_FILTER_50MHZ;
	double awgRange             = 0.75;	
	awghsb->SetClock(awgSlot,AWGHSB_CLKSEL_DDS, awgFs);
	tester->WaitmSec(30);
	float  *waveform  = new float[awgN];
	//unsigned short *mkrArray1 = new unsigned short[10];
	//unsigned short *mkrArray2 = new unsigned short[10];

	double Ftone = 1.1e6; //CalculateFtone(awgN, awgM, awgFs);
	int awgM = CalculateBin(awgN, awgFs, &Ftone); //3111;

	CosineGen (awgN, awgM, 0.99, -90.0, waveform);
	int k = 0;
	int n = 0;

	awghsb->SetOffsetReference(awgSlot, awgChan,AWGHSB_OFFSET_GND,0.0);
	awghsb->Connect(awgSlot,awgChan,awgConnect,awgRange,awgFilter); //AWGHSB_FILTER_50MHZ //AWGHSB_CONN_DUT_DIFF_A
	tester->WaitmSec(10);
	
	//==setup and Select sampling clock for DIGHSB
	sampleFreq = 65.536e6; //
	dighsb->SetClock(digSlot,DIGHSB_CLKSEL_DDS, sampleFreq);
	int digM = awgM;
	unsigned int digNtemp    = (unsigned int)(sampleFreq/binResolution);
	unsigned int offSetPoint = ((unsigned int)(65.536e6/digNtemp)) * 3.0;
	unsigned int digN		 = digNtemp + offSetPoint; 
	float *localfArray1      = new float[digN];
	float *localfArray2		 = new float[digN];
	//==Connect Digitizer Channel to Dut Bus to get sinewave
	DIGHSB_RANGE	 range   = DIGHSB_RANGE_1_25V; //DIGHSB_RANGE_5V; //   //gain x1
	DIGHSB_CONN_TYPE connect = DIGHSB_CONN_COAX_USER;//DIGHSB_CONN_DUT_SE_P_A; //DIGHSB_CONN_COAX_USER;//DIGHSB_CONN_COAX_USER;//DIGHSB_CONN_COAX_SYS; //
	DIGHSB_FILTER    filter  = DIGHSB_FILTER_22MHZ;//DIGHSB_FILTER_BYPASS;  ////DIGHSB_FILTER_40MHZ;//DIGHSB_FILTER_40MHZ, DIGHSB_FILTER_28MHZ, DIGHSB_FILTER_22MHZ,
	dighsb->SetOffsetReference(digSlot, digChan,DIGHSB_OFFSET_DAC, 0.0);//DIGHSB_OFFSET_GND,0.0);
	dighsb->Connect(digSlot,digChan,connect,range,filter);
	tester->WaitmSec(50);
	
	int synLine = 2;
	int synTriggerLine = 7;
	bool singleStep = false;
	bool singleShot = tester->GetParmBool("MKR_SINGLE_SHOT") ? true : false;
	bool mkrEnable  = true;
	int digLoopCount = 10;
	if(singleShot == true){digLoopCount = 1;}
	unsigned int mkrAddr = (unsigned int)(awgN/8);
	for(int k = 0; k<1; k++)
	{   
		int i = 0;
		int kLoop = 1;
		int trigger = 2; 
		int dig_loop  = 1;
		int awgLoop = 0;
		
		BOOL debug = tester->GetParmBool("DEBUG");
		bool checkTimeout = true;
		bool startTrigger = true; //
		if(debug == TRUE)
		{
			//synLine = tester->GetParmInt("SYN_LINE");
			sba->SyncBusMasterEnable(sbaSlot, (SYNCBUS_LINE)(SYNCBUS_LINE_1+i));
			sba->WaitmSec(10);    
			for(int k = 0; k<100; k++)
			{
				sba->SyncBusCPUTrigger(sbaSlot, (SYNCBUS_LINE)(SYNCBUS_LINE_1+ synLine));
				tester->WaitmSec(100);
			}
		}
		
		for (i = 0; i <= 0; i++)
		{
			int digLoopIndex = 1;
			int stopDex  = 0;
			int startDex = offSetPoint;
			int stepDex  = 1;
			
			//SETUP TRIGGER FOR AWG from synline 8
			sba->SyncBusMasterEnable(sbaSlot, (SYNCBUS_LINE)(SYNCBUS_LINE_1+ synTriggerLine));
			sba->WaitmSec(10);  
			awghsb->ConnectSyncTrigger(awgSlot, awgChan,AWGHSB_SYNC_TRIGGER, (SYNCBUS_LINE)(SYNCBUS_LINE_1+synTriggerLine));
			//AwgHsbSyncBusDirectionControl (awgSlot, (SYNCBUS_LINE)(SYNCBUS_LINE_1+ synTriggerLine), AWGHSB_SYNC_RECEIVE);
		
			//SETUP MARKER===========================
			synLine = i;
			awghsb->EnableMarker(awgSlot, awgChan);
			//AwgHsbSyncBusDirectionControl (awgSlot, (SYNCBUS_LINE)(SYNCBUS_LINE_1+ synLine), AWGHSB_SYNC_DRIVE);
			awghsb->ConnectMarker(awgSlot, awgChan, (SYNCBUS_LINE)(SYNCBUS_LINE_1+ synLine));

			//==setup awg waveform==================================	
			awghsb->LoadWaveform(awgSlot, awgChan, (startAddr + k*1024), awgN, false ,waveform, waveform);//overide function will load 
			tester->WaitmSec(700);														                                    //to chan1 or chan2
			
			memset(localfArray1,  0, sizeof(float)*digN); //fill array with 0
			if(dualChan == TRUE)
			{
				memset(localfArray2, 0, sizeof(float)*digN); //fill array with 0
			}

			dighsb->ConnectSyncTrigger(digSlot, digChan,DIGHSB_SYNC_START /*DIGHSB_SYNC_TRIGGER*/, (SYNCBUS_LINE)(SYNCBUS_LINE_1+synLine)); 
			dighsb->DefineWaveform(digSlot, digChan, "Wave",startAddr, digN, digLoopCount);
			bool digStartTrigger = true;
			dighsb->Start(digSlot, digChan, "Wave",digStartTrigger);
			tester->WaitmSec(10);
			awghsb->Start(awgSlot, awgChan, startAddr, awgN, awgLoop, startTrigger, singleStep, mkrAddr, singleShot, mkrEnable); //start wag on syn trigger
			
			//Start Awg on synLine 8 when a pulse generate at line 8
			sba->SyncBusCPUTrigger(sbaSlot, (SYNCBUS_LINE)(SYNCBUS_LINE_1+ synTriggerLine));
			tester->WaitmSec(100);

			//wait for dig finish capture
			tester->WaitmSec(50);	
			float tOut = 100.0e-3; //50ms
			tOut = ((float)digN/sampleFreq) * 500 * digLoopCount;
			checkTimeout = (dighsb->Wait("Wave", tOut) != STISTATUS_OK);
			if(checkTimeout == true)
			{
				str.Format("%s%", "chan%d capture time out", digChan);
				tester->DLog(AUTONUM, str);
			}		
			if(dualChan == TRUE)
			{
				dighsb->ReadWaveform(digSlot, digChan, "Wave", localfArray1, localfArray2);//,  digN, startAddr);
			}
			else 
			{
				dighsb->ReadWaveform(digSlot, digChan, "Wave", localfArray1);//,  digN, startAddr);			
			}
			
			for(int n = 1; n<=digLoopCount; n++)
			{
				digLoopIndex = n;
				float *timeArray = new float[digN];
				float *MagTemp  = new float[digN/2]; 
				startDex = offSetPoint + stopDex;
				stopDex  = digN*digLoopIndex - 1;
				ArrayGetVals((digN*digLoopIndex), startDex, stopDex, stepDex, localfArray1 ,timeArray);
				LogdBm((digNtemp),50, timeArray ,MagTemp);

				bool rmsBool	= false;
				float *MagSpec  = new float[digN/2];
				Magfft (digNtemp, rmsBool, timeArray ,MagSpec); //get Magfft array     
				float outSNHR_dB     = 0.0;
				outSNHR_dB = SNHR (digNtemp, digM, MagSpec, 1);    
				str.Format("%s%s%4.1f%s%s%d%s%d", chStr, "Power at ", (Ftone/1e6), "MHz ", "trigger by MarkerSyn", synLine, " Loop", digLoopIndex);
				tester->DLog(AUTONUM, str, MagTemp[digM], loLimit, hiLimit, U_dBm);
 				str.Format("%s%s%10.5f%s", chStr, "SNHR at SampleFreq ",(sampleFreq/1e6),"MHz"); //display to data log 
				tester->DLog(AUTONUM, str, outSNHR_dB, snhrLoLimit, snhrHiLimit,U_dB);
				if((outSNHR_dB <snhrLoLimit))
				{
					tester->WaitmSec(1);
				}
				if(dualChan == TRUE)
				{
					CString chStr2 = "Channel 2 ";
					ArrayGetVals((digN*digLoopIndex), startDex, stopDex, stepDex, localfArray2 ,timeArray);
					LogdBm(digNtemp,50, timeArray ,MagTemp);
					Magfft (digNtemp, rmsBool, timeArray ,MagSpec); //get Magfft array     
					outSNHR_dB     = SNHR (digNtemp, digM, MagSpec, 1);    
					str.Format("%s%s%4.1f%s%s%d%s%d", chStr2, "Power at ", (Ftone/1e6), "MHz ", "trigger by MarkerSyn", synLine, " Loop", digLoopIndex);
					tester->DLog(AUTONUM, str, MagTemp[digM], loLimit, hiLimit, U_dBm);		
					str.Format("%s%s%10.5f%s", chStr2, "SNHR at SampleFreq ",(sampleFreq/1e6),"MHz"); //display to data log 
					tester->DLog(AUTONUM, str, outSNHR_dB, snhrLoLimit, snhrHiLimit,U_dB);
				} 
				delete [] MagSpec;
				delete [] MagTemp;
				delete [] timeArray;
			}
			awghsb->Stop(awgSlot, awgChan);                   //stop chan1
			dighsb->Stop(digSlot, digChan);
			tester->WaitmSec(100);	
		}
	}
	delete [] waveform;
	delete [] localfArray1;
	delete [] localfArray2;

  // reset board
	dighsb->Disconnect(digSlot, digChan);
	awghsb->Disconnect(awgSlot, awgChan);
	dighsb->BoardInit(digSlot,false);
    awghsb->BoardInit(awgSlot,true, false);  
 }
  
