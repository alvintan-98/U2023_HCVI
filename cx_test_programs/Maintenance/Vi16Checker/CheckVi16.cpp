// Copyright (c) 2005 LTX Inc.
// All Rights Reserved



#include "LbSupport.h"
#include "CheckVi16.h"

#include "Ovi/OviIDriver.h"

#ifndef    WIN32
#include <Multipliers.h>        // For mA, uA, etc.  Should be last #include
#endif /* !WIN32 */


static CCV_STATE g_calibrationState = CCV_NONE;

bool g_passFlag = false;

static double g_gB;  // global guard band

CCV_STATE TestEEProm (UINT slot)
{
	BOOL passFlag = TRUE;
	int minRev = 5;  // VI16 only, not the VI16B

	tester->DLogTestTitle("Vi16 EEPROM Test");
	ovi->BoardInit (slot);
	WaitmSec (10);

	StiFlashHeader eeprom;
	if (ovi->ReadEEPromHeader (slot, eeprom) == STISTATUS_ERROR)
	{
		tester->DLogFailMessage(slot, 0, AUTONUM, "ID EEPROM", "NOT PROGRAMMED");
		passFlag = FALSE;
	}
	else 
	{
		LbLogHeader(slot, "Vi16", eeprom);
		passFlag &= tester->DLog (AUTONUM, "Hardware Revision", atoi(eeprom.GetBoardRevision ()), minRev, 99, U_INT, NULL, slot, 0);
	}

	g_passFlag &= passFlag;
	return passFlag ? CCV_PASSED : CCV_FAILED;
}

CCV_STATE TestThermometer (UINT slot)
{
	BOOL passFlag = TRUE;
	double l_lim = 10.0, u_lim = 70.0;

	tester->DLogTestTitle("Vi16 Thermometer Test");
	if (tester->GetModeVarBool ("FactoryTestMode"))
	{
		l_lim = 18.0;
		u_lim = 30.0;
	}

	ovi->InitDtt (slot);

	double temp = ovi->ReadTemperature (slot); 
	passFlag &= tester->DLog (VI16CK_AUTONUM, "Temperature", temp, l_lim, u_lim, U_deg_C, NULL, slot, 0);

	g_passFlag &= passFlag;
	return passFlag ? CCV_PASSED : CCV_FAILED;
}

CCV_STATE TestFPGA (UINT slot)
{
	BOOL passFlag = TRUE;
    int minRev, maxRev = 255;

	STEPREG fpgaRev = ovi->ReadInterfaceFpgaRev (slot);

    if (ovi->IsVi16(slot))
        minRev = 2;
    else if (fpgaRev >= 20)
        minRev = 21;
    else
    {
        minRev = 5;
        maxRev = 19;
    }

	tester->DLogTestTitle("Vi16 FPGA Test");
    passFlag &= tester->DLog (VI16CK_AUTONUM, "FPGA Rev", fpgaRev, minRev, maxRev, U_INT, NULL, slot, 0);

	g_passFlag &= passFlag;
	return passFlag ? CCV_PASSED : CCV_FAILED;
}


CCV_STATE TestDiagRegisters (UINT slot)
{
//  FIFO readback
//	(W) FIFO Empty(reset), FIFO Not Empty, FIFO Not Full, FIFO Full
//	(R) FIFO Not Empty, FIFO Empty

	USHORT data1 = 1;
	USHORT rdata1;
	USHORT data[4096], rdata[4096];
	USHORT id1, id2, id3, id4;
	int i;  //, passFlag;
	BOOL passFlag = TRUE;
	STEPREG wdata, r_data;  // for VI 16B
	const char* DiagRegTestName = "Vi16 Diagnostic Register Test";

	tester->DLogTestTitle(DiagRegTestName);
	ovi->BoardInit (slot);
	WaitmSec (10);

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
	for (i = 0 ; i < 16 ; i++)
	{
		ovi->WriteRegister ( slot, ADC_DIAGNOSTICS, data1);	
		ovi->WriteRegister ( slot, VI_CONTROL_STATUS, 0x01C0); /* clock fifo */
		ovi->WriteRegister ( slot, VI_CONTROL_STATUS, 0x0140);
		data1 += 0x1111;
	}

	ovi->WriteRegister ( slot, VI_CONTROL_STATUS, 0x0040); /* disable diag reg */
	
	/* First Piped read throw away  */
	ovi->ClearPipeLine (slot, DATAFIFO);
	for (i = 0 ; i < 16 ; i++)
		ovi->ReadRegister( slot, DATAFIFO, &rdata[i], FALSE);

	/* board reset */
	ovi->WriteRegister ( slot, VI_CONTROL_STATUS, 0x8000);

	ovi->WriteRegister ( slot, VI_CONTROL_STATUS, 0x1000);  /* reset FIFO */ 
	ovi->WriteRegister ( slot, VI_CONTROL_STATUS, 0x0000);

	/* disable adc enable diag reg */
	ovi->WriteRegister ( slot, VI_CONTROL_STATUS, 0x0140);

	data1 = 0;
	for (i = 0 ; i < 4096 ; i++)
	{
		data[i] = data1;
		ovi->WriteRegister ( slot, ADC_DIAGNOSTICS, data[i]);	
		ovi->WriteRegister ( slot, VI_CONTROL_STATUS, 0x01C0); /* clock fifo */
		ovi->WriteRegister ( slot, VI_CONTROL_STATUS, 0x0140);
		data1 += 1;
	}

	ovi->WriteRegister ( slot, VI_CONTROL_STATUS, 0x0040); /* disable diag reg */
	
	/* First Piped read throw away  */
	ovi->ClearPipeLine (slot, DATAFIFO);

	for (i = 0 ; i < 4096 ; i++)
	{
		ovi->ReadRegister(slot, DATAFIFO, &rdata[i], FALSE);
		passFlag &= tester->DLog (VI16CK_AUTONUM, "FIFO 4K Readback", rdata[i], data[i], data[i], U_HEX16, NULL, slot, 0);
	}

	tester->DLogTestMessage(0, "Diagnostic Register Test: All reads");

	ovi->WriteRegister ( slot, VI_CONTROL_STATUS, 0x0000);
	ovi->BoardInit( slot);
	WaitmSec (10);
	//ovi->GateOn(slot);  // GateOn when needed 

	if (tester->GetModeVarBool ("FactoryTestMode"))  // or (ovi->IsVi16B(slot))
	{
		const char* FIFORegTestName = "Vi16 FIFO Control Register Test";
		tester->DLogTestTitle(FIFORegTestName);

		// start of FIFO control testing
		ovi->WriteRegister (slot, VI_CONTROL_STATUS, 0x0140);
		ovi->WriteRegister (slot, VI_CONTROL_STATUS, 0x1140);  // reset FIFO 
		ovi->WriteRegister (slot, VI_CONTROL_STATUS, 0x0140);
		ovi->ReadRegister (slot, VI_CONTROL_STATUS, &r_data);  //, FALSE);
		passFlag &= tester->DLog (VI16CK_AUTONUM, "Write FIFO Empty", r_data, 0x2140, 0x2140, U_HEX16, NULL, slot, 0);

		ovi->WriteRegister (slot, ADC_DIAGNOSTICS, 0x0);	
		ovi->WriteRegister (slot, VI_CONTROL_STATUS, 0x01C0); // clock fifo (addr 0x0000)
		ovi->WriteRegister (slot, VI_CONTROL_STATUS, 0x0140);
		ovi->ReadRegister (slot, VI_CONTROL_STATUS, &r_data);  //, FALSE);
		passFlag &= tester->DLog (VI16CK_AUTONUM, "Write FIFO Not Empty", r_data, 0x0140, 0x0140, U_HEX16, NULL, slot, 0);

		for (i = 0; i < 4094; i++)
		{
			ovi->WriteRegister (slot, VI_CONTROL_STATUS, 0x01C0); // clock fifo (addr 0x0001 - 0x4094)
			ovi->WriteRegister (slot, VI_CONTROL_STATUS, 0x0140);
		}
		ovi->ReadRegister( slot, VI_CONTROL_STATUS, &r_data);  //, FALSE);
		passFlag &= tester->DLog (VI16CK_AUTONUM, "Write FIFO Not Full", r_data, 0x0140, 0x0140, U_HEX16, NULL, slot, 0);
	
		ovi->WriteRegister (slot, VI_CONTROL_STATUS, 0x01C0); // clock fifo (addr 0x4095)
		ovi->WriteRegister (slot, VI_CONTROL_STATUS, 0x0140);
		ovi->ReadRegister (slot, VI_CONTROL_STATUS, &r_data);  //, FALSE);
		passFlag &= tester->DLog (VI16CK_AUTONUM, "Write FIFO Full", r_data, 0x1140, 0x1140, U_HEX16, NULL, slot, 0);

		ovi->WriteRegister (slot, VI_CONTROL_STATUS, 0x0040); // disable diag reg
		for (i = 0, wdata = 0x0 ; i < 4095; i++, wdata++) 
		{
			ovi->ReadRegister(slot, DATAFIFO, &r_data, FALSE);
		}
		ovi->ReadRegister (slot, VI_CONTROL_STATUS, &r_data);  //, FALSE);
		passFlag &= tester->DLog (VI16CK_AUTONUM, "Read FIFO Not Empty", r_data, 0x1040, 0x1040, U_HEX16, NULL, slot, 0);

		ovi->ReadRegister (slot, DATAFIFO, &r_data, FALSE);
		ovi->ReadRegister (slot, VI_CONTROL_STATUS, &r_data); //, FALSE);
		passFlag &= tester->DLog (VI16CK_AUTONUM, "Read FIFO Empty", r_data, 0x3040, 0x3040, U_HEX16, NULL, slot, 0);

		ovi->BoardInit (slot);
		WaitmSec (10);
	}

	g_passFlag &= passFlag;
	return passFlag ? CCV_PASSED : CCV_FAILED;
}

CCV_STATE TestForceVMeasV (UINT slot)
{
    double   measured1;
    double   offset;
    double   voltage;
    int      i;
	int      m_time = 10;
    BOOL     passFlag = TRUE;
    STEPREG  waddr = 0x60;
    int startChannel = 1;
	int lastChannel  = 16;

    tester->DLogTestTitle("Vi16 Force Voltage Measure Voltage Test");

    ovi->BoardInit (slot);
    ovi->GateOn (slot);
    ovi->ConnectLocalGroundSense (slot, VI_RELAY_CLOSE);
    WaitmSec (10);

    for (i = startChannel ; i <= lastChannel ; i++)
    {
	ovi->SetCurrentRange (slot, i, OVI_RANGE_500UA, VI_RANGE_16V);
	ovi->SetVoltage (slot, i, 0.0, 0.0005, -0.0005, OVI_RANGE_500UA);
	WaitmSec (m_time);
	ovi->MeasureVoltage (slot, i, &measured1, 1, 1);
	passFlag &= tester->DLog (abs(VI16CK_AUTONUM), "Frc 0.0V, Mea V", measured1, -0.2 * g_gB, 0.2 * g_gB, U_V, NULL, slot, i);

	if (tester->GetModeVarBool ("FactoryTestMode"))
	{
		ovi->SetVoltage (slot, i, 14.4, 0.0005, -0.0005, OVI_RANGE_500UA);
	    	WaitmSec (m_time);	
		ovi->MeasureVoltage (slot, i, &measured1, 1, 1);
	    	passFlag &= tester->DLog (VI16CK_AUTONUM, "Frc +14.4V, Mea V", measured1, 13.5 - (1.35 * g_gB), 13.5 + (1.35 * g_gB), U_V, NULL, slot, i);

		ovi->SetVoltage (slot, i, -14.4, 0.0005, -0.0005, OVI_RANGE_500UA);
	    	WaitmSec (m_time);
		ovi->MeasureVoltage (slot, i, &measured1, 1, 1);
    		passFlag &= tester->DLog (VI16CK_AUTONUM, "Frc -14.4V, Mea V", measured1, -13.5 - (1.35 * g_gB), -13.5 + (1.35 * g_gB), U_V, NULL, slot, i);
	}
//	else
//	{
//	    	passFlag &= tester->DLog (VI16CK_AUTONUM, "Frc +14.4V, Mea V not run", 0.0, 0.0, 0.0, U_V, NULL, slot, i);
//	    	passFlag &= tester->DLog (VI16CK_AUTONUM, "Test run in factory test mode only", 0.0, 0.0, 0.0, U_V, NULL, slot, i);
//	}

	ovi->SetVoltage (slot, i, 16.0, 0.0005, -0.0005, OVI_RANGE_500UA);
	WaitmSec (m_time);	
	ovi->MeasureVoltage (slot, i, &measured1, 1, 1);
 	passFlag &= tester->DLog (abs(VI16CK_AUTONUM)*4, "Frc +16V, Mea V", measured1, 15.0 - (1.5 * g_gB), 15.0 + (1.5 * g_gB), U_V, NULL, slot, i);

	ovi->SetVoltage (slot, i, -16.0, 0.0005, -0.0005, OVI_RANGE_500UA);
	WaitmSec (m_time);
	ovi->MeasureVoltage (slot, i, &measured1, 1, 1);
    	passFlag &= tester->DLog (VI16CK_AUTONUM, "Frc -16V, Mea V", measured1, -15.0 - (1.5 * g_gB), -15.0 + (1.5 * g_gB), U_V, NULL, slot, i);
    }

    if (tester->GetModeVarBool ("FactoryTestMode"))  // force dac bit weight testing
    {
	ovi->BoardInit (slot);
	ovi->GateOn (slot);
	ovi->ConnectLocalGroundSense (slot, VI_RELAY_CLOSE);
	WaitmSec (10);
	const char* ForceDACBitName = "Vi16 Force DAC Bit Weight Test";

	tester->DLogTestTitle(ForceDACBitName);
	for (i = startChannel, waddr = 0x60 ; i <= lastChannel ; i++, waddr++)
	{
	    ovi->SetCurrentRange (slot, i, OVI_RANGE_500UA, VI_RANGE_16V);
	    ovi->SetVoltage (slot, i, 0.0, 0.0005, -0.0005, OVI_RANGE_500UA);
	    ovi->WriteRegister (slot, waddr, 0x8000);
	    WaitmSec (m_time);
	    voltage = ovi->MeasureAverageVoltage (slot, i, 1000, 10e-6);

	    ovi->WriteRegister (slot, waddr, 0x7fff);
	    WaitmSec (m_time);
	    offset = ovi->MeasureAverageVoltage (slot, i, 1000, 10e-6);
	    voltage = voltage - offset;

	    // test limits are 1.0 bit +/-3.5 bits of the ovi's adc 
	    passFlag &= tester->DLog (i==startChannel ? VI16CK_AUTONUM : TR_NO_INT, "Force DAC [0x8000 - 0x7FFF]", voltage, -0.001250, 0.002250, U_mV, NULL, slot, i);
	}
    }

	ovi->BoardInit (slot);
	WaitmSec (10);

	g_passFlag &= passFlag;
	return passFlag ? CCV_PASSED : CCV_FAILED;
}

CCV_STATE TestADCSampling (UINT slot)
{
	tester->DLogTestTitle("Vi16 ADC Sampling Test");

	// Ramp for Vi16/OVI (-15 to +15)
	const int numSamples     =  4000; // Number of samples to collect
	const int testCount      =   500; // Number we actually look at
	double rampLow           = -15.0;
	double rampHigh          =  15.0;
	double iclamp            = 1.21 uA; // Clamp value controls the ramp rate
	double target            = 12.0 mV; // deltaV for one step
	double sample_tolerance  = 11.5 mV;

    double result[numSamples];
    char seqName[10] = "seqADC";
	BOOL passFlag = TRUE;

	double samplePeriod = SAMPLE_PERIOD_MINIMUM;

	ovi->BoardInit (slot);
	ovi->GateOn (slot, 1);
	ovi->ConnectLocalGroundSense (slot, VI_RELAY_CLOSE);

	ovi->SetVoltage (slot, 1, rampLow, 50 uA, -50 uA, VI_RANGE_50UA, VI_RANGE_16V);
	ovi->SetMeasure (slot, 1, VI_MODE_VOLTAGE, VI_RANGE_16V);
	WaitmSec(20);
	ovi->SetVoltage (slot, 1, rampLow, iclamp, -iclamp, VI_RANGE_5UA, VI_RANGE_16V);
	ovi->SetMeasure (slot, 1, VI_MODE_VOLTAGE, VI_RANGE_16V);
	WaitmSec(2);

	//sequencer used for spr 120182 which stems back to spr 103841
	StiIDriver::ClearSequencer();       
	tester->StartSequenceRecording(seqName);
	ovi->SetVoltage (slot, 1, rampHigh, iclamp, -iclamp, VI_RANGE_5UA, VI_RANGE_16V);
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
	ovi->BoardInit (slot);
	WaitmSec(10);

	g_passFlag &= passFlag;
	return passFlag ? CCV_PASSED : CCV_FAILED;
}

CCV_STATE Test10VRef (UINT slot)
{
	double voltage;
	int m_time = 5;
	STEPREG   data;
	BOOL passFlag = TRUE;
	double unitsPerBit;
	const char* TenVRefName = "Vi16 10-Volt Reference Test";

    tester->DLogTestTitle(TenVRefName);
    ovi->BoardInit (slot);
    ovi->ConnectLocalGroundSense (slot, VI_RELAY_CLOSE);
    WaitmSec (10);

    unitsPerBit = ((10.0 * 2.0) / (double)0xFFFF);
    ovi->WriteRegister (slot, MUX_CONTROL_REGISTER, 0x0200);
    WaitmSec (m_time);
    ovi->ReadData (slot, &data);
    voltage = (short) data * unitsPerBit; 
    passFlag &= tester->DLog (VI16CK_AUTONUM, "ADC, 10V Ref to GND", voltage, 9.5 - (0.7 * g_gB), 9.5 + (0.7 * g_gB), U_V, NULL, slot, 0);

    ovi->WriteRegister (slot, MUX_CONTROL_REGISTER, 0x0000); // GND to GND
    WaitmSec (m_time);
    ovi->ReadData (slot, &data);
    voltage = (short) data * unitsPerBit; 
    passFlag &= tester->DLog (VI16CK_AUTONUM, "ADC, GND to GND", voltage, -0.1 * g_gB, 0.1 * g_gB, U_mV, NULL, slot, 0);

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
    passFlag &= tester->DLog (VI16CK_AUTONUM, "ADC Delta 4096", delta, -0.0001 * g_gB, 0.004 * g_gB, U_mV, NULL, slot, 0);


    ovi->BoardInit (slot);
    WaitmSec (10);

    g_passFlag &= passFlag;
	return passFlag ? CCV_PASSED : CCV_FAILED;
}

CCV_STATE TestForceIMeasClampV (UINT slot)
{
    double measured1, mea1, mea2;
    int m_time;
    BOOL passFlag = TRUE;
    STEPREG clmp_dac[16][2] = {{0x70, 0x0000}, {0x70, 0x2000}, {0x70, 0x4000}, {0x70, 0x6000},\
                               {0x71, 0x0000}, {0x71, 0x2000}, {0x71, 0x4000}, {0x71, 0x6000},\
                               {0x72, 0x0000}, {0x72, 0x2000}, {0x72, 0x4000}, {0x72, 0x6000},\
                               {0x73, 0x0000}, {0x73, 0x2000}, {0x73, 0x4000}, {0x73, 0x6000}};

	int startChannel = 1;
	int lastChannel  = 16;

    tester->DLogTestTitle("Vi16 Force Current Measure Voltage Clamp Test");

    ovi->BoardInit (slot);
    ovi->GateOn (slot);
    ovi->ConnectLocalGroundSense (slot, VI_RELAY_CLOSE);
    WaitmSec (10);

    for (int i = startChannel ; i <= lastChannel ; i++)
    {
	m_time = 5;
	ovi->SetCurrent (slot, i, 0.0001, 0.8, -0.8, OVI_RANGE_500UA);
	WaitmSec (m_time);
	ovi->MeasureVoltage (slot, i, &measured1, 1, 1);
	passFlag &= tester->DLog (abs(VI16CK_AUTONUM), "Frc +100uA, Mea Clamp V 5%", measured1, 0.775 - (0.175 * g_gB), 0.775 + (0.175 * g_gB), U_V, NULL, slot, i);

	ovi->SetCurrent (slot, i, -0.0001, 0.8, -0.8, OVI_RANGE_500UA);
	WaitmSec (m_time);
	ovi->MeasureVoltage (slot, i, &measured1, 1, 1);
    	passFlag &= tester->DLog (VI16CK_AUTONUM, "Frc -100uA, Mea Clamp V 5%", measured1, -0.775 - (0.175 * g_gB), -0.775 + (0.175 * g_gB), U_V, NULL, slot, i);

	if (tester->GetModeVarBool ("FactoryTestMode"))
	{
		m_time = 8;
		ovi->SetCurrent (slot, i, 0.0001, 14.4, -14.4, OVI_RANGE_500UA);
		WaitmSec (m_time);
		ovi->MeasureVoltage (slot, i, &measured1, 1, 1);
	    	passFlag &= tester->DLog (VI16CK_AUTONUM, "Frc +100uA, Mea Clamp V 90%", measured1, 13.9 - (1.3 * g_gB), 13.9 + (1.3 * g_gB), U_V, NULL, slot, i);

		ovi->SetCurrent (slot, i, -0.0001, 14.4, -14.4, OVI_RANGE_500UA);
    		WaitmSec (m_time);
		ovi->MeasureVoltage (slot, i, &measured1, 1, 1);
		passFlag &= tester->DLog (VI16CK_AUTONUM, "Frc -100uA, Mea Clamp V 90%", measured1, -13.9 - (1.3 * g_gB), -13.9 + (1.3 * g_gB), U_V, NULL, slot, i);
	}
//	else
//	{
//	    	passFlag &= tester->DLog (VI16CK_AUTONUM, "Frc +100uA, Mea Clamp V 90% not run", 0.0, 0.0, 0.0, U_V, NULL, slot, i);
//	    	passFlag &= tester->DLog (VI16CK_AUTONUM, "Test run in factory test mode only", 0.0, 0.0, 0.0, U_V, NULL, slot, i);
//	}

	m_time = 8;
	ovi->SetCurrent (slot, i, 0.0001, 16.0, -16.0, OVI_RANGE_500UA);
	WaitmSec (m_time);
	ovi->MeasureVoltage (slot, i, &measured1, 1, 1);
    // Autonum * 5 to account for up to 5 possible previous tests (one might be skipped but this id must be the same)
	passFlag &= tester->DLog (abs(VI16CK_AUTONUM)*5, "Frc +100uA, Mea Clamp V 100%", measured1, 15.45 - (1.45 * g_gB), 15.45 + (1.45 * g_gB), U_V, NULL, slot, i);
		
	if (tester->GetModeVarBool ("FactoryTestMode"))  // pos clamp dac bit weight testing
	{
		ovi->WriteRegister (slot, clmp_dac[i - 1][0], clmp_dac[i - 1][1] | 0x1000 | 0x800);
	    	WaitmSec (m_time);
		mea1 = ovi->MeasureAverageVoltage (slot, i, 1000, 10e-6);

		ovi->WriteRegister (slot, clmp_dac[i - 1][0], clmp_dac[i - 1][1] | 0x1000 | 0x7fc);
	    	WaitmSec (m_time);
		mea2 = ovi->MeasureAverageVoltage (slot, i, 1000, 10e-6);
		mea1 = mea1 - mea2;
		// test limits are 1.0 bit (10 bit res) +/-1.5 bits of the dac 
	    	passFlag &= tester->DLog (VI16CK_AUTONUM, "Pos Clamp DAC [0x800 - 0x7FC]", mea1, -0.008, 0.040, U_mV, NULL, slot, i);
	}
//	else
//	    	passFlag &= tester->DLog (VI16CK_AUTONUM, "Pos Clamp DAC test run in factory test mode only", 0.0, 0.0, 0.0, U_V, NULL, slot, i);

	ovi->SetCurrent (slot, i, -0.0001, 16.0, -16.0, OVI_RANGE_500UA);
    	WaitmSec (m_time);
	ovi->MeasureVoltage (slot, i, &measured1, 1, 1);
	passFlag &= tester->DLog (abs(VI16CK_AUTONUM)*7, "Frc -100uA, Mea Clamp V 100%", measured1, -15.45 - (1.45 * g_gB), -15.45 + (1.45 * g_gB), U_V, NULL, slot, i);
				
	if (tester->GetModeVarBool ("FactoryTestMode"))  // neg clamp dac bit weight testing
	{
		ovi->WriteRegister (slot, clmp_dac[i - 1][0], clmp_dac[i - 1][1] | 0x800);
	    	WaitmSec (m_time);
		mea1 = ovi->MeasureAverageVoltage (slot, i, 1000, 10e-6);

		ovi->WriteRegister (slot, clmp_dac[i - 1][0], clmp_dac[i - 1][1] | 0x7fc);
	    	WaitmSec (m_time);
		mea2 = ovi->MeasureAverageVoltage (slot, i, 1000, 10e-6);
		mea1 = mea1 - mea2;
		// test limits are 1.0 bit (10 bit res) +/-1.5 bits of the dac 
	    	passFlag &= tester->DLog (VI16CK_AUTONUM, "Neg Clamp DAC [0x800 - 0x7FC]", mea1, -0.040, 0.008, U_mV, NULL, slot, i);
	}
//	else
//	    	passFlag &= tester->DLog (VI16CK_AUTONUM, "Neg Clamp DAC test run in factory test mode only", 0.0, 0.0, 0.0, U_V, NULL, slot, i);
    }

    ovi->BoardInit (slot);
    WaitmSec (10);

    g_passFlag &= passFlag;
	return passFlag ? CCV_PASSED : CCV_FAILED;
}

CCV_STATE TestForceVMeasZeroI (UINT slot)
{
    double measured1;
    int i, j, k, m_time;
    char test_desc[512];
    const char* rng_name[6] = {"1A", "100mA", "5mA", "500uA", "50uA", "5uA"};
    BOOL passFlag = TRUE;
	int startChannel = 1;
	int lastChannel  = 16;

	tester->DLogTestTitle("Vi16 Force Voltage Measure Zero Current Test");

    ovi->BoardInit (slot);
	ovi->GateOn (slot);
	ovi->ConnectLocalGroundSense (slot, VI_RELAY_CLOSE);
	WaitmSec (10);

    for (i = startChannel ; i <= lastChannel ; i++)
    {
        for (j = OVI_RANGE_1A, k = 1; j < VI_RANGE_MAX ; j++)  // OVI_RANGE_1A, k++ below
        {
            if (ovi->IsRangeValid (slot, (VI_RANGES) j))
            {
                double maxRange = ovi->RangeMaximum ((VI_RANGES) j);
            	m_time = 5;

                if (j == OVI_RANGE_5UA)
                    m_time = 50;

		sprintf (test_desc, "Frc +16V, Mea Rng %s", rng_name[k]);
                ovi->SetVoltage (slot, i, 16.0, maxRange, -maxRange, (VI_RANGES) j);
            	WaitmSec (m_time);
                ovi->MeasureCurrent (slot, i, &measured1, 1, 1);
    		passFlag &= tester->DLog (k==1 ? abs(VI16CK_AUTONUM) : VI16CK_AUTONUM, test_desc, measured1, -maxRange / 100 * g_gB, maxRange / 100 * g_gB, U_A, NULL, slot, i);

		sprintf (test_desc, "Frc -16V, Mea Rng %s", rng_name[k]);
		ovi->SetVoltage (slot, i, -16.0, maxRange, -maxRange, (VI_RANGES) j);

		WaitmSec (m_time);
                ovi->MeasureCurrent (slot, i, &measured1, 1, 1);
	    	passFlag &= tester->DLog (VI16CK_AUTONUM, test_desc, measured1, -maxRange / 100 * g_gB, maxRange / 100 * g_gB, U_A, NULL, slot, i);

		k++;
	    }
	}
    }

    ovi->BoardInit (slot);
    WaitmSec (10);

    g_passFlag &= passFlag;
	return passFlag ? CCV_PASSED : CCV_FAILED;
}

CCV_STATE TestChanneltoChannel (UINT slot)
{
    double   measured1;
    double maxRange, setValue, minCheck, maxCheck;
    int i, j, m_time;
    char comment[512], test_desc[512];
    BOOL passFlag = TRUE;

    int num_ranges = 5; 
    const char* rng_name[6] = {"100mA", "5mA",   "500uA", "50uA", "5uA",   "50mA"};
    const char* val_name[6] = {"90mA",  "4.5mA", "450uA", "45uA", "4.5uA", "45mA"};
    double rng_val[6] = {0.1, 0.005, 0.0005, 0.00005, 0.000005, 0.05};
    VI_RANGES vi_range[6] = {VI_RANGE_100MA, VI_RANGE_5MA, VI_RANGE_500UA,\
                             VI_RANGE_50UA,  VI_RANGE_5UA, VI_RANGE_50MA};

    int chan_pr[16][2] = {{1,9}, {2,10}, {3,11}, {4,12}, {5,13}, {6,14}, {7,15}, {8,16},\
                          {9,1}, {10,2}, {11,3}, {12,4}, {13,5}, {14,6}, {15,7}, {16,8}}; 

    int channels = 16;
	int halfChannels = channels / 2;

	tester->DLogTestTitle("Vi16 Channel-to-Channel Test");

    ovi->BoardInit (slot);
    ovi->GateOn (slot);
    ovi->ConnectLocalGroundSense (slot, VI_RELAY_CLOSE);
    WaitmSec (10);

    for (i = 0; i < channels; i++)
    {
	if (i == 0)  // setup for the first 8 channels under test
	{
   	    for (j = 1 ; j <= halfChannels ; j++)
		ovi->SetVoltage (slot, j, 0.0, 0.000005, -0.000005, OVI_RANGE_5UA);

    	    for (j = halfChannels + 1 ; j <= channels ; j++)
		 ovi->SetCurrent (slot, j, -4.5e-6, 3.0, -3.0, OVI_RANGE_5UA);
	}

	if (i == 8)  // setup for the last 8 channels under test
	{
    	    for (j = halfChannels + 1 ; j <= channels ; j++)
		ovi->SetVoltage (slot, j, 0.0, 0.000005, -0.000005, OVI_RANGE_5UA);

       	    for (j = 1 ; j <= halfChannels ; j++)
		ovi->SetCurrent (slot, j, -4.5e-6, 3.0, -3.0, OVI_RANGE_5UA);
	}

	for (j = 0; j < num_ranges; j++)
	{
		maxRange = rng_val[j];
		setValue = rng_val[j] - (rng_val[j] / 10);
		minCheck = setValue - (rng_val[j] / 10 * g_gB);
		maxCheck = setValue + (rng_val[j] / 10 * g_gB);

		sprintf (comment, "Chan %d to Chan %d", chan_pr[i][0], chan_pr[i][1]);

		if (j == 4)  // 5uA range
			m_time = 40;
		else
			m_time = 5;
	
    		/* close relays */
		ovi->SetRelays (slot, chan_pr[i][0], VI_RELAY_CLOSE, VI_RELAY_CALIBRATION);
		ovi->SetRelays (slot, chan_pr[i][1], VI_RELAY_CLOSE, VI_RELAY_CALIBRATION);
	    	WaitmSec (m_time);

		ovi->SetCurrent (slot, chan_pr[i][1], -setValue, 3.0, -3.0, vi_range[j]); // was 16.0, -16.0
		ovi->SetVoltage (slot, chan_pr[i][0], 0.0, maxRange, -maxRange, vi_range[j]);

    		WaitmSec (m_time);
		ovi->MeasureCurrent (slot, chan_pr[i][0], &measured1, 1, 1);
		sprintf (test_desc, "Frc +%s, Mea Rng %s", val_name[j], rng_name[j]);
		passFlag &= tester->DLog (j==0 ? abs(VI16CK_AUTONUM) : VI16CK_AUTONUM, test_desc, measured1, minCheck, maxCheck, U_A, comment, slot, chan_pr[i][0]);

		ovi->SetCurrent (slot, chan_pr[i][1], setValue, 3.0, -3.0, vi_range[j]);
		WaitmSec (m_time);
		ovi->MeasureCurrent (slot, chan_pr[i][0], &measured1, 1, 1);
		sprintf (test_desc, "Frc -%s, Mea Rng %s", val_name[j], rng_name[j]);
	        passFlag &= tester->DLog (VI16CK_AUTONUM, test_desc, measured1, -maxCheck, -minCheck, U_A, comment, slot, chan_pr[i][0]);

		ovi->SetCurrent (slot, chan_pr[i][1], 0.0, 3.0, -3.0, OVI_RANGE_5UA);
		WaitmSec (m_time);
		ovi->SetRelays (slot, chan_pr[i][0], VI_RELAY_OPEN, VI_RELAY_CALIBRATION);
		ovi->SetRelays (slot, chan_pr[i][1], VI_RELAY_OPEN, VI_RELAY_CALIBRATION);
	}
    }

    ovi->BoardInit (slot);
    WaitmSec (10);

    g_passFlag &= passFlag;
	return passFlag ? CCV_PASSED : CCV_FAILED;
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
            tester->DLogTestMessage(1, "Invalid synchbus line number %d'.", line);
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
    char test_desc[128];
    STEPREG count;
    UINT channel = (line + 4) % 16;
    channel++;

    ovi->SetVoltage(slot, channel,  8.0, 0.0005, -0.0005, VI_RANGE_500UA);
    ovi->MeasureSetup(slot, channel, VI_MODE_VOLTAGE, VI_ASYNC_TRIGGER, MODE2_COUNT, 5e-3, line);
    WaitmSec(10);
    sba->SyncBusCPUTrigger(slot, line);
    WaitmSec((MODE2_COUNT + 1) * 5);
    double volts = ovi->ReadMeasuredAverage(slot); // SPR 142993, 154728
    ovi->ReadRegister(slot, SAMPLE_COUNT, &count);
    sprintf (test_desc, "Mode 2 Count, Line %d", line + 1);

	bool passFlag = true;
    passFlag &= tester->DLog(abs(VI16CK_AUTONUM), test_desc, count, MODE2_COUNT, MODE2_COUNT, U_INT, NULL, slot, channel);

    sprintf (test_desc, "Mode 2 Value, Line %d", line + 1);

    passFlag &= tester->DLog(VI16CK_AUTONUM, test_desc, volts, 8.0 - (0.4 *g_gB), 8.0 + (0.4 *g_gB), U_V, NULL, slot, channel);

    ovi->SetVoltage(slot, channel,  0.0, 0.0005, -0.0005, VI_RANGE_500UA);

	return passFlag;
}

#define MODE3_COUNT 5
static bool MeasureWithMode3(UINT slot, SYNCBUS_LINE line)
{
    char test_desc[128];
    int i;
    STEPREG count;
    UINT channel = (line + 12) % 16;
    channel++;

    ovi->SetVoltage(slot, channel,  8.0, 0.0005, -0.0005, VI_RANGE_500UA);
    ovi->MeasureSetup(slot, channel, VI_MODE_VOLTAGE, VI_SYNC, MODE3_COUNT, 5e-3, line);
    WaitmSec(10);
	bool passFlag = true;
    for (i = 0 ; i < MODE3_COUNT ; i++)
    {
        sba->SyncBusCPUTrigger(slot, line);
        WaitmSec(3);
        ovi->ReadRegister(slot, SAMPLE_COUNT, &count);
        sprintf (test_desc, "Mode 3 Count, Line %d", line + 1);

		passFlag &= tester->DLog(i==0 ? abs(VI16CK_AUTONUM)*3 : VI16CK_AUTONUM, test_desc, count, i+1, i+1, U_INT, NULL, slot, channel);
    }
    double volts = ovi->ReadMeasuredAverage(slot);
    sprintf (test_desc, "Mode 3 Value, Line %d", line + 1);

    	passFlag &= tester->DLog(VI16CK_AUTONUM, test_desc, volts, 8.0 - (0.4 *g_gB), 8.0 + (0.4 *g_gB), U_V, NULL, slot, channel);

    ovi->SetVoltage(slot, channel,  0.0, 0.0005, -0.0005, VI_RANGE_500UA);

	return passFlag;
}

CCV_STATE TestSyncBus (UINT slot)
{
    int i;
    int startLine = 1;
    int lastLine  = 8;
    int lineParm  = GetSyncBusLineParameter(slot);
    if (lineParm)
        startLine = lastLine = lineParm;
    startLine--;
    lastLine--;

    UINT sbaSlot = SbaSlotForCageSlot(slot);

    tester->DLogTestTitle("Vi16 Sync Bus Test");

    ovi->BoardInit (slot);
	sba->BoardInit (sbaSlot);
	ovi->GateOn (slot);
	ovi->ConnectLocalGroundSense (slot, VI_RELAY_CLOSE);
	WaitmSec (10);

    bool passFlag = true;
	for (i = startLine ; i <= lastLine ; i++)
		passFlag &= MeasureWithMode2(slot, (SYNCBUS_LINE) i);

    for (i = startLine ; i <= lastLine ; i++)
		passFlag &= MeasureWithMode3(slot, (SYNCBUS_LINE) i);

    //ovi->ConnectLocalGroundSense(slot, VI_RELAY_OPEN);
    ovi->BoardInit (slot);
    sba->BoardInit (sbaSlot);
    WaitmSec (10);
    g_passFlag &= passFlag;
	return passFlag ? CCV_PASSED : CCV_FAILED;
}

CCV_STATE TestAlarms (UINT slot)
{
    BOOL passFlag = TRUE;
    int i;
    char comment[512];
    STEPREG controlRegister, alarmRegister, e_data, lw_e_data, up_e_data;
    OVI_ALARM_STATE state;
    WORD UP_ALARM_REGISTER = 0x10;
	UINT sbaSlot;
	int startChannel = 1;
	int lastChannel  = 16;

    tester->DLogTestTitle("Vi16 Alarm Test");

    ovi->BoardInit (slot);
    ovi->GateOn (slot);
    ovi->ConnectLocalGroundSense (slot, VI_RELAY_CLOSE);
    WaitmSec (10);

    for (i = startChannel ; i <= lastChannel ; i++)
    {
	ovi->SetVoltage (slot, i, 0.0, 0.000100, -0.000100, OVI_RANGE_500UA);
    }

    WaitmSec (1);
    ovi->ClearClampAlarms (slot);
    ovi->ClearTemperatureAlarms (slot);

    ovi->ReadRegister (slot, VI_CONTROL_STATUS, &controlRegister);
    sprintf (comment, "Addr 0x%x, DB9", VI_CONTROL_STATUS);
    passFlag &= tester->DLog (VI16CK_AUTONUM, "Temp Shutdown Bit, Clear", controlRegister & 0x0200, 0x0, 0x0, U_HEX16, comment, slot, 0);

    tester->DLogTestTitle("Vi16 Alarm Error and Clear Tests");

    for (i = startChannel ; i <= lastChannel ; i++)
    {
	ovi->MeasureSetup (slot, i , OVI_MODE_VOLTAGE, OVI_INTERNAL, 1, SAMPLE_PERIOD_MINIMUM, SYNCBUS_LINE_1);
        ovi->SetVoltage (slot, i, 0.0, 0.000100, -0.000100, OVI_RANGE_500UA);
    	WaitmSec (1);
	ovi->ReadRegister (slot, ALARM_REGISTER, &alarmRegister);

	sprintf (comment, "Addr 0x%x", ALARM_REGISTER);
	passFlag &= tester->DLog (abs(VI16CK_AUTONUM), "Alarm Error Reg, Clear", alarmRegister, 0x0, 0x0, U_HEX16, comment, slot, i);
			
	if (tester->GetModeVarBool ("FactoryTestMode"))  // or (ovi->IsVi16B(slot))
	{
	    ovi->ReadRegister (slot, UP_ALARM_REGISTER, &alarmRegister);
	    passFlag &= tester->DLog (VI16CK_AUTONUM, "Up Alarm Error Reg, Clear", alarmRegister, 0x0, 0x0, U_HEX16, comment, slot, i);
	}
//	else
//	    passFlag &= tester->DLog (VI16CK_AUTONUM, "Up Alarm Error Reg test run in factory test mode only", 0x0, 0x0, 0x0, U_HEX16, comment, slot, i);
    }

    ovi->ReadRegister (slot, VI_CONTROL_STATUS, &controlRegister);

    sprintf (comment, "Addr 0x%x, DB11", VI_CONTROL_STATUS);
    passFlag &= tester->DLog (abs(VI16CK_AUTONUM)*3, "Alarm Error Bit, Clear", controlRegister & 0x0800, 0x0, 0x0, U_HEX16, comment, slot, 0);

    tester->DLogTestTitle("Vi16 Alarm Pos V Tests");

    for (i = startChannel, e_data = 0x1 ; i <= lastChannel ; i++, e_data = e_data<<2)
    {
	if (i == 9)
	    e_data = 0x1;

        ovi->SetCurrent (slot, i, 0.000300, 1.0, -1.0);
	ovi->WaituSec (100);
	ovi->ClearClampAlarms (slot);
	WaitmSec (1);
	state = ovi->ClampAlarms (slot, i);

	passFlag &= tester->DLog (abs(VI16CK_AUTONUM), "Pos V Alarm, Fault", (state != OVI_ALARM_POSITIVE) ? FALSE : TRUE, TRUE, TRUE, U_INT, NULL, slot, i);

	ovi->ReadRegister(slot, VI_CONTROL_STATUS, &controlRegister);
	passFlag &= tester->DLog (VI16CK_AUTONUM, "Alarm Error Bit, Pos V Alarm", controlRegister & 0x0800, 0x0800, 0x0800, U_HEX16, NULL, slot, i);

	if (tester->GetModeVarBool ("FactoryTestMode"))  // read register directly
	{
	    if (i < 9)
	    {
		lw_e_data = e_data;
		up_e_data = 0;
	    }
	    else
	    {
		lw_e_data = 0;
		up_e_data = e_data;
	    }

	    ovi->ReadRegister (slot, ALARM_REGISTER, &alarmRegister);
	    passFlag &= tester->DLog (VI16CK_AUTONUM, "Lw Alarm Error Reg, Pos V Alarm", alarmRegister, lw_e_data, lw_e_data, U_HEX16, NULL, slot, i);

	    ovi->ReadRegister (slot, UP_ALARM_REGISTER, &alarmRegister);  // ALARM_REGISTER2 
	    passFlag &= tester->DLog (VI16CK_AUTONUM, "Up Alarm Error Reg, Pos V Alarm", alarmRegister, up_e_data, up_e_data, U_HEX16, NULL, slot, i);
	}
//	else
//	{
//	    passFlag &= tester->DLog (VI16CK_AUTONUM, "Lw Alarm Error Reg, Pos V Alarm in factory test mode only", 0x0, 0x0, 0x0, U_HEX16, NULL, slot, i);
//	    passFlag &= tester->DLog (VI16CK_AUTONUM, "Up Alarm Error Reg, Pos V Alarm in factory test mode only", 0x0, 0x0, 0x0, U_HEX16, NULL, slot, i);
//	}

	ovi->SetVoltage (slot, i, 0.0, 0.000100, -0.000100);
    }

    tester->DLogTestTitle("Vi16 Alarm Neg V Tests");

    for (i = startChannel, e_data = 0x2 ; i <= lastChannel ; i++, e_data = e_data<<2)
    {
	if (i == 9)
	    e_data = 0x2;

        ovi->SetCurrent (slot, i, -0.000300, 1.0, -1.0);
	ovi->WaituSec (100);
	ovi->ClearClampAlarms (slot);
    	WaitmSec (1);
	state = ovi->ClampAlarms (slot, i);

	passFlag &= tester->DLog (abs(VI16CK_AUTONUM), "Neg V Alarm, Fault", (state != OVI_ALARM_NEGATIVE) ? FALSE : TRUE, TRUE, TRUE, U_INT, NULL, slot, i);

	ovi->ReadRegister (slot, VI_CONTROL_STATUS, &controlRegister);
	passFlag &= tester->DLog (VI16CK_AUTONUM, "Alarm Error Bit, Neg V Alarm", controlRegister & 0x0800, 0x0800, 0x0800, U_HEX16, NULL, slot, i);

	if (tester->GetModeVarBool ("FactoryTestMode"))  // read register directly
	{
	    if (i < 9)
	    {
		lw_e_data = e_data;
		up_e_data = 0;
	    }
	    else
	    {
		lw_e_data = 0;
		up_e_data = e_data;
	    }

	    ovi->ReadRegister (slot, ALARM_REGISTER, &alarmRegister);
	    passFlag &= tester->DLog (VI16CK_AUTONUM, "Lw Alarm Error Reg, Neg V Alarm", alarmRegister, lw_e_data, lw_e_data, U_HEX16, NULL, slot, i);

	    ovi->ReadRegister (slot, UP_ALARM_REGISTER, &alarmRegister);
	    passFlag &= tester->DLog (VI16CK_AUTONUM, "Up Alarm Error Reg, Neg V Alarm", alarmRegister, up_e_data, up_e_data, U_HEX16, NULL, slot, i);
	}
	else
//	{
//	    passFlag &= tester->DLog (VI16CK_AUTONUM, "Lw Alarm Error Reg, Neg V Alarm in factory test mode only", 0x0, 0x0, 0x0, U_HEX16, NULL, slot, i);
//	    passFlag &= tester->DLog (VI16CK_AUTONUM, "Up Alarm Error Reg, Neg V Alarm in factory test mode only", 0x0, 0x0, 0x0, U_HEX16, NULL, slot, i);
//	}

	ovi->SetVoltage (slot, i, 0.0, 0.000100, -0.000100);
    }

    // Current Alarms
    if (tester->GetModeVarBool ("FactoryTestMode"))
    {


    sbaSlot = SbaSlotForCageSlot (slot);
	sba->BoardInit (sbaSlot);
	ovi->BoardInit (slot);
	ovi->GateOn (slot);
	ovi->ConnectLocalGroundSense (slot, VI_RELAY_CLOSE);
	WaitmSec (10);

	for (i = startChannel ; i <= lastChannel ; i++)
    	{
		ovi->SetVoltage (slot, i, 0.0, 0.000100, -0.000100, OVI_RANGE_500UA);
	}

	// short FORCEH_CAL to GND using the SBA
	sba->SetCalBusRelay (sbaSlot, SBA_RELAY_HI_FORCE_CAL,  SBA_RELAY_CLOSE);
	sba->SetCalBusRelay (sbaSlot, SBA_RELAY_HI_FORCE_ANA1, SBA_RELAY_CLOSE);
	sba->SetCalBusRelay (sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_CLOSE);
	sba->SetCalBusRelay (sbaSlot, SBA_RELAY_LO_FORCE_CAL,  SBA_RELAY_CLOSE);

    tester->DLogTestTitle("Vi16 Pos I Alarm Test");

    for (i = startChannel, e_data = 0x1 ; i <= lastChannel ; i++, e_data = e_data<<2)
    	{
	    if (i == 9)
		e_data = 0x1;

	    ovi->SetRelays (slot, i, VI_RELAY_CLOSE, VI_RELAY_CALIBRATION);  // Force line to FORCEH_CAL
	    WaitmSec (10);
	    ovi->SetVoltage (slot, i, 1.0, 0.00000100, -0.00000100, OVI_RANGE_5UA);
	    WaitmSec (1);
	    ovi->ClearClampAlarms (slot);
	    WaitmSec (1);
	    state = ovi->ClampAlarms (slot, i);

	    passFlag &= tester->DLog (abs(VI16CK_AUTONUM), "Pos I Alarm, Fault", (state != OVI_ALARM_POSITIVE) ? FALSE : TRUE, TRUE, TRUE, U_INT, NULL, slot, i);

	    ovi->ReadRegister(slot, VI_CONTROL_STATUS, &controlRegister);
	    passFlag &= tester->DLog (VI16CK_AUTONUM, "Alarm Error Bit, Pos I Alarm", controlRegister & 0x0800, 0x0800, 0x0800, U_HEX16, NULL, slot, i);

	    // FactoryTestMode is always set at this point, no need to gate this based on it
	    if (i < 9)
	    {
		lw_e_data = e_data;
		up_e_data = 0;
	    }
	    else
	    {
		lw_e_data = 0;
		up_e_data = e_data;
	    }

	    ovi->ReadRegister (slot, ALARM_REGISTER, &alarmRegister);
	    passFlag &= tester->DLog (VI16CK_AUTONUM, "Lw Alarm Error Reg, Pos I Alarm", alarmRegister, lw_e_data, lw_e_data, U_HEX16, NULL, slot, i);

	    ovi->ReadRegister (slot, UP_ALARM_REGISTER, &alarmRegister);
	    passFlag &= tester->DLog (VI16CK_AUTONUM, "Up Alarm Error Reg, Pos I Alarm", alarmRegister, up_e_data, up_e_data, U_HEX16, NULL, slot, i);

	    ovi->SetVoltage (slot, i, 0.0, 0.00000100, -0.00000100, OVI_RANGE_5UA);
	    ovi->SetRelays (slot, i, VI_RELAY_OPEN, VI_RELAY_CALIBRATION);  // Force line to FORCEH_CAL
	    WaitmSec (10);
	}

    tester->DLogTestTitle("Vi16 Neg I Alarm Test");

    for (i = startChannel, e_data = 0x2 ; i <= lastChannel ; i++, e_data = e_data<<2)
    {
	    if (i == 9)
		e_data = 0x2;

	    ovi->SetRelays (slot, i, VI_RELAY_CLOSE, VI_RELAY_CALIBRATION);  // Force line to FORCEH_CAL
	    WaitmSec (10);
	    ovi->SetVoltage (slot, i, -1.0, 0.00000100, -0.00000100, OVI_RANGE_5UA);
	    WaitmSec (1);
	    ovi->ClearClampAlarms (slot);
	    WaitmSec (1);
	    state = ovi->ClampAlarms (slot, i);

	    passFlag &= tester->DLog (abs(VI16CK_AUTONUM), "Neg I Alarm, Fault", (state != OVI_ALARM_NEGATIVE) ? FALSE : TRUE, TRUE, TRUE, U_INT, NULL, slot, i);

	    ovi->ReadRegister(slot, VI_CONTROL_STATUS, &controlRegister);
	    passFlag &= tester->DLog (VI16CK_AUTONUM, "Alarm Error Bit, Neg I Alarm", controlRegister & 0x0800, 0x0800, 0x0800, U_HEX16, NULL, slot, i);

	    // FactoryTestMode is always set at this point, no need to gate this based on it
	    if (i < 9)
	    {
		lw_e_data = e_data;
		up_e_data = 0;
	    }
	    else
	    {
		lw_e_data = 0;
		up_e_data = e_data;
	    }

	    ovi->ReadRegister (slot, ALARM_REGISTER, &alarmRegister);
	    passFlag &= tester->DLog (VI16CK_AUTONUM, "Lw Alarm Error Reg, Neg I Alarm", alarmRegister, lw_e_data, lw_e_data, U_HEX16, NULL, slot, i);

	    ovi->ReadRegister (slot, UP_ALARM_REGISTER, &alarmRegister);
	    passFlag &= tester->DLog (VI16CK_AUTONUM, "Up Alarm Error Reg, Neg I Alarm", alarmRegister, up_e_data, up_e_data, U_HEX16, NULL, slot, i);

	    ovi->SetVoltage (slot, i, 0.0, 0.00000100, -0.00000100, OVI_RANGE_5UA);
	    ovi->SetRelays (slot, i, VI_RELAY_OPEN, VI_RELAY_CALIBRATION);  // Force line to FORCEH_CAL
	    WaitmSec (10);
	}

	sba->BoardInit (sbaSlot);
	WaitmSec (10);
    }

    ovi->BoardInit (slot);
    WaitmSec (10);

    g_passFlag &= passFlag;
	return passFlag ? CCV_PASSED : CCV_FAILED;
}

CCV_STATE TestDifferentialMeasure (UINT slot)
{
    int i, j;
    double result;
	BOOL passFlag = TRUE;
	char comment[512];
	int channels = 16;

	tester->DLogTestTitle("Vi16 Differential Measure Test");

    ovi->BoardInit (slot);
    ovi->GateOn (slot);
    ovi->ConnectLocalGroundSense (slot, VI_RELAY_CLOSE);
    WaitmSec (10);

    for (i = 1 ; i <= channels ; i++)
    {
        for (j = 1 ; j <= channels ; j++)
	{
            if (i != j)
            {
                sprintf (comment, "Chans %d and %d", i, j);

		ovi->SetVoltage (slot, i, 16.0, 0.003, -0.003, OVI_RANGE_5MA );
                ovi->SetVoltage (slot, j, 14.0, 0.003, -0.003, OVI_RANGE_5MA );
                WaitmSec (3);
                result = ovi->MeasureDifferential (slot, i, j);
            	passFlag &=tester->DLog (abs(VI16CK_AUTONUM), "Frc +16V/+14V, Mea Dif V", result, 2.0 - (0.5 *g_gB), 2.0 + (0.5 *g_gB), U_V, comment, slot, j);

                ovi->SetVoltage (slot, i, -16.0, 0.003, -0.003, OVI_RANGE_5MA );
                ovi->SetVoltage (slot, j, -14.0, 0.003, -0.003, OVI_RANGE_5MA );

                WaitmSec (3);
                result = ovi->MeasureDifferential (slot, i, j);
		passFlag &=tester->DLog (VI16CK_AUTONUM, "Frc -16V/-14V, Mea Dif V", result, -2.0 - (0.5 *g_gB), -2.0 + (0.5 *g_gB), U_V, comment, slot, j);

                ovi->SetVoltage (slot, i, 0.0, 0.003, -0.003, OVI_RANGE_5MA );  // added 5-11-05
                ovi->SetVoltage (slot, j, 0.0, 0.003, -0.003, OVI_RANGE_5MA );	// copied from OVI Checker
            }
	}
    }

    ovi->BoardInit (slot);
    WaitmSec (10);

    g_passFlag &= passFlag;
	return passFlag ? CCV_PASSED : CCV_FAILED;
}

CCV_STATE TestAnalogRelays (UINT slot)
{	
    int m_time = 10;
    double measure;
    BOOL passFlag = TRUE;
    char comment[512];
    const char* AnalogRelayTestName = "Vi16 Analog Relay Test";

    tester->DLogTestTitle(AnalogRelayTestName);
    // SBA Relays 912H0255-01F01		ANA 1	ANA 2	ANA 3	ANA 4
    // K15, SBA_RELAY_LO_SENSE_GND				closed			closed		
    // K14, SBA_RELAY_LO_FORCE_GND		closed			closed			
    // K13, SBA_RELAY_HI_SENSE_ANA4								closed
    // K12, SBA_RELAY_HI_FORCE_ANA3						closed
    // K11, SBA_RELAY_HI_SENSE_ANA2								closed
    // K10, SBA_RELAY_HI_FORCE_ANA1						closed
    // K 9, SBA_RELAY_LO_SENSE_ANA2				closed			closed	
    // K 8, SBA_RELAY_LO_FORCE_ANA1		closed			closed
    // VI16/VI16B Relays ANALOG 1-4		OVI	1F	OVI 1S	OVI 2F	OVI 2S

    UINT sbaSlot = SbaSlotForCageSlot(slot);
    ovi->BoardInit (slot);
    sba->BoardInit (sbaSlot);
    ovi->GateOn (slot);
    ovi->ConnectLocalGroundSense (slot, VI_RELAY_CLOSE);
    WaitmSec (10);

    //Check Analog 1 Relay
    sprintf (comment, "Slot %d, Chan 1", slot);

    ovi->SetCurrent (slot, OVI_CHAN1, 5e-6, 1.00, -1.00, OVI_RANGE_50UA); //set current on OVI Channel 1 for 50ua at 1V	
    WaitmSec (5);  // SPR 78797

    sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_CLOSE);
    sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_GND,  SBA_RELAY_CLOSE);

    ovi->ConnectAnalogBus (slot, OVI_CHAN1, OVI_RELAY_CLOSE, OVI_RELAY_FORCE); //close Analog 1 relay
    WaitmSec (m_time);
    measure = ovi->MeasureVoltage (slot, OVI_CHAN1);
    passFlag &= tester->DLog (VI16CK_AUTONUM, "Close Analog 1 Relay", measure, -0.100 * g_gB, 0.100 * g_gB, U_V, NULL, slot, OVI_CHAN1);

    // Changed from force current/measure voltage to force voltage/measure current for open relay, to match Vi16B test
    ovi->SetVoltage (slot, OVI_CHAN1, 10.0, 0.000050, -0.000050, OVI_RANGE_50UA);
    WaitmSec (5);
    ovi->ConnectAnalogBus (slot, OVI_CHAN1, OVI_RELAY_OPEN, OVI_RELAY_FORCE); //open Analog 1 relay
    WaitmSec (m_time);
    //measure = ovi->MeasureVoltage (slot, OVI_CHAN1);
    ovi->MeasureCurrent (slot, OVI_CHAN1, &measure, 1, 1);
    passFlag &= tester->DLog (VI16CK_AUTONUM, "Open Analog 1 Relay", measure, -0.000001, 0.000001, U_A, NULL, slot, OVI_CHAN1);

    sba->SetCalBusRelay (sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_OPEN);
    sba->SetCalBusRelay (sbaSlot, SBA_RELAY_LO_FORCE_GND,  SBA_RELAY_OPEN);
	
    //Check Analog 2 Relay
    ovi->SetCurrent (slot, OVI_CHAN1, 5e-6, 1.00, -1.00, OVI_RANGE_50UA); //set current on OVI Channel 1 for 50ua at 1V	
    WaitmSec (5);

    sba->SetCalBusRelay (sbaSlot, SBA_RELAY_LO_SENSE_ANA2, SBA_RELAY_CLOSE);
    sba->SetCalBusRelay (sbaSlot, SBA_RELAY_LO_SENSE_GND,  SBA_RELAY_CLOSE);

    ovi->ConnectAnalogBus (slot, OVI_CHAN1, OVI_RELAY_CLOSE, OVI_RELAY_SENSE); //close KRFS1A relay for analog 2 bus
    WaitmSec (m_time);
    measure = ovi->MeasureVoltage (slot, OVI_CHAN1);
    passFlag &= tester->DLog (VI16CK_AUTONUM, "Close Analog 2 Relay", measure, -0.100 * g_gB, 0.100 * g_gB, U_V, NULL, slot, OVI_CHAN1);

    // Changed from force current/measure voltage to force voltage/measure current for open relay, to match Vi16B test
    ovi->SetVoltage (slot, OVI_CHAN1, 10.0, 0.000050, -0.000050, OVI_RANGE_50UA);
    WaitmSec (5);
    ovi->ConnectAnalogBus (slot, OVI_CHAN1, OVI_RELAY_OPEN, OVI_RELAY_SENSE); //open analog 2
    WaitmSec (m_time);
    //measure = ovi->MeasureVoltage (slot, OVI_CHAN1);
    ovi->MeasureCurrent (slot, OVI_CHAN1, &measure, 1, 1);
    passFlag &= tester->DLog (VI16CK_AUTONUM, "Open Analog 2 Relay", measure, -0.000001, 0.000001, U_A, NULL, slot, OVI_CHAN1);

    sba->SetCalBusRelay (sbaSlot, SBA_RELAY_LO_SENSE_ANA2, SBA_RELAY_OPEN);
    sba->SetCalBusRelay (sbaSlot, SBA_RELAY_LO_SENSE_GND,  SBA_RELAY_OPEN);

    ovi->SetCurrent (slot, OVI_CHAN1, 0.0, 1.00, -1.00, OVI_RANGE_50UA); //set current on OVI Channel 1 to zero

    //Check Analog 3 Relay
    sprintf (comment, "Slot %d, Chan 2", slot);
    ovi->SetCurrent (slot, OVI_CHAN2, 5e-6, 1.00, -1.00,OVI_RANGE_50UA); //set current on OVI Channel 2 for 50ua at 1V	
    WaitmSec (5);  // SPR 78797

    sba->SetCalBusRelay (sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_CLOSE);
    sba->SetCalBusRelay (sbaSlot, SBA_RELAY_HI_FORCE_ANA1, SBA_RELAY_CLOSE);
    sba->SetCalBusRelay (sbaSlot, SBA_RELAY_HI_FORCE_ANA3, SBA_RELAY_CLOSE);
    sba->SetCalBusRelay (sbaSlot, SBA_RELAY_LO_FORCE_GND,  SBA_RELAY_CLOSE);

    ovi->ConnectAnalogBus (slot, OVI_CHAN2, OVI_RELAY_CLOSE, OVI_RELAY_FORCE); //close KRFF2A relay for analog 3 bus
    WaitmSec (m_time);
    measure = ovi->MeasureVoltage (slot, OVI_CHAN2);
    passFlag &= tester->DLog (VI16CK_AUTONUM, "Close Analog 3 Relay", measure, -0.100 * g_gB, 0.100 * g_gB, U_V, NULL, slot, OVI_CHAN2);

    // Changed from force current/measure voltage to force voltage/measure current for open relay, to match Vi16B test
    ovi->SetVoltage (slot, OVI_CHAN2, 10.0, 0.000050, -0.000050, OVI_RANGE_50UA);
    WaitmSec (5);
    ovi->ConnectAnalogBus (slot, OVI_CHAN2, OVI_RELAY_OPEN, OVI_RELAY_FORCE); //open analog 3
    WaitmSec (m_time);
    //measure = ovi->MeasureVoltage (slot, OVI_CHAN2);
    ovi->MeasureCurrent (slot, OVI_CHAN2, &measure, 1, 1);
    passFlag &= tester->DLog (VI16CK_AUTONUM, "Open Analog 3 Relay", measure, -0.000001, 0.000001, U_A, NULL, slot, OVI_CHAN2);

    sba->SetCalBusRelay (sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_OPEN);
    sba->SetCalBusRelay (sbaSlot, SBA_RELAY_HI_FORCE_ANA1, SBA_RELAY_OPEN);
    sba->SetCalBusRelay (sbaSlot, SBA_RELAY_HI_FORCE_ANA3, SBA_RELAY_OPEN);
    sba->SetCalBusRelay (sbaSlot, SBA_RELAY_LO_FORCE_GND,  SBA_RELAY_OPEN);

    //Check Analog 4 Relay
    ovi->SetCurrent (slot, OVI_CHAN2, 5e-6, 1.00, -1.00,OVI_RANGE_50UA); //set current on OVI Channel 2 for 50ua at 1V	
    WaitmSec (5);
    sba->SetCalBusRelay (sbaSlot, SBA_RELAY_LO_SENSE_ANA2, SBA_RELAY_CLOSE);
    sba->SetCalBusRelay (sbaSlot, SBA_RELAY_HI_SENSE_ANA2, SBA_RELAY_CLOSE);
    sba->SetCalBusRelay (sbaSlot, SBA_RELAY_HI_SENSE_ANA4, SBA_RELAY_CLOSE);
    sba->SetCalBusRelay (sbaSlot, SBA_RELAY_LO_SENSE_GND,  SBA_RELAY_CLOSE);

    ovi->ConnectAnalogBus (slot, OVI_CHAN2, OVI_RELAY_CLOSE, OVI_RELAY_SENSE); //close Analog 4 relay
    WaitmSec (m_time);
    measure = ovi->MeasureVoltage (slot, OVI_CHAN2);
    passFlag &= tester->DLog (VI16CK_AUTONUM, "Close Analog 4 Relay", measure, -0.100 * g_gB, 0.100 * g_gB, U_V, NULL, slot, OVI_CHAN2);

    // Changed from force current/measure voltage to force voltage/measure current for open relay, to match Vi16B test
    ovi->SetVoltage (slot, OVI_CHAN1, 10.0, 0.000050, -0.000050, OVI_RANGE_50UA);
    WaitmSec (5);
    ovi->ConnectAnalogBus (slot, OVI_CHAN2, OVI_RELAY_OPEN, OVI_RELAY_SENSE);
    WaitmSec (m_time);
    //measure = ovi->MeasureVoltage (slot, OVI_CHAN2);
    ovi->MeasureCurrent (slot, OVI_CHAN2, &measure, 1, 1);
    passFlag &= tester->DLog (VI16CK_AUTONUM, "Open Analog 4 Relay", measure, -0.000001, 0.000001, U_A, NULL, slot, OVI_CHAN2);

    sba->SetCalBusRelay (sbaSlot, SBA_RELAY_LO_SENSE_ANA2, SBA_RELAY_OPEN);
    sba->SetCalBusRelay (sbaSlot, SBA_RELAY_HI_SENSE_ANA2, SBA_RELAY_OPEN);
    sba->SetCalBusRelay (sbaSlot, SBA_RELAY_HI_SENSE_ANA4, SBA_RELAY_OPEN);
    sba->SetCalBusRelay (sbaSlot, SBA_RELAY_LO_SENSE_GND,  SBA_RELAY_OPEN);
    ovi->SetCurrent (slot, OVI_CHAN2, 0.0, 1.00, -1.00, OVI_RANGE_50UA); //set current on OVI Channel 2 to zero

    ovi->BoardInit (slot);
    sba->BoardInit (sbaSlot);
    WaitmSec (10);

    if (tester->GetModeVarBool ("FactoryTestMode"))
    {	
       	sprintf (comment, "Slot %d, Chan 1", slot);
	ovi->GateOn (slot);
	ovi->ConnectLocalGroundSense (slot, VI_RELAY_CLOSE);
	WaitmSec (10);

	// short FORCEH_CAL to FORCEL_CAL on the sba
	sba->ConnectDVMVoltage (sbaSlot);
	sba->SetCalBusRelay (sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_CLOSE);
	sba->SetCalBusRelay (sbaSlot, SBA_RELAY_HI_FORCE_ANA1, SBA_RELAY_CLOSE);

	ovi->SetCurrent (slot, OVI_CHAN1, 5e-6, 1.00, -1.00, OVI_RANGE_50UA); //set current on OVI Channel 1 for 5ua at 1V	
	WaitmSec (5);  // SPR 78797
	ovi->SetRelays (slot, 1, VI_RELAY_CLOSE, VI_RELAY_CALIBRATION);
	WaitmSec (m_time);
	measure = ovi->MeasureVoltage (slot, OVI_CHAN1);
	passFlag &= tester->DLog (VI16CK_AUTONUM, "Close ForceH/L Relays", measure, -0.100 * g_gB, 0.100 * g_gB, U_V, NULL, slot, OVI_CHAN1);

    // Changed from force current/measure voltage to force voltage/measure current for open relay, to match Vi16B test
    ovi->SetVoltage (slot, OVI_CHAN1, 0.0, 0.000050, -0.000050, OVI_RANGE_50UA);
    WaitmSec (5);
	ovi->WriteRegister (slot, ANALOG_BUS_RELAYS, 0x4f);  // close GS to GND and CalBus to GND
	WaitmSec (m_time);
    ovi->SetVoltage (slot, OVI_CHAN1, 10.0, 0.000050, -0.000050, OVI_RANGE_50UA);
    WaitmSec (5);
	//measure = ovi->MeasureVoltage (slot, OVI_CHAN1);
	//passFlag &= tester->DLog (VI16CK_AUTONUM, "Open ForceH Relay", measure, 1.0 - (0.2 * g_gB), 1.0 + (0.2 * g_gB), U_V, NULL, slot, OVI_CHAN1);
    ovi->MeasureCurrent (slot, OVI_CHAN1, &measure, 1, 1);
    passFlag &= tester->DLog (VI16CK_AUTONUM, "Open ForceH Relay", measure, -0.000001, 0.000001, U_A, NULL, slot, OVI_CHAN1);

    ovi->SetVoltage (slot, OVI_CHAN1, 0.0, 0.000050, -0.000050, OVI_RANGE_50UA);
    WaitmSec (5);
	ovi->WriteRegister (slot, ANALOG_BUS_RELAYS, 0x1f);  // close GS to GND and CalBus to COM
	WaitmSec (m_time);
    ovi->SetVoltage (slot, OVI_CHAN1, 10.0, 0.000050, -0.000050, OVI_RANGE_50UA);
    WaitmSec (5);
	//measure = ovi->MeasureVoltage (slot, OVI_CHAN1);
	//passFlag &= tester->DLog (VI16CK_AUTONUM, "Open ForceL Relay", measure, 1.0 - (0.2 * g_gB), 1.0 + (0.2 * g_gB), U_V, NULL, slot, OVI_CHAN1);
    ovi->MeasureCurrent (slot, OVI_CHAN1, &measure, 1, 1);
    passFlag &= tester->DLog (VI16CK_AUTONUM, "Open ForceL Relay", measure, -0.000002, 0.000002, U_A, NULL, slot, OVI_CHAN1);

		ovi->BoardInit (slot);
		sba->BoardInit (sbaSlot);
		WaitmSec (10);
	}

	g_passFlag &= passFlag;
	return passFlag ? CCV_PASSED : CCV_FAILED;
}

CCV_STATE InitializeChecker (UINT slot)
{
	g_passFlag = TRUE;

    tester->DLogTestMessage(1, "");
    tester->DLogTestTitle("Vi16 Initialize Checker");

    const char* bType = "Slot Number";
    bool passFlag = tester->DLog(0, bType, (double)slot, 0.0, (double)OEM_TOTAL_SLOTS, U_INT, NULL, slot, 0);

	ovi->BoardInit( slot);
	sba->BoardInit (SbaSlotForCageSlot(slot));

	if (tester->GetModeVarBool ("FactoryTestMode"))
		g_gB = 0.9;  // guardband 
	else
		g_gB = 1.0;

    StiViBoard* oviBoard = (StiViBoard*) ovi->GetBoard(slot);
	if (oviBoard)
	{
		g_calibrationState = oviBoard->GetCalibrated();
		oviBoard->SetCalibrated(CCV_NOT_RUN);
	}

	g_passFlag &= passFlag;
	return passFlag ? CCV_PASSED : CCV_FAILED;
}

void CleanupChecker (UINT slot)
{
	ovi->GateOff    (slot);
	ovi->BoardInit  (slot);
	sba->BoardInit  (SbaSlotForCageSlot(slot));

    StiViBoard* oviBoard = (StiViBoard*) ovi->GetBoard(slot);
	if (oviBoard && g_calibrationState != CCV_NONE)
		oviBoard->SetCalibrated(g_calibrationState);
}
