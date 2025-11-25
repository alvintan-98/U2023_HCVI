/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 *
 * 12 May 2011 Armen Kharachtryan
 * Restored resolution parameter to all DVM setups.
 * Moved DVM setups to outside the loops, to avoid hot-switching of ranges.
 * Fixed "missing delay before DVM measurement" bug using 10mS as default
 */

#include "TestExecApi.h"
#include "HcoviCalibration.h"
#include "DcvMeter.h"          // For g_dcv_meter->
#include "Multipliers.h"       // For mA, uA, etc.  Should be last #include

//using namespace LTXC;

CCV_STATE CalForceVoltage (UINT slot)
{
    double measuredMin, measuredMax, maxRange, minRange;
	char comment[512];

    // Originally the full range checking  was available only when the
	// FactoryTestMode was enabled. It is all time required now.
	BOOL enableOverRangeTest = TRUE;

	BOOL passFlag = TRUE;
    double offset = 0.0;
    double gain = 1.0;
    int channels = hcovi->ChannelCount(slot);

    tester->DLogTestTitle("HCOVI Calibration Force Voltage");

    for (int i = 1 ; i <= channels ; i++)
    {
		ConnectVCalRelayToMeter (slot, i);
		hcovi->ConnectLocalGroundSense (slot, HCOVI_RELAY_CLOSE);
        hcovi->SetCompensation(slot, i, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_10US);
		hcovi->GateOn(slot, i);
		for (int j = HCOVI_RANGE_8V ; j <= HCOVI_RANGE_1V ; j++)
		{
			if (hcovi->IsVRangeValid(slot, (HCOVI_RANGES) j))
            {
                Set_Meter_Config_HCOVI((HCOVI_RANGES) j);
                // Clear calibration values;
                maxRange = hcovi->RangeMaximum((HCOVI_RANGES) j);
                minRange = max(-maxRange, -2.0);
                sprintf(comment,"%s", GetRangeString((HCOVI_RANGES) j));

        		hcovi->SetVoltage  (slot, i, 0.0, 1 mA, -1 mA, HCOVI_RANGE_5MA, (HCOVI_RANGES) j);
                milliSecDly(slot, 10);
                g_dcv_meter->make_meter_measurement(offset);

	        	hcovi->SetVoltage  (slot, i, maxRange, 1 mA, -1 mA, HCOVI_RANGE_5MA, (HCOVI_RANGES) j);
                milliSecDly(slot, 10);
                g_dcv_meter->make_meter_measurement(measuredMax);
        		hcovi->SetVoltage  (slot, i, minRange, 1 mA, -1 mA, HCOVI_RANGE_5MA, (HCOVI_RANGES) j);
                milliSecDly(slot, 10);
                g_dcv_meter->make_meter_measurement(measuredMin);
			    gain = CalculateGain (maxRange - minRange, measuredMax - measuredMin);

        		hcovi->SetVoltage  (slot, i, 0.0, 1 mA, -1 mA, HCOVI_RANGE_5MA, (HCOVI_RANGES) j);

                //Set Calibration values.
                hcovi->SetForceGain  (slot, i, (HCOVI_RANGES) j, gain);
                hcovi->SetForceOffset(slot, i, (HCOVI_RANGES) j, offset);

				if (!enableOverRangeTest)
				{
					passFlag &= tester->DLog (j==HCOVI_RANGE_8V ? abs(HCOVICAL_AUTONUM) : HCOVICAL_AUTONUM,"Force Voltage Gain", gain, 0.9, 1.1,U_V, comment, slot, i);
				}
				else
				{
					passFlag &= tester->DLog (abs(HCOVICAL_AUTONUM) * ((j - HCOVI_RANGE_8V) * 2 + 1),"Force Voltage Gain", gain, 0.9, 1.1,U_V, comment, slot, i);
				}
        		passFlag &= tester->DLog (HCOVICAL_AUTONUM,"Force Voltage Offset", offset, -0.5, 0.5,U_V, comment, slot, i);

				// SPR 127081 begin
				if (enableOverRangeTest)
				{
					//*******************************************************************
					//*  For the ideal case of force voltage
					//*  The DAC value for +(max_voltage_for_the range)	===> 0xFFFF
					//*  The DAC value of positive one LSB				===> 0x8001
					//*  The DAC value for 0 							===> 0x8000
					//*  The DAC value of negative one LSB				===> 0x7FFF
					//*  The DAC value for -(max_voltage_for the_range)	===> 0x0000
					//*
					//*  The equation is derived from device driver ForceDac() of
					//*  /vobs/test_scape/Source/IDrivers/Hvvi/HcoviIDriver.cpp.
					//*  The code must be updated, if the device driver changes the equation.
					//******************************************************************
					double Umax_rng    = hcovi->RangeMaximum((HCOVI_RANGES) j);
                	double Umin_rng    = max(-Umax_rng, -2.0);
					double resolution  = (Umax_rng * 2) / ((double)0xFFFF);  

					// For +(max_voltage_for_the_range)
					double set_val     = (Umax_rng - offset) * gain;
					int    count       = (int)(set_val / resolution);
					int    dac_count   = count + 32768;

					passFlag &= tester->DLog (abs(HCOVICAL_AUTONUM) * ((j - HCOVI_RANGE_8V) * 2 + 11),"DAC value for range maximum", dac_count, 0, 65535, U_NULL, GetRangeString((HCOVI_RANGES) j), slot, i);

					// For -(min_voltage_for_the_range)
					set_val   = (Umin_rng - offset) * gain;
					count     = (int)(set_val / resolution);
					dac_count = count + 32768;

					passFlag &= tester->DLog (HCOVICAL_AUTONUM,"DAC value for range minimum", dac_count, 0, 65535, U_NULL, GetRangeString((HCOVI_RANGES) j), slot, i);
				}
				// SPR 127081 end
					
        	}
		}
		hcovi->GateOff(slot, i);
        OpenCalRelay (slot, i);
		hcovi->ConnectLocalGroundSense (slot, HCOVI_RELAY_OPEN);
    }
	if (! passFlag)
		TraceMessage("Calibration of Force Voltage failed.");

	g_passFlag &= passFlag;
	return passFlag ? CCV_PASSED : CCV_FAILED;
}

