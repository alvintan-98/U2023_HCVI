//******************************************************************************
//
//  Module : SmartMatrixTest.cxx
//  Purpose: Source file for SmartMatrixTest
//
//******************************************************************************

#include "StdAfx.h"
#include "DcvPmu.h"
#include "PhxXAdapterUtils.h"

extern bool g_sysPhx;
// File global variables
static int  StartChannel = 1;
static int  EndChannel = 8;
static int  NumberPoints = 1;
static UINT  g_pmuChan1= VI_CHAN1;

void loadTransientDetectTestParams()
{
	if(tester->GParmExists("StartChannel")){
		StartChannel = tester->GetGParmInt("StartChannel");
	}
	if(tester->GParmExists("EndChannel")){
		EndChannel = tester->GetGParmInt("EndChannel");
	}
	if(tester->GParmExists("NumberPoints")){
		NumberPoints = tester->GetGParmInt("NumberPoints");
	}
}

//------------------------------------------------------------------------------
CCV_STATE TransientDetectTest( UINT slot )
{
	int channel;
	char msg[256];
	bool overall_result = true;
	int setup_time = 20;
	int alarmState;

	if (!g_sysPhx)
	{
		return CCV_PASSED;
	}
	loadTransientDetectTestParams();

	tester->DLogTestTitle("qfvi_ck: Transient_Detect_Tests");

	StiQfvi *qfvi = (StiQfvi*) GetIDriverPointer(TH_SLOT_QFVI);

	// Initialize board
	qfvi-> BoardInit(slot);
	qfvi-> UseCalibrationBus(slot);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);

	/* Test +/- Voltage clamp Alarm in FI mode */
	for (channel = StartChannel ; channel <= EndChannel ; channel++)
	{

		if (RESET_PUSHED())
			break;

		double vmax = 60.0;
		double vLimHigh = vmax*0.8;
		double vLimLow = -vLimHigh;
		double forceV = 0.0;

		// Connect Channel LF to GND
		qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L);
		qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

		// Set the Rail supply voltage to -1/60V
		qfvi-> SetPowerRails(slot, channel, -1.0, 60.0);
		qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
		qfvi -> WaitForRailsReady(slot, channel);

		// Set Band Width (BW) and Cap Compensation (CC) gain
		qfvi-> SetBandWidth(slot, channel, 5000.0, 0.0); // Set BW to 5K, CC to 0

		// Set Clamps
		qfvi-> SetIClamps(slot, channel, 5.0e-3, -5.0e-3, 5.0e-3);
		qfvi-> SetVClamps(slot, channel, 50.0, -1.0, 60.0);

		qfvi-> SetVoltage(slot, channel, 0.0, 60.0, QFVI_AMP_METER_COMP_OFF);
		//**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
		qfvi-> SetMeasure(slot, channel, QFVI_MODE_VOLTAGE, 60.0);

		/* Test +Voltage Alarm in FV mode */
		forceV = vmax*0.9;
		qfvi->SetTransientDetect(slot, channel, QFVI_MODE_VOLTAGE, QFVI_TRANSIENT_TRIP_BOTH, vLimHigh, 0.0);
		qfvi-> SetVoltage(slot, channel, forceV, 60.0, QFVI_AMP_METER_COMP_OFF);
		qfvi-> GateOn(slot, channel);

		qfvi->WaitWithSlotWrite(1000 * setup_time, slot);
		qfvi->ClearTransientDetectAlarms( slot, channel);

		if (EVt_CONNECTED_TO_TESTER)
		{
			alarmState = qfvi->TransientDetectAlarms( slot, channel);
		}
		else
		{
			alarmState = 1;
		}

		snprintf(msg, sizeof(msg), "Positive Voltage Transient Detect Alarm High");
		// TestID's start over on each channel
		overall_result &= tester->DLog(0, msg, alarmState, 1, 1, U_INT, "", slot, channel);
		qfvi->GateOff( slot, channel);

		forceV = vmax*0.7;
		qfvi-> SetVoltage(slot, channel, forceV, 60.0, QFVI_AMP_METER_COMP_OFF);
		qfvi-> GateOn(slot, channel);

		qfvi->WaitWithSlotWrite(1000 * setup_time, slot);
		qfvi->ClearTransientDetectAlarms( slot, channel);

		if (EVt_CONNECTED_TO_TESTER)
		{
			alarmState = qfvi->TransientDetectAlarms( slot, channel);
		}
		else
		{
			alarmState = 0;
		}

		snprintf(msg, sizeof(msg), "Positive Voltage Transient Detect Alarm High Cleared");
		overall_result &= tester->DLog(AUTONUM, msg, alarmState, 0, 0, U_INT, "", slot, channel);
		qfvi->GateOff( slot, channel);

		/* Test -Voltage Alarm in FV mode */
		// Set the Rail supply voltage to -1/60V
		qfvi-> SetPowerRails(slot, channel, -60.0, 1.0);
		qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
		qfvi -> WaitForRailsReady(slot, channel);

		// Set Clamps
		qfvi-> SetIClamps(slot, channel, 5.0e-3, -5.0e-3, (IrngeMax[QFVI_IRNGE_5MA]));
		qfvi-> SetVClamps(slot, channel, 1.0, -50.0, (VrngeMax[QFVI_VRNGE_60V]));

		forceV = -vmax*0.9;
		qfvi->SetTransientDetect(slot, channel, QFVI_MODE_VOLTAGE, QFVI_TRANSIENT_TRIP_BOTH, 0.0, vLimLow);
		qfvi-> SetVoltage(slot, channel, forceV, 60.0, QFVI_AMP_METER_COMP_OFF);
		qfvi-> GateOn(slot, channel);

		qfvi->WaitWithSlotWrite(1000 * setup_time, slot);
		qfvi->ClearTransientDetectAlarms( slot, channel);

		if (EVt_CONNECTED_TO_TESTER)
		{
			alarmState = qfvi->TransientDetectAlarms( slot, channel);
		}
		else
		{
			alarmState = 2;
		}

		snprintf(msg, sizeof(msg), "Negative Voltage Transient Detect Alarm Low");
		// TestID's start over on each channel
		overall_result &= tester->DLog(AUTONUM, msg, alarmState, 2, 2, U_INT, "", slot, channel);
		qfvi->GateOff( slot, channel);

		forceV = -vmax*0.7;
		qfvi-> SetVoltage(slot, channel, forceV, 60.0, QFVI_AMP_METER_COMP_OFF);
		qfvi-> GateOn(slot, channel);

		qfvi->WaitWithSlotWrite(1000 * setup_time, slot);
		qfvi->ClearTransientDetectAlarms( slot, channel);

		if (EVt_CONNECTED_TO_TESTER)
		{
			alarmState = qfvi->TransientDetectAlarms( slot, channel);
		}
		else
		{
			alarmState = 0;
		}

		snprintf(msg, sizeof(msg), "Negative Voltage Transient Detect Alarm Low Cleared");
		overall_result &= tester->DLog(AUTONUM, msg, alarmState, 0, 0, U_INT, "", slot, channel);
		qfvi-> SetVoltage(slot, channel, 0.0, 60.0, QFVI_AMP_METER_COMP_OFF);
		qfvi->GateOff( slot, channel);

		qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);

		// Disconnect Channel LF to GND
		qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L);
		qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);
	}

	/* Connect Qfvi channel HF to LF via the THCTL CalBus*/
	g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 0x6000); //R_BHF_BLF  K23
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

	/* Connect the QFVI to the CAL bus */
	PhxXAdapterUtils::controlXAdapterCalRelays(slot,
			true,  // force_hi,
			false, // sense_hi,
			true,  // force_low,
			false, // sense_low,
			false  // guard_hi
	);
	qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

	for (channel = StartChannel ; channel <= EndChannel ; channel++)
	{
		int irange;

		if (RESET_PUSHED())
			break;

		/* Connect the channel to the CAL bus*/
		qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);
		qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L);
		qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

		// Set Band Width (BW) and Cap Compensation (CC) gain
		qfvi-> SetBandWidth(slot, channel, 5000.0, 0.0); // Set BW to 5K, CC to 0

		// Set Clamps
		qfvi-> SetIClamps(slot, channel, 5.0e-3, -5.0e-3, (IrngeMax[QFVI_IRNGE_5MA]));
		qfvi-> SetVClamps(slot, channel, 3.5, -3.5, (VrngeMax[QFVI_VRNGE_25V]));

		// Set the Rail supply voltage to +/-13.5V
		qfvi-> SetPowerRails(slot, channel, -3.5, 3.5);
		qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
		qfvi -> WaitForRailsReady(slot, channel);
		qfvi-> SetVoltage(slot, channel, 0.0, 10.0, QFVI_AMP_METER_COMP_OFF);

		snprintf(msg, sizeof(msg), "Force Current DVM Measure Current");

		for (irange = QFVI_IRNGE_5UA ; irange <= QFVI_IRNGE_5A ; irange++)
		{
			if (RESET_PUSHED())
				break;

			double imax = IrngeMax[irange];
			double iLimHigh = (irange == QFVI_IRNGE_5A) ? 0.8 : (imax*0.8);
			double iLimLow = -iLimHigh;
			double forceI = 0.0;

			qfvi-> SetCurrent(slot, channel, forceI, imax, QFVI_AMP_METER_COMP_OFF);
			qfvi-> WaitForPulseReady(slot,channel);
			//**** Will have to correct Bandwith setting  (0.0) and AmpMeter Compensation later
			qfvi-> SetMeasure(slot, channel, QFVI_MODE_CURRENT, imax);

			/* Test +Current Alarm in FI mode */
			forceI = 1.1*iLimHigh;
			qfvi->SetTransientDetect(slot, channel, QFVI_MODE_CURRENT, QFVI_TRANSIENT_TRIP_BOTH, iLimHigh, iLimLow);
			qfvi-> SetCurrent(slot, channel, forceI, imax, QFVI_AMP_METER_COMP_OFF);
			qfvi-> WaitForPulseReady(slot,channel);
			qfvi-> GateOn(slot, channel);

			qfvi->WaitWithSlotWrite(1000 * setup_time, slot);
			qfvi->ClearTransientDetectAlarms( slot, channel);
			qfvi->WaitWithSlotWrite(1000 * 10, slot);

			if (EVt_CONNECTED_TO_TESTER)
			{
				alarmState = qfvi->TransientDetectAlarms( slot, channel);
			}
			else
			{
				alarmState = 1;
			}

			snprintf(msg, sizeof(msg), "Plus Current Transient Detect Alarm High; Current range = %f", imax);
			// TestID's start over on each channel
			overall_result &= tester->DLog(10000, msg, alarmState, 1, 1, U_INT, "", slot, channel);
			qfvi->GateOff( slot, channel);
			qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);

			forceI = 0.9*iLimHigh;
			qfvi-> SetCurrent(slot, channel, forceI, imax, QFVI_AMP_METER_COMP_OFF);
			qfvi-> WaitForPulseReady(slot,channel);
			qfvi-> GateOn(slot, channel);

			qfvi->WaitWithSlotWrite(1000 * setup_time, slot);
			qfvi->ClearTransientDetectAlarms( slot, channel);
			qfvi->WaitWithSlotWrite(1000 * 10, slot);

			if (EVt_CONNECTED_TO_TESTER)
			{
				alarmState = qfvi->TransientDetectAlarms( slot, channel);
			}
			else
			{
				alarmState = 0;
			}

			snprintf(msg, sizeof(msg), "Plus Current Transient Detect Alarm High Cleared");
			overall_result &= tester->DLog(AUTONUM, msg, alarmState, 0, 0, U_INT, "", slot, channel);
			qfvi->GateOff( slot, channel);
			qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);

			/* Test -Current Alarm in FI mode */
			forceI = 1.1*iLimLow;
			qfvi->SetTransientDetect(slot, channel, QFVI_MODE_CURRENT, QFVI_TRANSIENT_TRIP_BOTH, iLimHigh, iLimLow);
			qfvi-> SetCurrent(slot, channel, forceI, imax, QFVI_AMP_METER_COMP_OFF);
			qfvi-> WaitForPulseReady(slot,channel);
			qfvi-> GateOn(slot, channel);

			qfvi->WaitWithSlotWrite(1000 * setup_time, slot);
			qfvi->ClearTransientDetectAlarms( slot, channel);
			qfvi->WaitWithSlotWrite(1000 * 10, slot);

			if (EVt_CONNECTED_TO_TESTER)
			{
				alarmState = qfvi->TransientDetectAlarms( slot, channel);
			}
			else
			{
				alarmState = 2;
			}

			snprintf(msg, sizeof(msg), "Minus Current Transient Detect Alarm Low; Current range = %f", imax);
			// TestID's start over on each channel
			overall_result &= tester->DLog(AUTONUM, msg, alarmState, 2, 2, U_INT, "", slot, channel);
			qfvi->GateOff( slot, channel);
			qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);

			forceI = 0.9*iLimLow;
			qfvi-> SetCurrent(slot, channel, forceI, imax, QFVI_AMP_METER_COMP_OFF);
			qfvi-> WaitForPulseReady(slot,channel);
			qfvi-> GateOn(slot, channel);

			qfvi->WaitWithSlotWrite(1000 * setup_time, slot);
			qfvi->ClearTransientDetectAlarms( slot, channel);
			qfvi->WaitWithSlotWrite(1000 * 10, slot);

			if (EVt_CONNECTED_TO_TESTER)
			{
				alarmState = qfvi->TransientDetectAlarms( slot, channel);
			}
			else
			{
				alarmState = 0;
			}

			snprintf(msg, sizeof(msg), "Minus Current Transient Detect Alarm Low Cleared");
			overall_result &= tester->DLog(AUTONUM, msg, alarmState, 0, 0, U_INT, "", slot, channel);
			qfvi-> SetCurrent(slot, channel, 0.0, 0.005, QFVI_AMP_METER_COMP_OFF);
			qfvi->GateOff( slot, channel);
			qfvi-> WaitForPulseReady(slot,channel);
			qfvi->WaitWithSlotWrite(1000 * GATE_OFF_TIME, slot);
		}

        /* disconnect the channel from the CAL bus and let it float. */
        qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);
        qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L);
		qfvi->WaitWithSlotWrite(1000 * RELAY_TIME, slot);

        qfvi-> SetPowerRails(slot, channel, -2.5, 2.5);
		qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
        qfvi -> WaitForRailsReady(slot, channel);
	}

	/* disconnect the QFVI from the CAL bus and let it float. */
	PhxXAdapterUtils::controlXAdapterCalRelays(slot, false);

	/* Disconnect Qfvi channel HF from LF via the THCTL CalBus*/
	g_pmu->open_relay_analog_bus_hi(slot, g_pmuChan1, 0x6000); //R_BHF_BLF  K23
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);

	return overall_result ? CCV_PASSED : CCV_FAILED;
}
