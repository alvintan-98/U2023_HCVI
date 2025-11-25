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
// FUNCTION:		Test_HVDP_8_to_1_Attenuator
//
// PARAMETERS:		Slot Number
//
// RETURN VALUE:	None
//
// PURPOSE:			Verifies the operations of the 8:1 attenuator in the PMU bus
//              
//
////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////

//	DESCRIPTION

//  - This test verifies the operations of the 8:1 attenuator in the local PMU bus in
//	the HVDP.  
//	- This attenuator when enabled, is used to divide the voltage in the local PMU bus
//	in the HVDP board with a ratio of 8:1 before connecting to the OVI for measurements.  
//	Outputs from the HVDP channels may have amplitudes in exceeds of OVI input range and
//	may cause permanent damage to the OVI.metering circuits without this attenuator.    .
//  - The 8:1 attenuator employs an 100K precision resistor network employed as a voltage
//	divider.  When enabled (energize K) the voltage in the local PMU bus in the HVDP is 
//	safely attenuated before connecting to the OVI for measurements.
//	- DUT board jumpers: None.



CCV_STATE Test_HVDP_8_to_1_Attenuator ( UINT slot )
{
  BOOL		testPassed = TRUE;
  
  double 	expectedHighClosed, expectedLowClosed, expectedHighOpen, expectedLowOpen;
  double	ovi_measured_volts[1];

	if (tester->GetGParmBool("FactoryMode"))
	{
		expectedHighClosed = 0.51;
		expectedLowClosed = 0.46;
		
		expectedHighOpen = 4.1;
		expectedLowOpen = 3.75;
	}
	else
	{
		expectedHighClosed =  0.52;
		expectedLowClosed = 0.47;
		
		expectedHighOpen = 4.15;
		expectedLowOpen = 3.85;
	}
	
	ddp->SetRef ("AllPins", DDP_VIH, 0.0);
	ddp->SetRef ("AllPins", DDP_VIL, 0.0);
	ddp->ClearRelays ();
	hvdp->BoardInit (slot);	
	ddp->SetHVDPMode ("1", HVDP_BYPASS);
	ddp->PinRelayState ("1", DDP_DUT_DRV_CLOSE);
	ddp->PinRelay ("1", HVDP_CONNECT_DUT, DDP_RELAY_OPEN);
	ddp->PinRelay ("1", HVDP_CONNECT_BUS, DDP_RELAY_CLOSE);
	ddp->PinRelay ("1", HVDP_CONNECT_CAL_FORCEH, DDP_RELAY_CLOSE);
	ddp->PinRelay ("1", HVDP_CONNECT_CAL_FORCEL, DDP_RELAY_CLOSE);

	ovi->SetCurrent (oviBoardSlot, 1, 0.0, 4.0, 0.0);
	ovi->BoardInit (oviBoardSlot);
	ovi->SetRelays (oviBoardSlot, 1, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
	ovi->SetCurrent (oviBoardSlot, 1, 0.0, 4.0, 0.0);
	ovi->GateOn(oviBoardSlot, 1);

	ddp->SetRef ("1", DDP_VIH, 4.0);

	ddp->BurstEnableAt ("dc_level");
	WaitmSec(5);
	ovi->MeasureVoltage (oviBoardSlot, 1, ovi_measured_volts);
	testPassed &= tester->DLog (AUTONUM, "8-1 Attenuator ByPassed", ovi_measured_volts[0], expectedLowOpen, expectedHighOpen, U_V, "Attenuator Relay OPEN", slot, 1);
	ddp->ForceIdle ();
	ddp->PinRelay ("1", HVDP_CONNECT_ATTENUATOR, DDP_RELAY_CLOSE);
	ddp->BurstEnableAt ("dc_level");
	WaitmSec(5);
	ovi->MeasureVoltage (oviBoardSlot, 1, ovi_measured_volts);
	testPassed &= tester->DLog(AUTONUM, "8-1 Attenuator Enable", ovi_measured_volts[0], expectedLowClosed, expectedHighClosed, U_V, "Attenuator Relay CLOSED", slot, 1);
	ddp->ForceIdle ();
	ddp->SetRef ("1", DDP_VIH, 0.0);
	ovi->GateOff(oviBoardSlot, 1);
	ovi->SetRelays (oviBoardSlot, 1, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
	ddp->PinRelay ("1", HVDP_CONNECT_DUT, DDP_RELAY_OPEN);
	ddp->PinRelay ("1", HVDP_CONNECT_BUS, DDP_RELAY_OPEN);
	ddp->PinRelay ("1", HVDP_CONNECT_CAL_FORCEH, DDP_RELAY_OPEN);
	ddp->PinRelay ("1", HVDP_CONNECT_CAL_FORCEL, DDP_RELAY_OPEN);
	ddp->PinRelay ("1", HVDP_CONNECT_ATTENUATOR, DDP_RELAY_OPEN);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
