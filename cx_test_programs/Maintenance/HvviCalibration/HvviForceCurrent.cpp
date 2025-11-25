/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 *
 *  23-May-11 ksahakya      SPR 135354 Store slot specific calib values into map to use them in verif tests
 */

#include "TestExecApi.h"
#include "HvviCalibration.h"

#include "Hvvi/HvviIDriver.h"
#include <Multipliers.h>       // For mA, uA, etc.  Should be last #include
#include <map>

extern bool g_sysPhx;
extern void hdwDelay(unsigned dly);

#define AVERAGE_MEASURE_TIME    1.0/600.0    // a line cycle. (actually only 1/10th line cycle)

static std::map< UINT /* slot */, OFFEST_GAIN_ARRAY > g_5mAmpForceGains;
extern std::map< UINT /* slot */, OFFEST_GAIN_ARRAY > g_5uAmpMeasureOffsets;
extern std::map< UINT /* slot */, OFFEST_GAIN_ARRAY > g_50uAmpMeasureOffsets;
extern std::map< UINT /* slot */, OFFEST_GAIN_ARRAY > g_5mAmpMeasureGains;

bool CalForceCurrent (UINT slot)
{
	double measuredMax, measuredMin;
	double maxRange;
	char comment[512];
	double bandWidth = 20.9 KHz;
	// 10 msec is the minimum safe delay based on shmoo analysis.  We use 12
	// msec here for margin.
	const unsigned int dmmDelay = 12000;
    
    // Originally the full range checking  was available only when the
	// FactoryTestMode was enabled. It is all time required now.
	BOOL enableOverRangeTest = TRUE;

	BOOL passFlag = TRUE;
	double offset = 0.0;
	double gain = 1.0;
	double offsetLimit;
	int channels = hvvi->ChannelCount(slot);
	int j;

	tester->DLogTestTitle("Force Current");

	for (int i = 1 ; i <= channels ; i++)
	{
		ConnectICalRelayToMeter (slot, i);
		HvviConnectLocalGroundSense (slot, HVVI_RELAY_CLOSE); 
		hvvi->WaitForPulseReady(slot, i);
		hvvi->GateOn(slot, i);
		for ( j = HVVI_RANGE_50MA ; j <= HVVI_RANGE_500UA ; j++)
		// for (    j = HVVI_RANGE_5MA ; j <= HVVI_RANGE_500UA ; j++)
		{
			maxRange = hvvi->RangeMaximum((HVVI_RANGES) j);
			if (hvvi->IsRangeValid(slot, (HVVI_RANGES) j))
			{
				ConfigMeterMeasureCurrent ((HVVI_RANGES) j);
				MeterSetVoltageRange ((HVVI_RANGES) j);
				snprintf(comment,sizeof(comment),"%s", GetRangeString((HVVI_RANGES) j));
				hvvi->SetIClamps (slot, i, 100.0, -100.0, (HVVI_RANGES) j);
				hvvi->SetVClamps (slot, i, 3.0, -3.0, HVVI_RANGE_100V);
				hvvi->SetCurrent(slot, i, 0.0, (HVVI_RANGES) j, bandWidth);
				hdwDelay(dmmDelay);
				MeterMeasure ();//  Dummy measurement to stabilize.
				offset = MeterMeasure ();

				hvvi->SetCurrent(slot, i, maxRange, (HVVI_RANGES) j, bandWidth);
				hdwDelay(dmmDelay);
				MeterMeasure ();//  Dummy measurement to stabilize.
				measuredMax = MeterMeasure ();

				hvvi->SetCurrent(slot, i, -maxRange, (HVVI_RANGES) j, bandWidth);
				hdwDelay(dmmDelay);
				MeterMeasure ();//  Dummy measurement to stabilize.
				measuredMin = MeterMeasure ();

				gain = CalculateGain (maxRange * 2, measuredMax - measuredMin);
				// Gain for ranges that cannot use the meter.
				if (j == HVVI_RANGE_5MA)
					g_5mAmpForceGains[slot].offest_gain_array[i - 1] = gain;

				hvvi->SetCurrent(slot, i, 0.0, (HVVI_RANGES) j, bandWidth);
				hvvi->SetForceGain   (slot, i, (HVVI_RANGES)j, gain);
				hvvi->SetForceOffset (slot, i, (HVVI_RANGES)j, offset);
				if (g_sysPhx) //phx system
				{
					hvvi->SetForceGain   (slot, i, (HVVI_RANGES)j, gain,   HVVI_RAIL_NEGATIVE);
					hvvi->SetForceOffset (slot, i, (HVVI_RANGES)j, offset, HVVI_RAIL_NEGATIVE);
					hvvi->SetForceGain   (slot, i, (HVVI_RANGES)j, gain,   HVVI_RAIL_BALANCED);
					hvvi->SetForceOffset (slot, i, (HVVI_RANGES)j, offset, HVVI_RAIL_BALANCED);
					hvvi->SetForceGain   (slot, i, (HVVI_RANGES)j, gain,   HVVI_RAIL_FULL);
					hvvi->SetForceOffset (slot, i, (HVVI_RANGES)j, offset, HVVI_RAIL_FULL);
				}

				offsetLimit = hvvi->RangeMaximum((HVVI_RANGES) j) * 0.2;

				if (!enableOverRangeTest)
				{
					passFlag &= tester->DLog ((j == HVVI_RANGE_50MA) ? abs(HVVICAL_AUTONUM) : HVVICAL_AUTONUM,"Force Current Gain", gain, 0.8, 1.1, U_NULL, comment, slot, i);
				}
				else
				{
					passFlag &= tester->DLog (abs(HVVICAL_AUTONUM) * ((j - HVVI_RANGE_50MA) * 2 + 1),"Force Current Gain", gain, 0.8, 1.1, U_NULL, comment, slot, i);
				}
				passFlag &= tester->DLog (HVVICAL_AUTONUM,"Force Current Offset", offset, -offsetLimit, offsetLimit,U_A, comment, slot, i);
				// SPR 127081 begin
				if (enableOverRangeTest)
				{
					//*******************************************************************
					//*  For the ideal case of force current
					//*  The DAC value for +(max_current_for_the range)	===> 0x0000
					//*  The DAC value of positive one LSB				===> 0x7FFE
					//*  The DAC value for 0 							===> 0x7FFF
					//*  The DAC value of negative one LSB				===> 0x8000
					//*  The DAC value for -(max_current_for the_range)	===> 0xFFFF
					//*
					//*  The equation is derived from device driver ForceDac() of
					//*  /vobs/test_scape/Source/IDrivers/Hvvi/HvviIDriver.cpp.
					//*  The code must be updated, if the device driver changes the equation.
					//******************************************************************
					double Umax_rng    = hvvi->RangeMaximum((HVVI_RANGES) j);
					double Umax_DAC    = HvviGetRangeFullScale((HVVI_RANGES) j, HVVI_FULL_SCALE_FORCE);
					double resolution  = (Umax_DAC * 2) / ((double)0xFFFF);

					// For +(max_voltage_for_the_range)
					double set_val     = (Umax_rng - offset) * gain;
					int    count       = (int)(set_val / resolution);
					int    dac_count   = count + 32768 + 1;

					passFlag &= tester->DLog (abs(HVVICAL_AUTONUM) * ((j - HVVI_RANGE_50MA) * 2 + 21),"DAC value for range maximum", dac_count, 0, 65535, U_NULL, comment, slot, i);

					// For -(max_voltage_for_the_range)
					set_val   = (-Umax_rng - offset) * gain;
					count     = (int)(set_val / resolution);
					dac_count = count + 32768 - 1;

					passFlag &= tester->DLog (HVVICAL_AUTONUM,"DAC value for range minimum", dac_count, 0, 65535, U_NULL, comment, slot, i);
				}
				// SPR 127081 end
					
			}
		}
		hvvi->SetCurrent(slot, i, 0.0, HVVI_RANGE_50MA, bandWidth);
		hvvi->SetVClamps (slot, i, 4.0, -4.0, HVVI_RANGE_100V);
		hvvi->WaitWithSlotWrite(1000 * 1, slot);
		j = HVVI_RANGE_500MA;
		snprintf(comment,sizeof(comment),"%s", GetRangeString((HVVI_RANGES) j));

		hvvi->SetCurrent(slot, i, 0.0, HVVI_RANGE_500MA, bandWidth);
		hdwDelay(dmmDelay);
		MeterMeasureCurrent (HVVI_RANGE_500MA);//  Dummy measurement to stabilize.
		offset = MeterMeasureCurrent (HVVI_RANGE_500MA);
		offsetLimit = hvvi->RangeMaximum((HVVI_RANGES) j) * 0.2;

		// pulse               ????????
		MeterSetVoltageRange ((HVVI_RANGES) j);
		hvvi->SetCurrent(slot, i, 50e-3, (HVVI_RANGES) j, bandWidth);
		hdwDelay(dmmDelay);
		MeterMeasure ();//  Dummy measurement to stabilize.
		measuredMax = MeterMeasure ();
		hvvi->SetCurrent(slot, i, -50e-3, (HVVI_RANGES) j, bandWidth);
		hdwDelay(dmmDelay);
		MeterMeasure ();//  Dummy measurement to stabilize.
		measuredMin = MeterMeasure ();
		gain = CalculateGain (50e-3 * 2, measuredMax - measuredMin);

		hvvi->SetCurrent(slot, i, 0.0, HVVI_RANGE_500MA, bandWidth);
		hvvi->SetForceGain   (slot, i, (HVVI_RANGES)j, gain);
		hvvi->SetForceOffset (slot, i, (HVVI_RANGES)j, offset);
		if (g_sysPhx) //phx system
		{
			hvvi->SetForceGain   (slot, i, (HVVI_RANGES)j, gain,   HVVI_RAIL_NEGATIVE);
			hvvi->SetForceOffset (slot, i, (HVVI_RANGES)j, offset, HVVI_RAIL_NEGATIVE);
			hvvi->SetForceGain   (slot, i, (HVVI_RANGES)j, gain,   HVVI_RAIL_BALANCED);
			hvvi->SetForceOffset (slot, i, (HVVI_RANGES)j, offset, HVVI_RAIL_BALANCED);
			hvvi->SetForceGain   (slot, i, (HVVI_RANGES)j, gain,   HVVI_RAIL_FULL);
			hvvi->SetForceOffset (slot, i, (HVVI_RANGES)j, offset, HVVI_RAIL_FULL);
		}

		if (!enableOverRangeTest)
		{
			passFlag &= tester->DLog (HVVICAL_AUTONUM,"Force Current Gain", gain, 0.8, 1.1, U_NULL, comment, slot, i);
		}
		else
		{
			passFlag &= tester->DLog (abs(HVVICAL_AUTONUM) * ((HVVI_RANGE_500UA - HVVI_RANGE_50MA + 1) * 2 + 1),"Force Current Gain", gain, 0.8, 1.1, U_NULL, comment, slot, i);
		}
		passFlag &= tester->DLog (HVVICAL_AUTONUM,"Force Current Offset", offset, -offsetLimit, offsetLimit,U_A, comment, slot, i);
		// SPR 127081 begin
		if (enableOverRangeTest)
		{
			//*******************************************************************
			//*  For the ideal case of force current
			//*  The DAC value for +(max_current_for_the range)	===> 0x0000
			//*  The DAC value of positive one LSB				===> 0x7FFE
			//*  The DAC value for 0 							===> 0x7FFF
			//*  The DAC value of negative one LSB				===> 0x8000
			//*  The DAC value for -(max_current_for the_range)	===> 0xFFFF
			//*
			//*  The equation is derived from device driver ForceDac() of
			//*  /vobs/test_scape/Source/IDrivers/Hvvi/HvviIDriver.cpp.
			//*  The code must be updated, if the device driver changes the equation.
			//******************************************************************
			double Umax_rng    = hvvi->RangeMaximum(HVVI_RANGE_500MA);
			double Umax_DAC    = HvviGetRangeFullScale(HVVI_RANGE_500MA, HVVI_FULL_SCALE_FORCE);
			double resolution  = (Umax_DAC * 2) / ((double)0xFFFF);

			// For +(max_voltage_for_the_range)
			double set_val     = (Umax_rng - offset) * gain;
			int    count       = (int)(set_val / resolution);
			int    dac_count   = count + 32768 + 1;

			passFlag &= tester->DLog (abs(HVVICAL_AUTONUM) * ((HVVI_RANGE_500UA - HVVI_RANGE_50MA + 1) * 2 + 31),"DAC value for range maximum", dac_count, 0, 65535, U_NULL, comment, slot, i);

			// For -(max_voltage_for_the_range)
			set_val   = (-Umax_rng - offset) * gain;
			count     = (int)(set_val / resolution);
			dac_count = count + 32768 - 1;

			passFlag &= tester->DLog (HVVICAL_AUTONUM,"DAC value for range minimum", dac_count, 0, 65535, U_NULL, comment, slot, i);
		}
		// SPR 127081 end
					
		hvvi->GateOff(slot, i);
		OpenCalRelay (slot, i);
	}

	g_passFlag &= passFlag;
	return passFlag;
}

bool CalSmallForceCurrent (UINT slot)
{
	double measured, maxRange;
	char comment[512];
	double bandWidth = 20.9 KHz;

	if (g_5mAmpForceGains.find(slot) == g_5mAmpForceGains.end())
	{
		// We use the results from HVVI Calibration Force Current
		tester->DLogTestMessage(0, "First should be run HVVI Calibration Force Current test!");
		return CCV_NOT_RUN;
	}
	else if ( (g_5uAmpMeasureOffsets.find(slot) == g_5uAmpMeasureOffsets.end())
             || (g_50uAmpMeasureOffsets.find(slot) == g_50uAmpMeasureOffsets.end())
             || (g_5mAmpMeasureGains.find(slot) == g_5mAmpMeasureGains.end()))
	{
		// We use the results from HVVI Calibration Small Current Ranges Measure
		tester->DLogTestMessage(0, "First should be run HVVI Calibration Small Current Ranges Measure test!");
		return CCV_NOT_RUN;
	}

    // Originally the full range checking  was available only when the
	// FactoryTestMode was enabled. It is all time required now.
	BOOL enableOverRangeTest = TRUE;

	BOOL passFlag = TRUE;
	double offset = 0.0;
	double gain = 1.0;
	double offsetLimit;
	int measurePin;
	int channels = hvvi->ChannelCount(slot);
	tester->DLogTestTitle("Force Small Current");

   	for (int i = 1 ; i <= channels ; i++)
	{
		measurePin = (i % channels) + 1;
		hvvi->SetRelays(slot, i, HVVI_RELAY_CLOSE, HVVI_RELAY_CALIBRATION);
		hvvi->SetRelays(slot, measurePin, HVVI_RELAY_CLOSE, HVVI_RELAY_CALIBRATION);
		hvvi->WaitForPulseReady(slot, i);
		hvvi->GateOn(slot, i);
		for (int j = HVVI_RANGE_50UA ; j <= HVVI_RANGE_5UA ; j++)
		{
			maxRange = hvvi->RangeMaximum((HVVI_RANGES) j);
			if (maxRange > 500 mA)
			    maxRange = 500 mA;
			if (hvvi->IsRangeValid(slot, (HVVI_RANGES) j))
			{
				snprintf(comment,sizeof(comment),"%s", GetRangeString((HVVI_RANGES) j));
				hvvi->WaitWithSlotWrite(1000 * 1, slot);
				hvvi->SetIClamps (slot,          i, 100.0, -100.0, (HVVI_RANGES) j);
				hvvi->SetIClamps (slot, measurePin, 100.0, -100.0, (HVVI_RANGES) j);
				hvvi->SetVClamps (slot,			 i, 3.0, -3.0, HVVI_RANGE_100V);
				hvvi->SetVClamps (slot, measurePin, 3.0, -3.0, HVVI_RANGE_100V);
				hvvi->SetCurrent (slot,	         i, 0.0, (HVVI_RANGES) j, bandWidth);
				// hvvi->SetCurrent (slot, measurePin, 0.0, (HVVI_RANGES) j, bandWidth);
				hvvi->SetVoltage  (slot, measurePin, 0.0, HVVI_RANGE_10V, bandWidth);
				hvvi->GateOn(slot, i);
				hvvi->GateOn(slot, measurePin);
				hvvi->SetRelays(slot, i,		  HVVI_RELAY_CLOSE, HVVI_RELAY_CALIBRATION);
				hvvi->SetRelays(slot, measurePin, HVVI_RELAY_CLOSE, HVVI_RELAY_CALIBRATION);
				hvvi->WaitWithSlotWrite(1000 * 25, slot);     // ???

				measured = hvvi->MeasureAverageCurrent(slot, measurePin, 1000, 7e-6);
				offset = - measured;

				// Gain for ranges that cannot use the meter.
				if (j >= HVVI_RANGE_50UA)
					gain = g_5mAmpForceGains[slot].offest_gain_array[i - 1];
				// Apply meter calibration to force measure.
				if (j == HVVI_RANGE_5UA)
					offset += g_5uAmpMeasureOffsets[slot].offest_gain_array[measurePin - 1];
				if (j == HVVI_RANGE_50UA)
					offset += g_50uAmpMeasureOffsets[slot].offest_gain_array[measurePin - 1];
				offset *= g_5mAmpMeasureGains[slot].offest_gain_array[measurePin - 1];

				hvvi->SetCurrent(slot, i, 0.0, (HVVI_RANGES) j, bandWidth);
				hvvi->SetForceGain   (slot, i, (HVVI_RANGES)j, gain);
				hvvi->SetForceOffset (slot, i, (HVVI_RANGES)j, offset);
				if (g_sysPhx) //phx system
				{
					hvvi->SetForceGain   (slot, i, (HVVI_RANGES)j, gain,   HVVI_RAIL_NEGATIVE);
					hvvi->SetForceOffset (slot, i, (HVVI_RANGES)j, offset, HVVI_RAIL_NEGATIVE);
					hvvi->SetForceGain   (slot, i, (HVVI_RANGES)j, gain,   HVVI_RAIL_BALANCED);
					hvvi->SetForceOffset (slot, i, (HVVI_RANGES)j, offset, HVVI_RAIL_BALANCED);
					hvvi->SetForceGain   (slot, i, (HVVI_RANGES)j, gain,   HVVI_RAIL_FULL);
					hvvi->SetForceOffset (slot, i, (HVVI_RANGES)j, offset, HVVI_RAIL_FULL);
				}

				offsetLimit = hvvi->RangeMaximum((HVVI_RANGES) j) * 0.2;
				if (!enableOverRangeTest)
				{
					passFlag &= tester->DLog ((j == HVVI_RANGE_50UA) ? abs(HVVICAL_AUTONUM) : HVVICAL_AUTONUM,"Force Current Gain", gain, 0.8, 1.1, U_NULL, comment, slot, i);
				}
				else
				{
					passFlag &= tester->DLog (abs(HVVICAL_AUTONUM) * ((j - HVVI_RANGE_50UA) * 2 + 1),"Force Current Gain", gain, 0.8, 1.1, U_NULL, comment, slot, i);
				}
				passFlag &= tester->DLog (HVVICAL_AUTONUM,"Force Current Offset", offset, -offsetLimit, offsetLimit,U_A, comment, slot, i);

				// SPR 127081 begin
				if (enableOverRangeTest)
				{
					//*******************************************************************
					//*  For the ideal case of force current
					//*  The DAC value for +(max_current_for_the range)	===> 0x0000
					//*  The DAC value of positive one LSB				===> 0x7FFE
					//*  The DAC value for 0 							===> 0x7FFF
					//*  The DAC value of negative one LSB				===> 0x8000
					//*  The DAC value for -(max_current_for the_range)	===> 0xFFFF
					//*
					//*  The equation is derived from device driver ForceDac() of
					//*  /vobs/test_scape/Source/IDrivers/Hvvi/HvviIDriver.cpp.
					//*  The code must be updated, if the device driver changes the equation.
					//******************************************************************
					double Umax_rng    = hvvi->RangeMaximum((HVVI_RANGES) j);
					double Umax_DAC    = HvviGetRangeFullScale((HVVI_RANGES) j, HVVI_FULL_SCALE_FORCE);
					double resolution  = (Umax_DAC * 2) / ((double)0xFFFF);

					// For +(max_voltage_for_the_range)
					double set_val     = (Umax_rng - offset) * gain;
					int    count       = (int)(set_val / resolution);
					int    dac_count   = count + 32768 + 1;

					passFlag &= tester->DLog (abs(HVVICAL_AUTONUM) * ((j - HVVI_RANGE_50UA) * 2 + 21),"DAC value for range maximum", dac_count, 0, 65535, U_NULL, comment, slot, i);

					// For -(max_voltage_for_the_range)
					set_val   = (-Umax_rng - offset) * gain;
					count     = (int)(set_val / resolution);
					dac_count = count + 32768 - 1;

					passFlag &= tester->DLog (HVVICAL_AUTONUM,"DAC value for range minimum", dac_count, 0, 65535, U_NULL, comment, slot, i);
				}
				// SPR 127081 end
					
			}
		}
		// hvvi->GateOff(slot, i);
		hvvi->SetRelays(slot, i,          HVVI_RELAY_OPEN, HVVI_RELAY_CALIBRATION);
		hvvi->SetRelays(slot, measurePin, HVVI_RELAY_OPEN, HVVI_RELAY_CALIBRATION);
		hvvi->WaitWithSlotWrite(800, slot);
		hvvi->GateOff(slot, i);
		hvvi->GateOff(slot, measurePin);
	}

	g_passFlag &= passFlag;
	return passFlag;
}

