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





extern "C" TESTAPP_API void DigDdc_DC() 
{
double sampleArray[9] = {91.0e6, 90.5e6, 63.0e6, 75.0e6, 100.5e6, 56.0e6, 75.5e6, 105.0e6, 100e6};
int freqArraySize = 9;


    CString strNote      = tester->GetModeVarString("NOTE");
	CString strName      = tester->GetParmString("TESTNAME");
	BOOL dualChan     = tester->GetParmBool("DUALCHAN");
	BOOL extClk       = tester->GetParmBool("EXT_CLK");
	BOOL peek_poke    = tester->GetParmBool("PEEK_POKE");
	bool sixteenBits  = (tester->GetParmBool("Sixteen_Bits") != FALSE); //0 for 32 bits read, 1 for 16bits read
	float binResolution    = tester->GetParmFloat("BIN_RES");

	float clockWait   = tester->GetParmFloat("ClockWait");
	float startWait   = tester->GetParmFloat("StartWait");
	float connectWait = tester->GetParmFloat("ConnectWait");
	int slot = 8;  slot	= GetSlotNumber(DIGHSB);
	int chan = 1;  chan = tester->GetParmInt("CHANNEL");

	float upLimit = 140;
	float loLimit = 57;
	float fundLo  = 12.0;
	float fundHi  = 19.0;

	//chan = 1;
	unsigned int N = 64 * 1024;
	int utpAvg = 1;

	CString chStr;
	CString str;
	CString dStr;
	chStr = "Channel_1 ";
   	
	STEPREG dig_chan_offset			= 0x00;
	STEPREG readReg					= 0x00;
	if (chan == 2)
	{
		chStr = "Channel 2 ";
		dig_chan_offset     = 0x080;
	}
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

	str.Format("%s", chStr); //display to data log 
	tester->DLog(AUTONUM, str);	
	dighsb->BoardInit(slot, false); //add on 02/02/07
//===Setup connection==============================================
	int oviSlot = 2;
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

	if (N > ARRAY_SIZE)
	{
		// Number of samples too large!!!
		return;
	}

	dighsb->SetOffsetReference(slot, chan,DIGHSB_OFFSET_GND,0.0);	
	DIGHSB_RANGE	 range   = DIGHSB_RANGE_1_25V; //DIGHSB_RANGE_200MV;//DIGHSB_RANGE_310MV;//DIGHSB_RANGE_625MV;//DIGHSB_RANGE_75MV;//DIGHSB_RANGE_150MV;////DIGHSB_RANGE_400MV;//DIGHSB_RANGE_875MV;//  //gain x1
	DIGHSB_CONN_TYPE connect = DIGHSB_CONN_ABUS_SE_P;//DIGHSB_CONN_DUT_SE_P_B; //DIGHSB_CONN_COAX_USER;//DIGHSB_CONN_DUT_SE_P_A;//;DIGHSB_CONN_DUT_DIFF_B;//DIGHSB_CONN_DUT_SE_P_B ;//
	DIGHSB_FILTER    filter  = DIGHSB_FILTER_22MHZ;//DIGHSB_FILTER_BYPASS;  //DIGHSB_FILTER_40MHZ, DIGHSB_FILTER_28MHZ, 
	dighsb->Connect(slot,chan,connect,range,filter);
	tester->WaitmSec(connectWait);
	tester->WaitmSec(100); //wait 
	ovi->GateOn(oviSlot, oviScrChan);

//---Select sampling clock--------------------------------------
	if ( !extClk)
	{
		sampleFreq = 102.4e6; // sets the internal sample clock
		//dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS, sampleFreq);
		dighsb->SetSampleRate(slot,DIGHSB_CLKSEL_DDS, sampleFreq); 
	} 
	else
	{
		DigHsbSet10MHzClock(slot,DIGHSB_INT_10MHZ);
		DigHsbSet10MHzClock(slot,DIGHSB_EXT_10MHZ);
		dighsb->SelectClock(slot,DIGHSB_CLKSEL_EXT_SYS);  // or DIGHSB_CLKSEL_EXT_DUT
	}
	tester->WaitmSec(clockWait);
	
	double inputFreq  = 0e6;
	N = (int)(sampleFreq /binResolution);///50; ///20; //to has bin of tone = inputFreq/1000		
	float ff = sampleFreq/N;

//--print file header file and hardware setup status-----------------------------
	fprintf(fileHandle,"\nFs = %6.3fMHz; N = %10d\n", (sampleFreq/1e6), N);
	fprintf(fileHandle,"\nLoFreq(MHz)\t\tFundMag(dBm)\tSINAD(dB))\tNote\n");

//---Without DDC--------------------------------------------------
	//sixteenBits = 1; 
	dighsb->DefineWaveform(slot, chan, "Wave",StartAdr, N, 1, sixteenBits);
	dighsb->Start(slot, chan, "Wave", false, false, 1);
	float tOut = 50.0e-3; //50ms
	tOut = ((float)N/sampleFreq) * 10.0;
	bool checkTimeout = (dighsb->Wait(slot, chan, tOut) != STISTATUS_OK);
	if(checkTimeout)
	{
		str.Format("Chan%d capture time out", chan);
		tester->DLog(AUTONUM, str);
		exit(1); //exit test program
	}
	// Read out samples from memory using driver
	//dighsb->WriteRegister(slot,DIGHSB_DCM_CLKENA  ,0x3); //disable DSP clock 
	if(chan == 2)
	{
		//read16_put32_NewFirm(slot, chan, N, fArray);
		dighsb->ReadWaveform(slot, chan, "Wave", NULL, fArray,  N, StartAdr, sixteenBits);
	}
	else
	{
		//read16_put32_NewFirm(slot, chan, N, fArray);
		dighsb->ReadWaveform(slot, chan, "Wave", fArray, NULL,  N, StartAdr, sixteenBits);
	}
	//dighsb->WriteRegister(slot,DIGHSB_DCM_CLKENA  ,0x7); //disable DSP clock 

//---Compute Mag FFT of the data--------------------------------
	float *MagTemp;
	MagTemp = new float[(int)N/2];
	LogdBm(N,50, fArray ,MagTemp);
	/*float *freqArray = new float[(int)N/2];
	int k = 0;
	for(k = 0 ; k<((int)N/2); k++)
	{
		freqArray[k] = (float)k*ff;
	}*/
	delete[]MagTemp;
//---Using DDC-----------------------------------------------------
	int DecRatioPCD = 1;
	int decIndex = 1;
	int startDec = 0;
	int stopDec  = 0;
	int decTemp  = 0;

	sampleFreq = 1.6e6; //25.6e6;//1.6e6; //
	dighsb->SetSampleRate(slot,DIGHSB_CLKSEL_DDS, sampleFreq); 
	N = (int)(sampleFreq /binResolution);
	dighsb->ReadRegister(slot, DIGHSB_DSPDAT_MODE + dig_chan_offset, &readReg);
	decTemp= readReg & 0x1C;
	decTemp = decTemp /4; //ship to >> by 2(mean div4)
	dighsb->ReadRegister(slot, DIGHSB_DSPDMA_PCD_VAL + dig_chan_offset, &readReg); //read back from point clk div
	//decTemp =  (readReg + 1); //log((float)(decTemp))/log(2.0);
	DecRatioPCD = pow(2.0, decTemp) * (readReg + 1);
	unsigned short regVal = 1;
	float *rMagSpec  = new float[N/2];
	float *iMagSpec  = new float[N/2];
	float *rFloat = new float[N];
	float *iFloat = new float[N];

	//sixteenBits = 1;
	if(sixteenBits == 0)
	{startDec = stopDec = 1;}
	
	dighsb->EnableDDC(slot, chan);
	
	for(decIndex = startDec; decIndex<= 1; decIndex ++) 
	{
		//DecRatio = (int)(pow(2.0,decIndex));
		int tempN  = N; //(int)(N/DecRatio);
		//dighsb->SetDecimationRatio(slot, chan, DecRatio);
		dighsb->DefineWaveform(slot, chan, "Wave",StartAdr, tempN, 1, sixteenBits);
		tester->WaitmSec(10);
		MagTemp = new float[(int)(tempN/2)];
		for(int k = 1; k< 4 /*(int)(sampleFreq/(2.0*3125.0))*/; k++)
		{	
 			double LoFreq = 3125.0 * k ; //K=16384 0R LO = 17.7mhZ
			dighsb->SetLoFrequency(slot, chan, LoFreq, (sampleFreq*DecRatioPCD));   
			peek_poke = FALSE;
			bool complex = true;
			//----------------------------
			if( !peek_poke)
			{
				dighsb->Start(slot, chan, "Wave", false,false, utpAvg);
				tOut = ((float)N/sampleFreq) * 10.0*utpAvg;
				checkTimeout = (dighsb->Wait(slot, chan, tOut) != STISTATUS_OK);
				if(checkTimeout)
				{
					str.Format("Chan%d capture time out", chan);
					tester->DLog(AUTONUM, str);
					exit(1);
				}
				if(dualChan)
					dighsb->ReadWaveform(slot, chan, "Wave", fArray, fArray2); //,  (2*N), StartAdr, sixteenBits);
				else
					dighsb->ReadWaveform(slot, chan, "Wave", fArray); //,  (2*N), StartAdr, sixteenBits);
			}
			//-------------------------------
			else
			{	
				//start_peek_poke(slot, chan, N);
				//readMem32_peek_poke(slot, chan, N, rFloat, iFloat, complex);
				//readMem_peek_poke(slot, chan, N, rFloat, iFloat, complex);
				//stop_peek_poke(slot, chan, N);
			}
				
			int m = 0;
			int n = 0;
			int stop = 2*tempN;
			
			int chanStop = 1; int chanIndex   = 1;
			if (dualChan) {	chanStop = 2;}  
			for(chanIndex = 1; chanIndex<= chanStop; chanIndex++)
			{
				if(dualChan)
				{
					chan = chanIndex;
				}
				for(int k = 0; k<stop; k++)
				{
					if(k % 2 == 0)
					{
						rFloat[m] = fArray[k];
						m++;
					}
					else
					{
						iFloat[n] = fArray[k];
						n++;
					}
				}
				inputFreq = 0.0E6;
				double IFFreq =  abs(inputFreq - LoFreq);
				int M  = CalculateBin(tempN, sampleFreq, &IFFreq);
					//M  = M*DecRatio;
				LogdBm(tempN,50, rFloat ,MagTemp);
				double RfundPower = MagTemp[M];
				
				LogdBm(tempN,50, iFloat ,MagTemp);
				double IfundPower = MagTemp[M];
				
				bool rmsBool = false;
				Magfft (tempN, rmsBool, rFloat ,rMagSpec); //get Magfft array     
				float RoutSINAD = SINAD (tempN, M, rMagSpec);// outSNHR_dB = SNHR (N, M, rMagSpec, 1);    
				
				Magfft (tempN, rmsBool, iFloat ,iMagSpec); //get Magfft array     
				float IoutSINAD = SINAD (tempN, M, iMagSpec); //float *powerSpec)

			//---print out Real information-----------------
				fprintf(fileHandle,"%10.5f\t\t%10.5f\t%10.5f\t%s\n",(IFFreq/1e6),RfundPower, RoutSINAD, "Real");
				str.Format("Chan_%d %s%10.6f%s", chan, "Real fundamental Power at ", (IFFreq/1e6), " MHz");
				tester->DLog(AUTONUM, str, RfundPower, fundLo, fundHi, U_dBm);
 				str.Format("Chan_%d %s%10.5f%s", chan, "Real SINAD at LoFreq ",(IFFreq/1e6),"MHz is "); //display to data log 
				tester->DLog(AUTONUM, str, RoutSINAD, loLimit, upLimit,U_dB);

			//---print out Img information------------------
				fprintf(fileHandle,"%10.5f\t\t%10.5f\t%10.5f\t%s\n",(IFFreq/1e6),IfundPower, IoutSINAD, "Img");
				str.Format("Chan_%d %s%10.6f%s", chan, "Img fundamental Power at ", (IFFreq/1e6), " MHz");
				tester->DLog(AUTONUM, str, IfundPower, fundLo, fundHi, U_dBm);
 				str.Format("Chan_%d %s%10.5f%s", chan, "Img SINAD at LoFreq ",(IFFreq/1e6),"MHz is "); //display to data log 
				tester->DLog(AUTONUM, str, IoutSINAD, loLimit, upLimit,U_dB);

				if(RoutSINAD <57.00 || IoutSINAD <57.00) //this is use for trap on fail to debug will be remove
				{
					tester->WaitmSec(1);
				}
			}//end of loop chan
		}//end k loop
	}//end dec loop
	oviSet = 0.0;
	ovi->SetVoltage(oviSlot, oviScrChan, oviSet,0.025,-0.025,OVI_RANGE_50MA); //set ovi to zero avoid hot switch
	ovi->GateOff(oviSlot, oviScrChan);
	ovi->Disconnect(oviSlot, oviScrChan);
	ovi->BoardInit(oviSlot);
	dighsb->BoardInit(slot);
	dighsb->Disconnect(slot, chan);
	dighsb->DisableDDC(slot, chan);
	dighsb->DisablePointClockDivider(slot, chan);
	dighsb->DisconnectOffsetDacABus(slot, chan);
//---------------------------------------------------------------		
	delete [] rMagSpec;
	delete [] iMagSpec;

	//delete [] freqArray;
	delete [] MagTemp;
	delete [] iFloat;
	delete [] rFloat;
	//delete [] ReadwaveArray;
	
		
	tester->WaitmSec(1);
	fclose(fileHandle);
}

