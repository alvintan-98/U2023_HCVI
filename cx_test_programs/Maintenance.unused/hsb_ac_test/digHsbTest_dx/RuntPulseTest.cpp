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




extern "C" TESTAPP_API void RuntPulseTest() 
{
//double sampleArray[13] = {91.0e6, 90.5e6, 63.0e6, 102e6, 75.0e6, 100.5e6, 56.0e6, 102.4e6, 81.92e6, 102.4e6, 75.5e6, 105.0e6, 100e6};
double sampleArray[15] = {75e6, 75.5e6, 105e6, 81.92e6, 102.4e6, 105e6, 81.92e6, 75.5e6, 102.4e6, 81.92e6, 91e6, 105e6, 91e6, 80e6, 75e6};
int freqArraySize = 15;
//double sampleArray[2] = {56.0e6, 56.5e6};
//int freqArraySize = 2; 
    CString strNote      = tester->GetModeVarString("NOTE");
	CString strName      = tester->GetParmString("TESTNAME");
	BOOL	dualChan     = tester->GetParmBool("DUALCHAN"    );
	BOOL    extClk       = tester->GetParmBool("EXT_CLK");
	bool    SixteenBits  = (tester->GetParmBool("Sixteen_Bits") != FALSE);

	float clockWait   = tester->GetParmFloat("ClockWait");
	float startWait   = tester->GetParmFloat("StartWait");
	float connectWait = tester->GetParmFloat("ConnectWait");
	int   stopLoop    = tester->GetParmInt("StopLoop");
	int slot = GetSlotNumber(DIGHSB);//tester->GetModeVarInt("SLOT");//get slot from Mode Variable measure SLOT
	int chan = tester->GetParmInt("CHANNEL");
	int awgSlot = 4; //delare variable  
 	char  promptBuff[128];
	char  buff[128];
  unsigned int result = 0;
	sprintf(promptBuff, "Connect 10MHz CLK Ref to 10MHz external filter, to DIG_DUT_SE_P_B CH1 & CH2 ");
	result = tester->PromptBox(promptBuff, PB_YESNO);
	
if(result == PBR_YES)
{
	float upLimit = 80;
	float loLimit = 57;
	float fundLoLimit = -5;
	float fundHiLimit =  3;
	float sfdrUpLimit = 120;
	float sfdrLoLimit = 75;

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
	if ( !extClk )
	{
		//DigHsbSet10MHzClock(slot,DIGHSB_EXT_10MHZ);
		sampleFreq = 91e6; // sets the internal sample clock
		dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS, sampleFreq);
		//DigHsbSet10MHzClock(slot,DIGHSB_EXT_10MHZ);
		//DigHsbSet10MHzClock(slot,DIGHSB_INT_10MHZ); // new ssba
		//dighsb->SelectClock(slot,DIGHSB_CLKSEL_EXT_SYS); 
	} 
	else
	{
		awgSlot = GetSlotNumber(AWGHSB);
		//DigHsbSet10MHzClock(slot,DIGHSB_INT_10MHZ);
		//DigHsbSet10MHzClock(slot,DIGHSB_EXT_10MHZ);
		dighsb->SelectClock(slot,DIGHSB_CLKSEL_EXT_SYS);  // or DIGHSB_CLKSEL_EXT_DUT
	}

	dighsb->SetOffsetReference(slot, chan,DIGHSB_OFFSET_GND, 0.0);//DIGHSB_OFFSET_DAC,0.0);

	unsigned int compDacPSetting = 	0x0000; 
	unsigned int compDacNSetting = 	0x0000; 
	//DigHsbSetCompensationDacBits(slot, chan, DIGHSB_COMPDAC_P, compDacPSetting);
	//DigHsbSetCompensationDacBits(slot, chan, DIGHSB_COMPDAC_M, compDacNSetting);

	DIGHSB_RANGE	 range   = DIGHSB_RANGE_310MV;   //gain x4 DIGHSB_RANGE_310MV; //
	DIGHSB_CONN_TYPE connect = DIGHSB_CONN_DUT_SE_P_B;//DIGHSB_CONN_COAX_USER;//DIGHSB_CONN_COAX_SYS; //
	DIGHSB_FILTER    filter  = DIGHSB_FILTER_22MHZ;//DIGHSB_FILTER_BYPASS;//DIGHSB_FILTER_22MHZ;//DIGHSB_FILTER_BYPASS;  //DIGHSB_FILTER_40MHZ, DIGHSB_FILTER_28MHZ, DIGHSB_FILTER_22MHZ,
	dighsb->Connect(slot,1,connect,range,filter); // connect path to have 50ohm system terminate for signal
	dighsb->Connect(slot,2,connect,range,filter); // connect path to have 50ohm system terminate for signal

	dighsb->Connect(slot,chan,connect,range,filter);

	if(dualChan)
	{
		dighsb->SetOffsetReference(slot, 2,DIGHSB_OFFSET_GND,0.0);
		//DigHsbSetCompensationDacBits(slot, 2, DIGHSB_COMPDAC_P, compDacPSetting);
		//DigHsbSetCompensationDacBits(slot, 2, DIGHSB_COMPDAC_M, compDacNSetting);
		dighsb->Connect(slot,2,connect,range,filter);
	}

	tester->WaitmSec(connectWait);
	int loopRun = 0; 
	sampleFreq = 105e6 ;
	double inputFreq  = 10e6;
	int binResolution = tester->GetParmInt("BIN_RESOLUTION");//1000;
	for(loopRun = 0; loopRun <stopLoop; loopRun++)
	{
		int index = 0;
		for(index = 0; index < freqArraySize; index++) 
		{	
			
			sampleFreq = sampleArray[index];
			//sampleFreq = 51e6;		
			N = (int) (sampleFreq /binResolution); //50; ///20; //to has bin of tone = inputFreq/1000
			if(extClk) //select external clk from AWG
			{
				//set AWG sampling clock, use awgsampling clock feed to dig ext sampling clock path
				//AWGHSB_10MHZ_CLK slect_10MHz = AWGHSB_EXT_10MHZ;
				//AwgHsbSet10MHzClock(awgSlot,slect_10MHz);  //setup AWG to ext 10MHz Ref to test J2
				//AwgHsbSetClkDividers(slot, 6, 4); 
				awghsb->SetClock(awgSlot,AWGHSB_CLKSEL_DDS, sampleFreq);
				dighsb->SelectClock(slot,DIGHSB_CLKSEL_EXT_SYS);  // or DIGHSB_CLKSEL_EXT_DUT
			}
			else
			{	//select DIG 
				//DigHsbSetClkDividers(slot, 6, 4); 
				//tester->WaitmSec(50);
				dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS, sampleFreq);
			}
			tester->WaitmSec(clockWait);

			int M  = CalculateBin(N, sampleFreq, &inputFreq);

			//dighsb->Start(slot, chan, StartAdr, N, DIGHSB_TRIGGER_CPU, FALSE);//OLD DRIVER
			dighsb->DefineWaveform(slot, chan, "Wave",StartAdr, N, 1);
			dighsb->Start(slot, chan, "Wave", 0,0);
			float tOut = 50.0e-3; //50ms
			tOut = ((float)N/sampleFreq) * 1.9;
			bool checkTimeout = (dighsb->Wait(slot, chan, tOut) != STISTATUS_OK);
			if(checkTimeout == true)
			{
				str.Format("Channel%d capture time out", chan);
				tester->DLog(AUTONUM, str);
			}

			// Read out samples from memory using driver
			//dighsb->ReadWaveform(slot, chan, StartAdr, N, fArray); //OLD DRIVER
			if(chan == 2)
			{
				dighsb->ReadWaveform(slot, chan, "Wave", NULL, fArray,  N, StartAdr, SixteenBits);
			}
			else
				dighsb->ReadWaveform(slot, chan, "Wave", fArray, NULL,  N, StartAdr, SixteenBits);

			if(dualChan)
			{
				//dighsb->Start(slot, 2, StartAdr, N, DIGHSB_TRIGGER_CPU, FALSE);
				dighsb->DefineWaveform(slot, 2, "Wave2",StartAdr, N, 1);
				dighsb->Start(slot, 2, "Wave2", false);
				checkTimeout = (dighsb->Wait(slot, 2, tOut) != STISTATUS_OK);
				if(checkTimeout == true)
				{
					str.Format("%s%", "chan2 capture time out");
					tester->DLog(AUTONUM, str);
				}
				dighsb->ReadWaveform(slot, 2, "Wave2", NULL, fArray2, N, StartAdr, SixteenBits);
			}
			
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
	    
			double fundPower = MagTemp[M];
			bool rmsBool = false;
			float *MagSpec  = new float[N/2];
			Magfft (N, rmsBool, fArray ,MagSpec); //get Magfft array     
			float outSNHR_dB = SNHR (N, M, MagSpec, 1000); //s12200);    
			//delete [] MagSpec;
			//chStr = "Channel 1 ";
			fprintf(fileHandle,"%10.5f\t\t%10.5f\t%10.5f\t%10.5f\t%2.0f\t%2.0f\t%10.5f\t%s\n",
				(sampleFreq/1e6),(inputFreq/1e6),fundPower, outSNHR_dB,clkDIV, vcoDIV, (VCOFreq/1e6),chStr);
			if(outSNHR_dB <loLimit)
			{
				fprintf(fileHandle,"%10.5f\t\t%10.5f\t%10.5f\t%10.5f_F\t%2.0f\t%2.0f\t%10.5f\t%s\n",
				(sampleFreq/1e6),(inputFreq/1e6),fundPower, outSNHR_dB,clkDIV, vcoDIV, (VCOFreq/1e6),chStr);
			}
			str.Format("%s%s%4.1f%s", chStr, "fundamental Power at ", (sampleFreq/1e6), " MHz");
			tester->DLog(AUTONUM, str, fundPower, fundLoLimit, fundHiLimit, U_dBm);
 			str.Format("%s%s%10.5f%s", chStr, "SNHR at SampleFreq ",(sampleFreq/1e6),"MHz is "); //display to data log 
			tester->DLog(AUTONUM, str, outSNHR_dB, loLimit, upLimit,U_dB);
			
			//print line below to debug timming between FPGA and ADC
			float outSFDR_dB     = SFDR (N, M, 10.0,MagSpec);
			str.Format("%s%s%10.5f%s", chStr, "SFDR at SampleFreq ",(sampleFreq/1e6),"MHz is "); //display to data log 
			tester->DLog(AUTONUM, str, outSFDR_dB, sfdrLoLimit, sfdrUpLimit,U_dB);
			
			if(outSNHR_dB <loLimit || outSFDR_dB < sfdrLoLimit) //this is use for trap on fail to debug will be remove
			{
				tester->WaitmSec(1);
				long long tw = DigHsbReadDDS(slot,DIGHSB_DIV_DDS);
				tw = DigHsbReadDDS(slot,DIGHSB_FREQ_DDS);
				tester->WaitmSec(1);
			}

	//------Channel 2 if Dual = True -------------------------------------------------
			if (dualChan)
			{
				float *MagTemp2  = new float[N/2];
				LogdBm(N,50, fArray2 ,MagTemp2);

				Magfft (N, rmsBool, fArray2 ,MagSpec); //get Magfft array     
				outSNHR_dB = SNHR (N, M, MagSpec, 1000); //2200);    
			
				chStr = "Channel 2 ";
				fprintf(fileHandle,"%10.5f\t\t%10.5f\t%10.5f\t%10.5f\t%2.0f\t%2.0f\t%10.5f__%s\n",
					(sampleFreq/1e6),(inputFreq/1e6),fundPower, outSNHR_dB,clkDIV, vcoDIV, (VCOFreq/1e6),chStr);
				if(outSNHR_dB <loLimit)
				{
					fprintf(fileHandle,"%10.5f\t\t%10.5f\t%10.5f\t%10.5f_F\t%2.0f\t%2.0f\t%10.5f__%s\n",
					(sampleFreq/1e6),(inputFreq/1e6),fundPower, outSNHR_dB,clkDIV, vcoDIV, (VCOFreq/1e6),chStr);
				}

				str.Format("%s%s%4.1f%s", chStr, "fundamental Power at ", (sampleFreq/1e6), " MHz");
				tester->DLog(AUTONUM, str, fundPower, fundLoLimit, fundHiLimit, U_dBm);
 				str.Format("%s%s%10.5f%s", chStr, "SNHR at SampleFreq ",(sampleFreq/1e6),"MHz is "); //display to data log 
				tester->DLog(AUTONUM, str, outSNHR_dB, loLimit, upLimit,U_dB);
				if(outSNHR_dB <57.00) //this is use for trap on fail to debug
				{
					tester->WaitmSec(1);
				}
				delete [] MagTemp2;
				dighsb->Stop(slot,2);
		  }
//---------------------------------------------------------------		
	
		delete [] MagSpec;
		delete [] MagTemp;
		delete [] freqArray;
		dighsb->Stop(slot, chan);
		tester->WaitmSec(10);
	   }
  }
	tester->WaitmSec(1);
	fclose(fileHandle);
	dighsb->Disconnect(slot, chan);
	//dighsb->Disconnect(slot, 2);

 }
 else
 {
     sprintf (buff,"...Skip Test RuntPULSE %d", slot);
	 ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
 }
}
