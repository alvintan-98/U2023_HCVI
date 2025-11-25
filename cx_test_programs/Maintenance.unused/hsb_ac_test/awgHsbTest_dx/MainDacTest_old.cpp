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
{   // 
//{ TestScape Parameters Auto Generated
//} TestScape Parameters

// Start writing your test function here.
	CString chStr;
	CString str;
	chStr = "Channel 1 ";
	int slot = tester->GetModeVarInt("SLOT");  //get slot from Mode variable
	//int slot = tester->GetParmInt("SLOT");
	int chan = tester->GetParmInt("CHANNEL");
    float voltage = 1.0;
	float voltOffsetDac = 0.0;
	float voltMainDac   = 0.0;

	
	float peakOutputVoltage  =  5.0;

	unsigned short addressOffset = 0x0;
	unsigned short compRelay     = AWGHSB_COMPDAC_RLY_GND; 
	unsigned short mainDacOffset = 0x00;

	double dds_fr_freq = 80 MHz;
	awghsb->SetClock(slot,AWGHSB_CLKSEL_DDS,(dds_fr_freq));

//		awghsb->SetDcOutput(slot, chan, voltage);
	if (chan == 2)
	{
		chStr = "Channel 2 ";
		addressOffset = 0x10; //for comp Dac connection ch2
	    mainDacOffset = 0x40;
	}
	/*These API do not work properly
	//awghsb->Connect(slot,chan,AWGHSB_CONN_COAX_USER); //connect to user coax   path 
	//awghsb->Connect(slot,chan,AWGHSB_CONN_COAX_SYS);  //or connect to sys coax path
	//awghsb->Connect(slot,chan,AWGHSB_CONN_COAX_CAL);  //or connect to cal coax path
    */
   
	//awghsb->WriteRegister(slot, 0xA5, 0x4);// AWGHSB_CONN_COAX_CAL
	awghsb->Connect(slot, chan,AWGHSB_CONN_DUT_DIFF_A);
	awghsb->SetFilter(slot, chan, AWGHSB_FILTER_BYPASS);  //AWGHSB_FILTER_50MHZ);    
   //awghsb->SetFilter(slot, chan, AWGHSB_FILTER_70MHZ);   
   awghsb->SetFilter(slot, chan, AWGHSB_FILTER_100MHZ);
   //awghsb->SetFilter(slot, chan, AWGHSB_FILTER_BYPASS);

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

	AwgHsbSetAttenuation(slot, chan, AWGHSB_ATTEN_IN, attenuatorIn);	
	AwgHsbSetAttenuation(slot, chan, AWGHSB_ATTEN_OUT, attenuatorOut);
	AwgHsbSetAttenuation(slot, chan, AWGHSB_ATTEN_USER, attenuatorOut);
	AwgHsbSetAttenuation(slot, chan, AWGHSB_ATTEN_SYS, attenuatorOut); 

	awghsb->WriteRegister(slot, 0xA3 + addressOffset,  0x24); //0dB Atten
	awghsb->WriteRegister(slot, 0xA2 + addressOffset,  0x24); //0dB Atten
	
	compRelay = 0x05; //connect compDac to input of opAmp
	awghsb->WriteRegister(slot, AWGHSB_COMP_SEL_RLY + addressOffset,  compRelay);
	
	AwgHsbSetCompensationDac (slot, chan, AWGHSB_COMPDAC_P, peakOutputVoltage); //set POS comp dac to volts
	AwgHsbSetCompensationDac (slot, chan, AWGHSB_COMPDAC_M, peakOutputVoltage); //set NEG comp dac to volts


    awghsb->SetOffsetReference(slot,chan,AWGHSB_OFFSET_DAC,0.0); //set offset DAC
	AwgHsbSetOffsetDac(slot, chan,  voltOffsetDac);

	awghsb->Connect(slot, chan,AWGHSB_CONN_DUT_SE_P_A);          //connect to DUT

	//awghsb->WriteRegister(slot, AWGHSB_COMP_SEL_RLY + addressOffset,  0x25);
	awghsb->WriteRegister(slot, AWGHSB_COMP_SEL_RLY + addressOffset,  0x05); //connect comp dac to opamp
	
	//calculate gain Dac	
	int fsGain = 975;
	short dacCode = (short) (fsGain * pow(10.0,gainDacAtten/20.0)+ 0.5);

	AwgHsbDacRegWrite( slot, chan, dacCode & 0xFF,        AWGHSB_DAC_IDAC1);  //setup gain register for main dac
	AwgHsbDacRegWrite( slot, chan, (dacCode >> 8 ) & 0x3, AWGHSB_DAC_IDAC2 ); //setup gain register for main dac 


	//AwgHsbSetForceDacVoltage(slot, chan, voltMainDac);
	unsigned short dataLow = 0x8000;
	unsigned short dataMid = 0x0000;
	unsigned short dataHi  = 0x7FFF;
	AwgHsbSetForceDacBits(slot, chan, dataLow);
	AwgHsbSetForceDacBits(slot, chan, dataMid);
	AwgHsbSetForceDacBits(slot, chan, dataHi);
	
//=============================================
 
	awghsb->WriteRegister(slot, 0x18E, 0x1);  //trigger
	awghsb->WriteRegister(slot, 0x18F, 0x1);  //flow

	
}

