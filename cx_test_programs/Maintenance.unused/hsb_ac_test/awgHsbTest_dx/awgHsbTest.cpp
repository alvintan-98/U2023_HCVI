/*
 * Copyright (c) 2004 LTX Corporation.
 * All Rights Reserved
 */

// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 

#include "stdafx.h"
#include "TestExecApi.h"
#include "awgHsbTest.h"
#include "DspHsbCommon.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//DWORD procId;			// needed to connect to the plotter

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{   // Executed once when this Program is loaded.
    testExec = testExecutive;   // Do not remove this line.
	procId = GetCurrentProcessId();		// needed to connect to the plotter
    tester = new StiTesterApi(*testExec, *sba); // API
}

extern "C" TESTAPP_API void InitializeTest() 
{   // Executed before RunTest.
	
  //int awgSlot = tester->GetModeVarInt("SLOT");
	//awghsb->BoardInit(awgSlot,true,false);

	//awghsb->WriteRegister(awgSlot, 0x77, 0); // BIF local bus reset
	//awghsb->WriteRegister(awgSlot, 0x78, 0); // MEM DCMs reset (both ref and mem DCMs)
	//awghsb->WriteRegister(awgSlot, 0x79, 0); // MEM reset
    //wait for memory init to complete
/*	do 
	{
		awghsb->ReadRegister(awgSlot, 0x180, &readData); 
	} while ((readData & 0x0001) == 0);
*/
/*	awghsb->BoardInit(awgSlot);
	double sampleFreq = 201e6;
	for(sampleFreq = 201e6; sampleFreq<=400e6; (sampleFreq = sampleFreq + 1e6))
	{
		awghsb->SetClock(awgSlot,AWGHSB_CLKSEL_DDS, sampleFreq);
		tester->WaitmSec(100);
	}
	//awghsb->WriteRegister(awgSlot, 0x7a, 0); // DSP reset
	//tester->WaitmSec(1000);
*/
}

extern "C" TESTAPP_API void RunTest() 
{   // Main Test Program Start 
    // Start writing your test program here.


}

extern "C" TESTAPP_API BOOL EndTest() 
{   // Executed when RunTest ends
	return TRUE;
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
}


//=====================================================================================

BOOL AwgFlatnessFunction(int awgSlot, int awg_chan, 
					  AWGHSB_CONN_TYPE connect,
					  double range, double startFreq, 
					  double stopFreq, double stepFreq, char *fileName)
{
	double AWG_RANGE[14] ={0};
	double  maxRange = 2.4;
	double  minRange = 1.86;
    int rangeIndex = 0;
	for (rangeIndex = 0; rangeIndex <14; rangeIndex++)
	{
		AWG_RANGE[rangeIndex]		=  maxRange;
		AWG_RANGE[rangeIndex + 1]	=  minRange;
		maxRange = maxRange * 0.707;
		minRange = minRange * 0.707;
	}
						 
  
  
  BOOL testFailed	= FALSE;

  unsigned int N = (24 * 1024);
  int size = (int) (((stopFreq - startFreq)/stepFreq) + 1 );

  CString chStr;
  chStr = "Channel 1 ";
    
  double sampleFreq = 65.536 MHz ;
  float  *waveform  = new float[N];
  double *ftArray = new double [size];
  int    *mArray  = new int [size];
	
  int k = 0;
  int PBIndex	 = 0;
  int startIndex = 0;
  float ripple = 0.0;
  float threedBFreq = 0.0;
  
 // float *MagTemp	= new float[N/2];
 // float * peakArray	= new float[4];
 // float** freqArray	= new float*[4];
 // float** magArray	= new float*[4]; 
 /// float** dBArray	= new float*[4];
 // float** tempArray	= new float*[4];
 // float** threedBArray= new float*[4];
	
 // for ( int i=0;i<=3;i++ )   //allocate 2 dimension mem for 4 diff filter path
	//{
	//	freqArray[i]	= new float[size];
	//	magArray[i]		= new float[size]; 
	//	dBArray	[i]		= new float[size];
	//	tempArray[i]	= new float[size];
	//	threedBArray[i] = new float[size];
	//}


	FILE *fileHandle = openSaveFile(fileName);
	
	if (awg_chan == 2){chStr = "Channel 2 ";}
    
	if (N > ARRAY_SIZE)	
	{	// Number of samples too large!!!
		return testFailed;
	}
	// Select sampling clock:
	AwgHsbSet10MHzClock(awgSlot,AWGHSB_EXT_10MHZ);
	//DigHsbSet10MHzClock(8,DIGHSB_EXT_10MHZ);
	sampleFreq = 245.76e6; //131.072 MHz;//65.536 MHz; // sets the internal sample clock
	//dighsb->SetClock(8,DIGHSB_CLKSEL_DDS, sampleFreq);	
	
	//awghsb->SelectClock(awgSlot,AWGHSB_CLKSEL_EXT_SYS); 
	awghsb->SetClock(awgSlot,AWGHSB_CLKSEL_DDS, sampleFreq);
	
	AWGHSB_FILTER    filter  = AWGHSB_FILTER_100MHZ;
	awghsb->SetOffsetReference(awgSlot, awg_chan,AWGHSB_OFFSET_GND,0.0);
	
	// Set memory start address:
	unsigned int startAddr = 0x0000;
  
  
  CalculateInputM (N, sampleFreq, startFreq, stopFreq, stepFreq, mArray, ftArray);
  int index = 0;
	for(index = 0; index<=3 ; index++)
	{
		//loop to select filter
//		index = 3;
		filter = AWG_FILTER_MAP[index];
		fprintf(fileHandle,"\nTESTING FILTER %s\n",FILTERS[index]);
		fprintf(fileHandle,"Freq(MHz)\tRange1(dBm)\n");
		
		
		for(rangeIndex = 0; rangeIndex <=14; rangeIndex++)
		{
			range = AWG_RANGE[rangeIndex]; //select rage for array 
			awghsb->Connect(awgSlot,awg_chan,connect,range,filter); //AWGHSB_FILTER_50MHZ //AWGHSB_CONN_DUT_DIFF_A
			tester->WaitmSec(10);
		 
			//fprintf(fileHandle,"Freq1(MHz)\tBypassMag(dBm)\t22LPFMag(dBm)\t28LPFMag(dBm)\t40LPFMag(dBm)\n");
			//Loop from start to stop Freq on Freq step
			//for(inputFreq = startFreq, k = 0; inputFreq <= stopFreq; inputFreq = inputFreq + stepFreq, k++)
			for(k = 0; k<size; k++)
			{
				CosineGenLocal (N, mArray[k], 0.99, -90.0, waveform);
				//awghsb->LoadWaveform(awgSlot, awg_chan, startAddr, N ,waveform);//overide function will load 
				awghsb->LoadWaveform(awgSlot, awg_chan, startAddr, N , 0, waveform);
				tester->WaitmSec(50);														                                    //to chan1 or chan2
				awghsb->Start(awgSlot, awg_chan, startAddr, N, 0, AWGHSB_TRIGGER_CPU);

				float Ftone = ((float)ftArray[k]); // in kHz

				int gpibAddr = 18; 
				double span  = 100.0e3; //100KHz
				double refLevel = 20.0; //20dBm 
				char spectrumName[255] = "Hewlett-Packard, E4401B, US39440473, A.05.00";//"E4401B";
				double measLevel[120];
				Spectrum_analyzer_inventory(gpibAddr, spectrumName);
				Set_spectrum_analyzer_freq_span (gpibAddr, span);
				Set_spectrum_analyzer_ref_level (gpibAddr, refLevel);
				Set_spectrum_analyzer_center_freq (gpibAddr, Ftone);
				tester->WaitmSec(500);
				//Read_max_level_from_spectrum(gpibAddr,&measLevel[k], Ftone);
				Read_max_level_from_spectrum(gpibAddr,&measLevel[k], ftArray[k]);
				tester->WaitmSec(150);
				awghsb->Stop(awgSlot, awg_chan);

			}
		}
		

	}
	fclose(fileHandle);
	delete [] mArray;
	delete [] ftArray;
	delete [] waveform;
    //delete [] MagTemp;
	//delete [] peakArray;

	//for ( int i = 0;i<=3;i++ ) //loop to free 2x array memory
	//{
	//	delete [] freqArray[i];
	//	delete [] magArray[i];
	//	delete [] dBArray[i];
	//	delete [] tempArray[i];
	//	delete [] threedBArray[i];
	//}
	//	delete [] freqArray;
	//	delete [] magArray ;
	//	delete [] dBArray  ;
	//	delete [] tempArray;
	//	delete [] threedBArray;
 return testFailed;
}

//=============================================================
//Will add into program for DIG loop back 
/*
				// Compute Mag FFT of the data:
 				LogdBm(N,50, fArray ,MagTemp);    //calculate dBm of an array waveForm  
				int M  = CalculateBin(N, sampleFreq, &inputFreq);
				if(M > (int)N/2)
				{
					M = N - M;
				}
				fund_dB[index]      = MagTemp[M];
				freqArray[index][k] = inputFreq/1e6; //MHz 
				magArray[index][k]  = fund_dB[index];

				dBArray[index][k]	= magArray[index][k] - magArray[index][0]; //normalize to first frequency array
			//}	
			fprintf(fileHandle,"%6d\t%10.5f\t%10.3f\t%10.3f\n",k,(inputFreq/1e6), fund_dB[index], dBArray[index][k]);			
		}
			
 		if(index>0)
		{
			if(stopFreq >= DIGPASSBAND[index])
			{
				startIndex = 0;
				double tempFreq = DIGPASSBAND[index];
				PBIndex  = (int) (DIGPASSBAND[index]-startFreq)/stepFreq; //calculate cut off bin from cut of frequency
			}
			else
			{
				startIndex = 0;
				PBIndex = (k - 1); //pass band index
			}
		}
		else
		{
			startIndex = 0;
			PBIndex = (k-1);

		}
			
			fprintf(fileHandle,"\nTESTING FILTER %s\n",FILTERS[index]); //header
			ripple = FindRipple(startIndex, PBIndex, dBArray[index], peakArray);      //cal ripple
			fprintf(fileHandle,"\nMaxFreq(MHz)\tMinFreq(MHz)\tMaxPeak(dB)\tMinPeak(dB)\tRipple\n"); //header
			fprintf(fileHandle,"%9.4f\t%9.4f\t%8.4f\t%8.4f\t%8.4f\n",   //print to file
					freqArray[index][(int)peakArray[1]],freqArray[index][(int)peakArray[3]],peakArray[0],peakArray[2],ripple);			

			str.Format("%s%s%s", chStr, "Ripple of ",FILTERS[index], "filter"); //display to data log 
			tester->DLog(AUTONUM, str, ripple, 0, 3, U_dBm);
			
			threedBFreq =  Find_dBPoint(k, 3.0, dBArray[index], freqArray[index], threedBArray[index],peakArray);//cal 3dB point
			fprintf(fileHandle,"\n3dBFreq(MHz) = %6.3f\n",threedBFreq);  //print to file
			str.Format("%s%s%s", chStr, "3dB point Frequency of ",FILTERS[index], "filter"); //display to data log
			tester->DLog(AUTONUM, str, (threedBFreq*1e6), DIGPASSBAND[index], (DIGPASSBAND[index]+1e6), U_MHz);
		*/	
//====================================================================================
BOOL AwgFilterRangeFlatness(int awgSlot, int awg_chan, AWGHSB_CONN_TYPE connect,AWGHSB_FILTER  filter, 
						  double startFreq,	double stopFreq, double stepFreq, char *fileName)
{
	BOOL testFailed	= FALSE;
	
	FILE *fileHandle = openFolderFileSave(awgSlot, fileName, AWGHSB);//openSaveFile(fileName);
	fprintf(fileHandle,"\nTESTING FILTER with different Range\n");
    //fprintf(fileHandle,"\nFreq(MHz)\t0dBAttHi\t0dBAttLo\t3dBAttHi\t3dBAttLo\t6dBAttHi\t6dBAttLo\t9dBAttHi\t9dBAttLo\t12dBAttHi\t12dBAttLo\t15dBAttHi\t15dBAttLo\t18dBAttHi\t18dBAttLo\n");
    fprintf(fileHandle,"\nFreq(MHz)\t0dBAttHi\t0dBAttLo\t3dBAttHi\t6dBAttHi\t9dBAttHi\t12dBAttHi\t15dBAttHi\t18dBAttHi\n");
	
	int sizeArray   = (int) (((stopFreq - startFreq)/stepFreq) + 1 );
	int rangeSize   = 8;
	double** RLevel = new double*[rangeSize];
	double *ftArray = new double [sizeArray];
    int    *mArray  = new int [sizeArray];
    for ( int i = 0;i<rangeSize;i++ )   //allocate 2 dimension mem for 14 diff range
	{
		RLevel[i]	= new double[sizeArray];
		memset(RLevel[i],  0, sizeof(double)*sizeArray); //fill array with 0
	}
	
	//double AWG_RANGE[14] ;
	double AWG_RANGE[8] ;
	double  maxRange = 2.4;
	double  minRange = 1.86;
    int rangeIndex = 0;
    AWG_RANGE[0] =  maxRange; //0dB Hi range
	AWG_RANGE[1] =  minRange; //0dB Lo range
    AWG_RANGE[2] =  maxRange*pow(0.707,1);//-3dB Hi range
	AWG_RANGE[3] =  maxRange*pow(0.707,2);//-6dB Hi range
    AWG_RANGE[4] =  maxRange*pow(0.707,3);//-9dB Hi range 
	AWG_RANGE[5] =  maxRange*pow(0.707,4);//-12dB Hi range
    AWG_RANGE[6] =  maxRange*pow(0.707,5);//-15dB Hi range 
	AWG_RANGE[7] =  maxRange*pow(0.707,6);//-18dB Hi range

	/*for (rangeIndex = 0; rangeIndex <14; rangeIndex++)//14 diff range 
	{
		//AWG_RANGE[2*rangeIndex]		=  maxRange;
		//AWG_RANGE[2*rangeIndex + 1]	=  minRange;
		//maxRange = maxRange * 0.707;
		//minRange = minRange * 0.707; //THIS USED TO RUN 14 RANGE
	}*/
	float *outRipple_dBPoint = new float[6];
	unsigned int N = (24 * 1024) * 10;
	double sampleFreq = 245.76e6;
	CalculateInputM (N, sampleFreq, startFreq, stopFreq, stepFreq, mArray, ftArray);
	int stopRange = rangeSize;//14;
	if(filter != AWGHSB_FILTER_BYPASS)
	{stopRange = 1;	} //if not bypass run only 1 range
	for(rangeIndex = 0; rangeIndex <stopRange; rangeIndex++)
	{
		double range = AWG_RANGE[rangeIndex];	
		AwgSourceWaveArray(awgSlot, awg_chan, connect, range, filter, N, 
						 sampleFreq, ftArray, mArray, RLevel[rangeIndex],sizeArray);
		float dBPoint = 3.0;
		//if(filter == AWGHSB_FILTER_BYPASS){dBPoint = 2.0;}
		calCulateRippleAnd3dBpoint(awgSlot, awg_chan, filter, range, startFreq, stopFreq, stepFreq,
								   ftArray, RLevel[rangeIndex], dBPoint, outRipple_dBPoint);

	}
	//cal->m_calFilterEnumDescriptors[calFilterIndex];
	//print data to file 
	int j = 0;
	for(j = 0; j <sizeArray; j++)
	{
		/*fprintf(fileHandle,"%8.4lf\t%9.5lf\t%9.5lf\t%9.5lf\t%9.5lf\t%9.5lf\t%9.5lf\t%9.5lf\t%9.5lf\t%9.5lf\t%9.5lf\t%9.5lf\t%9.5lf\t%9.5lf\t%9.5lf\n",
						   (ftArray[j]/1e6),RLevel[0][j],RLevel[1][j],RLevel[2][j],RLevel[3][j],RLevel[4][j],
						             RLevel[5][j],RLevel[6][j],RLevel[7][j],RLevel[8][j],RLevel[9][j],
									 RLevel[10][j],RLevel[11][j],RLevel[12][j],RLevel[13][j]);*/
		fprintf(fileHandle,"%8.4lf\t%9.5lf\t%9.5lf\t%9.5lf\t%9.5lf\t%9.5lf\t%9.5lf\t%9.5lf\t%9.5lf\n",
						   (ftArray[j]/1e6),RLevel[0][j],RLevel[1][j],RLevel[2][j],RLevel[3][j],RLevel[4][j],
						             RLevel[5][j],RLevel[6][j],RLevel[7][j]);

	}
	int n = 0;
	for ( n = 0;n<rangeSize;n++ ) //loop to free 2x array memory
	{
		delete [] RLevel[n];
	} 
	delete [] outRipple_dBPoint; 
	delete [] RLevel;
	delete [] mArray;
	delete [] ftArray;
	fclose(fileHandle);
 return testFailed;
}
//=======================================================================================
void calCulateRippleAnd3dBpoint(int awgSlot ,int chan, AWGHSB_FILTER filter, double inRange, double startFreq, double stopFreq, double stepFreq,
								double *inFreqArray, double *inArray, float indBPoint, float *outRipple_dBPoint)
{
	CString str;
	int sizeAlloc   = (int) (((stopFreq - startFreq)/stepFreq) + 1 );
	int cutOffPoint = 0;
	int startIndex = 0;
	int PBIndex = 0;
	int index = 0;
	if(filter == AWGHSB_FILTER_BYPASS)
	{
		index = 0;
		PBIndex  = (int) (((AWG_PASS_BAND_FRQ[index]-startFreq)/stepFreq));// + 0.5); //calculate cut off bin from cut of frequency
	}
	else if(filter == AWGHSB_FILTER_50MHZ)
	{
		index = 1;
		PBIndex  = (int) (((AWG_PASS_BAND_FRQ[index]-startFreq)/stepFreq));// + 0.5); //calculate cut off bin from cut of frequency
	}
	else if(filter == AWGHSB_FILTER_70MHZ)
	{
		index = 2;
		PBIndex  = (int) (((AWG_PASS_BAND_FRQ[index]-startFreq)/stepFreq));// + 0.5); //calculate cut off bin from cut of frequency
	}
	else if(filter == AWGHSB_FILTER_100MHZ)
	{
		index = 3;
		PBIndex  = (int) (((AWG_PASS_BAND_FRQ[index]-startFreq)/stepFreq));// + 0.5); //calculate cut off bin from cut of frequency
	}
	else if(filter == AWGHSB_FILTER_10MHZ)
	{
		index = 4;
		PBIndex  = (int) (((AWG_PASS_BAND_FRQ[index]-startFreq)/stepFreq));// + 0.5); //calculate cut off bin from cut of frequency
	}

	else ;
	char buff[512] ; 
	float * tempFreq    = new float[sizeAlloc];
	float * peakArray	= new float[4];
	float * peakArray2	= new float[4];
	float * dBArray     = new float[sizeAlloc];
	float * threedBArray = new float[sizeAlloc];
	float ripple = 0;
	
	for (int k = 0; k<sizeAlloc; k++)
	{
		dBArray[k]	= (float)(inArray[k] - inArray[0]); //normalize to first frequency array
		tempFreq[k] = (float)inFreqArray[k];
	}
	float peakAmp = (float)(inArray[0]);
	float upRangeLimit = (0.0 + double((int)(VoltsTodBm(inRange, 50.0, false)))) + 3.0; //ref level depend on range
	float loRangeLimit = (0.0 + double((int)(VoltsTodBm(inRange, 50.0, false)))) - 4.0;

	StiFlashHeader  awghsbHeader;
	char boardVer[5];
	int  awgBVer;
	if (awghsb->ReadEEPromHeader(awgSlot, awghsbHeader) != STISTATUS_ERROR)
	{
		sprintf(boardVer,"%2s",awghsbHeader.GetBoardVersion());
		awgBVer = atoi(boardVer);
	}
	if(awgBVer >= 2)
	{
		upRangeLimit = upRangeLimit -3;  //due to sinx/x on new art work
	    loRangeLimit = loRangeLimit -3;
	}
	//str.Format("channel%d%s%s%s at range %f", chan, "Amplitude of ",AWG_FILTERS[index], "filter ", inRange); //display to data log 
	sprintf(buff,"channel%d%s%s%s at range %f", chan, " Amplitude of ",AWG_FILTERS[index], "filter ", inRange);
	str.Format("%s", buff);
	tester->DLog(AUTONUM, str, peakAmp, loRangeLimit, upRangeLimit, U_dBm);
	
	ripple = FindRipple(startIndex, PBIndex, dBArray, peakArray);//MaxBin = peakArray[1]; MaxAmpl=peakArray[0]
																//MinBin = peakArray[3]; MinAmpl=peakArray[2]
	if(peakArray[1] <0){peakArray[1] = 0;} //prevent over run array; Error;
	if(peakArray[3] <0){peakArray[3] = 0;} //prevent over run array; Error;
	//str.Format("channel%d%s%s%s at range %f", chan, "Ripple of ",AAWG_FILTERS[index], "filter ", inRange); //display to data log 
	sprintf(buff,"channel%d%s%s%s at range %f", chan, " Ripple of ",AWG_FILTERS[index], "filter ", inRange); 
	str.Format("%s", buff);
	tester->DLog(AUTONUM, str, ripple, 0, 3.0, U_dBm);

	float threedBFreq =  Find_dBPoint((k), indBPoint, dBArray, tempFreq, threedBArray,peakArray2);//cal 3dB point
	float lowLimit = AWG_PASS_BAND_FRQ[index];
	float hiLimit  = AWG_PASS_BAND_FRQ[index] * 1.4; //3dB point = passBand*1.4  
  	if(index == 0)
	{
		lowLimit = stopFreq - 15e6; //set lower limit for bypass on 3dB point 
		hiLimit  = 500e6;    //set hi limit for by pass
	}
	//str.Format("channel%d%s%s%s at range %f", chan, "3dB point Frequency of ",AWG_FILTERS[index], "filter ", inRange); //display to data log 
	sprintf(buff,"channel%d_%f%s%s%s at range %f", chan, indBPoint,"dB point Frequency of ",AWG_FILTERS[index], "filter ", inRange);
	str.Format("%s", buff);
	tester->DLog(AUTONUM, str, (threedBFreq), lowLimit, hiLimit, U_MHz);	
	
	//----Find Freq of 40dB rejection-----------------
	float stopLowLimit = AWG_PASS_BAND_FRQ[index] * 1.2;
	float stopHiLimit  = AWG_PASS_BAND_FRQ[index] * 1.4; //3dB point = passBand*1.4  

	//if((index != 0) || (index !=3))
	if((index > 0) && (index <= 2))   //rer 2/16/07 changed logic to not check 100MHz.
	{
		float *outMinRes = new float[k];
		int   *minCount  = new int[1];
		float dBPoint40  = 40.0;
		float point40Freq = freq_dBPoint(k, dBPoint40, dBArray, tempFreq, outMinRes, minCount) ;
		sprintf(buff,"channel%d_%f%s%s%s at range %f", chan, dBPoint40,"dB point Frequency of ",AWG_FILTERS[index], "filter ", inRange);
		str.Format("%s", buff);
		tester->DLog(AUTONUM, str, (point40Freq), stopLowLimit, stopHiLimit, U_MHz);	
		
		sprintf(buff,"channel%d_%f%s%s%s at range %f", chan, dBPoint40,"dB point Count of ",AWG_FILTERS[index], "filter ", inRange);
		str.Format("%s", buff);
		tester->DLog(AUTONUM, str, minCount[0], 0, 1, U_INT);	

	}
	//------------------------------------------------
	int m = 0;
	for(m = 0; m <=3; m++)
	{
		outRipple_dBPoint[m] = peakArray[m];  //pass max& min ripple infor out
	}
	outRipple_dBPoint[4] = ripple;      //pass ripple out
	outRipple_dBPoint[5] = threedBFreq; //pass 3dBFreq out
    
	//clean up
	delete [] peakArray;
	delete [] peakArray2;
	delete [] dBArray;
	delete [] threedBArray;
	delete [] tempFreq;
}
	

//=====================================================================================

BOOL AwgSourceWaveArray  (int awgSlot, int awg_chan, 
					      AWGHSB_CONN_TYPE connect, double range, AWGHSB_FILTER  filter,
						  unsigned int N, double sampleFreq, double *toneArray, int *mArray, 
						  double *outLevelArray, int numFreq)
{
  int size = numFreq; //sizeof(mArray)/sizeof(mArray[0]);     
// Set memory start address:
  unsigned int startAddr = 0x0000;	
  BOOL testFailed	= FALSE;

  float  *waveform  = new float[N];
 
	if (N > ARRAY_SIZE)	// Number of samples too large!!!
	{	
		return testFailed;
	}
	// Select sampling clock:
//	AwgHsbSet10MHzClock(awgSlot,AWGHSB_EXT_10MHZ);
	awghsb->SetClock(awgSlot,AWGHSB_CLKSEL_DDS, sampleFreq);
	awghsb->SetOffsetReference(awgSlot, awg_chan,AWGHSB_OFFSET_GND,0.0);
	
 	awghsb->Connect(awgSlot,awg_chan,connect,range,filter); //AWGHSB_FILTER_50MHZ //AWGHSB_CONN_DUT_DIFF_A
	tester->WaitmSec(20);
	
	//this use for new ECO board==========================
/*	//turn on sinx/x
	int SINX_EN = 0x8;//8 tor turn on, 0 to turn off
	AwgHsbDacRegWrite(awgSlot,awg_chan, SINX_EN, AWGHSB_DAC_CTRL2);
	double refLevel = (10.0 + double((int)(VoltsTodBm(range, 50.0, false))) - 4); //ref level depend on range
	//====================================================*/
	//this use for old board==============================
	double refLevel = (10.0 + double((int)(VoltsTodBm(range, 50.0, false)))); //ref level depend on range
	StiFlashHeader  awghsbHeader;
	char boardVer[5];
	int  awgBVer;
    BOOL isSWG = AwgHsbIsSwgHsb(awgSlot);
	if (awghsb->ReadEEPromHeader(awgSlot, awghsbHeader) != STISTATUS_ERROR)
	{
		sprintf(boardVer,"%2s",awghsbHeader.GetBoardVersion());
		awgBVer = atoi(boardVer);
	}
	if((awgBVer >= 2) || isSWG )
	{
		int SINX_EN = 0x8;//8 tor turn on, 0 to turn off
		AwgHsbDacRegWrite(awgSlot,awg_chan, SINX_EN, AWGHSB_DAC_CTRL2);
		refLevel = ((10.0 + double((int)(VoltsTodBm(range, 50.0, false)))) -3); //ref level depend on range
	}

	tester->WaitmSec(50);
	int gpibAddr = 18; 
	double span  = 100.0e3; //100KHz
	char spectrumName[255] = "Hewlett-Packard, E4401B, US39440473, A.05.00";//"E4401B";
	//double measLevel[120];
	Spectrum_analyzer_inventory(gpibAddr, spectrumName);
	tester->WaitmSec(500);
	Set_spectrum_analyzer_freq_span (gpibAddr, span);
	tester->WaitmSec(500);
	Set_spectrum_analyzer_ref_level (gpibAddr, refLevel);
	tester->WaitmSec(500);
	int awgLoop = 0;
	int k = 0;	 
	float Vpeak = 0.99;
	for(k = 0; k<size; k++)
	{
			CosineGenLocal (N, mArray[k], Vpeak, -90.0, waveform);
			//awghsb->LoadWaveform(awgSlot, awg_chan, startAddr, N ,waveform);//overide function will load 
			awghsb->LoadWaveform(awgSlot, awg_chan, startAddr, N , 0, waveform);
			tester->WaitmSec(200);														                                    //to chan1 or chan2
			//awghsb->Start(awgSlot, awg_chan, startAddr, N, 0, AWGHSB_TRIGGER_CPU);//old driver
			awghsb->Start(awgSlot, awg_chan, startAddr, N, awgLoop, false); //new driver
			tester->WaitmSec(70);
			float Ftone = ((float)toneArray[k]); // in kHz
			Read_max_level_from_spectrum(gpibAddr,&outLevelArray[k], toneArray[k]);
			tester->WaitmSec(2);
			awghsb->Stop(awgSlot, awg_chan);
			
	}
  tester->WaitmSec(50);
  delete [] waveform;
  awghsb->Disconnect(awgSlot, awg_chan);
  return testFailed;
}

//=====================================================================================


//========================================================================================
BOOL AwgToDigGetAmplitude (int awgSlot, int awgChan, AWGHSB_CONN_TYPE awgConnect, double awgRange, AWGHSB_FILTER  awgFilter,
							  unsigned int awgN, double awgFs, double *toneArray, int *mArray, 
							  int digSlot, int digChan, DIGHSB_CONN_TYPE digConnect,DIGHSB_RANGE digRange,DIGHSB_FILTER digFilter,
							  unsigned int digN, double digFs, double *outLevelArray, double loLimit, double hiLimit, int sizeWaveArray, char *folderFileName)
{
  CString str;
  int size = sizeWaveArray; //sizeof(mArray)/sizeof(mArray[0]);     
// Set memory start address:
  unsigned int startAddr = 0x0000;	
  BOOL testFailed	= FALSE;

  //float  *waveform  = new float[awgN];
 
	if (digN > ARRAY_SIZE)	// Number of samples too large!!!
	{	
		return testFailed;
	}
	// Select sampling clock and set up Awg connect path
	//awgFs = 245.76e6;
	awghsb->SetClock(awgSlot,AWGHSB_CLKSEL_DDS, awgFs);
	awghsb->SetOffsetReference(awgSlot, awgChan,AWGHSB_OFFSET_GND,0.0);
	awghsb->Connect(awgSlot,awgChan,awgConnect,awgRange,awgFilter); //AWGHSB_FILTER_50MHZ //AWGHSB_CONN_DUT_DIFF_A
	tester->WaitmSec(10);
	

	//Setup connection of Dig to capture 
	dighsb->SetClock(digSlot,DIGHSB_CLKSEL_DDS, digFs);
    tester->WaitmSec(50);	
	dighsb->Connect(digSlot,digChan,digConnect,digRange,digFilter);
    
	int k = 0;	 
	for(k = 0; k<size; k++)
	{
		float  *waveform  = new float[awgN];
		CosineGenLocal (awgN, mArray[k], 0.99, -90.0, waveform);

		//awghsb->LoadWaveform(awgSlot, awgChan, startAddr, awgN ,waveform);//overide function will load 
		awghsb->LoadWaveform(awgSlot, awgChan, startAddr, awgN , 0, waveform);
		tester->WaitmSec(700);														                                    //to chan1 or chan2
		awghsb->Start(awgSlot, awgChan, startAddr, awgN, 0, AWGHSB_TRIGGER_CPU);
		float Ftone = ((float)toneArray[k]); // in kHz

		// Start ADC samples (immediate PC trigger mode):
		dighsb->DefineWaveform(digSlot, digChan, "Wave",startAddr, digN, 1);
		dighsb->Start(digSlot, digChan, "Wave", false);
		float tOut = 50.0e-3; //50ms
		tOut = ((float)digN/digFs) * 1.9;
		bool checkTimeout = (dighsb->Wait(digSlot, digChan, tOut) != STISTATUS_OK);
		if(checkTimeout == true)
		{
			str.Format("%s%", "digChan%d capture time out", digChan);
			tester->DLog(AUTONUM, str);
		}

		// Read out samples from memory using driver
		if(digChan == 2)
		{
			dighsb->ReadWaveform(digSlot, digChan, "Wave", NULL, fArray,  digN, startAddr);
		}
		else
			dighsb->ReadWaveform(digSlot, digChan, "Wave", fArray, NULL,  digN, startAddr);
		
		dighsb->Stop(digSlot, digChan);
		
		float *MagTemp  = new float[digN/2];
		LogdBm(digN,50, fArray ,MagTemp);
			
		int toneBin  = mArray[k];
		if(toneBin > (int)(digN/2))
		{
			double inputFreq = Ftone;
			toneBin = CalculateBin(digN, digFs, &inputFreq);
		}
			
		//LogdBc(digN,toneBin, fArray ,MagTemp);
		outLevelArray[k] = MagTemp[toneBin]; //
		
		str.Format("%s%d%s%d%s%10.6f%s", "digChan", digChan, " awgChan", awgChan, "Amplitude  at", (Ftone/1e6), "MHz"); //display to data log 
		tester->DLog(AUTONUM, str, outLevelArray[k], loLimit, hiLimit, U_dBm);

		tester->WaitmSec(10);
		awghsb->Stop(awgSlot, awgChan);
		delete [] MagTemp;
		delete [] waveform;
	}

	//delete [] waveform;
  return testFailed;
}
//===============================================================================
#define DSP_ADR_OFFSET(pin)  DIGHSB_DSP_ADR_OFFSET  * (pin -1)
#define MEM_ADR_OFFSET(pin)  DIGHSB_MEM_ADR_OFFSET  * (pin -1)
#define CPLD_ADR_OFFSET(pin) DIGHSB_CPLD_ADR_OFFSET * (pin -1)
void AwgHsbReadBlock (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, USHORT *waveArray)
{  
	const USHORT DSP_MEM =  1   ;
	const USHORT BIF_MEM =  0   ;
    STEPREG readDataMemLow;
    STEPREG readDataDummy;
    STEPREG regValue;
    unsigned int FPGA = 0; 
	  char *FpgaName = new char[100]; 
	  int  FpgaRev   = 0; 
	  
    dighsb->FPGARev(slot, FpgaRev, FpgaName, &FpgaRev); //awg function does not work
	  //awghsb->FPGARev(slot, FpgaRev, FpgaName, &FpgaRev);
    BOOL xfer = FpgaRev < 22;
    BOOL sixteenBits = FpgaRev >= 23;

    // prepare to read only the low word
    // regValue = AWGHSB_MEM_CPU_ENABLE | AWGHSB_MEM_AUTOINC_LO;
    // WriteRegister (slot, (chanInc + AWGHSB_MEM_CTRL), regValue); 

    awghsb->WriteRegister(slot, AWGHSB_MEM_FLOW + MEM_ADR_OFFSET(pin), BIF_MEM);
    // set-up data address
    regValue = (STEPREG)(startAddress & 0xffff);
    awghsb->WriteRegister (slot, (MEM_ADR_OFFSET(pin) + AWGHSB_MEM_ADDR_L), regValue);
    regValue = (STEPREG)((startAddress >> 16) & 0xffff);
    awghsb->WriteRegister (slot, (MEM_ADR_OFFSET(pin) + AWGHSB_MEM_ADDR_H), regValue);
    for ( ULONG pnts = 0; pnts < numPoints; pnts++)
    {
        if (xfer)
          awghsb->ReadRegister(slot, AWGHSB_MEM_XFER   + MEM_ADR_OFFSET(pin),&readDataDummy);
        if (sixteenBits)
          awghsb->ReadRegister(slot, AWGHSB_MEM_DATA_H + MEM_ADR_OFFSET(pin),&readDataMemLow);
        else
          awghsb->ReadRegister(slot, AWGHSB_MEM_DATA_L + MEM_ADR_OFFSET(pin),&readDataMemLow);
        waveArray[pnts] =  readDataMemLow;
    }

    // disable CPU access to the channel memory
    //WriteRegister (slot, (chanInc + AWGHSB_MEM_CTRL), AWGHSB_MEM_CTRL_INIT);TO_DO
}

//===============================================================================

//================================================================================
/*
BOOL AwgFlatnessUseDig (int awgSlot, int awg_chan, AWGHSB_CONN_TYPE connect,AWGHSB_FILTER  filter, 
						  double startFreq,	double stopFreq, double stepFreq, char *fileName)
{
	BOOL testFailed	= FALSE;
	
	FILE *fileHandle = openFolderFileSave(awgSlot, fileName, AWGHSB);//openSaveFile(fileName);
	fprintf(fileHandle,"\nTESTING FILTER with different Range%s\n");
    fprintf(fileHandle,"\nFreq(MHz)\t0dBAttHi\t0dBAttLo\t3dBAttHi\t3dBAttLo\t6dBAttHi\t6dBAttLo\t9dBAttHi\t9dBAttLo\t12dBAttHi\t12dBAttLo\t15dBAttHi\t15dBAttLo\t18dBAttHi\t18dBAttLo\n");
	
	int sizeArray   = (int) (((stopFreq - startFreq)/stepFreq) + 1 );
	
	double** RLevel  = new double*[14];
	double *ftArray = new double [sizeArray];
    int    *mArray  = new int [sizeArray];
    for ( int i = 0;i<14;i++ )   //allocate 2 dimension mem for 14 diff range
	{
		RLevel[i]	= new double[sizeArray];
		//ArraySet(0, sizeArray,  RLevel[i], 0.0 ); //fill array with 0 value
	}
	
	double AWG_RANGE[14] ;
	double  maxRange = 2.4;
	double  minRange = 1.86;
    int rangeIndex = 0;
	for (rangeIndex = 0; rangeIndex <7; rangeIndex++)
	{
		AWG_RANGE[2*rangeIndex]		=  maxRange;
		AWG_RANGE[2*rangeIndex + 1]	=  minRange;
		maxRange = maxRange * 0.707;
		minRange = minRange * 0.707;
	}
	
	unsigned int N = (24 * 1024);
	double sampleFreq = 245.76e6;
	CalculateInputM (N, sampleFreq, startFreq, stopFreq, stepFreq, mArray, ftArray);

	for(rangeIndex = 0; rangeIndex <14; rangeIndex++)
	{
		double range = AWG_RANGE[rangeIndex];	
		AwgSourceWaveArray(awgSlot, awg_chan, connect, range, filter, N, 
						 sampleFreq, ftArray, mArray, RLevel[rangeIndex],sizeArray);
	}
	
	//print data to file 
	int j = 0;
	for(j = 0; j <sizeArray; j++)
	{
		fprintf(fileHandle,"%8.4lf\t%9.5lf\t%9.5lf\t%9.5lf\t%9.5lf\t%9.5lf\t%9.5lf\t%9.5lf\t%9.5lf\t%9.5lf\t%9.5lf\t%9.5lf\t%9.5lf\t%9.5lf\t%9.5lf\n",
						   (ftArray[j]/1e6),RLevel[0][j],RLevel[1][j],RLevel[2][j],RLevel[3][j],RLevel[4][j],
						             RLevel[5][j],RLevel[6][j],RLevel[7][j],RLevel[8][j],RLevel[9][j],
									 RLevel[10][j],RLevel[11][j],RLevel[12][j],RLevel[13][j]);
	}
	int n = 0;
	for ( n = 0;n<14;n++ ) //loop to free 2x array memory
	{
		delete [] RLevel[n];
	} 
	
	delete [] RLevel;
	delete [] mArray;
	delete [] ftArray;
	fclose(fileHandle);
 return testFailed;
}
*/
/*
	        //Reset_spectrum_analyzer (gpibAddr);
			//tester->WaitmSec(100);
			//Set_spectrum_analyzer_ref_level (gpibAddr, refLevel);
		////program main DAC to full scale, gain to zero
			//AwgHsbSetForceDacBits(awgSlot, awg_chan, dataHi);
			//int fsGain = 128; //0-1023
			//short dacCode = 128;//(short) (fsGain * pow(10.0,gainDacAtten/20.0)+ 0.5);
						
			//AwgHsbDacRegWrite( awgSlot, awg_chan, dacCode & 0xFF,        AWGHSB_DAC_IDAC1);
			//AwgHsbDacRegWrite( awgSlot, awg_chan, (dacCode >> 8 ) & 0x3, AWGHSB_DAC_IDAC2 );


*/
