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


extern "C" TESTAPP_API void SweptSamplingClock() 
{   // 
//{ TestScape Parameters Auto Generated
//} TestScape Parameters

// Start writing your test function here.
	CString chStr;
	CString str;
	CString dStr;
	dStr  = "Single Read";

	int awgSlot = tester->GetModeVarInt("SLOT");
	int awgChan = tester->GetParmInt("CHANNEL");

 
	if (awgChan == 1) 
	{
		chStr = "Channel 1 ";		
	} 
	
	else if (awgChan == 2) 
	{
		chStr = "Channel 2 ";
	}

	float offSetVolt = 0.0;

	AWGHSB_OFFSET_TYPE offSetType = AWGHSB_OFFSET_GND;
	awghsb->SetOffsetReference(awgSlot, awgChan, offSetType, offSetVolt);
	
	AWGHSB_CONN_TYPE awgConnection = AWGHSB_CONN_DUT_DIFF_A;
	AWGHSB_FILTER    awgFilter	   = AWGHSB_FILTER_50MHZ; //_70MHZ _100MHZ AWGHSB_FILTER_BYPASS;
	double awgRange				   = 1.0;
	awghsb->Connect(awgSlot, awgChan, awgConnection, awgRange, awgFilter);

	double samplingFreq = 25e6;  //64*1024*1000; 
	awghsb->SetClock(awgSlot, AWGHSB_CLKSEL_DDS, samplingFreq);
	AwgHsbSet10MHzClock(awgSlot,AWGHSB_INT_10MHZ);
  //AwgHsbSet10MHzClock(awgSlot,AWGHSB_EXT_10MHZ);
	float startSampFreq = 75e6;
	float stopSampFreq  = 200e6;
	float stepSampFreq  = 500e3;
    int i;
	int   size       = 1;
	ULONG startAddr	 = 0;
	USHORT loopCount = 0;
	int numCycles	 = 303;
	ULONG numPoints  = 64*1024; //64K

	float freqSet[] = 
{
  192.0e6,    
  203.9249e6,    
  204.47232e6,    
  204.27332e6,    
  204.8e6    
};       

	ULONG NSet[] = 
{
  92*1024,    
  1150,    
  52*1024,    
  2110,    
  50*1024    
};      

	int MSet[] = 
{
  243,    
  11,    
  625,    
 31,    
 1875    
};      

 for ( i = 0 ; i < 4 ; i++ )
 {
	float *waveform	= new float[NSet[i]];
	//float *waveform	= new float[numPoints];  
	//CreateSineWave(numPoints, numCycles, 0.8, 0.0, 0.0, waveform);
	CosineGen (NSet[i], MSet[i], 1.0, -90.0, waveform);
	//CosineGen (numPoints, numCycles, 1.0, -90.0, waveform);
	if(awgChan == 2)
	{
		//awghsb->LoadWaveform(awgSlot, awgChan, startAddr, numPoints, NULL,waveform);
		awghsb->LoadWaveform(awgSlot, awgChan, startAddr, NSet[i] , NULL,waveform);
	}
	else
	{
		//awghsb->LoadWaveform(awgSlot, awgChan, startAddr, numPoints , waveform, NULL);
		//awghsb->LoadWaveform(awgSlot, awgChan, startAddr, NSet[i] , waveform, NULL); 
		awghsb->LoadWaveform(awgSlot, awgChan, startAddr, NSet[i], 0, waveform);   //rer 5/16/07
	}
	
	//float *MagTemp  = new float[numPoints/2];
//	LogdBm(numPoints,50, waveform ,MagTemp);
//	delete(MagTemp);
	float *MagTemp  = new float[NSet[i]/2];
	LogdBm(NSet[i],50, waveform ,MagTemp);
	delete(MagTemp);

	AWGHSB_TRIGGER trigger = AWGHSB_TRIGGER_CPU; 
	for(samplingFreq = startSampFreq; samplingFreq<=stopSampFreq; samplingFreq = samplingFreq + stepSampFreq)
	{
		//awghsb->SetClock(awgSlot, AWGHSB_CLKSEL_DDS, freqSet[i]);
    awghsb->SetClock(awgSlot, AWGHSB_CLKSEL_DDS, samplingFreq);
		//awghsb->Start(awgSlot, awgChan, startAddr, NSet[i], loopCount, trigger);
		
		//float Ftone = ((float) numCycles) * samplingFreq / ((float)numPoints ); // in kHz
		//float Ftone = ((float) MSet[i]) * freqSet[i] / ((float)NSet[i] ); // in kHz
		tester->WaitmSec(500);
		awghsb->Stop(awgSlot, awgChan);
	}
	delete(waveform);
}
}
	/*These API do not work properly
	//awghsb->Connect(awgSlot,awgChan,AWGHSB_CONN_COAX_USER); //connect to user coax   path 
	//awghsb->Connect(awgSlot,awgChan,AWGHSB_CONN_COAX_SYS);  //or connect to sys coax path
	//awghsb->Connect(awgSlot,awgChan,AWGHSB_CONN_COAX_CAL);  //or connect to cal coax path
    */
/*   
	//awghsb->WriteRegister(awgSlot, 0xA5, 0x4);// AWGHSB_CONN_COAX_CAL
	awghsb->Connect(awgSlot, awgChan,AWGHSB_CONN_DUT_DIFF_A);
	awghsb->SetFilter(awgSlot, awgChan, AWGHSB_FILTER_BYPASS);  //AWGHSB_FILTER_50MHZ);    
   //awghsb->SetFilter(awgSlot, awgChan, AWGHSB_FILTER_70MHZ);   
   awghsb->SetFilter(awgSlot, awgChan, AWGHSB_FILTER_100MHZ);
   //awghsb->SetFilter(awgSlot, awgChan, AWGHSB_FILTER_BYPASS);

	//calcuate Attenuation
	AWGHSB_ATTENUATION_TYPE attenuatorIn = AWGHSB_ATTEN_0DB;
	AWGHSB_ATTENUATION_TYPE attenuatorOut = AWGHSB_ATTEN_0DB;
	float attenuation = 20*log10(peakOutputVoltage/5.0);
	float gainDacAtten = 0.0;
	if ( attenuation < -18)
	{
		AWGHSB_ATTENUATION_TYPE attenuatorIn = AWGHSB_ATTEN_9DB;
		AWGHSB_ATTENUATION_TYPE attenuatorOut = AWGHSB_ATTEN_9DB;
		gainDacAtten = attenuation + 18.0;
	}
	else if ( attenuation < -15)
	{
		AWGHSB_ATTENUATION_TYPE attenuatorIn = AWGHSB_ATTEN_9DB;
		AWGHSB_ATTENUATION_TYPE attenuatorOut = AWGHSB_ATTEN_6DB;
		gainDacAtten = attenuation + 15.0;
	}
	else if ( attenuation < -12)
	{
		AWGHSB_ATTENUATION_TYPE attenuatorIn = AWGHSB_ATTEN_9DB;
		AWGHSB_ATTENUATION_TYPE attenuatorOut = AWGHSB_ATTEN_3DB;
		gainDacAtten = attenuation + 12.0;
	}	
	else if ( attenuation < -9)
	{
		AWGHSB_ATTENUATION_TYPE attenuatorIn = AWGHSB_ATTEN_9DB;
		AWGHSB_ATTENUATION_TYPE attenuatorOut = AWGHSB_ATTEN_0DB;
		gainDacAtten = attenuation + 9.0;
	}
	
	else if ( attenuation < -6)
	{
		AWGHSB_ATTENUATION_TYPE attenuatorIn = AWGHSB_ATTEN_6DB;
		AWGHSB_ATTENUATION_TYPE attenuatorOut = AWGHSB_ATTEN_0DB;
		gainDacAtten = attenuation + 6.0;
	}
	
	else if ( attenuation < -3)
	{
		AWGHSB_ATTENUATION_TYPE attenuatorIn = AWGHSB_ATTEN_3DB;
		AWGHSB_ATTENUATION_TYPE attenuatorOut = AWGHSB_ATTEN_0DB;
		gainDacAtten = attenuation + 3.0;
	}	
	else 
	{
		AWGHSB_ATTENUATION_TYPE attenuatorIn = AWGHSB_ATTEN_0DB;
		AWGHSB_ATTENUATION_TYPE attenuatorOut = AWGHSB_ATTEN_0DB;
		gainDacAtten = attenuation + 0.0;
	}

	AwgHsbSetAttenuation(awgSlot, awgChan, AWGHSB_ATTEN_IN, attenuatorIn);	
	AwgHsbSetAttenuation(awgSlot, awgChan, AWGHSB_ATTEN_OUT, attenuatorOut);
	AwgHsbSetAttenuation(awgSlot, awgChan, AWGHSB_ATTEN_USER, attenuatorOut);
	AwgHsbSetAttenuation(awgSlot, awgChan, AWGHSB_ATTEN_SYS, attenuatorOut); 

	awghsb->WriteRegister(awgSlot, 0xA3 + addressOffset,  0x24); //0dB Atten
	awghsb->WriteRegister(awgSlot, 0xA2 + addressOffset,  0x24); //0dB Atten
	
	compRelay = 0x05; //connect compDac to input of opAmp
	awghsb->WriteRegister(awgSlot, AWGHSB_COMP_SEL_RLY + addressOffset,  compRelay);
	
	AwgHsbSetCompensationDac (awgSlot, awgChan, AWGHSB_COMPDAC_P, peakOutputVoltage); //set POS comp dac to volts
	AwgHsbSetCompensationDac (awgSlot, awgChan, AWGHSB_COMPDAC_N, peakOutputVoltage); //set NEG comp dac to volts

    awghsb->SetOffsetReference(awgSlot,awgChan,AWGHSB_OFFSET_DAC,0.0); //set offset DAC
	AwgHsbSetOffsetDac(awgSlot, awgChan,  voltOffsetDac);

	awghsb->Connect(awgSlot, awgChan,AWGHSB_CONN_DUT_SE_P_A);          //connect to DUT

	//awghsb->WriteRegister(awgSlot, AWGHSB_COMP_SEL_RLY + addressOffset,  0x25);
	awghsb->WriteRegister(awgSlot, AWGHSB_COMP_SEL_RLY + addressOffset,  0x05); //connect comp dac to opamp
	
	// Calculate DAC gain:	
	int fsGain = 975;
	short dacCode = (short) (fsGain * pow(10.0,gainDacAtten/20.0)+ 0.5);

	AwgHsbDacRegWrite( awgSlot, awgChan, dacCode & 0xFF,        AWGHSB_DAC_IDAC1);  //setup gain register for I dac
	AwgHsbDacRegWrite( awgSlot, awgChan, (dacCode >> 8 ) & 0x3, AWGHSB_DAC_IDAC2 ); //setup gain register for I dac 

	AwgHsbDacRegWrite( awgSlot, awgChan, dacCode & 0xFF,        AWGHSB_DAC_QDAC1);  //setup gain register for Q dac
	AwgHsbDacRegWrite( awgSlot, awgChan, (dacCode >> 8 ) & 0x3, AWGHSB_DAC_QDAC2 ); //setup gain register for Q dac 

	// Set static force value register:
	unsigned short dataLow = 0x8000;
	unsigned short dataMid = 0x0000;
	unsigned short dataHi  = 0x7FFF;
	AwgHsbSetForceDacBits(awgSlot, awgChan, dataLow);
	AwgHsbSetForceDacBits(awgSlot, awgChan, dataMid);
	AwgHsbSetForceDacBits(awgSlot, awgChan, dataHi);

    //
	// Write patterns to memory:
	//

	short DataArray[0x20000]; // 128k samples
	short WriteValue; 
	STEPREG WriteData;
	unsigned int i = 0;

	// Select mem to bif flow
	awghsb->WriteRegister(awgSlot, 0x18f + chanAdrOffset,  0); 

    // Clear high and middle data words (unused):
	awghsb->WriteRegister(awgSlot,DIGHSB_MEM_DATA_H + chanAdrOffset, 0);
    awghsb->WriteRegister(awgSlot,DIGHSB_MEM_DATA_M + chanAdrOffset, 0);

	//
    // Staircase wave (N=32):
	//
	awghsb->WriteRegister(awgSlot,DIGHSB_MEM_ADDR_L + chanAdrOffset, 0x0000);
	awghsb->WriteRegister(awgSlot,DIGHSB_MEM_ADDR_H + chanAdrOffset, 0x00);

	for(i = 0; i<0x20; i++)
	{
		if (i == 0) {
			WriteValue = 0x6000;
		} else {
			WriteValue = 0x0000;
		}
		WriteData = ((STEPREG) WriteValue);
		DataArray[i] = WriteValue;

		awghsb->WriteRegister(awgSlot,DIGHSB_MEM_DATA_L + chanAdrOffset, WriteData);
		awghsb->WriteRegister(awgSlot, 0x189            + chanAdrOffset, 0);
	}

    //
    // Square wave (N=128k):
	//
	awghsb->WriteRegister(awgSlot,DIGHSB_MEM_ADDR_L + chanAdrOffset, 0x0000);
	awghsb->WriteRegister(awgSlot,DIGHSB_MEM_ADDR_H + chanAdrOffset, 0x10);

	for(i = 0; i<0x20000; i++)
	{
		if (i <= 0x0ffff) {
			WriteValue = 0x7fff;  // most positive short 
		} else {
			WriteValue = 0x8000;  // most negative short
		}
		WriteData = ((STEPREG) WriteValue);
		DataArray[i] = WriteValue;

		awghsb->WriteRegister(awgSlot,DIGHSB_MEM_DATA_L + chanAdrOffset, WriteData);
		awghsb->WriteRegister(awgSlot, 0x189            + chanAdrOffset, 0);
	}

	//
    // Triangular wave (N=128k):
	//
	awghsb->WriteRegister(awgSlot,DIGHSB_MEM_ADDR_L + chanAdrOffset, 0x0000);
	awghsb->WriteRegister(awgSlot,DIGHSB_MEM_ADDR_H + chanAdrOffset, 0x20);

	for(i = 0; i<0x20000; i++)
	{
		if (i <= 0x7fff) {
			WriteValue = (short) (0x8000 + i); 
		} else if (i <= 0xffff) {
			WriteValue = (short) (i - 0x8000);
		} else if (i <= 0x17fff) {
			WriteValue = (short) (0x17fff - i);
		} else {
			WriteValue = (short) (0x27fff - i);
		}
		WriteData = ((STEPREG) WriteValue);
		DataArray[i] = WriteValue;

		awghsb->WriteRegister(awgSlot,DIGHSB_MEM_DATA_L + chanAdrOffset, WriteData);
		awghsb->WriteRegister(awgSlot, 0x189            + chanAdrOffset, 0);
	}

    //
	// Sinusoidal wave (N=128k):
    //
	awghsb->WriteRegister(awgSlot,DIGHSB_MEM_ADDR_L + chanAdrOffset, 0x0000);
	awghsb->WriteRegister(awgSlot,DIGHSB_MEM_ADDR_H + chanAdrOffset, 0x30);

	double twopi = 8 * atan(1.0);
	for(i = 0; i<0x20000; i++)
	{
		WriteValue = (short) (0x7fff * sin (twopi * (((double) i) / 0x20000)));
		WriteData = ((STEPREG) WriteValue);
		DataArray[i] = WriteValue;

		awghsb->WriteRegister(awgSlot,DIGHSB_MEM_DATA_L + chanAdrOffset, WriteData);
		awghsb->WriteRegister(awgSlot, 0x189            + chanAdrOffset, 0);
	}

    // Read back wave data:
	awghsb->WriteRegister(awgSlot,DIGHSB_MEM_ADDR_L + chanAdrOffset, 0x0000);
	awghsb->WriteRegister(awgSlot,DIGHSB_MEM_ADDR_H + chanAdrOffset, 0x10); // N=128k square
	awghsb->WriteRegister(awgSlot,DIGHSB_MEM_ADDR_H + chanAdrOffset, 0x20); // N=128k triangle
	awghsb->WriteRegister(awgSlot,DIGHSB_MEM_ADDR_H + chanAdrOffset, 0x30); // N=128k sine
	awghsb->WriteRegister(awgSlot,DIGHSB_MEM_ADDR_H + chanAdrOffset, 0x00); // N=32 staircase

	for(i = 0; i<0x20000; i++)
	{
		awghsb->ReadRegister(awgSlot, 0x189             + chanAdrOffset, &readDataDummy);
		awghsb->ReadRegister(awgSlot, AWGHSB_MEM_DATA_L + chanAdrOffset, &readDataMemLow);
		DataArray[i] = ((short) readDataMemLow);
	}
*/
/*	
  // Sourcing ...
	//

  // set starting address:
	awghsb->WriteRegister(awgSlot,DIGHSB_MEM_ADDR_L + chanAdrOffset, 0x0000);
	awghsb->WriteRegister(awgSlot,DIGHSB_MEM_ADDR_H + chanAdrOffset, 0x10); // N=128k square
	awghsb->WriteRegister(awgSlot,DIGHSB_MEM_ADDR_H + chanAdrOffset, 0x20); // N=128k triangle
	awghsb->WriteRegister(awgSlot,DIGHSB_MEM_ADDR_H + chanAdrOffset, 0x30); // N=128k sine
	awghsb->WriteRegister(awgSlot,DIGHSB_MEM_ADDR_H + chanAdrOffset, 0x00); // N=32 staircase

    // set length:
	awghsb->WriteRegister(awgSlot,0x184 + chanAdrOffset, 0x0002);  // 128k samples
	awghsb->WriteRegister(awgSlot,0x185 + chanAdrOffset, 0x0000);
    
    // set the sample frequency:
	sample_freq = 131.072 MHz;
	awghsb->SetClock(awgSlot, AWGHSB_CLKSEL_DDS, sample_freq);

	// select mem to dsp flow:
	awghsb->WriteRegister(awgSlot, 0x18f + chanAdrOffset, 1); 

    // arm the Awg:
	awghsb->WriteRegister(awgSlot, 0x18A + chanAdrOffset, 0);

	// wait for awg to arm:
	do {
		awghsb->ReadRegister(awgSlot, 0x180 + chanAdrOffset, &readData);
	} while ((readData & 0x00ff) != 0x53);

    // start the sourcing:
    awghsb->WriteRegister(awgSlot, 0x10A + chanAdrOffset, 0);

	tester->WaitmSec(100);

	// stop the sourcing:
    awghsb->WriteRegister(awgSlot, 0x10B + chanAdrOffset, 0);	

}*/



