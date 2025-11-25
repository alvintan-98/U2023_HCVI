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
extern "C" TESTAPP_API void DigDdc_FIR() 
{
double sampleArray[9] = {91.0e6, 90.5e6, 63.0e6, 75.0e6, 100.5e6, 56.0e6, 75.5e6, 105.0e6, 100e6};
int freqArraySize = 9;


    CString strNote      = tester->GetModeVarString("NOTE");
	CString strName      = tester->GetParmString("TESTNAME");
	BOOL    dualChan     = tester->GetParmBool("DUALCHAN");
	BOOL    extClk       = tester->GetParmBool("EXT_CLK");

	float clockWait   = tester->GetParmFloat("ClockWait");
	float startWait   = tester->GetParmFloat("StartWait");
	float connectWait = tester->GetParmFloat("ConnectWait");
	bool sixteenBits  = (tester->GetParmBool("Sixteen_Bits") != FALSE);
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

	//chan = 1;
	unsigned int N = 131072; //(64 * 1024);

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
 
/*	//===Setup connection==============================================
	awghsb->SetClock(awgSlot,AWGHSB_CLKSEL_DDS, sampleFreq);
	tester->WaitmSec(clockWait);
	awghsb->SetOffsetReference(awgSlot, awgChan,AWGHSB_OFFSET_GND,0.0);
	AWGHSB_CONN_TYPE awgConnect = AWGHSB_CONN_DUT_SE_P_A;
	AWGHSB_FILTER    awgFilter  = AWGHSB_FILTER_50MHZ;
	double awgRange             = 0.5;	
	awghsb->Connect(awgSlot,awgChan,awgConnect,awgRange,awgFilter); //AWGHSB_FILTER_50MHZ //AWGHSB_CONN_DUT_DIFF_A
  */  
	int oviSlot = 2;
	unsigned int	oviScrChan  = OVI_CHAN1;;
	ovi->ConnectAnalog(oviSlot,oviScrChan,VI_LOCAL);  //connect Analog1 to ovi chan1(if AwgChan==1)
	ovi->ConnectLocalGroundSense(oviSlot,VI_RELAY_CLOSE);
	tester->WaitmSec(10); //wait 
	    
	//Awg and Dig-----------------------------------------------
	//Source OVI chan1 to Analog1,
	// Setup OVI to Force Voltage on CH 1  
	float oviSet = 1.0;
	ovi->SetVoltage(oviSlot, oviScrChan, oviSet,0.025,-0.025,OVI_RANGE_50MA); //set ovi to zero avoid hot switch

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
	ovi->GateOn(oviSlot, oviScrChan);

//---Select sampling clock--------------------------------------
	if (extClk == FALSE)
	{
		//DigHsbSet10MHzClock(slot,DIGHSB_EXT_10MHZ);
		sampleFreq = 102.4e6; // sets the internal sample clock
		dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS, sampleFreq);
	} 
	else
	{
		DigHsbSet10MHzClock(slot,DIGHSB_INT_10MHZ);
		DigHsbSet10MHzClock(slot,DIGHSB_EXT_10MHZ);
		dighsb->SelectClock(slot,DIGHSB_CLKSEL_EXT_SYS);  // or DIGHSB_CLKSEL_EXT_DUT
	}
	tester->WaitmSec(clockWait);
	
	inputFreq  = 10e6;
    int binResolution = 1000;
	N = (int)(sampleFreq /binResolution);///50; ///20; //to has bin of tone = inputFreq/1000		
	//N = 131072; 
	float ff = sampleFreq/N;

//--print file header file and hardware setup status-----------------------------
	fprintf(fileHandle,"\nFs = %6.3fMHz; N = %10d\n", (sampleFreq/1e6), N);
	fprintf(fileHandle,"\nLoFreq(MHz)\t\tFundMag(dBm)\tSINAD(dB))\tNote\n");

//---Without DDC--------------------------------------------------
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
	//read back memory use peak poke
	//readMem_peek_poke(slot, N);
	// Read out samples from memory using driver
	//unsigned short *ReadwaveArray = new unsigned short[N];
	//dighsb->ReadBinary16BitDataByAddress(slot, chan, StartAdr, N, ReadwaveArray,1);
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
	float *freqArray = new float[N];
	int k = 0;
	for(k = 0 ; k<N; k++)
	{
		freqArray[k] = (float)k*ff;
	}
	delete[] MagTemp;
	
//---Using DDC_FIR-----------------------------------------------------
    //setup decimation FIR filter
	int DecRatio = 4;
	int decN = (int)(N/DecRatio);

	MagTemp	 = new float[decN/2];           //allocate N size for MagTemp
	float *rMagSpec  = new float[decN/2];
	float *iMagSpec  = new float[decN/2];
	float *rFloat = new float[decN];
	float *iFloat = new float[decN];
		
//setup decimation FIR filter
	int j = 1000;
	//dighsb->WriteRegister(slot,DIGHSB_DSP_DEC_SEL , 1);
	dighsb->SetDecimationRatio(slot, chan, DecRatio);
	tester->WaitmSec(10);
  
for(int k = 1; k< (int)(sampleFreq/(2.0*3125.0)); k++)
{
//set LO--------------------
	double LoFreq = 3125.0 * k * j;
	dighsb->EnableDDC(slot, chan);
	dighsb->SetLoFrequency(slot, chan, LoFreq, sampleFreq);	

	dighsb->DefineWaveform(slot, chan, "Wave",StartAdr, decN, 1, sixteenBits);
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
		dighsb->ReadWaveform(slot, chan, "Wave", NULL, fArray);//,  decN, StartAdr, sixteenBits);
	}
	else
		dighsb->ReadWaveform(slot, chan, "Wave", fArray, NULL);//,  decN, StartAdr, sixteenBits);
	//LogdBm((int)(N*2),50, fArray ,MagTemp);	 //plot dBm of complex array
	
	int m = 0;
	int n = 0;
	int stopLoop = (int)(decN*2);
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

	//inputFreq = 10.0E6;
	double Low_IFFreq	= abs(inputFreq - LoFreq);
	double Hig_IFFreq	= abs(inputFreq + LoFreq);
	int MLo			= CalculateBin(N, sampleFreq, &LoFreq);
	int Minput		= CalculateBin(N, sampleFreq, &inputFreq);
	int MLowIF		= CalculateBin(N, sampleFreq, &Low_IFFreq);
	int MHigIF		= CalculateBin(N, sampleFreq, &Hig_IFFreq);

	LogdBm(decN,50, rFloat ,MagTemp);
	float RfundPowerLowIF	= MagTemp[MLowIF];  //fund of Low_IF Real
	float RfundPower		= 10 + (20.0*log10(2.0))+ (RfundPowerLowIF - 10); //combine LowIF and HiIF power
	float RFund_Lo	 = MagTemp[MLo];  //fund of DC mix with Lo Real

	LogdBm(decN,50, iFloat ,MagTemp);
	float IfundPowerLowIF	= MagTemp[MLowIF];  //fund of Low_IF Img
	float IfundPower		= 10 + (20.0*log10(2.0))+ (IfundPowerLowIF - 10); //combine LowIF and HiIF power
	float IFund_Lo	 = MagTemp[MLo];  //fund of DC mix with Lo Img
	
	//LogdBc(N,MLoIF, fArray ,MagTemp);

	bool rmsBool = false;
	Magfft (decN, rmsBool, rFloat ,rMagSpec);						//get Magfft array     
	float rCombineFund = rMagSpec[MLowIF] + rMagSpec[MHigIF];	//combine two IF tone   
	rMagSpec[MLowIF] = rCombineFund;							//replace LowIF fund with combine
	rMagSpec[MHigIF] = 10e-8; //rMagSpec[MHigIF -100];					//replace HigIF fund with 0
	rMagSpec[MLo]	 = 10e-8;
	float RoutSINAD  = SINAD (decN, MLowIF, rMagSpec);   
 
	Magfft (decN, rmsBool, iFloat ,iMagSpec); //get Magfft array     
	float iCombineFund = rMagSpec[MLowIF] + rMagSpec[MHigIF];	//combine two IF tone   
	iMagSpec[MLowIF] = iCombineFund;							//replace LowIF fund with combine
	iMagSpec[MHigIF] = 10e-8; //iMagSpec[MHigIF -100];					//replace HigIF fund with 0
	iMagSpec[MLo]	 = 10e-8;
	float IoutSINAD  = SINAD (decN, MLowIF, iMagSpec);				//float *powerSpec)

//---print out Real information-----------------
	fprintf(fileHandle,"%10.5f\t\t%10.5f\t%10.5f\t%s\n",(Low_IFFreq/1e6),RfundPower, RoutSINAD, "Real");
	
	str.Format("%s%s%10.6f%s", chStr, "Real Combine Fund Power at ", (Low_IFFreq/1e6), " MHz");
	tester->DLog(AUTONUM, str, RfundPower, fundLoLimit, fundHiLimit, U_dBm);
 	str.Format("%s%s%10.5f%s", chStr, "Real SINAD at LoFreq ",(Low_IFFreq/1e6),"MHz is "); //display to data log 
	tester->DLog(AUTONUM, str, RoutSINAD, loLimit, upLimit,U_dB);
	str.Format("%s%s%10.6f%s", chStr, "Real Fund DC mix Lo at ", (Low_IFFreq/1e6), " MHz");
	tester->DLog(AUTONUM, str, RFund_Lo, LoLowLimit, LoHiLimit, U_dBm);

//---print out Img information------------------
	fprintf(fileHandle,"%10.5f\t\t%10.5f\t%10.5f\t%s\n",(Low_IFFreq/1e6),IfundPower, IoutSINAD, "Img");
	
	str.Format("%s%s%10.6f%s", chStr, "Img Combine Fund Power at ", (Low_IFFreq/1e6), " MHz");
	tester->DLog(AUTONUM, str, IfundPower, fundLoLimit, fundHiLimit, U_dBm);
 	str.Format("%s%s%10.5f%s", chStr, "Img SINAD at LoFreq ",(Low_IFFreq/1e6),"MHz is "); //display to data log 
	tester->DLog(AUTONUM, str, IoutSINAD, loLimit, upLimit,U_dB);
	str.Format("%s%s%10.6f%s", chStr, "Img Fund DC mix Lo at ", (Low_IFFreq/1e6), " MHz");
	tester->DLog(AUTONUM, str, IFund_Lo, LoLowLimit, LoHiLimit, U_dBm);


	if(RoutSINAD <57.00 || IoutSINAD <57.00) //this is use for trap on fail to debug will be remove
	{
		//tester->WaitmSec(1);
		//long long tw = DigHsbReadDDS(slot,DIGHSB_DIV_DDS);
		//tw = DigHsbReadDDS(slot,DIGHSB_FREQ_DDS);
		tester->WaitmSec(1);
	}
}
	oviSet = 0.0;
	ovi->SetVoltage(oviSlot, oviScrChan, oviSet,0.025,-0.025,OVI_RANGE_50MA); //set ovi to zero avoid hot switch
	ovi->GateOff(oviSlot, oviScrChan);
	ovi->Disconnect(oviSlot, oviScrChan);
	dighsb->Disconnect(slot, chan);

//---------------------------------------------------------------		
	delete [] rMagSpec;
	delete [] iMagSpec;

	delete [] freqArray;
	delete [] MagTemp;
	delete [] iFloat;
	delete [] rFloat;
	//delete [] ReadwaveArray;
	dighsb->Disconnect(slot, chan);
		
	tester->WaitmSec(1);
	fclose(fileHandle);
}


