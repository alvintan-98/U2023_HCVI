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
// FUNCTION:		Test_HVDP_DutLoad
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
CCV_STATE Test_HVDP_DutLoad ( UINT slot )
{
  double	ovi_measured_volts[1];

  BOOL		testPassed = TRUE;

  double 	expectedHighClosed, expectedLowClosed, expectedHighOpen, expectedLowOpen;
  if (tester->GetGParmBool("FactoryMode"))
	{
		expectedHighClosed = 1.20;
		expectedLowClosed = 1.00;
		
		expectedHighOpen = 4.1;
		expectedLowOpen = 3.8;
	}
	else
	{
		expectedHighClosed =  1.20;
		expectedLowClosed = 1.0;
		
		expectedHighOpen = 4.25;
		expectedLowOpen = 3.7;
	}

	ddp->SetRef ("AllPins", DDP_VIH, 0.0);
	ddp->SetRef ("AllPins", DDP_VIL, 0.0);
	ddp->ClearRelays ();
	hvdp->BoardInit (slot);	
	ovi->GateOff(oviBoardSlot, 1);
	ovi->BoardInit (oviBoardSlot);
	ddp->PinRelay ("1", HVDP_CONNECT_CAL_FORCEH, DDP_RELAY_CLOSE);
	ddp->PinRelay ("1", HVDP_CONNECT_CAL_FORCEL, DDP_RELAY_CLOSE);
	ddp->PinRelay ("1", HVDP_CONNECT_DUT_LOAD, DDP_RELAY_CLOSE);
	ovi->SetRelays (oviBoardSlot, 1, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
	ovi->SetCurrent (oviBoardSlot, 1, 20e-3, 4.0, 0.0);
	ovi->GateOn(oviBoardSlot, 1);
	WaitmSec(1);

	ovi->MeasureVoltage (oviBoardSlot, 1, ovi_measured_volts);
	testPassed &= tester->DLog(AUTONUM, "DUT LOAD Relay & Connections", ovi_measured_volts[0], expectedLowClosed, expectedHighClosed, U_V, "DUT LOAD Relay CLOSED.", slot, 1);
	ovi->GateOff(oviBoardSlot, 1);
	ovi->SetCurrent (oviBoardSlot, 1, 0, 4.0, 0.0);
	ddp->PinRelay ("1", HVDP_CONNECT_DUT_LOAD, DDP_RELAY_OPEN);
	ovi->SetCurrent (oviBoardSlot, 1, 20e-3, 4.0, 0.0);
	ovi->GateOn(oviBoardSlot, 1);
	WaitmSec(1);

	ovi->MeasureVoltage (oviBoardSlot, 1, ovi_measured_volts);
	testPassed &= tester->DLog(AUTONUM, "DUT LOAD Relay & Connections", ovi_measured_volts[0], expectedLowOpen, expectedHighOpen, U_V, "DUT LOAD Relay OPEN.", slot, 1);
	ovi->GateOff(oviBoardSlot, 1);
	ovi->SetCurrent (oviBoardSlot, 1, 0, 4.0, 0.0);
	ovi->SetRelays (oviBoardSlot, 1, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
	ovi->BoardInit (oviBoardSlot);
	ddp->PinRelay ("1", HVDP_CONNECT_CAL_FORCEH, DDP_RELAY_OPEN);
	ddp->PinRelay ("1", HVDP_CONNECT_CAL_FORCEL, DDP_RELAY_OPEN);
	ddp->PinRelay ("1", HVDP_CONNECT_DUT_LOAD, DDP_RELAY_CLOSE);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
