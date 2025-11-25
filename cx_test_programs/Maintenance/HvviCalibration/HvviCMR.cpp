/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "TestExecApi.h"
#include "HvviCalibration.h"

#include "Hvvi/HvviIDriver.h"

bool CalCMR (UINT slot)
{
	char comment[512];
	BOOL passFlag = TRUE;
	const char* dlogName = "CMR";
	int cmr_val;			
	double cmr_0, cmr_2048, cmr_2048Z, cmr_4095, cmr_gain;

	tester->DLogTestTitle("Common Mode Range");

	for (int i = 1 ; i <= HVVI_PINS ; i++)
	{
		hvvi->WaitForPulseReady(slot, i);
		hvvi->GateOn(slot, i);
		hvvi->SetIClamps  (slot, i, 100.0, -100.0, HVVI_RANGE_5MA);
		hvvi->SetVClamps  (slot, i, 52.0, -52.0,   HVVI_RANGE_100V);
		hvvi->SetVoltage( slot, i, 0.0, HVVI_RANGE_100V, 40000);

		hvvi->WriteRegister (slot, CMR_DAC_BASE + i -1, 32768); 
		hvvi->WaitWithSlotWrite(1000 * 10, slot);
		cmr_2048Z = hvvi->MeasureAverageCurrent( slot, i, 100, 10e-6);
		hvvi->WriteRegister (slot, CMR_DAC_BASE + i -1, 32768); 
		hvvi->SetVoltage( slot, i, 48.0, HVVI_RANGE_100V, 40000);
		hvvi->WaitWithSlotWrite(1000 * 10, slot);
		cmr_2048 = hvvi->MeasureAverageCurrent( slot, i, 100, 10e-6);

		hvvi->WriteRegister (slot, CMR_DAC_BASE + i -1, 0);
		hvvi->WaitWithSlotWrite(1000 * 10, slot);
		cmr_0 = hvvi->MeasureAverageCurrent( slot, i, 100, 10e-6);
		snprintf(comment,sizeof(comment),"5MA Rng CMR DAC=0000");
		passFlag &= tester->DLog(abs(HVVICAL_AUTONUM), dlogName, cmr_0, -250e-6, -20e-6, U_uA, comment, slot, i);

		hvvi->WriteRegister (slot, CMR_DAC_BASE + i -1, 65535);
		hvvi->WaitWithSlotWrite(1000 * 10, slot);
		cmr_4095 = hvvi->MeasureAverageCurrent( slot, i, 100, 10e-6);
		snprintf(comment,sizeof(comment),"5MA Rng CMR DAC=4095");
		passFlag &= tester->DLog(HVVICAL_AUTONUM, dlogName, cmr_4095, 20e-6, 250e-6, U_uA, comment, slot, i);

		cmr_gain = (cmr_4095 - cmr_0)/65536.0;
		cmr_val = 32768 - ( (int) ((cmr_2048 - cmr_2048Z)/ cmr_gain) ); 

		snprintf(comment,sizeof(comment),"CMR value");
		passFlag &= tester->DLog(HVVICAL_AUTONUM, dlogName, cmr_val, 0x0100, 0xFF00, U_HEX16, comment, slot, i);
		hvvi->WriteRegister (slot, CMR_DAC_BASE + i -1, cmr_val);
		hvvi->SetVoltage( slot, i, 0.0, HVVI_RANGE_100V, 40000);
		hvvi->SetCMR(slot, i, cmr_val);
		hvvi->GateOff(slot, i);
	}
	g_passFlag &= passFlag;
	return passFlag;
}

