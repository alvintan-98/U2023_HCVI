/*
 * Copyright (c) 2004 LTX Corporation.
 * All Rights Reserved
 */

// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 
#include "stdafx.h"
#include "TestExecApi.h"
//#include "LbSupport.h"
#include "digHsbTest.h"
#include "DspHsbCommon.h"
#include "Rf16/RfGenArr.h"
//#include "DigHsbIDriver.h"
//#include "AwgHsbIdriver.h"
#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//DWORD procId;			// needed to connect to the plotter
UINT  g_initialized		= FALSE;
extern IDRIVERS_API CRfGenArr RfGenerators;

bool Rf16GeneratorInit();

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{   // Executed once when this Program is loaded.
    testExec = testExecutive;   // Do not remove this line.
	procId = GetCurrentProcessId();		// needed to connect to the plotter
    tester = new StiTesterApi(*testExec, *sba); // API
	Rf16GeneratorInit();
}

extern "C" TESTAPP_API void InitializeTest() 
{   // Executed before RunTest.
	// Executed before RunTest.
    // WatchDog Thread.
    for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
        if (! g_firstBoardSlot)
            if (sba->IsSba(i))
                g_firstBoardSlot = i;
	
	//int sourceSlot = 16;
	//int slot = tester->GetModeVarInt("SLOT");
	//CString strType = tester->GetModeVarString("SOURCE_TYPE");
    //getSerialAndVersion(slot);

	//tester->GetParmInt("SLOT");
	//int slot = GetSlotNumber(DIGHSB);
	//double sampleFreq1 = 90.5e6;
  //double sampleFreq2 = 75.5e6;
  	//dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS, sampleFreq2);
		//tester->WaitmSec(clockWait);
    //dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS, sampleFreq1);
		//tester->WaitmSec(20);
  //if ( !(slot && g_initialized) )
    //return;																																																			
	//ADD TO DEBUG awg
	//double sampleFreq = 51e6;
	//awghsb->BoardInit(slot);
/*	for(sampleFreq = 201e6; sampleFreq<=400e6; (sampleFreq = sampleFreq + 1e6))
	{
		awghsb->SetClock(slot,AWGHSB_CLKSEL_DDS, sampleFreq);
		tester->WaitmSec(100);
	}
*/	
	//dighsb->BoardInit(slot); //use only for debug
/*	
	if(strType == "DIG")
	{
		double vcoDivider = 8;
		double clkDivider = 16;
		float waitTime = 1000;
		double ddsFreq = 12.7500e6;
		double ddsFreqStart = 12.7500e6;
		double dssFreqStop  = 16.2500e6;
		double startFreq = 51e6;
		double stopFreq  = 105e6;
		double stepFreq  = 500e3;
		dighsb->BoardInit(sourceSlot);
		DigHsbSet10MHzClock(sourceSlot,DIGHSB_INT_10MHZ);
		DigHsbSet10MHzClock(sourceSlot,DIGHSB_EXT_10MHZ);
		
		DigHsbSetClkDividers(slot, vcoDivider, clkDivider); 

		for(ddsFreq = ddsFreqStart; ddsFreq<=dssFreqStop; ddsFreq = ddsFreq + 500e3)
		{
			DigHsbDdsSetFrequency(slot,DIGHSB_FREQ_DDS,ddsFreq);	//add to debug Pll lock
			tester->WaitmSec(waitTime);
		}
		for(sampleFreq = startFreq; sampleFreq<=stopFreq; (sampleFreq = sampleFreq + stepFreq))
		{
  			dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS, sampleFreq);
			tester->WaitmSec(waitTime);
		}

	}
	else if (strType == "AWG")
	{
		//awghsb->BoardInit(sourceSlot);
		//add for debug awg
		AwgHsbSet10MHzClock(sourceSlot,AWGHSB_INT_10MHZ);
		AwgHsbSet10MHzClock(sourceSlot,AWGHSB_EXT_10MHZ);

		float waitTime = 1000;
		double ddsFreq = 12.7500e6;
		double sampleFreq = 51e6;
		for(sampleFreq = 51e6; sampleFreq<=105e6; (sampleFreq = sampleFreq + 500e3))
		{
			awghsb->SetClock(sourceSlot,AWGHSB_CLKSEL_DDS, sampleFreq);
			tester->WaitmSec(waitTime);
		}
		
		for(ddsFreq = 12.75e6; ddsFreq<=25e6; ddsFreq = ddsFreq + 500e3)
		{
			AwgHsbDdsSetFrequency(sourceSlot,AWGHSB_FREQ_DDS,ddsFreq);	//add to debug Pll lock
			tester->WaitmSec(waitTime);
		}

	

	}
*/
/*	dighsb->WriteRegister(slot, 0x77, 0); // BIF local bus reset
	dighsb->WriteRegister(slot, 0x7a, 0); // DSP reset
	dighsb->WriteRegister(slot, 0x78, 0); // MEM DCMs reset (both ref and mem DCMs)
	tester->WaitmSec(1);
	dighsb->WriteRegister(slot, 0x79, 0); // MEM reset

	// wait for CH1 memory to finish initializing:
    STEPREG status;
	do {
		dighsb->ReadRegister(slot, 0x180, &status);
	} while ((status & 0x0001) == 0);
	
	// wait for CH2 memory to finish initializing:
	do {
		dighsb->ReadRegister(slot, 0x1c0, &status);
	} while ((status & 0x0001) == 0);
*/
}


extern "C" TESTAPP_API void RunTest() 
{   // Main Test Program Start 
    // Start writing your test program here.

}

extern "C" TESTAPP_API BOOL EndTest() 
{   // Executed when RunTest ends
	return TRUE;
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
}
   
extern "C" TESTAPP_API void SetupCheckCalVerify(int slot, VERIFY_TYPE type) 
{   // Setup for when slot is specified, and mode variable can be ignored.
    // Ignor or delete if this is not a check / cal program.
    g_slot = slot;
}

extern "C" TESTAPP_API CCV_STATE CheckCalVerify(int slot, VERIFY_TYPE type) 
{   // Test Head board check/calibration/verify code goes here.
    // Ignor or delete if this is not a check / cal program.
    return g_ccvStatus;
}



//---------------------------------------------------------------------------------------------------------------------
// ShowTraceMessage
//---------------------------------------------------------------------------------------------------------------------
/*
void ShowTraceMessageString(const char *format, ...)
{
  // local variables
  va_list args;
  char    str[1000];

  // prepare string
  va_start(args, format);
  vsprintf(str, format, args);
  va_end(args);

  // show message
  TraceMessage(str, MESSAGE_TYPE_INFO);

  // log message
  tester->DLog(AUTONUM, str);
}
*/
//====================================================================
BOOL FlatnessFunction(int slot, int chan, 
					  DIGHSB_CONN_TYPE connect,
					  DIGHSB_RANGE range, double startFreq, 
					  double stopFreq, double stepFreq, char *fileName, BOOL dualChan, BOOL debug)
{
	BOOL testFailed	= FALSE;
	int M = 1;
    unsigned int N = 105*1e3;//(64*1024);
    unsigned int size = (int) (((stopFreq - startFreq)/stepFreq) + 2 );
	STEPREG chanAdrOffset = 0x0;	
	STEPREG readDataMemHig = 0x0;
	STEPREG readDataMemMid = 0x0;
	STEPREG readDataMemLow = 0x0;

	
	CString chStr;
	CString str;
	CString dStr;
	chStr = "Channel 1 ";
    double sampleFreq = 0.0 ;
	int k = 0;

	int filterCount = 4;
	int PBIndex	 = 0;
	int startIndex = 0;
	float ripple = 0.0;
	float threedBFreq = 0.0;
	float fund_dB[4];
    float *MagTemp		= new float[N/2];
	float * peakArray	= new float[filterCount];
	float * peakArray2	= new float[filterCount];

	float** freqArray	= new float*[filterCount];
	float** magArray	= new float*[filterCount]; 
	float** dBArray	    = new float*[filterCount];
	float** tempArray	= new float*[filterCount];
	float** threedBArray= new float*[filterCount];
	for ( int i=0;i<filterCount;i++ ) 
	{
		freqArray[i]	= new float[size];
		magArray[i]		= new float[size]; 
		dBArray	[i]		= new float[size];
		tempArray[i]	= new float[size];
		threedBArray[i] = new float[size];
		memset(freqArray[i],    0.0, sizeof(float)*size); //fill array with 0
		memset(magArray[i],     0.0, sizeof(float)*size); //fill array with 0
		memset(dBArray	[i],    0.0, sizeof(float)*size); //fill array with 0
		memset(tempArray[i],    0.0, sizeof(float)*size); //fill array with 0
		memset(threedBArray[i], 0.0, sizeof(float)*size); //fill array with 0

	}

//CREATE FOLDER AND PRINT INFOR OF BOARD TO A FILE
	StiFlashHeader  dighsbHeader;
	char  serBuff[10];
	char  *pathBuff = new char[256];
	if (dighsb->ReadEEPromHeader(slot, dighsbHeader) != STISTATUS_ERROR)
	{
		sprintf(serBuff,"%9s", dighsbHeader.GetSerialNumber());
		sprintf(pathBuff,"%s","c:\\CXTester\\Dlog\\DIGHSB\\");
		folderGenerate(pathBuff, serBuff, DIGHSB); 
	}
	else
	{ 
		char *buffer = new char [128];
		sprintf(buffer,"Board Infor in SLOT %d Can Not Be Read", slot);
		ShowTraceMessage (buffer, MESSAGE_TYPE_ERROR);
		delete [] buffer;
	}
 	//FILE *fileHandle = openSaveFile(fileName, pathBuff);
	delete [] pathBuff;	
	//printBoardInforToFile(slot, fileHandle, DIGHSB);
		
	//---This section add to generate folder contain spectrum for debug it may be taken out ==================
	char timeStamp[200];
	struct tm* t;
	time_t curTime;
	curTime=time(0);
        tm t1;
	t=localtime_t(&curTime, &t1);
	sprintf(timeStamp,"%02d-%02d-%02d_%02d-%02d-%02d",t->tm_mon,t->tm_mday,t->tm_year-100,t->tm_hour,t->tm_min,t->tm_sec);
	char tempChar1[300];
	char tempChar2[300];
	char tempChar3[600];

	//---Create a foler to save freq response of filter
	sprintf(tempChar1,"%s_%s",fileName,timeStamp);
	int flag =  _mkdir(tempChar1);
	_getcwd(tempChar2, 400);
	sprintf(tempChar3,"%s\\%s\\%s.txt",tempChar2,tempChar1,fileName);
	//---Open file to save data---------------------------------
	FILE *fileHandle = fopen(tempChar3, "w");
	printBoardInforToFile(slot, fileHandle, DIGHSB);
	//----------------------------------------------------------
	if (chan == 2){	chStr = "Channel 2 ";}
    
	if (N > ARRAY_SIZE)
	{// Number of samples too large!!!
		return testFailed;
	}

    // Select sampling clock:
	sampleFreq = 105 MHz; //65.536 MHz; // FR DDS sets the internal sample clock
	dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS, sampleFreq);
	//set offset to ground		
	dighsb->SetOffsetReference(slot, chan,DIGHSB_OFFSET_GND,0.0);//
	dighsb->SetOffsetReference(slot, 2,DIGHSB_OFFSET_GND,0.0);//SET BOTH CHANNEL OFFSET TO GROUND
	
	//---Set capture memory start address:
	unsigned int StartAdr = 0x0000;
    //---Source tone from SMIQ generator
    int gpibGen1 = 1; //gpibAddr = 15
	float level1 = 9 dBm;
	double inputFreq   = 500e3;
	RfGenerators.SetOutput( inputFreq, level1, CRfGenAssgn(FuncLO, SideUnkn) );
	tester->WaitmSec(60);  
	
	//---Setup variable for filter
	DIGHSB_FILTER    filter  = DIGHSB_FILTER_BYPASS;
	int index = 0;
	int startFilter = 0;
	int stopFilter  = 3;
	if(debug) //this use to debug one filter at a time
	{
		startFilter = tester->GetParmInt("START_FILTER");
		stopFilter  = tester->GetParmInt("STOP_FILTER");
	}
	//if(index > 0){stopFreq = 150e6;} 

	//------------------------------------------------------------------------
	fprintf(fileHandle,"Index\tFreq(MHz)\tBypassMag(dBm)\t22LPFMag(dBm)\t28LPFMag(dBm)\t40LPFMag(dBm)\tNorBypassMag(dBm)\tNor22LPFMag(dBm)\tNor28LPFMag(dBm)\tNor40LPFMag(dBm)\n");
	for(inputFreq = startFreq, k = 0; inputFreq <= stopFreq; inputFreq = inputFreq + stepFreq, k++)
	{
		RfGenerators.SetOutput( inputFreq, level1, CRfGenAssgn(FuncLO, SideUnkn) );
		tester->WaitmSec(30);  
		for(index = startFilter; index<=stopFilter; index++)
		{
			filter = FILTER_MAP[index];
			dighsb->Connect(slot,chan,connect,range,filter);
			tester->WaitmSec(10);
			
			dighsb->DefineWaveform(slot, chan, "Wave",StartAdr, N, 1);
			dighsb->Start(slot, chan, "Wave", false);
			float tOut = 50.0e-3; //50ms
			tOut = ((float)N/sampleFreq) * 2.0;
			bool checkTimeout = (dighsb->Wait(slot, chan, tOut) != STISTATUS_OK);
			if(checkTimeout == true)
			{
				str.Format("%s%", "chan%d capture time out", chan);
				tester->DLog(AUTONUM, str);
			}

			// Read out samples from memory using driver
			if(chan == 2)
			{
				dighsb->ReadWaveform(slot, chan, "Wave", NULL, fArray,  N, StartAdr);
			}
			else
				dighsb->ReadWaveform(slot, chan, "Wave", fArray, NULL,  N, StartAdr);

			dighsb->Stop(slot, chan, false);
			int i = 0;
			// Compute Mag FFT of the data:
 			LogdBm(N,50, fArray ,MagTemp);    //calculate dBm of an array waveForm  
			M  = CalculateBin(N, sampleFreq, &inputFreq);
			if(inputFreq == 100e6) //stop for debug
			{
				tester->WaitmSec(10);
			}
			if(M > (int)N/2)
			{
				M = N - M;
			}
			fund_dB[index]      = MagTemp[M];
			freqArray[index][k] = inputFreq/1e6; //MHz 
			magArray[index][k]  = fund_dB[index];

			dBArray[index][k]	= magArray[index][k] - magArray[index][0]; //normalize to first frequency array
			if((k != 0) && (dBArray[index][k] < (dBArray[index][0] - 3)))
			{
				tester->WaitmSec(10); //stop to debug
			}
			//===this section use to save spectrum to file will be take out===========================
	/*		sprintf(tempChar1,"%s%s%s",fileName,FILTERS[index],timeStamp);
			//create a file to store spectrum of the tone
			int flag =  _mkdir(tempChar1);
			_getcwd(tempChar2, 400);
			sprintf(tempChar3,"%s\\%s",tempChar2,tempChar1);
			saveSpectrumFile(N, fArray, sampleFreq, inputFreq, tempChar3);
	*/		//=========================================================================================
		}
		//---Write data to file------------------------------
		fprintf(fileHandle,"%6d\t%10.5f\t%10.4f\t%10.4f\t%10.4f\t%10.4f\t%10.4f\t%10.4f\t%10.4f\t%10.4f\n",k,(inputFreq/1e6),
			fund_dB[0], fund_dB[1],	fund_dB[2],fund_dB[3],dBArray[0][k],dBArray[1][k],dBArray[2][k],dBArray[3][k]);	
	}
	//---Print information to Dlog---------------------------------
	for(index = startFilter ; index<= stopFilter; index++)
	{		
		if(index>0)
		{
			if(stopFreq >= DIG_PASS_BAND_FRQ[index]) //stop freq in pass band of a filter
			{
				startIndex = 0;
				double tempFreq = DIG_PASS_BAND_FRQ[index];
				PBIndex  = (int) (((DIG_PASS_BAND_FRQ[index]-startFreq)/stepFreq));// + 0.5); //calculate cut off bin from cut of frequency
				//double tempFreq = DIG_PASS_BAND_FRQ[index];
				//PBIndex  = (int) (DIG_PASS_BAND_FRQ[index]-500e3)/100e3;
			}
			else
			{
				startIndex = 0;
				PBIndex = (k - 1); //pass band index if by pass
			}
		}
		else
		{
			startIndex = 0;
			PBIndex = (k-1);
		}
		fprintf(fileHandle,"\nTESTING FILTER %s\n",FILTERS[index]); //header
		ripple = FindRipple(startIndex, PBIndex, dBArray[index], peakArray);//MaxBin = peakArray[1]; MaxAmpl=peakArray[0]
																			//MinBin = peakArray[3]; MinAmpl=peakArray[2]
		if(peakArray[1] <0){peakArray[1] = 0;} //prevent over run array; Error;
		if(peakArray[3] <0){peakArray[3] = 0;} //prevent over run array; Error;
		fprintf(fileHandle,"\nMaxFreq(MHz)\tMinFreq(MHz)\tMaxPeak(dB)\tMinPeak(dB)\tRipple\n"); //header
		fprintf(fileHandle,"%9.4f\t%9.4f\t%8.4f\t%8.4f\t%8.4f\n",   //print to file
				freqArray[index][(int)peakArray[1]],freqArray[index][(int)peakArray[3]],peakArray[0],peakArray[2],ripple);			

		str.Format("%s%s%s", chStr, "Ripple of ",FILTERS[index], "filter"); //display to data log 
		tester->DLog(AUTONUM, str, ripple, 0, 3, U_dBm);
  		threedBFreq =  Find_dBPoint((k), 3.0, dBArray[index], freqArray[index], threedBArray[index],peakArray2);//cal 3dB point
		fprintf(fileHandle,"\n3dBFreq(MHz) = %6.3f\n",threedBFreq);  //print to file
		str.Format("%s%s%s", chStr, "3dB point Frequency of ",FILTERS[index], "filter"); //display to data log
		float lowLimit = DIG_PASS_BAND_FRQ[index];
		float hiLimit  = DIG_PASS_BAND_FRQ[index] * 1.4; //3dB point = passBand*1.4  
  		if(index == 0)
		{
			lowLimit = stopFreq; //set lower limit for bypass on 3dB point 
			hiLimit  = 500e6;    //set hi limit for by pass
		}
		tester->DLog(AUTONUM, str, (threedBFreq*1e6), lowLimit, hiLimit, U_MHz);	

		//---Plot freq response for each filter-------------
		char plotFilename[550];
		const unsigned int sz = 4;
		bool gridOn = true;
		char Title[200];
		const char *Xlable,*Ylable; 
   		sprintf(plotFilename,"%s\\%s_%s.gif",tempChar1,fileName,FILTERS[index]);
		sprintf(Title, "FREQ RESPONSE of %s FILTER",FILTERS[index]) ;
		Xlable = "Frequency";
		Ylable = "Level (dBm)";
		SetGNUplotGraphLabels(Title, Xlable, Ylable, gridOn);
		GNUplot(freqArray[index],  dBArray[index], k, plotFilename,false);//"C:/Temp/DutPlot.gif", true );	// create "C:/Temp/out.gif", don't open it		
	}
	
	fclose(fileHandle);
	delete [] MagTemp;
	delete [] peakArray;
	delete [] peakArray2;
	for ( int i = 0;i<filterCount;i++ ) 
	{
		delete [] freqArray[i];
		delete [] magArray[i];
		delete [] dBArray[i];
		delete [] tempArray[i];
		delete [] threedBArray[i];
	}
	delete [] freqArray;
	delete [] magArray ;
	delete [] dBArray  ;
	delete [] tempArray;
	delete [] threedBArray;
	return testFailed;
}
//=============================================================
BOOL TOIFunction(int slot, int chan, 
					  DIGHSB_CONN_TYPE connect,
					  DIGHSB_RANGE range, DIGHSB_FILTER filter, double startFreq, 
					  double stopFreq, double stepFreq, double offsetFreq, char *fileName)
{
	BOOL testFailed	= FALSE;
    unsigned int N = (512 * 1024);
	STEPREG chanAdrOffset = 0x0;	
	STEPREG readDataMemHig = 0x0;
	STEPREG readDataMemMid = 0x0;
	STEPREG readDataMemLow = 0x0;
	

	CString chStr;
	CString str;
	CString dStr;
	chStr = "Channel 1 ";
    double sampleFreq = 0.0 ;
	float *MagTemp  = new float[N/2];
    char  fileSave[40];
	//sprintf(fileSave,"%s%d%s%d",strNote,SN,"_ch",chan);

//CREATE FOLDER AND PRINT INFOR OF BOARD TO A FILE
	StiFlashHeader  dighsbHeader;
	char  serBuff[10];
	char  *pathBuff = new char[256];
	if (dighsb->ReadEEPromHeader(slot, dighsbHeader) != STISTATUS_ERROR)
	{
		sprintf(serBuff,"%9s", dighsbHeader.GetSerialNumber());
		sprintf(pathBuff,"%s","c:\\CXTester\\Dlog\\DIGHSB\\");
		folderGenerate(pathBuff, serBuff, DIGHSB); 
	}
	else
	{ 
		char *buffer = new char [128];
		sprintf(buffer,"Board Infor in SLOT %d Can Not Be Read", slot);
		ShowTraceMessage (buffer, MESSAGE_TYPE_ERROR);
		delete [] buffer;
	}
 	FILE *fileHandle = openSaveFile(fileName, pathBuff);
	delete [] pathBuff;	
	printBoardInforToFile(slot, fileHandle, DIGHSB);
//----------------------------------------------------------
	
	if (chan == 2)
	{
		chanAdrOffset = DIGHSB_MEM_ADR_OFFSET;
		chStr = "Channel 2 ";
	}
    
	if (N > ARRAY_SIZE)
	{
		// Number of samples too large!!!
		return testFailed;
	}

    // Select sampling clock:
	if (1) {
	 	sampleFreq = 65.536 MHz; // FR DDS sets the internal sample clock
		//dighsb->WriteRegister(slot, 0x7A, 0);  // dsp clock domain reset
		dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS, sampleFreq);
		dighsb->SelectClock(slot,DIGHSB_CLKSEL_DDS);
	} 
	else
	{
		dighsb->SelectClock(slot,DIGHSB_CLKSEL_EXT_SYS);  // or DIGHSB_CLKSEL_EXT_DUT
	}


	//DIGHSB_RANGE	 range   = DIGHSB_RANGE_1_25V;   //gain x1
	//DIGHSB_CONN_TYPE connect = DIGHSB_CONN_COAX_USER; //DIGHSB_CONN_DUT_SE_P_A
	//DIGHSB_FILTER    filter  = DIGHSB_FILTER_40MHZ;//DIGHSB_FILTER_BYPASS;  //DIGHSB_FILTER_40MHZ, DIGHSB_FILTER_28MHZ, DIGHSB_FILTER_22MHZ,

	DigHsbSetOffsetReference(slot,chan,DIGHSB_OFFSET_DAC,0.0);
    dighsb->SetOffsetReference(slot, chan,DIGHSB_OFFSET_DAC,0.0);
	float voltP = 0.0;
	float voltM = 0.0;
	//DigHsbSetCompensationDac(slot, chan, DIGHSB_COMPDAC_P, voltP);
	//DigHsbSetCompensationDac(slot, chan, DIGHSB_COMPDAC_M, voltM);

	dighsb->Connect(slot,chan,connect,range,filter);
	tester->WaitmSec(20);

	// Set capture memory start address:
	unsigned int StartAdr = 0x0000;

    //source two tone fron SMIQ generator
    int gpibGen1 = 1; //gpibAddr = 15
	int gpibGen2 = 2; //gpibAddr = 11
	float level1 = 4 dBm;
	float level2 = 4 dBm; 
	double inputFreq   = 10 MHz;
	double inputFreq2  = inputFreq + 500e3; 
	int index = 0;
	bool dataSave = true;
	int k = 0;
	
	fprintf(fileHandle,"\nFreq1(MHz);\tFreq2(MHz);\tToiFreq(MHz);\tFundMagF1(dBm);\tFundMagF2(dBm);\tFundTOI(dBm)\n");
	
    for(inputFreq = startFreq; inputFreq <= stopFreq; inputFreq = inputFreq + stepFreq)
	{
		inputFreq2  = inputFreq + offsetFreq;
		TwoToneSource(gpibGen1, gpibGen2, level1, inputFreq, level2, inputFreq2);
        tester->WaitmSec(100);  

		dighsb->DefineWaveform(slot, chan, "Wave",StartAdr, N, 1);
		dighsb->Start(slot, chan, "Wave", false);
		float tOut = 50.0e-3; //50ms
		tOut = ((float)N/sampleFreq) * 1.1;
		bool checkTimeout = (dighsb->Wait(slot, chan, tOut) != STISTATUS_OK);
		if(checkTimeout == true)
		{
			str.Format("%s%", "chan%d capture time out", chan);
			tester->DLog(AUTONUM, str);
		}

		// Read out samples from memory using driver
		if(chan == 2)
		{
			dighsb->ReadWaveform(slot, chan, "Wave", NULL, fArray,  N, StartAdr);
		}
		else
			dighsb->ReadWaveform(slot, chan, "Wave", fArray, NULL,  N, StartAdr);
		
		
		dighsb->Stop(slot, chan);
		// Compute Mag FFT of the data:
 		LogdBm(N,50, fArray ,MagTemp);    //calculate dBm of an array waveForm  

		int M  = CalculateBin(N, sampleFreq, &inputFreq);
		if(M > (int)N/2)
		{
			M = N - M;
		}
		int M2 = CalculateBin(N, sampleFreq, &inputFreq2);
		if(M2 > (int)N/2)
		{
			M2 = N - M2;
		}

		double ToiFreq = (2*inputFreq2 - inputFreq);  //calculate TOI frequency
		float toi_dB = ThidrOrderIntercept_dBm(N, M, M2, sampleFreq, MagTemp) ; //calculate TOI power
		tester->WaitmSec(10);
		fprintf(fileHandle,"%10.5f;\t%10.5f;\t%10.5f;\t%10.3f;\t%10.3f;\t%10.3f\n",(inputFreq/1e6),(inputFreq2/1e6),(ToiFreq/1e6),MagTemp[M],MagTemp[M2],toi_dB);
		
		if (dataSave)  //print all bin tone to the file so can use this data to analyze 
		{
			sprintf(fileSave,"%s%6.3f",fileName,(inputFreq/1e6));
			FILE *fileHandle1 = openSaveFile(fileName);
			fprintf(fileHandle1,"\nBin;\tFundMagF1(dBm)\n");
			for(k = 0; k <(int)N/2; k++) 
			{
				fprintf(fileHandle1,"%i;\t%5.2f\n",k,MagTemp[k]);
			
			}
		fclose(fileHandle1);
		}
	}
	
	fclose(fileHandle);
	delete [] MagTemp;
	return testFailed;
}
//====================================================================

BOOL AcTestFunction(int slot, int chan, 
					  DIGHSB_CONN_TYPE connect,
					  DIGHSB_RANGE range, unsigned int N, double sampleFreq,
					  double startFreq, double stopFreq, double stepFreq, char *fileName)
{
	BOOL testFailed	= FALSE;

    N = (16 * 1024);
    unsigned int size = (int) (((stopFreq - startFreq)/stepFreq) + 1 );
	STEPREG chanAdrOffset = 0x0;	
	STEPREG readDataMemHig = 0x0;
	STEPREG readDataMemMid = 0x0;
	STEPREG readDataMemLow = 0x0;

	
	CString chStr;
	CString str;
	CString dStr;
	chStr = "Channel 1 ";
    //double sampleFreq = 0.0 ;
	int k = 0;

	int PBIndex	 = 0;
	int startIndex = 0;
	float ripple = 0.0;
	float threedBFreq = 0.0;

    float *MagTemp		= new float[N/2];
	float * peakArray	= new float[4];

	float** freqArray	= new float*[4];
	float** magArray	= new float*[4]; 
	float** tempArray	= new float*[4];

	for ( int i=0;i<=3;i++ ) 
	{
		freqArray[i]	= new float[size];
		magArray[i]		= new float[size]; 
		tempArray[i]	= new float[size];

	}


	FILE *fileHandle = openSaveFile(fileName);
	if (chan == 2)
	{
		chanAdrOffset = DIGHSB_MEM_ADR_OFFSET;
		chStr = "Channel 2 ";
	}
    
	if (N > ARRAY_SIZE)
	{
		// Number of samples too large!!!
		return testFailed;
	}

    // Select sampling clock:
	if (1) {
	 	sampleFreq = 65.536 MHz; // FR DDS sets the internal sample clock
		dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS, sampleFreq);
		dighsb->SelectClock(slot,DIGHSB_CLKSEL_DDS);
	} 
	else
	{
		dighsb->SelectClock(slot,DIGHSB_CLKSEL_EXT_SYS);  // or DIGHSB_CLKSEL_EXT_DUT
	}

	DIGHSB_FILTER    filter  = DIGHSB_FILTER_BYPASS;
	DigHsbSetOffsetReference(slot,chan,DIGHSB_OFFSET_DAC,0.0);
    dighsb->SetOffsetReference(slot, chan,DIGHSB_OFFSET_DAC,0.0);
	
	float voltP = 0.0;
	float voltM = 0.0;
	//DigHsbSetCompensationDac(slot, chan, DIGHSB_COMPDAC_P, voltP);
	//DigHsbSetCompensationDac(slot, chan, DIGHSB_COMPDAC_M, voltM);

	// Set capture memory start address:
	unsigned int StartAdr = 0x0000;
    //source two tone fron SMIQ generator
    int gpibGen1 = 1; //gpibAddr = 15
	float level1 = 4 dBm;
	double inputFreq   = 10 MHz;
	SmeSetOutput (gpibGen1, inputFreq, level1); //turn on generator for stablize
	SmeGateOn  (gpibGen1);
	tester->WaitmSec(10);  
	
	int index = 0;
	for(index = 0; index<=3 ; index++)
	{
		stopFreq = DIG_PASS_BAND_FRQ[index];
		filter = FILTER_MAP[index];
		fprintf(fileHandle,"\nTESTING FILTER %s\n",FILTERS[index]);
		fprintf(fileHandle,"Index\tFreq1(MHz)\tFundMag(dBm)\tNormFundMag(dBm)\n");
		dighsb->Connect(slot,chan,connect,range,filter);
		tester->WaitmSec(10);
		for(inputFreq = startFreq, k = 0; inputFreq <= stopFreq; inputFreq = inputFreq + stepFreq, k++)
		{
			SmeSetOutput (gpibGen1, inputFreq, level1);
			SmeGateOn  (gpibGen1);
			tester->WaitmSec(15);  
			// Start collecting ADC samples (immediate PC trigger mode):
			dighsb->DefineWaveform(slot, chan, "Wave",StartAdr, N, 1);
			dighsb->Start(slot, chan, "Wave", false);
			float tOut = 50.0e-3; //50ms
			tOut = ((float)N/sampleFreq) * 1.1;
			bool checkTimeout = (dighsb->Wait(slot, chan, tOut) != STISTATUS_OK);
			if(checkTimeout == true)
			{
				str.Format("%s%", "chan%d capture time out", chan);
				tester->DLog(AUTONUM, str);
			}

			// Read out samples from memory using driver
			//dighsb->ReadWaveform(slot, chan, StartAdr, N, fArray); //OLD DRIVER
			if(chan == 2)
			{
				dighsb->ReadWaveform(slot, chan, "Wave", NULL, fArray,  N, StartAdr);
			}
			else
				dighsb->ReadWaveform(slot, chan, "Wave", fArray, NULL,  N, StartAdr);
			
			dighsb->Stop(slot, chan);
			float outTHD_dB   = 0.0;
			float outSINAD_dB = 0.0; 
			float outSNHR_dB  = 0.0; 
			float outSFDR_dB  = 0.0;
			bool  dataSave	  = true;
		
			float *pwrSpec = new float[N/2];

			int M  = CalculateBin(N, sampleFreq, &inputFreq);
				
			AC(N, M, fArray, sampleFreq, inputFreq, 
					outTHD_dB, outSINAD_dB, outSNHR_dB, outSFDR_dB, pwrSpec,
					dataSave,	fileName);
			tester->WaitmSec(10);

			fprintf(fileHandle,"%6d\t%10.5f\t%6.3f\t%6.3f\t%6.3f\t%6.3f\n",k,(inputFreq/1e6), 
								outTHD_dB, outSINAD_dB, outSNHR_dB, outSFDR_dB);			

			str.Format("%s%s%s%s%10.6f%s", chStr, "THD of ",FILTERS[index], "filter at", (inputFreq/1e6), "MHz"); //display to data log 
			tester->DLog(AUTONUM, str, outTHD_dB, -100, -50, U_dBm);
			str.Format("%s%s%s%s%10.6f%s", chStr, "SINAD of ",FILTERS[index], "filter at", (inputFreq/1e6), "MHz"); //display to data log 
			tester->DLog(AUTONUM, str, outSINAD_dB, 50, 100, U_dBm);
			str.Format("%s%s%s%s%10.6f%s", chStr, "SNHR of ",FILTERS[index], "filter at", (inputFreq/1e6), "MHz"); //display to data log 
			tester->DLog(AUTONUM, str, outSNHR_dB, 50, 100, U_dBm);
			str.Format("%s%s%s%s%10.6f%s", chStr, "SFDR of ",FILTERS[index], "filter at", (inputFreq/1e6), "MHz"); //display to data log 
			tester->DLog(AUTONUM, str, outSFDR_dB, 50, 100, U_dBm);
		}
		
	}
	fclose(fileHandle);
	delete [] MagTemp;
	delete [] peakArray;
	for ( int i = 0;i<=3;i++ ) 
	{
		delete [] freqArray[i];
		delete [] magArray[i];
		delete [] tempArray[i];
		
	}
		delete [] freqArray;
		delete [] magArray ;
		delete [] tempArray;
		
 return testFailed;
}

//====================================================================

BOOL AcArrayTestFunction(int slot, int chan, 
					  DIGHSB_CONN_TYPE connect,
					  DIGHSB_RANGE range, unsigned int N, double sampleFreq,
					  const doubleArray& inFreq, char *fileName)
{
	int FPGA = 0; 
	int  FpgaRev = 0; 

	CString chStr = "Channel 1 ";
	CString str;
	
	char  promptBuff[128];
	unsigned int result = 0;
	
	BOOL testFailed	= FALSE;
    int size = sizeof(inFreq)/sizeof(inFreq[0]);      
    N = (64 * 1024);

	
	int k = 0;
	int PBIndex	 = 0;
	int startIndex = 0;
	float ripple = 0.0;
	float threedBFreq = 0.0;
			
//	sprintf(promptBuff, "Connect EXTERNAL FILTER to %s on channel %d",EXT_FILTER_CONN[3],chan);
    //Generate folder base on serial number of a board
	StiFlashHeader  dighsbHeader;
	char  serBuff[10];
	char  *pathBuff = new char[256];
	if (dighsb->ReadEEPromHeader(slot, dighsbHeader) != STISTATUS_ERROR)
	{
		sprintf(serBuff,"%9s", dighsbHeader.GetSerialNumber());
		sprintf(pathBuff,"%s","c:\\CXTester\\Dlog\\DIGHSB\\");
		folderGenerate(pathBuff, serBuff, DIGHSB); 
	}
	else
	{ 
		char *buffer = new char [128];
		sprintf(buffer,"Board Infor in SLOT %d Can Not Be Read", slot);
		ShowTraceMessage (buffer, MESSAGE_TYPE_ERROR);
		delete [] buffer;
	}
 	FILE *fileHandle = openSaveFile(fileName, pathBuff);
	delete [] pathBuff;	
	printBoardInforToFile(slot, fileHandle, DIGHSB);


	if (chan == 2)
	{
		chStr = "Channel 2 ";
	}
    
	if (N > ARRAY_SIZE)
	{
		// Number of samples too large!!!
		return testFailed;
	}

    // Select sampling clock:

	sampleFreq = 65.536 MHz; // FR DDS sets the internal sample clock
	dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS, sampleFreq);
	
	DIGHSB_FILTER    filter  = DIGHSB_FILTER_BYPASS;
	dighsb->SetOffsetReference(slot, chan,DIGHSB_OFFSET_GND,0.0);
	
	//float voltP = 0.0;
	//float voltM = 0.0;
	//DigHsbSetCompensationDac(slot, chan, DIGHSB_COMPDAC_P, voltP);
	//DigHsbSetCompensationDac(slot, chan, DIGHSB_COMPDAC_M, voltM);

	// Set capture memory start address:
	unsigned int StartAdr = 0x0000;
    
	//initial setup for generator 
    int gpibGen1 = 1; //gpibAddr = 15
	float level1 = 10 dBm;
	double inputFreq   = 10 MHz; 
	SmeSetOutput (gpibGen1, inputFreq, level1); //turn on generator for stablize
	SmeGateOn  (gpibGen1);
	tester->WaitmSec(10);  
	
		fprintf(fileHandle,"Freq(MHz)\tPath\t(dB)\tTHD(dB)\t\tSINAD(dB)\tSNHR(dB)\tSFDR(dBc)\n");
		for(k = 0; k< size; k++)
		{
			inputFreq = inFreq[k];
			SmeSetOutput (gpibGen1, inputFreq, level1);
			SmeGateOn  (gpibGen1);
			tester->WaitmSec(15);  			
			//promt to connect external filter base on input frequency
			if(k == 0)
			{
				sprintf(promptBuff, "Connect EXTERNAL FILTER to %s on channel %d",EXT_FILTER_CONN[0],chan);
				result = tester->PromptBox(promptBuff, PB_YESNO);
			}
			else if(k==1)
			{
				sprintf(promptBuff, "Connect EXTERNAL FILTER to %s on channel %d",EXT_FILTER_CONN[1],chan);
				result = tester->PromptBox(promptBuff, PB_YESNO);
			}
			else if(k<=4)
			{
				sprintf(promptBuff, "Connect EXTERNAL FILTER to %s on channel %d",EXT_FILTER_CONN[2],chan);
				result = tester->PromptBox(promptBuff, PB_YESNO);
			}
			else if(k<=6)
			{
				sprintf(promptBuff, "Connect EXTERNAL FILTER to %s on channel %d",EXT_FILTER_CONN[3],chan);
				result = tester->PromptBox(promptBuff, PB_YESNO);
			}
			else if(k==7)
			{
				sprintf(promptBuff, "Connect EXTERNAL FILTER to %s on channel %d",EXT_FILTER_CONN[4],chan);
				result = tester->PromptBox(promptBuff, PB_YESNO);
			}
		    
			else if(k==8)
			{
				sprintf(promptBuff, "Connect EXTERNAL FILTER to %s on channel %d",EXT_FILTER_CONN[5],chan);
				result = tester->PromptBox(promptBuff, PB_YESNO);
			}
			else if(k==9)
			{
				sprintf(promptBuff, "Connect EXTERNAL FILTER to %s on channel %d",EXT_FILTER_CONN[6],chan);
				result = tester->PromptBox(promptBuff, PB_YESNO);
			}
			else 
			{
				//sprintf(promptBuff, "Connect EXTERNAL FILTER to %s on channel %d",EXT_FILTER_CONN[7],chan);
				//result = tester->PromptBox(promptBuff, PB_YESNO);

			}

			int index = 0;
			for(index = 0; index<=3; index++)
			{
				filter = FILTER_MAP[index];
				dighsb->Connect(slot,chan,connect,range,filter);
				tester->WaitmSec(10);

				dighsb->DefineWaveform(slot, chan, "Wave",StartAdr, N, 1);
				dighsb->Start(slot, chan, "Wave", false);
				float tOut = 50.0e-3; //50ms
				tOut = ((float)N/sampleFreq) * 1.1;
				bool checkTimeout = (dighsb->Wait(slot, chan, tOut) != STISTATUS_OK);
				if(checkTimeout == true)
				{
					str.Format("%s%", "chan%d capture time out", chan);
					tester->DLog(AUTONUM, str);
				}

				// Read out samples from memory using driver
				//dighsb->ReadWaveform(slot, chan, StartAdr, N, fArray); //OLD DRIVER
				if(chan == 2)
				{
					dighsb->ReadWaveform(slot, chan, "Wave", NULL, fArray,  N, StartAdr);
				}
				else
					dighsb->ReadWaveform(slot, chan, "Wave", fArray, NULL,  N, StartAdr);
		
				dighsb->Stop(slot, chan);
				float *MagTemp1		= new float[N/2];
				LogdBm(N,50, fArray ,MagTemp1);  //add for debug only
				delete [] MagTemp1;

				float outTHD_dB   = 0.0;
				float outSINAD_dB = 0.0; 
				float outSNHR_dB  = 0.0; 
				float outSFDR_dB  = 0.0;
				bool  dataSave	  = true;
			
				int M  = CalculateBin(N, sampleFreq, &inputFreq);
				float *pwrSpec = new float[N/2];
				AC(N, M, fArray, sampleFreq, inputFreq, outTHD_dB, outSINAD_dB, 
							outSNHR_dB, outSFDR_dB, pwrSpec,	dataSave, fileName);
				delete [] pwrSpec;
				
				fprintf(fileHandle,"%10.5f\t%s\t%6.3f\t\t%6.3f\t\t%6.3f\t\t%6.3f\n",(inputFreq/1e6),FILTERS[index], 
									outTHD_dB, outSINAD_dB, outSNHR_dB, outSFDR_dB);			

				str.Format("%s%s%s%s%10.6f%s", chStr, "THD of ",FILTERS[index], "filter at", (inputFreq/1e6), "MHz"); //display to data log 
				tester->DLog(AUTONUM, str, outTHD_dB, -100, -50, U_dB);
				str.Format("%s%s%s%s%10.6f%s", chStr, "SINAD of ",FILTERS[index], "filter at", (inputFreq/1e6), "MHz"); //display to data log 
				tester->DLog(AUTONUM, str, outSINAD_dB, 50, 100, U_dB);
				str.Format("%s%s%s%s%10.6f%s", chStr, "SNHR of ",FILTERS[index], "filter at", (inputFreq/1e6), "MHz"); //display to data log 
				tester->DLog(AUTONUM, str, outSNHR_dB, 50, 100, U_dB);
				str.Format("%s%s%s%s%10.6f%s", chStr, "SFDR of ",FILTERS[index], "filter at", (inputFreq/1e6), "MHz"); //display to data log 
				tester->DLog(AUTONUM, str, outSFDR_dB, 50, 100, U_dBc);
				if(k >= 7)  //skip testing filter at frequency higer than cutoff Freq
				{
					index = 4;
				}
			}
	}
	fclose(fileHandle);
	return testFailed;
}

//---------Config mem address
void configMemAddr( int slot, int chan, unsigned int length, unsigned int startAdr)
{
	STEPREG dig_chan_offset = 0x000;
	STEPREG dig_mem_port_offset = 0x104;
	if (chan == 2)
	{
		dig_chan_offset     = 0x080;
		dig_mem_port_offset = 0x184;
	}

	unsigned int lengthLo;
	unsigned int lengthHi;
	unsigned int startAdrLo;
	unsigned int startAdrHi;
	unsigned int lengthTemp;
	lengthTemp     = length/4 - 1;
    unsigned int startAdrTemp   = startAdr/4;
    startAdrHi  = ((STEPREG) ((startAdrTemp & 0x7f0000) >> 16));
    startAdrLo  = ((STEPREG) ((startAdrTemp & 0x00ffff)      ));
	lengthHi    = ((STEPREG) ((lengthTemp & 0x7f0000) >> 16));
	lengthLo    = ((STEPREG) ((lengthTemp & 0x00ffff)      ));

	tester->WaitmSec(10);
	dighsb->WriteRegister(slot, (DIGHSB_MEMDMA_LEN_L + dig_chan_offset), lengthLo); //write leng_lo
	tester->WaitmSec(10);
	dighsb->WriteRegister(slot, (DIGHSB_MEMDMA_LEN_H + dig_chan_offset), lengthHi);	//write leng_hi
	tester->WaitmSec(10);
	dighsb->WriteRegister(slot, (DIGHSB_MEMDMA_ADDR_L + dig_chan_offset),  startAdrLo); //write addr_lo
	tester->WaitmSec(10);
	dighsb->WriteRegister(slot, (DIGHSB_MEMDMA_ADDR_H + dig_chan_offset),  startAdrHi); //write addr_hi
	tester->WaitmSec(10);
	//dighsb->WriteRegister(slot, (DIGHSB_MEMDMA_RST + dig_chan_offset), 1); //resetmemDMA 
	//tester->WaitmSec(10);
}

//---Config DSPDMA--------------------
void configDSPDMA(int slot, int chan, unsigned int N, bool singleMode, int dataMode, int loopCount)
{ 
	unsigned int length     = N -1 ;
	STEPREG dsplengthHi = 0x0000;
	STEPREG dsplengthLo = 0x0000;	
	dsplengthHi = ((STEPREG) ((length & 0x7f0000) >> 16));
	dsplengthLo = ((STEPREG) ((length & 0x00ffff)      ));

	STEPREG dig_chan_offset = 0x000;
	STEPREG dig_mem_port_offset = 0x104;
	STEPREG readReg  = 0x0000;

	if (chan == 2)
	{
		dig_chan_offset     = 0x080;
		dig_mem_port_offset = 0x184;
	}

	int mode = 0;
	if(singleMode == true)
	{	
		mode = 1;
	}
	//---Select normal mode or single mode
	dighsb->WriteRegister(slot, DIGHSB_DSPDMA_MODE + dig_chan_offset, mode); //NORMAL MODE
	dighsb->WriteRegister(slot, DIGHSB_DSPDMA_LOOP_LEN  + dig_chan_offset, loopCount);	
	dighsb->WriteRegister(slot, DIGHSB_DSPDMA_SMP_LEN_H + dig_chan_offset, dsplengthHi);
	dighsb->WriteRegister(slot, DIGHSB_DSPDMA_SMP_LEN_L + dig_chan_offset, dsplengthLo);
	
	//---Select DSP MODE for data Type
	dighsb->ReadRegister(slot, DIGHSB_DSPDAT_MODE + dig_chan_offset, &readReg);
	dataMode = dataMode | readReg ;
	dighsb->WriteRegister(slot, DIGHSB_DSPDAT_MODE + dig_chan_offset, dataMode);

}
//===================================================================
void read32_peek_poke_NewFirm(int slot, int chan, int totalCount, float *flArray)
{
	unsigned short dig_chan_offset = 0x0;
    unsigned short *readArray      = new unsigned short[totalCount];
	unsigned long  *make32		   = new unsigned long[totalCount/2];
	int n = 0;
	if(chan == 2)
	{
		dig_chan_offset = 0x80;
	}
	dighsb->WriteRegister(slot, (DIGHSB_MEMDMA_RD + dig_chan_offset),  1); //Read Command from MEM

	for(n= 0; n<totalCount; n++)
	{
		dighsb->WriteRegister(slot, (DIGHSB_MEMPRT_DATA + dig_chan_offset),  readArray[n]); //Write TO MEM PORT
	}
	for(n = 0; n<totalCount; n++)
	{
		make32[n] =  (readArray[2*n]<<8) | (readArray[2*n + 1]) ;
        if ( make32[n] <= 0x7FFFFFFF)
            flArray[n] = ((float)make32[n])/((float)0x80000000);
        else
        {
            make32[n] = (~make32[n] & 0x7FFFFFFF)+1;
            flArray[n] = -((float)make32[n])/((float)0x80000000);  
        }
	}
	delete[] readArray;
	delete[] make32;
}

//===================================================================
void read16Binary_peek_poke_NewFirm(int slot, int chan, int totalCount, unsigned short *readArray)
{
	unsigned short dig_chan_offset = 0x0;
  	int n = 0;
	if(chan == 2)
	{
		dig_chan_offset = 0x80;
	}
	dighsb->WriteRegister(slot, (DIGHSB_MEMDMA_RD + dig_chan_offset),  1); //Read Command from MEM

	for(n= 0; n<totalCount; n++)
	{
		dighsb->WriteRegister(slot, (DIGHSB_MEMPRT_DATA + dig_chan_offset),  readArray[n]); //Write TO MEM PORT
	}
}
//==============================================
void read16_put32_NewFirm(int slot, int chan, int totalCount, float *flArray)
{
	//Real16 = 
	int   localCount = totalCount;
	unsigned short dig_chan_offset = 0x0;
    unsigned short *readArray      = new unsigned short[totalCount*2];
	unsigned long  *make32		   = new unsigned long[totalCount];
	int n = 0;
	dighsb->ReadBinary16BitDataByAddress(slot, chan, 0, 2*totalCount, readArray, 0);

	for(n = 0; n<totalCount; n++)
	{
		make32[n] =  (readArray[2*n]<<16) | (readArray[2*n + 1]) ;
        if ((float)(make32[n]) > 2147483647) //(2^31-1) or 0x7FFFFFFF
		{
            flArray[n] = (float)(make32[n]) - 4294967296.0 ; //((float)0x80000000);
		}
		else
		{
            flArray[n] = (float)(make32[n]);  
        }
		flArray[n] = flArray[n]/4294967296.0; 
	}
	
	delete[] readArray;
	delete[] make32;
}
//=====================================================================
void read16_put32_NewFirm(int slot, int chan, int totalCount, double *flArray)
{
	//Real16 = 
	int   localCount = totalCount;
	unsigned short dig_chan_offset = 0x0;
    unsigned short *readArray      = new unsigned short[totalCount*2];
	unsigned long  *make32		   = new unsigned long[totalCount];
	int n = 0;
	dighsb->ReadBinary16BitDataByAddress(slot, chan, 0, 2*totalCount, readArray, 0);

	for(n = 0; n<totalCount; n++)
	{
		make32[n] =  (readArray[2*n]<<16) | (readArray[2*n + 1]) ;
        if ((double)(make32[n]) > 2147483647) //(2^31-1) or 0x7FFFFFFF
		{
            flArray[n] = (double)(make32[n]) - 4294967296.0 ; //((float)0x80000000);
		}
		else
		{
            flArray[n] = (double)(make32[n]);  
        }
		flArray[n] = flArray[n]/4294967296.0; 
	}
	
	delete[] readArray;
	delete[] make32;
}
//=====================================================================
void read16_putComplex32_NewFirm(int slot, int chan, unsigned long address, int totalCount, float *flArray)
{
	int   localCount = totalCount;
	unsigned short dig_chan_offset = 0x0;
    
	
	unsigned short *readArray      = new unsigned short[4*totalCount];
	unsigned long  *make32		   = new unsigned long[totalCount*2];
	unsigned long  temp32		   = 0x00000000;
	int n = 0;
	
	
	dighsb->ReadBinary16BitDataByAddress(slot, chan, address, 4*totalCount, readArray, 0);


	for(n = 0; n<totalCount*2; n++)
	{
		make32[n] =  (readArray[2*n]<<16) | (readArray[2*n + 1]) ;
        /*if ((float)(make32[n]) > 2147483647.0)
		{
            flArray[n] = (float)(make32[n]) - 4294967296.0 ; //((float)0x80000000);
		}
		else
		{
            flArray[n] = (float)(make32[n]);  
        }
		flArray[n] = flArray[n]/4294967296.0; ///2147483648.0;*/
        if ( make32[n] <= 0x7FFFFFFF)
           flArray[n] = ((float)make32[n])/((float)0x80000000);
        else
        {
           temp32 = ~make32[n];
		   temp32 = (temp32 & 0x7FFFFFFF)+1;
           flArray[n] = -((float)temp32)/((float)0x80000000);
        }

	}
	
	delete[] readArray;
	delete[] make32;
}
//============================================================================
void configUTP (int slot, int chan, unsigned int UTPlength, int utpNumAvg, bool testReg = false)
{
	unsigned int length = UTPlength - 1;
	STEPREG UTPlengthHi = 0x0000;
	STEPREG UTPlengthLo = 0x0000;	
	UTPlengthHi = ((STEPREG) ((length & 0x7f0000) >> 16));
	UTPlengthLo = ((STEPREG) ((length & 0x00ffff)      ));
	STEPREG readReg  = 0x0000;
	STEPREG dataMode = 0x0000;

	STEPREG dig_chan_offset = 0x000;
	if (chan == 2)
	{
		dig_chan_offset     = 0x080;
	}

	int mode = 0;
	//---Select normal mode or single mode
	dighsb->WriteRegister(slot, DIGHSB_DSPDAT_NUM_AVG   + dig_chan_offset, (utpNumAvg -1));	
	dighsb->WriteRegister(slot, DIGHSB_DSPDAT_UTP_LEN_H + dig_chan_offset, UTPlengthHi);
	dighsb->WriteRegister(slot, DIGHSB_DSPDAT_UTP_LEN_L + dig_chan_offset, UTPlengthLo);
	
	//---Select DSP MODE for data Type
	dighsb->ReadRegister(slot, DIGHSB_DSPDAT_MODE + dig_chan_offset, &readReg);
	if(testReg == true) //test mode WITH TEST DATA REGISTER
	{
		dataMode = readReg | 0xC0; //0x60;
	}
	else //UTP ONLY
	{
		dataMode = readReg | 0x40;
	}
	dighsb->WriteRegister(slot, DIGHSB_DSPDAT_MODE + dig_chan_offset, dataMode);
}

