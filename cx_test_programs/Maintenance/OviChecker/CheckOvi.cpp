/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
// 
// Dec 2, 2003  SPR 78797:  Fusion CX Fails OVI Force Voltage Test
//


#include "TestExecApi.h"
#include "CheckOvi.h"
#include "LbSupport.h"

#include "Ovi/OviIDriver.h"
#include "DcvPmu.h"
#include "iostream"
#ifndef WIN32
#endif
#include <Multipliers.h>       // For mA, uA, etc.  Should be last #include

BOOL   isCCV = FALSE;
static CCV_STATE g_calibrationState = CCV_NONE;

bool g_passFlag = true;

static int GetChannelParameter(UINT slot)
{
//------------------------------------------------------------------------------------------------
// First look at Test Function's channel parameter.  
// If it is not set, then look at global channel parameter.
//------------------------------------------------------------------------------------------------
    int channel = 0;
//    channel = tester->GetParmInt("Channel");
    if (channel == 0)
        channel = tester->GetGParmInt("Channel");
    if (channel != 0)
    {
        if (ovi->IsOvi(slot))
            if (channel > OVI_PINS)
            {
				tester->DLogTestMessage(1, "Invalid channel number %d'.", channel);
                channel = 0;
            }
        if (ovi->IsVi16(slot))
            if (channel > VI16_PINS)
            {
				tester->DLogTestMessage(1, "Invalid channel number %d'.", channel);
                channel = 0;
            }
        if (channel < 0)
            channel = 0;
    }
    return channel;
}


bool TestEEProm (UINT slot)
{
	tester->DLogTestTitle("EEProm Test");

	const char* bType = (ovi->IsVi16(slot)) ? "VI16" : "OVI";
	StiFlashHeader eeprom;
	STISTATUS readStatus = ovi->ReadEEPromHeader (slot, eeprom);
	if (readStatus == STISTATUS_OK)
	{
		LbLogHeader(slot, bType, eeprom);
	}
	else
	{
		char comment[512];
		sprintf (comment, "Slot %3d %-12s ID EEPROM NOT PROGRAMMED", slot, bType);
		tester->DLogTestMessage(1, comment);
	}

	bool passFlag = tester->DLog(OVICHK_AUTONUM, bType,
		readStatus, STISTATUS_OK, STISTATUS_OK, U_INT, " EEprom read status", slot, 0);

	g_passFlag &= passFlag;
	return passFlag;
}


bool TestThermometer (UINT slot)
{
	char comment[512];
    tester->DLogTestTitle("Temperature Test");
    sprintf(comment," ");
	double temp = ovi->ReadTemperature(slot);
    const char* bType = "OVI Thermometer";
	bool passFlag = tester->DLog(OVICHK_AUTONUM,
		bType, temp, 10.0, 70.0, U_NULL, NULL, slot, 0);

	g_passFlag &= passFlag;
	return passFlag;
}

bool TestFPGA (UINT slot)
{
    char comment[512];
    int minRev;
    int maxRev = 255;
    tester->DLogTestTitle("FPGA Test");

    STEPREG fpgaRev = ovi->ReadInterfaceFpgaRev(slot);
	sprintf(comment,"FPGA Rev (hex) = %hx", fpgaRev); 
   
    if (fpgaRev >= 20)
        minRev = 21;	
    else			
    {
        minRev = 5;	
        maxRev = 19;
    }
	bool passFlag = tester->DLog(OVICHK_AUTONUM, "FPGA Rev", fpgaRev, minRev, maxRev, U_INT, comment, slot, 0);

    g_passFlag &= passFlag;
	return passFlag;
}

bool TestDiagRegisters( UINT slot)
{
USHORT data1;
USHORT rdata1;
USHORT data[4096], rdata[4096];
USHORT id1, id2, id3, id4;
int i, passFlag;

    tester->DLogTestTitle("Register Diagnostics");

    data1= 1;
	passFlag = TRUE;

    ovi->WriteRegister( slot, VI_CONTROL_STATUS, 0x0000);
	ovi->ReadRegister ( slot, BOARD_ID, &id1);
	ovi->ReadRegister ( slot, BOARD_ID, &id2);

    ovi->WriteRegister ( slot, VI_CONTROL_STATUS, 0x1000);

	ovi->ReadRegister ( slot, BOARD_ID, &id3);
	ovi->ReadRegister ( slot, BOARD_ID, &id4);

    ovi->WriteRegister( slot, ADC_DIAGNOSTICS, 0x5555); 
	ovi->ReadRegister ( slot, ADC_DIAGNOSTICS, &rdata1);

	ovi->ReadRegister ( slot, BOARD_ID, &id1);
	ovi->ReadRegister ( slot, BOARD_ID, &id2);

    ovi->WriteRegister( slot, ADC_DIAGNOSTICS, 0xAAAA); 

	ovi->ReadRegister ( slot, BOARD_ID, &id3);
	ovi->ReadRegister ( slot, BOARD_ID, &id4);

	for (i = 0 ; i < 16 ; i++) {
		rdata[i] = 0x0;
	}

		/* board reset */
	ovi->WriteRegister ( slot, VI_CONTROL_STATUS, 0x8000);

	ovi->WriteRegister ( slot, VI_CONTROL_STATUS, 0x1000);  /* reset FIFO */ 
	ovi->WriteRegister ( slot, VI_CONTROL_STATUS, 0x0000);
	
		/* disable adc enable diag reg */
	ovi->WriteRegister ( slot, VI_CONTROL_STATUS, 0x0140);



	data1 = 0x0;
	for (i = 0 ; i < 16 ; i++) {
		ovi->WriteRegister ( slot, ADC_DIAGNOSTICS, data1);	
		ovi->WriteRegister ( slot, VI_CONTROL_STATUS, 0x01C0); /* clock fifo */
		ovi->WriteRegister ( slot, VI_CONTROL_STATUS, 0x0140);
		data1 += 0x1111;
	}

	ovi->WriteRegister ( slot, VI_CONTROL_STATUS, 0x0040); /* disable diag reg */
	
		/* First Piped read throw away  */
    ovi->ClearPipeLine(slot, DATAFIFO);
	for (i = 0 ; i < 16 ; i++)
		ovi->ReadRegister( slot, DATAFIFO, &rdata[i], FALSE);

		/* board reset */
	ovi->WriteRegister ( slot, VI_CONTROL_STATUS, 0x8000);

	ovi->WriteRegister ( slot, VI_CONTROL_STATUS, 0x1000);  /* reset FIFO */ 
	ovi->WriteRegister ( slot, VI_CONTROL_STATUS, 0x0000);

		/* disable adc enable diag reg */
	ovi->WriteRegister ( slot, VI_CONTROL_STATUS, 0x0140);

	data1 = 0;
	for (i = 0 ; i < 4096 ; i++) {
		data[i] = data1;
		ovi->WriteRegister ( slot, ADC_DIAGNOSTICS, data[i]);	
		ovi->WriteRegister ( slot, VI_CONTROL_STATUS, 0x01C0); /* clock fifo */
		ovi->WriteRegister ( slot, VI_CONTROL_STATUS, 0x0140);
		data1 += 1;
	}

	ovi->WriteRegister ( slot, VI_CONTROL_STATUS, 0x0040); /* disable diag reg */
	
		/* First Piped read throw away  */
    ovi->ClearPipeLine(slot, DATAFIFO);
	int failCount = 0;

	for (i = 0 ; i < 4096 ; i++) {
		ovi->ReadRegister( slot, DATAFIFO, &rdata[i], FALSE);
		if (rdata[i] != data[i])
        {
			failCount++;
			if (failCount < 20)
            {
                char comment[512];
                sprintf(comment,"FIFO Fail i = %d", i);
                passFlag &= tester->DLog(abs(OVICHK_AUTONUM), comment, rdata[i], data[i], data[i], U_INT, NULL, slot, 0);
            }
		}
	}

    passFlag &= tester->DLog(abs(OVICHK_AUTONUM)*2, "Diagnostic Register Test", failCount, 0, 0, U_INT, "All reads result, number of fails", slot, 0);
    ovi->WriteRegister ( slot, VI_CONTROL_STATUS, 0x0000);
	ovi->BoardInit( slot);
	ovi->GateOn(slot);
	g_passFlag &= passFlag;
	return passFlag;
}

bool TestCBits( UINT slot)
{
    if (ovi->IsVi16(slot)) {
        return true;
	}
    USHORT data1, data2;
    USHORT rdata1, rdata2;
    int i, passFlag;

    tester->DLogTestTitle("CBits Register Test");

	data1= 1;
	passFlag = TRUE;
	for (i = 0 ; i < 16 ; i++) 
    {
    	data2 = ~ data1;

    	ovi->WriteRegister ( slot, CBITS, data1);
	    ovi->ReadRegister ( slot, CBITS, &rdata1);	
        char comment[512];
        sprintf(comment,"CBIT Readback, Expect %hx Read %hx", data1, rdata1);
        passFlag &= tester->DLog(OVICHK_AUTONUM, " CBits Register Test", rdata1, data1, data1, U_HEX16, comment, slot, 0);

    	ovi->WriteRegister ( slot, CBITS, data2);
	    ovi->ReadRegister ( slot, CBITS, &rdata2);	
        sprintf(comment,"CBIT Readback, Expect %hx Read %hx", data2, rdata2);
        passFlag &= tester->DLog(OVICHK_AUTONUM, " CBits Register Test", rdata2, data2, data2, U_HEX16, comment, slot, 0);
	    data1 = data1 << 1;	
	}

	g_passFlag &= passFlag;
	return passFlag;
}

bool Test10VRef( UINT slot)
{
    int passFlag;
    double measured1;
    int m_time;
    STEPREG data;

	tester->DLogTestTitle("10V Reference");
    m_time = 20;
	passFlag = TRUE;
	ovi->WriteRegister ( slot, MUX_CONTROL_REGISTER, 0x0200);
	WaitmSec (m_time);
	
    ovi->ReadData (slot, &data);
	
    double unitsPerBit = ((10.0 * 2.0) / (double)0xFFFF);
	measured1 = data * unitsPerBit; 
   	passFlag &= tester->DLog(OVICHK_AUTONUM, "10V Referance", measured1, 8.8, 10.2, U_V, NULL, slot, 0);

	ovi->WriteRegister ( slot, MUX_CONTROL_REGISTER, 0x0000); // GND to GND
	WaitmSec (m_time);
    ovi->ReadData (slot, &data);
	measured1 = (short) data * unitsPerBit; 
   	passFlag &= tester->DLog(OVICHK_AUTONUM, "ADC GND to GND", measured1, -0.1, 0.1, U_mV, NULL, slot, 0);

	int i;
	const int samples = 4096;
	double period = SAMPLE_PERIOD_MINIMUM;
	STEPREG rawResults[samples];
	double results[4096];
	double min=20.0, max=-20.0, delta;
	ovi->ReadData (slot, rawResults, samples, period);
	for (i = 0 ; i < 4096 ; i++)
	{
		results[i] = (short) rawResults[i] * unitsPerBit;
		if (results[i] > max) 
			max = results[i];
		if (results[i] < min) 
			min = results[i];
	}
	delta = max - min;
	passFlag &= tester->DLog(OVICHK_AUTONUM, "ADC Delta 4096", delta, -0.0001, 0.004, U_mV, NULL, slot, 0);




	g_passFlag &= passFlag;
	return passFlag;
}


bool TestForceVMeasV( UINT slot)
{
	char comment[512];
	const char* dlogName = "Test Force V Measure";
	double measured1;
	int m_time;

	int startChannel = 1, parm_chan;
	int lastChannel  = ovi->ChannelCount(slot);
	int channelParm  = GetChannelParameter(slot);
	if (channelParm)
		startChannel = lastChannel = channelParm;
	WaitmSec (100);
	m_time = 10;
	BOOL passFlag = TRUE;
	tester->DLogTestTitle("Force V Measure V");
	
	parm_chan	  = tester->GetParmInt("Channel (0 = All)");
	
	if (parm_chan > 8)
	{
		parm_chan =  0;
	}

	for (int i = startChannel ; i <= lastChannel ; i++)
	{

//	if (parm_chan != 0)
//	{
//	lastChannel = 1;
//	i = parm_chan - 1;
//	}

		sprintf(comment," " );
		ovi->SetCurrentRange(slot, i, OVI_RANGE_500UA, VI_RANGE_16V);
		ovi->SetVoltage (slot, i, 0.0, 0.0005, -0.0005, OVI_RANGE_500UA);
		WaitmSec (m_time);
		ovi->MeasureVoltage (slot, i, &measured1, 1, 1);
		passFlag &= tester->DLog(abs(OVICHK_AUTONUM), dlogName, measured1, -0.2, 0.2, U_V, NULL, slot, i);

		ovi->SetVoltage (slot, i, 16.0, 0.0005, -0.0005, OVI_RANGE_500UA);

		WaitmSec (m_time);
		ovi->MeasureVoltage (slot, i, &measured1, 1, 1);
		passFlag &= tester->DLog(OVICHK_AUTONUM, dlogName, measured1, 13.5, 16.5, U_V, NULL, slot, i);

		ovi->SetVoltage (slot, i, -16.0, 0.0005, -0.0005, OVI_RANGE_500UA);
		WaitmSec (m_time);
		ovi->MeasureVoltage (slot, i, &measured1, 1, 1);
		passFlag &= tester->DLog(OVICHK_AUTONUM, dlogName, measured1, -16.5, -13.5, U_V, NULL, slot, i);
	}

	g_passFlag &= passFlag;
	return passFlag;
}

bool TestForceIMeasClampV( UINT slot)
{
	double measured1;
	int m_time;
	char comment[512];
	char dlogName[512];

	int startChannel = 1;
	int lastChannel  = ovi->ChannelCount(slot);
	int channelParm  = GetChannelParameter(slot);
	if (channelParm)
		startChannel = lastChannel = channelParm;
	m_time = 5;
	BOOL passFlag = TRUE;
	tester->DLogTestTitle("Force I Measure Clamp V");

	for (int i = startChannel ; i <= lastChannel ; i++)
	{
		m_time = 5;
		sprintf(comment," ");
		sprintf(dlogName,"Test Force I Measure Clamp V 5 Percent");
		ovi->SetCurrent (slot, i, 0.0001, 0.8, -0.8, OVI_RANGE_500UA);
		
		WaitmSec (m_time);
		ovi->MeasureVoltage (slot, i, &measured1, 1, 1);
		passFlag &= tester->DLog(abs(OVICHK_AUTONUM), dlogName, measured1, 0.6, 0.95, U_V, NULL, slot, i);

		ovi->SetCurrent (slot, i, -0.0001, 0.8, -0.8, OVI_RANGE_500UA);
		
		WaitmSec (m_time);
		ovi->MeasureVoltage (slot, i, &measured1, 1, 1);
		passFlag &= tester->DLog(OVICHK_AUTONUM, dlogName, measured1, -0.95, -0.6, U_V, NULL, slot, i);

		m_time = 8;
		sprintf(dlogName, "Test Force I Measure Clamp V 100 Percent");
		ovi->SetCurrent (slot, i, 0.0001, 16.0, -16.0, OVI_RANGE_500UA);
		
		WaitmSec (m_time);
		ovi->MeasureVoltage (slot, i, &measured1, 1, 1);
		passFlag &= tester->DLog(OVICHK_AUTONUM, dlogName, measured1, 14.0, 16.9, U_V, NULL, slot, i);

		ovi->SetCurrent (slot, i, -0.0001, 16.0, -16.0, OVI_RANGE_500UA);
		
		WaitmSec (m_time);
		ovi->MeasureVoltage (slot, i, &measured1, 1, 1);
		passFlag &= tester->DLog(OVICHK_AUTONUM, dlogName, measured1, -16.9, -14.0, U_V, NULL, slot, i);
	}

	g_passFlag &= passFlag;
	return passFlag;
}

bool TestForceVMeasZeroI( UINT slot)
{
	double measured1;
	int m_time;
	char comment[512];
	char range[512]=" ";
	char dlogName[512];

	tester->DLogTestTitle("Force V Measure Zero I");
	BOOL passFlag = TRUE;
	int startChannel = 1;
	int lastChannel  = ovi->ChannelCount(slot);
	int channelParm  = GetChannelParameter(slot);
	if (channelParm)
		startChannel = lastChannel = channelParm;

	for (int i = startChannel ; i <= lastChannel ; i++)
	{
		for (int j = OVI_RANGE_1A ; j < VI_RANGE_MAX ; j++)
			if (ovi->IsRangeValid(slot, (VI_RANGES) j))
			{
				sprintf(comment,"Range %s", range);
				sprintf(dlogName,"Test Force %d V Measure Zero I", 16);
				double maxRange = ovi->RangeMaximum((VI_RANGES) j);
				m_time = 5;
				if (j == OVI_RANGE_5UA)
					m_time = 50;
				ovi->SetVoltage (slot, i, 16.0, maxRange, -maxRange, (VI_RANGES) j);
				
				WaitmSec (m_time);
				ovi->MeasureCurrent (slot, i, &measured1, 1, 1);
				passFlag &= tester->DLog(j==OVI_RANGE_1A ? abs(OVICHK_AUTONUM) : OVICHK_AUTONUM, dlogName, measured1, -maxRange / 100, maxRange / 100, U_A, comment, slot, i);

				ovi->SetVoltage (slot, i, -16.0, maxRange, -maxRange, (VI_RANGES) j);
				sprintf(dlogName,"Test Force %d V Measure Zero I", -16);
				WaitmSec (m_time);
				ovi->MeasureCurrent (slot, i, &measured1, 1, 1);
				passFlag &= tester->DLog(OVICHK_AUTONUM, dlogName, measured1, -maxRange / 100, maxRange / 100, U_A, comment, slot, i);
			}
	} /* of for loop */

	g_passFlag &= passFlag;
	return passFlag;
} /* of Test_ForceV_Meas_ZeroI  */

bool TestChanneltoChannel( UINT slot)
{
    double measured1;
    double maxRange;
    double setValue;
    double minCheck;
    double maxCheck;
    int m_time;
    char comment[512];
	char range[512]=" ";
    const char* dlogName = "Channel to Channel";
    tester->DLogTestTitle("Channel to Channel");
	BOOL passFlag = TRUE;
    int channels = ovi->ChannelCount(slot);
	int halfChannels = channels / 2;

        ovi->ConnectLocalGroundSense(slot, VI_RELAY_CLOSE);
    	int i;
   	    for (i = 1 ; i <= halfChannels ; i++){
			ovi->SetVoltage (slot, i, 0.0, 0.000005, -0.000005, OVI_RANGE_5UA);
			
		}
    	for (i = halfChannels + 1 ; i <= channels ; i++){
			ovi->SetCurrent (slot, i, -4.5e-6, 3.0, -3.0, OVI_RANGE_5UA);
			
		}
   	    for (i = 1 ; i <= halfChannels ; i++)
        {
	    	int j;
            for (j = OVI_RANGE_1A ; j < VI_RANGE_MAX ; j++)
            if (ovi->IsRangeValid(slot, (VI_RANGES) j))
            {
                maxRange = ovi->RangeMaximum((VI_RANGES) j);
                if (j == OVI_RANGE_1A)
				    maxRange /= 4;
                setValue = maxRange - (maxRange / 10);
                minCheck = maxRange - (maxRange / 5);
                maxCheck = maxRange;
                sprintf(comment," Channel %d to channel %d, %s", i, i + halfChannels, range);
        		m_time = 5;
                if (j == OVI_RANGE_5UA)
	            	m_time = 40;
    		/* close relays */
				ovi->SetRelays(slot, i,				   VI_RELAY_CLOSE, VI_RELAY_CALIBRATION);
				ovi->SetRelays(slot, i + halfChannels, VI_RELAY_CLOSE, VI_RELAY_CALIBRATION);
	    	    WaitmSec (m_time);

                ovi->SetCurrent (slot, i + halfChannels, -setValue, 5.0, -5.0, (VI_RANGES) j); // was 16.0, -16.0
				
	    		ovi->SetVoltage (slot, i, 0.0, maxRange, -maxRange, (VI_RANGES) j);
				
    	    	WaitmSec (m_time);
				ovi->MeasureCurrent (slot, i, &measured1, 1, 1);
            	passFlag &= tester->DLog(j==OVI_RANGE_1A ? abs(OVICHK_AUTONUM) : OVICHK_AUTONUM, dlogName, measured1, minCheck, maxCheck, U_A, comment, slot, i);

                ovi->SetCurrent (slot, i + halfChannels, setValue, 5.0, -5.0, (VI_RANGES) j);
				
	        	WaitmSec (m_time);
				ovi->MeasureCurrent (slot, i, &measured1, 1, 1);
        	    passFlag &= tester->DLog(OVICHK_AUTONUM, dlogName, measured1, -maxCheck, -minCheck, U_A, comment, slot, i);
                ovi->SetCurrent (slot, i + halfChannels, 0.0, 5.0, -5.0, OVI_RANGE_5UA);
				
	        	WaitmSec (m_time);
				ovi->SetRelays(slot, i,				   VI_RELAY_OPEN, VI_RELAY_CALIBRATION);
				ovi->SetRelays(slot, i + halfChannels, VI_RELAY_OPEN, VI_RELAY_CALIBRATION);
            }
    	} /* of for loop */


    	for (i = halfChannels + 1 ; i <= channels ; i++){
            ovi->SetVoltage (slot, i, 0.0, 0.00005, -0.00005, OVI_RANGE_50UA);
			
			}
			for (i = 1 ; i <= halfChannels ; i++){
				ovi->SetCurrent (slot, i, -4.5e-6, 5.0, -5.0, OVI_RANGE_50UA);
				
			}
       	for (i = 1 ; i <= halfChannels ; i++)
        {
            for (int j = OVI_RANGE_1A ; j < VI_RANGE_MAX ; j++)
            if (ovi->IsRangeValid(slot, (VI_RANGES) j))
            {
                maxRange = ovi->RangeMaximum((VI_RANGES) j);
                if (j == OVI_RANGE_1A)
			    	maxRange /= 4;
                setValue = maxRange - (maxRange / 10);
                minCheck = maxRange - (maxRange / 5);
                maxCheck = maxRange;
                sprintf(comment,"Channel %d to channel %d, %s", i + halfChannels, i, "");
        		m_time = 5;
                if (j == OVI_RANGE_5UA)
	            	m_time = 40;
    		/* close relays */
				ovi->SetRelays(slot, i,				   VI_RELAY_CLOSE, VI_RELAY_CALIBRATION);
				ovi->SetRelays(slot, i + halfChannels, VI_RELAY_CLOSE, VI_RELAY_CALIBRATION);
	    	    WaitmSec (m_time);

                ovi->SetCurrent (slot, i, -setValue, 5.0, -5.0, (VI_RANGES) j);
				
	    		ovi->SetVoltage (slot, i + halfChannels, 0.0, maxRange, -maxRange, (VI_RANGES) j);
				
	        	WaitmSec (m_time);
				ovi->MeasureCurrent (slot, i + halfChannels, &measured1, 1, 1);
        	    passFlag &= tester->DLog(j==OVI_RANGE_1A ? abs(OVICHK_AUTONUM) : OVICHK_AUTONUM, dlogName, measured1, minCheck, maxCheck, U_A, comment, slot, i);

                ovi->SetCurrent (slot, i, setValue, 5.0, -5.0, (VI_RANGES) j);
				
	        	WaitmSec (m_time);
				ovi->MeasureCurrent (slot, i + halfChannels, &measured1, 1, 1);
        	    passFlag &= tester->DLog(OVICHK_AUTONUM, dlogName, measured1, -maxCheck, -minCheck, U_A, comment, slot, i);
                ovi->SetCurrent (slot, i, 0.0, 5.0, -5.0, OVI_RANGE_5UA);
				
	        	WaitmSec (m_time);
				ovi->SetRelays(slot, i,				   VI_RELAY_OPEN, VI_RELAY_CALIBRATION);
				ovi->SetRelays(slot, i + halfChannels, VI_RELAY_OPEN, VI_RELAY_CALIBRATION);
            }
        }  /* of for loop */
        ovi->ConnectLocalGroundSense(slot, VI_RELAY_OPEN);


	g_passFlag &= passFlag;
	return passFlag;
}

bool TestADCSampling( UINT slot)
{
	tester->DLogTestTitle("ADC Sampling");

	// Ramp for Vi16/OVI (-15 to +15)
	const int numSamples     =  4000; // Number of samples to collect
	const int testCount      =   500; // Number we actually look at
	double rampLow           = -15.0;
	double rampHigh          =  15.0;
	double iclamp            = 1.03 uA; // Clamp value controls the ramp rate
	double target            = 12.0 mV; // deltaV for one step
	double sample_tolerance  = 11.5 mV;

    double result[numSamples];
    char seqName[10] = "seqADC";
	BOOL passFlag = TRUE;

	double samplePeriod = SAMPLE_PERIOD_MINIMUM;

	WaitmSec(20);
	ovi->GateOn (slot, 1);
	ovi->SetVoltage (slot, 1, rampLow, 50 uA, -50 uA, OVI_RANGE_50UA);
	WaitmSec(20);
	ovi->SetVoltage (slot, 1, rampLow, iclamp, -iclamp, OVI_RANGE_5UA);
	ovi->SetMeasure (slot, 1, VI_MODE_VOLTAGE, VI_RANGE_16V);
	WaitmSec(2);

	//sequencer used for spr 120182 which stems back to spr 103841
	StiIDriver::ClearSequencer();       
	tester->StartSequenceRecording(seqName);
	ovi->SetVoltage (slot, 1, rampHigh, iclamp, -iclamp, OVI_RANGE_5UA);
	ovi->SetMeasure (slot, 1, VI_MODE_VOLTAGE, VI_RANGE_16V);
	WaituSec(100);
	ovi->MeasureSetup(slot, 1, VI_MODE_VOLTAGE, VI_INTERNAL, numSamples, samplePeriod, SYNCBUS_LINE_DISABLED, TRUE);
	tester->EndSequenceRecording();
	tester->StartSequence(seqName);
	tester->WaitForSequencer();
	StiIDriver::AbortSequence();

	ovi->ReadMeasured(slot, result, numSamples);

	double stepDelta[testCount];
	double lo_limit          = target - sample_tolerance;
	double hi_limit          = target + sample_tolerance;

	bool logADCSamples = tester->GetModeVarBool("logADCSampleValues");
	int risingSamples = 0;
	int identicalSamples = 0;
	for (int i = 0 ; i < testCount ; i++)
	{
		double delta = result[i+1] - result[i];
		stepDelta[i] = delta;
		if (delta == 0.0) {
			identicalSamples++;
		}
		if (delta > 0) {
			risingSamples++;
		}
		if (logADCSamples)
		{
			char comment[256];
			sprintf(comment, "Sample %d to %d delta", i, i+1);
			passFlag &= tester->DLog(1, comment, delta, lo_limit, hi_limit, U_V, NULL, slot, 0);
		}
	}

	passFlag &= tester->DLog (10, "Num of Rising Steps" ,
		risingSamples, testCount, testCount, U_NULL, NULL, slot, 0);

	double stepSize; // Depends on uncalibrated current limit
	double variance; // Noise in the step size
	ComputeMeanAndStddev(stepDelta, testCount, &stepSize, &variance);

	bool logNoise = tester->GetModeVarBool("logADCSampleNoise");
	if (logNoise || logADCSamples)
	{
		passFlag &= tester->DLog (20, "Num of Identical Samples",
			identicalSamples, 0, 0, U_NULL, NULL, slot, 0);

		passFlag &= tester->DLog (90, "Average Step",
			stepSize, lo_limit, hi_limit, U_V, NULL, slot, 0);
	}

	// This logs noise in the samples.
	// It is an info-only test, with extremely loose limits.
	// (Set the mode variable below, to enable it)
	//
	// The typical value here is observed; once we have a large sample set,
	// the typical noise can be adjusted to match the mean of the noise.
	//
	// This test will fail if the ramp has more than 37 times the typical amount of noise,
	// therefore it will have low Cpk (under 2.0) if the instrument has more than 7 times
	// the typical amount of noise.
	//
	// The low-limit is negative to keep the histogram centered.

	if (logNoise) {
		double typical_noise      = 0.9 mV;
		double variance_tolerance = 36.0 * typical_noise;
		double hi_noise = typical_noise + variance_tolerance;
		double lo_noise = typical_noise - variance_tolerance;

		passFlag &= tester->DLog (91, "Noise", variance, lo_noise, hi_noise, U_V, NULL, slot, 0);
	}

	ovi->SetVoltage (slot, 1, 0.0, 5.0e-6, -5.0e-6, OVI_RANGE_5UA);
	WaitmSec(1);

	g_passFlag &= passFlag;
	return passFlag;
}

bool TestModulation( UINT slot)
{
	double measured1;
	int m_time;
    //char comment[512];
    const char* dlogName = "Modulation";

    if (ovi->IsVi16(slot))
        return true;

    int startChannel = 1;
    int lastChannel  = ovi->ChannelCount(slot);
    int channelParm  = GetChannelParameter(slot);
    if (channelParm)
        startChannel = lastChannel = channelParm;
    tester->DLogTestTitle("Modulation");
	BOOL passFlag = TRUE;
	m_time = 5;
    UINT sbaSlot = SbaSlotForCageSlot(slot);

        ovi->ConnectLocalGroundSense(slot, VI_RELAY_CLOSE);

    	int i;
   	    for (i = 1 ; i <= OVI_PINS ; i++){
    	    ovi->SetVoltage (slot, i, 0.0, 0.005, -0.005, OVI_RANGE_5MA);
			
		}
    	ovi->WriteRegister ( slot, ANALOG_BUS_RELAYS, 0x0007); /* +Modu, Chan2 Sense to AB4   -Modu to AB3*/ 

		/* close MOD_GS  ??   analog 3 to forceh_cal */
//        sba->SetBusRelays(slot, 0xEFEF);           /* SBA */
        sba->SetAnalogToCalRelayState (sbaSlot, ABUS_LINE_3, CAL_FORCE_HIGH, SBA_RELAY_CLOSE);
       	for (i = startChannel ; i <= lastChannel ; i++)
    	{
		    if ( i != 2 )
	        {
		  
            //sprintf(comment," Channel %d", i);
    		/*  measure V */
    		ovi->WriteRegister ( slot, MUX_CONTROL_REGISTER, (0x0600 + (i - 1)));
    
			/* turn on norm modulation */
    		ovi->WriteRegister ( slot, CHANNEL_CONTROL_BASE + i - 1, 0x10EB);
    		WaitmSec (m_time);
            ovi->MeasureVoltage (slot, i, &measured1, 1, 1);
			passFlag &= tester->DLog(abs(OVICHK_AUTONUM), dlogName, measured1, -0.2, 0.2, U_V, "Turn on norm modulation", slot, i);
		
    		/* turn on inv modulation */
    		ovi->WriteRegister ( slot, CHANNEL_CONTROL_BASE + i - 1, 0x08EB);	
    		WaitmSec (m_time);
	        ovi->MeasureVoltage (slot, i, &measured1, 1, 1);
			passFlag &= tester->DLog(OVICHK_AUTONUM, dlogName, measured1, -0.2, 0.2, U_V, "Turn on inv modulation", slot, i);
	
    		/* turn on norm modulation */
    		ovi->WriteRegister ( slot, CHANNEL_CONTROL_BASE + i - 1, 0x10EB);	
    		ovi->SetVoltage (slot, 2, 9.0, 0.005, -0.005, OVI_RANGE_5MA);        /*  9.0 * 1.6 = 14.4  */  
    		WaitmSec (m_time);
			ovi->MeasureVoltage (slot, i, &measured1, 1, 1);
    		passFlag &= tester->DLog(OVICHK_AUTONUM, dlogName, measured1, 6.0, 7.5, U_V, "Turn on norm modulation", slot, i);
    
    		/* close MOD_GS  ??   analog 3 to forceh_cal */
			if ( i == 1)
				ovi->SetRelays(slot, 3,	VI_RELAY_CLOSE, VI_RELAY_CALIBRATION);
    		else
				ovi->SetRelays(slot, 1,	VI_RELAY_CLOSE, VI_RELAY_CALIBRATION);
    		
			WaitmSec (m_time);
			ovi->MeasureVoltage (slot, i, &measured1, 1, 1);
			passFlag &= tester->DLog(OVICHK_AUTONUM, dlogName, measured1, 12.0, 15.0, U_V, "Turn on norm modulation", slot, i);
    
    		/* turn on inv modulation */
    		ovi->WriteRegister ( slot, CHANNEL_CONTROL_BASE + i - 1, 0x08EB);
    		WaitmSec (m_time);
			ovi->MeasureVoltage (slot, i, &measured1, 1, 1);
    		passFlag &= tester->DLog(OVICHK_AUTONUM, dlogName, measured1, -15.0, -12.0, U_V, "Turn on inv modulation", slot, i);
    
    		/* turn on norm modulation */
			ovi->WriteRegister ( slot, CHANNEL_CONTROL_BASE + i - 1, 0x10EB);
			ovi->SetVoltage (slot, 2, -9.0, 0.005, -0.005, OVI_RANGE_5MA);        /*  9.0 * 1.6 = 14.4  */  
    		WaitmSec (m_time);
			ovi->MeasureVoltage (slot, i, &measured1, 1, 1);
    		passFlag &= tester->DLog(OVICHK_AUTONUM, dlogName, measured1, -15.0, -12.0, U_V, "Turn on norm modulation", slot, i);
			
			/* turn on inv modulation */
			ovi->WriteRegister ( slot, CHANNEL_CONTROL_BASE + i - 1, 0x08EB);
    		WaitmSec (m_time);
			ovi->MeasureVoltage (slot, i, &measured1, 1, 1);
    		passFlag &= tester->DLog(OVICHK_AUTONUM, dlogName, measured1, 12.0, 15.0, U_V, "Turn on inv modulation", slot, i);
    
			/* turn off modulation */
    		ovi->WriteRegister ( slot, CHANNEL_CONTROL_BASE + i - 1, 0x18EB);
    		/* close MOD_GS  ??   analog 3 to forceh_cal */
			if ( i == 1)
				ovi->SetRelays(slot, 3,	VI_RELAY_OPEN, VI_RELAY_CALIBRATION);
    		else
				ovi->SetRelays(slot, 1,	VI_RELAY_OPEN, VI_RELAY_CALIBRATION);
    
			ovi->SetVoltage (slot, 2, 0.0, 0.005, -0.005, OVI_RANGE_5MA);
		    } /* if !=1 */
    	}
    
    	ovi->SetVoltage (slot, 1, 0.0, 0.005, -0.005, OVI_RANGE_5MA);
		ovi->SetVoltage (slot, 2, 0.0, 0.005, -0.005, OVI_RANGE_5MA);
		ovi->WriteRegister ( slot, ANALOG_BUS_RELAYS, 0x000D);
	    /* connect AB2 to AB4 on SBA */
//        sba->SetBusRelays(slot, 0xC7EF);
        sba->SetCalBusRelay (sbaSlot, SBA_RELAY_HI_SENSE_ANA4, SBA_RELAY_CLOSE);
        sba->SetCalBusRelay (sbaSlot, SBA_RELAY_HI_SENSE_ANA2, SBA_RELAY_CLOSE);
        // channel 2
        i = 2;
        //sprintf(comment," Channel %d", i);
		/*  measure V */
    	ovi->WriteRegister ( slot, MUX_CONTROL_REGISTER, (0x0600 + (i - 1)));
    
    	/* turn on norm modulation */
		ovi->WriteRegister ( slot, CHANNEL_CONTROL_BASE + i - 1, 0x10EB);
		WaitmSec (m_time);
		ovi->MeasureVoltage (slot, i, &measured1, 1, 1);
    	passFlag &= tester->DLog(abs(OVICHK_AUTONUM), dlogName, measured1, -0.2, 0.2, U_V, "Turn on norm modulation", slot, i);
    
		/* turn on inv modulation */
		ovi->WriteRegister ( slot, CHANNEL_CONTROL_BASE + i - 1, 0x08EB);	
		WaitmSec (m_time);
		g_pmu->measure(slot, i, &measured1);

        ovi->MeasureVoltage (slot, i, &measured1, 1, 1);
    	passFlag &= tester->DLog(OVICHK_AUTONUM, dlogName, measured1, -0.2, 0.2, U_V, "Turn on inv modulation", slot, i);
    
    	/* turn on norm modulation */
		ovi->WriteRegister ( slot, CHANNEL_CONTROL_BASE + i - 1, 0x10EB);	
    	ovi->SetVoltage (slot, 1, 9.0, 0.005, -0.005, OVI_RANGE_5MA);        /*  9.0 * 1.6 = 14.4  */  
    	WaitmSec (m_time);
		ovi->MeasureVoltage (slot, i, &measured1, 1, 1);
		passFlag &= tester->DLog(OVICHK_AUTONUM, dlogName, measured1, 6.0, 7.5, U_V, "Turn on norm modulation", slot, i);
	
    	/* close MOD_GS  ??   analog 3 to forceh_cal */
        ovi->SetRelays(slot, 3,	VI_RELAY_CLOSE, VI_RELAY_CALIBRATION);
    	
		WaitmSec (m_time);
	    ovi->MeasureVoltage (slot, i, &measured1, 1, 1);
		passFlag &= tester->DLog(OVICHK_AUTONUM, dlogName, measured1, 12.0, 15.0, U_V, "Turn on norm modulation", slot, i);
    
    	/* turn on inv modulation */
    	ovi->WriteRegister ( slot, CHANNEL_CONTROL_BASE + i - 1, 0x08EB);
    	WaitmSec (m_time);
	    ovi->MeasureVoltage (slot, i, &measured1, 1, 1);
    	passFlag &= tester->DLog(OVICHK_AUTONUM, dlogName, measured1, -15.0, -12.0, U_V, "Turn on inv modulation", slot, i);
    
    	/* turn on norm modulation */
		ovi->WriteRegister ( slot, CHANNEL_CONTROL_BASE + i - 1, 0x10EB);
		ovi->SetVoltage (slot, 1, -9.0, 0.005, -0.005, OVI_RANGE_5MA);        /*  9.0 * 1.6 = 14.4  */  
    	WaitmSec (m_time);
        ovi->MeasureVoltage (slot, i, &measured1, 1, 1);
    	passFlag &= tester->DLog(OVICHK_AUTONUM, dlogName, measured1, -15.0, -12.0, U_V, "Turn on norm modulation", slot, i);
		
		/* turn on inv modulation */
	    ovi->WriteRegister ( slot, CHANNEL_CONTROL_BASE + i - 1, 0x08EB);
    	WaitmSec (m_time);
        ovi->MeasureVoltage (slot, i, &measured1, 1, 1);
    	passFlag &= tester->DLog(OVICHK_AUTONUM, dlogName, measured1, 12.0, 15.0, U_V, "Turn on inv modulation", slot, i);
    
		/* turn off modulation */
    	ovi->WriteRegister ( slot, CHANNEL_CONTROL_BASE + i - 1, 0x18EB);
		ovi->SetRelays(slot, 3,	VI_RELAY_OPEN, VI_RELAY_CALIBRATION);
    
    	ovi->SetVoltage (slot, 2, 0.0, 0.005, -0.005, OVI_RANGE_5MA);
	    ovi->WriteRegister ( slot, ANALOG_BUS_RELAYS, 0x003F); /* open Modu relays */
        ovi->ConnectLocalGroundSense(slot, VI_RELAY_OPEN);
		
        sba->SetCalBusRelay (sbaSlot, SBA_RELAY_HI_SENSE_ANA4, SBA_RELAY_OPEN);
        sba->SetCalBusRelay (sbaSlot, SBA_RELAY_HI_SENSE_ANA2, SBA_RELAY_OPEN);
        sba->SetAnalogToCalRelayState (sbaSlot, ABUS_LINE_3, CAL_FORCE_HIGH, SBA_RELAY_OPEN);

   	g_passFlag &= passFlag;
	return passFlag;
}


static int GetSyncBusLineParameter(UINT slot)
{
//------------------------------------------------------------------------------------------------
// First look at Test Function's channel parameter.  
// If it is not set, then look at global channel parameter.
//------------------------------------------------------------------------------------------------
    int line = 0;
    line = tester->GetParmInt("Line");
    if (line != 0)
    {
        if (line > SYNCBUS_LINE_8 + 1)
        {
            tester->DLogTestMessage(1, "Invalid synchbus line number (%d)", line);
            line = 0;
        }
        if (line < 0)
            line = 0;
    }
    return line;
}

#define MODE2_COUNT 15
static bool MeasureWithMode2(UINT slot, SYNCBUS_LINE line)
{
    char comment[128];
    STEPREG count;
    bool passFlag = true;
    UINT channel = (line + 4) % 8;
    channel++;

    ovi->SetVoltage(slot, channel,  8.0, 0.0005, -0.0005, VI_RANGE_500UA);
	
    ovi->MeasureSetup(slot, channel, VI_MODE_VOLTAGE, VI_ASYNC_TRIGGER, MODE2_COUNT, 5 ms, line);
    WaitmSec(10);
    sba->SyncBusCPUTrigger(slot, line);
    WaitmSec((MODE2_COUNT + 1) * 5);
    double volts = ovi->ReadMeasuredAverage(slot); // SPR 142993, 154728
    ovi->ReadRegister(slot, SAMPLE_COUNT, &count);
    sprintf (comment, "Line %d", line + 1);
    passFlag &= tester->DLog(abs(OVICHK_AUTONUM), "Mode 2 Count", count, MODE2_COUNT, MODE2_COUNT, U_INT, comment, slot, channel);
    passFlag &= tester->DLog(OVICHK_AUTONUM, "Mode 2 Value", volts, 7.6, 8.4, U_V, comment, slot, channel);
    ovi->SetVoltage(slot, channel,  0.0, 0.0005, -0.0005, VI_RANGE_500UA);
	

    g_passFlag &= passFlag;
	return passFlag;
}

#define MODE3_COUNT 5
static bool MeasureWithMode3(UINT slot, SYNCBUS_LINE line)
{
    char comment[128];
    int i;
    bool passFlag = true;
    STEPREG count;
    UINT channel = (line + 2) % 8;
    channel++;

    ovi->SetVoltage(slot, channel,  8.0, 0.0005, -0.0005, VI_RANGE_500UA);
	
    ovi->MeasureSetup(slot, channel, VI_MODE_VOLTAGE, VI_SYNC, MODE3_COUNT, 5 ms, line);
    WaitmSec(10);
    for (i = 0 ; i < MODE3_COUNT ; i++)
    {
        sba->SyncBusCPUTrigger(slot, line);
        WaitmSec(3);
        ovi->ReadRegister(slot, SAMPLE_COUNT, &count);
        sprintf (comment, "Line %d", line + 1);
        passFlag &= tester->DLog(i==0 ? abs(OVICHK_AUTONUM) : OVICHK_AUTONUM, "Mode 3 Count", count, i+1, i+1, U_INT, comment, slot, channel);
    }
    double volts = ovi->ReadMeasuredAverage(slot);
    passFlag &= tester->DLog(OVICHK_AUTONUM, "Mode 3 Value", volts, 7.6, 8.4, U_V, comment, slot, channel);
    ovi->SetVoltage(slot, channel,  0.0, 0.0005, -0.0005, VI_RANGE_500UA);
	
    g_passFlag &= passFlag;
	return passFlag;
}

bool TestSyncBus (UINT slot)
{
	bool passFlag = true;
    int i;

    tester->DLogTestTitle("Synchronous Bus, Mode 2");

    int startLine = 1;
    int lastLine  = 8;
    int lineParm  = GetSyncBusLineParameter(slot);
    if (lineParm)
        startLine = lastLine = lineParm;
    startLine--;
    lastLine--;
    ovi->ConnectLocalGroundSense(slot, VI_RELAY_CLOSE);
    for (i = startLine ; i <= lastLine ; i++)
         passFlag &= MeasureWithMode2(slot, (SYNCBUS_LINE) i);
    tester->DLogTestTitle("Synchronous Bus, Mode 3");
    for (i = startLine ; i <= lastLine ; i++)
         passFlag &= MeasureWithMode3(slot, (SYNCBUS_LINE) i);
    ovi->ConnectLocalGroundSense(slot, VI_RELAY_OPEN);


    g_passFlag &= passFlag;
	return passFlag;
}

bool TestAlarms (UINT slot)
{
	bool passFlag = true;
	int i;
	const char *dlogName = "Alarms";
	tester->DLogTestTitle("Alarms");

	int startChannel = 1;
	int lastChannel  = ovi->ChannelCount(slot);
	int channelParm  = GetChannelParameter(slot);
	if (channelParm)
		startChannel = lastChannel = channelParm;

	ovi->ConnectLocalGroundSense(slot, VI_RELAY_CLOSE);

	for (i = startChannel ; i <= lastChannel ; i++)
	{
		// Discharge any stray capacitance
		ovi->MeasureSetup(slot, i, OVI_MODE_VOLTAGE, OVI_INTERNAL, 1, SAMPLE_PERIOD_MINIMUM, SYNCBUS_LINE_1);
		ovi->SetVoltage(slot, i, 0.0, 0.000400, -0.000400, OVI_RANGE_500UA);
		
	}
	WaitmSec(3);

	for (i = startChannel ; i <= lastChannel ; i++)
	{
		// Force 0V, should not have more than 100ua leakage.
		ovi->SetVoltage(slot, i, 0.0, 0.000100, -0.000100, OVI_RANGE_500UA);
	}
	WaitmSec(1);

	ovi->ClearClampAlarms(slot);
	ovi->ClearTemperatureAlarms(slot);

	STEPREG controlRegister;
	STEPREG alarmRegister;
	ovi->ReadRegister(slot, VI_CONTROL_STATUS, &controlRegister);
	ovi->ReadRegister(slot, ALARM_REGISTER, &alarmRegister);

	dlogName = "Clear Alarms";

	STEPREG errorBit = (controlRegister & 0x0200);
	BOOL passTest = tester->DLog (AUTONUM, dlogName,
		errorBit, 0x0000, 0x0000, U_HEX16, " CSR TempShutdown (bit 0x0200) after ClearTemperatureAlarms", slot, 0);   
	passFlag &= passTest;

	if (!passTest) {
		passFlag &= tester->DLog(AUTONUM, dlogName, 
			controlRegister, 0x0000, 0xffff, U_HEX16, " CSR full register content for debug", slot, 0);
	}

	/////////////// ALL ALARMS CLEARED ///////////////

	dlogName = "Alarm register";
	for (i = startChannel ; i <= lastChannel ; i++)
	{
		ovi->MeasureSetup(slot, i , OVI_MODE_VOLTAGE, OVI_INTERNAL, 1, SAMPLE_PERIOD_MINIMUM, SYNCBUS_LINE_1);
		ovi->SetVoltage(slot, i, 0.0, 0.000100, -0.000100, OVI_RANGE_500UA);
		
		WaitmSec (1);

		ovi->ReadRegister(slot, ALARM_REGISTER, &alarmRegister);
		passFlag &= tester->DLog(abs(AUTONUM*2), dlogName, 
			alarmRegister, 0x0000, 0x0000, U_HEX16, "After clear", slot, i);
	}

	ovi->ReadRegister(slot, VI_CONTROL_STATUS, &controlRegister);

	errorBit = (controlRegister & 0x0800);
	passTest = tester->DLog (AUTONUM, dlogName,
		errorBit, 0x0000, 0x0000, U_HEX16, "CSR AlarmError bit (bit 0x0800) after clear", slot, i);
	passFlag &= passTest;

	if (!passTest) {
		passFlag &= tester->DLog(AUTONUM, dlogName, 
			controlRegister, 0x0000, 0xffff, U_HEX16, "CSR full register content for debug", slot, i);
	}

	tester->DLogTestTitle("Alarms, Positive Error");

	dlogName = "Clamp Alarm";
	STEPREG expectAlarm;
	for (i = startChannel, expectAlarm = 1; i <= lastChannel; i++, expectAlarm <<= 2)
	{
		ovi->ClearClampAlarms(slot);
		ovi->SetCurrent(slot, i, 0.000300, 1.0, -1.0);
		
		WaitmSec (1);

		ovi->ReadRegister(slot, ALARM_REGISTER, &alarmRegister);

		passFlag &= tester->DLog (abs(AUTONUM), dlogName,
			alarmRegister, expectAlarm, expectAlarm, U_HEX16, "Positive clamp bit", slot, i);

		ovi->ReadRegister(slot, VI_CONTROL_STATUS, &controlRegister);

		STEPREG errorBit = (controlRegister & 0x0800);
		passTest = tester->DLog (AUTONUM, dlogName,
			errorBit, 0x0800, 0x0800, U_HEX16, "CSR AlarmError (bit 0x0800) test", slot, i);
		passFlag &= passTest;

		if (!passTest) {
			passFlag &= tester->DLog(AUTONUM, dlogName, 
				controlRegister, 0x0000, 0xffff, U_HEX16, "CSR full register content for debug", slot, i);
		}

		ovi->SetVoltage(slot, i, 0.0, 0.000300, -0.000300);
		
		WaitmSec (1);
	}

	tester->DLogTestTitle("Alarms, Negative Error");

	for (i = startChannel, expectAlarm = 2; i <= lastChannel; i++, expectAlarm <<= 2)
	{
		ovi->ClearClampAlarms(slot);
		ovi->SetCurrent(slot, i, -0.000300, 1.0, -1.0);
		
		WaitmSec (1);

		ovi->ReadRegister(slot, ALARM_REGISTER, &alarmRegister);

		passFlag &= tester->DLog(abs(AUTONUM), dlogName,
			alarmRegister, expectAlarm, expectAlarm, U_HEX16, "Negative Clamp bit", slot, i);

		ovi->ReadRegister(slot, VI_CONTROL_STATUS, &controlRegister);

		STEPREG errorBit = (controlRegister & 0x0800);
		BOOL passTest = tester->DLog (AUTONUM, dlogName,
			errorBit, 0x0800, 0x0800, U_HEX16, "CSR AlarmError (bit 0x0800) test", slot, i);
		passFlag &= passTest;

		if (!passTest) {
			passFlag &= tester->DLog(AUTONUM, dlogName, 
				controlRegister, 0x0000, 0xffff, U_HEX16, "CSR full register content for debug", slot, i);
		}

		ovi->SetVoltage(slot, i, 0.0, 0.000300, -0.000300);
		
		WaitmSec (1);
	}

	ovi->ConnectLocalGroundSense(slot, VI_RELAY_OPEN);

	g_passFlag &= passFlag;
	return passFlag;
}

bool TestDifferentialMeasure (UINT slot)
{
    int i,j;
    double result;
	BOOL passFlag = TRUE;
    char comment[512];
    int channels = ovi->ChannelCount(slot);

    tester->DLogTestTitle("Measure Differential");

        for (i = 1 ; i <= channels ; i++)
            for (j = 1 ; j <= channels ; j++)
                if (i != j)
                {
                    sprintf (comment, " Channels %d and %d.", i, j);

                	ovi->SetVoltage  (slot, i, 16.0, 0.003, -0.003, OVI_RANGE_5MA );
					
                	ovi->SetVoltage  (slot, j, 14.0, 0.003, -0.003, OVI_RANGE_5MA );
					
                	WaitmSec (3);
                	result = ovi->MeasureDifferential (slot, i, j);
            	    passFlag &=tester->DLog(abs(OVICHK_AUTONUM),"Measure Differential", result, 1.5, 2.5, U_V, comment, slot, j);

                	ovi->SetVoltage  (slot, i, -16.0, 0.003, -0.003, OVI_RANGE_5MA );
					
                	ovi->SetVoltage  (slot, j, -14.0, 0.003, -0.003, OVI_RANGE_5MA );
					
                	WaitmSec (3);
                	result = ovi->MeasureDifferential (slot, i, j);
            	    passFlag &=tester->DLog(OVICHK_AUTONUM,"Measure Differential", result, -2.5, -1.5, U_V, comment, slot, j);

					ovi->SetVoltage(slot,i,0.0,0.003,-0.003,OVI_RANGE_5MA);// SPR 78797
					
					ovi->SetVoltage(slot,j,0.0,0.003,-0.003,OVI_RANGE_5MA);
					
                }

	g_passFlag &= passFlag;
	return passFlag;
}


bool CheckAnalogRelays (UINT slot)
{

	
int m_time = 10;
double measure;
BOOL passFlag = TRUE;

    tester->DLogTestTitle("Analog Relays");
    UINT sbaSlot = SbaSlotForCageSlot(slot);
	//Check Analog 1 Relay
	sba->WriteRegister(sbaSlot, 0x0009,  0x0006);  //select Analog Bus to be measured on SBA board
	ovi->SetCurrent(slot,OVI_CHAN1,5e-6,1.00,-1.00,OVI_RANGE_50UA); //set current on OVI Channel 1 for 50ua at 1V	
	WaitmSec(5);	// SPR 78797

    sba->SetAnalogBusMeasureRelay (sbaSlot, SBA_RELAY_ANALOG1_OUT, SBA_RELAY_CLOSE);
    sba->SetAnalogBusMeasureRelay (sbaSlot, SBA_RELAY_ANALOG2_OUT, SBA_RELAY_CLOSE);
//	sba->WriteRegister(sbaSlot, 0x0024,  0x00FC);  //close  relays K18 and 19 on SBA
    sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_CLOSE);
    sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_GND,  SBA_RELAY_CLOSE);
//	sba->WriteRegister(SbaSlotForCageSlot(slot), 0x0023,  0xBEFF);  //close  relays K8 and 14 on SBA
	ovi->ConnectAnalogBus(slot,OVI_CHAN1,OVI_RELAY_CLOSE,OVI_RELAY_FORCE); //close Analog 1 relay
	WaitmSec (m_time);
	//measure = ovi->MeasureVoltage(slot,OVI_CHAN1);
	g_pmu->measure(slot, OVI_CHAN1, &measure);

    passFlag &= tester->DLog(OVICHK_AUTONUM, "   Analog 1 Relay", measure, -0.100, 0.100, U_V, NULL, slot, OVI_CHAN1);
	ovi->ConnectAnalogBus(slot,OVI_CHAN1,OVI_RELAY_OPEN,OVI_RELAY_FORCE); //open Analog 1 relay
    sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_OPEN);
    sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_GND,  SBA_RELAY_OPEN);
	
	//Check Analog 2 Relay
	ovi->ConnectAnalogBus(slot,OVI_CHAN1,OVI_RELAY_CLOSE,OVI_RELAY_SENSE);//close KRFS1A relay for analog 2 bus
    sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_SENSE_ANA2, SBA_RELAY_CLOSE);
    sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_SENSE_GND,  SBA_RELAY_CLOSE);
//	sba->WriteRegister(SbaSlotForCageSlot(slot), 0x0023,  0x7DFF);  //close  relays K9 & K15 on SBA
	ovi->SetCurrent(slot,OVI_CHAN2,5e-6,1.00,-1.00,OVI_RANGE_50UA); //set current on OVI Channel 2 for 50ua at 1V	
	WaitmSec (m_time);
	measure = ovi->MeasureVoltage(slot,OVI_CHAN1);
    passFlag &= tester->DLog(OVICHK_AUTONUM, "   Analog 2 Relay", measure, -0.100, 0.100, U_V, NULL, slot, OVI_CHAN1);
	ovi->ConnectAnalogBus(slot,OVI_CHAN1,OVI_RELAY_OPEN,OVI_RELAY_SENSE);//open analog 2
    sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_SENSE_ANA2, SBA_RELAY_OPEN);
    sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_SENSE_GND,  SBA_RELAY_OPEN);
//	sba->WriteRegister(SbaSlotForCageSlot(slot), 0x0023,  0xFFFF);  //open relays K16-19 on SBA
	
	//Check Analog 3 Relay
	ovi->ConnectAnalogBus(slot,OVI_CHAN2,OVI_RELAY_CLOSE,OVI_RELAY_FORCE);//close KRFF2A relay for analog 3 bus
    sba->SetAnalogBusMeasureRelay (sbaSlot, SBA_RELAY_ANALOG1_OUT, SBA_RELAY_OPEN);
    sba->SetAnalogBusMeasureRelay (sbaSlot, SBA_RELAY_ANALOG2_OUT, SBA_RELAY_OPEN);
//	sba->WriteRegister(SbaSlotForCageSlot(slot), 0x0024,  0x00FF);  //open  relays K16-19 on SBA
    sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_CLOSE);
    sba->SetCalBusRelay(sbaSlot, SBA_RELAY_HI_FORCE_ANA1, SBA_RELAY_CLOSE);
    sba->SetCalBusRelay(sbaSlot, SBA_RELAY_HI_FORCE_ANA3, SBA_RELAY_CLOSE);
    sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_GND,  SBA_RELAY_CLOSE);
//	sba->WriteRegister(SbaSlotForCageSlot(slot), 0x0023,  0xAAFF);  //close  relays K8,10,12 & K14 on SBA
	WaitmSec (m_time);
	measure = ovi->MeasureVoltage(slot,OVI_CHAN2);
    passFlag &= tester->DLog(OVICHK_AUTONUM, "   Analog 3 Relay", measure, -0.100, 0.100, U_V, NULL, slot, OVI_CHAN2);
	ovi->ConnectAnalogBus(slot,OVI_CHAN2,OVI_RELAY_OPEN,OVI_RELAY_FORCE);//open analog 3
	ovi->ConnectAnalogBus(slot,OVI_CHAN1,OVI_RELAY_OPEN,OVI_RELAY_SENSE);//open analog 2
	ovi->ConnectAnalogBus(slot,OVI_CHAN1,OVI_RELAY_OPEN,OVI_RELAY_FORCE);//open analog 1
    sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_OPEN);
    sba->SetCalBusRelay(sbaSlot, SBA_RELAY_HI_FORCE_ANA1, SBA_RELAY_OPEN);
    sba->SetCalBusRelay(sbaSlot, SBA_RELAY_HI_FORCE_ANA3, SBA_RELAY_OPEN);
    sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_GND,  SBA_RELAY_OPEN);

	//Check Analog 4 Relay
	ovi->ConnectAnalogBus(slot,OVI_CHAN2,OVI_RELAY_CLOSE,OVI_RELAY_SENSE);//close Analog 4 relay
    sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_SENSE_ANA2, SBA_RELAY_CLOSE);
    sba->SetCalBusRelay(sbaSlot, SBA_RELAY_HI_SENSE_ANA2, SBA_RELAY_CLOSE);
    sba->SetCalBusRelay(sbaSlot, SBA_RELAY_HI_SENSE_ANA4, SBA_RELAY_CLOSE);
    sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_SENSE_GND,  SBA_RELAY_CLOSE);
//	sba->WriteRegister(SbaSlotForCageSlot(slot), 0x0023,  0x55FF);  //close  relays K18 & 19 on SBA  
	WaitmSec (m_time);
	measure = ovi->MeasureVoltage(slot,OVI_CHAN2);
	passFlag &= tester->DLog(OVICHK_AUTONUM, "   Analog 4 Relay", measure, -0.100, 0.100, U_V, NULL, slot, OVI_CHAN2);
    sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_SENSE_ANA2, SBA_RELAY_OPEN);
    sba->SetCalBusRelay(sbaSlot, SBA_RELAY_HI_SENSE_ANA2, SBA_RELAY_OPEN);
    sba->SetCalBusRelay(sbaSlot, SBA_RELAY_HI_SENSE_ANA4, SBA_RELAY_OPEN);
    sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_SENSE_GND,  SBA_RELAY_OPEN);

	ovi->ConnectAnalogBus(slot,OVI_CHAN2,OVI_RELAY_OPEN,OVI_RELAY_SENSE);

	g_passFlag &= passFlag;
	return passFlag;
}


bool InitializeChecker (UINT slot)
{
//	No title needed (nothing datalogged)

    g_passFlag = TRUE;

	ovi->BoardInit(slot);
	
	ovi->GateOn(slot);
	sba->BoardInit (SbaSlotForCageSlot(slot));

	ovi->WriteRegister (slot, AVERAGE_DELAY, 0x002A);  /* 5.04uS */
	ovi->WriteRegister (slot, AVERAGE_NUMBER, 0x0001);  /* 1 sample */

    StiViBoard* oviBoard = (StiViBoard*) ovi->GetBoard(slot);
	if (oviBoard)
	{
		g_calibrationState = oviBoard->GetCalibrated();
		oviBoard->SetCalibrated(CCV_NOT_RUN);
	}

	return true;
}

void CleanupChecker (UINT slot)
{
	ovi->GateOff    (slot);
	ovi->BoardInit  (slot);
	sba->BoardInit  (SbaSlotForCageSlot(slot));
    StiViBoard* oviBoard = (StiViBoard*) ovi->GetBoard(slot);
	if (oviBoard && g_calibrationState != CCV_NONE)
	{
		oviBoard->SetCalibrated(g_calibrationState);
		g_calibrationState = CCV_NONE;
	}
}
