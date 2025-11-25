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




extern "C" TESTAPP_API void DigSamplingClockTest() 
{
 char  buff[128];
 char  promptBuff[128];
 unsigned int result = 0;
 sprintf(promptBuff, "Connect 10MHz to DIG DUT input to test Awg Sampling Clock");
 //result = tester->PromptBox(promptBuff, PB_YESNO);
 result = PBR_YES; //remove later
 if (result == PBR_YES)
 {	
	int SN = tester->GetModeVarInt("SERIAL_NUMBER");
	CString strNote = tester->GetModeVarString("NOTE");
	CString strName = tester->GetParmString("TESTNAME");

		
	int awgSlot = GetSlotNumber(AWGHSB);
	int digSlot = GetSlotNumber(DIGHSB);//tester->GetModeVarInt("SLOT");//get digSlot from Mode Variable measure SLOT
	CString strType  = tester->GetModeVarString("SOURCE_TYPE");
	int   digChan  = tester->GetParmInt("CHANNEL");
	float clkWait  = tester->GetParmFloat("ClockWait");
	int   stopLoop = tester->GetParmInt("StopLoop");
	BOOL    dualChan  = tester->GetParmBool("DUAL_CHAN");
	BOOL    useDigClk = tester->GetParmBool("DIG_CLK");
	BOOL    useExt10  = tester->GetParmBool("EXT_10");
	int binResolution = tester->GetParmInt("BIN_RES");
	unsigned int N = (16 * 1024);
	
	STEPREG readData  = 0x0;
	STEPREG readData1 = 0x0;
	STEPREG readData2 = 0x0;

	CString chStr;
	CString str;
	CString dStr;
	chStr = "Channel 1 ";
	if(digChan == 2) {chStr = "Channel 2 ";}
	unsigned int StartAdr = 0x0000; // Set capture memory start address
	bool  dataSave	  = true;
	char  fileSave[50];
	double sampleFreq = 0.0 ;
	double startFreq = 50e6;
	double stopFreq  = 105e6;
	double stepFreq  = 500e3;
		
//==get board infor then save to file
	StiFlashHeader  dighsbHeader;
	char  serBuff[10];
	char  *pathBuff = new char[256];
	if (dighsb->ReadEEPromHeader(digSlot, dighsbHeader) != STISTATUS_ERROR)
	{
		sprintf(serBuff,"%9s", dighsbHeader.GetSerialNumber());
		sprintf(pathBuff,"%s","c:\\CXTester\\Dlog\\AWGHSB\\");
		folderGenerate(pathBuff, serBuff, AWGHSB); 
	}
	else
	{ 
		char *buffer = new char [128];
		sprintf(buffer,"Board Infor in SLOT %d Can Not Be Read", digSlot);
		ShowTraceMessage (buffer, MESSAGE_TYPE_ERROR);
		delete [] buffer;
	}
 	
	sprintf(fileSave,"%s%s%s%s%d",strNote,serBuff,strName,"_ch",digChan);
	if(dualChan)
	{
		sprintf(fileSave,"%s%s%s%s",strNote,serBuff,strName,"dualChan");
		//chStr = "Channel 1& 2 ";
	}	
	FILE *fileHandle = openSaveFile(fileSave,pathBuff);
	delete [] pathBuff;	
	printBoardInforToFile(awgSlot, fileHandle, AWGHSB);
	printBoardInforToFile(digSlot, fileHandle, DIGHSB);

	fprintf(fileHandle,"\nSampleFreq(MHz)\t\tToneFreq2(MHz)\tFundMag(dBm)\tSNHR(dB)\tClkDIV\tVcoDIV\tVCOFreq(MHz)\n");

	if (N > ARRAY_SIZE)
	{
		// Number of samples too large!!!
		return;
	}

    // Select awg sampling clock to use for DIG at ext sampling coax
	//AwgHsbSet10MHzClock(awgSlot,AWGHSB_INT_10MHZ);
	AWGHSB_10MHZ_CLK slect_10MHz = AWGHSB_EXT_10MHZ;
	sampleFreq = 75e6; // AWG sample clock, use for dig sampling clock test
	awghsb->SetClock(awgSlot,AWGHSB_CLKSEL_DDS, sampleFreq);
	if (useExt10 && ( !useDigClk ))
	{
		AwgHsbSet10MHzClock(awgSlot,slect_10MHz);  //setup AWG to ext 10MHz Ref to test J2
	}
	
	dighsb->SetClock(digSlot,DIGHSB_CLKSEL_DDS, sampleFreq);
    dighsb->SelectClock(digSlot,DIGHSB_CLKSEL_EXT_SYS);  // or DIGHSB_CLKSEL_EXT_DUT
	if (useExt10 && useDigClk)
	{
		DigHsbSet10MHzClock(digSlot,DIGHSB_EXT_10MHZ);
	}
	//DigHsbSet10MHzClock(digSlot,DIGHSB_INT_10MHZ); // new ssba
  
	double inputFreq   = 10e6;  //use 10MHz tone from system to connect to input of DIG
 
	int dualVar = 1;
	int dual    = 1;
	if (dualChan) {	dualVar = 2;}  
	
	for(dual = 1; dual<= dualVar; dual++)
	{
		if(dual == 2)
		{
			digChan = 2; chStr = "Channel 2 ";
   			fprintf(fileHandle,"Run and Save Channel2 in same file with Channel1\n");
		}
    
		dighsb->SetOffsetReference(digSlot, digChan,DIGHSB_OFFSET_GND,0.0);
	    
		DIGHSB_RANGE	 range   = DIGHSB_RANGE_200MV;//DIGHSB_RANGE_150MV;////DIGHSB_RANGE_400MV;//DIGHSB_RANGE_875MV;//DIGHSB_RANGE_1_25V;   //gain x1
		DIGHSB_CONN_TYPE connect = DIGHSB_CONN_DUT_SE_P_B ;//DIGHSB_CONN_COAX_USER;
		DIGHSB_FILTER    filter  = DIGHSB_FILTER_22MHZ;//DIGHSB_FILTER_BYPASS;//DIGHSB_FILTER_BYPASS;  //DIGHSB_FILTER_40MHZ, DIGHSB_FILTER_28MHZ, DIGHSB_FILTER_22MHZ,

		dighsb->Connect(digSlot,1,connect,range,filter);
		dighsb->Connect(digSlot,2,connect,range,filter);

		tester->WaitmSec(5);
		
		int loop = 0;
		for (loop = 0; loop<stopLoop; loop++)
		{ 
 			fprintf(fileHandle,"---------Loop = %d----------------",loop);

			for(sampleFreq = startFreq; sampleFreq<=stopFreq ; sampleFreq = sampleFreq + stepFreq) 
			{	
				
				N = (int) sampleFreq /binResolution; //to has bin of tone = inputFreq/1000
				
				if(useDigClk) //select external clk from AWG
				{
					//set AWG sampling clock, use awgsampling clock feed to dig ext sampling clock path
					//AWGHSB_10MHZ_CLK slect_10MHz = AWGHSB_EXT_10MHZ;
					//AwgHsbSet10MHzClock(awgSlot,slect_10MHz);  //setup AWG to ext 10MHz Ref to test J2
					DigHsbSetClkDividers(digSlot, 6, 4); 
					dighsb->SetClock(digSlot,DIGHSB_CLKSEL_DDS, sampleFreq);
					//DigHsbSet10MHzClock(digSlot,DIGHSB_EXT_10MHZ);
					tester->WaitmSec(clkWait);	
				}
				else
				{
					//set AWG sampling clock, use awgsampling clock feed to dig ext sampling clock path
					AwgHsbSetClkDividers(awgSlot, 6, 4); //div by 6 first
					awghsb->SetClock(awgSlot,AWGHSB_CLKSEL_DDS, sampleFreq);
					tester->WaitmSec(clkWait);	
				}
				// Start collecting ADC samples (immediate PC trigger mode):
				dighsb->DefineWaveform(digSlot, digChan, "Wave",StartAdr, N, 1);
				dighsb->Start(digSlot, digChan, "Wave", false);
				float tOut = 50.0e-3; //50ms
				tOut = ((float)N/sampleFreq) * 1.9;
				bool checkTimeout = (dighsb->Wait(digSlot, digChan, tOut) != STISTATUS_OK);
				if(checkTimeout == true)
				{
					str.Format("%s%", "chan%d capture time out", digChan);
					tester->DLog(AUTONUM, str);
				}

				// Read out samples from memory using driver
				//dighsb->ReadWaveform(slot, chan, StartAdr, N, fArray); //OLD DRIVER
				if(digChan == 2)
				{
					dighsb->ReadWaveform(digSlot, digChan, "Wave", NULL, fArray,  N, StartAdr);
				}
				else
					dighsb->ReadWaveform(digSlot, digChan, "Wave", fArray, NULL,  N, StartAdr);
	
				dighsb->Stop(digSlot, digChan);
				//read back DIV data reg to get VCO & DIV infor
				awghsb->ReadRegister(awgSlot,AWGHSB_CLK_DIV, &readData);  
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

				//double inputFreq   = (sampleFreq *clkDIV / 16.0);
				int M  = CalculateBin(N, sampleFreq, &inputFreq);
				double fundPower = MagTemp[M];

				//cal SNHR
				bool rmsBool = false;
				float *MagSpec  = new float[N/2];
				Magfft (N, rmsBool, fArray ,MagSpec); //get Magfft array     
				float outSNHR_dB     = SNHR (N, M, MagSpec, 1000); 
				float outSFDR_dB     = SFDR (N, M, 10.0,MagSpec);
				delete [] MagSpec;
	
				//cal THD
				int index = 7;
				int *binArray    = new int [index];
				float *harmArray = new float[index];
				bool avgPwr  = false;
				float *pwrSpec  = new float[N/2];
				Pwrfft (N, avgPwr, fArray ,pwrSpec); //get powerspectrum    
				float outTHD_dB      = THD  (N, M, index,pwrSpec, binArray, harmArray);  
				// clean up
				delete [] binArray;
				delete [] harmArray;
				delete [] pwrSpec;

				float upLimit = 80;			float loLimit = 56;
				float amplLoLimit = -5.0;	float amplHiLimit = +3.0;
				float thdLoLimit  = -160.0;	float thdUpLimit  = -50.0;
                
				fprintf(fileHandle,"%10.5f\t\t%10.5f\t%10.5f\t%10.5f\t%2.0f\t%2.0f\t%10.5f\n",(sampleFreq/1e6),(inputFreq/1e6),fundPower, outSNHR_dB,clkDIV, vcoDIV, (VCOFreq/1e6));
				str.Format("%s%s%4.1f%s", chStr, "fundamental Power at ", (sampleFreq/1e6), " MHz");
				tester->DLog(AUTONUM, str, fundPower, amplLoLimit, amplHiLimit, U_dBm);
 				str.Format("%s%s%10.5f%s", chStr, "SNHR at SampleFreq ",(sampleFreq/1e6),"MHz is "); //display to data log 
				tester->DLog(AUTONUM, str, outSNHR_dB, loLimit, upLimit,U_dB);
				str.Format("%s%s%10.5f%s", chStr, "THD at SampleFreq ",(sampleFreq/1e6),"MHz is "); //display to data log 
				tester->DLog(AUTONUM, str, outTHD_dB, thdLoLimit, thdUpLimit,U_dBc);

				//add to debug Dig timming
				float sfdrUpLimit = 120;	float sfdrLoLimit = 75;
				str.Format("%s%s%10.5f%s", chStr, "SFDR at SampleFreq ",(sampleFreq/1e6),"MHz is "); //display to data log 
				tester->DLog(AUTONUM, str, outSFDR_dB, sfdrLoLimit, sfdrUpLimit,U_dB);

				if((outSNHR_dB <loLimit) || (outTHD_dB > thdUpLimit) || (outSFDR_dB < sfdrLoLimit)) //this is use for trap on fail to debug
				{
					tester->WaitmSec(1);
				}
			delete [] MagTemp;
			}
		}
  }
 	tester->WaitmSec(10);
	fclose(fileHandle);
	//dighsb->Disconnect(digSlot, digChan);
	//awghsb->Disconnect(awgSlot, awgChan);
	dighsb->BoardInit(digSlot,false);
    awghsb->BoardInit(awgSlot,true, false);  
 }
 else
 {
	sprintf (buff,"...Skip AWG Sampling Clock Test ");
	ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
 }
}
