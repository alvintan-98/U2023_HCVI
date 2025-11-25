/***************************************************
 * All Rights Reserved
 *
 * HvviClamp.cpp
 * HVVI Clamp Verify Program
 *
 ***************************************************/

#include "TestExecApi.h"
#include "HvviVerify.h"

#include "Hvvi/HvviIDriver.h"
#include <Multipliers.h>       // For mA, uA, etc.  Should be last #include

extern bool g_sysPhx;

#define HVVI_ENA_CURRENT_CLAMP_TEST  1 // enable current clamp test (when 1)

extern void hdwDelay    (unsigned delay);

namespace {

// 10 msec is the minimum safe delay based on shmoo analysis.  We use 12
// msec here for margin.
const unsigned int dmmDelay = 16000;

// Constants
//==============================
const int stime1 = 7;	// ms
const int stime2 = 3;	// ms
const int stime3 = 1;	// ms
const int stime4 = 20;	// ms

const int v_step_num = 4; // number of voltage clamp test steps
const int i_step_num = 4; // number of current clamp test steps
const double band_width = 20.9 KHz;

// Clamps Offsets and Accuracy
//==============================
const double vclamp_offset_by_value    = 0.016; // (voltage clamp offset in percents of value) / 100
const double vclamp_offset_by_range    = 0.007; // (voltage clamp offset in percents of range) / 100
const double iclamp_offset_by_value    = 0.080; // (current clamp offset in percents of value) / 100
const double iclamp_offset_by_range    = 0.015; // (current clamp offset in percents of range) / 100
const double iclamp_max_value_range    = 1.06 ; // (current clamp max value in percents of range) / 100
const double iclamp_max_value_range500 = 1.04 ; // (current clamp max value in percents of range for 500 ma range) / 100

const double vclamp_accuracy_by_value  = 0.02 ; // (voltage clamp accuracy in percents of value) / 100
const double vclamp_accuracy_by_range  = 0.02 ; // (voltage clamp accuracy in percents of range) / 100
const double iclamp_accuracy_by_value  = 0.05 ; // (current clamp accuracy in percents of value) / 100
const double iclamp_accuracy_by_range  = 0.05 ; // (current clamp accuracy in percents of range) / 100
// loosen clamps limits for 5uA range
const double iclamp_accuracy_by_value_5uA_range  = 0.1 ; // (current clamp accuracy in percents of value) / 100
const double iclamp_accuracy_by_range_5uA_range  = 0.1 ; // (current clamp accuracy in percents of range) / 100

inline double VClamp_Offset (double value)
{
	return (value * vclamp_offset_by_value + 100.0 * vclamp_offset_by_range);
}

double IClamp_Offset (double value, double range)
{
	double result = (value * iclamp_offset_by_value + range * iclamp_offset_by_range);
	double max_value = range * ((range == 0.5) ? iclamp_max_value_range500 : iclamp_max_value_range);
	if ((result + value) > max_value)
		result = max_value - value;
	return result;
}

inline double VClamp_Accuracy (double value)
{
	return (value * vclamp_accuracy_by_value + 100.0 * vclamp_accuracy_by_range);
}

inline double IClamp_Accuracy (double value, double range)
{
	// loosen clamps limits for 5uA range
	return (range > 0.000006) ? (value * iclamp_accuracy_by_value + range * iclamp_accuracy_by_range) :
	                            (value * iclamp_accuracy_by_value_5uA_range + range * iclamp_accuracy_by_range_5uA_range);
}

} // end of namespace

// Set high current clamp and measure current via sequencer
//==========================================================
static double MeasureHighCurrentClamp(UINT slot, UINT pin, double vforce, double iclamp)
{
	double measured;

	tester->ClearSequencer();
	tester->StartSequenceRecording("xyz2");

	hvvi->SetIClamps(slot, pin, iclamp, -iclamp, HVVI_RANGE_500MA);
	hvvi->SetVoltage(slot, pin, vforce, HVVI_RANGE_10V, band_width);
	tester->SequenceWait(1000.0e-6);
	hvvi->MeasureSetup(slot, pin, HVVI_INTERNAL, 1, 10e-6, SYNCBUS_LINE_1);
	if (g_sysPhx) // phoenix tester
	{
		hvvi->PinMeasureIntoFifo(slot); //	cause a CPU trigger
	}
	hvvi->SetVoltage(slot, pin, 0.0, HVVI_RANGE_10V, band_width);
	hvvi->SetIClamps(slot, pin, 6.0, -6.0, HVVI_RANGE_500MA);

	tester->EndSequenceRecording();
	tester->StartSequence("xyz2");
	tester->WaitForSequencer(1.0);

	if (!g_sysPhx) // x-series tester
	{
		hvvi->ReadMeasured(slot, &measured, 1);
	}	
	else
	{
		hvvi->PinMeasureIntoFifo(slot); // cause a CPU trigger
		int	samples = 1;
		hvvi->ReadMeasured( slot, pin, &measured, samples);
	}
	hvvi->WaitForPulseReady(slot, pin);
	hvvi->WaitWithSlotWrite(1000 * stime1, slot);
	return measured;
}

//=============================================================================
// Clamp Verify
//=============================================================================
bool VerifyClamp (UINT slot)
{
	char comment [150];
	bool passFlag = true;
	int channels = hvvi->ChannelCount(slot);
	int i, j, k, l, m;
	double clampValue, clampStep, clampStepN, clampPercent, maxRange, measured, tolerance, offset;
	HVVI_RANGES irange;

	tester->DLogTestTitle("hvvi_vrf: Clamp");

	if (!g_sysPhx) // x-series tester
		return passFlag;

	// Init board
    hvvi->BoardInit(slot);
	HvviConnectLocalGroundSense(slot, HVVI_RELAY_CLOSE);
	hvvi->WaitWithSlotWrite(1000 * 10, slot);

	// Voltage Clamp Verify
	//======================
	maxRange = hvvi->RangeMaximum(HVVI_RANGE_100V);
	clampStep = maxRange / v_step_num;

	for (i = 1 ; i <= channels ; i++)
	{
		ConnectVCalRelayToMeter(slot, i); // connect DMM via CalBus for voltage measurement

    	// set power rails: +120V,-120V, set 0 voltage, gate on
		hvvi->SetVClamps(slot, i, 3.0, -3.0, HVVI_RANGE_100V);
		hvvi->SetIClamps(slot, i, 10.0, -10.0, HVVI_RANGE_5MA);
		hvvi->SetVoltage(slot, i, 0.0, HVVI_RANGE_100V, band_width);
		hvvi->WaitWithSlotWrite(1000 * stime2, slot);
		if (g_sysPhx) // phoenix tester
		{
			hvvi->SetPowerRails(slot, i, HVVI_RAIL_FULL);
			hvvi->WaitWithSlotWrite(1000 * 10, slot);
		}
		hvvi->WaitForPulseReady(slot, i);
		hvvi->GateOn(slot, i);
		hvvi->WaitWithSlotWrite(1000 * stime2, slot);

		for (m = 1, l = 0 ; m > -2 ; m -= 2, l++)
		{
			// set voltage clamps and force current
			if (!g_sysPhx && m < 0) // x-series tester and negative voltage
			{
				clampValue = 40.0;
				clampStepN = clampValue / v_step_num;
			}
			else
				clampValue = maxRange;
			MeterSetVoltageRange (HVVI_RANGE_100V);
			hvvi->SetVClamps(slot, i, clampValue, -clampValue, HVVI_RANGE_100V);
			hvvi->SetCurrent(slot, i, (5e-3) * m, HVVI_RANGE_5MA, band_width);
			hvvi->WaitWithSlotWrite(1000 * stime4, slot);

			for (k = v_step_num; k > 0; k--)
			{
				// check clamp value
				measured = MeterMeasureVoltage(HVVI_RANGE_100V);
				offset = VClamp_Offset(clampValue) * m;
				tolerance = VClamp_Accuracy(clampValue);
				snprintf(comment, sizeof(comment), " Voltage clamp %8.3f V, Clamp offset %8.3f V, %s",
						 clampValue * m, offset, GetRangeString(HVVI_RANGE_100V));
				passFlag &= tester->DLog ((k == v_step_num) ? abs(HVVIVRF_AUTONUM) * 10 * l : HVVIVRF_AUTONUM, "Voltage Clamp error ",
										  measured - (clampValue*m), offset - tolerance, offset + tolerance, U_V, comment, slot, i);
				if (k > 1)
				{
					// set next voltage clamp
					if (!g_sysPhx && m < 0) // x-series tester and negative voltage
						clampValue -= clampStepN;
					else
						clampValue -= clampStep;
					hvvi->SetVClamps(slot, i, clampValue, -clampValue, HVVI_RANGE_100V);
					hvvi->WaitWithSlotWrite(1000 * stime1, slot);
				}
			}
		}

		// set 0 voltage, gate off, disconnect DMM and CalBus
		hvvi->SetVoltage(slot, i, 0.0, HVVI_RANGE_100V);
		hvvi->WaitWithSlotWrite(1000 * stime1, slot);
		hvvi->GateOff(slot, i);
		OpenCalRelay(slot, i);
		hvvi->WaitWithSlotWrite(1000 * stime3, slot);
	}

	if (!HVVI_ENA_CURRENT_CLAMP_TEST) // if the current clamp test disabled
	{
		hvvi->WaitWithSlotWrite(1000 * 2, slot);
		hvvi->BoardInit(slot);
		g_passFlag &= passFlag;
		return passFlag;
	}

    // Current Clamp Verify
    //======================
    for (i = 1 ; i <= channels ; i++)
    {
		ConnectICalRelayToMeter(slot, i); // connect DMM via CalBus for current measurement

    	// set power rails: +120V,-60V, set 0 voltage, gate on
		hvvi->SetVClamps(slot, i, 3.0, -3.0, HVVI_RANGE_10V);
		hvvi->SetIClamps(slot, i, 10.0, -10.0, HVVI_RANGE_5MA);
		hvvi->SetVoltage(slot, i, 0.0, HVVI_RANGE_10V, band_width);
		hvvi->WaitWithSlotWrite(1000 * stime2, slot);
		if (g_sysPhx) // phoenix tester
		{
			hvvi->SetPowerRails(slot, i, HVVI_RAIL_POSITIVE);
			hvvi->WaitWithSlotWrite(1000 * 10, slot);
		}
		hvvi->WaitForPulseReady(slot, i);
		hvvi->GateOn(slot, i);
		hvvi->WaitWithSlotWrite(1000 * stime2, slot);

		for (j = HVVI_RANGE_5UA, l = 2; j >= HVVI_RANGE_500MA; j--, l++)
		{
			irange = (HVVI_RANGES) j;
			maxRange = hvvi->RangeMaximum(irange);
			clampStep = maxRange / i_step_num ;

			if (irange == HVVI_RANGE_500MA)
			{
				// set 0 voltage, low current clamps
				hvvi->SetVoltage(slot, i, 0.0, HVVI_RANGE_10V, band_width);
				hvvi->SetIClamps(slot, i, 6.0, -6.0, irange);
				hvvi->WaitWithSlotWrite(1000 * stime1, slot);
			}
			hvvi->SetMeasure(slot, i, HVVI_MODE_CURRENT, irange);

			for (m = 1; m > -2 ; m -= 2)
			{
				clampValue = maxRange;
				clampPercent = 100;
				if (irange != HVVI_RANGE_500MA)
				{
					// set current clamps and force voltage
					hvvi->SetIClamps(slot, i, clampPercent, -clampPercent, irange);
					hvvi->SetVoltage(slot, i, 3.0 * m, HVVI_RANGE_10V, band_width);
					hvvi->WaitWithSlotWrite(1000 * stime1, slot);
				}
				ConfigMeterMeasureCurrent ( irange);
				hdwDelay(dmmDelay);
				for (k = i_step_num; k > 0; k--)
				{
					// check clamp value
					if (irange == HVVI_RANGE_500MA)
					{
						measured = MeasureHighCurrentClamp(slot, i, 5.0 * m, clampPercent);
					}
					else
					{
						if (irange == HVVI_RANGE_5UA && clampValue < maxRange/1.9)
						{
							int measCount = 3;
							measured = 0.0;
							for (int n=0; n<measCount; n++)
								measured += MeterMeasureCurrent(irange);
							measured /= measCount;
						}
						else
							measured = MeterMeasureCurrent(irange);
					}
					offset = IClamp_Offset(clampValue, maxRange) * m;
					tolerance = IClamp_Accuracy(clampValue, maxRange);
					snprintf(comment, sizeof(comment), " Current clamp %10.5f mA, Clamp offset %10.5f mA, %s",
							 clampValue * m * 1000, offset * 1000, GetRangeString(irange));
					passFlag &= tester->DLog ((k == i_step_num && m == 1) ? abs(HVVIVRF_AUTONUM) * 10 * l : HVVIVRF_AUTONUM,
											  "Current Clamp error ",
											  measured - (clampValue*m), offset - tolerance, offset + tolerance, U_A, comment, slot, i);
					if (k > 1)
					{
						// set next current clamp
						clampValue -= clampStep;
						clampPercent = 100 * clampValue / maxRange;
						if (irange != HVVI_RANGE_500MA)
						{
							hvvi->SetIClamps(slot, i, clampPercent, -clampPercent, irange);
							hvvi->WaitWithSlotWrite(1000 * stime2, slot);
					}
				}
				}  // for k
			}  // for m

			// set 0 voltage
			hvvi->SetVoltage(slot, i, 0.0, HVVI_RANGE_10V);
			hvvi->WaitWithSlotWrite(1000 * stime1, slot);
		}

		// gate off, disconnect DMM and CalBus
		hvvi->GateOff(slot, i);
		OpenCalRelay(slot, i);
		hvvi->WaitWithSlotWrite(1000 * stime3, slot);
	}

	hvvi->WaitWithSlotWrite(1000 * 2, slot);
	hvvi->BoardInit(slot);
	g_passFlag &= passFlag;
	return passFlag;
}
