/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 *
 *  12 May 2011 Armen Kharachtryan
 *  Restored resolution parameter to all DVM setups.
 *  Moved DVM setups to outside the loops, to avoid hot-switching of ranges.
 *  Fixed "missing delay before DVM measurement" bug using 10mS as default
 * 
 *  18-May-11 armkhach      SPR 135354
 *                          Store slot stecific test result values into
 *                          map to use it in other test's
*/

#include "TestExecApi.h"
#include "HcoviCalibration.h"
#include "DcvMeter.h"          // For g_dcv_meter->
#include <Multipliers.h>       // For mA, uA, etc.  Should be last #include
#include <map>

#define AVERAGE_MEASURE_TIME    1.0/600.0    // a line cycle. (actually only 1/10th line cycle)

static std::map< UINT /* slot */, OFFEST_GAIN_ARRAY > g_5mAmpForceGains;
extern std::map< UINT /* slot */, OFFEST_GAIN_ARRAY > g_5uAmpMeasureOffsets;
extern std::map< UINT /* slot */, OFFEST_GAIN_ARRAY > g_50uAmpMeasureOffsets;

CCV_STATE CalForceCurrent (UINT slot)
{
	double measuredMax, measuredMin;
    double maxRange;
	char comment[512];
    
    // Originally the full range checking  was available only when the
	// FactoryTestMode was enabled. It is all time required now.
	BOOL enableOverRangeTest = TRUE;

	BOOL passFlag = TRUE;
    double offset = 0.0;
    double gain = 1.0;
	double offsetLimit;
    int channels = hcovi->ChannelCount(slot);
	int j;

    tester->DLogTestTitle("HCOVI Calibration Force Current");

   	for (int i = 1 ; i <= channels ; i++)
    {
		ConnectICalRelayToMeter (slot, i);
		hcovi->ConnectLocalGroundSense (slot, HCOVI_RELAY_CLOSE); 
        hcovi->SetCompensation(slot, i, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_10US);
		hcovi->GateOn(slot, i);
		for ( j = HCOVI_RANGE_50MA ; j <= HCOVI_RANGE_500UA ; j++)
//		for ( j = HCOVI_RANGE_5MA ; j <= HCOVI_RANGE_500UA ; j++)
		{

if (j == HCOVI_RANGE_50MA)
{
	hcovi->SetCompensation(slot, i, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_10US);
} else {
	hcovi->SetCompensation(slot, i, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_50US);
}

			maxRange = hcovi->RangeMaximum((HCOVI_RANGES) j);
			if (hcovi->IsRangeValid(slot, (HCOVI_RANGES) j))
        	{
                Set_Meter_Config_HCOVI((HCOVI_RANGES) j);
                sprintf(comment,"%s", GetRangeString((HCOVI_RANGES) j));
    	        hcovi->SetCurrent (slot, i, 0.0, 1.6, -1.6, (HCOVI_RANGES) j);
                hcovi->WaitmSec(10); // Settling time for SetCurrent
                g_dcv_meter->make_meter_measurement(offset);
    
        	    hcovi->SetCurrent(slot, i, maxRange, 1.6, -1.6, (HCOVI_RANGES) j);
                hcovi->WaitmSec(10);
                g_dcv_meter->make_meter_measurement(measuredMax);
        	    hcovi->SetCurrent(slot, i, -maxRange, 1.6, -1.6, (HCOVI_RANGES) j);
                hcovi->WaitmSec(10);
                g_dcv_meter->make_meter_measurement(measuredMin);
                gain = CalculateGain (maxRange * 2, measuredMax - measuredMin);
                // Gain for ranges that cannot use the meter.
    			if (j == HCOVI_RANGE_5MA)
    				g_5mAmpForceGains[slot].offest_gain_array[i - 1] = gain;
    
        	    hcovi->SetCurrent(slot, i, 0.0, 1.6, -1.6, (HCOVI_RANGES) j);
                hcovi->SetForceGain   (slot, i, (HCOVI_RANGES)j, gain);
    	        hcovi->SetForceOffset (slot, i, (HCOVI_RANGES)j, offset);
                offsetLimit = hcovi->RangeMaximum((HCOVI_RANGES) j) * 0.2;
				if (!enableOverRangeTest)
				{
					passFlag &= tester->DLog (j==HCOVI_RANGE_50MA ? abs(HCOVICAL_AUTONUM) : HCOVICAL_AUTONUM,"Force Current Gain", gain, 0.8, 1.1,U_A, comment, slot, i);
				}
				else
				{
					passFlag &= tester->DLog (abs(HCOVICAL_AUTONUM) * ((j - HCOVI_RANGE_50MA) * 2 + 1),"Force Current Gain", gain, 0.8, 1.1,U_A, comment, slot, i);
				}
				passFlag &= tester->DLog (HCOVICAL_AUTONUM,"Force Current Offset", offset, -offsetLimit, offsetLimit,U_A, comment, slot, i);

				// SPR 127081 begin
				if (enableOverRangeTest)
				{
					//*******************************************************************
					//*  For the ideal case of force current
					//*  The DAC value for +(max_current_for_the range)	===> 0xFFFF
					//*  The DAC value of positive one LSB				===> 0x8001
					//*  The DAC value for 0 							===> 0x8000
					//*  The DAC value of negative one LSB				===> 0x7FFF
					//*  The DAC value for -(max_current_for the_range)	===> 0x0000
					//*
					//*  The equation is derived from device driver ForceDac() of
					//*  /vobs/test_scape/Source/IDrivers/Hvvi/HcoviIDriver.cpp.
					//*  The code must be updated, if the device driver changes the equation.
					//******************************************************************
					double Umax_rng    = hcovi->RangeMaximum((HCOVI_RANGES) j);
					double resolution  = (Umax_rng * 2) / ((double)0xFFFF);  

					// For +(max_voltage_for_the_range)
					double set_val     = (Umax_rng - offset) * gain;
					int    count       = (int)(set_val / resolution);
					int    dac_count   = count + 32768;

					passFlag &= tester->DLog (abs(HCOVICAL_AUTONUM) * ((j - HCOVI_RANGE_50MA) * 2 + 11),"DAC value for range maximum", dac_count, 0, 65535, U_NULL, GetRangeString((HCOVI_RANGES) j), slot, i);

					// For -(min_voltage_for_the_range)
					set_val   = (-Umax_rng - offset) * gain;
					count     = (int)(set_val / resolution);
					dac_count = count + 32768;

					passFlag &= tester->DLog (HCOVICAL_AUTONUM,"DAC value for range minimum", dac_count, 0, 65535, U_NULL, GetRangeString((HCOVI_RANGES) j), slot, i);
				}
				// SPR 127081 end
					
    		}
		}
		hcovi->SetCurrent (slot, i, 0.0, 1.6, -1.6, HCOVI_RANGE_50MA);
		WaitmSec(1);
		j = HCOVI_RANGE_1A;
		sprintf(comment,"%s", GetRangeString((HCOVI_RANGES) j));
		Set_Meter_Config_HCOVI((HCOVI_RANGES) j);

hcovi->SetCompensation(slot, i, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_10US);		
		hcovi->SetCurrent(slot, i, 0.0, 1.6, -1.6, HCOVI_RANGE_1A);
		hcovi->WaitmSec(10);
		g_dcv_meter->make_meter_measurement(offset);
		offsetLimit = hcovi->RangeMaximum((HCOVI_RANGES) j) * 0.2;

		hcovi->SetCurrent(slot, i, 50e-3, 1.6, -1.6, (HCOVI_RANGES) j);
		hcovi->WaitmSec(10);
		g_dcv_meter->make_meter_measurement(measuredMax);
		hcovi->SetCurrent(slot, i, -50e-3, 1.6, -1.6, (HCOVI_RANGES) j);
		hcovi->WaitmSec(10);
		g_dcv_meter->make_meter_measurement(measuredMin);
		gain = CalculateGain (50e-3 * 2, measuredMax - measuredMin);

		hcovi->SetCurrent(slot, i, 0.0, 1.6, -1.6, HCOVI_RANGE_1A);
		hcovi->SetForceGain   (slot, i, (HCOVI_RANGES)j, gain);
		hcovi->SetForceOffset (slot, i, (HCOVI_RANGES)j, offset);
		if (!enableOverRangeTest)
		{
			passFlag &= tester->DLog (HCOVICAL_AUTONUM,"Force Current Gain", gain, 0.8, 1.1,U_A, comment, slot, i);
		}
		else
		{
			passFlag &= tester->DLog (abs(HCOVICAL_AUTONUM) * 7,"Force Current Gain", gain, 0.8, 1.1,U_A, comment, slot, i);
		}
		passFlag &= tester->DLog (HCOVICAL_AUTONUM,"Force Current Offset", offset, -offsetLimit, offsetLimit,U_A, comment, slot, i);

		// SPR 127081 begin
		if (enableOverRangeTest)
		{			
			//*******************************************************************
			//*  For the ideal case of force current
			//*  The DAC value for +(max_current_for_the range)	===> 0xFFFF
			//*  The DAC value of positive one LSB				===> 0x8001
			//*  The DAC value for 0 							===> 0x8000
			//*  The DAC value of negative one LSB				===> 0x7FFF
			//*  The DAC value for -(max_current_for the_range)	===> 0x0000
			//*
			//*  The equation is derived from device driver ForceDac() of
			//*  /vobs/test_scape/Source/IDrivers/Hvvi/HcoviIDriver.cpp.
			//*  The code must be updated, if the device driver changes the equation.
			//******************************************************************
			double Umax_rng    = hcovi->RangeMaximum((HCOVI_RANGES) j);
			double resolution  = (Umax_rng * 2) / ((double)0xFFFF);  

			// For +(max_voltage_for_the_range)
			double set_val     = (Umax_rng - offset) * gain;
			int    count       = (int)(set_val / resolution);
			int    dac_count   = count + 32768;

			passFlag &= tester->DLog (abs(HCOVICAL_AUTONUM) * 17,"DAC value for range maximum", dac_count, 0, 65535, U_NULL, GetRangeString((HCOVI_RANGES) j), slot, i);

			// For -(min_voltage_for_the_range)
			set_val   = (-Umax_rng - offset) * gain;
			count     = (int)(set_val / resolution);
			dac_count = count + 32768;

			passFlag &= tester->DLog (HCOVICAL_AUTONUM,"DAC value for range minimum", dac_count, 0, 65535, U_NULL, GetRangeString((HCOVI_RANGES) j), slot, i);
		}
		// SPR 127081 end
	
		hcovi->SetForceGain   (slot, i, (HCOVI_RANGES)j, gain);
		hcovi->SetForceOffset (slot, i, (HCOVI_RANGES)j, offset);
		hcovi->GateOff(slot, i);
        OpenCalRelay (slot, i);
    }
		
	if (! passFlag)
		TraceMessage("Calibration of Force I failed.");

	g_passFlag &= passFlag;
	return passFlag ? CCV_PASSED : CCV_FAILED;
}

CCV_STATE CalSmallForceCurrent (UINT slot)
{
	if (g_5mAmpForceGains.find(slot) == g_5mAmpForceGains.end())
	{
		// We use the results from HCOVI Calibration Force Current
		tester->DLogTestMessage(0, "First should be run HCOVI Calibration Force Current test!");
		return CCV_NOT_RUN;
	}
	else if ( (g_5uAmpMeasureOffsets.find(slot) == g_5uAmpMeasureOffsets.end())
             || (g_50uAmpMeasureOffsets.find(slot) == g_50uAmpMeasureOffsets.end()))
	{
		// We use the results from HCOVI Calibration Small Current Ranges Measure
		tester->DLogTestMessage(0, "First should be run HCOVI Calibration Small Current Ranges Measure test!");
		return CCV_NOT_RUN;
	}

    double measured, maxRange;
	char comment[512];
    
    // Originally the full range checking  was available only when the
	// FactoryTestMode was enabled. It is all time required now.
	BOOL enableOverRangeTest = TRUE;

	BOOL passFlag = TRUE;
    double offset = 0.0;
    double gain = 1.0;
	double offsetLimit;
	int measurePin;
    int channels = hcovi->ChannelCount(slot);

    tester->DLogTestTitle("HCOVI Calibration Force Small Current Ranges");

    for (int i = 1 ; i <= channels ; i++)
    {
        measurePin = (i % channels) + 1;
        hcovi->SetCompensation(slot, i, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_50US);
        hcovi->SetRelays(slot, i,		   HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
        hcovi->SetRelays(slot, measurePin, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
		hcovi->GateOn(slot, i);
		for (int j = HCOVI_RANGE_50UA ; j <= HCOVI_RANGE_5UA ; j++)
		{
			maxRange = hcovi->RangeMaximum((HCOVI_RANGES) j);
	    	if (maxRange > 500 mA)
			    maxRange = 500 mA;
			if (hcovi->IsRangeValid(slot, (HCOVI_RANGES) j))
        	{
                sprintf(comment,"%s", GetRangeString((HCOVI_RANGES) j));
    			WaitmSec(1);
    	        hcovi->SetCurrent (slot,	      i, 0.0, 1.6, -1.6, (HCOVI_RANGES) j);
				hcovi->SetVoltage (slot, measurePin, 0.0, maxRange, -maxRange, (HCOVI_RANGES) j, HCOVI_RANGE_8V);
				hcovi->GateOn(slot, i);
				hcovi->GateOn(slot, measurePin);
				hcovi->SetRelays(slot, i,		   HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
				hcovi->SetRelays(slot, measurePin, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);

				WaitmSec(25); // ???
				measured = hcovi->MeasureAverageCurrent(slot, measurePin, 1000, 7e-6);
				offset = - measured;
				// Gain for ranges that cannot use the meter.
				if (j >= HCOVI_RANGE_50UA)
					gain = g_5mAmpForceGains[slot].offest_gain_array[i - 1];
				// Apply meter calibration to force measure.
				if (j == HCOVI_RANGE_5UA)
					offset += g_5uAmpMeasureOffsets[slot].offest_gain_array[measurePin - 1];
				if (j == HCOVI_RANGE_50UA)
					offset += g_50uAmpMeasureOffsets[slot].offest_gain_array[measurePin - 1];
				offset = offset * 1.064;

				hcovi->SetCurrent(slot, i, 0.0, 1.6, -1.6, (HCOVI_RANGES) j);
				hcovi->SetForceGain   (slot, i, (HCOVI_RANGES)j, gain);
				hcovi->SetForceOffset (slot, i, (HCOVI_RANGES)j, offset);
				offsetLimit = hcovi->RangeMaximum((HCOVI_RANGES) j) * 0.2;
				if (!enableOverRangeTest)
				{
					passFlag &= tester->DLog (j==HCOVI_RANGE_50UA ? abs(HCOVICAL_AUTONUM) : HCOVICAL_AUTONUM,"Force Current Gain", gain, 0.8, 1.1,U_A, comment, slot, i);
				}
				else
				{
					passFlag &= tester->DLog (abs(HCOVICAL_AUTONUM) * ((j - HCOVI_RANGE_50UA) * 2 + 1),"Force Current Gain", gain, 0.8, 1.1,U_A, comment, slot, i);
				}
				passFlag &= tester->DLog (HCOVICAL_AUTONUM,"Force Current Offset", offset, -offsetLimit, offsetLimit,U_A, comment, slot, i);

				// SPR 127081 begin
				if (enableOverRangeTest)
				{
					//*******************************************************************
					//*  For the ideal case of force current
					//*  The DAC value for +(max_current_for_the range)	===> 0xFFFF
					//*  The DAC value of positive one LSB				===> 0x8001
					//*  The DAC value for 0 							===> 0x8000
					//*  The DAC value of negative one LSB				===> 0x7FFF
					//*  The DAC value for -(max_current_for the_range)	===> 0x0000
					//*
					//*  The equation is derived from device driver ForceDac() of
					//*  /vobs/test_scape/Source/IDrivers/Hvvi/HcoviIDriver.cpp.
					//*  The code must be updated, if the device driver changes the equation.
					//******************************************************************
					double Umax_rng    = hcovi->RangeMaximum((HCOVI_RANGES) j);
					double resolution  = (Umax_rng * 2) / ((double)0xFFFF);  

					// For +(max_voltage_for_the_range)
					double set_val     = (Umax_rng - offset) * gain;
					int    count       = (int)(set_val / resolution);
					int    dac_count   = count + 32768;

					passFlag &= tester->DLog (abs(HCOVICAL_AUTONUM) * ((j - HCOVI_RANGE_50UA) * 2 + 11),"DAC value for range maximum", dac_count, 0, 65535, U_NULL, GetRangeString((HCOVI_RANGES) j), slot, i);

					// For -(min_voltage_for_the_range)
					set_val   = (-Umax_rng - offset) * gain;
					count     = (int)(set_val / resolution);
					dac_count = count + 32768;

					passFlag &= tester->DLog (HCOVICAL_AUTONUM,"DAC value for range minimum", dac_count, 0, 65535, U_NULL, GetRangeString((HCOVI_RANGES) j), slot, i);
				}
				// SPR 127081 end
					
    		}
		}
        hcovi->SetRelays(slot, i,          HCOVI_RELAY_OPEN, HCOVI_RELAY_CALIBRATION);
        hcovi->SetRelays(slot, measurePin, HCOVI_RELAY_OPEN, HCOVI_RELAY_CALIBRATION);
		hcovi->WaituSec(800);
		hcovi->GateOff(slot, i);
		hcovi->GateOff(slot, measurePin);
    }
		
	if (! passFlag)
		TraceMessage("Small Calibration of Force I failed.");

	g_passFlag &= passFlag;
	return passFlag ? CCV_PASSED : CCV_FAILED;
}

