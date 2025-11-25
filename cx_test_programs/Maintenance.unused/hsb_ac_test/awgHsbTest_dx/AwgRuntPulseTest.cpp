// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "awgHsbTest.h"
#include "DspHsbCommon.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif




extern "C" TESTAPP_API void AwgRuntPulseTest() 
{
  double sampleArray[11] = {91.0e6, 90.5e6, 63.0e6, 75.0e6, 100.5e6, 56.0e6, 75.5e6, 105.0e6, 100e6, 81.92e6, 102.4e6};
  int freqArraySize = 11;
  //int SN = tester->GetModeVarInt("SERIAL_NUMBER");
  CString strNote = tester->GetModeVarString("NOTE");
	CString strName = tester->GetParmString("TESTNAME");

	 
  int awgSlot = GetSlotNumber(AWGHSB);
	int digSlot = GetSlotNumber(DIGHSB);//tester->GetModeVarInt("SLOT");//get digSlot from Mode Variable measure SLOT
	CString strType  = tester->GetModeVarString("SOURCE_TYPE");
	int   digChan  = tester->GetParmInt("CHANNEL");
  float clkWait  = tester->GetParmFloat("ClockWait");
  int   stopLoop = tester->GetParmInt("StopLoop");
  BOOL  dualChan = tester->GetParmBool("DUAL_CHAN");

  unsigned int N = (16 * 1024);
	
	float upLimit = 80;
	float loLimit = 57;

  STEPREG readData  = 0x0;
	STEPREG readData1 = 0x0;
	STEPREG readData2 = 0x0;

	CString chStr;
	CString str;
	CString dStr;
	chStr = "Channel 1 ";
  double sampleFreq = 0.0 ;
	unsigned int StartAdr = 0x0000; // Set capture memory start address
	bool  dataSave	  = true;
	char  fileSave[50];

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
		chStr = "Channel 1& 2 ";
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
	sampleFreq = 51e6; // AWG sample clock, use for dig sampling clock test
	awghsb->SetClock(awgSlot,AWGHSB_CLKSEL_DDS, sampleFreq);
	dighsb->SelectClock(digSlot,DIGHSB_CLKSEL_EXT_SYS);  // or DIGHSB_CLKSEL_EXT_DUT
    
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
    
	DIGHSB_RANGE	 range   = DIGHSB_RANGE_310MV;   //gain x4 DIGHSB_RANGE_310MV; //
	DIGHSB_CONN_TYPE connect = DIGHSB_CONN_DUT_SE_P_B;//DIGHSB_CONN_COAX_USER;//DIGHSB_CONN_COAX_SYS; //
	DIGHSB_FILTER    filter  = DIGHSB_FILTER_22MHZ;//DIGHSB_FILTER_BYPASS;//DIGHSB_FILTER_22MHZ;//DIGHSB_FILTER_BYPASS;  //DIGHSB_FILTER_40MHZ, DIGHSB_FILTER_28MHZ, DIGHSB_FILTER_22MHZ,
	dighsb->Connect(digSlot,1,connect,range,filter); // connect path to have 50ohm system terminate for signal
	dighsb->Connect(digSlot,2,connect,range,filter); // connect path to have 50ohm system terminate for signal
	dighsb->Connect(digSlot,digChan,connect,range,filter);
		
	tester->WaitmSec(5);
    int index = 0;
	int loop = 0;
    for (loop = 0; loop<stopLoop; loop++)
    { 
 	    fprintf(fileHandle,"---------Loop = %d----------------",loop);

	    for(index = 0; index < freqArraySize; index++) 
	    {	
		//for(sampleFreq = 51e6; sampleFreq<=105e6 ; sampleFreq = sampleFreq + 500e3) //(200 for 150MHz)
	    //{	
		    AwgHsbSetClkDividers(awgSlot, 6, 4); //div VCO by 6 first
			sampleFreq = sampleArray[index];
			N = (int) sampleFreq /1000; //to has bin of tone = inputFreq/1000
			//set AWG sampling clock, use awgsampling clock feed to dig ext sampling clock path
		    awghsb->SetClock(awgSlot,AWGHSB_CLKSEL_DDS, sampleFreq);
  	        tester->WaitmSec(clkWait);	
			//long long tw = AwgHsbReadDDS(awgSlot,AWGHSB_DIV_DDS);
			//			tw = AwgHsbReadDDS(8,DIGHSB_FREQ_DDS);
			//	dighsb->SetClock(8,DIGHSB_CLKSEL_DDS,113.0 MHz);
			//	tw = DigHsbReadDDS(8,DIGHSB_FREQ_DDS);
			//	dighsb->SetClock(8,DIGHSB_CLKSEL_DDS,181.0 MHz);
			//	tw = DigHsbReadDDS(8,DIGHSB_FREQ_DDS);
		    // Start collecting ADC samples (immediate PC trigger mode):
			dighsb->DefineWaveform(digSlot, digChan, "Wave",StartAdr, N, 1, 1);
			dighsb->Start(digSlot, digChan, "Wave", false);
			float tOut = 50.0e-3; //50ms
			tOut = ((float)N/sampleFreq) * 1.9;
			bool checkTimeout = dighsb->Wait(digSlot, digChan, tOut);
			if(checkTimeout == true)
			{
				str.Format("%s%", "digChan%d capture time out", digChan);
				tester->DLog(AUTONUM, str);
			}

			// Read out samples from memory using driver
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

		    bool rmsBool = false;
		    float *MagSpec  = new float[N/2];
		    Magfft (N, rmsBool, fArray ,MagSpec); //get Magfft array     
		    float outSNHR_dB     = SNHR (N, M, MagSpec, 1000);    
		    delete [] MagSpec;

		    fprintf(fileHandle,"%10.5f\t\t%10.5f\t%10.5f\t%10.5f\t%2.0f\t%2.0f\t%10.5f\n",(sampleFreq/1e6),(inputFreq/1e6),fundPower, outSNHR_dB,clkDIV, vcoDIV, (VCOFreq/1e6));
		    str.Format("%s%s%4.1f%s", chStr, "fundamental Power at ", (sampleFreq/1e6), " MHz");
		    tester->DLog(AUTONUM, str, fundPower, -3, +4, U_dBm);
 		    str.Format("%s%s%10.5f%s", chStr, "SNHR at SampleFreq ",(sampleFreq/1e6),"MHz is "); //display to data log 
		    tester->DLog(AUTONUM, str, outSNHR_dB, loLimit, upLimit,U_dB);
		    if(outSNHR_dB <loLimit+1) //this is use for trap on fail to debug
			  {
				  tester->WaitmSec(1);
			  }
        delete [] MagTemp;
	    }
    }
  }
	tester->WaitmSec(10);
	fclose(fileHandle);
	dighsb->Disconnect(digSlot,digChan);
}
