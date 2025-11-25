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

void saveData(FILE *fileSave,float *firstColum,unsigned short **twoDArray, int columSize, int rowSize);

extern "C" TESTAPP_API void UTPTest() 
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
	int sbaSlot = 1;

	CString strType = tester->GetModeVarString("SOURCE_TYPE");
	int   digChan   = tester->GetParmInt("CHANNEL");
	float clkWait   = tester->GetParmFloat("ClockWait");
	int   stopLoop  = tester->GetParmInt("StopLoop");
	bool  dualChan  = tester->GetParmBool("DUALCHAN");
	bool  useDigClk = tester->GetParmBool("DIG_CLK");
	bool  useExt10  = tester->GetParmBool("EXT_10");
	bool  sixteenBits  = tester->GetParmBool("Sixteen_Bits");
	bool  trigger   = tester->GetParmBool("TRIGGER");
	int   awgChan   = digChan;
	double inputFreq   = (double)(tester->GetParmFloat("INPUT_FREQ"));
    double startFreq = (double)(tester->GetParmFloat("START_FREQ"));//50e6;
	double stopFreq  = (double)(tester->GetParmFloat("STOP_FREQ"));//105e6;
	double stepFreq  = (double)(tester->GetParmFloat("STEP_FREQ"));//501e3;

	int rowSize = (int)((startFreq - stopFreq)/abs(stepFreq));
	int columSize = 64;
	int k = 0;
	int temp =0;
/*	unsigned short** saveResult= new unsigned short*[columSize];
	for (int m=0; m<=(rowSize-1);m++ ) 
	{
		saveResult[m] = new unsigned short[columSize];
		memset(saveResult[m], 0, sizeof(unsigned short)*columSize); //fill array with 0
	}
	*/	dighsb->BoardInit(digSlot);
	unsigned int N = (16 * 1024);
	int utpCount   = 512;
	STEPREG readData  = 0x0;
	STEPREG readData1 = 0x0;
	STEPREG readData2 = 0x0;
	
	CString chStr;
	CString str;
	CString dStr;
	chStr = "Channel 1 ";
	if(digChan == 2) {chStr = "Channel 2 ";}
	unsigned int StartAdr = 0x0000; // Set capture memory start address
	double sampleFreq = 75.0e6 ;

	int firmOffset = 0x0;
	//if(dighsb->ReadInterfaceFpgaRev(digSlot) >=40)
	//{
	//	firmOffset = 0x40;
	//}
//==get board infor then save to file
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
	if(dualChan)
	{
		sprintf(fileSave,"%s%s%s%s",strNote,serBuff,strName,"dualChan");
	}	
	FILE *fileHandle = openSaveFile(fileSave,pathBuff);
	delete [] pathBuff;	
	//---print header 
	fprintf(fileHandle,"\nSampFreq(MHz)");
	fprintf(fileHandle,"\tLoop ");
	fprintf(fileHandle,"\n");
//-----------------------------------------------------------------
	if (N > ARRAY_SIZE)
	{
		// Number of samples too large!!!
		return;
	}
	if (useExt10)
	{
		DigHsbSet10MHzClock(digSlot,DIGHSB_EXT_10MHZ);
	}

	dighsb->SetClock(digSlot,DIGHSB_CLKSEL_DDS, sampleFreq);
	int dualVar = 1;
	int dual    = 1;
	if (dualChan) {	dualVar = 1; digChan = 3;}  
	int binResolution = tester->GetParmInt("BIN_RESOLUTION");//1000;
	N = (int) startFreq /binResolution;
	float *MagTemp  = new float[N+1];
	for(dual = 1; dual<= dualVar; dual++)
	{
		if(dualVar == 2)
		{
			digChan = 2; chStr = "Channel 2 ";
   			fprintf(fileHandle,"Run and Save Channel2 in same file with Channel1\n");
		}
    
		dighsb->SetOffsetReference(digSlot, digChan,DIGHSB_OFFSET_GND,0.0); 
		DIGHSB_RANGE	 range   = DIGHSB_RANGE_1_25V;//DIGHSB_RANGE_400MV;//DIGHSB_RANGE_150MV;////DIGHSB_RANGE_400MV;//DIGHSB_RANGE_875MV;//   //gain x1
		DIGHSB_CONN_TYPE connect = DIGHSB_CONN_DUT_SE_P_A;//DIGHSB_CONN_COAX_USER;// ;//
		DIGHSB_FILTER    filter  = DIGHSB_FILTER_22MHZ;//DIGHSB_FILTER_BYPASS;//DIGHSB_FILTER_BYPASS;  //DIGHSB_FILTER_40MHZ, DIGHSB_FILTER_28MHZ, DIGHSB_FILTER_22MHZ,
		dighsb->Connect(digSlot,digChan,connect,range,filter);

		double inputFreq  = 101.0e3; //300e3; //10e6;
		//int gpibGen1 = 1; //gpibAddr = 15
		//float level1 = 8.50 dBm;
		//RfGenerators.SetOutput( inputFreq, level1, CRfGenAssgn(FuncLO, SideUnkn) );
		//--------SETUP AWG instead of RF generator---------
		awgChan = digChan;
		unsigned int awgN = 100*1024;//(240 * 1024);
		double awgFs      = 102.4e6; //245.76e6;
		AWGHSB_CONN_TYPE awgConnect = AWGHSB_CONN_DUT_SE_P_A; //AWGHSB_CONN_COAX_USER;
		AWGHSB_FILTER    awgFilter  = AWGHSB_FILTER_70MHZ;
		double awgRange             = 1.10; ////Changed to 0.75 from 0.5 to account for no calfactor in R14.4.3 //0.5;//1.00;	
		awghsb->SetClock(awgSlot,AWGHSB_CLKSEL_DDS, awgFs);
		tester->WaitmSec(30);
		float  *waveform  = new float[awgN];
		int awgM = 101;
		CosineGenLocal (awgN, awgM, 0.99, -90.0, waveform);
		double Ftone = CalculateFtone(awgN, awgM, awgFs);

		awghsb->SetOffsetReference(awgSlot, awgChan,AWGHSB_OFFSET_GND,0.0);
		awghsb->Connect(awgSlot,awgChan,awgConnect,awgRange,awgFilter); //AWGHSB_FILTER_50MHZ //AWGHSB_CONN_DUT_DIFF_A
		tester->WaitmSec(10);
		awghsb->LoadWaveform(awgSlot, awgChan, StartAdr, awgN , 0, waveform, waveform);//overide function will load 
		double awgTOut = 50.0e-3; //50ms
		awgTOut = ((double)N/awgFs) * 5.0;
		bool awgcheckTimeout = false;
		awgcheckTimeout = (awghsb->Wait(awgSlot,awgChan, awgTOut) != STISTATUS_OK);
		if(awgcheckTimeout)
		{
			str.Format("%s%d%s", "awgChan", awgChan, "capture time out");
			tester->DLog(AUTONUM, str);
		}

		awghsb->Start(awgSlot, awgChan, StartAdr, awgN, 0, false); //start wag on syn trigger
		//---End AWG setup-------------------------------------

		tester->WaitmSec(5);
		//float *avgArray;
		//dighsb->EnablePointClockDivider(digSlot, digChan);	
		int utp = 1;
		int loop = 0;
		//stopLoop = columSize; 
		for (loop = 0; loop<stopLoop; loop++)
		{ 
			str.Format("Loop%d%s",loop,"---------------------------------------------------------");
			tester->DLog(AUTONUM,str);
			fprintf(fileHandle,"\nLoop%d---\n",loop);
			stepFreq = (double)(tester->GetParmFloat("STEP_FREQ"));//restore;
			//dighsb->WriteRegister(digSlot,0x25, loop); //program Idelay to do bathtub curve
			for(sampleFreq = startFreq; sampleFreq>stopFreq ; sampleFreq = sampleFreq + stepFreq) 
			{			
				fprintf(fileHandle,"\n%9.5f\t", sampleFreq/1e6);
				//switch Idelay
				if(sampleFreq <= 1e6){stepFreq = -200.00e3;}
				//int temp = log((float)((int)(100e6/sampleFreq)))/log(2.0);
				//if((sampleFreq * pow(2.0, temp)) <= 65e6)
				//{dighsb->WriteRegister(digSlot,0x25, 0x20);}
				//else
				//{dighsb->WriteRegister(digSlot,0x25, 0x0);}
				
				N = (int) sampleFreq /binResolution; //to has bin of tone = inputFreq/1000
				//avgArray = new float[N];
				dighsb->SetSampleRate(digSlot,DIGHSB_CLKSEL_DDS, sampleFreq);
				//dighsb->SetClock(digSlot,DIGHSB_CLKSEL_DDS, sampleFreq); //use for bathtub curve only
				tester->WaitmSec(clkWait+10);
				// Start collecting ADC samples (immediate PC trigger mode):
				dighsb->DefineWaveform(digSlot, digChan, "Wave",StartAdr, N*utp, 1, sixteenBits);
				tester->WaitmSec(1.0);
				
				dighsb->Start(digSlot, digChan, "Wave", trigger, false, utpCount);
				//if use syn trigger 
				if(trigger == true)
				{
					sbaSlot = SbaSlotForCageSlot(digSlot);
					int synLine = 1;
					// setup sba
					sba->SyncBusMasterEnable(sbaSlot, (SYNCBUS_LINE)(SYNCBUS_LINE_1+ synLine));
					sba->WaitmSec(10);    		
					dighsb->ConnectSyncTrigger(digSlot, digChan,DIGHSB_SYNC_TRIGGER, (SYNCBUS_LINE)(SYNCBUS_LINE_1+synLine)); 
					//generate SSBA trigger
					sba->SyncBusCPUTrigger(sbaSlot, (SYNCBUS_LINE)(SYNCBUS_LINE_1+ synLine));
					tester->WaitmSec(500);
				}
				
				float tOut = 50.0e-3; //50ms
				tOut = ((float)N/sampleFreq) * 50.0 *utpCount;
				bool checkTimeout = (dighsb->Wait(digSlot, digChan, tOut) != STISTATUS_OK);
				if(checkTimeout)
				{
					str.Format("Chan%d capture time out", digChan);
					tester->DLog(AUTONUM, str);
				}
				bool DigOverange = dighsb->GetOverRangeFlag(digSlot, digChan);
				if(DigOverange )
				{
					str.Format("Channel%d OVER RANGE", digChan);
					tester->DLog(AUTONUM, str);
				}

				// Read out samples from memory using driver
				tester->WaitmSec(2);
				if(dualChan) //if dual chan enable
				{
					dighsb->ReadWaveform(digSlot, digChan, "Wave", fArray, fArray2);//,  N, StartAdr, sixteenBits);
				}
				else
				{
					if(digChan == 2)
					{
						dighsb->ReadWaveform(digSlot, digChan, "Wave", NULL, fArray);//,  N, StartAdr, sixteenBits);
					}
					else
					{
						dighsb->ReadWaveform(digSlot, digChan, "Wave", fArray, NULL);//,  N, StartAdr, sixteenBits);
					}
					tester->WaituSec(100);
				}
				tester->WaitmSec(1);
				
				//UTPAverage(utp, (N*utp), fArray, avgArray); 
				// Compute Mag FFT of the data:
				
				//LogdBm(N,50, avgArray ,MagTemp);
				LogdBm(N,50, fArray ,MagTemp);
				double tempSampleFreq = sampleFreq;	
				int M  = CalculateBin(N, tempSampleFreq, &inputFreq);
				double fundPower = MagTemp[M];
					
				//cal SNHR
				bool rmsBool = false;
				float *MagSpec  = new float[N/2];
				Magfft (N, rmsBool, fArray ,MagSpec); //get Magfft array     
				float outSNHR_dB     = SNHR (N, M, MagSpec, 50); 
				float outSFDR_dB     = SFDR (N, M, 10.0,MagSpec);
				
				//cal THD
				int index = 2;
				int *binArray    = new int [index];
				float *harmArray = new float[index];
				bool avgPwr  = false;
				float *pwrSpec  = new float[N/2];
				Pwrfft (N, avgPwr, fArray ,pwrSpec); //get powerspectrum    
				float outTHD_dB      = THD(N, M, index,pwrSpec, binArray, harmArray);  
			
				float upLimit = 160;	    float loLimit = 70;
				float amplLoLimit = 7;	    float amplHiLimit = 14;
				float thdLoLimit  = -160.0;	float thdUpLimit  = -65.0;
				float sfdrUpLimit = 160;	float sfdrLoLimit = 95;
				if(utpCount <8){loLimit = 55; sfdrLoLimit = 70;}
				if(sampleFreq< 12.5e6) {sfdrLoLimit = 75;}

				str.Format("%s%s%4.1f%s", chStr, "fundamental Power at ", (sampleFreq/1e6), " MHz");
				tester->DLog(AUTONUM, str, fundPower, amplLoLimit, amplHiLimit, U_dBm);
 				str.Format("%s%s%10.5f%s", chStr, "SNHR at SampleFreq ",(sampleFreq/1e6),"MHz is "); //display to data log 
				tester->DLog(AUTONUM, str, outSNHR_dB, loLimit, upLimit,U_dB);
				str.Format("%s%s%10.5f%s", chStr, "THD at SampleFreq ",(sampleFreq/1e6),"MHz is "); //display to data log 
				tester->DLog(AUTONUM, str, outTHD_dB, thdLoLimit, thdUpLimit,U_dBc);

				//add to debug Dig timming
				str.Format("%s%s%10.5f%s", chStr, "SFDR at SampleFreq ",(sampleFreq/1e6),"MHz is "); //display to data log 
				tester->DLog(AUTONUM, str, outSFDR_dB, sfdrLoLimit, sfdrUpLimit,U_dB);
				
				if(dual)
				{
					LogdBm(N,50, fArray2 ,MagTemp);
					Magfft (N, rmsBool, fArray2 ,MagSpec); //get Magfft array     
					outSNHR_dB     = SNHR (N, M, MagSpec, 50); 
					outSFDR_dB     = SFDR (N, M, 10.0,MagSpec);
					Pwrfft (N, avgPwr, fArray2 ,pwrSpec); //get powerspectrum    
				    outTHD_dB      = THD(N, M, index,pwrSpec, binArray, harmArray); 
					
					str.Format("Channel 2 %s%4.1f%s", "fundamental Power at ", (sampleFreq/1e6), " MHz");
					tester->DLog(AUTONUM, str, fundPower, amplLoLimit, amplHiLimit, U_dBm);
 					str.Format("Channel 2 %s%10.5f%s", "SNHR at SampleFreq ",(sampleFreq/1e6),"MHz is "); //display to data log 
					tester->DLog(AUTONUM, str, outSNHR_dB, loLimit, upLimit,U_dB);
					str.Format("Channel 2 %s%10.5f%s","THD at SampleFreq ",(sampleFreq/1e6),"MHz is "); //display to data log 
					tester->DLog(AUTONUM, str, outTHD_dB, thdLoLimit, thdUpLimit,U_dBc);
					str.Format("Channel 2 %s%10.5f%s", "SFDR at SampleFreq ",(sampleFreq/1e6),"MHz is "); //display to data log 
					tester->DLog(AUTONUM, str, outSFDR_dB, sfdrLoLimit, sfdrUpLimit,U_dB);

				}
				//free memory
				delete [] MagSpec;
				delete [] binArray;
				delete [] harmArray;
				delete [] pwrSpec;
				temp = 0;
				if((outSNHR_dB <loLimit) || (outTHD_dB > thdUpLimit) || (outSFDR_dB < sfdrLoLimit)) //this is use for trap on fail to debug
				{
					tester->WaitmSec(1);
					temp = 1; //fail
					//dighsb->BoardInit(digSlot);
				}
   				fprintf(fileHandle,"%d\t",temp);	
			}//end for sample loop
			fprintf(fileHandle,"\n");
		}//end for loop
	}//end dual
 	tester->WaitmSec(10);
	fclose(fileHandle);
	awghsb->Disconnect(awgSlot, awgChan);
	dighsb->Disconnect(digSlot, digChan);
	sba->BoardInit(sbaSlot);
	dighsb->BoardInit(digSlot);
	//dighsb->Disconnect(digSlot, digChan);
	//dighsb->DisableDDC(digSlot, digChan);
	//dighsb->DisablePointClockDivider(digSlot, digChan);
	//dighsb->DisconnectOffsetDacABus(digSlot, digChan);

    //awghsb->BoardInit(awgSlot,true, false);  
	delete [] MagTemp; 
/*	for (k = 0;k<(rowSize-1);k++ ) 
	{
		delete[]saveResult[k];
	}
	delete []saveResult;*/
 }
 else
 {
	sprintf (buff,"...Skip AWG Sampling Clock Test ");
	ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
 }
 
}

//--------------------------------------

void saveData(FILE *fileSave,float *firstColum,unsigned short **twoDArray, int columSize, int rowSize)
{
	
	int i = 0; 
	int j = 0;
	//---print header 
	fprintf(fileSave,"\nSampFreq(MHz)");
	for(i = 0; i<columSize; i++)
	{
		fprintf(fileSave,"\tLoop%d ",i);
	}
	fprintf(fileSave,"\n");

	//---print data to file
	for(i = 0; i<=(rowSize-1); i++)
	{
		fprintf(fileSave,"\n%9.5f\t", firstColum[i]);
		for(j = 0; j<columSize; j++)
		{
   		    fprintf(fileSave,"%d\t",twoDArray[i][j]);
		}
	}
}

