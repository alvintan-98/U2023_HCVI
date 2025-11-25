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
// PURPOSE:			Verifies the operations of the Analog Bus 4 in the HVDP
//              
//
////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////

//	DESCRIPTION

//  - This test verifies the operations of the Analog Bus 4 in the HVDP.  
//	- The Analog Bus 1 s used to connect the local PMU bus in the HVDP board 
//	to the OVI for measurements.  
//	- Outputs from the HVDP channels may have amplitudes in exceeds of OVI input
//	range and may cause permanent damage to the OVI.metering circuits.  Enable the
//	8:1 attenuator when the PMU voltage is above 15V in amplitude.
//  - The Analog Bus 4 is tested by connecting HVDP channel 1 output to the OVI via
//	the local PMU bus in the HVDP.  By setting the OVI force current to 10 mA the 
//	current source will saturate if connections in the Analog Bus 4 is not establihed.
//  Saturation is detected when voltage measured by the OVI equals to the current 
//	source clamp voltage.
//	- DUT board jumpers: None.
//

CCV_STATE Test_HVDP_ABus4 ( UINT slot )
{
  double	ovi_measured_volts[1];
  BOOL		testPassed = TRUE;
  double 	expectedHighClosed, expectedLowClosed, expectedHighOpen, expectedLowOpen;
  
 if (tester->GetGParmBool("FactoryMode"))
	{
		expectedHighClosed = 3.1;
		expectedLowClosed = 2.8;
		
		expectedHighOpen = 4.25;
		expectedLowOpen = 3.7;
	}
	else
	{
		expectedHighClosed =  3.2;
		expectedLowClosed = 2.7;
		
		expectedHighOpen = 4.3;
		expectedLowOpen = 3.6;
	}

	ddp->SetRef ("AllPins", DDP_VIH, 0.0);
	ddp->SetRef ("AllPins", DDP_VIL, 0.0);
	ddp->ClearRelays ();
	ovi->BoardInit (oviBoardSlot);
	ovi->ConnectAnalogBus(oviBoardSlot, 2, VI_RELAY_CLOSE, VI_RELAY_SENSE);
	ovi->SetCurrent (oviBoardSlot, 2, 10.0e-6, 4.0, 0.0);
	hvdp->BoardInit (slot);	
	ddp->PinRelayState ("1", DDP_DUT_DRV_CLOSE);
	ddp->PinRelay ("1", HVDP_CONNECT_DUT, DDP_RELAY_OPEN);
	ddp->PinRelay ("1", HVDP_CONNECT_BUS, DDP_RELAY_CLOSE);
	ddp->PinRelay ("1", HVDP_CONNECT_ABUS4, DDP_RELAY_CLOSE);
	ddp->SetRef ("1", DDP_VIH, 3.0);
	ovi->GateOn(oviBoardSlot, 2);
	ddp->BurstEnableAt ("dc_level");
	WaitmSec(1);


	WaitmSec(5);
	ovi->MeasureVoltage (oviBoardSlot, 2, ovi_measured_volts);
	testPassed &= tester->DLog(AUTONUM, "ABUS_4 Relay & Connections", ovi_measured_volts[0], expectedLowClosed, expectedHighClosed, U_V, "HVDP ABUS4 Relay CLOSED", slot, 1);
	ddp->ForceIdle ();
	ddp->PinRelay ("1", HVDP_CONNECT_ABUS4, DDP_RELAY_OPEN);
	ddp->BurstEnableAt ("dc_level");
	WaitmSec(1);
	

	ovi->MeasureVoltage (oviBoardSlot, 2, ovi_measured_volts);
	testPassed &= tester->DLog(AUTONUM, "ABUS_4 Relay & Connections", ovi_measured_volts[0], expectedLowOpen, expectedHighOpen, U_V, "HVDP ABUS4 Relay OPEN", slot, 1);
	ddp->ForceIdle ();
	ddp->SetRef ("AllPins", DDP_VIH, 0.0);
	ovi->SetCurrent (oviBoardSlot, 2, 0.0e-6, 6.0, -6.0);
	ovi->GateOff(oviBoardSlot, 1);
	ovi->ConnectAnalogBus(oviBoardSlot, 2, VI_RELAY_OPEN, VI_RELAY_SENSE);
	ovi->BoardInit (oviBoardSlot);
	ddp->PinRelayState ("1", DDP_DUT_DRV_OPEN);
	ddp->PinRelay ("1", HVDP_CONNECT_BUS, DDP_RELAY_OPEN);
	ddp->PinRelay ("1", HVDP_CONNECT_ABUS4, DDP_RELAY_OPEN);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
