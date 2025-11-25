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
// FUNCTION:		Test_HVDP_CalBus
//
// PARAMETERS:		Slot Number
//
// RETURN VALUE:	None
//
// PURPOSE:			Verifies the operations of the Cal Bus in the HVDP
//              
//
////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////

//	DESCRIPTION

//  - This test verifies the operations of the Cal Bus 1 in the HVDP.  
//	- The Cal Bus is used to connect the local PMU bus in the HVDP board 
//	to the OVI for measurements.  
//	- Outputs from the HVDP channels may have amplitudes in exceeds of OVI input
//	range and may cause permanent damage to the OVI.metering circuits.  Enable the
//	8:1 attenuator when the PMU voltage is above 15V in amplitude.
//  - The Cal Bus is tested by forcing current from the OVI board into the 50-ohm 
//	resistor located in	the DUT board via the CalBus.  The curent source will saturate
//	if connection in the Cal Bus is not establihed.  Saturation is detected when 
//	voltage measured by the OVI equals to the current source clamp voltage.
//	- DUT board jumpers: Jumper across DUT load resistor and Ground. .
//

CCV_STATE Test_HVDP_CalBus ( UINT slot )
{
  double 	expectedHigh, expectedLow, current, clamp_hi, clamp_lo;
  double	ovi_measured_volts[1];
  BOOL		testPassed = TRUE;


  double 	expectedHighClosed, expectedLowClosed, expectedHighOpen, expectedLowOpen;
 
  
  current  = 20e-3;
  clamp_hi = 3.0;
  clamp_lo = 0.0;
    
  if (tester->GetGParmBool("FactoryMode"))
	{
		expectedHighClosed = current * 60.0;
		expectedLowClosed = current * 50.0;
		
		expectedHighOpen = (clamp_hi + 0.2);
		expectedLowOpen = (clamp_hi -0.2);
	}
	else
	{
		expectedHighClosed = current * 60.0;
		expectedLowClosed = current * 50.0;
		
		expectedHighOpen = (clamp_hi + 0.3);
		expectedLowOpen = (clamp_hi - 0.3);
	}

	ddp->SetRef ("AllPins", DDP_VIH, 0.0);
	ddp->SetRef ("AllPins", DDP_VIL, 0.0);
	ddp->ClearRelays ();
	hvdp->BoardInit (slot);	
	ddp->PinRelay ("1", HVDP_CONNECT_CAL_FORCEH, DDP_RELAY_CLOSE);
	ddp->PinRelay ("1", HVDP_CONNECT_CAL_FORCEL, DDP_RELAY_CLOSE);
	ddp->PinRelay ("1", HVDP_CONNECT_DUT_LOAD, DDP_RELAY_CLOSE);
	ovi->BoardInit (oviBoardSlot);
	ovi->SetRelays (oviBoardSlot, 1, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);

	ovi->SetCurrent (oviBoardSlot, 1, current, clamp_hi, clamp_lo);
	ovi->GateOn(oviBoardSlot, 1);
	WaitmSec(3);
	expectedLow  = current * 50.0;
	expectedHigh = current * 60.0;
	
	
	ovi->MeasureVoltage (oviBoardSlot, 1, ovi_measured_volts);
	testPassed &= tester->DLog(AUTONUM, "CalForceHi Relay & Connections", ovi_measured_volts[0], expectedLowClosed, expectedHighClosed, U_V, "CalForceHi Relay CLOSED", slot, 1);
	ovi->GateOff(oviBoardSlot, 1);
	ddp->PinRelay ("1", HVDP_CONNECT_CAL_FORCEH, DDP_RELAY_OPEN);
	ovi->GateOn(oviBoardSlot, 1);
	WaitmSec(3);
	ovi->MeasureVoltage (oviBoardSlot, 1, ovi_measured_volts);
	testPassed &= tester->DLog(AUTONUM, "CalForceHi Relay & Connections", ovi_measured_volts[0], expectedLowOpen, expectedHighOpen, U_V, "CalForceHi Relay OPEN", slot, 1);
	ovi->GateOff(oviBoardSlot, 1);
	ovi->SetCurrent (oviBoardSlot, 1, 0, 5.0, 0.0);
	ovi->SetRelays (oviBoardSlot, 1, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
	ovi->BoardInit (oviBoardSlot);
	ddp->PinRelay ("1", HVDP_CONNECT_CAL_FORCEH, DDP_RELAY_OPEN);
	ddp->PinRelay ("1", HVDP_CONNECT_CAL_FORCEL, DDP_RELAY_OPEN);
	ddp->PinRelay ("1", HVDP_CONNECT_DUT_LOAD, DDP_RELAY_OPEN);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
