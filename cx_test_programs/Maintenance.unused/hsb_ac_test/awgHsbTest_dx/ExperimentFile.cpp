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


extern "C" TESTAPP_API void ExperimentFile() 
{   // 
//{ TestScape Parameters Auto Generated
//} TestScape Parameters

// Start writing your test function here.
	CString chStr;
	CString str;
	CString dStr;
	dStr  = "Single Read";

	int awgSlot = GetSlotNumber(AWGHSB);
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

	
	//AwgSourceWaveArrayToDig (awgSlot, awgChan, awgConnect, awgRange, awgFilter, awgN, awgFs, ftArray, mArray, 
	//								digSlot, digChan, digConnect, digRange, digFilter, digN, digFs,  Ampl, sizeArray);

	int gpibAddr = 18; 
	double span  = 100.0e3; //100KHz
	char spectrumName[255] = "Hewlett-Packard, E4401B, US39440473, A.05.00";//"E4401B";
	double measLevel[120];
	Spectrum_analyzer_inventory(gpibAddr, spectrumName);
	tester->WaitmSec(50);
	Set_spectrum_analyzer_freq_span (gpibAddr, span);
	//-----------------------------------------------------
	char buff[64];
	char readStr[64];
	gpibAddr = 16;
	double dvmValue = 0.0;
	char equipmentName[8] = "HP3458A";
	bool devStatus = hp3458a_inventory(gpibAddr, equipmentName);
	hp3458a_reset(gpibAddr,0);
	hp3458a_preset(gpibAddr,0);
	hp3458a_set_to_measure_DC(gpibAddr);

//======================================================
	AWGHSB_CONN_TYPE awgConnection = AWGHSB_CONN_DUT_SE_P_B;//AWGHSB_CONN_COAX_USER;//AWGHSB_CONN_DUT_SE_P_B //AWGHSB_CONN_DUT_DIFF_B;//////AWGHSB_CONN_COAX_CAL//AAWGHSB_CONN_DUT_DIFF_A;
	AWGHSB_FILTER    awgFilter	   = AWGHSB_FILTER_70MHZ;////BYPASS;//100MHZ; //BYPASS;//100MHZ; //50MHZ; //100MHZ ;//_70MHZ _BYPASS
	double awgRange				   = 2.5;//1.25;//3.5;//5.0;//2.5;//1.69; //
	awghsb->Connect(awgSlot, awgChan, awgConnection, awgRange, awgFilter);

    AWGHSB_OFFSET_TYPE offSetType = AWGHSB_OFFSET_GND;//AWGHSB_OFFSET_DAC;//
	//offSetVolt = 5.0;
  //awghsb->SetOffsetReference(awgSlot, awgChan, offSetType, offSetVolt);
	offSetVolt = 0.0;
    awghsb->SetOffsetReference(awgSlot, awgChan, offSetType, offSetVolt);
	
	//setup comp Dac manually
	const NUM_STEPS_COMP = 2; // 1-65536
	int bitStepSize = 65536 / NUM_STEPS_COMP;
	int compDacCodeArr[NUM_STEPS_COMP];
	double compDacMeasure[NUM_STEPS_COMP];
	int compDacCode = 0;

	float compDacForce[NUM_STEPS_COMP];
	float compDacSetting = -5.0;
	float stepSizeVolts = 10 / NUM_STEPS_COMP;
	int step = 1;
	compDacForce[step] = 5;//-5.0 + (stepSizeVolts * step);
	//AwgHsbSetCompensationDac (awgSlot, awgChan, AWGHSB_COMPDAC_P, compDacForce[step]);
	//AwgHsbSetCompensationDac (awgSlot, awgChan, AWGHSB_COMPDAC_N, compDacForce[step]);
/*
	unsigned short dataLow = 0x8000;
	unsigned short dataMid = 0x0000;
	unsigned short dataHi  = 0x7FFF;
	//program volts on main DAC
	AwgHsbSetForceDacBits(awgSlot, awgChan, dataLow);
	AwgHsbSetForceDacBits(awgSlot, awgChan, dataMid);
	AwgHsbSetForceDacBits(awgSlot, awgChan, dataHi);
	AwgHsbSetForceDacBits(awgSlot, awgChan, dataLow);
*/
    //========End of set comp Dac=============================
	int binResolution = tester->GetParmInt("BIN_RESOLUTION");//300;
	double samplingFreq = 245.760e6; //122.88e6; //131.072e6;//245.76e6;  //64*1024*1000; 
	awghsb->SetClock(awgSlot, AWGHSB_CLKSEL_DDS, samplingFreq);
	//AwgHsbSet10MHzClock(awgSlot,AWGHSB_INT_10MHZ);
  //AwgHsbSet10MHzClock(awgSlot,AWGHSB_EXT_10MHZ);
	float startSampFreq = 75e6;
	float stopSampFreq  = 250e6;
	float stepSampFreq  = 500e3;
    int i;
	int   size       = 1;
	ULONG startAddr	 = 0;
	int awgLoop		 = 1;
	USHORT loopCount = 1;
	bool trigger     = false;
	int numCycles	 = 5001; //6003;
	ULONG numPoints  = 245760;//122880; //131.072e3;//64*1024; //64K
	ULONG awgN       = numPoints ;
	awgN = (int)(samplingFreq/ binResolution);
	float  *waveform = new float[awgN];
	int SINX_EN = 0x8;
	AwgHsbDacRegWrite(awgSlot,awgChan, SINX_EN, AWGHSB_DAC_CTRL2);
	int Cycles	= 5000;//6003;
	int stopCycles = 125001;//101e6; 16 * Cycles;
	float Vpeak	= 1.0;//0.99;//*0.707; 
	for(numCycles = 5001; numCycles <= stopCycles; numCycles = numCycles + Cycles)
	{
		float Ftone = ((float) numCycles) * samplingFreq / ((float)awgN ); // in kHz
		CosineGenLocal (awgN, numCycles, Vpeak, -90.0, waveform);
		awghsb->LoadWaveform(awgSlot, awgChan, startAddr, awgN ,waveform);//overide function will load 
		tester->WaitmSec(700);
		//awghsb->Start(awgSlot, awgChan, startAddr, awgN, awgLoop,false); //new driver
		awghsb->Start(awgSlot, awgChan, startAddr, awgN, 0, AWGHSB_TRIGGER_CPU);
		tester->WaitmSec(2000); //wait for spectrum swept
		awghsb->Stop(awgSlot, awgChan);
	}
	delete [] waveform;
	awghsb->Disconnect(awgSlot, awgChan);
	
	
	/* 
	AWGHSB_CONN_TYPE awgConnection = AWGHSB_CONN_DUT_DIFF_A;
	AWGHSB_FILTER    awgFilter	   = AWGHSB_FILTER_50MHZ; //_70MHZ _100MHZ AWGHSB_FILTER_BYPASS;
	double awgRange				   = 1.0;
	awghsb->Connect(awgSlot, awgChan, awgConnection, awgRange, awgFilter);

  AWGHSB_OFFSET_TYPE offSetType = AWGHSB_OFFSET_DAC;//AWGHSB_OFFSET_GND;
	offSetVolt = 5.0;
  awghsb->SetOffsetReference(awgSlot, awgChan, offSetType, offSetVolt);
	offSetVolt = 0.0;
  awghsb->SetOffsetReference(awgSlot, awgChan, offSetType, offSetVolt);
	
  double samplingFreq = 75e6;  //64*1024*1000; 
	awghsb->SetClock(awgSlot, AWGHSB_CLKSEL_DDS, samplingFreq);
	//AwgHsbSet10MHzClock(awgSlot,AWGHSB_INT_10MHZ);
  //AwgHsbSet10MHzClock(awgSlot,AWGHSB_EXT_10MHZ);
	float startSampFreq = 75e6;
	float stopSampFreq  = 250e6;
	float stepSampFreq  = 500e3;
    int i;
	int   size       = 1;
	ULONG startAddr	 = 0;
	USHORT loopCount = 0;
	int numCycles	 = 303;
	ULONG numPoints  = 64*1024; //64K */
//==================================================

	for(samplingFreq = startSampFreq; samplingFreq<=stopSampFreq; samplingFreq = samplingFreq + stepSampFreq)
	{
		//awghsb->SetClock(awgSlot, AWGHSB_CLKSEL_DDS, freqSet[i]);
         awghsb->SetClock(awgSlot, AWGHSB_CLKSEL_DDS, samplingFreq);
		//awghsb->Start(awgSlot, awgChan, startAddr, NSet[i], loopCount, trigger);
		
		//float Ftone = ((float) numCycles) * samplingFreq / ((float)numPoints ); // in kHz
		//float Ftone = ((float) MSet[i]) * freqSet[i] / ((float)NSet[i] ); // in kHz
		tester->WaitmSec(1500);
		//awghsb->Stop(awgSlot, awgChan);
	//long long tw = DigHsbReadDDS(awgSlot,DIGHSB_DIV_DDS);
	//		  tw = DigHsbReadDDS(awgSlot,DIGHSB_FREQ_DDS);
	//		  tester->WaitmSec(10);
	}
	

}




