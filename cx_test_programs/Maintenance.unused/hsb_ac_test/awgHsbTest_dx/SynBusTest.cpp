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
UINT  sbaSlot, oviSlot;
bool DigHsbTriggerLocal (UINT digSlot,UINT pin, int digLoop, int synLine);
//==========================================================
extern "C" TESTAPP_API void SynBusTest() 
{  
	CString strNote = tester->GetModeVarString("NOTE");
	CString strName = tester->GetParmString("TESTNAME");
	CString strType = tester->GetModeVarString("SOURCE_TYPE");
	//int chan = tester->GetParmInt("CHANNEL");	
	
	int awgSlot = GetSlotNumber(AWGHSB);
	int digSlot = GetSlotNumber(DIGHSB);
	int digChan = tester->GetParmInt("DIGCHANNEL");
	int awgChan  = tester->GetParmInt("AWGCHANNEL");; 
	BOOL dualChan = tester->GetParmBool("DUAL_CHAN");
	
	//awg coax path did not have valid cal factor yet, use norminal
	BOOL awgboardCal = tester->GetParmBool("AWGBOARD_CAL");
	BOOL digboardCal = tester->GetParmBool("DIGBOARD_CAL");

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
	UINT  sbaSlot, oviSlot;
	double sampleFreq = 0.0 ;
	unsigned int startAddr = 0;  
	float hiLimit = 12.0;//3.0;//with cal //  
	float loLimit = 8.0;//-3.0; //with cal 
	float snhrHiLimit = 80.0;			
	float snhrLoLimit = 50.0;			
	if(digboardCal == TRUE)
	{
		hiLimit = 3.0;
		loLimit = -3.0;
	}
	 
	if (digChan == 2)
	{
		chStr = "Channel 2 ";
	}
	// get SBA and OVI slots
	sbaSlot = SbaSlotForCageSlot(digSlot);
	oviSlot = OviSlotForCageSlot(digSlot);

 	//setup AWG to source waveform
	unsigned int awgN = (240 * 1024);
	double awgFs      = 245.76e6;
	AWGHSB_CONN_TYPE awgConnect = AWGHSB_CONN_COAX_USER;//AWGHSB_CONN_DUT_DIFF_A; //AWGHSB_CONN_COAX_USER;
	AWGHSB_FILTER    awgFilter  = AWGHSB_FILTER_50MHZ;
	double awgRange             = 0.75;   //Changed to 0.75 from 0.5 to account for no calfactor in R14.4.3 //0.5; //1.00;	
	awghsb->SetClock(awgSlot,AWGHSB_CLKSEL_DDS, awgFs);
	tester->WaitmSec(30);
	float  *waveform  = new float[awgN];
	int awgM = 3111;
	CosineGenLocal (awgN, awgM, 0.99, -90.0, waveform);
	double Ftone = CalculateFtone(awgN, awgM, awgFs);

	awghsb->SetOffsetReference(awgSlot, awgChan,AWGHSB_OFFSET_GND,0.0);
	awghsb->Connect(awgSlot,awgChan,awgConnect,awgRange,awgFilter); //AWGHSB_FILTER_50MHZ //AWGHSB_CONN_DUT_DIFF_A
	tester->WaitmSec(10);
	//awghsb->LoadWaveform(awgSlot, awgChan, startAddr, awgN ,waveform);//overide function will load 
	awghsb->LoadWaveform(awgSlot, awgChan, startAddr, awgN , 0, waveform);
	tester->WaitmSec(700);														                                    //to chan1 or chan2
	//awghsb->Start(awgSlot, awgChan, startAddr, awgN, 0, AWGHSB_TRIGGER_CPU);
	//awghsb->Stop(awgSlot, awgChan);  //stop chan2   
	if(dualChan == TRUE)
	{
		awghsb->SetOffsetReference(awgSlot, 2,AWGHSB_OFFSET_GND,0.0);
		awghsb->Connect(awgSlot, 2,awgConnect,awgRange,awgFilter); //AWGHSB_FILTER_50MHZ //AWGHSB_CONN_DUT_DIFF_A
		tester->WaitmSec(10);
		//awghsb->LoadWaveform(awgSlot, 2, startAddr, awgN ,waveform);//overide function will load 
		awghsb->LoadWaveform(awgSlot, 2, startAddr, awgN , 0, waveform);
		tester->WaitmSec(700);														                                    //to chan1 or chan2
		//awghsb->Start(awgSlot, 2, startAddr, awgN, 0, AWGHSB_TRIGGER_CPU);
	}
	delete[] waveform;
	
	//==setup and Select sampling clock for DIGHSB
	sampleFreq = 65.536e6; //
	dighsb->SetClock(digSlot,DIGHSB_CLKSEL_DDS, sampleFreq);
	int digM = awgM;
	unsigned int digNtemp    = (unsigned int)(64*1024);
	unsigned int offSetPoint = (unsigned int)(65.536e6/digNtemp) * 3;
	unsigned int digN		 = digNtemp + offSetPoint; 
	//==Connect Digitizer Channel to Dut Bus to get sinewave
	DIGHSB_RANGE	 range   = DIGHSB_RANGE_1_25V; //DIGHSB_RANGE_5V; //   //gain x1
	DIGHSB_CONN_TYPE connect = DIGHSB_CONN_COAX_USER;//DIGHSB_CONN_COAX_SYS; //DIGHSB_CONN_DUT_SE_P_A; //
	DIGHSB_FILTER    filter  = DIGHSB_FILTER_22MHZ;////DIGHSB_FILTER_40MHZ;//DIGHSB_FILTER_BYPASS;  //DIGHSB_FILTER_40MHZ, DIGHSB_FILTER_28MHZ, DIGHSB_FILTER_22MHZ,
	dighsb->Connect(digSlot,digChan,connect,range,filter);
	if(dualChan == TRUE)
	{
		dighsb->Connect(digSlot,2,connect,range,filter);
	}
	tester->WaitmSec(50);
   
	int i = 0;
	int kLoop = 1;
	int trigger = 2; 
	int dig_loop  = 1;
	int awgLoop = 0;
	int synLine = 0;
	BOOL debug = tester->GetParmBool("DEBUG");
	if(debug == TRUE)
	{
		synLine = tester->GetParmInt("SYN_LINE");
		sba->SyncBusMasterEnable(sbaSlot, (SYNCBUS_LINE)(SYNCBUS_LINE_1+i));
		sba->WaitmSec(10);    
		for(int k = 0; k<100; k++)
		{
			sba->SyncBusCPUTrigger(sbaSlot, (SYNCBUS_LINE)(SYNCBUS_LINE_1+ synLine));
			tester->WaitmSec(100);
		}
	}

	for (i = 0; i < 8; i++)
	{
		memset(fArray,  0, sizeof(float)*digN); //fill array with 0
		//dighsb->LoadWaveform(digSlot, digChan, startAddr, digN*dig_loop, fArray); //LOAD MEM WITH ZERO
          dighsb->LoadWaveform(digSlot, digChan, startAddr, digN*dig_loop, 0, fArray);
		if(dualChan == TRUE)
		{
			memset(fArray2, 0, sizeof(float)*digN); //fill array with 0
			//dighsb->LoadWaveform(digSlot, 2, startAddr, digN*dig_loop, fArray2);
			dighsb->LoadWaveform(digSlot, 2, startAddr, digN*dig_loop, 0, fArray2);
		}

		synLine = i;
		// setup sba
		sba->SyncBusMasterEnable(sbaSlot, (SYNCBUS_LINE)(SYNCBUS_LINE_1+i));
		sba->WaitmSec(10);    
		
		//user driver for syn AWGHSB_TRIGGER_SYNC_x
		awghsb->ConnectSyncTrigger(awgSlot, awgChan,AWGHSB_SYNC_TRIGGER, (SYNCBUS_LINE)(SYNCBUS_LINE_1+i));
		awghsb->Start(awgSlot, awgChan, startAddr, awgN, awgLoop, true); //start wag on syn trigger
		
		dighsb->ConnectSyncTrigger(digSlot, digChan,DIGHSB_SYNC_TRIGGER, (SYNCBUS_LINE)(SYNCBUS_LINE_1+i)); 
		dighsb->DefineWaveform(digSlot, digChan, "Wave",startAddr, digN, 1);
		dighsb->Start(digSlot, digChan, "Wave",1, 0);
		float tOut = 100.0e-3; //50ms
		tOut = ((float)digN/sampleFreq) * 10;
		bool checkTimeout = true;//= dighsb->Wait(digSlot, digChan, tOut);
		checkTimeout = (dighsb->Wait("Wave", tOut) != STISTATUS_OK);
		if(checkTimeout == true)
		{
			str.Format("%s%", "chan%d capture time out", digChan);
			tester->DLog(AUTONUM, str);
		}

		if( dualChan == TRUE)
		{
			awghsb->ConnectSyncTrigger(awgSlot, 2,AWGHSB_SYNC_TRIGGER, (SYNCBUS_LINE)(SYNCBUS_LINE_1+i));
			awghsb->Start(awgSlot, 2, startAddr, awgN, awgLoop, (AWGHSB_TRIGGER)(i+1)); //start wag on syn trigger

			dighsb->ConnectSyncTrigger(digSlot, 2,DIGHSB_SYNC_TRIGGER, (SYNCBUS_LINE)(SYNCBUS_LINE_1+i)); 
			dighsb->DefineWaveform(digSlot, 2, "Wave2",startAddr, digN, 1);
			dighsb->Start(digSlot, 2, "Wave2",1, 0);
			float tOut = 100.0e-3; //50ms
			tOut = ((float)digN/sampleFreq) * 2;
			//bool checkTimeout = dighsb->Wait(digSlot, 2, tOut);
			checkTimeout = (dighsb->Wait("Wave2", tOut)!= STISTATUS_OK);
			if(checkTimeout == true)
			{
				str.Format("%s%", "chan%d capture time out", digChan);
				tester->DLog(AUTONUM, str);
			}
		}
		//generate SSBA trigger
		sba->SyncBusCPUTrigger(sbaSlot, (SYNCBUS_LINE)(SYNCBUS_LINE_1+ synLine));
		tester->WaitmSec(100);
	
		//dighsb->ReadWaveform(digSlot, digChan, startAddr, ((int) digN*dig_loop), fArray); //will store data to fArray 
		if(digChan == 2)
		{
			dighsb->ReadWaveform(digSlot, digChan, "Wave", NULL, fArray,  digN, startAddr);
		}
		else
			dighsb->ReadWaveform(digSlot, digChan, "Wave", fArray, NULL,  digN, startAddr);
		
		float *timeArray = new float[digN];
		int startDex = offSetPoint;
		int stopDex  = digN*dig_loop - 1; 
		int stepDex  = 1;
		float *MagTemp  = new float[digN/2];  
		ArrayGetVals((digN*dig_loop), startDex, stopDex, stepDex, fArray ,timeArray);
		LogdBm((digNtemp),50, timeArray ,MagTemp);

		bool rmsBool	= false;
		float *MagSpec  = new float[digN/2];
		Magfft (digNtemp, rmsBool, timeArray ,MagSpec); //get Magfft array     
		float outSNHR_dB     = 0.0;
		outSNHR_dB = SNHR (digNtemp, digM, MagSpec, 1);    
		str.Format("%s%s%4.1f%s%s%d", chStr, "fundamental Power at ", (Ftone/1e6), "MHz ", "trigger by syn ", synLine);
		tester->DLog(AUTONUM, str, MagTemp[digM], loLimit, hiLimit, U_dBm);
 		str.Format("%s%s%10.5f%s", chStr, "SNHR at SampleFreq ",(sampleFreq/1e6),"MHz is "); //display to data log 
		tester->DLog(AUTONUM, str, outSNHR_dB, snhrLoLimit, snhrHiLimit,U_dB);
		if(outSNHR_dB <snhrLoLimit)
		{
			tester->WaitmSec(1);
		}
		awghsb->Stop(awgSlot, awgChan);                   //stop chan1
	    dighsb->Stop(digSlot, digChan);
		if(dualChan == TRUE)
		{
			CString chStr2 = "Channel 2 ";
			dighsb->ReadWaveform(digSlot, 2, "Wave2", NULL, fArray2,  digN, startAddr);
			ArrayGetVals((digN*dig_loop), startDex, stopDex, stepDex, fArray2 ,timeArray);
			LogdBm(digNtemp,50, timeArray ,MagTemp);
			Magfft (digNtemp, rmsBool, timeArray ,MagSpec); //get Magfft array     
			outSNHR_dB     = SNHR (digNtemp, digM, MagSpec, 1);    
			str.Format("%s%s%4.1f%s%s%d", chStr2, "fundamental Power at ", (Ftone/1e6), "MHz ", "trigger by syn ", synLine);
			tester->DLog(AUTONUM, str, MagTemp[digM], loLimit, hiLimit, U_dBm);		
			str.Format("%s%s%10.5f%s", chStr2, "SNHR at SampleFreq ",(sampleFreq/1e6),"MHz is "); //display to data log 
			tester->DLog(AUTONUM, str, outSNHR_dB, snhrLoLimit, snhrHiLimit,U_dB);
			awghsb->Stop(awgSlot, 2);  //stop chan2 
			dighsb->Stop(digSlot, 2);
		} 
		tester->WaitmSec(10);
		delete [] MagSpec;
		delete [] MagTemp;
		delete [] timeArray;
	}
  // reset board
	dighsb->Disconnect(digSlot, digChan);
	awghsb->Disconnect(awgSlot, awgChan);
	dighsb->BoardInit(digSlot,false);
    awghsb->BoardInit(awgSlot,true, false);  
 }
  
