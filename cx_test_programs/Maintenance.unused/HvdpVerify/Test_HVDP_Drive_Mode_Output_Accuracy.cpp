/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "MSVSDefs.h"
#include "StdAfx.h"

#include "TestExecApi.h"
#include "VerifyHvdp.h"

////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
//
// FUNCTION:		Test_HVDP_Drive_Mode_Output_Accuracy
//
// PARAMETERS:		Slot Number
//
// RETURN VALUE:	None
//
// PURPOSE:			
//              
//
////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
CCV_STATE Test_HVDP_Drive_Mode_Output_Accuracy ( UINT slot, int dlogNumber )
{
  double 	expectedHigh, expectedLow;
  double	ovi_measured_volts[1];
  double	amplitude, error;
  int		channel;
  char		buff[128], buff2[128], buff3[128];

  BOOL		testPassed = TRUE;

 double FieldFactor =1;
 if (tester->GetModeVarBool ("FactoryMode")) FieldFactor = 1; else FieldFactor = 1;

	ddp->SetRef ("AllPins", DDP_VIH, 0.0);
	ddp->SetRef ("AllPins", DDP_VIL, 0.0);
	ddp->ClearRelays ();
	hvdp->BoardInit (slot);	
	ovi->BoardInit (g_oviBoardSlot);
	ovi->SetRelays (g_oviBoardSlot, 1, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
	ovi->SetCurrent (g_oviBoardSlot, 1, 0.0, 5.0, -2.0);
	ovi->GateOn(g_oviBoardSlot, 1);

	ddp->SetHVDPMode ("AllPins", HVDP_DRIVE);
	for (channel = 1; channel <= 16; channel++) {
		sprintf (buff, "%d", channel);
		ddp->PinRelayState (buff, DDP_DUT_DRV_CLOSE);
		ddp->PinRelay (buff, HVDP_CONNECT_DUT, DDP_RELAY_OPEN);
		ddp->PinRelay (buff, HVDP_CONNECT_BUS, DDP_RELAY_CLOSE);
		ddp->PinRelay (buff, HVDP_CONNECT_CAL_FORCEH, DDP_RELAY_CLOSE);
		ddp->PinRelay (buff, HVDP_CONNECT_CAL_FORCEL, DDP_RELAY_CLOSE);
		ddp->PinRelay (buff, HVDP_CONNECT_ATTENUATOR, DDP_RELAY_CLOSE);
		ddp->BurstEnableAt ("dc_level");

		int count=0;
		for (amplitude = -3; amplitude <= 26; amplitude = amplitude + 1, count++) {			
			ddp->SetRef (buff, DDP_VIH, amplitude );
			WaitmSec(3);
			if (amplitude < 0) {
				expectedHigh	= ((amplitude * 0.99375)	+ 0.125) * FieldFactor;  
				expectedLow		= ((amplitude * 1.00625)	- 0.125) * FieldFactor;  
			}
			else {
				expectedLow		= ((amplitude * 0.99375) - 0.125) * FieldFactor;  
				expectedHigh	= ((amplitude * 1.00625) + 0.125) * FieldFactor;  
			}
			ovi->MeasureVoltage (g_oviBoardSlot, 1, ovi_measured_volts);
			error = 100 * ((8 * ovi_measured_volts[0]) - amplitude) / amplitude;
			sprintf (buff2, "Drive Mode Output Accuracy");
			sprintf (buff3, " At Input = %.4f V",amplitude/5); 
			// Since the datalog comments is changing per Amplitude we need to have a unique ID per Amplitude.
			testPassed &= tester->DLog(abs(AUTONUM)+count, buff2, 8 * ovi_measured_volts[0], expectedLow, expectedHigh, U_V, buff3, slot, channel);
		}
		ddp->SetRef (buff, DDP_VIH, 0.0);
		ddp->ForceIdle ();
		ddp->PinRelay (buff, HVDP_CONNECT_DUT, DDP_RELAY_OPEN);
		ddp->PinRelay (buff, HVDP_CONNECT_BUS, DDP_RELAY_OPEN);
	}
	ovi->GateOff(g_oviBoardSlot, 1);
	ovi->SetRelays (g_oviBoardSlot, 1, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
	ovi->BoardInit (g_oviBoardSlot);
	ddp->PinRelay (buff, HVDP_CONNECT_CAL_FORCEH, DDP_RELAY_OPEN);
	ddp->PinRelay (buff, HVDP_CONNECT_CAL_FORCEL, DDP_RELAY_OPEN);

    g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

