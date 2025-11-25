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

#include "digHsb/digHsbIdriver.h"
#include "awgHsb/awgHsbIdriver.h"
#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//DWORD procId;			// needed to connect to the plotter
UINT  g_initialized		= FALSE;


extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{   // Executed once when this Program is loaded.
    testExec = testExecutive;   // Do not remove this line.
	procId = GetCurrentProcessId();		// needed to connect to the plotter
    tester = new StiTesterApi(*testExec, *sba); // API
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
   
extern "C" TESTAPP_API BOOL SetupCheckCalVerify(int slot, VERIFY_TYPE type) 
{   // Setup for when slot is specified, and mode variable can be ignored.
    // Ignor or delete if this is not a check / cal program.
    g_slot = slot;
  return FALSE;
}

extern "C" TESTAPP_API BOOL CheckCalVerify(int slot, VERIFY_TYPE type) 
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
					  double stopFreq, double stepFreq, char *fileName)
{
	BOOL testFailed	= FALSE;

    unsigned int N = (32 * 1024);
    unsigned int size = (int) (((stopFreq - startFreq)/stepFreq) + 2 );
	STEPREG chanAdrOffset = 0x0;	
	STEPREG readDataMemHig = 0x0;
	STEPREG readDataMemMid = 0x0;
	STEPREG readDataMemLow = 0x0;

	
	CString chStr;
	CString str;
	CString dStr;
	chStr = "Channel 1 ";
    double dds_fr_freq = 0.0 ;
	int k = 0;

	int filterCount = 4;
	int PBIndex	 = 0;
	int startIndex = 0;
	float ripple = 0.0;
	float threedBFreq = 0.0;
	float fund_dB[4];
    float *MagTemp		= new float[N/2];
	float * peakArray	= new float[filterCount];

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
		memset(freqArray[i],    0, sizeof(float)*size); //fill array with 0
		memset(magArray[i],     0, sizeof(float)*size); //fill array with 0
		memset(dBArray	[i],    0, sizeof(float)*size); //fill array with 0
		memset(tempArray[i],    0, sizeof(float)*size); //fill array with 0
		memset(threedBArray[i], 0, sizeof(float)*size); //fill array with 0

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
	 	dds_fr_freq = 65.536 MHz; // FR DDS sets the internal sample clock
		dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS, dds_fr_freq);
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
	float level1 = 9 dBm;
	double inputFreq   = 500e3;
	SmeSetOutput (gpibGen1, inputFreq, level1); //turn on generator for stablize
	SmeGateOn  (gpibGen1);
	tester->WaitmSec(10);  
	
	int index = 0;
	for(index = 0; index<=3 ; index++)
	{
		filter = FILTER_MAP[index];
		/*if(index>0)
		{
			double tempFreq = pbFreq[index];
			PBIndex  = (int) (pbFreq[index]-500e3)/100e3;
		}*/
		
		fprintf(fileHandle,"\nTESTING FILTER %s\n",FILTERS[index]);
		fprintf(fileHandle,"Index\tFreq1(MHz)\tFundMag(dBm)\tNormFundMag(dBm)\n");
		range = DIGHSB_RANGE_1_25V;		
		//range = DIGHSB_RANGE_875MV;
		dighsb->Connect(slot,chan,connect,range,filter);
		tester->WaitmSec(10);
		//if(index > 0){stopFreq = 150e6;} 
		//fprintf(fileHandle,"Freq1(MHz)\tBypassMag(dBm)\t22LPFMag(dBm)\t28LPFMag(dBm)\t40LPFMag(dBm)\n");
		for(inputFreq = startFreq, k = 0; inputFreq <= stopFreq; inputFreq = inputFreq + stepFreq, k++)
		{
			SmeSetOutput (gpibGen1, inputFreq, level1);
			//SmeGateOn  (gpibGen1);
			tester->WaitmSec(25);  
			
			/*for(index = 0; index<3; index++)
			{
				filter = FILTER_MAP[index];
				dighsb->Connect(slot,chan,connect,range,filter);
				tester->WaitmSec(10);
			*/	// Start collecting ADC samples (immediate PC trigger mode):
				dighsb->Start(slot, chan, StartAdr, (N+1), DIGHSB_TRIGGER_CPU, FALSE);
				tester->WaitmSec(50);
								// Read out samples from memory:
				int i = 0;
				unsigned int Adr = StartAdr;

				dighsb->ReadWaveform(slot, chan, StartAdr, N, fArray);
				

				// Compute Mag FFT of the data:
 				LogdBm(N,50, fArray ,MagTemp);    //calculate dBm of an array waveForm  
				int M  = CalculateBin(N, dds_fr_freq, &inputFreq);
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
			//}	
			fprintf(fileHandle,"%6d\t%10.5f\t%10.3f\t%10.3f\n",k,(inputFreq/1e6), fund_dB[index], dBArray[index][k]);			
		}
			
        //for(index = 0 ; index<= 3; index++)
		//{
		//	
		if(index>0)
		{
			if(stopFreq >= pbFreq[index])
			{
				startIndex = 0;
				double tempFreq = pbFreq[index];
				PBIndex  = (int) (pbFreq[index]-startFreq)/stepFreq; //calculate cut off bin from cut of frequency
			}
			else
			{
				startIndex = 0;
				PBIndex = (k - 1); //pass band index
			}
		}
		else
		{
			startIndex = 0;
			PBIndex = (k-1);

		}
			
			fprintf(fileHandle,"\nTESTING FILTER %s\n",FILTERS[index]); //header
			ripple = FindRipple(startIndex, PBIndex, dBArray[index], peakArray);      //cal ripple
			fprintf(fileHandle,"\nMaxFreq(MHz)\tMinFreq(MHz)\tMaxPeak(dB)\tMinPeak(dB)\tRipple\n"); //header
			fprintf(fileHandle,"%9.4f\t%9.4f\t%8.4f\t%8.4f\t%8.4f\n",   //print to file
					freqArray[index][(int)peakArray[1]],freqArray[index][(int)peakArray[3]],peakArray[0],peakArray[2],ripple);			

			str.Format("%s%s%s", chStr, "Ripple of ",FILTERS[index], "filter"); //display to data log 
			tester->DLog(AUTONUM, str, ripple, 0, 3, U_dBm);
			
			threedBFreq =  Find_dBPoint(k, 3.0, dBArray[index], freqArray[index], threedBArray[index],peakArray);//cal 3dB point
			fprintf(fileHandle,"\n3dBFreq(MHz) = %6.3f\n",threedBFreq);  //print to file
			str.Format("%s%s%s", chStr, "3dB point Frequency of ",FILTERS[index], "filter"); //display to data log
			tester->DLog(AUTONUM, str, (threedBFreq*1e6), pbFreq[index], (pbFreq[index]+1e6), U_MHz);
			
	}
	fclose(fileHandle);
	delete [] MagTemp;
	delete [] peakArray;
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
    double dds_fr_freq = 0.0 ;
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
	 	dds_fr_freq = 65.536 MHz; // FR DDS sets the internal sample clock
		//dighsb->WriteRegister(slot, 0x7A, 0);  // dsp clock domain reset
		dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS, dds_fr_freq);
		dighsb->SelectClock(slot,DIGHSB_CLKSEL_DDS);
	} 
	else
	{
		dighsb->SelectClock(slot,DIGHSB_CLKSEL_EXT_SYS);  // or DIGHSB_CLKSEL_EXT_DUT
	}

/*	// Fill up memory with data:
	dighsb->WriteRegister(slot, DIGHSB_MEM_DATA_H + chanAdrOffset, 0);
	dighsb->WriteRegister(slot, DIGHSB_MEM_DATA_M + chanAdrOffset, 0);
	dighsb->WriteRegister(slot, DIGHSB_MEM_DATA_L + chanAdrOffset, 0x1800); // 0.75 float const

	for (unsigned int Adr = 0; Adr <= N; Adr++)
	{
   		dighsb->WriteRegister(slot, DIGHSB_MEM_ADDR_H + chanAdrOffset, ((Adr & 0x7f0000) >> 16));
		dighsb->WriteRegister(slot, DIGHSB_MEM_ADDR_L + chanAdrOffset, (Adr & 0x00ffff));
		dighsb->WriteRegister(slot, 0x189             + chanAdrOffset, 0);

	}
*/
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
		// Start collecting ADC samples (immediate PC trigger mode):
		dighsb->Start(slot, chan, StartAdr, (N+1), DIGHSB_TRIGGER_CPU, FALSE);
		tester->WaitmSec(10);

/*		// Read out samples from memory:
		int i = 0;
		for (unsigned int Adr = StartAdr; Adr <= (StartAdr + N); Adr++)
		{
   			fArray[i] = 00; //pre fill fArray with 0
			dighsb->WriteRegister (slot, DIGHSB_MEM_ADDR_H + chanAdrOffset, ((Adr & 0x7f0000) >> 16));
			dighsb->WriteRegister (slot, DIGHSB_MEM_ADDR_L + chanAdrOffset, (Adr & 0x00ffff));
			
			dighsb->ReadRegister (slot, 0x189             + chanAdrOffset, &readDataDummy);
			dighsb->ReadRegister (slot, DIGHSB_MEM_DATA_L + chanAdrOffset, &readDataMemLow);

			value = ((float) (readDataMemLow & 0x3fff)) / 8192.0;
			if ((readDataMemLow & 0x2000) != 0) { value = value - 2.0; }
			fArray[i] = value;
			i++;
		}
*/		
		if(chan == 2)
		{
			dighsb->ReadWaveform(slot, chan, StartAdr, N, NULL, fArray);
		}
		else
		{
			dighsb->ReadWaveform(slot, chan, StartAdr, N, fArray, NULL);
		}

		// Compute Mag FFT of the data:

 		LogdBm(N,50, fArray ,MagTemp);    //calculate dBm of an array waveForm  

		int M  = CalculateBin(N, dds_fr_freq, &inputFreq);
		if(M > (int)N/2)
		{
			M = N - M;
		}
		int M2 = CalculateBin(N, dds_fr_freq, &inputFreq2);
		if(M2 > (int)N/2)
		{
			M2 = N - M2;
		}

		double ToiFreq = (2*inputFreq2 - inputFreq);  //calculate TOI frequency
		float toi_dB = ThidrOrderIntercept_dBm(N, M, M2, dds_fr_freq, MagTemp) ; //calculate TOI power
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
					  DIGHSB_RANGE range, unsigned int N, double dds_fr_freq,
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
    //double dds_fr_freq = 0.0 ;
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
	 	dds_fr_freq = 65.536 MHz; // FR DDS sets the internal sample clock
		dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS, dds_fr_freq);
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
		stopFreq = pbFreq[index];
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
				dighsb->Start(slot, chan, StartAdr, (N+1), DIGHSB_TRIGGER_CPU, FALSE);
				tester->WaitmSec(10);			// Read out samples from memory:
				unsigned int Adr = StartAdr;

				if(chan == 2)
				{
					dighsb->ReadWaveform(slot, chan, StartAdr, N, NULL, fArray);
				}
				else
				{
					dighsb->ReadWaveform(slot, chan, StartAdr, N, fArray, NULL);
				}
			
			float outTHD_dB   = 0.0;
			float outSINAD_dB = 0.0; 
			float outSNHR_dB  = 0.0; 
			float outSFDR_dB  = 0.0;
			bool  dataSave	  = true;
		
			float *pwrSpec = new float[N/2];

			int M  = CalculateBin(N, dds_fr_freq, &inputFreq);
				
			AC(N, M, fArray, dds_fr_freq, inputFreq, 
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
					  DIGHSB_RANGE range, unsigned int N, double samplingFreq,
					  const doubleArray& inFreq, char *fileName)
{
	int FPGA = 0; 
	char FpgaName[6]; 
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

	samplingFreq = 65.536 MHz; // FR DDS sets the internal sample clock
	dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS, samplingFreq);
	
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

			// Start collecting ADC samples (immediate PC trigger mode):
				dighsb->Start(slot, chan, StartAdr, (N+1), DIGHSB_TRIGGER_CPU, FALSE);
				tester->WaitmSec(10);			// Read out samples from memory:
				unsigned int Adr = StartAdr;
				if(chan == 2)
				{
					dighsb->ReadWaveform(slot, chan, StartAdr, N, NULL, fArray);
				}
				else
				{
					dighsb->ReadWaveform(slot, chan, StartAdr, N, fArray, NULL);
				}
		
				float *MagTemp1		= new float[N/2];
				LogdBm(N,50, fArray ,MagTemp1);  //add for debug only
				delete [] MagTemp1;

				float outTHD_dB   = 0.0;
				float outSINAD_dB = 0.0; 
				float outSNHR_dB  = 0.0; 
				float outSFDR_dB  = 0.0;
				bool  dataSave	  = true;
			
				int M  = CalculateBin(N, samplingFreq, &inputFreq);
				/*
				if(M > (int)N/2)
				{
					M = N - M;
					if(M<0)	{M = M * (-1);}
				}*/
				float *pwrSpec = new float[N/2];
				AC(N, M, fArray, samplingFreq, inputFreq, outTHD_dB, outSINAD_dB, 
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

