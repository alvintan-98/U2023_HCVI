/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "TestExecApi.h"
#include "HvviVerify.h"

#include "Hvvi/HvviIDriver.h"
#include <Multipliers.h>       // For mA, uA, etc.  Should be last #include

bool VerifyDifferentialMeasure (UINT slot)
{
BOOL passFlag = TRUE;

char comment[512];
double bandWidth = 20.9 KHz;
int startChannel1 = 1;
int lastChannel1  = hvvi->ChannelCount(slot);
int lo_Channel, k;
double HPmeasured1, HPmeasured2;
double vdiff2p5, vdiff5, vdiff10, vdiff25, vdiff50, vdiff100, hp_vdiff, error;
int averageSet = 250;
double high_voltage, low_voltage, diff_voltage, cmv_voltage, tolerance, tolerance2;

const char * testName = "hvvi_vrf: Differential Measurement";
tester->DLogTestTitle (testName);

int Relay_del = 1;

hvvi->BoardInit( slot); // ???????
	hvvi->WaitWithSlotWrite(1000 * 1, slot);
	HvviConnectLocalGroundSense (slot, HVVI_RELAY_CLOSE);
	ConfigMeterMeasureVoltage(HVVI_RANGE_100V);
	for (int i = startChannel1 ; i <= lastChannel1 ; i++) 
	{
	  for (lo_Channel = startChannel1, k = 0; lo_Channel <= lastChannel1; lo_Channel++)
	  {
		if (i == lo_Channel)
			continue;
		HvviConnectLocalGroundSense (slot, HVVI_RELAY_CLOSE);

	// Force 2V (5V,3V) and measure differential
		high_voltage = 5.0;
		low_voltage = 3.0;
		diff_voltage = high_voltage - low_voltage;
		cmv_voltage = (high_voltage + low_voltage) / 2;
		tolerance2 = fabs(diff_voltage) * 0.0035 + fabs(cmv_voltage) * 0.0025; // 0.35% of value + 0.25% of CMV
		hvvi->SetIClamps  (slot, i, 50.0, -50.0, HVVI_RANGE_5MA);
		hvvi->SetVClamps  (slot, i, 100.0, -40.0, HVVI_RANGE_100V);
		hvvi->SetVoltage (slot, i, high_voltage, HVVI_RANGE_5V, bandWidth);
		hvvi->GateOn(slot, i);
		hvvi->SetIClamps  (slot, lo_Channel, 50.0, -50.0, HVVI_RANGE_5MA);
		hvvi->SetVClamps  (slot, lo_Channel, 100.0, -40.0, HVVI_RANGE_100V);
		hvvi->SetVoltage (slot, lo_Channel, low_voltage, HVVI_RANGE_5V, bandWidth);
		hvvi->GateOn(slot, lo_Channel);

		ConnectVCalRelayToMeter (slot, i);
		hvvi->WaitWithSlotWrite(1000 * Relay_del, slot);
		MeterMeasure ();//  Dummy measurement to stabilize.
		HPmeasured1 = MeterMeasure ();
		OpenCalRelay (slot, i);
		hvvi->WaitWithSlotWrite(1000 * 1, slot);

		ConnectVCalRelayToMeter (slot, lo_Channel);
		hvvi->WaitWithSlotWrite(1000 * Relay_del, slot);
		MeterMeasure ();//  Dummy measurement to stabilize.
		HPmeasured2 = MeterMeasure ();
		OpenCalRelay (slot, lo_Channel);
		hp_vdiff = HPmeasured1 - HPmeasured2;

		hvvi->WaitWithSlotWrite(1000 * 25, slot);
		vdiff2p5 = hvvi->MeasureAverageDifferential(slot, i, lo_Channel, HVVI_RANGE_2P5V, averageSet, 10e-6);
		vdiff5   = hvvi->MeasureAverageDifferential(slot, i, lo_Channel, HVVI_RANGE_5V, averageSet, 10e-6);
		vdiff10  = hvvi->MeasureAverageDifferential(slot, i, lo_Channel, HVVI_RANGE_10V, averageSet, 10e-6);
		hvvi->WaitWithSlotWrite(500, slot);
		vdiff10  = hvvi->MeasureAverageDifferential(slot, i, lo_Channel, HVVI_RANGE_10V, averageSet, 10e-6);

		sprintf(comment," HI %d  LO %d Force%3gV (%gV,%gV)", i, lo_Channel, diff_voltage, high_voltage, low_voltage);
		passFlag &=tester->DLog(abs(HVVIVRF_AUTONUM) * k * 10, "HP Differential   ", hp_vdiff, 1.8, 2.2, U_V,comment, slot, i);
		error = vdiff2p5 - hp_vdiff;
		sprintf(comment," HI %d  LO %d CMV %4gV Rng 2.5V", i, lo_Channel, cmv_voltage);
		tolerance = tolerance2 + 2.5 * 0.0025; // + 0.25% of range
		passFlag &=tester->DLog(HVVIVRF_AUTONUM / 10, "Differential error", error, -10e-3, 10e-3, U_mV,comment, slot, i);
		sprintf(comment," HI %d  LO %d CMV %4gV Rng   5V", i, lo_Channel, cmv_voltage);
		error = vdiff5 - hp_vdiff;
		tolerance = tolerance2 + 5.0 * 0.0025; // + 0.25% of range
		passFlag &=tester->DLog(HVVIVRF_AUTONUM / 10, "Differential error", error, -15e-3, 15e-3, U_mV,comment, slot, i);
		sprintf(comment," HI %d  LO %d CMV %4gV Rng  10V", i, lo_Channel, cmv_voltage);
		error = vdiff10 - hp_vdiff;
		tolerance = tolerance2 + 10.0 * 0.0025; // + 0.25% of range
		passFlag &=tester->DLog(HVVIVRF_AUTONUM / 10, "Differential error", error, -22e-3, 22e-3, U_mV,comment, slot, i);

	// Force -2V (89V,91V) and measure differential
		high_voltage = 89.0;
		low_voltage = 91.0;
		diff_voltage = high_voltage - low_voltage;
		cmv_voltage = (high_voltage + low_voltage) / 2;
		tolerance2 = fabs(diff_voltage) * 0.0035 + fabs(cmv_voltage) * 0.0025; // 0.35% of value + 0.25% of CMV
		hvvi->SetVoltage (slot,          i, high_voltage, HVVI_RANGE_100V, bandWidth);
		hvvi->SetVoltage (slot, lo_Channel, low_voltage, HVVI_RANGE_100V, bandWidth);
		hvvi->WaitWithSlotWrite(1000 * 3, slot);

		ConnectVCalRelayToMeter (slot, i);
		hvvi->WaitWithSlotWrite(1000 * Relay_del, slot);
		MeterMeasure ();//  Dummy measurement to stabilize.
		HPmeasured1 = MeterMeasure ();
		OpenCalRelay (slot, i);
		hvvi->WaitWithSlotWrite(1000 * 1, slot);

		ConnectVCalRelayToMeter (slot, lo_Channel);
		hvvi->WaitWithSlotWrite(1000 * Relay_del, slot);
		MeterMeasure ();//  Dummy measurement to stabilize.
		HPmeasured2 = MeterMeasure ();
		OpenCalRelay (slot, lo_Channel);
		hvvi->WaitWithSlotWrite(1000 * 1, slot);
		hp_vdiff = HPmeasured1 - HPmeasured2;

		hvvi->WaitWithSlotWrite(1000 * 3, slot);
		vdiff2p5 = hvvi->MeasureAverageDifferential(slot, i, lo_Channel, HVVI_RANGE_2P5V, averageSet, 10e-6);		
		vdiff5   = hvvi->MeasureAverageDifferential(slot, i, lo_Channel, HVVI_RANGE_5V, averageSet, 10e-6);
		vdiff10  = hvvi->MeasureAverageDifferential(slot, i, lo_Channel, HVVI_RANGE_10V, averageSet, 10e-6);
		hvvi->WaitWithSlotWrite(500, slot);
		vdiff10  = hvvi->MeasureAverageDifferential(slot, i, lo_Channel, HVVI_RANGE_10V, averageSet, 10e-6);

		sprintf(comment," HI %d  LO %d Force%3gV (%gV,%gV)", i, lo_Channel, diff_voltage, high_voltage, low_voltage);
		passFlag &=tester->DLog(HVVIVRF_AUTONUM / 10, "HP Differential   ", hp_vdiff, -2.2, -1.8, U_V,comment, slot, i);
		error = vdiff2p5 - hp_vdiff;
		sprintf(comment," HI %d  LO %d CMV %4gV Rng 2.5V", i, lo_Channel, cmv_voltage);
		tolerance = tolerance2 + 2.5 * 0.0025; // + 0.25% of range
		passFlag &=tester->DLog(HVVIVRF_AUTONUM / 10, "Differential error", error, -14e-3, 14e-3, U_mV,comment, slot, i);
		sprintf(comment," HI %d  LO %d CMV %4gV Rng   5V", i, lo_Channel, cmv_voltage);
		error = vdiff5 - hp_vdiff;
		tolerance = tolerance2 + 5.0 * 0.0025; // + 0.25% of range
		passFlag &=tester->DLog(HVVIVRF_AUTONUM / 10, "Differential error", error, -16e-3, 16e-3, U_mV,comment, slot, i);
		sprintf(comment," HI %d  LO %d CMV %4gV Rng  10V", i, lo_Channel, cmv_voltage);
		error = vdiff10 - hp_vdiff;
		tolerance = tolerance2 + 10.0 * 0.0025; // + 0.25% of range
		passFlag &=tester->DLog(HVVIVRF_AUTONUM / 10, "Differential error", error, -22e-3, 22e-3, U_mV,comment, slot, i);

	// Force 7V (-2V,-9V) and measure differential
		high_voltage = -2.0;
		low_voltage = -9.0;
		diff_voltage = high_voltage - low_voltage;
		cmv_voltage = (high_voltage + low_voltage) / 2;
		tolerance2 = fabs(diff_voltage) * 0.0035 + fabs(cmv_voltage) * 0.0025; // 0.35% of value + 0.25% of CMV
		hvvi->SetVoltage (slot,          i, high_voltage, HVVI_RANGE_100V, bandWidth);
		hvvi->SetVoltage (slot, lo_Channel, low_voltage, HVVI_RANGE_100V, bandWidth);

		ConnectVCalRelayToMeter (slot, i);
		hvvi->WaitWithSlotWrite(1000 * Relay_del, slot);
		MeterMeasure ();//  Dummy measurement to stabilize.
		HPmeasured1 = MeterMeasure ();
		OpenCalRelay (slot, i);
		hvvi->WaitWithSlotWrite(1000 * 1, slot);

		ConnectVCalRelayToMeter (slot, lo_Channel);
		hvvi->WaitWithSlotWrite(1000 * Relay_del, slot);
		MeterMeasure ();//  Dummy measurement to stabilize.
		HPmeasured2 = MeterMeasure ();
		OpenCalRelay (slot, lo_Channel);
		hp_vdiff = HPmeasured1 - HPmeasured2;

		hvvi->WaitWithSlotWrite(1000 * 4, slot);
		vdiff10  = hvvi->MeasureAverageDifferential(slot, i, lo_Channel, HVVI_RANGE_10V, averageSet, 10e-6);
		vdiff25  = hvvi->MeasureAverageDifferential(slot, i, lo_Channel, HVVI_RANGE_25V, averageSet, 10e-6);
		vdiff50  = hvvi->MeasureAverageDifferential(slot, i, lo_Channel, HVVI_RANGE_50V, averageSet, 10e-6);

		sprintf(comment," HI %d  LO %d Force%3gV (%gV,%gV)", i, lo_Channel, diff_voltage, high_voltage, low_voltage);
		passFlag &=tester->DLog(HVVIVRF_AUTONUM / 10, "HP Differential   ", hp_vdiff, 6.8, 7.2, U_V,comment,slot, i);
		error = vdiff10 - hp_vdiff;
		sprintf(comment," HI %d  LO %d CMV %4gV Rng  10V", i, lo_Channel, cmv_voltage);
		tolerance = tolerance2 + 10.0 * 0.0025; // + 0.25% of range
		passFlag &=tester->DLog(HVVIVRF_AUTONUM / 10, "Differential error", error, -22e-3, 22e-3, U_mV,comment,slot, i);
		error = vdiff25 - hp_vdiff;
		sprintf(comment," HI %d  LO %d CMV %4gV Rng  25V", i, lo_Channel, cmv_voltage);
		tolerance = tolerance2 + 25.0 * 0.0025; // + 0.25% of range
		passFlag &=tester->DLog(HVVIVRF_AUTONUM / 10, "Differential error", error, -tolerance, tolerance, U_mV,comment,slot, i);
		error = vdiff50 - hp_vdiff;
		sprintf(comment," HI %d  LO %d CMV %4gV Rng  50V", i, lo_Channel, cmv_voltage);
		tolerance = tolerance2 + 50.0 * 0.0025; // + 0.25% of range
		passFlag &=tester->DLog(HVVIVRF_AUTONUM / 10, "Differential error", error, -tolerance, tolerance, U_mV,comment,slot, i);

	// Force 20V (-20V,-40V) and measure differential
		high_voltage = -20.0;
		low_voltage = -40.0;
		diff_voltage = high_voltage - low_voltage;
		cmv_voltage = (high_voltage + low_voltage) / 2;
		tolerance2 = fabs(diff_voltage) * 0.0035 + fabs(cmv_voltage) * 0.0025; // 0.35% of value + 0.25% of CMV
		hvvi->SetVoltage (slot,          i, high_voltage, HVVI_RANGE_100V, bandWidth);
		hvvi->SetVoltage (slot, lo_Channel, low_voltage, HVVI_RANGE_100V, bandWidth);
		hvvi->WaitWithSlotWrite(1000 * 7, slot);

		ConnectVCalRelayToMeter (slot, i);
		hvvi->WaitWithSlotWrite(1000 * Relay_del, slot);
		MeterMeasure ();//  Dummy measurement to stabilize.
		HPmeasured1 = MeterMeasure ();
		OpenCalRelay (slot, i);
		hvvi->WaitWithSlotWrite(1000 * 1, slot);

		ConnectVCalRelayToMeter (slot, lo_Channel);
		hvvi->WaitWithSlotWrite(1000 * Relay_del, slot);
		MeterMeasure ();//  Dummy measurement to stabilize.
		HPmeasured2 = MeterMeasure ();
		OpenCalRelay (slot, lo_Channel);
		hp_vdiff = HPmeasured1 - HPmeasured2;

		hvvi->WaitWithSlotWrite(1000 * 1, slot);
		vdiff25  = hvvi->MeasureAverageDifferential(slot, i, lo_Channel, HVVI_RANGE_25V, averageSet, 10e-6);
		vdiff50  = hvvi->MeasureAverageDifferential(slot, i, lo_Channel, HVVI_RANGE_50V, averageSet, 10e-6);
		vdiff100 = hvvi->MeasureAverageDifferential(slot, i, lo_Channel, HVVI_RANGE_100V, averageSet, 10e-6);

		sprintf(comment," HI %d  LO %d Force%3gV (%gV,%gV)", i, lo_Channel, diff_voltage, high_voltage, low_voltage);
		passFlag &=tester->DLog(HVVIVRF_AUTONUM / 10, "HP Differential   ", hp_vdiff, 19.8, 20.2, U_V,comment,slot, i);
		error = vdiff25 - hp_vdiff;
		sprintf(comment," HI %d  LO %d CMV %4gV Rng  25V", i, lo_Channel, cmv_voltage);
		tolerance = tolerance2 + 25.0 * 0.0025; // + 0.25% of range
		passFlag &=tester->DLog(HVVIVRF_AUTONUM / 10, "Differential error", error, -tolerance, tolerance, U_mV,comment,slot, i);
		error = vdiff50 - hp_vdiff;
		sprintf(comment," HI %d  LO %d CMV %4gV Rng  50V", i, lo_Channel, cmv_voltage);
		tolerance = tolerance2 + 50.0 * 0.0025; // + 0.25% of range
		passFlag &=tester->DLog(HVVIVRF_AUTONUM / 10, "Differential error", error, -tolerance, tolerance, U_mV,comment,slot, i);
		error = vdiff100 - hp_vdiff;
		sprintf(comment," HI %d  LO %d CMV %4gV Rng 100V", i, lo_Channel, cmv_voltage);
		tolerance = tolerance2 + 100.0 * 0.0025; // + 0.25% of range
		passFlag &=tester->DLog(HVVIVRF_AUTONUM / 10, "Differential error", error, -tolerance, tolerance, U_mV,comment,slot, i);

	// Force -20V (75V,95V) and measure differential
		high_voltage = 75.0;
		low_voltage = 95.0;
		diff_voltage = high_voltage - low_voltage;
		cmv_voltage = (high_voltage + low_voltage) / 2;
		tolerance2 = fabs(diff_voltage) * 0.0035 + fabs(cmv_voltage) * 0.0025; // 0.35% of value + 0.25% of CMV
		hvvi->SetVoltage (slot,          i, high_voltage, HVVI_RANGE_100V, bandWidth);
		hvvi->SetVoltage (slot, lo_Channel, low_voltage, HVVI_RANGE_100V, bandWidth);
		hvvi->WaitWithSlotWrite(1000 * 30, slot);

		ConnectVCalRelayToMeter (slot, i);
		hvvi->WaitWithSlotWrite(1000 * Relay_del, slot);
		MeterMeasure ();//  Dummy measurement to stabilize.
		HPmeasured1 = MeterMeasure ();
		OpenCalRelay (slot, i);
		hvvi->WaitWithSlotWrite(1000 * 1, slot);

		ConnectVCalRelayToMeter (slot, lo_Channel);
		hvvi->WaitWithSlotWrite(1000 * Relay_del, slot);
		MeterMeasure ();//  Dummy measurement to stabilize.
		HPmeasured2 = MeterMeasure ();
		OpenCalRelay (slot, lo_Channel);
		hp_vdiff = HPmeasured1 - HPmeasured2;

		hvvi->WaitWithSlotWrite(1000 * 1, slot);
		vdiff25  = hvvi->MeasureAverageDifferential(slot, i, lo_Channel, HVVI_RANGE_25V, averageSet, 10e-6);
		hvvi->WaitWithSlotWrite(500, slot);
		vdiff25  = hvvi->MeasureAverageDifferential(slot, i, lo_Channel, HVVI_RANGE_25V, averageSet, 10e-6);
		vdiff50  = hvvi->MeasureAverageDifferential(slot, i, lo_Channel, HVVI_RANGE_50V, averageSet, 10e-6);
		vdiff100 = hvvi->MeasureAverageDifferential(slot, i, lo_Channel, HVVI_RANGE_100V, averageSet, 10e-6);

		sprintf(comment," HI %d  LO %d Force%3gV (%gV,%gV)", i, lo_Channel, diff_voltage, high_voltage, low_voltage);
		passFlag &=tester->DLog(HVVIVRF_AUTONUM / 10, "HP Differential   ", hp_vdiff, -20.2, -19.8, U_V,comment,slot, i);
		error = vdiff25 - hp_vdiff;
		sprintf(comment," HI %d  LO %d CMV %4gV Rng  25V", i, lo_Channel, cmv_voltage);
		tolerance = tolerance2 + 25.0 * 0.0025; // + 0.25% of range
		passFlag &=tester->DLog(HVVIVRF_AUTONUM / 10, "Differential error", error, -tolerance, tolerance, U_mV,comment,slot, i);
		error = vdiff50 - hp_vdiff;
		sprintf(comment," HI %d  LO %d CMV %4gV Rng  50V", i, lo_Channel, cmv_voltage);
		tolerance = tolerance2 + 50.0 * 0.0025; // + 0.25% of range
		passFlag &=tester->DLog(HVVIVRF_AUTONUM / 10, "Differential error", error, -tolerance, tolerance, U_mV,comment,slot, i);
		error = vdiff100 - hp_vdiff;
		sprintf(comment," HI %d  LO %d CMV %4gV Rng 100V", i, lo_Channel, cmv_voltage);
		tolerance = tolerance2 + 100.0 * 0.0025; // + 0.25% of range
		passFlag &=tester->DLog(HVVIVRF_AUTONUM / 10, "Differential error", error, -tolerance, tolerance, U_mV,comment,slot, i);

	// Force 50V (30V,-20V) and measure differential
		high_voltage = 30.0;
		low_voltage = -20.0;
		diff_voltage = high_voltage - low_voltage;
		cmv_voltage = (high_voltage + low_voltage) / 2;
		tolerance2 = fabs(diff_voltage) * 0.0035 + fabs(cmv_voltage) * 0.0025; // 0.35% of value + 0.25% of CMV
		hvvi->SetVoltage (slot,          i, high_voltage, HVVI_RANGE_100V, bandWidth);
		hvvi->SetVoltage (slot, lo_Channel, low_voltage, HVVI_RANGE_100V, bandWidth);
		hvvi->WaitWithSlotWrite(1000 * 30, slot);

		ConnectVCalRelayToMeter (slot, i);
		hvvi->WaitWithSlotWrite(1000 * Relay_del, slot);
		MeterMeasure ();//  Dummy measurement to stabilize.
		HPmeasured1 = MeterMeasure ();
		OpenCalRelay (slot, i);
		hvvi->WaitWithSlotWrite(1000 * 1, slot);

		ConnectVCalRelayToMeter (slot, lo_Channel);
		hvvi->WaitWithSlotWrite(1000 * Relay_del, slot);
		MeterMeasure ();//  Dummy measurement to stabilize.
		HPmeasured2 = MeterMeasure ();
		OpenCalRelay (slot, lo_Channel);
		hp_vdiff = HPmeasured1 - HPmeasured2;

		hvvi->WaitWithSlotWrite(1000 * 1, slot);
		vdiff50  = hvvi->MeasureAverageDifferential(slot, i, lo_Channel, HVVI_RANGE_50V, averageSet, 10e-6);
		vdiff100 = hvvi->MeasureAverageDifferential(slot, i, lo_Channel, HVVI_RANGE_100V, averageSet, 10e-6);

		sprintf(comment," HI %d  LO %d Force%3gV (%gV,%gV)", i, lo_Channel, diff_voltage, high_voltage, low_voltage);
		passFlag &=tester->DLog(HVVIVRF_AUTONUM / 10, "HP Differential   ", hp_vdiff, 49.8, 50.2, U_V,comment,slot, i);
		error = vdiff50 - hp_vdiff;
		sprintf(comment," HI %d  LO %d CMV %4gV Rng  50V", i, lo_Channel, cmv_voltage);
		tolerance = tolerance2 + 50.0 * 0.0025; // + 0.25% of range
		passFlag &=tester->DLog(HVVIVRF_AUTONUM / 10, "Differential error", error, -tolerance, tolerance, U_mV,comment,slot, i);
		error = vdiff100 - hp_vdiff;
		sprintf(comment," HI %d  LO %d CMV %4gV Rng 100V", i, lo_Channel, cmv_voltage);
		tolerance = tolerance2 + 100.0 * 0.0025; // + 0.25% of range
		passFlag &=tester->DLog(HVVIVRF_AUTONUM / 10, "Differential error", error, -tolerance, tolerance, U_mV,comment,slot, i);

		hvvi->SetVoltage (slot, i, 0.0, HVVI_RANGE_5V, bandWidth);
		hvvi->SetVoltage (slot, lo_Channel, 0.0, HVVI_RANGE_5V, bandWidth);
		hvvi->WaitWithSlotWrite(1000 * 10, slot);
		k++;
	  }
	} // i loop

    hvvi->GateOff(slot);
	g_passFlag &= passFlag;
	return passFlag;
}

