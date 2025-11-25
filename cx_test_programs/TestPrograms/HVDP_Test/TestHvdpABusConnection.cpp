/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "MSVSDefs.h"
#include "StdAfx.h"

#include "TestExecApi.h"

extern	Hvdp	*hvdp;

extern	UINT		oviBoardSlot;

extern	int	Mode_Verbose_ON;


UINT GetDpcBoardSlot(UINT slot);
void Set_DPC_Volt ( void );
BOOL Test_DPC_Volt ( UINT slot );
BOOL Test_HVDP_ABus2 ( UINT slot );
BOOL Test_HVDP_ABus1 ( UINT slot);
BOOL Test_HVDP_CalBus ( UINT slot );
BOOL Test_HVDP_DutLoad_and_CalForce_Relay ( UINT slot );
BOOL Test_HVDP_Input ( UINT slot );
BOOL Test_HVDP_Output ( UINT slot );
BOOL Test_HVDP_Input_Impedance ( UINT slot );


////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
//
// FUNCTION:		HVDP TestHvdpABusConnection
//
// PARAMETERS:		Slot Number and Dlog Number
//
// RETURN VALUE:	None
//
// PURPOSE:			Test Analog Bus Connection
//					Verifies that HVDP can be conneced to another board (OVI)
//					 via the analog bus 1 and 2. 
//					- Any desired range can be set within the module
//					- DPC is used as input while the OVI PMU is used to read the output
//					- DPC pins are connected to the corresponding HVDP pins while 
//					   OVI is connected to the HVDP through the analog bus 1 and 2
//              
//
////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////
void TestHvdpABusConnection(UINT slot, int dLogNumber)
{
  char		*testName = "Hvdp Analog Bus Connection";
  int		i = 0;
  BOOL		passFlag;
  UINT		dpcBoardSlot;
	
	hvdp->BoardInit( slot);
	passFlag = TRUE;
	ovi->BoardInit (oviBoardSlot);
	ovi->ConnectLocalGroundSense (oviBoardSlot, OVI_RELAY_CLOSE);
	ovi->SetCurrent (oviBoardSlot, 1, 0.0, 7.0, -7.0, OVI_RANGE_5UA);	// ovi force current
	dpcBoardSlot = GetDpcBoardSlot(slot); 
	ovi->ConnectLocalGroundSense (oviBoardSlot, OVI_RELAY_OPEN);
	ddp->ClearRelays();
	ddp->SetHVDPMode ("AllPins", HVDP_BYPASS);
//	Set_DPC_Volt ();
//	passFlag &= Test_HVDP_CalBus (slot);	// 0.5 Volt output test
//	passFlag &= Test_HVDP_DutLoad_and_CalForce_Relay (slot);
//	passFlag &= Test_HVDP_ABus1 (slot);
//	passFlag &= Test_HVDP_ABus2 (slot);		// 0.5 Volt output test
//	passFlag &= Test_HVDP_Input_Impedance (slot);	
	passFlag &= Test_HVDP_Input (slot);
	passFlag &= Test_HVDP_Output (slot);
	ddp->ClearRelays();
	if (passFlag) {
		tester->DLog (AUTONUM, testName, "PASSED");
	}
	else {
		tester->SetFailed ();
		tester->DLog (AUTONUM, testName, "FAILED");
	}
	return;
}


BOOL Test_HVDP_Output ( UINT slot )
{
  double 	expectedHigh, expectedLow;
  double	ovi_measured_volts[1];
  double	i, error;
  int		channel;
  char		buff[128], buff2[128], buff3[128];

  BOOL		passFlag;

	ovi->SetCurrent (oviBoardSlot, 1, 0.0, 10.0, -10.0);	// ovi force current
	ddp->SetRef ("AllPins", DDP_VIH, 0.0);
	ddp->SetRef ("AllPins", DDP_VIL, 0.0);
	ddp->ClearRelays ();							// Disconnect DPC and HVDP relays
	hvdp->BoardInit (slot);	
	for (channel = 1; channel <= 16; channel = channel + 1) {
//	  	hvdp->BoardInit (slot);
		sprintf (buff, "Pin%d", channel);
		ddp->SetHVDPMode (buff, HVDP_DRIVE);
		ddp->PinRelayState (buff, DDP_DUT_DRV_CLOSE);
		ddp->PinRelay (buff, HVDP_CONNECT_CAL_FORCEH, DDP_RELAY_CLOSE);
		ddp->PinRelay (buff, HVDP_CONNECT_BUS, DDP_RELAY_CLOSE);
		ddp->PinRelay (buff, HVDP_CONNECT_CAL_FORCEH, DDP_RELAY_CLOSE);
		ddp->PinRelay (buff, HVDP_CONNECT_CAL_FORCEL, DDP_RELAY_CLOSE);
		ovi->SetRelays (oviBoardSlot, 1, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
		ovi->GateOn(oviBoardSlot, 1);

		hvdp->WriteRegister( 18, 0x11, 0x4F);

		//ddp->PrintChannelMap ("AllPins", DDP_DUMP_RELAY);
		ddp->BurstEnableAt ("dc_level");
		//	ddp->PrintRunTimeStatus ();
//		for (i = -2.5; i <= 24.5; i = i + 0.014) {	// 14mV is spec's resolution
		for (i = -3; i <= 26; i = i + 1) {			// 1 Volt increasement
			ddp->SetRef (buff, DDP_VIH, i );
			WaitmSec(3);
			if (i < 0) {
//				expectedHigh	= (i * 0.9875)	+ 0.250;  // Published Spec's
//				expectedLow		= (i * 1.0125)	- 0.250;  // Published Spec's
				expectedHigh	= (i * 0.99375)	+ 0.125; // Manufacturing Spec (?) @ 50% Published Spec
				expectedLow		= (i * 1.00625)	- 0.125; // Manufacturing Spec (?) @ 50% Published Spec
			}
			else {
//				expectedLow		= (i * 0.9875)	- 0.250;  // Published Spec's
//				expectedHigh	= (i * 1.0125)	+ 0.250;  // Published Spec's
				expectedLow		= (i * 0.99375) - 0.125; // Manufacturing Spec (?) @ 50% Published Spec
				expectedHigh	= (i * 1.00625) + 0.125; // Manufacturing Spec (?) @ 50% Published Spec
			}
			ovi->MeasureVoltage (oviBoardSlot, 1, ovi_measured_volts);
			error = 100 * ((8 * ovi_measured_volts[0]) - i) / i;
			sprintf (buff3, "%% Gross Gain + Offsset Error = %.4f , At Input = %.4f V",error,i/5);
			sprintf (buff2, "    HVDP Ch %d Output Gain and Offset", channel);
			passFlag = tester->DLog(AUTONUM, buff2, 8 * ovi_measured_volts[0], expectedLow, expectedHigh, U_V, buff3);
			if (!passFlag) {
				ddp->PrintChannelMap (buff, DDP_DUMP_ALL, false);
//				break;
			}
		}
		ddp->SetRef (buff, DDP_VIH, 0.0);
		ovi->GateOff(oviBoardSlot, 1);
		ddp->ForceIdle ();
		ddp->PinRelay (buff, HVDP_CONNECT_DUT, DDP_RELAY_OPEN);
		ddp->PinRelay (buff, HVDP_CONNECT_BUS, DDP_RELAY_OPEN);
	}
	ovi->SetRelays (oviBoardSlot, 1, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
	ddp->PinRelay (buff, HVDP_CONNECT_CAL_FORCEH, DDP_RELAY_OPEN);
	ddp->PinRelay (buff, HVDP_CONNECT_CAL_FORCEL, DDP_RELAY_OPEN);
	return passFlag;
}

BOOL Test_HVDP_Input ( UINT slot )
{
  double 	expectedHigh, expectedLow;
  double	ovi_measured_volts[1];
  double	i, error;
  int		channel;
  char		buff[128], buff2[128], buff3[128];

//  STEPREG	regRead;
  BOOL		passFlag;

	ovi->SetCurrent (oviBoardSlot, 1, 0.0, 10.0, -10.0);	// ovi force current
	ovi->SetRelays (oviBoardSlot, 1, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
	ddp->SetRef ("AllPins", DDP_VIH, 0.0);
	ddp->SetRef ("AllPins", DDP_VIL, 0.0);
	ddp->ClearRelays ();							// Disconnect DPC and HVDP relays
	hvdp->BoardInit (slot);	
	for (channel = 1; channel <= 16; channel = channel + 1) {
	  	hvdp->BoardInit (slot);
		sprintf (buff, "Pin%d", channel);
		ddp->SetHVDPMode (buff, HVDP_BYPASS);
		ddp->PinRelayState (buff, DDP_DUT_DRV_CLOSE);
		ddp->PinRelay (buff, HVDP_CONNECT_BUS, DDP_RELAY_CLOSE);
		ddp->PinRelay (buff, HVDP_CONNECT_CAL_FORCEH, DDP_RELAY_CLOSE);
		ddp->PinRelay (buff, HVDP_CONNECT_CAL_FORCEL, DDP_RELAY_CLOSE);
		ovi->SetRelays (oviBoardSlot, 1, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
		ovi->GateOn(oviBoardSlot, 1);

		//	ddp->PrintChannelMap (buff, DDP_DUMP_RELAY);
		ddp->SetRef (buff, DDP_VIH, 0.0);
		ddp->BurstEnableAt ("dc_level");
		//	ddp->PrintRunTimeStatus ();
//		for (i = -2.5; i <= 24.5; i = i + 0.014) {	// 14mV is spec's resolution
		for (i = -3; i <= 26; i = i + 1) {			// 1 Volt increasement
			ddp->SetRef (buff, DDP_VIH, i );
			WaitmSec(3);
			if (i < 0) {
//				expectedHigh	= ((i * 0.9875)	+ 0.250) / 5;   // Published Spec's
//				expectedLow		= ((i * 1.0125)	- 0.250) / 5;   // Published Spec's
				expectedHigh	= ((i * 0.99375) + 0.125) / 5;  // Manufacturing Spec (?) @ 50% Published Spec
				expectedLow		= ((i * 1.00625) - 0.125) / 5;  // Manufacturing Spec (?) @ 50% Published Spec
			}
			else {
//				expectedLow		= ((i * 0.9875)	- 0.250) / 5;   // Published Spec's
//				expectedHigh	= ((i * 1.0125)	+ 0.250) / 5;   // Published Spec's
				expectedLow		= ((i * 0.99375) - 0.125) / 5;  // Manufacturing Spec (?) @ 50% Published Spec
				expectedHigh	= ((i * 1.00625) + 0.125) / 5;  // Manufacturing Spec (?) @ 50% Published Spec
			}
			ovi->MeasureVoltage (oviBoardSlot, 1, ovi_measured_volts);
			error = 100 * ((ovi_measured_volts[0]) - (i/5)) / (i/5);
			sprintf (buff3, "%% Gross Gain + Offsset Error = %.4f , At Input = %.4f V",error,i/5);
			sprintf (buff2, "    HVDP Ch %d Input Error", channel);
			passFlag = tester->DLog(AUTONUM, buff2, ovi_measured_volts[0], expectedLow, expectedHigh, U_V, buff3);
			if (!passFlag) {
				ddp->PrintChannelMap (buff, DDP_DUMP_ALL, false);
//				break;
			}
		}
		ddp->SetRef (buff, DDP_VIH, 0.0);
		ovi->GateOff(oviBoardSlot, 1);
		ddp->ForceIdle ();
		ddp->PinRelay (buff, HVDP_CONNECT_DUT, DDP_RELAY_OPEN);
		ddp->PinRelay (buff, HVDP_CONNECT_BUS, DDP_RELAY_OPEN);
	}
	ovi->SetRelays (oviBoardSlot, 1, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
	ddp->PinRelay (buff, HVDP_CONNECT_CAL_FORCEH, DDP_RELAY_OPEN);
	ddp->PinRelay (buff, HVDP_CONNECT_CAL_FORCEL, DDP_RELAY_OPEN);
	return passFlag;
}

BOOL Test_HVDP_CalBus ( UINT slot )
{
  double 	expectedHigh, expectedLow;
  double	ovi_measured_volts[1];
  BOOL		passFlag;

	ddp->PinRelayState ("Pin1", DDP_DUT_DRV_CLOSE);
	ddp->PinRelay ("Pin1", HVDP_CONNECT_BUS, DDP_RELAY_CLOSE);
	ddp->PinRelay ("Pin1", HVDP_CONNECT_CAL_FORCEH, DDP_RELAY_CLOSE);
	ddp->PinRelay ("Pin1", HVDP_CONNECT_CAL_FORCEL, DDP_RELAY_CLOSE);
	ddp->PrintChannelMap ("Pin1", DDP_DUMP_RELAY);
	ovi->SetRelays (oviBoardSlot, 1, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
	ovi->GateOn(oviBoardSlot, 1);
	WaitmSec(5);
	expectedLow = 0.99;
	expectedHigh = 1.01;
	ovi->MeasureVoltage (oviBoardSlot, 1, ovi_measured_volts);
	passFlag = tester->DLog(AUTONUM, "    HVDP Ch 1 Output using CalBus", ovi_measured_volts[0], expectedLow, expectedHigh, U_V, "Bypass Mode");
	ddp->SetRef ("AllPins", DDP_VIH, 0.0);
	ddp->ForceIdle ();
	ovi->GateOff(oviBoardSlot, 1);
	ovi->SetRelays (oviBoardSlot, 1, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
	ddp->PinRelay ("Pin1", HVDP_CONNECT_CAL_FORCEH, DDP_RELAY_OPEN);
	ddp->PinRelay ("Pin1", HVDP_CONNECT_CAL_FORCEL, DDP_RELAY_OPEN);
	return passFlag;
}

BOOL Test_HVDP_ABus2 ( UINT slot )
{
  double 	expectedHigh, expectedLow;
  double	ovi_measured_volts[1];
  BOOL		passFlag;

	ddp->SetRef ("AllPins", DDP_VIH, 0.0);
	ddp->SetRef ("AllPins", DDP_VIL, 0.0);
	ddp->ClearRelays ();							// Disconnect DPC and HVDP relays
	hvdp->BoardInit (slot);	
	ovi->ConnectAnalogBus(oviBoardSlot, 1, VI_RELAY_CLOSE, VI_RELAY_FORCE);
	ovi->SetCurrent (oviBoardSlot, 1, 10.0e-6, 6.0, -6.0);	// ovi force current
	ddp->SetHVDPMode ("Pin1", HVDP_BYPASS);
	ddp->PinRelayState ("Pin1", DDP_DUT_DRV_CLOSE);
	ddp->PinRelay ("Pin1", HVDP_CONNECT_BUS, DDP_RELAY_CLOSE);
	ddp->PinRelay ("Pin1", HVDP_CONNECT_ABUS2, DDP_RELAY_CLOSE);
	ddp->SetRef ("Pin1", DDP_VIH, 5.0);
	ovi->GateOn(oviBoardSlot, 1);
	ddp->BurstEnableAt ("dc_level");
	WaitmSec(5);
	expectedLow = 0.95;
	expectedHigh = 1.05;
	ovi->MeasureVoltage (oviBoardSlot, 1, ovi_measured_volts);
	passFlag = tester->DLog(AUTONUM, "    HVDP and OVI ABUS_2 Interconnections", ovi_measured_volts[0], expectedLow, expectedHigh, U_V, "HVDP ABUS1 Relay Closed");
	ddp->SetRef ("AllPins", DDP_VIH, 0.0);
	ovi->SetCurrent (oviBoardSlot, 1, 0.0e-6, 6.0, -6.0);	// ovi force current
	ddp->PinRelay ("Pin1", HVDP_CONNECT_ABUS2, DDP_RELAY_OPEN);
	ddp->SetRef ("AllPins", DDP_VIH, 5.0);
	ovi->SetCurrent (oviBoardSlot, 1, 10.0e-6, 6.0, -6.0);	// ovi force current
	WaitmSec(5);
	expectedLow = 6.00;
	expectedHigh = 6.25;
	ovi->MeasureVoltage (oviBoardSlot, 1, ovi_measured_volts);
	passFlag = tester->DLog(AUTONUM, "    HVDP and OVI ABUS_2 Interconnections", ovi_measured_volts[0], expectedLow, expectedHigh, U_V, "HVDP ABUS2 Relay Opened");
	ddp->ForceIdle ();
	ddp->SetRef ("AllPins", DDP_VIH, 0.0);
	ovi->SetCurrent (oviBoardSlot, 1, 0.0e-6, 6.0, -6.0);	// ovi force current
	ovi->GateOff(oviBoardSlot, 1);
	ovi->ConnectAnalogBus(oviBoardSlot, 1, VI_RELAY_OPEN, VI_RELAY_FORCE);
	ddp->PinRelayState ("Pin1", DDP_DUT_DRV_OPEN);
	ddp->PinRelay ("Pin1", HVDP_CONNECT_BUS, DDP_RELAY_OPEN);
	ddp->PinRelay ("Pin1", HVDP_CONNECT_ABUS2, DDP_RELAY_OPEN);
	return passFlag;

}

BOOL Test_HVDP_ABus1 ( UINT slot )
{
  double 	expectedHigh, expectedLow;
  double	ovi_measured_volts[1];
  BOOL		passFlag;

	ddp->SetRef ("AllPins", DDP_VIH, 0.0);
	ddp->SetRef ("AllPins", DDP_VIL, 0.0);
	ddp->ClearRelays ();							// Disconnect DPC and HVDP relays
	hvdp->BoardInit (slot);	
	ovi->ConnectAnalogBus(oviBoardSlot, 1, VI_RELAY_CLOSE, VI_RELAY_FORCE);
	ovi->SetCurrent (oviBoardSlot, 1, 10.0e-6, 6.0, -6.0);	// ovi force current
	ddp->SetHVDPMode ("Pin1", HVDP_BYPASS);
	ddp->PinRelayState ("Pin1", DDP_DUT_DRV_CLOSE);
	ddp->PinRelay ("Pin1", HVDP_CONNECT_BUS, DDP_RELAY_CLOSE);
	ddp->PinRelay ("Pin1", HVDP_CONNECT_ABUS1, DDP_RELAY_CLOSE);
	ddp->SetRef ("Pin1", DDP_VIH, 5.0);
	ovi->GateOn(oviBoardSlot, 1);
	ddp->BurstEnableAt ("dc_level");
	WaitmSec(5);
	expectedLow = 0.95;
	expectedHigh = 1.05;
	ovi->MeasureVoltage (oviBoardSlot, 1, ovi_measured_volts);
	passFlag = tester->DLog(AUTONUM, "    HVDP and OVI ABUS_1 Interconnections", ovi_measured_volts[0], expectedLow, expectedHigh, U_V, "HVDP ABUS1 Relay Closed");
	ddp->SetRef ("AllPins", DDP_VIH, 0.0);
	ovi->SetCurrent (oviBoardSlot, 1, 0.0e-6, 6.0, -6.0);	// ovi force current
	ddp->PinRelay ("Pin1", HVDP_CONNECT_ABUS1, DDP_RELAY_OPEN);
	ovi->SetCurrent (oviBoardSlot, 1, 10.0e-6, 6.0, -6.0);	// ovi force current
	ddp->SetRef ("Pin1", DDP_VIH, 5.0);
	WaitmSec(5);
	expectedLow = 6.00;
	expectedHigh = 6.25;
	ovi->MeasureVoltage (oviBoardSlot, 1, ovi_measured_volts);
	passFlag = tester->DLog(AUTONUM, "    HVDP and OVI ABUS_1 Interconnections", ovi_measured_volts[0], expectedLow, expectedHigh, U_V, "HVDP ABUS1 Relay Opened");
	ddp->ForceIdle ();
	ddp->SetRef ("AllPins", DDP_VIH, 0.0);
	ovi->SetCurrent (oviBoardSlot, 1, 0.0e-6, 6.0, -6.0);	// ovi force current
	ovi->GateOff(oviBoardSlot, 1);
	ovi->ConnectAnalogBus(oviBoardSlot, 1, VI_RELAY_OPEN, VI_RELAY_FORCE);
	ddp->PinRelayState ("Pin1", DDP_DUT_DRV_OPEN);
	ddp->PinRelay ("Pin1", HVDP_CONNECT_BUS, DDP_RELAY_OPEN);
	ddp->PinRelay ("Pin1", HVDP_CONNECT_ABUS1, DDP_RELAY_OPEN);
	return passFlag;
}


BOOL Test_HVDP_DutLoad_and_CalForce_Relay ( UINT slot )
{
  double 	expectedHigh, expectedLow;
  double	ovi_measured_volts[1];

  BOOL		passFlag;

	ddp->SetRef ("AllPins", DDP_VIH, 0.0);
	ddp->SetRef ("AllPins", DDP_VIL, 0.0);
	ddp->ClearRelays ();							// Disconnect DPC and HVDP relays
	hvdp->BoardInit (slot);	
	ovi->GateOff(oviBoardSlot, 1);
	ovi->SetCurrent (oviBoardSlot, 1, 10.0e-6, 6.0, -6.0);	// ovi force current
	ddp->PinRelay ("Pin1", HVDP_CONNECT_CAL_FORCEH, DDP_RELAY_CLOSE);
	ddp->PinRelay ("Pin1", HVDP_CONNECT_CAL_FORCEL, DDP_RELAY_CLOSE);
	ddp->PinRelay ("Pin1", HVDP_CONNECT_DUT_LOAD, DDP_RELAY_CLOSE);
//	ddp->PrintChannelMap (channel, DDP_DUMP_RELAY);
	ovi->SetRelays (oviBoardSlot, 1, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
	ovi->SetCurrent (oviBoardSlot, 1, 10e-3, 6.0, -6.0);	// ovi force current
	ovi->GateOn(oviBoardSlot, 1);
	WaitmSec(1);
	expectedLow = 0.500;
	expectedHigh = 0.600;
	ovi->MeasureVoltage (oviBoardSlot, 1, ovi_measured_volts);
	passFlag = tester->DLog(AUTONUM, "  DUT LOAD Relay and Connections", ovi_measured_volts[0], expectedLow, expectedHigh, U_V, "     DUT LOAD Relay Closed.");
	ovi->GateOff(oviBoardSlot, 1);
	ovi->SetCurrent (oviBoardSlot, 1, 0, 5.0, -5.0);	// ovi force current = 0
	ddp->PinRelay ("Pin1", HVDP_CONNECT_DUT_LOAD, DDP_RELAY_OPEN);
	ovi->SetCurrent (oviBoardSlot, 1, 10e-3, 6.0, -6.0);	// ovi force current
	ovi->GateOn(oviBoardSlot, 1);
	WaitmSec(1);
	expectedLow = 6.0;
	expectedHigh = 7.0;
	ovi->MeasureVoltage (oviBoardSlot, 1, ovi_measured_volts);
	passFlag = tester->DLog(AUTONUM, "  DUT LOAD Relay and Connections", ovi_measured_volts[0], expectedLow, expectedHigh, U_V, "     DUT LOAD Relay Opened.");
	ovi->GateOff(oviBoardSlot, 1);
	ovi->SetCurrent (oviBoardSlot, 0, 0, 5.0, -5.0);	// ovi force current = 0
	ddp->PinRelay ("Pin1", HVDP_CONNECT_DUT_LOAD, DDP_RELAY_CLOSE);
	ddp->PinRelay ("Pin1", HVDP_CONNECT_CAL_FORCEH, DDP_RELAY_OPEN);
	ovi->SetCurrent (oviBoardSlot, 1, 10e-3, 6.0, -6.0);	// ovi force current
	ovi->GateOn(oviBoardSlot, 1);
	WaitmSec(1);
	expectedLow = 6.0;
	expectedHigh = 7.0;
	ovi->MeasureVoltage (oviBoardSlot, 1, ovi_measured_volts);
	passFlag = tester->DLog(AUTONUM, "  CAL FORCE HI Relay and Connections", ovi_measured_volts[0], expectedLow, expectedHigh, U_V, "     CAL FORCE HI Relay Opened.");
	ovi->GateOff(oviBoardSlot, 1);
	ovi->SetCurrent (oviBoardSlot, 0, 0, 5.0, -5.0);	// ovi force current = 0
	ddp->PinRelay ("Pin1", HVDP_CONNECT_CAL_FORCEH, DDP_RELAY_CLOSE);
	ddp->PinRelay ("Pin1", HVDP_CONNECT_CAL_FORCEL, DDP_RELAY_OPEN);
	ovi->SetCurrent (oviBoardSlot, 1, 10e-3, 6.0, -6.0);	// ovi force current
	ovi->GateOn(oviBoardSlot, 1);
	WaitmSec(1);
	expectedLow = 0.5;
	expectedHigh = 0.6;
	ovi->MeasureVoltage (oviBoardSlot, 1, ovi_measured_volts);
	passFlag = tester->DLog(AUTONUM, "  CAL FORCE LO Relay and Connections", ovi_measured_volts[0], expectedLow, expectedHigh, U_V, "     CAL FORCE LO Relay Opened.");
	ovi->GateOff(oviBoardSlot, 1);
	ovi->SetCurrent (oviBoardSlot, 0, 0, 5.0, -5.0);	// ovi force current = 0
	ovi->SetRelays (oviBoardSlot, 1, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
	ddp->PinRelay ("Pin1", HVDP_CONNECT_CAL_FORCEH, DDP_RELAY_OPEN);
	ddp->PinRelay ("Pin1", HVDP_CONNECT_CAL_FORCEL, DDP_RELAY_OPEN);
	return passFlag;
}

/////////////////////////////////////////////////////////////////////////////////////////////
BOOL Test_HVDP_Input_Impedance ( UINT slot )
{
  double 	expectedHigh, expectedLow, expect, current;
  double	ovi_measured_volts[1];
  double	error;
  int		channel;
  char		buff[128], buff2[128], buff3[128];

  BOOL		passFlag;

	ddp->SetRef ("AllPins", DDP_VIH, 0.0);
	ddp->SetRef ("AllPins", DDP_VIL, 0.0);
	ddp->ClearRelays ();							// Disconnect DPC and HVDP relays
	hvdp->BoardInit (slot);	
	ovi->GateOff(oviBoardSlot, 1);
  	ovi->SetCurrent (oviBoardSlot, 1, 0.0, 16.0, -16.0);	// ovi force current
	ovi->SetRelays (oviBoardSlot, 1, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
	current = 150.0e-6;
	WaitmSec(1);
	for (channel = 1; channel <= 16; channel = channel + 1) {
		sprintf (buff, "Pin%d", channel);
//		ddp->SetHVDPMode (buff, HVDP_BYPASS);
//		ddp->PinRelay (buff, HVDP_CONNECT_BUS, DDP_RELAY_CLOSE);
//		ddp->PinRelay (buff, DDP_PMU_CONNECT, DDP_RELAY_CLOSE);
		ddp->PinRelay (buff, HVDP_CONNECT_CAL_FORCEH, DDP_RELAY_CLOSE);
//		ddp->PinRelay (buff, HVDP_CONNECT_CAL_FORCEL, DDP_RELAY_CLOSE);
		hvdp->WriteRegister( slot, channel + 0xFF, 0xF6);
	  	ovi->SetCurrent (oviBoardSlot, 1, current, 15.5, 10.0);	// ovi force current
		WaitmSec(1);
		ovi->GateOn(oviBoardSlot, 1);
		WaitmSec(5);
		expectedLow		= 99.0e3;	// 100K - 0.2%
		expectedHigh	= 100.0e3;	// 100K + 0.2%
		expect = current * 100.0e3; // 100K 
		ovi->MeasureVoltage (oviBoardSlot, 1, ovi_measured_volts);
		error = 100 * ((ovi_measured_volts[0]) - expect) / expect;
		sprintf (buff3, "Actual Tolerance = %.4f %%",error);
		sprintf (buff2, "    HVDP Ch %d Input Impedance", channel);
		passFlag = tester->DLog(AUTONUM, buff2, ovi_measured_volts[0] / current, expectedLow, expectedHigh, U_kOhms, buff3);
		if (!passFlag) {
			ddp->PrintChannelMap (buff, DDP_DUMP_ALL, false);
//			break;
		}
	  	ovi->SetCurrent (oviBoardSlot, 1, 0.0e-6, 16.0, -16.0);	// ovi force current
		hvdp->WriteRegister( slot, channel + 0xFF, 0xFF);
	}
	ovi->SetRelays (oviBoardSlot, 1, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
	ddp->PinRelay (buff, HVDP_CONNECT_CAL_FORCEH, DDP_RELAY_OPEN);
	ddp->PinRelay (buff, HVDP_CONNECT_CAL_FORCEL, DDP_RELAY_OPEN);
	return passFlag;
}

///////////////////////////////////////////////////////////////////////////////////////////////////

void Set_DPC_Volt (void)
{
	ddp->SetRef ("AllPins", DDP_VIL, 0.0);
	ddp->SetRef ("AllPins", DDP_VIH, 5.0);
	ddp->SetUserPinControl ("DpcPin1", DDP_DATA_HIGH);
	ddp->SetUserPinControl ("DpcPin1", DDP_DRIVER_ON);
	ddp->SetUserPinControl ("DpcPin1", DDP_LOAD_OFF);
	ddp->PinRelayState ("DpcPin1", DDP_DUT_DRV_CLOSE);
	ddp->PinRelay ("DpcPin1", DDP_BUS_CONNECT, DDP_RELAY_CLOSE);
	ddp->PinRelay ("DpcPin1", DDP_CAL_BUS_HI_CONNECT, DDP_RELAY_CLOSE);
	ddp->PinRelay ("DpcPin1", DDP_CAL_BUS_LO_CONNECT, DDP_RELAY_CLOSE);
	WaitmSec(5);
}

UINT GetDpcBoardSlot(UINT slot)
{
  int	dpcBoardSlot;

	ddp->GetHVDPMap ( &dpcBoardSlot, slot);
	return dpcBoardSlot;
}

