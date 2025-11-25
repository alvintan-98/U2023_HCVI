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


extern "C" TESTAPP_API void FindSampleClockPhase() 
{   // 
//{ TestScape Parameters Auto Generated
//} TestScape Parameters

// Start writing your test function here.
  CString chStr = "Channel 1 ";	
  CString str;
  CString dStr;
  CString strNote = tester->GetModeVarString("NOTE");
  CString strName = tester->GetParmString("TESTNAME");
  dStr  = "Single Read";
  char  fileSave[30];

  int awgSlot = GetSlotNumber(AWGHSB);//tester->GetModeVarInt("SLOT");
  int awgChan = tester->GetParmInt("CHANNEL");
  
  int digSlot = GetSlotNumber(DIGHSB);
  int digChan = awgChan;
  unsigned int StartAdr = 0x0000; // Set capture memory start address

	if (awgChan == 2) 
	{
		chStr = "Channel 2 ";
	}

//-----generate folder, file and save board infor to file-------------------
	StiFlashHeader  awghsbHeader;
	char  serBuff[10];
	char  *pathBuff = new char[256];

	if (awghsb->ReadEEPromHeader(awgSlot, awghsbHeader) != STISTATUS_ERROR)
	{
		sprintf(serBuff,"%9s", awghsbHeader.GetSerialNumber());
		sprintf(pathBuff,"%s","c:\\CXTester\\Dlog\\AWGHSB\\");
		folderGenerate(pathBuff, serBuff, AWGHSB); 
	}
	else
	{ 
		char *buffer = new char [128];
		sprintf(buffer,"Board Infor in SLOT %d Can Not Be Read", awgSlot);
		ShowTraceMessage (buffer, MESSAGE_TYPE_ERROR);
		delete [] buffer;
	}
 	
 	sprintf(fileSave,"%s%s%s%s%d",strNote,serBuff,strName,"_ch",awgChan);
	FILE *fileHandle = openSaveFile(fileSave,pathBuff);
	delete [] pathBuff;	
	printBoardInforToFile(awgSlot, fileHandle, AWGHSB);
	printBoardInforToFile(digSlot, fileHandle, DIGHSB);
	fprintf(fileHandle,"\nSampleFreq(MHz)\t\tToneFreq2(MHz)\tSNHR(dB)\tMIN(dB)\t\tMAX(dB)\n");

  //----set up dig connection----------------------------------

	dighsb->SetOffsetReference(digSlot, digChan,DIGHSB_OFFSET_DAC,0.0);
	DIGHSB_RANGE	 range   = DIGHSB_RANGE_1_25V;    //gain x1
	DIGHSB_CONN_TYPE connect = DIGHSB_CONN_COAX_USER; //DIGHSB_CONN_DUT_DIFF_A; //DIGHSB_CONN_DUT_SE_P_A; //
	DIGHSB_FILTER    filter  = DIGHSB_FILTER_28MHZ; //DIGHSB_FILTER_BYPASS;  //DIGHSB_FILTER_22MHZ;//DIGHSB_FILTER_BYPASS;  //DIGHSB_FILTER_40MHZ, DIGHSB_FILTER_28MHZ, DIGHSB_FILTER_22MHZ,
	dighsb->Connect(digSlot,digChan,connect,range,filter);
	tester->WaitmSec(20);
//-----------------------------------------------------------

//set up awg connection and offset
	float offSetVolt = 0.0;
	AWGHSB_OFFSET_TYPE offSetType = AWGHSB_OFFSET_GND;
	awghsb->SetOffsetReference(awgSlot, awgChan, offSetType, offSetVolt);
	
	AWGHSB_CONN_TYPE awgConnection = AWGHSB_CONN_COAX_USER;//AWGHSB_CONN_DUT_DIFF_A;//
	AWGHSB_FILTER    awgFilter	   = AWGHSB_FILTER_50MHZ; //_70MHZ _100MHZ AWGHSB_FILTER_BYPASS;
	double awgRange				   = 0.5;
	awghsb->Connect(awgSlot, awgChan, awgConnection, awgRange, awgFilter);
  
//setup initial sampling clock
	double samplingFreq = 75e6;  //64*1024*1000; 
	awghsb->SetClock(awgSlot, AWGHSB_CLKSEL_DDS, samplingFreq);
	//AwgHsbSet10MHzClock(awgSlot,AWGHSB_EXT_10MHZ);
	
//setup sampling Freq range on Awg
	float startSampFreq = 1e6*(tester->GetParmFloat("START_CLK"));//75e6;
	float stopSampFreq  = 1e6*(tester->GetParmFloat("STOP_CLK"));//250E6
	float stepSampFreq  = 1e6*(tester->GetParmFloat("STEP_CLK"));//500e3;
 
//setup Local variable for waveform 
	int i;
	int   size       = 1;
	ULONG startAddr	 = 0;
	USHORT loopCount = 0;
	int M	 = 3113;
	ULONG N    = 64*1024;  //64K
 
 
	ULONG digN = 128*1024; // 
	int   digM = 3113;
	double digFs = 65.536e6;
	
	int sizeArray = ((int)(stopSampFreq - startSampFreq) / stepSampFreq) + 1; 
	double Ftone		  = 0;
	double *FtoneArray	  = new double[sizeArray];
	double *sampFreqArray = new double[sizeArray];
    float  *sinadArray    = new float[sizeArray];
	float  *snhrArray     = new float[sizeArray];
	AWGHSB_TRIGGER trigger = AWGHSB_TRIGGER_CPU; //trigger AWG by CPU 
	//loop sampling clock
	for(samplingFreq = startSampFreq, i = 0; samplingFreq<=stopSampFreq; samplingFreq = samplingFreq + stepSampFreq, i++)
	{
		int binResolution = 10000;
		awghsb->SetClock(awgSlot, AWGHSB_CLKSEL_DDS, samplingFreq);
		tester->WaitmSec(50);   
    N = (int)(8*samplingFreq/binResolution); //calculate N sample
		float *waveform	= new float[N];  
		CosineGenLocal (N, M, 0.9, -90.0, waveform);
		//awghsb->LoadWaveform(awgSlot, awgChan, startAddr, N, waveform);
		awghsb->LoadWaveform(awgSlot, awgChan, startAddr, N , 0, waveform);
		double awgTOut = 50.0e-3; //50ms
		awgTOut = ((double)N/samplingFreq) * 5.0;
		bool awgcheckTimeout = false;
		awgcheckTimeout = (awghsb->Wait(awgSlot,awgChan, awgTOut) != STISTATUS_OK);
		if(awgcheckTimeout == true)
		{
			str.Format("%s%d%s", "awgChan", awgChan, "capture time out");
			tester->DLog(AUTONUM, str);
		}

		awghsb->Start(awgSlot, awgChan, startAddr, N, loopCount, trigger,0);
		//calculate Tone
		Ftone = ((double) M) * samplingFreq / (double)N ; // in kHz
			
		//Calculate dig Sampling Freq
		digFs = 105e6; //81.92e6 ;//65.536e6;
		digN  = (int)(8*digFs/binResolution); //65536;
		//CalculateFs(digN,&digM, &digFs, Ftone);
		dighsb->SetClock(digSlot,DIGHSB_CLKSEL_DDS, digFs);
		tester->WaitmSec(80);   
		// Start collecting ADC samples (immediate PC trigger mode):
		dighsb->DefineWaveform(digSlot, digChan, "Wave",StartAdr, digN, 1);
		dighsb->Start(digSlot, digChan, "Wave", false, false);

		float tOut = 50.0e-3; //50ms
		tOut = (float)(digN/samplingFreq) * 3;
		bool checkTimeout = (dighsb->Wait(digSlot, digChan, tOut) != STISTATUS_OK);
		if(checkTimeout == true)
		{
			str.Format("%s%d%s", "digChan",digChan,"capture time out");
			tester->DLog(AUTONUM, str);
		}

		// Read out samples from memory using driver
		if(digChan == 2)
		{
			dighsb->ReadWaveform(digSlot, digChan, "Wave", NULL, fArray,  digN, StartAdr);
		}
		else
			dighsb->ReadWaveform(digSlot, digChan, "Wave", fArray, NULL,  digN, StartAdr);
		
		dighsb->Stop(digSlot, digChan);
		tester->WaitmSec(10);

		float *MagTemp  = new float[digN/2];
		LogdBm(digN,50, fArray ,MagTemp);    

		bool avgPwr  = false;
		bool rmsBool = false;

		float *MagSpec  = new float[digN/2];
		Magfft (digN, rmsBool, fArray ,MagSpec); //get Magfft array     
		float outSINAD_dB    = SINAD(digN, digM, MagSpec);
		float outSNHR_dB     = SNHR (digN, digM, MagSpec, NULL);    
		delete [] MagSpec;

	 		
		//use this data for analysis and plot; also save to file
		FtoneArray[i]	 = Ftone;        
		sampFreqArray[i] = samplingFreq;
		snhrArray[i]    = outSNHR_dB;
		if(	snhrArray[i] < 58.0)
		{
			tester->WaitmSec(5); //stop to debug
		}
		fprintf(fileHandle,"%10.5f\t%16.9f\t%9.4f\t%9.4f\t%9.4f\n",sampFreqArray[i]/1e6, FtoneArray[i]/1e6, snhrArray[i],50.0,80.0);			

			//str.Format("%s%s%9.3f%s%9.3f%s", chStr, "SINAD at SampleFreq ",(sampFreqArray[i]/1e6),"MHz Tone is ",(FtoneArray[i]/1e6), " MHz"); //display to data log 
			//tester->DLog(AUTONUM, str, outSINAD_dB, 40, 80,U_dB);
 		float snhrLoLimit	= 59.0;
		float snhrHiLimit   = 100.0; 
		str.Format("%s%s%9.3f%s%9.3f%s", chStr, "SNHR at SampleFreq ",(sampFreqArray[i]/1e6),"MHz Tone is ",(FtoneArray[i]/1e6), " MHz"); //display to data log 
		tester->DLog(AUTONUM, str, outSNHR_dB, snhrLoLimit, snhrHiLimit,U_dB);
	    
		awghsb->Stop(awgSlot, awgChan);
		tester->WaitmSec(100);  
		delete [] MagTemp;  
		delete []waveform;
	}
	//delete maxLevel;
	delete []FtoneArray;
	
	delete []sinadArray;
    delete []snhrArray;
	delete []sampFreqArray;
	fclose(fileHandle);
}
//============================================================



 
	

