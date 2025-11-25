#include "UilbDutSiteChecker.h" // DutSiteCommon includes

#include "Ovi/OviIDriver.h"  // spr 85332
#include "Multipliers.h" // Should be the last #include

#undef  AUTONUM
#define AUTONUM -10000

// SPR 85332
static double MeasureVi16B_GS(int slot)
{
	STEPREG int_data;
	double unitsPerBit, voltage;

	unitsPerBit = ((10.0 * 2.0) / (double)0xFFFF) * 10357.0 / 10000.0 * 2.55 / 2.50;

	// GND to BUF_GS
	ovi->WriteRegister (slot, MUX_CONTROL_REGISTER, 0x0800);
	WaitmSec (5);
	ovi->ReadData (slot, &int_data);
	voltage = ((short) int_data) * unitsPerBit;
	voltage = -1.0 * voltage;
	return voltage;
}


trumped_result UilbVi16BTest (int InstSlot)
{
	int     testPin;
	double  result[17];
	double  mv_ng = 10357.0 / 10000.0;
	double  l_gB = 1.0;
	int     passFlag = 1; /* 1=pass, 0=fail */

	tester->DLogTestTitle("Vi16B DUT IO Test");
	bool lbOK = DcvLoadboardInterface::IsInstrumentCompatible(InstSlot);
	if (!lbOK) {

		// SPR 127096 - Upgrade the test result from "Not Run" to "Untested" for this slot,
		// This tells the summary code which instrument type should have "u" for this test.
		LB_TYPE lbType = DcvLoadboardInterface::GetLoadboardType();
		string desc    = DcvLoadboardFeatures::getDescription(lbType);
		tester->DLog(0, desc.c_str(),
				TR_NO_INT, TR_NO_INT, TR_NO_INT, U_INT, NULL, InstSlot, 0);

		tester->DLogTestMessage(1, "  Skipping Vi16B DUT IO Test - Wrong or Missing Loadboard");
		return Skipped_result;
	}
	bool chickletOK = DcvLoadboardInterface::IsChickletCompatible(InstSlot);
	if (!chickletOK) {
		tester->DLogFailMessage(InstSlot,0,0, "Chicklet Compatibility", "Failed");
		return Fail_result;
	}
	else
	{
		tester->DLogPassMessage(InstSlot,0,0, "Chicklet Compatibility", "Passed"); // SPR_164040
	}

	bool useChicklet = DcvLoadboardInterface::IsChickletStyle();
	Chicklet *ilbtm = NULL;
	if (useChicklet)
	{
		int ILBTMSlot = instrumentSlotToLbSlot(InstSlot);
		ilbtm = new Chicklet(ILBTMSlot);
		ilbtm->WritePort(IO_BIT_0, OFF);
	}

	if (tester->GetModeVarBool ("FactoryTestMode"))
	{
		l_gB = 0.9;  // guardband limits for production testing and field service repair, default = 1.0
		tester->DLogTestMessage(1,"   Factory Test Mode Enabled");
	}

	ovi->BoardInit (InstSlot);

	for (testPin = 1; testPin <= 16; testPin++)
	{
		/* Channel OPEN */

		// USE VI GROUND (local) SENSE FOR ALL 8 CHANNELS
		ovi->ConnectLocalGroundSense(InstSlot, VI_RELAY_CLOSE); 
		ovi->GateOn    (InstSlot, testPin);
		ovi->SetCurrent(InstSlot, testPin, 1.0 mA, 10.0, -4.0, VI_RANGE_5MA);
		WaitmSec (4);
		result [testPin] = ovi->MeasureVoltage (InstSlot, testPin); /* Sense */
		result [testPin] *= mv_ng;  // new 9-2-05
		passFlag &= tester->DLog (abs(AUTONUM), "Frc 1mA, Clamp 10V, F/S Switches Open", result[testPin], 10.0 - (1.1 * l_gB), 10.0 + (1.1 * l_gB), U_V, NULL, InstSlot, testPin);

		ovi->Connect (InstSlot, testPin, VI_REMOTE);  // close F & S output relays
		WaitmSec (4);
		result [testPin] = ovi->MeasureVoltage (InstSlot, testPin);
		result [testPin] *= mv_ng;  // new 9-2-05

		if (testPin < 9)  // measure I across 8.2K
			passFlag &= tester->DLog (abs(AUTONUM)*2, "Frc 1mA into 8.27K ohms, F/S Switches Closed", result[testPin], 8.27 - (0.9 * l_gB), 8.27 + (0.9 * l_gB), U_V, NULL, InstSlot, testPin);
		else  // measure I across 470 ohm 
			passFlag &= tester->DLog (abs(AUTONUM)*3, "Frc 1mA into 0.47K ohms, F/S Switches Closed", result[testPin], 0.47 - (0.147 * l_gB), 0.47 + (0.147 * l_gB), U_V, NULL, InstSlot, testPin);

		//  ----------  SPR 85332
		// CHECK DUT GROUND SENSE WITH RESPECT TO LOCAL GROUND with ConnectLocalGroundSense OPEN

		ovi->SetVoltage(InstSlot, testPin, 2.0, +5.0 mA, -5.0 mA);
		ovi->ConnectLocalGroundSense(InstSlot, VI_RELAY_OPEN); 
		WaitmSec(4);
		result [testPin] = MeasureVi16B_GS(InstSlot);
		passFlag &= tester->DLog(abs(AUTONUM)*4, "GND to Remote GS", result[testPin], 0.2 - (0.1 * l_gB), 0.2 + (0.1 * l_gB), U_V, NULL, InstSlot, testPin);

		// CHECK DUT GROUND SENSE WITH RESPECT TO LOCAL GROUND with ConnectLocalGroundSense CLOSED
		ovi->ConnectLocalGroundSense(InstSlot, VI_RELAY_CLOSE);
		WaitmSec(4);
		result [testPin] = MeasureVi16B_GS(InstSlot);
		passFlag &= tester->DLog(AUTONUM, "GND to Local GS", result[testPin], -0.1 * l_gB, 0.1 * l_gB, U_V, NULL, InstSlot, testPin);

		ovi->ConnectLocalGroundSense(InstSlot, VI_RELAY_OPEN);

		ovi->Disconnect(InstSlot, testPin);  // open F & S and Analog relays
	}

	ovi->BoardInit (InstSlot);
	ovi->GateOff (InstSlot);
	ovi->ConnectLocalGroundSense (InstSlot, VI_RELAY_CLOSE);	

	// CHECK TO MAKE SURE THAT THE SENSE MUX IS REALLY TURNED ON CHANNELS 1 - 8.
	// FORCE A VOLTAGE ON CHANNELS 9 - 16, MEASURE THAT VOLTAGE ON 1 - 8.

	for (testPin = 9; testPin <= 16; testPin++) 
	{
		ovi->SetVoltage (InstSlot, (testPin), -1.0 V, 100.0 mA, -100.0 mA, VI_RANGE_100MA, VI_RANGE_4V);
		ovi->GateOn (InstSlot, testPin);
		ovi->SetRelays (InstSlot, (testPin), VI_RELAY_CLOSE, VI_RELAY_OUTPUT);	// close both relays
		ovi->SetMeasure (InstSlot, testPin - 8, VI_MODE_VOLTAGE, VI_RANGE_4V);
		ovi->SetCurrent (InstSlot, testPin - 8, 1 uA, 4.0 V, -4.0 V);
		ovi->GateOn (InstSlot, testPin - 8);
		ovi->SetRelays (InstSlot, testPin - 8, VI_RELAY_CLOSE, VI_RELAY_SENSE);	// close Sense relays
		WaitmSec (4);
		result [testPin] = ovi->MeasureVoltage(InstSlot, testPin - 8);
		result [testPin] *= mv_ng;  // new 9-2-05
		passFlag &= tester->DLog (abs(AUTONUM)*6, "S Switch Closed, F Switch Open", result[testPin], -1.0 - (0.15 * l_gB), -1.0 + (0.15 * l_gB), U_V, NULL, InstSlot, testPin-8);

		ovi->Disconnect (InstSlot, testPin);
		ovi->Disconnect (InstSlot, testPin - 8);
	}

	// CHECK TO MAKE SURE THAT THE SENSE MUX IS REALLY TURNED ON CHANNELS 9 - 16.
	// FORCE A VOLTAGE ON CHANNELS 1 - 8, MEASURE THAT VOLTAGE ON 9 - 16.

	for (testPin = 1; testPin <= 8; testPin++) 
	{
		ovi->SetVoltage (InstSlot, (testPin), -1.0 V, 100.0 mA, -100.0 mA, VI_RANGE_100MA, VI_RANGE_4V);
		ovi->GateOn(InstSlot, testPin);
		ovi->SetRelays  (InstSlot, (testPin), VI_RELAY_CLOSE, VI_RELAY_OUTPUT);	// close both F & S relays
		ovi->SetMeasure (InstSlot, testPin + 8, VI_MODE_VOLTAGE, VI_RANGE_4V);
		ovi->SetCurrent (InstSlot, testPin + 8, 1 uA, 4.0 V, -4.0 V);
		ovi->GateOn(InstSlot, testPin + 8);
		ovi->SetRelays  (InstSlot, testPin + 8, VI_RELAY_CLOSE, VI_RELAY_SENSE);	// close Sense relays
		WaitmSec(4);
		result [testPin] = ovi->MeasureVoltage(InstSlot, testPin + 8);
		result [testPin] *= mv_ng;  // new 9-2-05
		passFlag &= tester->DLog (abs(AUTONUM)*7, "S Switch Closed, F Switch Open", result[testPin], -0.5 - (0.1 * l_gB), -0.5 + (0.1 * l_gB), U_V, NULL, InstSlot, testPin+8);

		ovi->Disconnect(InstSlot, testPin);
		ovi->Disconnect(InstSlot, testPin + 8);
	}

	ovi->BoardInit (InstSlot);
	WaitmSec (10);

	if (ilbtm) {
		ilbtm->WritePort(0xFF);
	}

	return passFlag ? Pass_result: Fail_result;
} // end UilbVi16BTest()

