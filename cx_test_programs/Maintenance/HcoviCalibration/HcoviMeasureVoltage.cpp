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

CCV_STATE CalSuperDiffAmp (UINT slot)
{
char comment[512];
int channels = hcovi->ChannelCount(slot);
int HI;
int LO;
double measured1, measured2, measured3;
double cmr_min, cmr_max, cmr_gain;
int cmr_val;

	hcovi->ConnectLocalGroundSense (slot, HCOVI_RELAY_CLOSE);

//	for ( HI = 0 ; HI < 8 ; HI++) {
//		for ( LO = 0 ; LO < 8 ; LO++) {
//			hcovi->SetAnalogCMR(slot, HI, LO, 0x8000);
//		}
//	}

	bool passFlag = true;
	for ( HI = 1 ; HI <= channels ; HI++) {
		hcovi->SetVoltage (slot, HI, 0.0, 2.5 mA, -2.5 mA, HCOVI_RANGE_5MA, HCOVI_RANGE_8V);
		hcovi->GateOn(slot, HI);
		for ( LO = 1 ; LO <= channels ; LO++) {
			sprintf(comment,"HI %d   LO %d", HI, LO);
			if (HI != LO) {
				hcovi->SetCurrent (slot, LO, 0.0, 7.5, -0.5, HCOVI_RANGE_5UA);
				hcovi->GateOn(slot, LO);
				hcovi->SetRelays(slot, HI, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
				hcovi->SetRelays(slot, LO, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);				
			}

//			hcovi->WriteRegister (slot, ANALOG_CMR_DAC, 0x8000); 
			milliSecDly(slot, 4);
			// hcovi->MeasureDifferential(slot, HI, LO, &measured1, HCOVI_RANGE_8V, 1, 1);
			measured1 = hcovi->MeasureAverageDifferential(slot, HI, LO, HCOVI_RANGE_8V, 200, 10e-6);
			microSecDly(slot, 500);
			measured1 = hcovi->MeasureAverageDifferential(slot, HI, LO, HCOVI_RANGE_8V, 200, 10e-6);


			hcovi->SetVoltage (slot, HI, 75.0, 2.5 mA, -2.5 mA, HCOVI_RANGE_5MA, HCOVI_RANGE_8V);
			milliSecDly(slot, 4);
			measured2 = hcovi->MeasureAverageDifferential(slot, HI, LO, HCOVI_RANGE_8V, 200, 10e-6);

//			hcovi->WriteRegister (slot, ANALOG_CMR_DAC, 0x0000); 
			milliSecDly(slot, 4);
			cmr_min = hcovi->MeasureAverageDifferential(slot, HI, LO, HCOVI_RANGE_8V, 200, 10e-6);

//			hcovi->WriteRegister (slot, ANALOG_CMR_DAC, 0xFFF0); 
			milliSecDly(slot, 4);
			cmr_max = hcovi->MeasureAverageDifferential(slot, HI, LO, HCOVI_RANGE_8V, 200, 10e-6);


			cmr_gain = (cmr_max - cmr_min) / 0xFFF0; // volts per bit
			cmr_val = (int)(((measured1 - measured2) / cmr_gain));
			cmr_val += 0x8000;
//			hcovi->WriteRegister (slot, ANALOG_CMR_DAC, cmr_val);
			milliSecDly(slot, 1);
			measured3 = hcovi->MeasureAverageDifferential(slot, HI, LO, HCOVI_RANGE_8V, 200, 10e-6);

			hcovi->SetVoltage (slot, HI, 0.0, 2.5 mA, -2.5 mA, HCOVI_RANGE_5MA, HCOVI_RANGE_8V);
//			hcovi->WriteRegister (slot, ANALOG_CMR_DAC, 0x8000);
			milliSecDly(slot, 3);

			if (HI != LO) {
				hcovi->SetRelays(slot, HI, HCOVI_RELAY_OPEN, HCOVI_RELAY_CALIBRATION);
				hcovi->SetRelays(slot, LO, HCOVI_RELAY_OPEN, HCOVI_RELAY_CALIBRATION);
				microSecDly(slot, 600);
				hcovi->SetVoltage (slot, LO, 0.0, 1 mA, -1 mA, HCOVI_RANGE_5MA, HCOVI_RANGE_8V);
				microSecDly(slot, 100);
				hcovi->GateOff(slot, LO);
			}

//			hcovi->SetAnalogCMR(slot, HI-1, LO-1, cmr_val);

			passFlag &= tester->DLog (LO==1 ? abs(HCOVICAL_AUTONUM) : HCOVICAL_AUTONUM,"DIFF Amp  0V", measured1, -0.2, 0.2,U_V, comment, slot, LO);
			passFlag &= tester->DLog (HCOVICAL_AUTONUM,"DIFF Amp 75V", measured3, -0.2, 0.2,U_V, comment, slot, LO);
		} // LO loop
		hcovi->GateOff(slot, HI);
		microSecDly(slot, 10);
	} // HI loop
	microSecDly(slot, 10);

	g_passFlag &= passFlag;
	return passFlag ? CCV_PASSED : CCV_FAILED;
}

CCV_STATE CalMeasureVoltage (UINT slot)
{
    double measured1, measured2, maxRange;
    double meterMeasured1, meterMeasured2;
	char comment[512];

    // Originally the full range checking  was available only when the
	// FactoryTestMode was enabled. It is all time required now.
	BOOL enableOverRangeTest = TRUE;

	BOOL passFlag = TRUE;
    double offset = 0.0;
    double gain = 1.0;
    int channels = hcovi->ChannelCount(slot);

    tester->DLogTestTitle("HCOVI Calibration Measure Voltage");

	for (int i = 1 ; i <= channels ; i++)
    {
   		ConnectVCalRelayToMeter (slot, i);
		hcovi->ConnectLocalGroundSense (slot, HCOVI_RELAY_CLOSE);
        hcovi->SetCompensation(slot, i, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_10US);
		hcovi->GateOn(slot, i);
		for (int j = HCOVI_RANGE_8V ; j <= HCOVI_RANGE_1V ; j++)
		{
			if (hcovi->IsMVRangeValid(slot, (HCOVI_RANGES) j))
            { 
                Set_Meter_Config_HCOVI((HCOVI_RANGES) j);
                // Calibration relays and HP.
		        maxRange = hcovi->MVRangeMaximum((HCOVI_RANGES) j);
			    sprintf(comment,"%s", GetRangeString((HCOVI_RANGES) j));
				HCOVI_RANGES setRange = HCOVI_RANGE_8V;//(HCOVI_RANGES) j;
	        	/*  measure V */
				hcovi->SetVoltage (slot, i, 0.0, 2.5 mA, -2.5 mA, HCOVI_RANGE_5MA, setRange);
        		g_dcv_meter->make_meter_measurement(meterMeasured1);
				measured1 = hcovi->MeasureAverageVoltage( slot, i, (HCOVI_RANGES) j, 10);
				offset = measured1 - meterMeasured1;
        		
	        	hcovi->SetVoltage  (slot, i, maxRange, 2.5 mA, -2.5 mA, HCOVI_RANGE_5MA, setRange);
		    	g_dcv_meter->make_meter_measurement(meterMeasured1);
				measured1 = hcovi->MeasureAverageVoltage( slot, i, (HCOVI_RANGES) j, 10);        
	        	hcovi->SetVoltage  (slot, i, -maxRange, 2.5 mA, -2.5 mA, HCOVI_RANGE_5MA, setRange);

		    	g_dcv_meter->make_meter_measurement(meterMeasured2);
				measured2 = hcovi->MeasureAverageVoltage( slot, i, (HCOVI_RANGES) j, 10);
				hcovi->SetVoltage  (slot, i, 0.0, 2.5 mA, -2.5 mA, HCOVI_RANGE_5MA, setRange);
				gain = CalculateGain (meterMeasured1 - meterMeasured2, measured1 - measured2);
                hcovi->SetMeasureGain  (slot, i, (HCOVI_RANGES) j, gain);
                hcovi->SetMeasureOffset(slot, i, (HCOVI_RANGES) j, offset);
        
				if (!enableOverRangeTest)
				{
					passFlag &= tester->DLog (j==HCOVI_RANGE_8V ? abs(HCOVICAL_AUTONUM) : HCOVICAL_AUTONUM,"Measure Voltage Gain", gain, 0.9, 1.2,U_V, comment, slot, i);
				}
				else
				{
					passFlag &= tester->DLog (abs(HCOVICAL_AUTONUM) * (2 * j + 1),"Measure Voltage Gain", gain, 0.9, 1.2,U_V, comment, slot, i);
				}
				passFlag &= tester->DLog (HCOVICAL_AUTONUM,"Measure Voltage Offset", offset, -0.5, 0.5,U_V, comment, slot, i);

				// SPR 127081 begin
				if (enableOverRangeTest)
				{
					//*******************************************************************
					//*  For the ideal case of measure voltage
					//*  The ADC value for +(max_voltage_for_the range)	===> 0x7FFF
					//*  The ADC value of positive one LSB				===> 0x0001
					//*  The ADC value for 0 							===> 0x0000
					//*  The ADC value of negative one LSB				===> 0xFFFF
					//*  The ADC value for -(max_voltage_for the_range)	===> 0x8000
					//*
					//*  The equation is derived from device driver ScaleVoltageFifoValue() of
					//*  /vobs/test_scape/Source/IDrivers/Hvvi/HcoviIDriver.cpp.
					//*  The code must be updated, if the device driver changes the equation.
					//******************************************************************
					double Umax_rng   = hcovi->MVRangeMaximum((HCOVI_RANGES) j);
					double resolution = (Umax_rng * 2) / ((double)0xFFFF);  
					// for +(max_voltage_for_the range)
					double set_val    = (Umax_rng / gain) + offset;
					int    count      = (int)(set_val / resolution);
					int    dac_count  = count + 32768;
 
					passFlag &= tester->DLog (abs(HCOVICAL_AUTONUM) * (2 * j + 11),"ADC value for range maximum", dac_count, 1, 65534, U_NULL, GetRangeString((HCOVI_RANGES) j), slot, i);

					// for +(min_voltage_for_the range)
					set_val   = (-Umax_rng / gain) + offset;
					count     = (int)(set_val / resolution);
					dac_count = count + 32768;

					passFlag &= tester->DLog (HCOVICAL_AUTONUM,"ADC value for range minimum", dac_count, 1, 65534, U_NULL, GetRangeString((HCOVI_RANGES) j), slot, i);
				}
				// SPR 127081 end

        	
            }
		}
		hcovi->GateOff(slot, i);
        OpenCalRelay (slot, i);
	}

	if (! passFlag)
		TraceMessage("Calibration of Measure Voltage failed.");

	g_passFlag &= passFlag;
	return passFlag ? CCV_PASSED : CCV_FAILED;
}
