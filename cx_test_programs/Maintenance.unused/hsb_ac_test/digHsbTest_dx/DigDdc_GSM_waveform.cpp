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
extern "C" TESTAPP_API void DigDdc_GSM_waveform() 
{
float toneArray[20] = {5.1e6,  7.1e6, 10.1e6, 15.1e6, 20.1e6, 22.1e6, 23.1e6, 24.1e6, 24.47e6, 25.1e6,
					  26.1e6, 27.1e6,28.1e6, 29.1e6, 30.1e6, 31.1e6, 32.1e6, 33.1e6, 34.1e6,  35.1e6};
int freqArraySize = 20;


    CString strNote      = tester->GetModeVarString("NOTE");
	CString strName      = tester->GetParmString("TESTNAME");
	BOOL    dualChan     = tester->GetParmBool("DUALCHAN");
	BOOL    extClk       = tester->GetParmBool("EXT_CLK");

	float clockWait   = tester->GetParmFloat("ClockWait");
	float startWait   = tester->GetParmFloat("StartWait");
	float connectWait = tester->GetParmFloat("ConnectWait");
	int slot = 8;  slot	= GetSlotNumber(DIGHSB);
	int chan = 1;  chan = tester->GetParmInt("CHANNEL");
	
	int awgSlot = GetSlotNumber(AWGHSB);
    int awgChan = tester->GetParmInt("CHANNEL");

	float upLimit = 80;
	float loLimit = 57;
	float fundLoLimit  = -5.0;
	float fundHiLimit  = 5.0;
	float LoLowLimit   = -100;
	float LoHiLimit	   = -20;

	unsigned int N = 131072; //(64 * 1024);
	CString chStr;
	CString str;
	CString dStr;
	chStr = "Channel_1 ";

//---GSM waveform---------------------------------------------------------
	modulationStandard modStd;
	modStd = MLIB_GSM;
	double minArbSampleRate = 25e6;
	double maxArbSampleRate = 50e6;
	int maxPoints = 4*1024*1024;
	
	defineModulationSourceParameters(modStd, minArbSampleRate, maxArbSampleRate, maxPoints);
	
	float *arrayI, *arrayQ, *arrayZ;
	arrayI = new float[MLIB_SOURCE_ARRAY_SIZE];
	arrayQ = new float[MLIB_SOURCE_ARRAY_SIZE];
	arrayZ = new float[MLIB_SOURCE_ARRAY_SIZE*2];	
	
	createModulationArbData(modStd, MLIB_SOURCE_ARRAY_SIZE, MLIB_SOURCE_OSF, false ,arrayI, arrayQ);
	QuadratureModulator (MLIB_SOURCE_ARRAY_SIZE, 4, 0.0, arrayI ,arrayQ ,arrayZ);

	float *Mag  = new float[MLIB_SOURCE_ARRAY_SIZE];
	LogdBm((int)(2*MLIB_SOURCE_ARRAY_SIZE),50, arrayZ ,Mag);
	
//---delare variable---------------------------------------------
    if (chan == 2) {chStr = "Channel_2 ";}
	double sampleFreq = 0.0 ;
	unsigned int StartAdr = 0x0000; // Set capture memory start address

//---Generate file and folder-------------------------------------
	char  fileSave[50];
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
	
	sprintf(fileSave,"%s%s%s%s%d",strNote,serBuff,strName,"_ch",chan);
	if(dualChan)
	{
		sprintf(fileSave,"%s%s%s%s",strNote,serBuff,strName,"dualChan");
		chStr = "Channel 1& 2 ";
	}
	FILE *fileHandle = openSaveFile(fileSave,pathBuff);
	delete [] pathBuff;	
	printBoardInforToFile(slot, fileHandle, DIGHSB);

	str.Format("%s", chStr); //display to data log 
	tester->DLog(AUTONUM, str);	
 
//setup dig connect-----------------------------------------
	if (N > ARRAY_SIZE)
	{
		// Number of samples too large!!!
		return;
	}
	dighsb->SetOffsetReference(slot, chan,DIGHSB_OFFSET_GND,0.0);	
	DIGHSB_RANGE	 range   = DIGHSB_RANGE_1_25V;//DIGHSB_RANGE_200MV;// //DIGHSB_RANGE_310MV;//DIGHSB_RANGE_625MV;//DIGHSB_RANGE_75MV;//DIGHSB_RANGE_150MV;////DIGHSB_RANGE_400MV;//DIGHSB_RANGE_875MV;//  //gain x1
	DIGHSB_CONN_TYPE connect = DIGHSB_CONN_DUT_SE_P_A;//DIGHSB_CONN_COAX_USER;//DIGHSB_CONN_ABUS_SE_P;//;DIGHSB_CONN_DUT_DIFF_B;//DIGHSB_CONN_DUT_SE_P_B ;//
	DIGHSB_FILTER    filter  =  DIGHSB_FILTER_28MHZ;//DIGHSB_FILTER_40MHZ;//DIGHSB_FILTER_BYPASS;  //DIGHSB_FILTER_40MHZ,
	dighsb->Connect(slot,1,connect,range,filter);
	tester->WaitmSec(connectWait);
	tester->WaitmSec(100); //wait 

//---Select sampling clock--------------------------------------
	if (extClk == FALSE)
	{
		//DigHsbSet10MHzClock(slot,DIGHSB_EXT_10MHZ);
		sampleFreq = 2.0*MLIB_SOURCE_SAMPLE_FREQ;//MLIB_SOURCE_ARRAY_SIZE;//105.0e6; // sets the internal sample clock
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
	float awgRes = (float)MLIB_SOURCE_SYMBOL_RATE;

	double inputFreq  = 10e6;
    float binResolution = awgRes; //2*MLIB_SOURCE_ARRAY_SIZE *awgRes ;\\100;
	N = MLIB_SOURCE_ARRAY_SIZE*2;//(int)(sampleFreq /binResolution);///50; ///20; //to has bin of tone = inputFreq/1000		
	float ff = sampleFreq/N;


//---setup awg connection--------------------------------------
	double awgSampleFreq = 2.0*MLIB_SOURCE_SAMPLE_FREQ;//245.76e6;
	awghsb->SetClock(awgSlot,AWGHSB_CLKSEL_DDS, awgSampleFreq);
	tester->WaitmSec(clockWait);
	awghsb->SetOffsetReference(awgSlot, awgChan,AWGHSB_OFFSET_GND,0.0);
	AWGHSB_CONN_TYPE awgConnect = AWGHSB_CONN_DUT_SE_P_A;
	AWGHSB_FILTER    awgFilter  = AWGHSB_FILTER_100MHZ;
	double awgRange             = 1.25;	
	awghsb->Connect(awgSlot,awgChan,awgConnect,awgRange,awgFilter); //AWGHSB_FILTER_50MHZ //AWGHSB_CONN_DUT_DIFF_A

//---setup and start awg------------------------------------------	
	bool complex = 0;
	double awgTOut = 50.0e-3; //50ms 
	bool awgcheckTimeout = false;	
	int  awgN = 2*MLIB_SOURCE_ARRAY_SIZE;
	awghsb->LoadWaveform(awgSlot, awgChan, StartAdr, awgN, complex, arrayZ, NULL);
	awgTOut = ((double)awgN/awgSampleFreq) * 5.0;
	awgcheckTimeout = (awghsb->Wait(awgSlot,awgChan, awgTOut) != STISTATUS_OK);
	if(awgcheckTimeout == true)
	{
		str.Format("%s%d%s", "awgChan", awgChan, "capture time out");
		tester->DLog(AUTONUM, str);
	}
	awghsb->Start(awgSlot, awgChan, StartAdr, awgN, 0, AWGHSB_TRIGGER_CPU);
	tester->WaitmSec(10);
	
//--print file header file and hardware setup status-----------------------------
	fprintf(fileHandle,"\nFs = %6.3fMHz; N = %10d\n", (sampleFreq/1e6), N);
	fprintf(fileHandle,"\nInputFreq(MHz)\t\tFundMag(dBm)\n");

//---Without FIR--------------------------------------------------
	dighsb->DefineWaveform(slot, chan, "Wave",StartAdr, N, 1);
	dighsb->Start(slot, chan, "Wave", false, false, 1);
	float tOut = 50.0e-3; //50ms
	tOut = ((float)N/sampleFreq) * 5.0;
	bool checkTimeout = (dighsb->Wait(slot, chan, tOut) != STISTATUS_OK);
	if(checkTimeout == true)
	{
		str.Format("%s%", "chan%d capture time out", chan);
		tester->DLog(AUTONUM, str);
	}
	bool sixteenBits = 1;
	// Read out samples from memory using driver
	if(chan == 2)
	{
		dighsb->ReadWaveform(slot, chan, "Wave", NULL, fArray,  N, StartAdr, sixteenBits);
	}
	else
		dighsb->ReadWaveform(slot, chan, "Wave", fArray, NULL,  N, StartAdr, sixteenBits);
	dighsb->Stop(slot, chan);

// Compute Mag FFT of the data:
	float *MagTemp  = new float[(int)N/2];
	LogdBm(N,50, fArray ,MagTemp);
	float *freqArray = new float[(int)N/2];
	int k = 0;
	for(k = 0 ; k<((int)N/2); k++)
	{
		freqArray[k] = (float)k*ff;
	}
	
	//DigHsbZeroMemory (slot, chan); //zero memory
	ArraySet (N, fArray, 1.0 );		//zero array


//setup decimation FIR filter
	int DecRatio = 2;
	dighsb->WriteRegister(slot,DIGHSB_DSP_DEC_SEL , 1);
	DecRatio = 2;
	dighsb->SetDecimationRatio(slot, chan, DecRatio);
	tester->WaitmSec(10);
//set LO-----------------------------	
	double LoFreq = (3.0*sampleFreq)/8.0;
	dighsb->EnableDDC(slot, chan);
	dighsb->SetLoFrequency(slot, chan, LoFreq, sampleFreq);

//---Using DDC AND FIR-----------------------------------------------------
	unsigned short regVal = 1;
	float *fund_dB= new float[freqArraySize];

//Define waveform to use with FIR enable	
	dighsb->DefineWaveform(slot, chan, "Wave",StartAdr, N/2, 1);

for(int k = 0; k< freqArraySize; k++)
{
	
	dighsb->Start(slot, chan, "Wave", false, false, 1);
	checkTimeout = (dighsb->Wait(slot, chan, tOut) != STISTATUS_OK);
	if(checkTimeout == true)
	{
		str.Format("%s%", "chan%d capture time out", chan);
		tester->DLog(AUTONUM, str);
	}

	dighsb->Stop(slot, chan);
	sixteenBits = 1;
	// Read out samples from memory using driver
	if(chan == 2)
	{
		dighsb->ReadWaveform(slot, chan, "Wave", NULL, fArray,  (int)(N/2), StartAdr, sixteenBits);
	}
	else
		dighsb->ReadWaveform(slot, chan, "Wave", fArray, NULL,  (int)(N/2), StartAdr, sixteenBits);
		
	float *rMagSpec  = new float[N/4];
	float *iMagSpec  = new float[N/4];
	float *rFloat = new float[N/2];
	float *iFloat = new float[N/2];
	int m = 0;
	int n = 0;
	for(int k = 0; k<(N); k++)
	{
		if(k % 2 == 0)
		{
			iFloat[m] = fArray[k];
			m++;
		}
		else
		{
			rFloat[n] = fArray[k];
			n++;
		}
	}
	LogdBm((int)(N/2),50, rFloat ,MagTemp);
	LogdBm((int)(N/2),50, iFloat ,MagTemp);
	LogdBm((int)(N),50, fArray ,MagTemp);
	
	int M  = CalculateBin((int)(N/2), sampleFreq, &inputFreq);
	fund_dB[k]      = MagTemp[M];
	tester->WaitmSec(1);

	delete [] rMagSpec;
	delete [] iMagSpec;
	delete [] iFloat;
	delete [] rFloat;
/*


//---print out Real information-----------------
	fprintf(fileHandle,"%10.5f\t\t%10.5f\t%10.5f\t%s\n",(Low_IFFreq/1e6),RfundPower, RoutSINAD, "Real");
	
	str.Format("%s%s%10.6f%s", chStr, "Real Combine Fund Power at ", (Low_IFFreq/1e6), " MHz");
	tester->DLog(AUTONUM, str, RfundPower, fundLoLimit, fundHiLimit, U_dBm);
 	str.Format("%s%s%10.5f%s", chStr, "Real SINAD at LoFreq ",(Low_IFFreq/1e6),"MHz is "); //display to data log 
	tester->DLog(AUTONUM, str, RoutSINAD, loLimit, upLimit,U_dB);
	str.Format("%s%s%10.6f%s", chStr, "Real Fund DC mix Lo at ", (Low_IFFreq/1e6), " MHz");
	tester->DLog(AUTONUM, str, RFund_Lo, LoLowLimit, LoHiLimit, U_dBm);
*/

}
	DecRatio = 0; //bypass FIR
	dighsb->SetDecimationRatio(slot, chan, DecRatio);
	dighsb->Disconnect(slot, chan);
	awghsb->Stop(awgSlot, awgChan, 0);
//---------------------------------------------------------------		
	delete [] freqArray;
	delete [] MagTemp;
	delete [] arrayI;
	delete [] arrayQ;
	delete [] arrayZ;
	delete [] Mag;
	dighsb->Disconnect(slot, chan);
	tester->WaitmSec(1);
	fclose(fileHandle);
}
