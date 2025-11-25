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





extern "C" TESTAPP_API void ExperimentFile() 
{
double sampleArray[9] = {91.0e6, 90.5e6, 63.0e6, 75.0e6, 100.5e6, 56.0e6, 75.5e6, 105.0e6, 100e6};
int freqArraySize = 9;
//double sampleArray[2] = {56.0e6, 56.5e6};
//int freqArraySize = 2; 
//  char filePathName[128];
//	sprintf(filePathName,"%s","C:\\CXTester\\DLog\\DIGHSB\\sn 11366437_INL_DATA\\good_INLDNL_ch1.txt");
//  getFileToArray(filePathName, *outInt, *outFloat);
	CString strNote      = tester->GetModeVarString("NOTE");
	CString strName      = tester->GetParmString("TESTNAME");
	BOOL    dualChan     = tester->GetParmBool("DUALCHAN");
	BOOL    extClk       = tester->GetParmBool("EXT_CLK");

	float clockWait   = tester->GetParmFloat("ClockWait");
	float startWait   = tester->GetParmFloat("StartWait");
	float connectWait = tester->GetParmFloat("ConnectWait");
	int   stopLoop    = tester->GetParmInt("StopLoop");
	int slot = 8; 
	//slot	= GetSlotNumber(DIGHSB);//tester->GetModeVarInt("SLOT");//get slot from Mode Variable measure SLOT
	int chan = 1;
	chan = tester->GetParmInt("CHANNEL");
   
	float upLimit = 80;
	float loLimit = 57;
	//chan = 1;
	unsigned int N = (64 * 1024);
	STEPREG readData  = 0x0;
	STEPREG readData1 = 0x0;
	STEPREG readData2 = 0x0;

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
	fprintf(fileHandle,"\nClockWait = %5.3fms; StartWait = %5.3fms; ConnectWait = %5.3fms, StopLoop = %5d\n", clockWait, startWait, connectWait,stopLoop);
	fprintf(fileHandle,"\nSampleFreq(MHz)\t\tToneFreq2(MHz)\tFundMag(dBm)\tSNHR(dB)\tClkDIV\tVcoDIV\tVCOFreq(MHz)\n");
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
	if ( !extClk)
	{
		//DigHsbSet10MHzClock(slot,DIGHSB_EXT_10MHZ);
		sampleFreq = 105e6; // sets the internal sample clock
		dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS, sampleFreq);
		//DigHsbSet10MHzClock(slot,DIGHSB_EXT_10MHZ);
		//DigHsbSet10MHzClock(slot,DIGHSB_INT_10MHZ); // new ssba
		//dighsb->SelectClock(slot,DIGHSB_CLKSEL_EXT_SYS); 
	} 
	else
	{
		DigHsbSet10MHzClock(slot,DIGHSB_INT_10MHZ);
		DigHsbSet10MHzClock(slot,DIGHSB_EXT_10MHZ);
		dighsb->SelectClock(slot,DIGHSB_CLKSEL_EXT_SYS);  // or DIGHSB_CLKSEL_EXT_DUT
	}

//	dighsb->SetOffsetReference(slot, 1,DIGHSB_OFFSET_DAC,0.0);
//	dighsb->SetOffsetReference(slot, 2,DIGHSB_OFFSET_DAC,0.0);
//	dighsb->SetOffsetReference(slot, 1,DIGHSB_OFFSET_GND,0.0);
//	dighsb->SetOffsetReference(slot, 2,DIGHSB_OFFSET_GND,0.0);
	dighsb->SetOffsetReference(slot, chan,DIGHSB_OFFSET_GND,0.0);
	unsigned int compDacPSetting = 	0x0000; 
	unsigned int compDacNSetting = 	0x0000; 
//	DigHsbSetCompensationDacBits(slot, 1, DIGHSB_COMPDAC_P, compDacPSetting);
//	DigHsbSetCompensationDacBits(slot, 1, DIGHSB_COMPDAC_M, compDacNSetting);
//	DigHsbSetCompensationDacBits(slot, 2, DIGHSB_COMPDAC_P, compDacPSetting);
//	DigHsbSetCompensationDacBits(slot, 2, DIGHSB_COMPDAC_M, compDacNSetting);

	DIGHSB_RANGE	 range   = DIGHSB_RANGE_75MV;//DIGHSB_RANGE_200MV;//DIGHSB_RANGE_310MV;//DIGHSB_RANGE_625MV;//DIGHSB_RANGE_75MV;//DIGHSB_RANGE_150MV;////DIGHSB_RANGE_400MV;//DIGHSB_RANGE_875MV;//DIGHSB_RANGE_1_25V;   //gain x1
	DIGHSB_CONN_TYPE connect = DIGHSB_CONN_DUT_SE_P_A;//DIGHSB_CONN_DUT_DIFF_B;//DIGHSB_CONN_DUT_SE_P_B ;//DIGHSB_CONN_COAX_USER;
	DIGHSB_FILTER    filter  = DIGHSB_FILTER_22MHZ;//DIGHSB_FILTER_BYPASS;//DIGHSB_FILTER_BYPASS;  //DIGHSB_FILTER_40MHZ, DIGHSB_FILTER_28MHZ, DIGHSB_FILTER_22MHZ,
	dighsb->Connect(slot,chan,connect,range,filter);
	//range = DIGHSB_RANGE_3_5V;
	//dighsb->Connect(slot,1,connect,range,filter);
	//dighsb->Connect(slot,2,connect,range,filter);

	if(dualChan)
	{
		dighsb->Connect(slot,2,connect,range,filter);
	}

	tester->WaitmSec(connectWait);
	int loopRun = 0; 
	sampleFreq = 105e6 ;
	double inputFreq  = 10e6;
    int binResolution = 100;
	
for(loopRun = 0; loopRun <stopLoop; loopRun++)
{
  int index = 0;
	for(index = 0; index < freqArraySize; index++) 
	{	
		sampleFreq = 105e6; //sampleArray[index];
		//sampleFreq = 51e6;104857600		
		N = (int)(sampleFreq /binResolution);///50; ///20; //to has bin of tone = inputFreq/1000		
		if(extClk) //select external clk from AWG
		{
			//set AWG sampling clock, use awgsampling clock feed to dig ext sampling clock path
			AWGHSB_10MHZ_CLK slect_10MHz = AWGHSB_EXT_10MHZ;
			int awgSlot = GetSlotNumber(AWGHSB);
			//AwgHsbSet10MHzClock(awgSlot,slect_10MHz);  //setup AWG to ext 10MHz Ref to test J2
			awghsb->SetClock(awgSlot,AWGHSB_CLKSEL_DDS, sampleFreq);
			dighsb->SelectClock(slot,DIGHSB_CLKSEL_EXT_SYS);  // or DIGHSB_CLKSEL_EXT_DUT
		    //int awgChan = 2;
			//awghsb->SetOffsetReference(awgSlot,awgChan,AWGHSB_OFFSET_DUT,1.0);//AWGHSB_OFFSET_DAC

		}
		else
		{	//select DIG 
			dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS, sampleFreq);
		}
		tester->WaitmSec(clockWait);

		dighsb->DefineWaveform(slot, chan, "Wave",StartAdr, N, 1, 0);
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
		float *MagTemp  = new float[(int)N/2];
		LogdBm(N,50, fArray ,MagTemp);
		
		float *freqArray = new float[(int)N/2];
		int k = 0;
		for(k = 0 ; k<((int)N/2); k++)
		{
			freqArray[k] = k*binResolution;
		}
		
		//double inputFreq   = (sampleFreq *clkDIV / 16.0);
		int M  = CalculateBin(N, sampleFreq, &inputFreq);
		double fundPower = MagTemp[M];
		LogdBc(N,M, fArray ,MagTemp);
	/*	//Do real FFT then clear all bin except main Tone
		float *realFFT = new float[N];
		RFFT(fArray, realFFT, N);
		int m = 0;
		for(m = 0; m<=N; m++)
		{
			if(m != M){realFFT[m] = 0.0;}
		}
		//Do invert FFT to get back idea waveform
		float *outWaveform = new float[N];
		RIFFT(realFFT, outWaveform, N);
		tester->WaitmSec(1);
		delete[] realFFT;
		delete[] outWaveform;
*/

		bool rmsBool = false;
		float *MagSpec  = new float[N/2];
		Magfft (N, rmsBool, fArray ,MagSpec); //get Magfft array     
		float outSNHR_dB = SNHR (N, M, MagSpec, 1);    
		//delete [] MagSpec;
        chStr = "Channel 1 ";
		if(chan == 2) {chStr = "Channel 2 ";}
		fprintf(fileHandle,"%10.5f\t\t%10.5f\t%10.5f\t%10.5f\t%2.0f\t%2.0f\t%10.5f\t%s\n",
			(sampleFreq/1e6),(inputFreq/1e6),fundPower, outSNHR_dB,clkDIV, vcoDIV, (VCOFreq/1e6),chStr);
		if(outSNHR_dB <loLimit)
		{
			fprintf(fileHandle,"%10.5f\t\t%10.5f\t%10.5f\t%10.5f_F\t%2.0f\t%2.0f\t%10.5f\t%s\n",
			(sampleFreq/1e6),(inputFreq/1e6),fundPower, outSNHR_dB,clkDIV, vcoDIV, (VCOFreq/1e6),chStr);
		}
		str.Format("%s%s%4.1f%s", chStr, "fundamental Power at ", (sampleFreq/1e6), " MHz");
		tester->DLog(AUTONUM, str, fundPower, -3, +4, U_dBm);
 		str.Format("%s%s%10.5f%s", chStr, "SNHR at SampleFreq ",(sampleFreq/1e6),"MHz is "); //display to data log 
		tester->DLog(AUTONUM, str, outSNHR_dB, loLimit, upLimit,U_dB);
		if(outSNHR_dB <57.00) //this is use for trap on fail to debug will be remove
		{
			//tester->WaitmSec(1);
			//long long tw = DigHsbReadDDS(slot,DIGHSB_DIV_DDS);
			//tw = DigHsbReadDDS(slot,DIGHSB_FREQ_DDS);
			tester->WaitmSec(1);
		}

//------Channel 2 if Dual = True -------------------------------------------------
		if (dualChan)
		{
			float *MagTemp2  = new float[N/2];
			LogdBm(N,50, fArray2 ,MagTemp2);

			Magfft (N, rmsBool, fArray2 ,MagSpec); //get Magfft array     
			outSNHR_dB = SNHR (N, M, MagSpec, 1);    
		
			chStr = "Channel 2 ";
			fprintf(fileHandle,"%10.5f\t\t%10.5f\t%10.5f\t%10.5f\t%2.0f\t%2.0f\t%10.5f__%s\n",
				(sampleFreq/1e6),(inputFreq/1e6),fundPower, outSNHR_dB,clkDIV, vcoDIV, (VCOFreq/1e6),chStr);
			if(outSNHR_dB <loLimit)
			{
				fprintf(fileHandle,"%10.5f\t\t%10.5f\t%10.5f\t%10.5f_F\t%2.0f\t%2.0f\t%10.5f__%s\n",
				(sampleFreq/1e6),(inputFreq/1e6),fundPower, outSNHR_dB,clkDIV, vcoDIV, (VCOFreq/1e6),chStr);
			}

			str.Format("%s%s%4.1f%s", chStr, "fundamental Power at ", (sampleFreq/1e6), " MHz");
			tester->DLog(AUTONUM, str, fundPower, -3, +4, U_dBm);
 			str.Format("%s%s%10.5f%s", chStr, "SNHR at SampleFreq ",(sampleFreq/1e6),"MHz is "); //display to data log 
			tester->DLog(AUTONUM, str, outSNHR_dB, loLimit, upLimit,U_dB);
			if(outSNHR_dB <58.00) //this is use for trap on fail to debug
			{
				tester->WaitmSec(1);
			}
			delete [] MagTemp2;

		}
//---------------------------------------------------------------		
		delete [] MagSpec;
		delete [] freqArray;
		delete [] MagTemp;
		dighsb->Disconnect(slot, 1);
		dighsb->Disconnect(slot, 2);
	}
 }
	tester->WaitmSec(1);
	fclose(fileHandle);
}
