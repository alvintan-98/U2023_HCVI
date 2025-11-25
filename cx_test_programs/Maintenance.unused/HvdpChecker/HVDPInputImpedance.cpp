/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "MSVSDefs.h"
#include "StdAfx.h"

#include "TestExecApi.h"

#include "CheckHvdp.h"

////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
//
// FUNCTION:		Test_HVDP_ABus3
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
CCV_STATE Test_HVDP_Input_Impedance ( UINT slot )
{
  double 	expectedHigh, expectedLow, expect, current;
  double	ovi_measured_volts[1];
  double	error;
  int		channel;
  char		buff2[128], buff3[128];

  BOOL		testPassed = TRUE;

	ddp->SetRef ("AllPins", DDP_VIH, 0.0);
	ddp->SetRef ("AllPins", DDP_VIL, 0.0);
	hvdp->BoardInit (slot);	
	hvdp->WriteRegister( slot, 0x11, 0xCF);	// Energize K3 and K6 only
	ovi->GateOff(oviBoardSlot, 1);
  	ovi->BoardInit (oviBoardSlot);
	ovi->SetRelays (oviBoardSlot, 1, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
	current = 100.0e-6;
  	ovi->SetCurrent (oviBoardSlot, 1, current, 10.5, 0.0);
	for (channel = 1; channel <= 16; channel = channel + 1) {
		hvdp->WriteRegister( slot, channel + 0xFF, 0xF6);	// Energize K1 and K4 only
		ovi->GateOn(oviBoardSlot, 1);
		WaitmSec(100);	//  Just have to wait !!!
		expectedLow		=   99.0e3;
		expectedHigh	=  101.0e3;
		expect			= current * 100.0e3;
		ovi->MeasureVoltage (oviBoardSlot, 1, ovi_measured_volts);
		WaitmSec(2);
		ovi->GateOff(oviBoardSlot, 1);
		error = 100 * ((ovi_measured_volts[0]) - expect) / expect;
		sprintf (buff2, "HVDP Ch %d Input Impedance", channel);
		sprintf (buff3, "Actual Tolerance = %.4f %%",error);
		testPassed &= tester->DLog(AUTONUM, buff2, ovi_measured_volts[0] / current, expectedLow, expectedHigh, U_kOhms, buff3, slot, channel);
		hvdp->WriteRegister( slot, channel + 0xFF, 0xFF);
	}
  	ovi->SetCurrent (oviBoardSlot, 1, 0.0e-6, 4.0, 0.0);	// ovi force current
	ovi->SetRelays (oviBoardSlot, 1, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
	ovi->BoardInit (oviBoardSlot);
	ddp->PinRelay ("AllPins", HVDP_CONNECT_CAL_FORCEH, DDP_RELAY_OPEN);
	ddp->PinRelay ("AllPins", HVDP_CONNECT_CAL_FORCEL, DDP_RELAY_OPEN);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
