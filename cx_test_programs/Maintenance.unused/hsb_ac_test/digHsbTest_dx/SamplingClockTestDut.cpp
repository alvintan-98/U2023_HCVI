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




extern "C" TESTAPP_API void SamplingClockTestDut() 
{
	//int SN = tester->GetModeVarInt("SERIAL_NUMBER");
    CString strNote = tester->GetModeVarString("NOTE");
	CString strName = tester->GetParmString("TESTNAME");

	
	int sourceSlot = 4;
	int slot = GetSlotNumber(DIGHSB);//tester->GetModeVarInt("SLOT");//get slot from Mode Variable measure SLOT
	CString strType = tester->GetModeVarString("SOURCE_TYPE");
	//int slot = tester->GetParmInt("SLOT");
	//int slot = GetSlotNumber(DIGHSB);
	//if ( !(slot && g_initialized) )
    //return;
	int chan = tester->GetParmInt("CHANNEL");

    unsigned int N = (16 * 1024);
	STEPREG chanAdrOffset = 0x0;	
	STEPREG readDataMemHig = 0x0;
	STEPREG readDataMemMid = 0x0;
	STEPREG readDataMemLow = 0x0;
	STEPREG readDataDummy = 0x0;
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
	fprintf(fileHandle,"\nSampleFreq(MHz)\t\tToneFreq2(MHz)\tFundMag(dBm)\tSNHR(dB)\tClkDIV\tVcoDIV\tVCOFreq(MHz)\n");

	//FILE *fileHandle = openSaveFile(fileName, pathBuff);

	if (chan == 2)
	{
		chanAdrOffset = DIGHSB_MEM_ADR_OFFSET;
		chStr = "Channel 2 ";
	}
    
	if (N > ARRAY_SIZE)
	{
		// Number of samples too large!!!
		return;
	}

    // Select sampling clock:
	if (1) {
	 	sampleFreq = 51e6; // FR DDS sets the internal sample clock
		//dighsb->WriteRegister(slot, 0x7A, 0);  // dsp clock domain reset
		dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS, sampleFreq);
		DigHsbSet10MHzClock(slot,DIGHSB_EXT_10MHZ);
		//DigHsbSet10MHzClock(slot,DIGHSB_INT_10MHZ); // new ssba
	} 
	else
	{
		DigHsbSet10MHzClock(slot,DIGHSB_INT_10MHZ);
		DigHsbSet10MHzClock(slot,DIGHSB_EXT_10MHZ);
		dighsb->SelectClock(slot,DIGHSB_CLKSEL_EXT_SYS);  // or DIGHSB_CLKSEL_EXT_DUT
	}


	DIGHSB_RANGE	 range   = DIGHSB_RANGE_875MV; //DIGHSB_RANGE_1_25V;   //gain x1
	DIGHSB_CONN_TYPE connect = DIGHSB_CONN_DUT_SE_N_A;//DIGHSB_CONN_DUT_DIFF_A; //DIGHSB_CONN_COAX_USER;
	DIGHSB_FILTER    filter  = DIGHSB_FILTER_BYPASS;//DIGHSB_FILTER_22MHZ;//DIGHSB_FILTER_BYPASS;  //DIGHSB_FILTER_40MHZ, DIGHSB_FILTER_28MHZ, DIGHSB_FILTER_22MHZ,

	//DigHsbSetOffsetReference(slot,chan,DIGHSB_OFFSET_DAC,0.0);
	dighsb->SetOffsetReference(slot, chan,DIGHSB_OFFSET_DAC,0.0);
	
	float voltP = 0.0;
	float voltM = 0.0;
	//DigHsbSetCompensationDac(slot, chan, DIGHSB_COMPDAC_P, voltP);
	//DigHsbSetCompensationDac(slot, chan, DIGHSB_COMPDAC_M, voltM);

	dighsb->Connect(slot,chan,connect,range,filter);
	tester->WaitmSec(20);


	for(sampleFreq = 51e6; sampleFreq<=105e6 ; sampleFreq = sampleFreq + 500e3) //(200 for 150MHz)
	{	
		
		if(strType == "DIG")
		{
			dighsb->SetClock(sourceSlot,DIGHSB_CLKSEL_DDS, sampleFreq);
		}
		else if (strType == "AWG")
		{
			awghsb->SetClock(sourceSlot,AWGHSB_CLKSEL_DDS, sampleFreq);
		}
		
		dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS, sampleFreq);
		tester->WaitmSec(1000);
			//if(chan == 2)
			//{
			//dighsb->WriteRegister(slot, 0x7b, 0x1); //write 1 to flip phase 180 on clock in FPGA
			//}
			//else
			//{
			//dighsb->WriteRegister(slot, 0x7b, 0x0); //write 0 to flip phase 0 on clock in FPGA
			//}
		// Start collecting ADC samples (immediate PC trigger mode):
		dighsb->Start(slot, chan, StartAdr, N, DIGHSB_TRIGGER_CPU, FALSE);
		tester->WaitmSec(200);

		// Read out samples from memory using driver
		if(chan == 2)
		{
			dighsb->ReadWaveform(slot, chan, StartAdr, N, NULL, fArray);
		}
		else
		{
			dighsb->ReadWaveform(slot, chan, StartAdr, N, fArray, NULL);
		}

		dighsb->ReadRegister(slot,DIGHSB_CLK_DIV, &readData);  //read back DIV data reg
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

		double inputFreq   = (sampleFreq *clkDIV / 16.0);
		int M  = CalculateBin(N, sampleFreq, &inputFreq);
		double fundPower = MagTemp[M];

		bool rmsBool = false;
		float *MagSpec  = new float[N/2];
		Magfft (N, rmsBool, fArray ,MagSpec); //get Magfft array     
		float outSNHR_dB     = SNHR (N, M, MagSpec, 1);    
		delete [] MagSpec;

		fprintf(fileHandle,"%10.5f\t\t%10.5f\t%10.5f\t%2.0f\t%2.0f\t%2.0f\t%10.5f\n",(sampleFreq/1e6),(inputFreq/1e6),fundPower, outSNHR_dB,clkDIV, vcoDIV, (VCOFreq/1e6));
		str.Format("%s%s%4.1f%s", chStr, "fundamental Power at ", (sampleFreq/1e6), " MHz");
		tester->DLog(AUTONUM, str, fundPower, -3, +4, U_dBm);
 		str.Format("%s%s%10.5f%s", chStr, "SNHR at SampleFreq ",(sampleFreq/1e6),"MHz is "); //display to data log 
		tester->DLog(AUTONUM, str, outSNHR_dB, 40, 80,U_dB);

		delete [] MagTemp;

	}

	tester->WaitmSec(10);
	fclose(fileHandle);
}
