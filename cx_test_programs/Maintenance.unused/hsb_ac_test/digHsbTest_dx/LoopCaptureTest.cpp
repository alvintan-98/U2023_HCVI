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




extern "C" TESTAPP_API void LoopCaptureTest() 
{
	double sampleArray[9] = {91.0e6, 90.5e6, 63.0e6, 75.0e6, 100.5e6, 56.0e6, 75.5e6, 105.0e6, 100e6};
	int freqArraySize = 1;
	
	CString strNote   = tester->GetModeVarString("NOTE");
	CString strName   = tester->GetParmString("TESTNAME");
	BOOL    extClk    = tester->GetParmBool("EXT_CLK");

	float clockWait   = 50.0; //tester->GetParmFloat("ClockWait");
	float startWait   = 700.0;  //tester->GetParmFloat("StartWait");
	float connectWait = 50.0;  //tester->GetParmFloat("ConnectWait");
	
	int digSlot = GetSlotNumber(DIGHSB);
	int digChan = tester->GetParmInt("DIG_CHANNEL");
	int awgSlot = GetSlotNumber(AWGHSB);
  	int awgChan = tester->GetParmInt("AWG_CHANNEL");

	unsigned int StartAdr = 0x0000; // Set capture memory start address
	unsigned int N = (64 * 1024);

	double digClk	 = ((double)(tester->GetParmFloat("DIG_CLK")) *1e6);
	double awgClk	 = ((double)(tester->GetParmFloat("AWG_CLK")) *1e6);
	double inputFreq = ((double)(tester->GetParmFloat("INPUT_FREQ")) *1e6);
	int binResolution =		    tester->GetParmInt("BIN_RESOLUTION");

	char  promptBuff[128];
	char  buff[128];
	unsigned int result = 0;

	CString chStr;
	CString str;

	chStr = "Channel_1 ";
	if (digChan == 2) {chStr = "Channel_2 ";}

	//create file and folder to save data-------------------------------
	bool  dataSave	  = true;
	char  fileSave[50];
	StiFlashHeader  dighsbHeader;
	char  serBuff[10];
	char  *pathBuff = new char[256];
	if (dighsb->ReadEEPromHeader(digSlot, dighsbHeader) != STISTATUS_ERROR)
	{
		sprintf(serBuff,"%9s", dighsbHeader.GetSerialNumber());
		sprintf(pathBuff,"%s","c:\\CXTester\\Dlog\\DIGHSB\\");
		folderGenerate(pathBuff, serBuff, DIGHSB); 
	}
	else
	{ 
		char *buffer = new char [128];
		sprintf(buffer,"Board Infor in SLOT %d Can Not Be Read", digSlot);
		ShowTraceMessage (buffer, MESSAGE_TYPE_ERROR);
		delete [] buffer;
	}
	
	sprintf(fileSave,"%s%s%s%s%d",strNote,serBuff,strName,"_ch",digChan);
	FILE *fileHandle = openSaveFile(fileSave,pathBuff);
	delete [] pathBuff;	
	printBoardInforToFile(digSlot, fileHandle, DIGHSB);
	fprintf(fileHandle,"\nAWG_CLK = %6.3fMHz; DIG_CLK = %6.3fMHz; BIN_RES = %6d, INPUT_FREQ = %6.3fMHz\n", awgClk/1e6, digClk/1e6, binResolution,inputFreq/1e6);
	fprintf(fileHandle,"\nCount\t DigCode\t DigVolts\n");
	str.Format("%s", chStr); //display to data log 
	tester->DLog(AUTONUM, str);	
	//-------------------------------------------------------
	//===Setup Awg clock, connection and range=========================
	unsigned int awgN = (240 * 1024);
	awgN = (int)(awgClk /binResolution);

	//===Setup connection==============================================
	awghsb->SetClock(awgSlot,AWGHSB_CLKSEL_DDS, awgClk);
	tester->WaitmSec(clockWait);
	awghsb->SetOffsetReference(awgSlot, awgChan,AWGHSB_OFFSET_GND,0.0);
	AWGHSB_CONN_TYPE awgConnect = AWGHSB_CONN_DUT_SE_P_A;//AWGHSB_CONN_COAX_USER;//
	AWGHSB_FILTER    awgFilter  = AWGHSB_FILTER_50MHZ;
	double awgRange             = 1.66;	
	awghsb->Connect(awgSlot,awgChan,awgConnect,awgRange,awgFilter); 

	//-------------------------------------------------------
    // Select sampling clock:
	if (extClk == FALSE)
	{
		//DigHsbSet10MHzClock(digSlot,DIGHSB_EXT_10MHZ);
		//digClk = 105e6; // sets the internal sample clock
		dighsb->SetClock(digSlot,DIGHSB_CLKSEL_DDS, digClk);
	} 
	else
	{
		DigHsbSet10MHzClock(digSlot,DIGHSB_INT_10MHZ);
		DigHsbSet10MHzClock(digSlot,DIGHSB_EXT_10MHZ);
		dighsb->SelectClock(digSlot,DIGHSB_CLKSEL_EXT_SYS);  // or DIGHSB_CLKSEL_EXT_DUT
	}
	//setup dig connection
	dighsb->SetOffsetReference(digSlot, digChan,DIGHSB_OFFSET_GND, 0.0);//DIGHSB_OFFSET_DAC,0.0);
	DIGHSB_RANGE	 range   = DIGHSB_RANGE_310MV; //DIGHSB_RANGE_1_25V;   //gain x1 
	DIGHSB_CONN_TYPE connect = DIGHSB_CONN_DUT_SE_P_A;//DIGHSB_CONN_COAX_USER;//DIGHSB_CONN_COAX_SYS; //
	DIGHSB_FILTER    filter  = DIGHSB_FILTER_22MHZ;	 //DIGHSB_FILTER_BYPASS;//DIGHSB_FILTER_22MHZ;//DIGHSB_FILTER_BYPASS;  //DIGHSB_FILTER_40MHZ, DIGHSB_FILTER_28MHZ, DIGHSB_FILTER_22MHZ,
	dighsb->Connect(digSlot,digChan,connect,range,filter);
	tester->WaitmSec(connectWait);

	N = (int)(digClk /binResolution); 
	if (N > ARRAY_SIZE)	
	{
		return;//Number of samples too large!!!
	}
	dighsb->SetClock(digSlot,DIGHSB_CLKSEL_DDS, digClk);
	tester->WaitmSec(clockWait);
	int M  = CalculateBin(N, digClk, &inputFreq);
	//-----------------------------------------------------

    //Setup AWG to strat waveform--------------------------
	float  *waveform  = new float[awgN];
	CosineGenLocal (awgN, M, 0.99, -90.0, waveform);
	awghsb->LoadWaveform(awgSlot, awgChan, StartAdr, awgN ,waveform);//overide function will load 
	
	//check awg time out-------------------------------
	tester->WaitmSec(50);
	double awgTOut = 50.0e-3; //50ms
	awgTOut = ((double)awgN/awgClk) * 2.0;
	bool awgcheckTimeout = false;
	awgcheckTimeout = (awghsb->Wait(awgSlot,awgChan, awgTOut) != STISTATUS_OK);
	if(awgcheckTimeout == true)
	{
		str.Format("%s%", "awg chan%d capture time out", awgChan);
		tester->DLog(AUTONUM, str);
	}

	//start awg waveform--------------------------------
	float Ftone = ((float)(M *awgClk /(float)awgN));// in Hz
	awghsb->Start(awgSlot, awgChan, StartAdr, awgN, 0, AWGHSB_TRIGGER_CPU, 0);
	delete [] waveform;

	//start dig---------------------------------------
	dighsb->DefineWaveform(digSlot, digChan, "Wave",StartAdr, N, 1, 1);
	dighsb->Start(digSlot, digChan, "Wave", false);
	tester->WaitmSec(startWait);
  			
	//Read out samples from memory using driver-------
	unsigned short *readDigCode = new unsigned short[N]; 
	if(digChan == 2)
	{
	  dighsb->ReadWaveform(digSlot, digChan, "Wave", NULL, fArray,  N, StartAdr);
   	  dighsb->ReadBinaryData(digSlot, digChan, "Wave",readDigCode, NULL, N, StartAdr);
	}
	else
	{
	  dighsb->ReadWaveform(digSlot, digChan, "Wave", fArray, NULL,  N, StartAdr);
      dighsb->ReadBinaryData(digSlot, digChan, "Wave",readDigCode, NULL, N, StartAdr);
	}
				
	//save to file raw capture data
	int *allDigCodeArr  = new int[N];
	for (int count = 0; count <(int)N; count++)
	{
		allDigCodeArr[count] = ((short)(readDigCode[count])) >>2;
		//Cast to int for printing:
		int digCodeHex = (0x3fff & (int)allDigCodeArr[count]); 
		fprintf(fileHandle,"%6d\t%8d\t%10.7f\n",count, allDigCodeArr[count],fArray[count]);
	}
	delete[] allDigCodeArr;
	delete[] readDigCode;

	// Compute Mag FFT of the data:
	float *MagTemp  = new float[(int)N/2];
	LogdBm(N,50, fArray ,MagTemp);

	float *freqArray = new float[(int)N/2];
	int k = 0;
	for(k = 0 ; k<((int)N/2); k++)
	{
		freqArray[k] = k*binResolution;
	}
    double fundPower = MagTemp[M];

  delete [] MagTemp;
  delete [] freqArray;
  dighsb->Stop(digSlot, digChan);
  awghsb->Stop(awgSlot, awgChan);
	  
  tester->WaitmSec(1);
  fclose(fileHandle);
  dighsb->Disconnect(digSlot, digChan);
  awghsb->Disconnect(awgSlot, awgChan);
}
