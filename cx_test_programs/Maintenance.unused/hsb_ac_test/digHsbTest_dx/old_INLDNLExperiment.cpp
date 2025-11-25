// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "digHsbTest.h"
#include "DspHsbCommon.h"
#include "readFileToArray.h"
#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define  NUM_AVGS  50



extern "C" TESTAPP_API void INLDNLExperiment() 
{

	
	
	//===Setup meter for measure DC from AWG===============
	char buff[64];
	char readStr[64];
	UINT gpibAddr = 16;
	double dvmValue = 0.0;
	char equipmentName[8] = "HP3458A";
	bool devStatus = hp3458a_inventory(gpibAddr, equipmentName);
	hp3458a_reset(gpibAddr,0);
	hp3458a_preset(gpibAddr,0);
	hp3458a_set_to_measure_DC(gpibAddr);
	
    //===Get infor from test windown=======================
	CString strNote  = tester->GetModeVarString("NOTE");
	CString strName  = tester->GetParmString("TESTNAME");
	float clockWait  = tester->GetParmFloat("ClockWait");
	float startWait  = tester->GetParmFloat("StartWait");
	float connectWait= tester->GetParmFloat("ConnectWait");
	int   stopLoop   = tester->GetParmInt("StopLoop");
	bool  readFromFile  = true;//(tester->GetParmBool("READ_FROM_FLIE") != FALSE);
	
	//===Get awg and dig slot and chan=====================
	int	digSlot = 8;
	int awgSlot = 4;
	digSlot	= GetSlotNumber(DIGHSB);
	awgSlot = GetSlotNumber(AWGHSB);
	
	int digChan = 1;
	int awgChan = 1;
	awgChan = tester->GetParmInt("CHANNEL");
	digChan = tester->GetParmInt("CHANNEL");

   	unsigned int N = (64 * 1024);

	CString chStr;
	CString str;
	CString dStr;
	chStr = "Channel_1 ";
	if (digChan == 2) {chStr = "Channel_2 ";}

	double sampleFreq = 0.0 ;
	unsigned int StartAdr = 0x0000; // Set capture memory start address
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
//set awg, dig and meter to get data-------------------------------------
	sprintf(fileSave,"%s%s%s%s%d",strNote,serBuff,strName,"_ch",digChan);
	FILE *fileHandle = openSaveFile(fileSave,pathBuff);
	delete [] pathBuff;	
	printBoardInforToFile(digSlot, fileHandle, DIGHSB);
	fprintf(fileHandle,"\nClockWait = %5.3fms; StartWait = %5.3fms; ConnectWait = %5.3fms, StopLoop = %5d\n", clockWait, startWait, connectWait,stopLoop);
	fprintf(fileHandle,"Also Using %s to measure Awg output\n",equipmentName);
	fprintf(fileHandle,"\nNum\t\tInputCode(hx)\tInputcode(de)\tDvmVolt(V)\tDigCodeOrg(16bHx)\t\tDigCode(hx)\tDigCode(de)\tDigVolt(V)\n");
	//str.Format("%s%s%6.2fms,%s%6.2fms,%s%6.2fms", chStr, "ClockWait ",clockWait,"StartWait ", startWait, "ConnectWait ", connectWait); //display to data log 
	//tester->DLog(AUTONUM, str);	
	//str.Format("%s%s%5d", chStr, "StopLoop ",stopLoop); //display to data log 
	//tester->DLog(AUTONUM, str);	


	if (N > ARRAY_SIZE)
	{
		// Number of samples too large!!!
		return;
	}
	
	int binResolution = 1000;
	//====Set Clock and number of Sampling============================
	sampleFreq = 100e6; // sets the internal sample clock
	dighsb->SetClock(digSlot,DIGHSB_CLKSEL_DDS, sampleFreq);
	//N = (int)(sampleFreq /binResolution);		
	N = 10000;
	//====Set offset and connection for DIG============================
	dighsb->SetOffsetReference(digSlot, digChan,DIGHSB_OFFSET_GND,0.0);
	DIGHSB_RANGE	 range   = DIGHSB_RANGE_1_25V;   //gain x1
	DIGHSB_CONN_TYPE connect = DIGHSB_CONN_DUT_SE_P_A;//DIGHSB_CONN_DUT_DIFF_B;//DIGHSB_CONN_DUT_SE_P_B ;//DIGHSB_CONN_COAX_USER;
	DIGHSB_FILTER    filter  = DIGHSB_FILTER_22MHZ;
	dighsb->Connect(digSlot,digChan,connect,range,filter);
	tester->WaitmSec(connectWait);

	//===Setup Awg clock, connection and range=========================
	unsigned int awgN = (240 * 1024);
	double awgFs      = 245.76e6;
	awgN = 32; //(int)(awgFs /binResolution);

	//===Setup connection==============================================
	awghsb->SetClock(awgSlot,AWGHSB_CLKSEL_DDS, sampleFreq);
	tester->WaitmSec(clockWait);
	awghsb->SetOffsetReference(awgSlot, awgChan,AWGHSB_OFFSET_GND,0.0);
	AWGHSB_CONN_TYPE awgConnect = AWGHSB_CONN_DUT_SE_P_A;
	AWGHSB_FILTER    awgFilter  = AWGHSB_FILTER_50MHZ;
	double awgRange             = 2.5;	
	awghsb->Connect(awgSlot,awgChan,awgConnect,awgRange,awgFilter); //AWGHSB_FILTER_50MHZ //AWGHSB_CONN_DUT_DIFF_A

	int i = 0;
	int mainDacSource = 1;
	unsigned short codeForce	= 0x0000;
	unsigned short	maxCode		= 0x7FFF; //2.5V
	unsigned short  HSmidCode	= 0x0000; //(0v)
	unsigned short  LSmidCode	= 0xFFFF; //(0+1lsb)
	unsigned short  minCode		= 0x8000;
	int bitSize = (int)pow(2.0, 16);
	int size	= bitSize + 1; 
	double *dvmVoltArr = new double[size];
	double *digVoltArr = new double[size]; 
	unsigned short *readDigCode = new unsigned short[N]; 
	int *digCodeArr  = new int[bitSize]; 

  AwgHsbSetForceDacBits(awgSlot, awgChan, 32768); //This is now irrelevant because the input attenuator is open
  hp3458a_read_value(gpibAddr, &dvmValue); //PRE READ
	for(i = 0; i<bitSize; i++)
	{
		// Set the Main DAC to 0 Volts at the relevant output: for AWGHSB_CONN_CAL_SE_P: 0x8001, for AWGHSB_CONN_CAL_SE_N: 0x7FFF
		if(i<(int)(bitSize/2))
		{
			codeForce = minCode + i;
		}
		else 
			codeForce = i - 32768; 
		AwgHsbSetForceDacBits(awgSlot, awgChan, codeForce); //This is now irrelevant because the input attenuator is open
		
		//awghsb->SetDcOutput(awgSlot, awgChan, voltForce, mainDacSource);
		tester->WaitmSec(1);
		//===Measure by dig=============================================
		dighsb->DefineWaveform(digSlot, digChan, "Wave",StartAdr, N, 1, 1);
		dighsb->Start(digSlot, digChan, "Wave", false, false);
		float tOut = 50.0e-3; //50ms
		tOut = ((float)N/sampleFreq) * 1.1;
		bool checkTimeout = (dighsb->Wait(digSlot, digChan, tOut) != STISTATUS_OK);
		if(checkTimeout == true)
		{
			str.Format("%s%", "chan%d capture time out", digChan);
			tester->DLog(AUTONUM, str);
		}
	
		//====Read from meter==========================================
		hp3458a_read_value(gpibAddr, &dvmValue);
		dvmVoltArr[i] = dvmValue;
		//===Check for over range bit==================================
		//bool overange = dighsb->GetOverRangeFlag(digSlot, digChan);
	
		//====Read data from digCode from memory===========================
		if(digChan == 2)
		{
			dighsb->ReadWaveform(digSlot, digChan, "Wave", NULL, fArray,  N, StartAdr);
			dighsb->ReadBinaryData(digSlot, digChan, "Wave",NULL, readDigCode,  N, StartAdr);

		}
		else
			dighsb->ReadWaveform(digSlot, digChan, "Wave", fArray, NULL,  N, StartAdr);
			dighsb->ReadBinaryData(digSlot, digChan, "Wave",readDigCode, NULL, N, StartAdr);
		
		dighsb->Stop(digSlot, digChan);
		//dighsb->ReadBinaryData(digSlot, digChan, StartAdr, N, readDigCode);//old
		tester->WaitmSec(1);
		//====Mean of float data from dig=================================
		digVoltArr[i] = Mean (N, fArray );
		
		//====Average ADC readback code====================================
		signed long sumADCcode = 0x0;
		short ADCcode = 0;
		float avgADCcode = 0.0;	
    unsigned short digCodeHex = 0x0000;
		int   resADCcode = 0;
    unsigned int count = 0;
		resADCcode  =  0xffff & ((short)(readDigCode[9998])); //get 10th orginal data 16 bits from driver
    for (count = 0; count <N; count++)
		{
			// shift by 2 bec. ADC is 14bit, not 16bit:
			ADCcode = ((short) (readDigCode[count]));
			sumADCcode = sumADCcode + ADCcode;
		}
		avgADCcode = (((float) sumADCcode) / (4.0 * ((float) N)));  
		avgADCcode += (avgADCcode > 0.0) ? 0.5 : -0.49;
    // Saturation logic:
    avgADCcode = (avgADCcode >  8191) ?  8191 : avgADCcode;
    avgADCcode = (avgADCcode < -8192) ? -8192 : avgADCcode;
    // Cast to int for printing:
    digCodeArr[i] = ((int) avgADCcode);        // read dig code from 10 array location
    digCodeHex = (0x3fff & digCodeArr[i]); 
		//====Write to file============================================
		fprintf(fileHandle,"%5d\t\t0x%4x\t\t%6d\t\t%12.9f\t\t0x%4x\t\t0x%4x\t\t%6d\t\t%12.9f\n",i,codeForce,codeForce,dvmValue,resADCcode,digCodeHex,digCodeArr[i],digVoltArr[i]);
		
	}
	fclose(fileHandle); //close data file
	

//====HISTOGRAM and INL=================================
	//histogram function
	int    dataPoint =  65536;
	int    HistBin   =  65536;

	//experiment read back from file to analyze data will remove when done
	float *outFloat = new float[dataPoint];
	float *outFloat2= new float[dataPoint];
	int   *outInt   = new int[dataPoint];

	char filePathName[128];
	sprintf(filePathName,"%s","C:\\CXTester\\DLog\\DIGHSB\\sn 11373872_INL_DATA\\good_exp_INLDNL_ch1.txt");
	getFileToArray(filePathName, outInt, outFloat, outFloat2);
	
	int k = 0; int lowSize = 32768; 
	int *tempOutArr = new int[dataPoint]; 
	for(k = 0; k< dataPoint; k++)
	{
		if(k<lowSize)
		{
			tempOutArr[k] = outInt[k] - 8192;
		}
		else
		{
			tempOutArr[k] = outInt[k] + 8192;
		}
	}
	
	//-----experiment section done------------------------------
	//do histogram of voltage get from meter
	double minDvmValue = -2.5;//MinVal (N, dvmVoltArr);
	double maxDvmValue = 2.5;//MaxVal (N, dvmVoltArr);
	double *dvmOutVoltArr = new double[HistBin];
	ArrayHistogram (dataPoint, HistBin, minDvmValue, maxDvmValue, outFloat ,dvmOutVoltArr, false);
	
	//ArrayHistogram (dataPoint, HistBin, minDvmValue, maxDvmValue, dvmVoltArr ,dvmOutVoltArr, false);
		

	//INL calculation function
	//DNL calculation function
	//---------------------------------------------------------------
	//do histogram of voltage get from digitizer
	int minLocation = 16384 ; //location
	int maxLocation = 49152 ; 
	double *digOutVoltArr    = new double[HistBin];
	double *sliceDigVoltArr  = new double[dataPoint]; 

	ArrayGetVals (dataPoint, minLocation, maxLocation, 1, outFloat2, sliceDigVoltArr);
	double minDigValue = MinVal ((maxLocation-minLocation), sliceDigVoltArr);//digVoltArr);
	double maxDigValue = MaxVal ((maxLocation-minLocation), sliceDigVoltArr);//digVoltArr);

	ArrayHistogram (dataPoint, HistBin, minDigValue, maxDigValue, sliceDigVoltArr ,digOutVoltArr, false);
	delete []sliceDigVoltArr;
	
	//ArrayHistogram (dataPoint, HistBin, minDigValue, maxDigValue, digVoltArr ,digOutVoltArr, false);


	//----------------------------------------------------------------
	//do histogram of code get from digitizer
	int minCodeLocation = 16384 ; //location
	int maxCodeLocation = 49152 ; 
	int minDigCode  = 0x2520; //MinVal (N, digCodeArr); //
	int maxDigCode  = 0x18e8; //MaxVal (N, digCodeArr); //49152 location
	float *digCodeOut = new float[HistBin];
	int slicePoint = 32768;
	int *sliceCodeArr = new int[slicePoint]; 
	ArrayGetVals (dataPoint, minCodeLocation, maxCodeLocation, 1, tempOutArr, sliceCodeArr);
	ArrayHistogram (dataPoint, HistBin, minDigCode, maxDigCode, sliceCodeArr ,digCodeOut, false);
	delete[]sliceCodeArr;
	
	//ArrayHistogram (dataPoint, HistBin, minDigCode, maxDigCode, digCodeArr ,digCodeOut, false);

	
	//====Clean up==========================================
	dighsb->Disconnect(digSlot, digChan);
	awghsb->Disconnect(awgSlot, awgChan);
	awghsb->BoardInit(awgSlot);
	delete []readDigCode;
	delete []digCodeArr;
	delete []digVoltArr;
	delete []dvmVoltArr;
	tester->WaitmSec(1);
	
	delete[] tempOutArr;
	delete []dvmOutVoltArr;
	delete []digOutVoltArr;
	delete []digCodeOut;

	delete []outFloat; //need to clean after experiment
	delete []outFloat2;
	delete []outInt;	//need to clean after experiment
}

