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
bool Rf16GeneratorInit();

extern "C" TESTAPP_API void PointClockDevTest() 
{
double sampleArray[12] = {51e3, 71e3, 101.0e3, 15.5e6, 17.5e6, 19.5e6, 21.5e6, 25.5e6, 27.5e6, 33.5e6, 35.5e6, 37.5e6};
int freqArraySize = 12;

    CString strNote      = tester->GetModeVarString("NOTE");
	CString strName      = tester->GetParmString("TESTNAME");
	BOOL    dualChan     = tester->GetParmBool("DUALCHAN");
	BOOL    extClk       = tester->GetParmBool("EXT_CLK");
	bool    SixteenBits  = (tester->GetParmBool("Sixteen_Bits") != FALSE);

	float clockWait   = tester->GetParmFloat("ClockWait");
	float startWait   = tester->GetParmFloat("StartWait");
	float connectWait = tester->GetParmFloat("ConnectWait");
	int   stopLoop    = tester->GetParmInt("StopLoop");
	int slot    = GetSlotNumber(DIGHSB);
	int chan    = tester->GetParmInt("CHANNEL");
	int awgSlot = GetSlotNumber(AWGHSB);; //delare variable  
 	char  promptBuff[128];
	char  buff[128];
	unsigned int result = 0;
	if(dualChan){chan = 3;}

	sprintf(promptBuff, "Connect Generator to spliter then to CH1 & CH2 ");
	result = tester->PromptBox(promptBuff, PB_YESNO);
if(result == PBR_YES)
{
	float upLimit = 80;
	float loLimit = 57;
	float fundLoLimit = -4;
	float fundHiLimit =  4;
	unsigned int N = (64 * 1024);
	STEPREG readData  = 0x0;
	STEPREG readData1 = 0x0;
	STEPREG readData2 = 0x0;

	STEPREG memStatus = 0x0;
	STEPREG dspStatus = 0x0;
	STEPREG dig_chan_offset = 0x000;

	CString chStr;
	CString str;
	CString dStr;
	chStr = "Channel_1 ";
    if (chan == 2) 
	{ 
		chStr = "Channel_2 ";
		dig_chan_offset = 0x80;
	}
	else{chStr = "Dual_Chan ";}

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
	str.Format("%s%s%6.2fms,%s%6.2fms,%s%6.2fms", chStr, "ClockWait ",clockWait,"StartWait ", startWait, "ConnectWait ", connectWait); //display to data log 
	tester->DLog(AUTONUM, str);
	if(dualChan)
	{
		str.Format("%s%s%5d", "Dual_Chan ", "StopLoop ",stopLoop); //display to data log 
	}	
	else
	{
		str.Format("%s%s%5d", chStr, "StopLoop ",stopLoop); //display to data log 
	}
	tester->DLog(AUTONUM, str);	
	
	if (N > ARRAY_SIZE)
	{
		// Number of samples too large!!!
		return;
	}

    // Select sampling clock:
	if ( !extClk )
	{
		sampleFreq = 91e6; // sets the internal sample clock
		dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS, sampleFreq);
	} 
	else
	{
		awgSlot = GetSlotNumber(AWGHSB);
		dighsb->SelectClock(slot,DIGHSB_CLKSEL_EXT_SYS);  // or DIGHSB_CLKSEL_EXT_DUT
	}

	dighsb->SetOffsetReference(slot, chan,DIGHSB_OFFSET_GND, 0.0);//DIGHSB_OFFSET_DAC,0.0);
	DIGHSB_RANGE	 range   = DIGHSB_RANGE_310MV;   //gain x4 DIGHSB_RANGE_310MV; //
	DIGHSB_CONN_TYPE connect = DIGHSB_CONN_DUT_SE_P_B;//DIGHSB_CONN_COAX_SYS; //
	DIGHSB_FILTER    filter  = DIGHSB_FILTER_22MHZ;//DIGHSB_FILTER_BYPASS;//DIGHSB_FILTER_22MHZ;//DIGHSB_FILTER_BYPASS;  //DIGHSB_FILTER_40MHZ, DIGHSB_FILTER_28MHZ, DIGHSB_FILTER_22MHZ,
	dighsb->Connect(slot,1,connect,range,filter); //coneect both chan for 50ohm term
	dighsb->Connect(slot,2,connect,range,filter);
	tester->WaitmSec(connectWait);

	double inputFreq  = 5.0e3; //300e3; //10e6;
    int gpibGen1 = 1; //gpibAddr = 15
	float level1 = 4 dBm;
	RfGenerators.SetOutput( inputFreq, level1, CRfGenAssgn(FuncLO, SideUnkn) );

	sampleFreq = 75.0e6 ;
	int binResolution = tester->GetParmInt("BIN_RESOLUTION");//1000;
	dighsb->EnablePointClockDivider(slot, chan);
	int index = 0;
	for(index = 0; index < freqArraySize; index++) 
	{	
		
		sampleFreq = sampleArray[index];
		//sampleFreq = 51e6;		
		N = (int) (sampleFreq /binResolution); //50; ///20; //to has bin of tone = inputFreq/1000
		if(extClk) //select external clk from AWG
		{
			AwgHsbSetClkDividers(slot, 6, 4); 
			awghsb->SetClock(awgSlot,AWGHSB_CLKSEL_DDS, sampleFreq);
			dighsb->SelectClock(slot,DIGHSB_CLKSEL_EXT_SYS);  // or DIGHSB_CLKSEL_EXT_DUT
		}
		else
		{	
			//dighsb->WriteRegister(slot,DIGHSB_DCM_CLKENA  ,0x3); //disable  DSP clock 
			dighsb->SetSampleRate(slot,DIGHSB_CLKSEL_DDS, sampleFreq);
			tester->WaitmSec(clockWait);
			//dighsb->WriteRegister(slot,DIGHSB_DCM_CLKENA  ,0x7); //enable  DSP clock 
		}
			
		tester->WaitmSec(clockWait);
		double tempTone = inputFreq;
		int M  = CalculateBin(N, sampleFreq, &tempTone);
		dighsb->DefineWaveform(slot, chan, "Wave",StartAdr, N, 1);
		dighsb->Start(slot, chan, "Wave", 0,0);
		float tOut = 50.0e-3; //50ms
		tOut = ((float)N/sampleFreq) * 10.0 ;
		bool checkTimeout = (dighsb->Wait(slot, chan, tOut) != STISTATUS_OK);
		if(checkTimeout == true)
		{
			str.Format("Channel%d capture time out", chan);
			tester->DLog(AUTONUM, str);
		}
		
		// Read out samples from memory using driver
		bool complex = false;
		//dighsb->WriteRegister(slot,DIGHSB_DCM_CLKENA  ,0x3); //disable  DSP clock 
		if(chan == 2)
		{
			dighsb->ReadWaveform(slot, chan, "Wave", NULL, fArray); //,  N, StartAdr, SixteenBits);
		}
		else if (chan == 1)
		{
			dighsb->ReadWaveform(slot, chan, "Wave", fArray, NULL);//,  N, StartAdr, SixteenBits);
		}
		else
		{
			dighsb->ReadWaveform(slot, chan, "Wave", fArray, fArray2);//,  N, StartAdr, SixteenBits);
		}
		//dighsb->WriteRegister(slot,DIGHSB_DCM_CLKENA  ,0x7); //enable  DSP clock 
		// Compute Mag FFT of the data:
		float *MagTemp  = new float[(int)N/2];
		LogdBm(N,50, fArray ,MagTemp);
		double fundPower = MagTemp[M];

		//get freq array base on fouries freq
		float *freqArray = new float[(int)N/2];
		int k = 0;
		for(k = 0 ; k<((int)N/2); k++)
		{
			freqArray[k] = k*binResolution;
		}

		//compare phase of channel1 and channel2
		float *phaseArray1 = new float[N/2];
		float *phaseArray2 = new float[N/2];
		bool unwrap = false;
		PhaseResponse(N, fArray ,phaseArray1, unwrap);
		PhaseResponse(N, fArray2 ,phaseArray2, unwrap);
		
		//calculate phase
        float c1Phase = phaseArray1[M];
		float c2Phase = phaseArray2[M];
		if(dualChan)
		{
			float compPhase = abs(c1Phase - c2Phase);
			float phaseOffsetLoLimit = -0.01;
			float phaseOffsetHiLimit =  0.01;
			str.Format("%s%15.7f%s", "ch1 to ch2 phase offset at samplingFreq ", (sampleFreq/1e6), " MHz");
			tester->DLog(AUTONUM, str, compPhase, phaseOffsetLoLimit, phaseOffsetHiLimit, U_rad);
		}
				
		float upLimit = 80;			float loLimit = 40;
		float amplLoLimit = -5.0;	float amplHiLimit = +4.0;
		float thdLoLimit  = -160.0;	float thdUpLimit  = -30.0;
        float sfdrUpLimit = 120;	float sfdrLoLimit = 70;   

		//get sfdr and snhr result
		//inputFreq = 7.0e3;
		bool rmsBool = false;
		float *MagSpec  = new float[N/2];
		Magfft (N, rmsBool, fArray ,MagSpec); //get Magfft array     
		float outSNHR_dB     = SNHR (N, M, MagSpec, 1); 
		float outSFDR_dB     = SFDR (N, M, 10.0,MagSpec);

		if(dualChan){chStr = "Ch.1 ";}
		str.Format("%s FundPow of tone %6.3fKHz at SampleFreq %4.1fMHz",chStr,(inputFreq/1e3),(sampleFreq/1e6));
		tester->DLog(AUTONUM, str, fundPower, amplLoLimit, amplHiLimit, U_dBm);
		str.Format("%s%s%10.7f%s", chStr, "SNHR at SampleFreq ",(sampleFreq/1e6),"MHz is "); //display to data log 
		tester->DLog(AUTONUM, str, outSNHR_dB, loLimit, upLimit,U_dB);
		str.Format("%s%s%10.7f%s", chStr, "SFDR at SampleFreq ",(sampleFreq/1e6),"MHz is "); //display to data log 
		tester->DLog(AUTONUM, str, outSFDR_dB, sfdrLoLimit, sfdrUpLimit,U_dB);

		if(dualChan)
		{
			chStr = "Ch.2 ";
			Magfft (N, rmsBool, fArray2 ,MagSpec); //get Magfft array     
			outSNHR_dB     = SNHR (N, M, MagSpec, 1); 
			outSFDR_dB     = SFDR (N, M, 10.0,MagSpec);
			str.Format("%s FundPow of tone %6.3fKHz at SampleFreq %4.1fMHz",chStr,(inputFreq/1e3),(sampleFreq/1e6));
			tester->DLog(AUTONUM, str, fundPower, amplLoLimit, amplHiLimit, U_dBm);
 			str.Format("%s%s%10.7f%s", chStr, "SNHR at SampleFreq ",(sampleFreq/1e6),"MHz is "); //display to data log 
			tester->DLog(AUTONUM, str, outSNHR_dB, loLimit, upLimit,U_dB);
			str.Format("%s%s%10.7f%s", chStr, "SFDR at SampleFreq ",(sampleFreq/1e6),"MHz is "); //display to data log 
			tester->DLog(AUTONUM, str, outSFDR_dB, sfdrLoLimit, sfdrUpLimit,U_dB);
		}

		//clean up memory
		delete [] MagSpec;
		delete [] phaseArray1;
		delete [] phaseArray2;
		

	/*	float *outArray1 = new float[N];
		float *outArray2 = new float[N];
		ArrayRemoveDc (N, fArray ,outArray1);
		ArrayRemoveDc (N, fArray2 ,outArray2);
		delete []outArray1;
		delete []outArray2;
	*/

		//float offset  = MeanSq(0, N, fArray);  
		//float offset2  = MeanSq(0, N, fArray2);  
   /*     amplitude  = sqr(2.) * rms(f_samples - offset)
        sine_value = ((f_samples[1] - offset) / amplitude)

        if (abs (sine_value) > 1.) then
            phase1 = 0 rad
        else
            phase1 = asn (sine_value)
        endif
        phase2 = PI - phase1*/

/*	
		double fundPower = MagTemp[M];
		bool rmsBool = false;
		float *MagSpec  = new float[N/2];
		Magfft (N, rmsBool, fArray ,MagSpec); //get Magfft array     
		offset = sqrt(MagSpec[0]);
		float outSNHR_dB = SNHR (N, M, MagSpec, 1000); //s12200);    

		str.Format("%s%s%4.1f%s", chStr, "fundamental Power at ", (sampleFreq/1e6), " MHz");
		tester->DLog(AUTONUM, str, fundPower, fundLoLimit, fundHiLimit, U_dBm);
 		str.Format("%s%s%10.5f%s", chStr, "SNHR at SampleFreq ",(sampleFreq/1e6),"MHz is "); //display to data log 
		tester->DLog(AUTONUM, str, outSNHR_dB, loLimit, upLimit,U_dB);
		if(outSNHR_dB <57.00) //this is use for trap on fail to debug will be remove
		{
			tester->WaitmSec(1);
			long long tw = DigHsbReadDDS(slot,DIGHSB_DIV_DDS);
			tw = DigHsbReadDDS(slot,DIGHSB_FREQ_DDS);
			tester->WaitmSec(1);
		}

		//------Channel 2 if Dual = True -------------------------------------------------
		if (dualChan)
		{
			int ch = 2;
			float *MagTemp2  = new float[N/2];
			LogdBm(N,50, fArray2 ,MagTemp2);
			fundPower = MagTemp2[M];
			Magfft (N, rmsBool, fArray2 ,MagSpec); //get Magfft array     
			outSNHR_dB = SNHR (N, M, MagSpec, 1000); //2200);    
		
			str.Format("%s%d%s%4.1f%s", "Channel_", ch, " fundamental Power at ", (sampleFreq/1e6), " MHz");
			tester->DLog(AUTONUM, str, fundPower, fundLoLimit, fundHiLimit, U_dBm);
 			str.Format("%s%d%s%10.5f%s", "Channel_", ch, " SNHR at SampleFreq ",(sampleFreq/1e6),"MHz is "); //display to data log 
			tester->DLog(AUTONUM, str, outSNHR_dB, loLimit, upLimit,U_dB);
			if(outSNHR_dB <57.00) //this is use for trap on fail to debug
			{
				tester->WaitmSec(1);
			}
			delete [] MagTemp2;
			dighsb->Stop(slot,2);
		}

	delete [] MagSpec;*/
	delete [] MagTemp;
	delete [] freqArray;
	dighsb->Stop(slot, chan);
	tester->WaitmSec(10);
	}
  
	tester->WaitmSec(1);
	fclose(fileHandle);
	dighsb->Disconnect(slot, chan);
 }
 else
 {
   sprintf (buff,"...Skip Test RuntPULSE %d", slot);
	 ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
 }
}


//--------------

