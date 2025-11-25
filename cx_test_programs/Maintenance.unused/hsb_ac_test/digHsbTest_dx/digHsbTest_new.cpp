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
#include "digHsbTest.h"
#include "DspHsbCommon.h"

#include "digHsb/digHsbIdriver.h"
//#include "digHsb/dighsbboard.h"
#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//DWORD procId;			// needed to connect to the plotter
UINT  g_initialized		= FALSE;


extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{   // Executed once when this Program is loaded.
    testExec = testExecutive;   // Do not remove this line.
	procId = GetCurrentProcessId();		// needed to connect to the plotter
    tester = new StiTesterApi(*testExec, *sba); // API
}

extern "C" TESTAPP_API void InitializeTest() 
{   // Executed before RunTest.
	// Executed before RunTest.
    // WatchDog Thread.
    for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
        if (! g_firstBoardSlot)
            if (sba->IsSba(i))
                g_firstBoardSlot = i;
	//int slot = tester->GetModeVarInt("SLOT");
	//tester->GetParmInt("SLOT");
	int slot = GetSlotNumber();
	//if ( !(slot && g_initialized) )
    //return;
	//dighsb->WriteRegister(slot, 0x77, 0); // BIF local bus reset
	//dighsb->WriteRegister(slot, 0x78, 0); // MEM DCMs reset (both ref and mem DCMs)
	//dighsb->WriteRegister(slot, 0x79, 0); // MEM reset
	//dighsb->WriteRegister(slot, 0x7a, 0); // DSP reset
	dighsb->WriteRegister(slot, 0x79, 0); // MEM reset
    tester->WaitmSec(10000);
	dighsb->WriteRegister(slot, 0x7a, 0); // DSP reset
	tester->WaitmSec(1000);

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
   
extern "C" TESTAPP_API BOOL SetupCheckCalVerify(int slot, VERIFY_TYPE type) 
{   // Setup for when slot is specified, and mode variable can be ignored.
    // Ignor or delete if this is not a check / cal program.
    g_slot = slot;
  return FALSE;
}

extern "C" TESTAPP_API BOOL CheckCalVerify(int slot, VERIFY_TYPE type) 
{   // Test Head board check/calibration/verify code goes here.
    // Ignor or delete if this is not a check / cal program.
    return g_ccvStatus;
}
//========================================================
UINT GetSlotNumber ()
{
    if (g_slot)
        return g_slot;
    char message[128];
    UINT slot = 0;
    slot = tester->GetGParmInt("Slot");

    if (slot < 2)
    {
      g_firstBoardSlot = 0;

      for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
      {
        if ( !g_firstBoardSlot )
          if ( dighsb->IsDigHsb(i) )
          {
            g_firstBoardSlot = i;
            break;
          }
      }

      slot = g_firstBoardSlot;
      sprintf (message, "Slot not specified, using first DIGHSB board found in slot %d.", slot);
      TraceMessage(message, MESSAGE_TYPE_INFO);
    }

    if (dighsb->IsDigHsb(slot))
      return slot;

    sprintf (message, "Slot %d is not a DIGHSB board.", slot);
    TraceMessage(message);
    return 0;
}

void ShowTraceMessage ( char *message, TRACE_MESSAGE_TYPE TypeID)
{
  if (((TypeID == MESSAGE_TYPE_INFO)    || 
     (TypeID == MESSAGE_TYPE_WARNING) || 
     (TypeID == MESSAGE_TYPE_ERROR)   || 
     (TypeID == MESSAGE_TYPE_DEBUG))  &&  (tester->GetModeVarBool(VERBOSE_MODE))) 
    {
        TraceMessage (message,TypeID,"DIGHSB Checker Test");
    }
}
//====================================================================
BOOL FlatnessFunction(int slot, int chan, 
					  DIGHSB_CONN_TYPE connect,
					  DIGHSB_RANGE range, double startFreq, 
					  double stopFreq, double stepFreq, char *fileName)
{
	BOOL testFailed	= FALSE;

    unsigned int N = (16 * 1024);
    unsigned int size = (int) (((stopFreq - startFreq)/stepFreq) + 1 );
	STEPREG chanAdrOffset = 0x0;	
	STEPREG readDataMemHig = 0x0;
	STEPREG readDataMemMid = 0x0;
	STEPREG readDataMemLow = 0x0;
	//STEPREG readDataDummy;
	//float value;
	CString chStr;
	CString str;
	CString dStr;
	chStr = "Channel 1 ";
    double dds_fr_freq = 0.0 ;
	int k = 0;

	int PBIndex	 = 0;
	int startIndex = 0;
	float ripple = 0.0;
	float threedBFreq = 0.0;
	float fund_dB[4];
    float *MagTemp		= new float[N/2];
	float * peakArray	= new float[4];

	float** freqArray	= new float*[4];
	float** magArray	= new float*[4]; 
	float** dBArray	    = new float*[4];
	float** tempArray	= new float*[4];
	float** threedBArray= new float*[4];
	for ( int i=0;i<=3;i++ ) 
	{
		freqArray[i]	= new float[size];
		magArray[i]		= new float[size]; 
		dBArray	[i]		= new float[size];
		tempArray[i]	= new float[size];
		threedBArray[i] = new float[size];
	}


	FILE *fileHandle = openSaveFile(fileName);
	if (chan == 2)
	{
		chanAdrOffset = DIGHSB_DMA_ADR_OFFSET;
		chStr = "Channel 2 ";
	}
    
	if (N > ARRAY_SIZE)
	{
		// Number of samples too large!!!
		return testFailed;
	}

    // Select sampling clock:
	if (1) {
	 	dds_fr_freq = 65.536 MHz; // FR DDS sets the internal sample clock
		dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS, dds_fr_freq);
		dighsb->SelectClock(slot,DIGHSB_CLKSEL_DDS);
	} 
	else
	{
		dighsb->SelectClock(slot,DIGHSB_CLKSEL_EXT_SYS);  // or DIGHSB_CLKSEL_EXT_DUT
	}

	// Fill up memory with data:
	dighsb->WriteRegister(slot, DIGHSB_DMA_DATA_H + chanAdrOffset, 0);
	dighsb->WriteRegister(slot, DIGHSB_DMA_DATA_M + chanAdrOffset, 0);
	dighsb->WriteRegister(slot, DIGHSB_DMA_DATA_L + chanAdrOffset, 0x0800); // PREFILL 0.25 float const TO MEM

	for (unsigned int Adr = 0; Adr <= N; Adr++)
	{
   		dighsb->WriteRegister(slot, DIGHSB_DMA_ADDR_H + chanAdrOffset, ((Adr & 0x7f0000) >> 16));
		dighsb->WriteRegister(slot, DIGHSB_DMA_ADDR_L + chanAdrOffset, (Adr & 0x00ffff));
		dighsb->WriteRegister(slot, 0x189             + chanAdrOffset, 0);
	}

	DIGHSB_FILTER    filter  = DIGHSB_FILTER_22MHZ; 

	DigHsbSetOffsetReference(slot,chan,DIGHSB_OFFSET_DAC,0.0);
    dighsb->SetOffsetReference(slot, chan,DIGHSB_OFFSET_DAC,0.0);
	float voltP = 0.0;
	float voltM = 0.0;
	
	DigHsbSetCompensationDac(slot, chan, DIGHSB_COMPDAC_P, voltP);
	DigHsbSetCompensationDac(slot, chan, DIGHSB_COMPDAC_M, voltM);

	// Set capture memory start address:
	unsigned int StartAdr = 0x0000;
    //source two tone fron SMIQ generator
    int gpibGen1 = 1; //gpibAddr = 15
	float level1 = 4 dBm;
	double inputFreq   = 10 MHz;
	int index = 0;
/*	for(index = 0; index<=3 ; index++)
	{
		filter = FILTER_MAP[index];
		if(index>0)
		{
			double tempFreq = pbFreq[index];
			PBIndex  = (int) (pbFreq[index]-500e3)/100e3;
		}
		fprintf(fileHandle,"\nTESTING FILTER %s\n",FILTERS[index]);
		fprintf(fileHandle,"Freq1(MHz)\tFundMag(dBm)\n");
		dighsb->Connect(slot,chan,connect,range,filter);
		tester->WaitmSec(20);
*/	 
		fprintf(fileHandle,"Index\tFreq(MHz)\tBypassMag(dBm)\t22LPFMag(dBm)\t28LPFMag(dBm)\t40LPFMag(dBm)
							\tNorBypassMag(dBm)\tNor22LPFMag(dBm)\tNor28LPFMag(dBm)\tNor40LPFMag(dBm)\n");
		for(inputFreq = startFreq, k = 0; inputFreq <= stopFreq; inputFreq = inputFreq + stepFreq, k++)
		{
			SmeSetOutput (gpibGen1, inputFreq, level1);
			SmeGateOn  (gpibGen1);
			tester->WaitmSec(15);  
			
			for(index = 0; index<=3; index++)
			{
				filter = FILTER_MAP[index];
				dighsb->Connect(slot,chan,connect,range,filter);
				tester->WaitmSec(10);
				// Start collecting ADC samples (immediate PC trigger mode):
				dighsb->Start(slot, chan, StartAdr, (N+1), DIGHSB_TRIGGER_CPU, FALSE);
				tester->WaitmSec(10);
				if(chan == 2)
				{
					dighsb->ReadWaveform(slot, chan, StartAdr, N, NULL, fArray);
				}
				else
				{
					dighsb->ReadWaveform(slot, chan, StartAdr, N, fArray, NULL);
				}
				// Read out samples from memory:
			/*	int i = 0;
				unsigned int Adr = StartAdr;
				for (Adr = StartAdr; Adr <= (StartAdr + N); Adr++)
				{
   					fArray[i] = 00; //pre fill fArray with 0
					dighsb->WriteRegister (slot, DIGHSB_DMA_ADDR_H + chanAdrOffset, ((Adr & 0x7f0000) >> 16));
					dighsb->WriteRegister (slot, DIGHSB_DMA_ADDR_L + chanAdrOffset, (Adr & 0x00ffff));
				
					dighsb->ReadRegister (slot, 0x189             + chanAdrOffset, &readDataDummy);
					dighsb->ReadRegister (slot, DIGHSB_DMA_DATA_L + chanAdrOffset, &readDataMemLow);

					value = ((float) (readDataMemLow & 0x3fff)) / 8192.0;
					if ((readDataMemLow & 0x2000) != 0) { value = value - 2.0; }
					fArray[i] = value;
					i++;
				}
			*/
				// Compute Mag FFT of the data:
 				LogdBm(N,50, fArray ,MagTemp);    //calculate dBm of an array waveForm  
				int M  = CalculateBin(N, dds_fr_freq, &inputFreq);
				if(M > (int)N/2)
				{
					M = N - M;
				}
				fund_dB[index]      = MagTemp[M];
				freqArray[index][k] = inputFreq/1e6; //MHz 
				magArray[index][k]  = fund_dB[index];

				dBArray[index][k]	= magArray[index][k] - magArray[index][0]; //normalize to first frequency array
			}	
			fprintf(fileHandle,"%6d\t%10.5f\t%10.4f\t%10.4f\t%10.4f\t%10.4f\t%10.4f\t%10.4f\t%10.4f\t%10.4f\n",k,(inputFreq/1e6),
						fund_dB[0], fund_dB[1],	fund_dB[2],fund_dB[3],
						dBArray[0][k],dBArray[1][k],dBArray[2][k],dBArray[3][k]);			
		}
			
        for(index = 0 ; index<= 3; index++)
		{
			if(index>0)
			{
				if(stopFreq >= pbFreq[index])
				{
					startIndex = 0;
					double tempFreq = pbFreq[index];
					PBIndex  = (int) (pbFreq[index]-startFreq)/stepFreq; //calculate cut off bin from cut of frequency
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
			
			fprintf(fileHandle,"\nTESTING FILTER %s\n",FILTERS[index]);
			ripple = FindRipple(startIndex, PBIndex, dBArray[index], peakArray);      //cal ripple
			fprintf(fileHandle,"\nMaxFreq(MHz)\tMinFreq(MHz)\tMaxPeak(dB)\tMinPeak(dB)\tRipple\n"); //header
			fprintf(fileHandle,"%9.4f\t%9.4f\t%8.4f\t%8.4f\t%8.4f\n",   //print to file
					freqArray[index][(int)peakArray[1]],freqArray[index][(int)peakArray[3]],peakArray[0],peakArray[2],ripple);			

			str.Format("%s%s%s", chStr, "Ripple of ",FILTERS[index], "filter"); //display to data log 
			tester->DLog(AUTONUM, str, ripple, 0, 3, U_dBm);
			
			threedBFreq =  Find_dBPoint(k, 3.0, dBArray[index], freqArray[index], threedBArray[index],peakArray);//cal 3dB point
			fprintf(fileHandle,"\n3dBFreq(MHz) = %6.3f\n",threedBFreq);  //print to file
			str.Format("%s%s%s", chStr, "3dB point Frequency of ",FILTERS[index], "filter"); //display to data log
			tester->DLog(AUTONUM, str, (threedBFreq*1e6), pbFreq[index], (pbFreq[index]+1e6), U_MHz);
		}		

	fclose(fileHandle);
	delete [] MagTemp;
	delete [] peakArray;
	for ( int i = 0;i<=3;i++ ) 
	{
		delete [] freqArray[i];
		delete [] magArray[i];
		delete [] dBArray[i];
		delete [] tempArray[i];
		delete [] threedBArray[i];
	}
		delete [] freqArray;
		delete [] magArray ;
		delete [] dBArray  ;
		delete [] tempArray;
		delete [] threedBArray;
 return testFailed;
}
//=============================================================
BOOL TOIFunction(int slot, int chan, 
					  DIGHSB_CONN_TYPE connect,
					  DIGHSB_RANGE range, DIGHSB_FILTER filter, double startFreq, 
					  double stopFreq, double stepFreq, double offsetFreq, char *fileName)
{
	BOOL testFailed	= FALSE;
    unsigned int N = (512 * 1024);
	STEPREG chanAdrOffset = 0x0;	
	STEPREG readDataMemHig = 0x0;
	STEPREG readDataMemMid = 0x0;
	STEPREG readDataMemLow = 0x0;
	STEPREG readDataDummy;
	float value;
	CString chStr;
	CString str;
	CString dStr;
	chStr = "Channel 1 ";
    double dds_fr_freq = 0.0 ;
	float *MagTemp  = new float[N/2];
    char  fileSave[40];
	//sprintf(fileSave,"%s%d%s%d",strNote,SN,"_ch",chan);
	FILE *fileHandle = openSaveFile(fileName);
	
	if (chan == 2)
	{
		chanAdrOffset = DIGHSB_DMA_ADR_OFFSET;
		chStr = "Channel 2 ";
	}
    
	if (N > ARRAY_SIZE)
	{
		// Number of samples too large!!!
		return testFailed;
	}

    // Select sampling clock:
	if (1) {
	 	dds_fr_freq = 65.536 MHz; // FR DDS sets the internal sample clock
		//dighsb->WriteRegister(slot, 0x7A, 0);  // dsp clock domain reset
		dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS, dds_fr_freq);
		dighsb->SelectClock(slot,DIGHSB_CLKSEL_DDS);
	} 
	else
	{
		dighsb->SelectClock(slot,DIGHSB_CLKSEL_EXT_SYS);  // or DIGHSB_CLKSEL_EXT_DUT
	}

	// Fill up memory with data:
	dighsb->WriteRegister(slot, DIGHSB_DMA_DATA_H + chanAdrOffset, 0);
	dighsb->WriteRegister(slot, DIGHSB_DMA_DATA_M + chanAdrOffset, 0);
	dighsb->WriteRegister(slot, DIGHSB_DMA_DATA_L + chanAdrOffset, 0x1800); // 0.75 float const

	for (unsigned int Adr = 0; Adr <= N; Adr++)
	{
   		dighsb->WriteRegister(slot, DIGHSB_DMA_ADDR_H + chanAdrOffset, ((Adr & 0x7f0000) >> 16));
		dighsb->WriteRegister(slot, DIGHSB_DMA_ADDR_L + chanAdrOffset, (Adr & 0x00ffff));
		dighsb->WriteRegister(slot, 0x189             + chanAdrOffset, 0);

	}

	//DIGHSB_RANGE	 range   = DIGHSB_RANGE_1_25V;   //gain x1
	//DIGHSB_CONN_TYPE connect = DIGHSB_CONN_COAX_USER; //DIGHSB_CONN_DUT_SE_P_A
	//DIGHSB_FILTER    filter  = DIGHSB_FILTER_40MHZ;//DIGHSB_FILTER_BYPASS;  //DIGHSB_FILTER_40MHZ, DIGHSB_FILTER_28MHZ, DIGHSB_FILTER_22MHZ,

	DigHsbSetOffsetReference(slot,chan,DIGHSB_OFFSET_DAC,0.0);
    dighsb->SetOffsetReference(slot, chan,DIGHSB_OFFSET_DAC,0.0);
	float voltP = 0.0;
	float voltM = 0.0;
	DigHsbSetCompensationDac(slot, chan, DIGHSB_COMPDAC_P, voltP);
	DigHsbSetCompensationDac(slot, chan, DIGHSB_COMPDAC_M, voltM);

	dighsb->Connect(slot,chan,connect,range,filter);
	tester->WaitmSec(20);

	// Set capture memory start address:
	unsigned int StartAdr = 0x0000;

    //source two tone fron SMIQ generator
    int gpibGen1 = 1; //gpibAddr = 15
	int gpibGen2 = 2; //gpibAddr = 11
	float level1 = 4 dBm;
	float level2 = 4 dBm; 
	double inputFreq   = 10 MHz;
	double inputFreq2  = inputFreq + 500e3; 
	int index = 0;
	bool dataSave = true;
	int k = 0;
	
	fprintf(fileHandle,"\nFreq1(MHz);\tFreq2(MHz);\tToiFreq(MHz);\tFundMagF1(dBm);\tFundMagF2(dBm);\tFundTOI(dBm)\n");
	
    for(inputFreq = startFreq; inputFreq <= stopFreq; inputFreq = inputFreq + stepFreq)
	{
		inputFreq2  = inputFreq + offsetFreq;
		TwoToneSource(gpibGen1, gpibGen2, level1, inputFreq, level2, inputFreq2);
        tester->WaitmSec(100);  
		// Start collecting ADC samples (immediate PC trigger mode):
		dighsb->Start(slot, chan, StartAdr, (N+1), DIGHSB_TRIGGER_CPU, FALSE);
		tester->WaitmSec(10);

		// Read out samples from memory:
		int i = 0;
		for (unsigned int Adr = StartAdr; Adr <= (StartAdr + N); Adr++)
		{
   			fArray[i] = 00; //pre fill fArray with 0
			dighsb->WriteRegister (slot, DIGHSB_DMA_ADDR_H + chanAdrOffset, ((Adr & 0x7f0000) >> 16));
			dighsb->WriteRegister (slot, DIGHSB_DMA_ADDR_L + chanAdrOffset, (Adr & 0x00ffff));
			
			dighsb->ReadRegister (slot, 0x189             + chanAdrOffset, &readDataDummy);
			dighsb->ReadRegister (slot, DIGHSB_DMA_DATA_L + chanAdrOffset, &readDataMemLow);

			value = ((float) (readDataMemLow & 0x3fff)) / 8192.0;
			if ((readDataMemLow & 0x2000) != 0) { value = value - 2.0; }
			fArray[i] = value;
			i++;
		}

		// Compute Mag FFT of the data:

 		LogdBm(N,50, fArray ,MagTemp);    //calculate dBm of an array waveForm  

		int M  = CalculateBin(N, dds_fr_freq, &inputFreq);
		if(M > (int)N/2)
		{
			M = N - M;
		}
		int M2 = CalculateBin(N, dds_fr_freq, &inputFreq2);
		if(M2 > (int)N/2)
		{
			M2 = N - M2;
		}

		double ToiFreq = (2*inputFreq2 - inputFreq);  //calculate TOI frequency
		float toi_dB = ThidrOrderIntercept_dBm(N, M, M2, dds_fr_freq, MagTemp) ; //calculate TOI power
		tester->WaitmSec(10);
		fprintf(fileHandle,"%10.5f;\t%10.5f;\t%10.5f;\t%10.3f;\t%10.3f;\t%10.3f\n",(inputFreq/1e6),(inputFreq2/1e6),(ToiFreq/1e6),MagTemp[M],MagTemp[M2],toi_dB);
		
		if (dataSave)  //print all bin tone to the file so can use this data to analyze 
		{
			sprintf(fileSave,"%s%6.3f",fileName,(inputFreq/1e6));
			FILE *fileHandle1 = openSaveFile(fileName);
			fprintf(fileHandle1,"\nBin;\tFundMagF1(dBm)\n");
			for(k = 0; k <(int)N/2; k++) 
			{
				fprintf(fileHandle1,"%i;\t%5.2f\n",k,MagTemp[k]);
			
			}
		fclose(fileHandle1);
		}
	}
	

	fclose(fileHandle);
	delete [] MagTemp;
	return testFailed;
}

