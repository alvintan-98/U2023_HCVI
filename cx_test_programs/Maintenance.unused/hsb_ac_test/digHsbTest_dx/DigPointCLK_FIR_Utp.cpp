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
extern "C" TESTAPP_API void DigPointCLK_FIR_Utp() 
{
double sampleArray[9] = {91.0e6, 90.5e6, 63.0e6, 75.0e6, 100.5e6, 56.0e6, 75.5e6, 105.0e6, 100e6};
int freqArraySize = 9;


    CString strNote     = tester->GetModeVarString("NOTE");
	CString strName     = tester->GetParmString("TESTNAME");
	BOOL    dualChan    = tester->GetParmBool("DUALCHAN");
	BOOL    extClk      = tester->GetParmBool("EXT_CLK");

	float clockWait		= tester->GetParmFloat("ClockWait");
	float startWait		= tester->GetParmFloat("StartWait");
	float connectWait	= tester->GetParmFloat("ConnectWait");
	bool    sixteenBits = (tester->GetParmBool("Sixteen_Bits") != FALSE);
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
	int   utpCount     = 16;

	//chan = 1;
	unsigned int N = 128*1024;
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
 
	//===Setup connection==============================================
	if (N > ARRAY_SIZE)
	{
		// Number of samples too large!!!
		return;
	}

	//setup generator-------------------------------------------
	int gpibGen1 = 1; //gpibAddr = 15
	float level1 = 4 dBm;
	double inputFreq  = 5.0e6;
	RfGenerators.SetOutput( inputFreq, level1, CRfGenAssgn(FuncLO, SideUnkn) );

	//SET UP DIG------------------------------------------------
	dighsb->SetOffsetReference(slot, chan,DIGHSB_OFFSET_GND,0.0);	
	DIGHSB_RANGE	 range   = DIGHSB_RANGE_1_25V;//DIGHSB_RANGE_200MV;// //DIGHSB_RANGE_310MV;//DIGHSB_RANGE_625MV;//DIGHSB_RANGE_75MV;//DIGHSB_RANGE_150MV;////DIGHSB_RANGE_400MV;//DIGHSB_RANGE_875MV;//  //gain x1
	DIGHSB_CONN_TYPE connect = DIGHSB_CONN_DUT_SE_P_B;//DIGHSB_CONN_COAX_USER;//DIGHSB_CONN_ABUS_SE_P;//;DIGHSB_CONN_DUT_DIFF_B;//DIGHSB_CONN_DUT_SE_P_B ;//
	DIGHSB_FILTER    filter  = DIGHSB_FILTER_22MHZ;//DIGHSB_FILTER_BYPASS;  //DIGHSB_FILTER_40MHZ, DIGHSB_FILTER_28MHZ, 
	dighsb->Connect(slot,1,connect,range,filter);
	dighsb->Connect(slot,2,connect,range,filter); //terminate other input to 50ohm 
	tester->WaitmSec(connectWait);
	tester->WaitmSec(100); //wait 
	
//---Select sampling clock--------------------------------------
	if ( !extClk )
	{
		sampleFreq = 3.0e6; // sets the internal sample clock
		dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS, sampleFreq);
	} 
	tester->WaitmSec(clockWait);
	inputFreq  = 20e3;
    int binResolution = 10;
	N = (int)(sampleFreq /binResolution);///50; ///20; 
	float ff = sampleFreq/N;

//--print file header file and hardware setup status-----------------------------
	fprintf(fileHandle,"\nFs = %6.3fMHz; N = %10d\n", (sampleFreq/1e6), N);
	fprintf(fileHandle,"\nLoFreq(MHz)\t\tFundMag(dBm)\tSINAD(dB))\tNote\n");

// Compute Mag FFT of the data:
	float *MagTemp  = new float[(int)N/2];
	float *freqArray = new float[N];
	int k = 0;
	for(k = 0 ; k<N; k++)
	{
		freqArray[k] = (float)k*ff;
	}
	
//---Using FIR, Point CLK and UTP-------------------------------------------------
 
	MagTemp	 = new float[N/2];           //allocate N size for MagTemp
	float *rMagSpec  = new float[N/2];
	float *iMagSpec  = new float[N/2];
	float *rFloat = new float[N];
	float *iFloat = new float[N];
		
//setup decimation FIR filter
	int j = 1000;
	tester->WaitmSec(10);
	float tOut = ((float)N/sampleFreq) * 100.0;
	
	dighsb->DefineWaveform(slot, chan, "Wave",StartAdr, N, 1, sixteenBits);
    dighsb->Start(slot, chan, "Wave", false, false, utpCount);
	bool checkTimeout = (dighsb->Wait(slot, chan, tOut) != STISTATUS_OK);
	if(checkTimeout == true)
	{
		str.Format("%s%", "chan%d capture time out", chan);
		tester->DLog(AUTONUM, str);
	}

	dighsb->Stop(slot, chan);
	
	// Read out samples from memory using driver
	if(chan == 2)
	{
		dighsb->ReadWaveform(slot, chan, "Wave", NULL, fArray);//,  decN, StartAdr, sixteenBits);
	}
	else
		dighsb->ReadWaveform(slot, chan, "Wave", fArray, NULL);//,  decN, StartAdr, sixteenBits);
	
	LogdBm(N,50, fArray ,MagTemp);	 //plot dBm of complex array
/*	
	int m = 0;
	int n = 0;
	int stopLoop = (int)(N*2);
	for(int k = 0; k<stopLoop; k++)
	{
		if(k % 2 == 0)
		{
			rFloat[m] = fArray[k];
			m++;
		}
		else
		{
			iFloat[n] = fArray[k];
			n++;
		}
	}

	int Minput	= CalculateBin(N, sampleFreq, &inputFreq);

	LogdBm(N,50, rFloat ,MagTemp);
*/

//---print out Real information-----------------
/*	fprintf(fileHandle,"%10.5f\t\t%10.5f\t%10.5f\t%s\n",(Low_IFFreq/1e6),RfundPower, RoutSINAD, "Real");
	
	str.Format("%s%s%10.6f%s", chStr, "Real Combine Fund Power at ", (Low_IFFreq/1e6), " MHz");
	tester->DLog(AUTONUM, str, RfundPower, fundLoLimit, fundHiLimit, U_dBm);
 	str.Format("%s%s%10.5f%s", chStr, "Real SINAD at LoFreq ",(Low_IFFreq/1e6),"MHz is "); //display to data log 
	tester->DLog(AUTONUM, str, RoutSINAD, loLimit, upLimit,U_dB);
	str.Format("%s%s%10.6f%s", chStr, "Real Fund DC mix Lo at ", (Low_IFFreq/1e6), " MHz");
	tester->DLog(AUTONUM, str, RFund_Lo, LoLowLimit, LoHiLimit, U_dBm);
*/
//---print out Img information------------------
	/*fprintf(fileHandle,"%10.5f\t\t%10.5f\t%10.5f\t%s\n",(Low_IFFreq/1e6),IfundPower, IoutSINAD, "Img");
	str.Format("%s%s%10.6f%s", chStr, "Img Combine Fund Power at ", (Low_IFFreq/1e6), " MHz");
	tester->DLog(AUTONUM, str, IfundPower, fundLoLimit, fundHiLimit, U_dBm);
 	str.Format("%s%s%10.5f%s", chStr, "Img SINAD at LoFreq ",(Low_IFFreq/1e6),"MHz is "); //display to data log 
	tester->DLog(AUTONUM, str, IoutSINAD, loLimit, upLimit,U_dB);
	str.Format("%s%s%10.6f%s", chStr, "Img Fund DC mix Lo at ", (Low_IFFreq/1e6), " MHz");
	tester->DLog(AUTONUM, str, IFund_Lo, LoLowLimit, LoHiLimit, U_dBm);
	

	if(RoutSINAD <57.00 || IoutSINAD <57.00) //this is use for trap on fail to debug will be remove
	{
		tester->WaitmSec(1);
	}
	*/
	dighsb->Disconnect(slot, chan);

//---------------------------------------------------------------		
	delete [] rMagSpec;
	delete [] iMagSpec;

	delete [] freqArray;
	delete [] MagTemp;
	delete [] iFloat;
	delete [] rFloat;
	dighsb->Disconnect(slot, chan);
		
	tester->WaitmSec(1);
	fclose(fileHandle);
}


