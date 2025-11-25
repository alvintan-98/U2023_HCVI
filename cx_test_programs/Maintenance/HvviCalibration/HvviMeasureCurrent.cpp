/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 *
 *  23-May-11 ksahakya    SPR 135354 Store slot specific calib values into map to use them in verif tests
 *
 */


#include "TestExecApi.h"
#include "HvviCalibration.h"

#include "Hvvi/HvviIDriver.h"
#include <Multipliers.h>       // For mA, uA, etc.  Should be last #include
#include <map>

extern bool g_sysPhx;
extern void hdwDelay(unsigned dly);

       std::map< UINT /* slot */, OFFEST_GAIN_ARRAY > g_5mAmpMeasureGains;
       std::map< UINT /* slot */, OFFEST_GAIN_ARRAY > g_5uAmpMeasureOffsets;
       std::map< UINT /* slot */, OFFEST_GAIN_ARRAY > g_50uAmpMeasureOffsets;

bool CalMeasureCurrent (UINT slot)
{
	double measured1, 		measured2, 		measuredOffset;
	double meterMeasured1, 	meterMeasured2, meterMeasuredOffset;
	char comment[512];
	int averageSet = 1000; // was 250  15 1000
	double period = 7e-6;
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

	tester->DLogTestTitle("Measure Current");

#if 0
	printf( "\n\t ###########  CalMeasureCurrent : \n" );
#endif

   	for (int i = 1 ; i <= channels ; i++)
	{
		ConnectICalRelayToMeter (slot, i);
		HvviConnectLocalGroundSense (slot, HVVI_RELAY_CLOSE); 
		hvvi->WaitForPulseReady(slot, i);
		hvvi->GateOn(slot, i);
		for ( j = HVVI_RANGE_50MA ; j <= HVVI_RANGE_500UA ; j++)
		{
			if (hvvi->IsRangeValid(slot, (HVVI_RANGES) j))
			{
				ConfigMeterMeasureCurrent ((HVVI_RANGES) j);
				snprintf(comment,sizeof(comment),"%s", GetRangeString((HVVI_RANGES) j));
				double maxRange = hvvi->RangeMaximum((HVVI_RANGES) j);
				hvvi->SetIClamps (slot, i, 100.0, -100.0, (HVVI_RANGES) j);
				hvvi->SetVClamps (slot, i, 5.0, -5.0, HVVI_RANGE_100V);

                //Offset
                int averageNumHP = 1;
				if (j == HVVI_RANGE_500UA)
                {
                    hvvi->SetCurrent(slot, i, 0.0, (HVVI_RANGES) j, bandWidth,TRUE);
                    averageNumHP =1;
                    averageSet = 2000;
                }
                else
                {
                    hvvi->SetCurrent(slot, i, 0.0, (HVVI_RANGES) j, bandWidth);
                    averageNumHP =1;
                    averageSet = 1000;
                }
				hvvi->WaitWithSlotWrite(1000 * 15, slot);
				maxRange *= 0.85;

                measuredOffset	= 0.0;
                measured1 		= 0.0;
                measured2 		= 0.0;

                double measureArray[averageSet];
                for (int n=0;n<averageSet;n++)
                {
                
                    measureArray[n] =  hvvi->MeasureAverageCurrent(slot, i, 1, period);// was min * 10 
                    measuredOffset += measureArray[n];
                }
                measuredOffset = measuredOffset/averageSet;         

                meterMeasuredOffset = 0.0;
                meterMeasured1 		= 0.0;
                meterMeasured2 		= 0.0;
                hdwDelay(dmmDelay);
                MeterMeasure ();//  Dummy measurement to stabilize.

                for (int n =0 ; n < averageNumHP ; n++)
				{
                    meterMeasuredOffset += MeterMeasure ();
				}
                meterMeasuredOffset = meterMeasuredOffset/averageNumHP; 

                //Gain
                if (j == HVVI_RANGE_500UA)
				{
					hvvi->SetCurrent(slot, i, maxRange, (HVVI_RANGES) j, bandWidth,TRUE);
				}
                else
				{
                    hvvi->SetCurrent(slot, i, maxRange, (HVVI_RANGES) j, bandWidth);
				}

				hvvi->WaitWithSlotWrite(1000 * 25, slot);
				measured1 = hvvi->MeasureAverageCurrent(slot, i, averageSet, period);
                meterMeasured1 = 0.0;
				hdwDelay(dmmDelay);
				MeterMeasure ();//  Dummy measurement to stabilize.

                for (int n =0 ; n < averageNumHP ; n++)
				{
                    meterMeasured1 += MeterMeasure ();
				}
                meterMeasured1 = meterMeasured1/averageNumHP; 


                if (j == HVVI_RANGE_500UA)
				{
					hvvi->SetCurrent(slot, i, -maxRange, (HVVI_RANGES) j, bandWidth,TRUE);
				}
                else
				{
                    hvvi->SetCurrent(slot, i, -maxRange, (HVVI_RANGES) j, bandWidth);
				}
				hvvi->WaitWithSlotWrite(1000 * 25, slot);
				measured2 = hvvi->MeasureAverageCurrent(slot, i, averageSet, period);
                meterMeasured2 =0.0;
				hdwDelay(dmmDelay);
				MeterMeasure ();//  Dummy measurement to stabilize.

                for (int n =0 ; n < averageNumHP ; n++)
				{
                    meterMeasured2 += MeterMeasure ();
				}
                meterMeasured2 = meterMeasured2/averageNumHP; 


                gain = CalculateGain (meterMeasured1 - meterMeasured2, measured1 - measured2);
				offset = measuredOffset - (meterMeasuredOffset / gain);

				// Gain for ranges that cannot use the meter.
				if (j == HVVI_RANGE_5MA)
				{
					g_5mAmpMeasureGains[slot].offest_gain_array[i - 1] = gain;
				}

				hvvi->SetCurrent(slot, i, 0.0, (HVVI_RANGES) j, bandWidth);
				hvvi->SetMeasureGain  (slot, i, (HVVI_RANGES)j, gain);
				hvvi->SetMeasureOffset(slot, i, (HVVI_RANGES)j, offset);
				offsetLimit = hvvi->RangeMaximum((HVVI_RANGES) j) * 0.2;

#if 0
				printf( "\t\t  ## A ## sl %4d ch %3d : range %3d ::  offset %14.10f   meter  %14.10f  meas   %14.10f\n", 								slot, i, j, offset, meterMeasuredOffset,	measuredOffset ); 
				printf( "\t\t          sl %4d ch %3d : range %3d ::  gain   %14.10f   meter1 %14.10f  meter2 %14.10f :: meas1 %12.6f  meas2 %12.6f\n", slot, i, j, gain, 	meterMeasured1, 		meterMeasured2, measured1, measured2 ); 
#endif

				if (!enableOverRangeTest)
				{
					passFlag &= tester->DLog ((j == HVVI_RANGE_50MA) ? abs(HVVICAL_AUTONUM) : HVVICAL_AUTONUM,"Measure Current Gain", gain, 0.9, 1.2, U_NULL, comment, slot, i);
				}
				else
				{
					passFlag &= tester->DLog (abs(HVVICAL_AUTONUM) * ((j - HVVI_RANGE_50MA) * 2 + 1),"Measure Current Gain", gain, 0.9, 1.2, U_NULL, comment, slot, i);
				}
				passFlag &= tester->DLog (HVVICAL_AUTONUM,"Measure Current Offset", offset, -offsetLimit, offsetLimit,U_mA, comment, slot, i);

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
					//*  /vobs/test_scape/Source/IDrivers/Hvvi/HvviIDriver.cpp.
					//*  The code must be updated, if the device driver changes the equation.
					//******************************************************************
					double Umax_rng = hvvi->RangeMaximum((HVVI_RANGES) j);
					double Umax_ADC;
					if (!g_sysPhx) //x-series
						Umax_ADC = HvviGetRangeFullScale((HVVI_RANGES) j, HVVI_FULL_SCALE_MAIN_MEASURE);
					else //phx system
						Umax_ADC = HvviGetRangeFullScale((HVVI_RANGES) j, HVVI_FULL_SCALE_PARALLEL_MEASURE);
					double resolution = (Umax_ADC * 2) / ((double)0xFFFF);
					// for +(max_voltage_for_the range)
					double set_val    = (Umax_rng / gain) + offset;
					int    count      = (int)(set_val / resolution);
					int    dac_count  = count + 32768;

					passFlag &= tester->DLog (abs(HVVICAL_AUTONUM) * ((j - HVVI_RANGE_50MA) * 2 + 21),"ADC value for range maximum", dac_count, 1, 65534, U_NULL, comment, slot, i);

					// for -(max_voltage_for_the range)
					set_val   = (-Umax_rng / gain) + offset;
					count     = (int)(set_val / resolution);
					dac_count = count + 32768;

					passFlag &= tester->DLog (HVVICAL_AUTONUM,"ADC value for range minimum", dac_count, 1, 65534, U_NULL, comment, slot, i);
				}
				// SPR 127081 end
			}
		}

		hvvi->SetCurrent(slot, i, 0.0, (HVVI_RANGES) j, bandWidth);
		hvvi->WaitWithSlotWrite(1000 * 1, slot);
		j = HVVI_RANGE_500MA;
		snprintf(comment,sizeof(comment),"%s", GetRangeString((HVVI_RANGES) j));
		hvvi->SetCurrent(slot, i, 0.0, (HVVI_RANGES) j, bandWidth);
		hdwDelay(dmmDelay);
		MeterMeasureCurrent ((HVVI_RANGES) j);//  Dummy measurement to stabilize.
		meterMeasuredOffset = MeterMeasureCurrent ((HVVI_RANGES) j);
		measuredOffset = hvvi->MeasureAverageCurrent(slot, i, averageSet, SAMPLE_PERIOD_MINIMUM * 10);

		hvvi->SetCurrent(slot, i, 50e-3, (HVVI_RANGES) j, bandWidth);
		hdwDelay(dmmDelay);
		MeterMeasure ();//  Dummy measurement to stabilize.
		meterMeasured1 = MeterMeasure ();
		measured1 = hvvi->MeasureAverageCurrent(slot, i, averageSet, SAMPLE_PERIOD_MINIMUM * 10);

		hvvi->SetCurrent(slot, i, -50e-3, (HVVI_RANGES) j, bandWidth);
		hdwDelay(dmmDelay);

		MeterMeasure ();//  Dummy measurement to stabilize.
		meterMeasured2 = MeterMeasure ();
		measured2 = hvvi->MeasureAverageCurrent(slot, i, averageSet, SAMPLE_PERIOD_MINIMUM * 10);
		gain = CalculateGain (meterMeasured1 - meterMeasured2, measured1 - measured2);
		offset = measuredOffset - (meterMeasuredOffset / gain);

		hvvi->SetCurrent(slot, i, 0.0, (HVVI_RANGES) j, bandWidth);
		hvvi->SetMeasureGain  (slot, i, (HVVI_RANGES)j, gain);
		hvvi->SetMeasureOffset(slot, i, (HVVI_RANGES)j, offset);
		offsetLimit = hvvi->RangeMaximum((HVVI_RANGES) j) * 0.2;

#if 0
		printf( "\t\t  ## A ## sl %4d ch %3d : range %3d ::  offset %12.6f   meter  %12.6f  meas   %12.6f\n", 								slot, i, j, offset, meterMeasuredOffset,	measuredOffset ); 
		printf( "\t\t          sl %4d ch %3d : range %3d ::  gain   %12.6f   meter1 %12.6f  meter2 %12.6f :: meas1 %12.6f  meas2 %12.6f\n", slot, i, j, gain, 	meterMeasured1, 		meterMeasured2, measured1, measured2 ); 
#endif

		if (!enableOverRangeTest)
		{
			passFlag &= tester->DLog (HVVICAL_AUTONUM,"Measure Current Gain", gain, 0.9, 1.2, U_NULL, comment, slot, i);
		}
		else
		{
			passFlag &= tester->DLog (abs(HVVICAL_AUTONUM) * ((HVVI_RANGE_500UA - HVVI_RANGE_50MA + 1) * 2 + 1),"Measure Current Gain", gain, 0.9, 1.2, U_NULL, comment, slot, i);
		}
		passFlag &= tester->DLog (HVVICAL_AUTONUM,"Measure Current Offset", offset, -offsetLimit, offsetLimit,U_A, comment, slot, i);

		// SPR 127081 begin
		if (enableOverRangeTest)
		{
			//*******************************************************************
			//*  For the ideal case of measure voltage
			//*  The ADC value for +(max_current_for_the range)	===> 0x8000
			//*  The ADC value of positive one LSB				===> 0xFFFF
			//*  The ADC value for 0 							===> 0x0000
			//*  The ADC value of negative one LSB				===> 0x0001
			//*  The ADC value for -(max_current_for the_range)	===> 0x7FFF
			//*
			//*  The equation is derived from device driver ScaleVoltageFifoValue() of
			//*  /vobs/test_scape/Source/IDrivers/Hvvi/HvviIDriver.cpp.
			//*  The code must be updated, if the device driver changes the equation.
			//******************************************************************
			double Umax_rng = hvvi->RangeMaximum((HVVI_RANGES) j);
			double Umax_ADC;
			if (!g_sysPhx) //x-series
				Umax_ADC = HvviGetRangeFullScale((HVVI_RANGES) j, HVVI_FULL_SCALE_MAIN_MEASURE);
			else //phx system
				Umax_ADC = HvviGetRangeFullScale((HVVI_RANGES) j, HVVI_FULL_SCALE_PARALLEL_MEASURE);
			double resolution = (Umax_ADC * 2) / ((double)0xFFFF);
			// for +(max_voltage_for_the range)
			double set_val    = (Umax_rng / gain) + offset;
			int    count      = (int)(set_val / resolution);
			int    dac_count  = count + 32768;

			passFlag &= tester->DLog (abs(HVVICAL_AUTONUM) * ((HVVI_RANGE_500UA - HVVI_RANGE_50MA + 1) * 2 + 31),"ADC value for range maximum", dac_count, 1, 65534, U_NULL, comment, slot, i);

			// for -(max_voltage_for_the range)
			set_val   = (-Umax_rng / gain) + offset;
			count     = (int)(set_val / resolution);
			dac_count = count + 32768;

			passFlag &= tester->DLog (HVVICAL_AUTONUM,"ADC value for range minimum", dac_count, 1, 65534, U_NULL, comment, slot, i);
		}
		// SPR 127081 end

		hvvi->SetCurrent(slot, i, 0.0, HVVI_RANGE_500UA, bandWidth);

		hvvi->GateOff(slot, i);
		OpenCalRelay (slot, i);
	}

	g_passFlag &= passFlag;
	return passFlag;
}

bool CalSmallMeasureCurrent (UINT slot)
{
	char comment[512];
	int averageSet = 1000; // was 15
	double bandWidth = 20.9 KHz;
	if (g_5mAmpMeasureGains.find(slot) == g_5mAmpMeasureGains.end())
	{
		// We use the results from HVVI Calibration Measure Current test
		tester->DLogTestMessage(0,"First should be run HVVI Calibration Measure Current test!");
		return CCV_NOT_RUN;
	}

    // Originally the full range checking  was available only when the
	// FactoryTestMode was enabled. It is all time required now.
	BOOL enableOverRangeTest = TRUE;

	BOOL passFlag = TRUE;
	double offset = 0.0;
	double gain = 1.0;
	double offsetLimit;
	int channels = hvvi->ChannelCount(slot);

	tester->DLogTestTitle("Measure Small Current");
	HvviConnectLocalGroundSense (slot, HVVI_RELAY_CLOSE);

#if 0
	printf( "\n\t ###########  CalSmallMeasureCurrent : \n" );
#endif

   	for (int i = 1 ; i <= channels ; i++)
	{
		hvvi->WaitForPulseReady(slot, i);
		hvvi->GateOn(slot, i);
		for (int j = HVVI_RANGE_50UA ; j <= HVVI_RANGE_5UA ; j++)
		{
			if (hvvi->IsRangeValid(slot, (HVVI_RANGES) j))
			{ 
				snprintf(comment,sizeof(comment),"%s", GetRangeString((HVVI_RANGES) j));
				double maxRange = hvvi->RangeMaximum((HVVI_RANGES) j);
				hvvi->SetIClamps (slot, i, 100.0, -100.0, (HVVI_RANGES) j);
				hvvi->SetVClamps (slot, i, 5.0, -5.0, HVVI_RANGE_100V);
				// hvvi->SetCurrent(slot, i, 0.0, (HVVI_RANGES) j, bandWidth);
				hvvi->SetVoltage  (slot, i, 0.0, HVVI_RANGE_10V, bandWidth);

				maxRange -= (maxRange / 10);
				hvvi->WaitWithSlotWrite(1000 * 25, slot);
				offset = hvvi->MeasureAverageCurrent(slot, i, averageSet, SAMPLE_PERIOD_MINIMUM * 10);

				// Gain for ranges that cannot use the meter.
				if (j >= HVVI_RANGE_50UA)
					gain = g_5mAmpMeasureGains[slot].offest_gain_array[i - 1];
				// Stash offsets for Force cal.
				if (j == HVVI_RANGE_5UA)
					g_5uAmpMeasureOffsets[slot].offest_gain_array[i - 1] = offset;
				if (j == HVVI_RANGE_50UA)
					g_50uAmpMeasureOffsets[slot].offest_gain_array[i - 1] = offset;

				hvvi->SetCurrent(slot, i, 0.0, (HVVI_RANGES) j, bandWidth);
				hvvi->SetMeasureGain  (slot, i, (HVVI_RANGES)j, gain);
				hvvi->SetMeasureOffset(slot, i, (HVVI_RANGES)j, offset);
				offsetLimit = hvvi->RangeMaximum((HVVI_RANGES) j) * 0.2;

#if 0
				printf( "\t\t  ## A ## sl %4d ch %3d : range %3d ::  offset %14.10f\n", 	slot, i, j, offset );
				printf( "\t\t          sl %4d ch %3d : range %3d ::  gain   %14.10f\n", 	slot, i, j, gain );
#endif

				if (!enableOverRangeTest)
				{
					passFlag &= tester->DLog ((j == HVVI_RANGE_50UA) ? abs(HVVICAL_AUTONUM) : HVVICAL_AUTONUM,"Measure Current Gain", gain, 0.9, 1.2, U_NULL, comment, slot, i);
				}
				else
				{
					passFlag &= tester->DLog (abs(HVVICAL_AUTONUM) * ((j - HVVI_RANGE_50UA) * 2 + 1),"Measure Current Gain", gain, 0.9, 1.2, U_NULL, comment, slot, i);
				}
				passFlag &= tester->DLog (HVVICAL_AUTONUM,"Measure Current Offset", offset, -offsetLimit, offsetLimit,U_A, comment, slot, i);

				// SPR 127081 begin
				if (enableOverRangeTest)
				{
					//*******************************************************************
					//*  For the ideal case of measure voltage
					//*  The ADC value for +(max_current_for_the range)	===> 0x8000
					//*  The ADC value of positive one LSB				===> 0xFFFF
					//*  The ADC value for 0 							===> 0x0000
					//*  The ADC value of negative one LSB				===> 0x0001
					//*  The ADC value for -(max_current_for the_range)	===> 0x7FFF
					//*
					//*  The equation is derived from device driver ScaleVoltageFifoValue() of
					//*  /vobs/test_scape/Source/IDrivers/Hvvi/HvviIDriver.cpp.
					//*  The code must be updated, if the device driver changes the equation.
					//******************************************************************
					double Umax_rng = hvvi->RangeMaximum((HVVI_RANGES) j);
					double Umax_ADC;
					if (!g_sysPhx) //x-series
						Umax_ADC = HvviGetRangeFullScale((HVVI_RANGES) j, HVVI_FULL_SCALE_MAIN_MEASURE);
					else //phx system
						Umax_ADC = HvviGetRangeFullScale((HVVI_RANGES) j, HVVI_FULL_SCALE_PARALLEL_MEASURE);
					double resolution = (Umax_ADC * 2) / ((double)0xFFFF);
					// for +(max_voltage_for_the range)
					double set_val    = (Umax_rng / gain) + offset;
					int    count      = (int)(set_val / resolution);
					int    dac_count  = count + 32768;

					passFlag &= tester->DLog (abs(HVVICAL_AUTONUM) * ((j - HVVI_RANGE_50UA) * 2 + 11),"ADC value for range maximum", dac_count, 1, 65534, U_NULL, comment, slot, i);

					// for -(max_voltage_for_the range)
					set_val   = (-Umax_rng / gain) + offset;
					count     = (int)(set_val / resolution);
					dac_count = count + 32768;

					passFlag &= tester->DLog (HVVICAL_AUTONUM,"ADC value for range minimum", dac_count, 1, 65534, U_NULL, comment, slot, i);
				}
				// SPR 127081 end
			}
		}
		hvvi->GateOff(slot, i);
	}
	g_passFlag &= passFlag;
	return passFlag;
}

