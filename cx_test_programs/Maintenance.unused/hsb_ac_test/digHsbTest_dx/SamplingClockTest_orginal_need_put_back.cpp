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




extern "C" TESTAPP_API void SamplingClockTest() 
{
	int SN = tester->GetModeVarInt("SERIAL_NUMBER");
    CString strNote = tester->GetModeVarString("NOTE");
	CString strName = tester->GetParmString("TESTNAME");

	int slot = tester->GetModeVarInt("SLOT");//get slot from Mode Variable
	//int slot = tester->GetParmInt("SLOT");
	//int slot = GetSlotNumber();
	//if ( !(slot && g_initialized) )
    //return;
	int chan = tester->GetParmInt("CHANNEL");

    unsigned int N = (16 * 1024);
	STEPREG chanAdrOffset = 0x0;	
	STEPREG readDataMemHig = 0x0;
	STEPREG readDataMemMid = 0x0;
	STEPREG readDataMemLow = 0x0;
	STEPREG readDataDummy = 0x0;
	STEPREG readData  = 0x0;
	STEPREG readData1 = 0x0;
	STEPREG readData2 = 0x0;

	float value;
	CString chStr;
	CString str;
	CString dStr;
	chStr = "Channel 1 ";
    double sampleFreq = 0.0 ;
	float *MagTemp  = new float[N/2];
	unsigned int StartAdr = 0x0000; // Set capture memory start address
	bool  dataSave	  = true;
	char  fileSave[30];

	sprintf(fileSave,"%s%d%s%s%d",strNote,SN,strName,"_ch",chan);
	FILE *fileHandle = openSaveFile(fileSave);
	fprintf(fileHandle,"\nSampleFreq(MHz)\t\tToneFreq2(MHz)\tFundMag(dBm)\tClkDIV\tVcoDIV\tVCOFreq(MHz)\n");


	if (chan == 2)
	{
		chanAdrOffset = DIGHSB_MEM_ADR_OFFSET;
		chStr = "Channel 2 ";
	}
    
	if (N > ARRAY_SIZE)
	{
		// Number of samples too large!!!
		return;
	}

    // Select sampling clock:
	if (1) {
	 	sampleFreq = 51e6; // FR DDS sets the internal sample clock
		//dighsb->WriteRegister(slot, 0x7A, 0);  // dsp clock domain reset
		dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS, sampleFreq);
		dighsb->SelectClock(slot,DIGHSB_CLKSEL_DDS);
	} 
	else
	{
		dighsb->SelectClock(slot,DIGHSB_CLKSEL_EXT_SYS);  // or DIGHSB_CLKSEL_EXT_DUT
	}
   // UINT clkDivider = 1; 
	//int vcoDivider = 8;
	//DigHsbSetClkDividers(slot, vcoDivider, clkDivider); 
	// Fill up memory with data:
	dighsb->WriteRegister(slot, DIGHSB_MEM_DATA_H + chanAdrOffset, 0);
	dighsb->WriteRegister(slot, DIGHSB_MEM_DATA_M + chanAdrOffset, 0);
	dighsb->WriteRegister(slot, DIGHSB_MEM_DATA_L + chanAdrOffset, 0xffff); // 0.25 float const

	for (unsigned int Adr = 0; Adr <= N; Adr++)
	{
   		dighsb->WriteRegister(slot, DIGHSB_MEM_ADDR_H + chanAdrOffset, ((Adr & 0x7f0000) >> 16));
		dighsb->WriteRegister(slot, DIGHSB_MEM_ADDR_L + chanAdrOffset, (Adr & 0x00ffff));
		dighsb->WriteRegister(slot, 0x189             + chanAdrOffset, 0);

	}

	int i = 0;
	for (unsigned int Adr = StartAdr; Adr <= (StartAdr + N); Adr++)
	{
   		fArray[i] = 00; //pre fill fArray with 0
		dighsb->WriteRegister (slot, DIGHSB_MEM_ADDR_H + chanAdrOffset, ((Adr & 0x7f0000) >> 16));
		dighsb->WriteRegister (slot, DIGHSB_MEM_ADDR_L + chanAdrOffset, (Adr & 0x00ffff));
		
		dighsb->ReadRegister (slot, 0x189             + chanAdrOffset, &readDataDummy);
		dighsb->ReadRegister (slot, DIGHSB_MEM_DATA_L + chanAdrOffset, &readDataMemLow);

		value = ((float) (readDataMemLow & 0x3fff)) / 8192.0;
		if ((readDataMemLow & 0x2000) != 0) { value = value - 2.0; }
		fArray[i] = value;
		i++;
	}

	DIGHSB_RANGE	 range   = DIGHSB_RANGE_1_25V;   //gain x1
	DIGHSB_CONN_TYPE connect = DIGHSB_CONN_COAX_USER;
	DIGHSB_FILTER    filter  = DIGHSB_FILTER_BYPASS;//DIGHSB_FILTER_22MHZ;//DIGHSB_FILTER_BYPASS;  //DIGHSB_FILTER_40MHZ, DIGHSB_FILTER_28MHZ, DIGHSB_FILTER_22MHZ,

	DigHsbSetOffsetReference(slot,chan,DIGHSB_OFFSET_DAC,0.0);
    dighsb->SetOffsetReference(slot, chan,DIGHSB_OFFSET_DAC,0.0);
	float voltP = 0.0;
	float voltM = 0.0;
	DigHsbSetCompensationDac(slot, chan, DIGHSB_COMPDAC_P, voltP);
	DigHsbSetCompensationDac(slot, chan, DIGHSB_COMPDAC_M, voltM);

	dighsb->Connect(slot,chan,connect,range,filter);
	tester->WaitmSec(20);

	double ddsFreq = 12.7500e6;
    DigHsbDdsSetFrequency(slot,DIGHSB_FREQ_DDS,ddsFreq);	//add to debug Pll lock

	for(int clkIndex= 0; clkIndex<100 ; clkIndex++) //(200 for 150MHz)
	{	
		//dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS, 95e6);
		//tester->WaitmSec(10);

		dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS, sampleFreq);
		tester->WaitmSec(10);
	    //dighsb->WriteRegister(slot, 0x7a, 0); // DSP reset
	    //tester->WaitmSec(10);	
		// Fill up memory with data:
		dighsb->WriteRegister(slot, DIGHSB_MEM_DATA_H + chanAdrOffset, 0);
		dighsb->WriteRegister(slot, DIGHSB_MEM_DATA_M + chanAdrOffset, 0);
		dighsb->WriteRegister(slot, DIGHSB_MEM_DATA_L + chanAdrOffset, 0x1800); 

		for (unsigned int Adr = 0; Adr <= N/4; Adr++)
		{
   			dighsb->WriteRegister(slot, DIGHSB_MEM_ADDR_H + chanAdrOffset, ((Adr & 0x7f0000) >> 16));
			dighsb->WriteRegister(slot, DIGHSB_MEM_ADDR_L + chanAdrOffset, (Adr & 0x00ffff));
			dighsb->WriteRegister(slot, 0x189             + chanAdrOffset, 0x0);

		}

		// Start collecting ADC samples (immediate PC trigger mode):
		dighsb->Start(slot, chan, StartAdr, N, DIGHSB_TRIGGER_CPU, FALSE);
		tester->WaitmSec(10);

		// Read out samples from memory:
		int i = 0;
		for (unsigned int Adr = StartAdr; Adr <= (StartAdr + N); Adr++)
		{
   			fArray[i] = 00; //pre fill fArray with 0
			dighsb->WriteRegister (slot, DIGHSB_MEM_ADDR_H + chanAdrOffset, ((Adr & 0x7f0000) >> 16));
			dighsb->WriteRegister (slot, DIGHSB_MEM_ADDR_L + chanAdrOffset, (Adr & 0x00ffff));
			
			dighsb->ReadRegister (slot, 0x189             + chanAdrOffset, &readDataDummy);
			dighsb->ReadRegister (slot, DIGHSB_MEM_DATA_L + chanAdrOffset, &readDataMemLow);

			value = ((float) (readDataMemLow & 0x3fff)) / 8192.0;
			if ((readDataMemLow & 0x2000) != 0) { value = value - 2.0; }
			fArray[i] = value;
			i++;
		}
	/*	// Read out samples from memory using driver
		if(chan == 2)
		{
			dighsb->ReadWaveform(slot, chan, StartAdr, N, NULL, fArray);
		}
		else
		{
			dighsb->ReadWaveform(slot, chan, StartAdr, N, fArray, NULL);
		}
*/
		dighsb->ReadRegister(slot,DIGHSB_CLK_DIV, &readData);  //read back DIV data reg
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
   		LogdBm(N,50, fArray ,MagTemp);
		
		double inputFreq   = (sampleFreq *clkDIV / 16.0);
		int M  = CalculateBin(N, sampleFreq, &inputFreq);
		double fundPower = MagTemp[M];

		fprintf(fileHandle,"%10.5f\t\t%10.5f\t%10.5f\t%2.0f\t%2.0f\t%10.5f\n",(sampleFreq/1e6),(inputFreq/1e6),fundPower, clkDIV, vcoDIV, (VCOFreq/1e6));
		str.Format("%s%s%4.1f%s", chStr, "fundamental Power at ", (sampleFreq/1e6), " MHz");
		tester->DLog(AUTONUM, str, fundPower, -4, +4, U_dBm);
		sampleFreq = sampleFreq + 500e3;
		
	}
    tester->WaitmSec(10);
	delete [] MagTemp;
	fclose(fileHandle);
}
