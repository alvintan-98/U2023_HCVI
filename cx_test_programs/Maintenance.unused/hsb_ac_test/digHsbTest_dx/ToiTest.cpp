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




extern "C" TESTAPP_API void ToiTest() 
{
	int SN = tester->GetModeVarInt("SERIAL_NUMBER");
    CString strNote = tester->GetModeVarString("NOTE");
	//int slot = tester->GetModeVarInt("SLOT");
	//int slot = tester->GetParmInt("SLOT");
	int slot = GetSlotNumber();
	//if ( !(slot && g_initialized) )
    //return;
	int chan = tester->GetParmInt("CHANNEL");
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
    char  fileSave[15];
	sprintf(fileSave,"%s%d%s%d",strNote,SN,"_ch",chan);
	FILE *fileHandle = openSaveFile(fileSave);
	fprintf(fileHandle,"\nFreq1(MHz);\tFreq2(MHz);\tToiFreq(MHz);\tFundMagF1(dBm);\tFundMagF2(dBm);\tFundTOI(dBm)\n");

	if (chan == 2)
	{
		chanAdrOffset = DIGHSB_DMA_ADR_OFFSET;
		chStr = "Channel 2 ";
	}
    
	if (N > ARRAY_SIZE)
	{
		// Number of samples too large!!!
		return;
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

	DIGHSB_RANGE	 range   = DIGHSB_RANGE_1_25V;   //gain x1
	DIGHSB_CONN_TYPE connect = DIGHSB_CONN_COAX_USER; //DIGHSB_CONN_DUT_SE_P_A
	DIGHSB_FILTER    filter  = DIGHSB_FILTER_40MHZ;//DIGHSB_FILTER_BYPASS;  //DIGHSB_FILTER_40MHZ, DIGHSB_FILTER_28MHZ, DIGHSB_FILTER_22MHZ,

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
	float level1 = 3 dBm;
	float level2 = 3 dBm; 
	double inputFreq   = 10 MHz;
	double inputFreq2  = inputFreq + 500e3; 

    for(inputFreq = 10e6; inputFreq <= 20e6; inputFreq = inputFreq + 1e6)
	{
		inputFreq2  = inputFreq + 500e3;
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
		int M2 = CalculateBin(N, dds_fr_freq, &inputFreq2);
	    		
		double ToiFreq = (2*inputFreq2 - inputFreq);  //calculate TOI frequency
		float toi_dB = ThidrOrderIntercept_dBm(N, M, M2, dds_fr_freq, MagTemp) ; //calculate TOI power
		tester->WaitmSec(10);
		fprintf(fileHandle,"%10.5f;\t%10.5f;\t%10.5f;\t%10.3f;\t%10.3f;\t%10.3f\n",(inputFreq/1e6),(inputFreq2/1e6),(ToiFreq/1e6),MagTemp[M],MagTemp[M2],toi_dB);
	}

	fclose(fileHandle);
	delete [] MagTemp;
}
