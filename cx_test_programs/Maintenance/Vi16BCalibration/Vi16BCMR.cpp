/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "TestExecApi.h"
#include "Vi16BCalibration.h"

#include "Ovi/OviIDriver.h"
#include <Multipliers.h>       // For mA, uA, etc.  Should be last #include

CCV_STATE CalBCMR (UINT slot)
{
	char comment[512];
	BOOL passFlag = TRUE;
	const char* dlogName = "CMR";
	int cmr_val;			
	double cmr_0, cmr_2048, cmr_2048Z, cmr_4095, cmr_gain;
    ovi->GateOff(slot);
    ovi->SetVi16BExtended(slot, FALSE);
	tester->DLogTestTitle("VI16BCAL CMR Calibration");

	for (int i = 1 ; i <= VI16_PINS ; i++)
    {
		ovi->GateOn(slot, i);
		ovi->SetVoltage (slot, i, 0.0, 5 mA, -5.0 mA, VI_RANGE_5MA, VI_RANGE_16V);

		ovi->WriteRegister (slot, VI_CMR_DAC_BASE + i -1, 32768); 
		WaitmSec (10);
		cmr_2048Z = ovi->MeasureAverageCurrent( slot, i, 1000, 10e-6);
		ovi->WriteRegister (slot, VI_CMR_DAC_BASE + i -1, 32768); 
		ovi->SetVoltage( slot, i, 8.0, 5 mA, -5.0 mA, VI_RANGE_5MA, VI_RANGE_16V);
		WaitmSec (10);
		cmr_2048 = ovi->MeasureAverageCurrent( slot, i, 1000, 10e-6);
		
		ovi->WriteRegister (slot, VI_CMR_DAC_BASE + i -1, 0);
		WaitmSec (10);
		cmr_0 = ovi->MeasureAverageCurrent( slot, i, 1000, 10e-6);
		snprintf(comment,sizeof(comment),"5MA Rng CMR DAC=0000");
		passFlag &= tester->DLog((i == 1) ? abs(VI16BCAL_AUTONUM) : VI16BCAL_AUTONUM, dlogName, cmr_0, 20e-6, 250e-6, U_uA, comment, slot, i);

		ovi->WriteRegister (slot, VI_CMR_DAC_BASE + i -1, 65535);
		WaitmSec (10);
		cmr_4095 = ovi->MeasureAverageCurrent( slot, i, 1000, 10e-6);
		snprintf(comment,sizeof(comment),"5MA Rng CMR DAC=4095");
		passFlag &= tester->DLog(VI16BCAL_AUTONUM, dlogName, cmr_4095, -250e-6, -20e-6, U_uA, comment, slot, i);

		cmr_gain = (cmr_4095 - cmr_0)/65536.0;
		cmr_val = 32768 - ( (int) ((cmr_2048 - cmr_2048Z)/ cmr_gain) ); 

		snprintf(comment,sizeof(comment),"CMR value");
		passFlag &= tester->DLog(VI16BCAL_AUTONUM, dlogName, cmr_val, 0x0100, 0xFF00, U_HEX16, comment, slot, i);
		ovi->WriteRegister (slot, VI_CMR_DAC_BASE + i -1, cmr_val);
		ovi->SetVoltage( slot, i, 0.0, 5 mA, -5.0 mA, VI_RANGE_5MA, VI_RANGE_16V);
        ovi->SetCMR(slot, i, cmr_val);
		ovi->GateOff(slot, i);
    }
    ovi->SetVi16BExtended(slot, FALSE);
	g_passFlag &= passFlag;
	return passFlag ? CCV_PASSED : CCV_FAILED;
}

