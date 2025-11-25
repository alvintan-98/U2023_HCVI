// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "awgHsbTest.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define  AWGHSB_MAIN_DAC_VALUE_REG 0x10F

extern "C" TESTAPP_API void MainDacTest() 
{   
	CString chStr;
	CString str;
	chStr = "Channel 1 ";
	int awgSlot = tester->GetModeVarInt("SLOT");
	int awg_chan = tester->GetParmInt("CHANNEL");
	double HPmeasured1[10];
    float voltage = 1.0;
	float voltOffsetDac = 0.0;
	float voltMainDac   = 0.0;
	float peakOutputVoltage  =  0.0;

	unsigned short addressOffset = 0x0;
	unsigned short compRelay     = AWGHSB_COMPDAC_RLY_GND; 
	unsigned short mainDacOffset = 0x00;
	unsigned short mainDacCode   = 0x00;

	if (awg_chan == 2)
	{
		chStr = "Channel 2 ";
		addressOffset = 0x10; //for comp Dac connection ch2
	    mainDacOffset = 0x40;
	}

	//set up filter
	AWGHSB_FILTER filter = AWGHSB_FILTER_100MHZ;
	awghsb->SetFilter(awgSlot, awg_chan, filter);  //AWGHSB_FILTER_50MHZ);    
											//AWGHSB_FILTER_70MHZ);   
											//AWGHSB_FILTER_100MHZ);
											//AWGHSB_FILTER_BYPASS);

	//calcuate Attenuation
	AWGHSB_ATTENUATION_TYPE attenuatorIn = AWGHSB_ATTEN_0DB;
	AWGHSB_ATTENUATION_TYPE attenuatorOut = AWGHSB_ATTEN_0DB;
	float attenuation = 20*log10(peakOutputVoltage/5.0);
	float gainDacAtten = 0.0;
	
	//setup atten connection base on calculation above
	AwgHsbSetAttenuation(awgSlot, awg_chan, AWGHSB_ATTEN_IN, attenuatorIn);	
	AwgHsbSetAttenuation(awgSlot, awg_chan, AWGHSB_ATTEN_OUT, attenuatorOut);
	
	//connect compDac to input of opAmp
	awghsb->WriteRegister(awgSlot, AWGHSB_COMP_SEL_RLY + addressOffset,  0x0A);
	
	//set compDAC voltage to 0
	//AwgHsbSetCompensationDac (awgSlot, awg_chan, AWGHSB_COMPDAC_P, 0.0);
	//AwgHsbSetCompensationDac (awgSlot, awg_chan, AWGHSB_COMPDAC_M, 0.0);

    //set offset connection and voltage
	//awghsb->SetOffsetReference(awgSlot,awg_chan,AWGHSB_OFFSET_DAC,0.0); //set offset DAC
	//awghsb->WriteRegister(awgSlot, AWGHSB_SRC_OFF_RLY + addressOffset,  0x04);
	AwgHsbSetOffsetDac(awgSlot, awg_chan,  0.0);
	
	//setup gain for main dac
	int fsGain = 0; //0-1023
	short dacCode = (short) (fsGain * pow(10.0,gainDacAtten/20.0)+ 0.5);
	AwgHsbDacRegWrite( awgSlot, awg_chan, dacCode & 0xFF,        AWGHSB_DAC_IDAC1);
	AwgHsbDacRegWrite( awgSlot, awg_chan, (dacCode >> 8 ) & 0x3, AWGHSB_DAC_IDAC2 );
	
	unsigned short dataLow = 0x8000;
	unsigned short dataMid = 0x0000;
	unsigned short dataHi  = 0x7FFF;
	//program volts on main DAC
	AwgHsbSetForceDacBits(awgSlot, awg_chan, dataLow);
	AwgHsbSetForceDacBits(awgSlot, awg_chan, dataMid);
	AwgHsbSetForceDacBits(awgSlot, awg_chan, dataHi);
	AwgHsbSetForceDacBits(awgSlot, awg_chan, dataLow);

	//connect awg FH+ output to cal bus
	awghsb->WriteRegister(awgSlot, AWGHSB_DUT_RLY + addressOffset,  0x40); // + to ACbus
//	awghsb->WriteRegister(awgSlot, AWGHSB_ABUS_SEL_RLY + addressOffset,  0x04); // ACbus to Cal FH+
	awghsb->WriteRegister(awgSlot, AWGHSB_AC_SENSE_RLY + addressOffset, 0x10); // CalFL-GND

	//connect cal bus to DVM on sba
	sba->ConnectDVMVoltage(1);
	
	//initialize meter
	meterMan->BoxInit(22);
	meterMan->RearTerminalsConnected34401A(22);

	//main DAC set to 0 scale, 0 gain
	//comp DAC set to 0
	//offset DAC set to 0, offset connected to GND

	//measure with meter
	Wait(.05);
	HPmeasured1[0] = meterMan->MeasureVoltageDC34401A(22,10,0.0001);
	Wait(0.05);

	//------------characterize comp DAC transfer function-------------------
	const NUM_STEPS_COMP = 2; // 1-65536
	int bitStepSize = 65536 / NUM_STEPS_COMP;
	int compDacCodeArr[NUM_STEPS_COMP];
	double compDacMeasure[NUM_STEPS_COMP];
	int compDacCode = 0;

	float compDacForce[NUM_STEPS_COMP];
	float compDacSetting = -5.0;
	float stepSizeVolts = 10 / NUM_STEPS_COMP;

	//connect comp DAC
	awghsb->WriteRegister(awgSlot, AWGHSB_COMP_SEL_RLY + addressOffset,  0x05);
	Wait(.05);

	stepSizeVolts = 10.0 / NUM_STEPS_COMP;
	for (int step=0; step < NUM_STEPS_COMP; step++) {
		//program comp dac
		compDacForce[step] = -5.0 + (stepSizeVolts * step);
		AwgHsbSetCompensationDac (awgSlot, awg_chan, AWGHSB_COMPDAC_P, compDacForce[step]);
		Wait(0.001);
		compDacMeasure[step] = meterMan->MeasureVoltageDC34401A(22,10,0.0001);
		Wait(0.05);
	}

	//set comp DAC to 0.0
	AwgHsbSetCompensationDac (awgSlot, awg_chan, AWGHSB_COMPDAC_P, 0.0);
	Wait(.001);
	//disconnect comp DAC
	awghsb->WriteRegister(awgSlot, AWGHSB_COMP_SEL_RLY + addressOffset,  0x0A);
	Wait(.05);


	//---------------characterize main DAC gain setting-------------------------
	const NUM_STEPS_GAIN = 128;
	bitStepSize = 1024 / NUM_STEPS_GAIN;
	double mainDacGainMeasure[NUM_STEPS_GAIN];
	int mainDacGainArr[NUM_STEPS_GAIN];
	int mainDacGain = 0;

	//first characterize at zero code
	AwgHsbSetForceDacBits(awgSlot, awg_chan, dataLow);
	Wait(.001);
	for (int step=0; step < NUM_STEPS_GAIN; step++) {
		mainDacGain = step * bitStepSize;
		mainDacGainArr[step] = mainDacGain;
		short dacCode = (short) (mainDacGain * pow(10.0,gainDacAtten/20.0)+ 0.5);
		AwgHsbDacRegWrite( awgSlot, awg_chan, dacCode & 0xFF,        AWGHSB_DAC_IDAC1);
		Wait(0.001);
		AwgHsbDacRegWrite( awgSlot, awg_chan, (dacCode >> 8 ) & 0x3, AWGHSB_DAC_IDAC2 );
		Wait(0.001);
		mainDacGainMeasure[step] = meterMan->MeasureVoltageDC34401A(22,10,0.0001);
		Wait(0.05);
	}
	
	Wait(.05);

	//characterize at full scale
	AwgHsbSetForceDacBits(awgSlot, awg_chan, dataHi);
	Wait(.001);
	awghsb->WriteRegister(awgSlot, AWGHSB_COMP_SEL_RLY + addressOffset,  0x05);
	Wait(.05);
	AwgHsbSetCompensationDac (awgSlot, awg_chan, AWGHSB_COMPDAC_P, 5.0);
	Wait(.001);
	for (int step=0; step < NUM_STEPS_GAIN; step++) {
		mainDacGain = step * bitStepSize;
		mainDacGainArr[step] = mainDacGain;
		short dacCode = (short) (mainDacGain * pow(10.0,gainDacAtten/20.0)+ 0.5);
		AwgHsbDacRegWrite( awgSlot, awg_chan, dacCode & 0xFF,        AWGHSB_DAC_IDAC1);
		Wait(0.001);
		AwgHsbDacRegWrite( awgSlot, awg_chan, (dacCode >> 8 ) & 0x3, AWGHSB_DAC_IDAC2 );
		Wait(0.001);
		mainDacGainMeasure[step] = meterMan->MeasureVoltageDC34401A(22,10,0.0001);
		Wait(0.05);
	}
	
	Wait(.05);

	//characterize at full scale

	////connect comp DAC
	//awghsb->WriteRegister(awgSlot, AWGHSB_COMP_SEL_RLY + addressOffset,  0x05);
	//Wait(.05);
	//HPmeasured1[1] = meterMan->MeasureVoltageDC34401A(22,10,0.0001);

	////program comp dac to 2.5V
	//AwgHsbSetCompensationDac (awgSlot, awg_chan, AWGHSB_COMPDAC_P, 2.5);
	//AwgHsbSetCompensationDac (awgSlot, awg_chan, AWGHSB_COMPDAC_M, 2.5);
	//Wait(.05);
	//HPmeasured1[2] = meterMan->MeasureVoltageDC34401A(22,10,0.0001);

	////disconnect comp DAC and program to 0.0V
	//awghsb->WriteRegister(awgSlot, AWGHSB_COMP_SEL_RLY + addressOffset,  0x0A);
	//AwgHsbSetCompensationDac (awgSlot, awg_chan, AWGHSB_COMPDAC_P, 0.0);
	//AwgHsbSetCompensationDac (awgSlot, awg_chan, AWGHSB_COMPDAC_M, 0.0);
	//
	////connect offset DAC
	//awghsb->WriteRegister(awgSlot, AWGHSB_SRC_OFF_RLY + addressOffset,  0x01);
	//Wait(.05);
	//HPmeasured1[3] = meterMan->MeasureVoltageDC34401A(22,10,0.0001);

	////program offset DAC to 2.5V
	//AwgHsbSetOffsetDac(awgSlot, awg_chan,  2.5);
	//Wait(.05);
	//HPmeasured1[4] = meterMan->MeasureVoltageDC34401A(22,10,0.0001);

	////disconnect offset DAC and program to 0.0V
	//awghsb->WriteRegister(awgSlot, AWGHSB_SRC_OFF_RLY + addressOffset,  0x08);
	//AwgHsbSetOffsetDac(awgSlot, awg_chan,  0.0);
	//HPmeasured1[5] = meterMan->MeasureVoltageDC34401A(22,10,0.0001);

	////program main DAC to full scale, gain to zero
	//AwgHsbSetForceDacBits(awgSlot, awg_chan, dataHi);
	//fsGain = 0; //0-1023
	//dacCode = (short) (fsGain * pow(10.0,gainDacAtten/20.0)+ 0.5);
	//AwgHsbDacRegWrite( awgSlot, awg_chan, dacCode & 0xFF,        AWGHSB_DAC_IDAC1);
	//AwgHsbDacRegWrite( awgSlot, awg_chan, (dacCode >> 8 ) & 0x3, AWGHSB_DAC_IDAC2 );
	//Wait(.05);
	//HPmeasured1[5] = meterMan->MeasureVoltageDC34401A(22,10,0.0001);

	////program main DAC to zero scale, gain to full scale
	//AwgHsbSetForceDacBits(awgSlot, awg_chan, dataLow);
	//fsGain = 1023; //0-1023
	//dacCode = (short) (fsGain * pow(10.0,gainDacAtten/20.0)+ 0.5);
	//AwgHsbDacRegWrite( awgSlot, awg_chan, dacCode & 0xFF,        AWGHSB_DAC_IDAC1);
	//AwgHsbDacRegWrite( awgSlot, awg_chan, (dacCode >> 8 ) & 0x3, AWGHSB_DAC_IDAC2 );
	//Wait(.05);
	//HPmeasured1[6] = meterMan->MeasureVoltageDC34401A(22,10,0.0001);

	////program main DAC to mid scale
	//AwgHsbSetForceDacBits(awgSlot, awg_chan, dataMid);
	//Wait(.05);
	//HPmeasured1[7] = meterMan->MeasureVoltageDC34401A(22,10,0.0001);

	////program main DAC to zero scale, gain to zero scale
	//AwgHsbSetForceDacBits(awgSlot, awg_chan, dataLow);
	//fsGain = 0; //0-1023
	//dacCode = (short) (fsGain * pow(10.0,gainDacAtten/20.0)+ 0.5);
	//AwgHsbDacRegWrite( awgSlot, awg_chan, dacCode & 0xFF,        AWGHSB_DAC_IDAC1);
	//AwgHsbDacRegWrite( awgSlot, awg_chan, (dacCode >> 8 ) & 0x3, AWGHSB_DAC_IDAC2 );
	//Wait(.05);
	//HPmeasured1[8] = meterMan->MeasureVoltageDC34401A(22,10,0.0001);

}

