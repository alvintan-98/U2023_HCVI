/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "MSVSDefs.h"
#include "StdAfx.h"

#include "TestExecApi.h"

#include "CheckHvdp.h"

CCV_STATE Test_HVDP_DUT_and_BUS_Relays ( UINT slot )
{
  double 	current, ovi_measured_volts[1];
  int		channel;
  char		pin[128], comment_1[128], comment_2[128], comment_3[128], comment_4[128];

  BOOL		testPassed = TRUE;

  double 	expectedHighClosed, expectedLowClosed, expectedHighOhms, expectedLowOhms;

	if (tester->GetGParmBool("FactoryMode"))
	{
		expectedHighClosed = 2.3;
		expectedLowClosed = 1.9;
		expectedHighOhms = 7.0;
		expectedLowOhms = 3.0;
	}
	else
	{
		expectedHighClosed = 2.4;
		expectedLowClosed = 1.8;
		expectedHighOhms = 7.0;
		expectedLowOhms =  3.0;
	}

	if (poky)
		sba->WriteDutBusRegister(1,0x02);	// Close Super Node GND Relay 
	ddp->SetRef ("AllPins", DDP_VIH, 0.0);
	ddp->SetRef ("AllPins", DDP_VIL, 0.0);
	hvdp->BoardInit (slot);	
	hvdp->WriteRegister( slot, 0x11, 0xCF);	// Energize K3 and K6 (CalForceHi and CalForceLo) only
	ovi->GateOff(oviBoardSlot, 1);
	ovi->BoardInit (oviBoardSlot);
	ovi->SetRelays (oviBoardSlot, 1, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
	ovi->ConnectLocalGroundSense (oviBoardSlot, VI_RELAY_OPEN);
	current = 100.0e-3;
  	ovi->SetCurrent (oviBoardSlot, 1, current, 2.0, 0.0);
	sprintf (comment_2, "DUT Relay CLOSED, BUS Relay CLOSED");
	sprintf (comment_3, "DUT Relay OPEN,   BUS Relay CLOSED");
	sprintf (comment_4, "DUT Relay CLOSED,   BUS Relay OPEN");
	for (channel = 1; channel <= 16; channel = channel + 1) {
		sprintf (pin, "%d", channel);
		sprintf (comment_1, "DUT Relay and Connections");
		hvdp->WriteRegister( slot, channel + 0xFF, 0xEE);	// Energize K1 and K5 (Bus and DUT) only
		ovi->GateOn(oviBoardSlot, 1);
		WaitmSec(3);	//  Just have to wait !!!
	
		ovi->MeasureVoltage (oviBoardSlot, 1, ovi_measured_volts);
		ovi->GateOff(oviBoardSlot, 1);
		testPassed &= tester->DLog(abs(AUTONUM), comment_1, (ovi_measured_volts[0]/current), expectedLowOhms, expectedHighOhms, U_Ohms, comment_2, slot, channel);

		hvdp->WriteRegister( slot, channel + 0xFF, 0xEF);	// Energize K5 (DUT) only
		ovi->GateOn(oviBoardSlot, 1);
		WaitmSec(3);	//  Just have to wait !!!
		ovi->MeasureVoltage (oviBoardSlot, 1, ovi_measured_volts);
		ovi->GateOff(oviBoardSlot, 1);
		testPassed &= tester->DLog(abs(AUTONUM)+10, "DUT & Bus Relay Operations", ovi_measured_volts[0], expectedLowClosed, expectedHighClosed, U_V, comment_3, slot, channel);

		hvdp->WriteRegister( slot, channel + 0xFF, 0xFE);	// Energize K1 (BUS) only
		ovi->GateOn(oviBoardSlot, 1);
		WaitmSec(3);	//  Just have to wait !!!
		ovi->MeasureVoltage (oviBoardSlot, 1, ovi_measured_volts);
		ovi->GateOff(oviBoardSlot, 1);
		testPassed &= tester->DLog(abs(AUTONUM)+20, "DUT & Bus Relay Operations", ovi_measured_volts[0], expectedLowClosed, expectedHighClosed, U_V, comment_4, slot, channel);

		hvdp->WriteRegister( slot, channel + 0xFF, 0xFF);
	}
	ovi->GateOff(oviBoardSlot, 1);
  	ovi->SetCurrent (oviBoardSlot, 1, 0.0, 4.0, 0.0);
	ovi->BoardInit (oviBoardSlot);
	ddp->PinRelay ("AllPins", HVDP_CONNECT_CAL_FORCEH, DDP_RELAY_OPEN);
	ddp->PinRelay ("AllPins", HVDP_CONNECT_CAL_FORCEL, DDP_RELAY_OPEN);
	hvdp->BoardInit (slot);	
	if (poky)
		sba->WriteDutBusRegister(1,0x00);	// Clear Super Node GND Relay 
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
