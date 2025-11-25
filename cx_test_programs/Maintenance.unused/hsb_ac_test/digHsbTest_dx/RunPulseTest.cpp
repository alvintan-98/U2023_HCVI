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


//double sampleArray[9] = {91.0e6, 90.5e6, 63.0e6, 75.0e6, 100.5e6, 56.0e6, 75.5e6, 105.0e6, 110e6};
//int freqArraySize = 9;
double sampleArray[2] = {75.5e6, 90.5e6};
int freqArraySize = 2;
extern "C" TESTAPP_API void RunPulseTest() 
{
	//int SN = tester->GetModeVarInt("SERIAL_NUMBER");
  CString strNote = tester->GetModeVarString("NOTE");
	CString strName = tester->GetParmString("TESTNAME");
	
	float clockWait   = tester->GetParmFloat("ClockWait");
	float startWait   = tester->GetParmFloat("StartWait");
	float connectWait = tester->GetParmFloat("ConnectWait");
	int   stopLoop    = tester->GetParmInt("StopLoop");
	int awgSlot = 8; //GetSlotNumber(AWGHSB);
	int slot = GetSlotNumber(DIGHSB);//tester->GetModeVarInt("SLOT");//get slot from Mode Variable measure SLOT
	int chan = tester->GetParmInt("CHANNEL");
    CString strType = tester->GetModeVarString("SOURCE_TYPE");
   
	unsigned int N = (64 * 1024);
	STEPREG readData  = 0x0;
	STEPREG readData1 = 0x0;
	STEPREG readData2 = 0x0;

	float value;
	CString chStr;
	CString str;
	CString dStr;
	chStr = "Channel 1 ";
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
	FILE *fileHandle = openSaveFile(fileSave,pathBuff);
	delete [] pathBuff;	
	printBoardInforToFile(slot, fileHandle, DIGHSB);
	fprintf(fileHandle,"\nClockWait = %5.3fms; StartWait = %5.3fms; ConnectWait = %5.3fms, StopLoop = %5d\n", clockWait, startWait, connectWait,stopLoop);
	fprintf(fileHandle,"\nSampleFreq(MHz)\t\tToneFreq2(MHz)\tFundMag(dBm)\tSNHR(dB)\tClkDIV\tVcoDIV\tVCOFreq(MHz)\n");

	if (chan == 2)
	{
		chStr = "Channel 2 ";
	}
    str.Format("%s%s%6.2fms,%s%6.2fms,%s%6.2fms", chStr, "ClockWait ",clockWait,"StartWait ", startWait, "ConnectWait ", connectWait); //display to data log 
	tester->DLog(AUTONUM, str);	
    str.Format("%s%s%5d", chStr, "StopLoop ",stopLoop); //display to data log 
	tester->DLog(AUTONUM, str);	


	if (N > ARRAY_SIZE)
	{
		// Number of samples too large!!!
		return;
	}

    // Select sampling clock:
	if (0) {
	 	DigHsbSet10MHzClock(slot,DIGHSB_EXT_10MHZ);
    sampleFreq = 105e6; // sets the internal sample clock
		dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS, sampleFreq);
		
		//DigHsbSet10MHzClock(slot,DIGHSB_INT_10MHZ); // new ssba
	} 
	else
	{
		//DigHsbSet10MHzClock(slot,DIGHSB_INT_10MHZ);
		//DigHsbSet10MHzClock(slot,DIGHSB_EXT_10MHZ);
    AwgHsbSet10MHzClock(awgSlot,AWGHSB_EXT_10MHZ);
		dighsb->SelectClock(slot,DIGHSB_CLKSEL_EXT_SYS);  // or DIGHSB_CLKSEL_EXT_DUT
	}


	dighsb->SetOffsetReference(slot, chan,DIGHSB_OFFSET_DAC,0.0);
	
	unsigned int compDacPSetting = 	0x0000; 
	unsigned int compDacNSetting = 	0x0000; 
	DigHsbSetCompensationDacBits(slot, chan, DIGHSB_COMPDAC_P, compDacPSetting);
	DigHsbSetCompensationDacBits(slot, chan, DIGHSB_COMPDAC_M, compDacNSetting);

	DIGHSB_RANGE	 range   = DIGHSB_RANGE_1_25V;   //gain x1
	DIGHSB_CONN_TYPE connect = DIGHSB_CONN_COAX_USER;
	DIGHSB_FILTER    filter  = DIGHSB_FILTER_BYPASS;//DIGHSB_FILTER_22MHZ;//DIGHSB_FILTER_BYPASS;  //DIGHSB_FILTER_40MHZ, DIGHSB_FILTER_28MHZ, DIGHSB_FILTER_22MHZ,

	dighsb->Connect(slot,chan,connect,range,filter);
	tester->WaitmSec(connectWait);
  int loopRun = 0;
 
for(loopRun = 0; loopRun <stopLoop; loopRun++)
{
  int index = 0; freqArraySize = 2;
	for(index = 0; index < freqArraySize; index++) 
	{	
		//COMEMNT OUT TO TEST 105E6 ONLY
   /*	for(int k = 0; k<1000;k++)
    {
    sampleFreq = 75.5e6;
    dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS, sampleFreq); 
    sampleFreq = 90.5e6;
    dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS, sampleFreq); 
    }*/
    sampleFreq = sampleArray[index];
	  awghsb->SetClock(awgSlot,AWGHSB_CLKSEL_DDS, sampleFreq);
		tester->WaitmSec(clockWait);
		
    N = (int)(sampleFreq/1000);
		// Start collecting ADC samples (immediate PC trigger mode):
		dighsb->Start(slot, chan, StartAdr, N, DIGHSB_TRIGGER_CPU, FALSE);
		tester->WaitmSec(startWait);

		// Read out samples from memory using driver
		dighsb->ReadWaveform(slot, chan, StartAdr, N, fArray);

		//read back div reg and calculate VCO freq
		dighsb->ReadRegister(slot,DIGHSB_CLK_DIV, &readData);  
		readData1 = readData;
		readData2 = (readData1 >> 3) & 0x7; //extract vcoDIVBit from readData
		readData  = readData & 0x7;			//extract clkDIVBit from readData
		float clkDIV = 0.0;
		if (readData == 0x0)
			clkDIV = 1.0;
		else if (readData== 0x04)
			clkDIV = 2.0;
		else if (readData == 0x05)
			clkDIV = 4.0;
		else if (readData == 0x06)
			clkDIV = 8.0;
		else if (readData == 0x07)
			clkDIV = 16.0;
		else ;
		
		float vcoDIV = 0.0;
		double preScaleFreqOut = sampleFreq *clkDIV;  //calculate prescale output frequency
		if ( preScaleFreqOut > 362.5e6)
            vcoDIV = 4;
        else if ( preScaleFreqOut > 300e6)
            vcoDIV = 5;
        else if ( preScaleFreqOut > 250e6)
            vcoDIV = 6;
        else if ( preScaleFreqOut > 225e6)
            vcoDIV = 7;
        else 
            vcoDIV = 8;
		
		double VCOFreq =  preScaleFreqOut * vcoDIV;  //prescale input freq (VCO output)
		// Compute Mag FFT of the data:
		float *MagTemp  = new float[N/2];
		LogdBm(N,50, fArray ,MagTemp);

		double inputFreq   = 10e6; //(sampleFreq *clkDIV / 16.0);
		int M  = CalculateBin(N, sampleFreq, &inputFreq);
		double fundPower = MagTemp[M];

		bool rmsBool = false;
		float *MagSpec  = new float[N/2];
		Magfft (N, rmsBool, fArray ,MagSpec); //get Magfft array     
		float outSNHR_dB     = SNHR (N, M, MagSpec);    
		delete [] MagSpec;

		fprintf(fileHandle,"%10.5f\t\t%10.5f\t%10.5f\t%10.5f\t%2.0f\t%2.0f\t%10.5f\n",(sampleFreq/1e6),(inputFreq/1e6),fundPower, outSNHR_dB,clkDIV, vcoDIV, (VCOFreq/1e6));
		str.Format("%s%s%4.1f%s", chStr, "fundamental Power at ", (sampleFreq/1e6), " MHz");
		tester->DLog(AUTONUM, str, fundPower, -3, +4, U_dBm);
 		str.Format("%s%s%10.5f%s", chStr, "SNHR at SampleFreq ",(sampleFreq/1e6),"MHz is "); //display to data log 
		tester->DLog(AUTONUM, str, outSNHR_dB, 57, 80,U_dB);
		if(outSNHR_dB <57.00)
		{
			tester->WaitmSec(1);
		}
		delete [] MagTemp;

	}
 }
	tester->WaitmSec(1);
	fclose(fileHandle);
}
