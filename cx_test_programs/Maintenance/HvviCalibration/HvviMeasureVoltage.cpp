/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "TestExecApi.h"
#include "HvviCalibration.h"
#include "testerbus/manager/TesterBusIf.h"        // for TesterBusIf::
#include "testerbus/manager/ThreadInfo.h"

#include "Hvvi/HvviIDriver.h"
#include <Multipliers.h>       // For mA, uA, etc.  Should be last #include

extern bool g_sysPhx;

namespace {
	// A hardware-synchronized delay utility.
	// Args:
	//   usec - requested delay, in microseconds
	void hdwDelay(unsigned usec)
	{
		using namespace LTXC;
		Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
		Core::Register &reg(hwc.getRegister());
		Core::HwStatus::TagPtr tag = reg.getTag(usec);
		reg.waitForTag(tag);
	}
}

bool CalSuperDiffAmp (UINT slot)
{
	char comment[512];
	int channels = hvvi->ChannelCount(slot);
	int HI;
	int LO;
	double bandWidth = 20.9 KHz;
	double measured1, measured2, measured3;
	double cmr_min, cmr_max, cmr_gain;
	int cmr_val;
	BOOL passFlag = TRUE;

	tester->DLogTestTitle("Super Differential Amplifiers");

	HvviConnectLocalGroundSense (slot, HVVI_RELAY_CLOSE);

	for ( HI = 0 ; HI < 8 ; HI++)
	{
		for ( LO = 0 ; LO < 8 ; LO++)
		{
			hvvi->SetAnalogCMR(slot, HI, LO, 0x8000);
		}
	}

	for ( HI = 1 ; HI <= channels ; HI++)
	{
		hvvi->SetIClamps  (slot, HI, 50.0, -50.0, HVVI_RANGE_5MA);
		hvvi->SetVClamps  (slot, HI, 95.0, -4.0, HVVI_RANGE_100V);
		hvvi->SetVoltage (slot, HI, 0.0, HVVI_RANGE_100V, bandWidth);
		hvvi->GateOn(slot, HI);
		for ( LO = 1 ; LO <= channels ; LO++)
		{
			snprintf(comment,sizeof(comment),"HI %d   LO %d", HI, LO);
			if (HI != LO)
			{
				hvvi->SetIClamps  (slot, LO, 20.0, -20.0, HVVI_RANGE_5UA);
				hvvi->SetVClamps  (slot, LO, 95.0, -4.0, HVVI_RANGE_100V);
				hvvi->SetCurrent (slot, LO, 0.0, HVVI_RANGE_5UA, bandWidth);
				hvvi->GateOn(slot, LO);
				hvvi->SetRelays(slot, HI, HVVI_RELAY_CLOSE, HVVI_RELAY_CALIBRATION);
				hvvi->SetRelays(slot, LO, HVVI_RELAY_CLOSE, HVVI_RELAY_CALIBRATION);				
			}

			hvvi->WriteRegister (slot, ANALOG_CMR_DAC, 0x8000); 
			hvvi->WaitWithSlotWrite(1000 * 4, slot);
			// hvvi->MeasureDifferential(slot, HI, LO, &measured1, HVVI_RANGE_10V, 1, 1);
			measured1 = hvvi->MeasureAverageDifferential(slot, HI, LO, HVVI_RANGE_10V, 200, 10e-6);
			hvvi->WaitWithSlotWrite(500, slot);
			measured1 = hvvi->MeasureAverageDifferential(slot, HI, LO, HVVI_RANGE_10V, 200, 10e-6);

			hvvi->SetVoltage (slot, HI, 75.0, HVVI_RANGE_100V, bandWidth);
			hvvi->WaitWithSlotWrite(1000 * 4, slot);
			measured2 = hvvi->MeasureAverageDifferential(slot, HI, LO, HVVI_RANGE_10V, 200, 10e-6);

			hvvi->WriteRegister (slot, ANALOG_CMR_DAC, 0x0000); 
			hvvi->WaitWithSlotWrite(1000 * 4, slot);
			cmr_min = hvvi->MeasureAverageDifferential(slot, HI, LO, HVVI_RANGE_10V, 200, 10e-6);

			hvvi->WriteRegister (slot, ANALOG_CMR_DAC, 0xFFF0); 
			hvvi->WaitWithSlotWrite(1000 * 4, slot);
			cmr_max = hvvi->MeasureAverageDifferential(slot, HI, LO, HVVI_RANGE_10V, 200, 10e-6);

			cmr_gain = (cmr_max - cmr_min) / 0xFFF0; // volts per bit
			cmr_val = (int)(((measured1 - measured2) / cmr_gain));
			cmr_val += 0x8000;
			hvvi->WriteRegister (slot, ANALOG_CMR_DAC, cmr_val);
			hvvi->WaitWithSlotWrite(1000 * 1, slot);
			measured3 = hvvi->MeasureAverageDifferential(slot, HI, LO, HVVI_RANGE_10V, 200, 10e-6);

			hvvi->SetVoltage (slot, HI, 0.0, HVVI_RANGE_100V, bandWidth);
			hvvi->WriteRegister (slot, ANALOG_CMR_DAC, 0x8000);
			hvvi->WaitWithSlotWrite(1000 * 3, slot);
			if (HI != LO)
			{
				hvvi->SetRelays(slot, HI, HVVI_RELAY_OPEN, HVVI_RELAY_CALIBRATION);
				hvvi->SetRelays(slot, LO, HVVI_RELAY_OPEN, HVVI_RELAY_CALIBRATION);
				hvvi->WaitWithSlotWrite(600, slot);
				hvvi->SetVoltage (slot, LO, 0.0, HVVI_RANGE_100V, bandWidth);
				hvvi->SetIClamps  (slot, LO, 20.0, -20.0, HVVI_RANGE_5MA);
				hvvi->WaitWithSlotWrite(100, slot);
				hvvi->GateOff(slot, LO);
			}

			hvvi->SetAnalogCMR(slot, HI-1, LO-1, cmr_val);

			passFlag &= tester->DLog ((LO == 1) ? abs(HVVICAL_AUTONUM) : HVVICAL_AUTONUM,"DIFF Amp  0V", measured1, -0.2, 0.2,U_V, comment, slot, HI);
			passFlag &= tester->DLog (HVVICAL_AUTONUM,"DIFF Amp 75V", measured3, -0.2, 0.2,U_V, comment, slot, HI);
		} // LO loop
		hvvi->GateOff(slot, HI);
		hvvi->WaitWithSlotWrite(10, slot);
	} // HI loop
	hvvi->WaitWithSlotWrite(10, slot);
	g_passFlag &= passFlag;
	return passFlag;
}


bool CalMeasureVoltage (UINT slot)
{
	double 	measuredOffset, measuredOffsetDiff;
	double	measured1, 		measured2;
	double	measuredDiff1, 	measuredDiff2;
	double 	meterMeasuredOffset, meterMeasured1, meterMeasured2;
	double	maxRange;
	char comment[512];
	double bandWidth = 20.9 KHz;
	const unsigned int dmmDelay = 12000;

    // Originally the full range checking  was available only when the
	// FactoryTestMode was enabled. It is all time required now.
	BOOL enableOverRangeTest  = TRUE;

	BOOL passFlag = TRUE;
	double offset = 0.0;
	double gain = 1.0;
	double offsetDiff 	= 0.0;
	double gainDiff 	= 1.0;
	int channels = hvvi->ChannelCount(slot);

	CalSuperDiffAmp ( slot);

	tester->DLogTestTitle("Measure Voltage");

#if 0
	printf( "\n\t ###########  CalMeasureVoltage : \n" );
#endif

	for (int i = 1 ; i <= channels ; i++)
	{
		// SPR127081
		int	 test_count = 0;

   		ConnectVCalRelayToMeter (slot, i);
		HvviConnectLocalGroundSense (slot, HVVI_RELAY_CLOSE);
		hvvi->WaitForPulseReady(slot, i);
		hvvi->GateOn(slot, i);
		DcvMeter::Measure_Range previousRange = DcvMeter::DCVM_NULL_RANGE;
		for (int j = HVVI_RANGE_100V ; j <= HVVI_RANGE_2P5V ; j++)
		{
			if (hvvi->IsMVRangeValid(slot, (HVVI_RANGES) j))
			{ 
				if (previousRange != getDmmRange((HVVI_RANGES) j))
				{
					hdwDelay(dmmDelay);
					ConfigMeterMeasureVoltage ((HVVI_RANGES) j);
					previousRange = getDmmRange((HVVI_RANGES) j);
				}
                int numAverages =  500;

				// Calibration relays and HP.
				maxRange = hvvi->MVRangeMaximum((HVVI_RANGES) j);
				snprintf(comment,sizeof(comment),"%s", GetRangeString((HVVI_RANGES) j));
				HVVI_RANGES setRange = (HVVI_RANGES) j;
				/*  measure V */
				hvvi->SetIClamps  (slot, i, 50.0, -50.0, HVVI_RANGE_5MA);
				hvvi->SetVClamps  (slot, i, maxRange, -maxRange, HVVI_RANGE_100V);
				hvvi->SetVoltage (slot, i, 0.0, setRange, bandWidth);
				hdwDelay(1000 * 6);
				MeterMeasure ();//  Dummy measurement to stabilize.
				meterMeasuredOffset = MeterMeasure ();
				// hvvi->MeasureVoltage (slot, i, &measuredOffset, (HVVI_RANGES) j, 1, 1);
				measuredOffset 		= hvvi->MeasureAverageVoltage( slot, i, (HVVI_RANGES) j, numAverages);
				if (g_sysPhx) //phx system
					measuredOffsetDiff 	= hvvi->MeasureAverageDifferential(slot, i, -1, (HVVI_RANGES) j, numAverages, 10.0e-6);

				hvvi->SetVoltage  (slot, i, maxRange, setRange, bandWidth);
				hdwDelay(1000 * 6);
				MeterMeasure ();//  Dummy measurement to stabilize.
				meterMeasured1 = MeterMeasure ();
				measured1 = hvvi->MeasureAverageVoltage( slot, i, (HVVI_RANGES) j, numAverages);
				if (g_sysPhx) //phx system
					measuredDiff1 	= hvvi->MeasureAverageDifferential(slot, i, -1, (HVVI_RANGES) j, numAverages, 10.0e-6);

				if ( j == HVVI_RANGE_100V || j == HVVI_RANGE_50V )
				{
					hvvi->SetVoltage  (slot, i, -40.0, (HVVI_RANGES) j, bandWidth);
				}
				else
				{
					hvvi->SetVoltage  (slot, i, -maxRange, (HVVI_RANGES) j, bandWidth);
				}
				hdwDelay(1000 * 6);
				MeterMeasure ();//  Dummy measurement to stabilize.
				meterMeasured2 = MeterMeasure ();
				measured2 = hvvi->MeasureAverageVoltage( slot, i, (HVVI_RANGES) j, numAverages);
				if (g_sysPhx) //phx system
				{
					measuredDiff2 	= hvvi->MeasureAverageDifferential(slot, i, -1, (HVVI_RANGES) j, numAverages, 10.0e-6);
					gainDiff 		= CalculateGain (meterMeasured1 - meterMeasured2, measuredDiff1 - measuredDiff2);
					offsetDiff		= measuredOffsetDiff - (meterMeasuredOffset / gainDiff);
				}

				hvvi->SetVoltage  (slot, i, 0.0, setRange, bandWidth);
				gain = CalculateGain (meterMeasured1 - meterMeasured2, measured1 - measured2);
                offset = measuredOffset - (meterMeasuredOffset / gain);
				if (!g_sysPhx) //x-series
				{
					hvvi->SetMeasureGain  (slot, i, (HVVI_RANGES) j, gain);
					hvvi->SetMeasureOffset(slot, i, (HVVI_RANGES) j, offset);
				}
				else //phx system
				{
					hvvi->SetMeasureGain  (slot, i, (HVVI_RANGES)( j + HVVI_RANGE_MAX ), gain);
					hvvi->SetMeasureOffset(slot, i, (HVVI_RANGES)( j + HVVI_RANGE_MAX ), offset);
					hvvi->SetMeasureGain  (slot, i, (HVVI_RANGES) j, gainDiff);
					hvvi->SetMeasureOffset(slot, i, (HVVI_RANGES) j, offsetDiff);
				}

#if 0
				printf( "\t\t  ## V ## sl %4d ch %3d : range %3d ::  offset %12.6f   meter  %12.6f  meas   %12.6f\n", 									slot, i, j, offset, 	meterMeasuredOffset,	measuredOffset ); 
				printf( "\t\t          sl %4d ch %3d : range %3d ::  gain   %12.6f   meter1 %12.6f  meter2 %12.6f :: meas1 %12.6f  meas2 %12.6f\n", 	slot, i, j, gain, 		meterMeasured1, 		meterMeasured2, measured1, measured2 ); 
				printf( "\t\t       ++ sl %4d ch %3d : range %3d ::  offset %12.6f   meter  %12.6f  meas   %12.6f\n", 									slot, i, j, offsetDiff, meterMeasuredOffset, 	measuredOffsetDiff ); 
				printf( "\t\t          sl %4d ch %3d : range %3d ::  gain   %12.6f   meter1 %12.6f  meter2 %12.6f :: meas1 %12.6f  meas2 %12.6f\n\n",	slot, i, j, gainDiff, 	meterMeasured1, 		meterMeasured2, measuredDiff1, measuredDiff2 ); 
#endif

				passFlag &= tester->DLog (abs(HVVICAL_AUTONUM) * (test_count * 4 + 1),"Measure Voltage Gain", gain, 0.9, 1.2, U_NULL, comment, slot, i);
				passFlag &= tester->DLog (HVVICAL_AUTONUM,"Measure Voltage Offset", offset, -0.5, 0.5,U_V, comment, slot, i);

				// SPR 127081 begin
				if (enableOverRangeTest)
				{
					//*******************************************************************
					//*  For the ideal case of measure voltage
					//*  The ADC value for +(max_voltage_for_the range)	===> 0x8000
					//*  The ADC value of positive one LSB				===> 0xFFFF
					//*  The ADC value for 0 							===> 0x0000
					//*  The ADC value of negative one LSB				===> 0x0001
					//*  The ADC value for -(max_voltage_for the_range)	===> 0x7FFF
					//*
					//*  The equation is derived from device driver ScaleVoltageFifoValue() of
					//*  /vobs/test_scape/Source/IDrivers/Hvvi/HvviIDriver.cpp.
					//*  The code must be updated, if the device driver changes the equation.
					//******************************************************************
					double Umax_rng = hvvi->MVRangeMaximum((HVVI_RANGES) j);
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

					passFlag &= tester->DLog (abs(HVVICAL_AUTONUM) * (test_count * 4 + 31),"ADC value for range maximum", dac_count, 1, 65534, U_NULL, comment, slot, i);

					// for -(max_voltage_for_the range)
					if ((j == HVVI_RANGE_100V || j == HVVI_RANGE_50V) && !g_sysPhx)
					{
						set_val   = (-40.0 / gain) + offset;
					}
					else
					{
						set_val   = (-Umax_rng / gain) + offset;
					}
					count     = (int)(set_val / resolution);
					dac_count = count + 32768;

					passFlag &= tester->DLog (HVVICAL_AUTONUM,"ADC value for range minimum", dac_count, 1, 65534, U_NULL, comment, slot, i);
				}
				// SPR 127081 end

				// Checking differential voltage measure calibration data
				if (g_sysPhx) //phx system
				{
					passFlag &= tester->DLog (abs(HVVICAL_AUTONUM) * (test_count * 4 + 3),"Differential Measure Voltage Gain", gainDiff, 0.9, 1.2, U_NULL, comment, slot, i);
					passFlag &= tester->DLog (HVVICAL_AUTONUM,"Differential Measure Voltage Offset", offsetDiff, -0.5, 0.5,U_V, comment, slot, i);

					if (enableOverRangeTest)
					{
						double Umax_rng = hvvi->MVRangeMaximum((HVVI_RANGES) j);
						double Umax_ADC = HvviGetRangeFullScale((HVVI_RANGES) j, HVVI_FULL_SCALE_MAIN_MEASURE);
						double resolution = (Umax_ADC * 2) / ((double)0xFFFF);
						// for +(max_voltage_for_the range)
						double set_val    = (Umax_rng / gainDiff) + offsetDiff;
						int    count      = (int)(set_val / resolution);
						int    dac_count  = count + 32768;

						passFlag &= tester->DLog (abs(HVVICAL_AUTONUM) * (test_count * 4 + 33),"ADC value for range maximum", dac_count, 1, 65534, U_NULL, comment, slot, i);

						set_val   = (-Umax_rng / gainDiff) + offsetDiff;
						count     = (int)(set_val / resolution);
						dac_count = count + 32768;

						passFlag &= tester->DLog (HVVICAL_AUTONUM,"ADC value for range minimum", dac_count, 1, 65534, U_NULL, comment, slot, i);
					}
				}

				test_count++;
			}
		}
		hvvi->GateOff(slot, i);
		OpenCalRelay (slot, i);
	}

	// CalSuperDiffAmp ( slot);

	g_passFlag &= passFlag;
	return passFlag;
}
