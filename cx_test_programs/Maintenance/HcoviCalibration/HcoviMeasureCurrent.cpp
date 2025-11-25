/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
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

static std::map< UINT /* slot */, OFFEST_GAIN_ARRAY > g_5mAmpMeasureGains;
       std::map< UINT /* slot */, OFFEST_GAIN_ARRAY > g_5uAmpMeasureOffsets;
       std::map< UINT /* slot */, OFFEST_GAIN_ARRAY > g_50uAmpMeasureOffsets;

CCV_STATE CalMeasureCurrent (UINT slot)
{
	double measured1, measured2;
	double meterMeasured1, meterMeasured2;
	char comment[512];
	int averageSet = 250; // was 15 1000
	double period = 7e-6;

    // Originally the full range checking  was available only when the
	// FactoryTestMode was enabled. It is all time required now.
	BOOL enableOverRangeTest = TRUE;

	BOOL passFlag = TRUE;
    double offset = 0.0;
    double gain = 1.0;
	double offsetLimit;
    int channels = hcovi->ChannelCount(slot);
	int j;

    tester->DLogTestTitle("HCOVI Calibration Measure Current");

   	for (int i = 1 ; i <= channels ; i++)
	{
        ConnectICalRelayToMeter (slot, i);
		hcovi->ConnectLocalGroundSense (slot, HCOVI_RELAY_CLOSE); 
        hcovi->SetCompensation(slot, i, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_10US);
		hcovi->GateOn(slot, i);
		for ( j = HCOVI_RANGE_50MA ; j <= HCOVI_RANGE_500UA ; j++)
		{
if (j == HCOVI_RANGE_50MA)
{
	hcovi->SetCompensation(slot, i, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_10US);
} else {
	hcovi->SetCompensation(slot, i, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_50US);
}

			if (hcovi->IsRangeValid(slot, (HCOVI_RANGES) j))
            { 
                Set_Meter_Config_HCOVI((HCOVI_RANGES) j);
                sprintf(comment,"%s", GetRangeString((HCOVI_RANGES) j));
                double maxRange = hcovi->RangeMaximum((HCOVI_RANGES) j);
                hcovi->SetCurrent(slot, i, 0.0, 1.6, -1.6, (HCOVI_RANGES) j);
                hcovi->SetMeasure(slot, i, HCOVI_MODE_CURRENT, (HCOVI_RANGES) j);

				if (j == HCOVI_RANGE_500UA)
					hcovi->SetCurrent(slot, i, 0.0, 1.6, -1.6, (HCOVI_RANGES) j);
				WaitmSec(10);
				// maxRange -= (maxRange / 10);  // was 10 ?????
				maxRange *= 0.85;

                g_dcv_meter->make_meter_measurement(meterMeasured1);
    			measured1 = hcovi->MeasureAverageCurrent(slot, i, averageSet, period);// was min * 10
    	        offset = measured1 - (meterMeasured1 / 1.064 );

	// for debug
				double	HPoffset;
				double offset2;
				double offset_after_cal;
				int debug_log = 0;
				if ( debug_log ) 
				{
					HPoffset = meterMeasured1;
					measured2 = hcovi->MeasureAverageCurrent(slot, i, averageSet, period);
					offset_after_cal = measured2 - offset;
					OpenCalRelay (slot, i);
					WaitmSec(1);	
					hcovi->SetVoltage  (slot, i, 0.0, 1.0 mA, -1.0 mA, HCOVI_RANGE_5MA, HCOVI_RANGE_8V);
					offset2 = hcovi->MeasureAverageCurrent(slot, i, averageSet, period);

					hcovi->SetCurrent(slot, i, 0.0, 1.6, -1.6, (HCOVI_RANGES) j);
					ConnectICalRelayToMeter (slot, i);
					hcovi->ConnectLocalGroundSense (slot, HCOVI_RELAY_CLOSE); 
					WaitmSec(1);
				} // if debug_log 

                hcovi->SetCurrent(slot, i, maxRange, 1.6, -1.6, (HCOVI_RANGES) j);
				if (j == HCOVI_RANGE_500UA)
					hcovi->SetCurrent(slot, i, maxRange, 1.6, -1.6, (HCOVI_RANGES) j);
				WaitmSec(10);
                g_dcv_meter->make_meter_measurement(meterMeasured1);
    			measured1 = hcovi->MeasureAverageCurrent(slot, i, averageSet, period);

                hcovi->SetCurrent(slot, i, -maxRange, 1.6, -1.6, (HCOVI_RANGES) j);
				if (j == HCOVI_RANGE_500UA)
					hcovi->SetCurrent(slot, i, -maxRange, 1.6, -1.6, (HCOVI_RANGES) j);
				WaitmSec(10);
                g_dcv_meter->make_meter_measurement(meterMeasured2);
    			measured2 = hcovi->MeasureAverageCurrent(slot, i, averageSet, period);
                gain = CalculateGain (meterMeasured1 - meterMeasured2, measured1 - measured2);

                // Gain for ranges that cannot use the meter.
    			if (j == HCOVI_RANGE_5MA)
    				g_5mAmpMeasureGains[slot].offest_gain_array[i - 1] = gain;
    
    	        hcovi->SetCurrent(slot, i, 0.0, 1.6, -1.6, (HCOVI_RANGES) j);
            	hcovi->SetMeasureGain  (slot, i, (HCOVI_RANGES)j, gain);
                hcovi->SetMeasureOffset(slot, i, (HCOVI_RANGES)j, offset);
                offsetLimit = hcovi->RangeMaximum((HCOVI_RANGES) j) * 0.2;
				if (!enableOverRangeTest)
				{
					passFlag &= tester->DLog (j==HCOVI_RANGE_50MA ? abs(HCOVICAL_AUTONUM):HCOVICAL_AUTONUM,"Measure Current Gain", gain, 0.9, 1.2,U_A, comment, slot, i);
				}
				else
				{
					passFlag &= tester->DLog (abs(HCOVICAL_AUTONUM) * ((j - HCOVI_RANGE_50MA) * 2 + 1),"Measure Current Gain", gain, 0.9, 1.2,U_A, comment, slot, i);
				}
				passFlag &= tester->DLog (HCOVICAL_AUTONUM,"Measure Current Offset", offset, -offsetLimit, offsetLimit,U_mA, comment, slot, i);

				// SPR 127081 begin
				if (enableOverRangeTest)
				{
					//*******************************************************************
					//*  For the ideal case of measure current
					//*  The ADC value for +(max_current_for_the range)	===> 0x8000
					//*  The ADC value of positive one LSB				===> 0xFFFF
					//*  The ADC value for 0 							===> 0x0000
					//*  The ADC value of negative one LSB				===> 0x0001
					//*  The ADC value for -(max_current_for the_range)	===> 0x7FFF
					//*
					//*  The equation is derived from device driver ScaleCurrentFifoValue() of
					//*  /vobs/test_scape/Source/IDrivers/Hvvi/HcoviIDriver.cpp.
					//*  The code must be updated, if the device driver changes the equation.
					//******************************************************************
					double umax_rng   = hcovi->RangeMaximum((HCOVI_RANGES) j);
					double resolution = (umax_rng * 2) / ((double)0xFFFF);  
					// For +(max_current_for_the_range)
					double set_val    = (umax_rng / gain)  + offset;
					int    count      = (int)(set_val / resolution);
					int    dac_count  = 32768 + count;
					passFlag &= tester->DLog (abs(HCOVICAL_AUTONUM) * ((j - HCOVI_RANGE_50MA) * 2 + 11),"ADC value for range maximum", dac_count, 1, 65534, U_NULL, GetRangeString((HCOVI_RANGES) j), slot, i);

					// For -(max_current_for_the_range)
					set_val   = (-umax_rng / gain)  + offset;
					count     = (int)(set_val / resolution);
					dac_count = 32768 + count;

					passFlag &= tester->DLog (HCOVICAL_AUTONUM,"ADC value for range minimum", dac_count, 1, 65534, U_NULL, GetRangeString((HCOVI_RANGES) j), slot, i);
				}
				// SPR 127081 end


		// for debug
				if ( debug_log ) 
				{
				 passFlag &= tester->DLog (0,"HP Offset", HPoffset, -offsetLimit, offsetLimit,U_mA, comment, slot, i);
				 passFlag &= tester->DLog (0,"Offset2", offset2, -offsetLimit, offsetLimit,U_mA, comment, slot, i);
				 tester->DLog (0,"Offset after Cal",offset_after_cal, -offsetLimit, offsetLimit,U_mA, comment, slot, i);
				} // if debug_log

			}
		}

		hcovi->SetCurrent(slot, i, 0.0, 1.6, -1.6, (HCOVI_RANGES) j);
		WaitmSec(1);
		j = HCOVI_RANGE_1A;
		sprintf(comment,"%s", GetRangeString((HCOVI_RANGES) j));
hcovi->SetCompensation(slot, i, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_10US);
		Set_Meter_Config_HCOVI((HCOVI_RANGES) j);

		hcovi->SetCurrent(slot, i, 0.0, 1.6, -1.6, (HCOVI_RANGES) j);
        hcovi->SetMeasure(slot, i, HCOVI_MODE_CURRENT, (HCOVI_RANGES) j);
		hcovi->WaitmSec(10);
		g_dcv_meter->make_meter_measurement(meterMeasured1);
    	measured1 = hcovi->MeasureAverageCurrent(slot, i, averageSet, SAMPLE_PERIOD_MINIMUM * 10);
		offset = measured1 - (meterMeasured1 / 1.064);
			
		hcovi->SetCurrent(slot, i, 50e-3, 1.6, -1.6, (HCOVI_RANGES) j);
		hcovi->WaitmSec(10);
		g_dcv_meter->make_meter_measurement(meterMeasured1);
		measured1 = hcovi->MeasureAverageCurrent(slot, i, averageSet, SAMPLE_PERIOD_MINIMUM * 10);
    
		hcovi->SetCurrent(slot, i, -50e-3, 1.6, -1.6, (HCOVI_RANGES) j);
		hcovi->WaitmSec(10);
		g_dcv_meter->make_meter_measurement(meterMeasured2);
		measured2 = hcovi->MeasureAverageCurrent(slot, i, averageSet, SAMPLE_PERIOD_MINIMUM * 10);
		gain = CalculateGain (meterMeasured1 - meterMeasured2, measured1 - measured2);

		hcovi->SetCurrent(slot, i, 0.0, 1.6, -1.6, (HCOVI_RANGES) j);
		hcovi->SetMeasureGain  (slot, i, (HCOVI_RANGES)j, gain);
		hcovi->SetMeasureOffset(slot, i, (HCOVI_RANGES)j, offset);
		offsetLimit = hcovi->RangeMaximum((HCOVI_RANGES) j) * 0.2;
		passFlag &= tester->DLog (abs(HCOVICAL_AUTONUM)*7,"Measure Current Gain", gain, 0.9, 1.2,U_A, comment, slot, i);
		passFlag &= tester->DLog (HCOVICAL_AUTONUM,"Measure Current Offset", offset, -offsetLimit, offsetLimit,U_A, comment, slot, i);

  		// SPR 127081 begin
		if (enableOverRangeTest)
		{
			//*******************************************************************
			//*  For the ideal case of measure current
			//*  The ADC value for +(max_current_for_the range)	===> 0x8000
			//*  The ADC value of positive one LSB				===> 0xFFFF
			//*  The ADC value for 0 							===> 0x0000
			//*  The ADC value of negative one LSB				===> 0x0001
			//*  The ADC value for -(max_current_for the_range)	===> 0x7FFF
			//*
			//*  The equation is derived from device driver ScaleCurrentFifoValue() of
			//*  /vobs/test_scape/Source/IDrivers/Hvvi/HcoviIDriver.cpp.
			//*  The code must be updated, if the device driver changes the equation.
			//******************************************************************
			double umax_rng   = hcovi->RangeMaximum((HCOVI_RANGES) j);
			double resolution = (umax_rng * 2) / ((double)0xFFFF);  
			// For +(max_current_for_the_range)
			double set_val    = (umax_rng / gain)  + offset;
			int    count      = (int)(set_val / resolution);
			int    dac_count  = 32768 + count;
			passFlag &= tester->DLog (abs(HCOVICAL_AUTONUM) * 17,"ADC value for range maximum", dac_count, 1, 65534, U_NULL, GetRangeString((HCOVI_RANGES) j), slot, i);

			// For -(max_current_for_the_range)
			set_val   = (-umax_rng / gain)  + offset;
			count     = (int)(set_val / resolution);
			dac_count = 32768 + count;

			passFlag &= tester->DLog (HCOVICAL_AUTONUM,"ADC value for range minimum", dac_count, 1, 65534, U_NULL, GetRangeString((HCOVI_RANGES) j), slot, i);
		}
		// SPR 127081 end


		hcovi->SetCurrent(slot, i, 0.0, 1.6, -1.6, HCOVI_RANGE_500UA);

		hcovi->GateOff(slot, i);
		OpenCalRelay (slot, i);
    }

	if (! passFlag)
		TraceMessage("Calibration of Measure I failed.");

	g_passFlag &= passFlag;
	return passFlag ? CCV_PASSED : CCV_FAILED;
}

CCV_STATE CalSmallMeasureCurrent (UINT slot)
{
	if (g_5mAmpMeasureGains.find(slot) == g_5mAmpMeasureGains.end())
	{
		// We use the results from HCOVI Calibration Measure Current test
		tester->DLogTestMessage(0,"First should be run HCOVI Calibration Measure Current test!");
		return CCV_NOT_RUN;
	}

	char comment[512];
	int averageSet = 100; // was 15

    // Originally the full range checking  was available only when the
	// FactoryTestMode was enabled. It is all time required now.
	BOOL enableOverRangeTest = TRUE;

	BOOL passFlag = TRUE;
    double offset = 0.0;
    double gain = 1.0;
	double offsetLimit;
    int channels = hcovi->ChannelCount(slot);

    tester->DLogTestTitle("HCOVI Calibration Small Current Ranges Measure");

	hcovi->ConnectLocalGroundSense (slot, HCOVI_RELAY_CLOSE);

   	for (int i = 1 ; i <= channels ; i++)
	{
        hcovi->SetCompensation(slot, i, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_50US);
		hcovi->GateOn(slot, i);
		for (int j = HCOVI_RANGE_50UA ; j <= HCOVI_RANGE_5UA ; j++)
		{
			if (hcovi->IsRangeValid(slot, (HCOVI_RANGES) j))
            { 
                sprintf(comment,"%s", GetRangeString((HCOVI_RANGES) j));
                double maxRange = hcovi->RangeMaximum((HCOVI_RANGES) j);
                // hcovi->SetCurrent(slot, i, 0.0, 1.6, -1.6, (HCOVI_RANGES) j);
                // SPR109989   force zero volts insted of zero current   Bob Smith June 26, 2007
                hcovi->SetVoltage(slot, i, 0.0, maxRange, -maxRange, (HCOVI_RANGES) j, HCOVI_RANGE_AUTO);

                hcovi->SetMeasure(slot, i, HCOVI_MODE_CURRENT, (HCOVI_RANGES) j);

				maxRange -= (maxRange / 10);
            	WaitmSec(20);
    			offset = hcovi->MeasureAverageCurrent(slot, i, averageSet, SAMPLE_PERIOD_MINIMUM * 10);
    	
                // Gain for ranges that cannot use the meter.
                if (j >= HCOVI_RANGE_50UA)
                    gain = g_5mAmpMeasureGains[slot].offest_gain_array[i - 1];
                // Stash offsets for Force cal.
    			if (j == HCOVI_RANGE_5UA)
                    g_5uAmpMeasureOffsets[slot].offest_gain_array[i - 1] = offset;
                if (j == HCOVI_RANGE_50UA)
                    g_50uAmpMeasureOffsets[slot].offest_gain_array[i - 1] = offset;
    
    	        hcovi->SetCurrent(slot, i, 0.0, 1.6, -1.6, (HCOVI_RANGES) j);
            	hcovi->SetMeasureGain  (slot, i, (HCOVI_RANGES)j, gain);
                hcovi->SetMeasureOffset(slot, i, (HCOVI_RANGES)j, offset);
                offsetLimit = hcovi->RangeMaximum((HCOVI_RANGES) j) * 0.2;
				if (!enableOverRangeTest)
				{
					passFlag &= tester->DLog (j==HCOVI_RANGE_50UA ? abs(HCOVICAL_AUTONUM): HCOVICAL_AUTONUM,"Measure Current Gain", gain, 0.9, 1.2,U_A, comment, slot, i);
				}
				else
				{
					passFlag &= tester->DLog (abs(HCOVICAL_AUTONUM) * ((j - HCOVI_RANGE_50UA) * 2 + 1),"Measure Current Gain", gain, 0.9, 1.2,U_A, comment, slot, i);
				}
				passFlag &= tester->DLog (HCOVICAL_AUTONUM,"Measure Current Offset", offset, -offsetLimit, offsetLimit,U_A, comment, slot, i);

				// SPR 127081 begin
				if (enableOverRangeTest)
				{
					//*******************************************************************
					//*  For the ideal case of measure current
					//*  The ADC value for +(max_current_for_the range)	===> 0x8000
					//*  The ADC value of positive one LSB				===> 0xFFFF
					//*  The ADC value for 0 							===> 0x0000
					//*  The ADC value of negative one LSB				===> 0x0001
					//*  The ADC value for -(max_current_for the_range)	===> 0x7FFF
					//*
					//*  The equation is derived from device driver ScaleCurrentFifoValue() of
					//*  /vobs/test_scape/Source/IDrivers/Hvvi/HcoviIDriver.cpp.
					//*  The code must be updated, if the device driver changes the equation.
					//******************************************************************
					double umax_rng   = hcovi->RangeMaximum((HCOVI_RANGES) j);
					double resolution = (umax_rng * 2) / ((double)0xFFFF);  
					// For +(max_current_for_the_range)
					double set_val    = (umax_rng / gain)  + offset;
					int    count      = (int)(set_val / resolution);
					int    dac_count  = 32768 + count;
					passFlag &= tester->DLog (abs(HCOVICAL_AUTONUM) * ((j - HCOVI_RANGE_50UA) * 2 + 11),"ADC value for range maximum", dac_count, 1, 65534, U_NULL, GetRangeString((HCOVI_RANGES) j), slot, i);

					// For -(max_current_for_the_range)
					set_val   = (-umax_rng / gain)  + offset;
					count     = (int)(set_val / resolution);
					dac_count = 32768 + count;

					passFlag &= tester->DLog (HCOVICAL_AUTONUM,"ADC value for range minimum", dac_count, 1, 65534, U_NULL, GetRangeString((HCOVI_RANGES) j), slot, i);
				}
				// SPR 127081 end

            }
		}
		hcovi->GateOff(slot, i);
    }

	if (! passFlag)
		TraceMessage("Calibration of Small Measure I failed.");

	g_passFlag &= passFlag;
	return passFlag ? CCV_PASSED : CCV_FAILED;
}

