// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "digHsbTest.h"
#include "DspHsbCommon.h"
#include "Rf16/RfGenArr.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern IDRIVERS_API CRfGenArr RfGenerators;
extern "C" TESTAPP_API void DigFIR() 
{
float toneArray[18] = {12.5e6, 13.0e6, 14.0e6, 15.5e6,  16.40e6, 16.6e6, 17.0e6, 17.5e6, 18.0e6, 18.5e6, 
						18.8e6, 19.8e6, 19.9e6, 20e6, 22.0e6, 23.75e6, 25.5e6, 49.5e6}; 

	//float toneArray[10] = {12.5e6, 13.5e6, 14.5e6,  15.55e6, 16.1e6, 16.25e6, 17.25e6, 18.25e6, 19.25e6, 20.25e6}; 
//float toneArray[22] = {1.1e6, 2.1e6, 3.1e6,  5.1e6, 10.1e6, 12.1e6, 13.1e6, 22.1e6, 23.1e6, 24.1e6, 25.1e6, 
//					   26.1e6, 27.1e6, 28.1e6, 29.1e6, 30.1e6, 31.1e6, 32.1e6, 33.1e6, 34.1e6, 35.1e6, 36.1e6};
float fundLoLimit[4][22] ={ {-5.0, -5.0, -5.0, -5.0, -5.0, -7.0, -12.0, -20.0, -30.0, -55.0, -65.0,
						     -90.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0},
							{-5.0, -5.0, -5.0, -5.0, -5.0, -5.0, -150.0, -150.0, -150.0, -150.0, -150.0,
						     -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0},
							{-5.0, -5.0, -5.0,  -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0,
						     -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0},
 							{-5.0, -5.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0,
							 -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0}};

float fundHiLimit[22] ={11.0, 11.0, 11.0, 11.0, 11.0, 11.0, 11.0, 11.0, 11.0, 11.0, 
						11.0, 11.0, 11.0, 11.0, 11.0, 11.0, 11.0, 11.0, 11.0, 11.0, 11.0, 11.0};
float snhrLoLimit = 50;
float snhrHiLimit = 120;
int freqArraySize = 18;//10; //22; //10


    CString strNote      = tester->GetModeVarString("NOTE");
	CString strName      = tester->GetParmString("TESTNAME");
	BOOL    dualChan     = tester->GetParmBool("DUALCHAN");
	BOOL    extClk       = tester->GetParmBool("EXT_CLK");

	float clockWait   = tester->GetParmFloat("ClockWait");
	float startWait   = tester->GetParmFloat("StartWait");
	float connectWait = tester->GetParmFloat("ConnectWait");
	int slot = 8;  slot	= GetSlotNumber(DIGHSB);
	int chan = 1;  chan = tester->GetParmInt("CHANNEL");
	float binResolution = tester->GetParmFloat("BIN_RESOLUTION");
	
	int awgSlot = GetSlotNumber(AWGHSB);
    int awgChan = tester->GetParmInt("CHANNEL");

	float upLimit = 80;
	float loLimit = 57;
	float LoLowLimit   = -100;
	float LoHiLimit	   = -20;
	double tempInputFreq = 0.0;


	//chan = 1;
    int N = 131072; //(64 * 1024);
	float *MagTemp;
	float *MagSpec;

	CString chStr;
	CString str;
	CString dStr;
	chStr = "Channel_1 ";
    if (chan == 2) {chStr = "Channel_2 ";}

	double sampleFreq = 0.0 ;
	unsigned int StartAdr = 0x0000; // Set capture memory start address
	bool  dataSave	  = true;
	char  fileSave[50];

	StiFlashHeader  dighsbHeader;
	char  serBuff[10];
	char  pathBuff[512];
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
	
	sprintf(fileSave,"%s%s%s%s%d",strNote,serBuff,strName,"_ch",chan);
	if(dualChan)
	{
		sprintf(fileSave,"%s%s%s%s",strNote,serBuff,strName,"dualChan");
		chStr = "Channel 1& 2 ";
	}
	FILE *fileHandle = openSaveFile(fileSave,pathBuff);
	//delete [] pathBuff;	
	printBoardInforToFile(slot, fileHandle, DIGHSB);

	str.Format("%s", chStr); //display to data log 
	tester->DLog(AUTONUM, str);	
 
//setup generator-------------------------------------------
	int gpibGen1 = 1; //gpibAddr = 15
	float level1 = 10 dBm;
	double inputFreq  = toneArray[0];
	//RfGenerators.SetOutput( inputFreq, level1, CRfGenAssgn(FuncLO, SideUnkn) );
	AwgHsbDdsSetFrequency(awgSlot,AWGHSB_FREQ_DDS, inputFreq);
	
//setup dig connect-----------------------------------------
	if (N > ARRAY_SIZE)
	{
		// Number of samples too large!!!
		return;
	}

	dighsb->SetOffsetReference(slot, chan,DIGHSB_OFFSET_GND,0.0);	
	tester->WaitmSec(10);
	DIGHSB_RANGE	 range   = DIGHSB_RANGE_1_25V;//DIGHSB_RANGE_875MV;//;//DIGHSB_RANGE_400MV;//;//DIGHSB_RANGE_200MV;// //DIGHSB_RANGE_625MV;//DIGHSB_RANGE_75MV;//DIGHSB_RANGE_150MV;////DIGHSB_RANGE_400MV;//  //gain x1
	DIGHSB_CONN_TYPE connect = DIGHSB_CONN_COAX_USER;//DIGHSB_CONN_DUT_SE_P_B;//DIGHSB_CONN_ABUS_SE_P;//;DIGHSB_CONN_DUT_DIFF_B;//DIGHSB_CONN_DUT_SE_P_B ;//
	DIGHSB_FILTER    filter  = DIGHSB_FILTER_22MHZ;//DIGHSB_FILTER_BYPASS;  //DIGHSB_FILTER_40MHZ, DIGHSB_FILTER_28MHZ, 
	dighsb->Connect(slot,chan,connect,range,filter); //connect both chan1 and chan2 to have 50ohm terminate
	//dighsb->Connect(slot,2,connect,range,filter);

	tester->WaitmSec(connectWait);
	tester->WaitmSec(100); //wait 

//---Select sampling clock--------------------------------------
	if ( !extClk )
	{
		//DigHsbSet10MHzClock(slot,DIGHSB_EXT_10MHZ);
		sampleFreq = tester->GetParmFloat("SAMPLE_CLK"); //90.0e6; // sets the internal sample clock
		dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS, sampleFreq);
	} 
	else
	{
		DigHsbSet10MHzClock(slot,DIGHSB_INT_10MHZ);
		DigHsbSet10MHzClock(slot,DIGHSB_EXT_10MHZ);
		dighsb->SelectClock(slot,DIGHSB_CLKSEL_EXT_SYS);  // or DIGHSB_CLKSEL_EXT_DUT
	}
	tester->WaitmSec(clockWait);
	
//set bin res and N------------------------------------------------------------
	//inputFreq  = toneArray[0];
    N = (int)(sampleFreq /1000);// binResolution);///50; ///20; //to has bin of tone = inputFreq/1000		
	float ff = sampleFreq/N;

//---Without FIR--------------------------------------------------
	dighsb->DefineWaveform(slot, chan, "Wave",StartAdr, N, 1);
	dighsb->Start(slot, chan, "Wave", false, false, 1);
	float tOut = 50.0e-3; //50ms
	tOut = ((float)N/sampleFreq) * 5.0;
	bool checkTimeout = (dighsb->Wait(slot, chan, tOut) != STISTATUS_OK);
	if(checkTimeout == true)
	{
		str.Format("Chan.%d capture time out", chan);
		tester->DLog(AUTONUM, str);
	}
	bool sixteenBits = 1;
	// Read out samples from memory using driver
	if(chan == 2)
	{
		dighsb->ReadWaveform(slot, chan, "Wave", NULL, fArray) ;//,  N, StartAdr, sixteenBits);
	}
	else
		dighsb->ReadWaveform(slot, chan, "Wave", fArray, NULL) ;//,  N, StartAdr, sixteenBits);
	//dighsb->Stop(slot, chan);
// Compute Mag FFT of the data:
	MagTemp  = new float[(int)N/2];
	LogdBm(N,50, fArray ,MagTemp);
	float *freqArray = new float[(int)N/2];
	int k = 0;
	for(k = 0 ; k<((int)N/2); k++)
	{
		freqArray[k] = (float)k*ff;
	}
    tempInputFreq = inputFreq;
	int M  ;//= CalculateBin(N, sampleFreq, &tempInputFreq);
	bool rmsBool = false;
	//MagSpec  = new float[(int)(N/2)];
	//Magfft (N, rmsBool, fArray ,MagSpec); //get Magfft array 
	float outSNHR_dB ;//    = SNHR (N, M, MagSpec, 1);   
	//delete[] MagSpec;			

	//DigHsbZeroMemory (slot, chan); //zero memory
	ArraySet (N, fArray, 0.0 );		//zero array
	//delete[] MagTemp;

//---Using DDC AND FIR section----------------------------------------------------
	//define waveform and point to use FIR--- 
	sixteenBits = 0;
	int DecRatio = tester->GetParmInt("DEC_RATIO");
	int startDec = 1;
	int stopDec  = 4;
    int index    = 0;
	for(index = startDec; index<stopDec; index++)
	{
		sampleFreq = tester->GetParmFloat("SAMPLE_CLK"); 
		dighsb->SetSampleRate(slot, DIGHSB_CLKSEL_DDS, sampleFreq);//DecRatio);
		DecRatio = (int)(pow(2.0,index));
		N = (int)(sampleFreq/ binResolution); //
		int tempN  = (int)(N/DecRatio);
		//setup decimation FIR filter
		dighsb->SetDecimationRatio(slot, chan, DecRatio);
		tester->WaitmSec(10);

		//delare variable for utp average 	
		float *avgArray = new float[tempN+1];
		int utpCount = 25;
		if(sampleFreq <= 15e6)
		{
			utpCount = 50;
		}
		if((tempN*utpCount)>(8*1024*1024)) //if number of Point > 8M
		{
			str.Format("Chan.%d Can't capture more than 8M ", chan);
			tester->DLog(AUTONUM, str);
			return;
		}
		dighsb->DefineWaveform(slot, chan, "Wave",StartAdr, (tempN*utpCount), 1,sixteenBits);

		//--print file header file and hardware setup status--------------------------
		str.Format("Chan.%d Decimation by %d", chan, DecRatio);
		tester->DLog(AUTONUM, str);

		fprintf(fileHandle,"\nChan %d Decimation by %d\n", chan, DecRatio);
		fprintf(fileHandle,"\nFs = %6.3fMHz; N = %10d\n", (sampleFreq/1e6), tempN);
		fprintf(fileHandle,"\nInputFreq(MHz)\t\tFundMag(dBm)\n");

		unsigned short regVal = 1;
		float *fund_dB= new float[freqArraySize];
		MagTemp  = new float[(int)tempN/2];
		
		for(k = 0; k< freqArraySize; k++)
		{
			inputFreq = toneArray[k];// + 2343.75 *100;
			//RfGenerators.SetOutput( inputFreq, level1, CRfGenAssgn(FuncLO, SideUnkn) );
			AwgHsbDdsSetFrequency(awgSlot,AWGHSB_FREQ_DDS, inputFreq);
			tester->WaitmSec(100);
			dighsb->Start(slot, chan, "Wave", false, false, 1);
			tOut = (float)((tempN*utpCount)/sampleFreq) * 10.0;
			checkTimeout = (dighsb->Wait(slot, chan, tOut) != STISTATUS_OK);
			if(checkTimeout == true)
			{
				str.Format("Chan.%d capture time out", chan);
				tester->DLog(AUTONUM, str);
			}

			//dighsb->Stop(slot, chan);
			// Read out samples from memory using driver
			if(chan == 2)
			{
				dighsb->ReadWaveform(slot, chan, "Wave", NULL, fArray);//,  (tempN*utpCount), StartAdr, sixteenBits);
			}
			else
				//read16_putComplex32_NewFirm(slot, chan, 0, tempN*utpCount, fArray);
				//read16_put32_NewFirm(slot, chan, tempN*utpCount, fArray);
				dighsb->ReadWaveform(slot, chan, "Wave", fArray, NULL);//,  (tempN*utpCount), StartAdr, sixteenBits);
			
			UTPAverage(utpCount, (tempN*utpCount), fArray, avgArray); 
			
			LogdBm(tempN,50, avgArray ,MagTemp);
			tempInputFreq = inputFreq;
			M  = CalculateBin(tempN, (int)(sampleFreq/DecRatio), &tempInputFreq);
			//M  = CalculateBin((int)(N/DecRatio), (int)(sampleFreq/DecRatio), &tempInputFreq);

			fund_dB[k]    = MagTemp[M];
			if(fund_dB[k]<-200){fund_dB[k] = -150;}	//prevent large negative number		
			if(k<=2)
			{
				MagSpec  = new float[(int)(tempN/2)];
				Magfft (tempN, rmsBool, fArray ,MagSpec); //get Magfft array 
				//float outSNHR_dB = SINAD ((int)(N/16), M, MagSpec);
				outSNHR_dB     = SNHR (tempN, M, MagSpec, 1);   
				//float noise_dB = noisePower (tempN, N, MagSpec, 1);
				delete[] MagSpec;
			}
		//---print out Real information-----------------
			fprintf(fileHandle,"%10.5f\t\t%10.5f\n",(inputFreq/1e6),fund_dB[k]);
				
			str.Format("%s%s%10.6f%s", chStr, "Fund Power at ", (toneArray[k]/1e6), " MHz");
			if(DecRatio == 2)
			{
				tester->DLog(AUTONUM, str, fund_dB[k], fundLoLimit[0][k], fundHiLimit[k], U_dBm);
			}
			
			if(DecRatio == 4)
			{
				tester->DLog(AUTONUM, str, fund_dB[k], fundLoLimit[1][k], fundHiLimit[k], U_dBm);
			}
			if(DecRatio == 8)
			{
				tester->DLog(AUTONUM, str, fund_dB[k], fundLoLimit[1][k], fundHiLimit[k], U_dBm);
			}
			if(DecRatio == 16)
			{
				tester->DLog(AUTONUM, str, fund_dB[k], fundLoLimit[2][k], fundHiLimit[k], U_dBm);
			}
			if(DecRatio == 32)
			{
				tester->DLog(AUTONUM, str, fund_dB[k], fundLoLimit[3][k], fundHiLimit[k], U_dBm);
			}
			
			if(k <=2)
			{
		 		str.Format("%s%s%10.5f%s", chStr, "Real SNHR at LoFreq ",(toneArray[k]/1e6),"MHz is "); //display to data log 
				tester->DLog(AUTONUM, str, outSNHR_dB, snhrLoLimit, snhrHiLimit,U_dB);
			}
			/*	str.Format("%s%s%10.6f%s", chStr, "Real Fund DC mix Lo at ", (Low_IFFreq/1e6), " MHz");
			tester->DLog(AUTONUM, str, RFund_Lo, LoLowLimit, LoHiLimit, U_dBm);
		*/
		}
		
		//plot freq response of filter to file
		//create a foler 
		//char tChar2[300];
		int flag =  _mkdir(fileSave);
		//_getcwd(tChar2, 400);

		char timeStamp[200];
		char folderName[512];
		struct tm* t;
 		time_t curTime;
		curTime=time(0);
		m t1;
		t=localtime_t(&curTime, &t1);
		sprintf(timeStamp,"%02d-%02d-%02d_%02d-%02d-%02d",t->tm_mon,t->tm_mday,t->tm_year-100,t->tm_hour,t->tm_min,t->tm_sec);

		char plotFilename[550];
		const unsigned int sz = 4;
		bool gridOn = true;
		char Title[200];
		const char *Xlabel,*Ylabel,*X2label,*Y2label ; 
		char FsNLabel[100];

   		sprintf(plotFilename,"%s\\%s\\%s%d_%s.gif",pathBuff,fileSave,"DEC",DecRatio,timeStamp);
		sprintf(Title, "FREQ RESPONSE of Decimation by %d FILTER", DecRatio) ;
		Xlabel = "Frequency";
		Ylabel = "Level (dBm)";
		sprintf(FsNLabel,"DigFs= %6.3fMHz, DigN= %d",(sampleFreq/1e6), tempN) ;
		X2label = FsNLabel;	              
		Y2label = "";

		//SetGNUplotGraphLabels(Title, Xlable, Ylable, gridOn);
		SetGNUplotGraphLabels(Title, Xlabel, X2label, Ylabel, Y2label, gridOn);
		GNUplot(toneArray,  fund_dB, k, plotFilename,false);//"C:/Temp/DutPlot.gif", true );	// create "C:/Temp/out.gif", don't open it
	//---------------------------------------------------------------
		tester->WaitmSec(1);
		delete [] avgArray;
		delete [] MagTemp;
	}
	dighsb->Disconnect(slot, chan);
	fclose(fileHandle);
//---------------------------------------------------------------		
	delete [] freqArray;
	
}
