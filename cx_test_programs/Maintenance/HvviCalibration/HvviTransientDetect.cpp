/***************************************************
 * All Rights Reserved
 *
 * HvviTransientDetect.cpp
 * HVVI Transient Detect Calibration Program
 *
 ***************************************************/

#include "TestExecApi.h"
#include "HvviCalibration.h"

#include "Hvvi/HvviIDriver.h"
#include <Multipliers.h>       // For mA, uA, etc.  Should be last #include

extern void hdwDelay(unsigned dly);

#define MEAS_COUNT 35

// Constants
static const int stime1 = 7;	// ms
static const int stime2 = 3;	// ms
static const int stime3 = 1;	// ms
static const int stime4 = 20;	// ms
static const int stime5 = 50;	// ms

static const double ValueGain     = 0.8;
static const double band_width    = 20.9 KHz;
static const double VmaxOffset    = 0.8 V;
static const double ImaxOffset[6] = {30 mA, 4.0 mA,  0.4 mA,  40 uA, 4.0 uA,  0.40 uA};


//=============================================================================
// Transient Detect Calibration
//=============================================================================
bool CalTransientDetect (UINT slot)
{
	char comment[512];
	bool passFlag = true;
	int channels = hvvi->ChannelCount(slot);
	int i, j, k;
	double forceValue, maxRange, measured_max, measured_min, measured_diff;
	double max_boundary_high, max_boundary_low, min_boundary_high, min_boundary_low, value;
	STEPREG max_boundary_high_code, max_boundary_low_code, min_boundary_high_code, min_boundary_low_code;
	double offset, gain;
	double offset_limit;
	HVVI_RANGES irange;
	double const settlingTimeDividend = 0.500000;

	// 10 msec is the minimum safe delay based on shmoo analysis.  We use 12
	// msec here for margin.
	const unsigned int dmmDelay = 12000;

	tester->DLogTestTitle("Transient Detect Calibration");

	// Init board
    hvvi->BoardInit(slot);
	HvviConnectLocalGroundSense(slot, HVVI_RELAY_CLOSE);
	hvvi->WaitWithSlotWrite(1000 * 10, slot);
	maxRange = hvvi->RangeMaximum(HVVI_RANGE_100V);
	forceValue = maxRange * ValueGain;
	ConfigMeterMeasureVoltage (HVVI_RANGE_100V);

	// Voltage Transient Detection
	//=============================
	for (i = 1 ; i <= channels ; i++)
	{
		ConnectVCalRelayToMeter(slot, i); // connect DMM via CalBus for voltage measurement

    	// set power rails: +120V,-120V, set 0 voltage, gate on
		hvvi->SetVClamps(slot, i, 3.0, -3.0, HVVI_RANGE_100V);
		hvvi->SetIClamps(slot, i, 10.0, -10.0, HVVI_RANGE_5MA);
		hvvi->SetVoltage(slot, i, 0.0, HVVI_RANGE_100V, band_width);
		hvvi->WaitWithSlotWrite(1000 * stime1, slot);
		hvvi->SetPowerRails(slot, i, HVVI_RAIL_FULL);
		hvvi->WaitWithSlotWrite(1000 * 10, slot);
		hvvi->WaitForPulseReady(slot, i);
		hvvi->GateOn(slot, i);
		hvvi->WaitWithSlotWrite(1000 * stime2, slot);

		// set positive voltage and measure
		MeterSetVoltageRange (HVVI_RANGE_100V);
		hvvi->SetVoltage(slot, i, forceValue, HVVI_RANGE_100V);
		hvvi->WaitWithSlotWrite(1000 * stime4, slot);
		hdwDelay(dmmDelay);
		MeterMeasure ();//  Dummy measurement to stabilize.
		measured_max = MeterMeasure ();

		double tdDACMaxVoltage = 4.096;
		double tdConvRangeValue = 3.32;
		double lsbVal = (tdDACMaxVoltage * maxRange / tdConvRangeValue) / 32768.0;
		// determine the high values of transient detection
		double curValue = forceValue + 1.0;
		double stopValue  = forceValue - 1.0;
		bool alarmHighFound = false;
		bool alarmLowFound  = false;
		max_boundary_high = stopValue;
		min_boundary_high = stopValue;

		while (curValue > stopValue)
		{
			int nHighComp = 0;
			int nLowComp  = 0;
			hvvi->SetTransientDetect(slot, i, HVVI_MODE_VOLTAGE, HVVI_TRANSIENT_TRIP_BOTH, curValue, curValue);
//			WaitWithSlotWrite(200, slot);
			for (int k=0; k<MEAS_COUNT; k++)
			{
				hvvi->ClearTransientDetectAlarms(slot, i);
//				WaitWithSlotWrite(20, slot);
				HVVI_TRANSIENT_ALARM_STATE alarm_state = hvvi->TransientDetectAlarms(slot, i);
				if (alarm_state & HVVI_ALARM_TRANSIENT_HIGHLIMIT)
					nHighComp++;
				if (!(alarm_state & HVVI_ALARM_TRANSIENT_LOWLIMIT))
					nLowComp++;
			}
			if (!alarmHighFound && (nHighComp > MEAS_COUNT/2))
			{
				max_boundary_high = curValue;
				alarmHighFound = true;
			}
			if (!alarmLowFound && (nLowComp > MEAS_COUNT/2))
			{
				min_boundary_high = curValue;
				alarmLowFound = true;
			}
			if (alarmHighFound && alarmLowFound)
				break;
			curValue -= lsbVal;
		}
		// set negative voltage and measure
		MeterSetVoltageRange (HVVI_RANGE_100V);
		hvvi->SetVoltage(slot, i, -forceValue, HVVI_RANGE_100V);
		hvvi->WaitWithSlotWrite(1000 * stime5, slot);
		hdwDelay(dmmDelay);
		MeterMeasure ();//  Dummy measurement to stabilize.
		measured_min = MeterMeasure ();

		// determine the low values of transient detection
		curValue = -forceValue + 1.0;
		stopValue  = -forceValue - 1.0;
		alarmHighFound = false;
		alarmLowFound  = false;
		max_boundary_low = stopValue;
		min_boundary_low = stopValue;
		while (curValue > stopValue)
		{
			int nHighComp = 0;
			int nLowComp  = 0;
			hvvi->SetTransientDetect(slot, i, HVVI_MODE_VOLTAGE, HVVI_TRANSIENT_TRIP_BOTH, curValue, curValue);
//			WaitWithSlotWrite(200, slot);
			for (int k=0; k<MEAS_COUNT; k++)
			{
				hvvi->ClearTransientDetectAlarms(slot, i);
//				WaitWithSlotWrite(20, slot);
				HVVI_TRANSIENT_ALARM_STATE alarm_state = hvvi->TransientDetectAlarms(slot, i);
				if (alarm_state & HVVI_ALARM_TRANSIENT_HIGHLIMIT)
					nHighComp++;
				if (!(alarm_state & HVVI_ALARM_TRANSIENT_LOWLIMIT))
					nLowComp++;
			}
			if (!alarmHighFound && (nHighComp > MEAS_COUNT/2))
			{
				max_boundary_low = curValue;
				alarmHighFound = true;
			}
			if (!alarmLowFound && (nLowComp > MEAS_COUNT/2))
			{
				min_boundary_low = curValue;
				alarmLowFound = true;
			}
			if (alarmHighFound && alarmLowFound)
				break;
			curValue -= lsbVal;
		}

		// calculate the max boundary calibration values and set
		measured_diff = measured_max - measured_min;
		if (max_boundary_high != 0.0 && max_boundary_low != 0.0 && measured_diff != 0.0)
		{
			gain = (max_boundary_high - max_boundary_low) / measured_diff;
			offset = measured_min - (max_boundary_low / gain);
			// check values
	    	snprintf(comment, sizeof(comment), "TD Voltage mode, %s", GetRangeString(HVVI_RANGE_100V));
			passFlag &= tester->DLog (abs(HVVICAL_AUTONUM), "TD High Comparator Gain ", gain, 0.9, 1.1, U_NULL, comment, slot, i);
			passFlag &= tester->DLog (-1, "TD High Comparator Offset ", offset, -VmaxOffset, VmaxOffset, U_V, comment, slot, i);
			value = maxRange - offset;
			value *= gain;
			max_boundary_high_code = TransientDetectDac(slot, i - 1, value, HVVI_RANGE_100V, true, true);
			passFlag &= tester->DLog (-1, "TD High Comparator DAC code for range maximum ", max_boundary_high_code,
										32778, 65525, U_NULL, comment, slot, i);
			value = -maxRange - offset;
			value *= gain;
			max_boundary_low_code = TransientDetectDac(slot, i - 1, value, HVVI_RANGE_100V, true, true);
			passFlag &= tester->DLog (-1, "TD High Comparator DAC code for range minimum ", max_boundary_low_code,
										10, 32758, U_NULL, comment, slot, i);
		}
		else
		{
			gain = 1.0;
			offset = 0.0;
			// error message
	    	snprintf(comment, sizeof(comment), "TD High Comparator Calibration error, TD Voltage mode, %s", GetRangeString(HVVI_RANGE_100V));
			tester->DLogFailMessage(slot, i, abs(HVVICAL_AUTONUM) + 4, "", comment);
			passFlag = false;
		}
		hvvi->SetTransientDetectHighGain(slot, i, HVVI_RANGE_100V, gain);
		hvvi->SetTransientDetectHighOffset(slot, i, HVVI_RANGE_100V, offset);

		// calculate the min boundary calibration values and set
		if (min_boundary_high != 0.0 && min_boundary_low != 0.0 && measured_diff != 0.0)
		{
			gain = (min_boundary_high - min_boundary_low) / measured_diff;
			offset = measured_min - (min_boundary_low / gain);
			// check values
	    	snprintf(comment, sizeof(comment), "TD Voltage mode, %s", GetRangeString(HVVI_RANGE_100V));
			passFlag &= tester->DLog (abs(HVVICAL_AUTONUM) * 2, "TD Low  Comparator Gain ", gain, 0.9, 1.1, U_NULL, comment, slot, i);
			passFlag &= tester->DLog (-1, "TD Low  Comparator Offset ", offset, -VmaxOffset, VmaxOffset, U_V, comment, slot, i);
			value = maxRange - offset;
			value *= gain;
			min_boundary_high_code = TransientDetectDac(slot, i - 1, value, HVVI_RANGE_100V, false, true);
			passFlag &= tester->DLog (-1, "TD Low  Comparator DAC code for range maximum ", min_boundary_high_code,
										32778, 65525, U_NULL, comment, slot, i);
			value = -maxRange - offset;
			value *= gain;
			min_boundary_low_code = TransientDetectDac(slot, i - 1, value, HVVI_RANGE_100V, false, true);
			passFlag &= tester->DLog (-1, "TD Low  Comparator DAC code for range minimum ", min_boundary_low_code,
										10, 32758, U_NULL, comment, slot, i);
		}
		else
		{
			gain = 1.0;
			offset = 0.0;
			// error message
	    	snprintf(comment, sizeof(comment), "TD Low  Comparator Calibration error, TD Voltage mode, %s", GetRangeString(HVVI_RANGE_100V));
			tester->DLogFailMessage(slot, i, abs(HVVICAL_AUTONUM) * 2 + 4, "", comment);
			passFlag = false;
		}
		hvvi->SetTransientDetectLowGain(slot, i, HVVI_RANGE_100V, gain);
		hvvi->SetTransientDetectLowOffset(slot, i, HVVI_RANGE_100V, offset);

		// set 0 voltage, gate off, disconnect DMM and CalBus, disable transient detect
		hvvi->SetVoltage(slot, i, 0.0, HVVI_RANGE_100V);
		hvvi->WaitWithSlotWrite(1000 * stime1, slot);
		hvvi->GateOff(slot, i);
		OpenCalRelay(slot, i);
		hvvi->DisableTransientDetect(slot, i);
	}

    // Current Transient Detection
    //=============================
    for (i = 1 ; i <= channels ; i++)
    {
		ConnectICalRelayToMeter(slot, i); // connect DMM via CalBus for current measurement

    	// set power rails: +120V,-60V, set 0 voltage, gate on
		hvvi->SetVClamps(slot, i, 3.0, -3.0, HVVI_RANGE_100V);
		hvvi->SetIClamps(slot, i, 10.0, -10.0, HVVI_RANGE_5MA);
		hvvi->SetVoltage(slot, i, 0.0, HVVI_RANGE_10V, band_width);
		hvvi->WaitWithSlotWrite(1000 * stime1, slot);
		hvvi->SetPowerRails(slot, i, HVVI_RAIL_POSITIVE);
		hvvi->WaitWithSlotWrite(1000 * 10, slot);
		hvvi->WaitForPulseReady(slot, i);
		hvvi->GateOn(slot, i);
		hvvi->WaitWithSlotWrite(1000 * stime2, slot);

		for (j = HVVI_RANGE_5UA, k = 0; j >= HVVI_RANGE_500MA; j--, k += 2)
		{
			irange = (HVVI_RANGES) j;
			hvvi->SetMeasure(slot, i, HVVI_MODE_CURRENT, irange);
			maxRange = hvvi->RangeMaximum(irange);
			forceValue = maxRange * ValueGain;
			offset_limit = ImaxOffset[j - HVVI_RANGE_500MA];

			int iDacMax = 4000;  // 32768 / 4.096 * 0.5;
			double lsbVal = maxRange / iDacMax;
			double shift = 0.1 * maxRange;
			if (irange == HVVI_RANGE_500MA)
			{
				forceValue = 50e-3;
				shift = 25e-3;
			}

			// set maximum current and measure
			hvvi->SetVClamps(slot, i, 4.0, -4.0, HVVI_RANGE_100V);
			hvvi->SetCurrent(slot, i, forceValue, irange, band_width);
			hdwDelay(settlingTimeDividend / maxRange); // 0.5/range = delay // based on current range
			MeterMeasureCurrent(irange);//  Dummy measurement to stabilize.
			measured_max = MeterMeasureCurrent(irange);

			// determine the high values of transient detection
			double curValue = forceValue + shift;
			double stopValue  = forceValue - shift;
			bool alarmHighFound = false;
			bool alarmLowFound  = false;
			max_boundary_high = stopValue;
			min_boundary_high = stopValue;
			while (curValue > stopValue)
			{
				int nHighComp = 0;
				int nLowComp  = 0;
				hvvi->SetTransientDetect(slot, i, HVVI_MODE_CURRENT, HVVI_TRANSIENT_TRIP_BOTH, curValue, curValue);
	//			WaitWithSlotWrite(200, slot);
				for (int k=0; k<MEAS_COUNT; k++)
				{
					hvvi->ClearTransientDetectAlarms(slot, i);
	//				WaitWithSlotWrite(20, slot);
					HVVI_TRANSIENT_ALARM_STATE alarm_state = hvvi->TransientDetectAlarms(slot, i);
					if (alarm_state & HVVI_ALARM_TRANSIENT_HIGHLIMIT)
						nHighComp++;
					if (!(alarm_state & HVVI_ALARM_TRANSIENT_LOWLIMIT))
						nLowComp++;
				}
				if (!alarmHighFound && (nHighComp > MEAS_COUNT/2))
				{
					max_boundary_high = curValue;
					alarmHighFound = true;
				}
				if (!alarmLowFound && (nLowComp > MEAS_COUNT/2))
				{
					min_boundary_high = curValue;
					alarmLowFound = true;
				}
				if (alarmHighFound && alarmLowFound)
					break;
				curValue -= lsbVal;
			}

			// determine the low values of transient detection
			hvvi->SetCurrent(slot, i, -forceValue, irange, band_width);
			hdwDelay(settlingTimeDividend / maxRange); // 0.5/range = delay // based on current range
			hdwDelay(dmmDelay);
			MeterMeasure ();//  Dummy measurement to stabilize.
			measured_min = MeterMeasure ();

			curValue = -forceValue + shift;
			stopValue  = -forceValue - shift;
			alarmHighFound = false;
			alarmLowFound  = false;
			max_boundary_low = stopValue;
			min_boundary_low = stopValue;
			while (curValue > stopValue)
			{
				int nHighComp = 0;
				int nLowComp  = 0;
				hvvi->SetTransientDetect(slot, i, HVVI_MODE_CURRENT, HVVI_TRANSIENT_TRIP_BOTH, curValue, curValue);
	//			WaitWithSlotWrite(200, slot);
				for (int k=0; k<MEAS_COUNT; k++)
				{
					hvvi->ClearTransientDetectAlarms(slot, i);
	//				WaitWithSlotWrite(20, slot);
					HVVI_TRANSIENT_ALARM_STATE alarm_state = hvvi->TransientDetectAlarms(slot, i);
					if (alarm_state & HVVI_ALARM_TRANSIENT_HIGHLIMIT)
						nHighComp++;
					if (!(alarm_state & HVVI_ALARM_TRANSIENT_LOWLIMIT))
						nLowComp++;
				}
				if (!alarmHighFound && (nHighComp > MEAS_COUNT/2))
				{
					max_boundary_low = curValue;
					alarmHighFound = true;
				}
				if (!alarmLowFound && (nLowComp > MEAS_COUNT/2))
				{
					min_boundary_low = curValue;
					alarmLowFound = true;
				}
				if (alarmHighFound && alarmLowFound)
					break;
				curValue -= lsbVal;
			}

			// calculate the max boundary calibration values and set
			measured_diff = measured_max - measured_min;
			if (max_boundary_high != 0.0 && max_boundary_low != 0.0 && measured_diff != 0.0)
			{
				gain = (max_boundary_high - max_boundary_low) / measured_diff;
				offset = measured_min - (max_boundary_low / gain);
				// check values
		    	snprintf(comment, sizeof(comment), "TD Current mode, %s", GetRangeString(irange));
				passFlag &= tester->DLog (abs(HVVICAL_AUTONUM) * (k + 3), "TD High Comparator Gain ", gain, 0.9, 1.1, U_NULL, comment, slot, i);
				passFlag &= tester->DLog (-1, "TD High Comparator Offset ", offset, -offset_limit, offset_limit, U_A, comment, slot, i);
				value = maxRange - offset;
				value *= gain;
				max_boundary_high_code = TransientDetectDac(slot, i - 1, value, irange, true, true);
				passFlag &= tester->DLog (-1, "TD High Comparator DAC code for range maximum ", max_boundary_high_code,
											32778, 65525, U_NULL, comment, slot, i);
				value = -maxRange - offset;
				value *= gain;
				max_boundary_low_code = TransientDetectDac(slot, i - 1, value, irange, true, true);
				passFlag &= tester->DLog (-1, "TD High Comparator DAC code for range minimum ", max_boundary_low_code,
											10, 32758, U_NULL, comment, slot, i);
			}
			else
			{
				gain = 1.0;
				offset = 0.0;
				// error message
		    	snprintf(comment, sizeof(comment), "TD High Comparator Calibration error, TD Current mode, %s", GetRangeString(irange));
				tester->DLogFailMessage(slot, i, abs(HVVICAL_AUTONUM) * (k + 3) + 4, "", comment);
				passFlag = false;
			}
			hvvi->SetTransientDetectHighGain(slot, i, irange, gain);
			hvvi->SetTransientDetectHighOffset(slot, i, irange, offset);

			//-------------------
			// calculate the min boundary calibration values and set
			if (min_boundary_high != 0.0 && min_boundary_low != 0.0 && measured_diff != 0.0)
			{
				gain = (min_boundary_high - min_boundary_low) / measured_diff;
				offset = measured_min - (min_boundary_low / gain);
				// check values
		    	snprintf(comment, sizeof(comment), "TD Current mode, %s", GetRangeString(irange));
				passFlag &= tester->DLog (abs(HVVICAL_AUTONUM) * (k + 4), "TD Low  Comparator Gain ", gain, 0.9, 1.1, U_NULL, comment, slot, i);
				passFlag &= tester->DLog (-1, "TD Low  Comparator Offset ", offset, -offset_limit, offset_limit, U_A, comment, slot, i);
				value = maxRange - offset;
				value *= gain;
				min_boundary_high_code = TransientDetectDac(slot, i - 1, value, irange, false, true);
				passFlag &= tester->DLog (-1, "TD Low  Comparator DAC code for range maximum ", min_boundary_high_code,
											32778, 65525, U_NULL, comment, slot, i);
				value = -maxRange - offset;
				value *= gain;
				min_boundary_low_code = TransientDetectDac(slot, i - 1, value, irange, false, true);
				passFlag &= tester->DLog (-1, "TD Low  Comparator DAC code for range minimum ", min_boundary_low_code,
											10, 32758, U_NULL, comment, slot, i);
			}
			else
			{
				gain = 1.0;
				offset = 0.0;
				// error message
		    	snprintf(comment, sizeof(comment), "TD Low  Comparator Calibration error, TD Current mode, %s", GetRangeString(irange));
				tester->DLogFailMessage(slot, i, abs(HVVICAL_AUTONUM) * (k + 4) + 4, "", comment);
				passFlag = false;
			}
			hvvi->SetTransientDetectLowGain(slot, i, irange, gain);
			hvvi->SetTransientDetectLowOffset(slot, i, irange, offset);

			// set 0 voltage
			hvvi->SetVoltage(slot, i, 0.0, HVVI_RANGE_10V);
			hvvi->WaitWithSlotWrite(1000 * stime1, slot);
		}

		// gate off, disconnect DMM and CalBus, disable transient detect
		hvvi->GateOff(slot, i);
		OpenCalRelay(slot, i);
		hvvi->DisableTransientDetect(slot, i);
	}

	hvvi->WaitWithSlotWrite(1000 * 2, slot);
	hvvi->BoardInit(slot);
	g_passFlag &= passFlag;
	return passFlag;
}
