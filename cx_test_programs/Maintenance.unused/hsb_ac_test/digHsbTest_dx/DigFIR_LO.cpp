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
extern "C" TESTAPP_API void DigFIR_LO() 
{
//float toneArray[22] = {1.1e6, 2.1e6, 3.1e6,  5.1e6, 10.1e6, 15.1e6, 20.1e6, 22.1e6, 23.1e6, 24.1e6, 24.47e6, 25.1e6,
//					  26.1e6, 27.1e6,28.1e6, 29.1e6, 30.1e6, 31.1e6, 32.1e6, 33.1e6, 34.1e6,  35.1e6};
//float toneArray[22] = {1.1e6, 2.1e6, 3.1e6,  5.1e6, 11.1e6, 12.1e6, 13.1e6, 22.1e6, 23.1e6, 24.1e6, 25.1e6, 
//					   26.1e6, 27.7e6, 28.7e6, 29.7e6, 30.7e6, 31.7e6, 32.7e6, 33.7e6, 34.7e6, 35.7e6, 36.7e6};
float toneArray[22] = {12.0e6, 15.0e6, 20.0e6} ;//,  5.1e6, 11.1e6, 12.1e6, 13.1e6, 22.1e6, 23.1e6, 24.1e6, 25.1e6, 
					   //26.1e6, 27.7e6, 28.7e6, 29.7e6, 30.7e6, 31.7e6, 32.7e6, 33.7e6, 34.7e6, 35.7e6, 36.7e6};

float fundLoLimit[4][22] ={ {-5.0, -5.0, -5.0, -5.0, -5.0, -5.0, -5.0, -5.0, -5.0, -5.0, -10.0,
						     -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0},
							{-5.0, -5.0, -5.0, -5.0, -5.0, -5.0, -150.0, -150.0, -150.0, -150.0, -150.0,
						     -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0},
							{-5.0, -5.0, -5.0,  -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0,
						     -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0},
 							{-5.0, -5.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0,
							 -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0, -150.0}};

float fundHiLimit[22] ={11.0, 11.0, 11.0, 11.0, 11.0, 11.0, 11.0, 11.0, 11.0, 11.0, 
						11.0, 11.0, 11.0, 11.0, 11.0, 11.0, 11.0, 11.0, 11.0, 11.0, 11.0, 11.0};
float snhrLoLimit = 50;
float snhrHiLimit = 120;
int freqArraySize = 3; //22;


    CString strNote      = tester->GetModeVarString("NOTE");
	CString strName      = tester->GetParmString("TESTNAME");
	BOOL    dualChan     = tester->GetParmBool("DUALCHAN");
	BOOL    extClk       = tester->GetParmBool("EXT_CLK");

	float clockWait   = tester->GetParmFloat("ClockWait");
	float startWait   = tester->GetParmFloat("StartWait");
	float connectWait = tester->GetParmFloat("ConnectWait");
	bool sixteenBits  = (tester->GetParmBool("Sixteen_Bits") != FALSE);
	int slot = 8;  slot	= GetSlotNumber(DIGHSB);
	int chan = 1;  chan = tester->GetParmInt("CHANNEL");
	float binResolution = tester->GetParmFloat("BIN_RESOLUTION");
	
	int awgSlot = GetSlotNumber(AWGHSB);
    int awgChan = tester->GetParmInt("CHANNEL");

	float upLimit = 80;
	float loLimit = 57;
	float LoLowLimit   = -100;
	float LoHiLimit	   = -20;
	double tempInputFreq = 0.0;


	//chan = 1;
    int N = 131072; //(64 * 1024);
	int M = 1;
	float *MagTemp;
	//float *MagSpec;
	bool  rmsBool = false;
	float outSNHR_dB;
	
	CString chStr;
	CString str;
	CString dStr;
	chStr = "Channel_1 ";
    if (chan == 2) {chStr = "Channel_2 ";}

	double inputFreq = 0.0 ;
	double sampleFreq = 0.0 ;
	unsigned int StartAdr = 0x0000; // Set capture memory start address
	bool  dataSave	  = true;
	char  fileSave[50];

	StiFlashHeader  dighsbHeader;
	char  serBuff[10];
	char  pathBuff[512];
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
	//delete [] pathBuff;	
	printBoardInforToFile(slot, fileHandle, DIGHSB);

	str.Format("%s", chStr); //display to data log 
	tester->DLog(AUTONUM, str);	
//===Setup Awg to source out DC===================================
/*	unsigned int awgN = (240 * 1024);
	double awgFs      = 245.76e6;
	AWGHSB_CONN_TYPE awgConnect = AWGHSB_CONN_COAX_CAL;//AWGHSB_CONN_COAX_USER;//AWGHSB_CONN_DUT_DIFF_A;
	AWGHSB_FILTER    awgFilter  = AWGHSB_FILTER_50MHZ;
	double awgRange             = 1.0;	//user for coax path
	float  awgVolts				= 0.7;
	//awghsb->SetClock(awgSlot,AWGHSB_CLKSEL_DDS, awgFs);
	//awghsb->SetOffsetReference(awgSlot, awgChan,AWGHSB_OFFSET_GND,0.0);
	//awghsb->Connect(awgSlot,awgChan,awgConnect,awgRange,awgFilter); //AWGHSB_FILTER_50MHZ //AWGHSB_CONN_DUT_DIFF_A
*/	

//===Setup connection==============================================
	/*int oviSlot = 2;
	ovi->BoardInit(oviSlot);
	unsigned int	oviScrChan  = OVI_CHAN1; //chan dig
	if (chan == 2)
	{
		oviScrChan  = OVI_CHAN1;//chan dig
	}
	ovi->ConnectAnalog(oviSlot,oviScrChan,VI_LOCAL);  //connect Analog1 to ovi chan1(if AwgChan==1)
	ovi->ConnectLocalGroundSense(oviSlot,VI_RELAY_CLOSE);
	tester->WaitmSec(10); //wait 
	    
	//Awg and Dig-----------------------------------------------
	//Source OVI chan1 to Analog1,
	// Setup OVI to Force Voltage on CH 1  
	float oviSet = 1.0;
	ovi->SetVoltage(oviSlot, oviScrChan, oviSet,0.025,-0.025,OVI_RANGE_50MA); //set ovi to zero avoid hot switch
*/

//setup dig connect-----------------------------------------
	if (N > ARRAY_SIZE)
	{
		// Number of samples too large!!!
		return;
	}

	dighsb->SetOffsetReference(slot, chan,DIGHSB_OFFSET_GND,0.0);	
	DIGHSB_RANGE	 range   = DIGHSB_RANGE_1_25V; //DIGHSB_RANGE_200MV;//DIGHSB_RANGE_310MV;//DIGHSB_RANGE_625MV;//DIGHSB_RANGE_75MV;//DIGHSB_RANGE_150MV;////DIGHSB_RANGE_400MV;//DIGHSB_RANGE_875MV;//  //gain x1
	DIGHSB_CONN_TYPE connect = DIGHSB_CONN_COAX_USER;//DIGHSB_CONN_ABUS_SE_P;//;DIGHSB_CONN_DUT_SE_P_B;//DIGHSB_CONN_COAX_CAL;//DIGHSB_CONN_ABUS_SE_P;//DIGHSB_CONN_DUT_SE_P_A;//;DIGHSB_CONN_DUT_DIFF_B;//DIGHSB_CONN_DUT_SE_P_B ;//
	DIGHSB_FILTER    filter  = DIGHSB_FILTER_22MHZ;//DIGHSB_FILTER_BYPASS;  //DIGHSB_FILTER_40MHZ, DIGHSB_FILTER_28MHZ, 
	dighsb->Connect(slot,chan,connect,range,filter);
	tester->WaitmSec(connectWait);
	tester->WaitmSec(100); //wait 
	//ovi->GateOn(oviSlot, oviScrChan);
	//dighsb->SetOffsetReference(slot, chan,DIGHSB_OFFSET_DAC,awgVolts);	
	//awghsb->SetOffsetReference(awgSlot, awgChan,AWGHSB_OFFSET_DAC,awgVolts);
	tester->WaitmSec(connectWait);
	tester->WaitmSec(100); //wait 

//---Select sampling clock--------------------------------------
	if ( !extClk )
	{
		//DigHsbSet10MHzClock(slot,DIGHSB_EXT_10MHZ);
		sampleFreq = tester->GetParmFloat("SAMPLE_CLK"); //90.0e6; // sets the internal sample clock
		dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS, sampleFreq);
	} 
	else
	{
		DigHsbSet10MHzClock(slot,DIGHSB_INT_10MHZ);
		DigHsbSet10MHzClock(slot,DIGHSB_EXT_10MHZ);
		dighsb->SelectClock(slot,DIGHSB_CLKSEL_EXT_SYS);  // or DIGHSB_CLKSEL_EXT_DUT
	}
	tester->WaitmSec(clockWait);
	
//set bin res and N------------------------------------------------------------
	//inputFreq  = toneArray[0];
    N = (int)(sampleFreq /binResolution);///50; ///20; //to has bin of tone = inputFreq/1000		
	float ff = sampleFreq/N;

//---Without FIR--------------------------------------------------
	dighsb->DefineWaveform(slot, chan, "Wave",StartAdr, N, 1);
	dighsb->Start(slot, chan, "Wave", false, false, 1);
	float tOut = 50.0e-3; //50ms
	tOut = ((float)N/sampleFreq) * 5.0;
	bool checkTimeout = (dighsb->Wait(slot, chan, tOut) != STISTATUS_OK);
	if(checkTimeout == true)
	{
		str.Format("%s%", "chan%d capture time out", chan);
		tester->DLog(AUTONUM, str);
		
	}
	bool overRange    = dighsb->GetOverRangeFlag(slot, chan);
	if(overRange == true)
	{
		str.Format("%s%", "chan%d OVER RANGE", chan);
		tester->DLog(AUTONUM, str);
	}


	// Read out samples from memory using driver
	if(chan == 2)
	{
		dighsb->ReadWaveform(slot, chan, "Wave", NULL, fArray) ;//,  N, StartAdr, sixteenBits);
	}
	else
		dighsb->ReadWaveform(slot, chan, "Wave", fArray, NULL) ;//,  N, StartAdr, sixteenBits);
	//dighsb->Stop(slot, chan);
// Compute Mag FFT of the data:
	//MagTemp  = new float[(int)N/2];
	//LogdBm(N,50, fArray ,MagTemp);
	float *freqArray = new float[(int)N/2];
	int k = 0;
	for(k = 0 ; k<((int)N/2); k++)
	{
		freqArray[k] = (float)k*ff;
	}
    /*tempInputFreq = inputFreq;
	//int M  = CalculateBin(N, sampleFreq, &tempInputFreq);
	//float *MagSpec  =	 new float[(int)(N/2)];
	//Magfft (N, rmsBool, fArray ,MagSpec); //get Magfft array 
	//float outSNHR_dB = SINAD ((int)(N/16), M, MagSpec);
	//float outSNHR_dB     = SNHR (N, M, MagSpec, 1);   
	//delete[] MagSpec;	
	delete[] MagTemp; */

	ArraySet (N, fArray, 0.0 );		//zero array
	
//---Using DDC AND FIR section----------------------------------------------------
	float *rMagSpec;  
	//float *iMagSpec; 
	float *rFloat ;
	float *iFloat ; 

	//AwgHsbDdsSetFrequency(awgSlot,AWGHSB_FREQ_DDS, 12.5e6);
	tester->WaitmSec(100);
	//define waveform and point to use FIR--- 
	dighsb->EnableDDC(slot, chan); //enable DDC to get LO
	int DecRatio = tester->GetParmInt("DEC_RATIO");
	dighsb->SetSampleRate(slot, DIGHSB_CLKSEL_DDS, sampleFreq);//DecRatio);
	int startDec = 1;
	int stopDec  = 4;
    int index    = 0;
	for(index = startDec; index<stopDec; index++)
	{
		DecRatio = (int)(pow(2.0,index));
		int tempN  = (int)(N/DecRatio);
		//setup variable for I and Q
		//rMagSpec  = new float[tempN/2];
		//iMagSpec  = new float[tempN/2];
		rFloat	  = new float[tempN];
		iFloat    = new float[tempN];
		
		//setup decimation FIR filter
		dighsb->SetDecimationRatio(slot, chan, DecRatio);
		tester->WaitmSec(10);

		//delare variable for utp average 	
		float *avgArray = new float[2*(tempN+1)];
		int utpCount = 130;
		if((tempN*utpCount)>(8*1024*1024)) //if number of Point > 8M
		{
			str.Format("%s%", "chan%d Can't capture more than 8M ", chan);
			tester->DLog(AUTONUM, str);
			return;
		}
		dighsb->DefineWaveform(slot, chan, "Wave",StartAdr, (tempN*utpCount), 1,sixteenBits);

		//--print file header file and hardware setup status--------------------------
		str.Format("Chan.%d Decimation by %d", chan, DecRatio);
		tester->DLog(AUTONUM, str);

		fprintf(fileHandle,"\nChan %d Decimation by %d\n", chan, DecRatio);
		fprintf(fileHandle,"\nFs = %6.3fMHz; N = %10d\n", (sampleFreq/1e6), tempN);
		fprintf(fileHandle,"\nInputFreq(MHz)\t\tFundMag(dBm)\n");

		unsigned short regVal = 1;
		float *fund_dB= new float[freqArraySize];
		MagTemp  = new float[(int)tempN/2];
		int k = 0;
		for(k = 0; k< freqArraySize; k++)
		{
			if(toneArray[k] <= 10.0e6)
				inputFreq = 10.0e6 - toneArray[k];// + 2343.75 *100;
			else
				inputFreq = 10.0e6 + toneArray[k];
			
			dighsb->SetLoFrequency(slot, chan, inputFreq, sampleFreq);

			//RfGenerators.SetOutput( inputFreq, level1, CRfGenAssgn(FuncLO, SideUnkn) );
			tester->WaitmSec(25);
			dighsb->Start(slot, chan, "Wave", false, false, 1);
			tOut = (float)((tempN*utpCount)/sampleFreq) * 10.0;
			checkTimeout = (dighsb->Wait(slot, chan, tOut) != STISTATUS_OK);
			if(checkTimeout == true)
			{
				str.Format("%s%", "chan%d capture time out", chan);
				tester->DLog(AUTONUM, str);
			}
			overRange    = dighsb->GetOverRangeFlag(slot, chan);
			if(overRange == true)
			{
				str.Format("%s%", "chan%d OVER RANGE", chan);
				tester->DLog(AUTONUM, str);
			}


			dighsb->Stop(slot, chan);
			// Read out samples from memory using driver
			if(chan == 2)
			{
				dighsb->ReadWaveform(slot, chan, "Wave", NULL, fArray);//,  (tempN*utpCount), StartAdr, sixteenBits);
			}
			else
				//read16_putComplex32_NewFirm(slot, chan,0, tempN, fArray);
				//read16_put32_NewFirm(slot, chan, tempN*utpCount, fArray);
				dighsb->ReadWaveform(slot, chan, "Wave", fArray, NULL);//,  (tempN*utpCount), StartAdr, sixteenBits);
			
			UTPAverage(utpCount, 2*(tempN*utpCount), fArray, avgArray); 
			
			int m = 0;
			int n = 0;
			int stop = 2*tempN;
			for(int j = 0; j<stop; j++)
			{
				if(j % 2 == 0)
				{
					rFloat[m] = avgArray[j];
					m++;
				}
				else
				{
					iFloat[n] = avgArray[j];
					n++;
				}
			}

			LogdBm(tempN,50, rFloat ,MagTemp);
			//LogdBm(tempN,50, iFloat ,MagTemp);
			tempInputFreq = toneArray[k];//inputFreq;
			M  = CalculateBin((int)(N/DecRatio), (int)(sampleFreq/DecRatio), &tempInputFreq);
			fund_dB[k]    = MagTemp[M];
			if(fund_dB[k]<-200){fund_dB[k] = -150;}	//prevent large negative number		
			if(k<=2)
			{
				rMagSpec  = new float[(int)(tempN/2)];
				Magfft (tempN, rmsBool, rFloat ,rMagSpec); //get Magfft array 
				//float outSNHR_dB = SINAD ((int)(N/16), M, MagSpec);
				outSNHR_dB     = SNHR ((int)(N/16), M, rMagSpec, 1);   
				//float noise_dB = noisePower (tempN, N, MagSpec, 1);
				delete[] rMagSpec;
			}
		//---print out Real information-----------------
			fprintf(fileHandle,"%10.5f\t\t%10.5f\n",(inputFreq/1e6),fund_dB[k]);
				
			str.Format("%s%s%10.6f%s", chStr, "Fund Power at ", (toneArray[k]/1e6), " MHz");
			if(DecRatio == 2)
			{
				tester->DLog(AUTONUM, str, fund_dB[k], fundLoLimit[0][k], fundHiLimit[k], U_dBm);
			}
			
			if(DecRatio == 4)
			{
				tester->DLog(AUTONUM, str, fund_dB[k], fundLoLimit[1][k], fundHiLimit[k], U_dBm);
			}
			if(DecRatio == 8)
			{
				tester->DLog(AUTONUM, str, fund_dB[k], fundLoLimit[1][k], fundHiLimit[k], U_dBm);
			}
			if(DecRatio == 16)
			{
				tester->DLog(AUTONUM, str, fund_dB[k], fundLoLimit[2][k], fundHiLimit[k], U_dBm);
			}
			if(DecRatio == 32)
			{
				tester->DLog(AUTONUM, str, fund_dB[k], fundLoLimit[3][k], fundHiLimit[k], U_dBm);
			}
			
			if(k <=2)
			{
		 		str.Format("%s%s%10.5f%s", chStr, "Real SNHR at LoFreq ",(toneArray[k]/1e6),"MHz is "); //display to data log 
				tester->DLog(AUTONUM, str, outSNHR_dB, snhrLoLimit, snhrHiLimit,U_dB);
			}
			/*	str.Format("%s%s%10.6f%s", chStr, "Real Fund DC mix Lo at ", (Low_IFFreq/1e6), " MHz");
			tester->DLog(AUTONUM, str, RFund_Lo, LoLowLimit, LoHiLimit, U_dBm);*/
		
		}//end for loop LO
		
		//plot freq response of filter to file
		//create a foler 
		//char tChar2[300];
		int flag =  _mkdir(fileSave);
		//_getcwd(tChar2, 400);

		char timeStamp[200];
		struct tm* t;
 		time_t curTime;
		curTime=time(0);
		tm t1;
		t=localtime_t(&curTime, &t1);
		sprintf(timeStamp,"%02d-%02d-%02d_%02d-%02d-%02d",t->tm_mon,t->tm_mday,t->tm_year-100,t->tm_hour,t->tm_min,t->tm_sec);

		char plotFilename[550];
		const unsigned int sz = 4;
		bool gridOn = true;
		char Title[200];
		const char *Xlable,*Ylable; 

   		sprintf(plotFilename,"%s\\%s\\%s%d_%s.gif",pathBuff,fileSave,"DEC",DecRatio,timeStamp);
		sprintf(Title, "FREQ RESPONSE of FILTER and RANGE ") ;
		Xlable = "Frequency";
		Ylable = "Level (dBm)";
		SetGNUplotGraphLabels(Title, Xlable, Ylable, gridOn);
		GNUplot(toneArray,  fund_dB, k, plotFilename,false);//"C:/Temp/DutPlot.gif", true );	// create "C:/Temp/out.gif", don't open it
	//---------------------------------------------------------------
		//clean up memory
		tester->WaitmSec(1);
		delete [] avgArray;
		delete [] MagTemp;
		delete [] fund_dB;
		//delete [] iMagSpec; 
		delete [] rFloat;
		delete [] iFloat;

	} //end for DecRatio
	dighsb->Disconnect(slot, chan);
	//ovi->GateOff(oviSlot, oviChan);
	//ovi->Disconnect(oviSlot, oviChan);
	fclose(fileHandle);
//---------------------------------------------------------------		
	delete [] freqArray;
	
}
