/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "TestExecApi.h"
#include "HvviCalibration.h"

#include "Hvvi/HvviIDriver.h"
#include "Multipliers.h"       // For mA, uA, etc.  Should be last #include
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"

extern bool g_sysPhx;
using namespace LTXC;

// A hardware-synchronized delay utility.
// Args:
//   dly - requested delay, in microseconds
void hdwDelay(unsigned dly)
{
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());
	Core::HwStatus::TagPtr tag = reg.getTag(dly);
	reg.waitForTag(tag);
}

bool CalForceVoltage (UINT slot)
{
	double measuredMin, measuredMax, maxRange;
	double maxValue, minValue, rangeSize;
	double hundredVGain[HVVI_PINS][HVVI_RAIL_MAX];
	double hundredVOffset[HVVI_PINS][HVVI_RAIL_MAX];
	char comment[512];

    // Originally the full range checking  was available only when the
	// FactoryTestMode was enabled. It is all time required now.
	BOOL enableOverRangeTest  = TRUE;

	BOOL passFlag = TRUE;
	double offset = 0.0;
	double gain = 1.0;
	double bandWidth = 20.9 KHz;
	int channels = hvvi->ChannelCount(slot);
	int maxRails = (g_sysPhx) ? HVVI_RAIL_FULL : HVVI_RAIL_POSITIVE;

	tester->DLogTestTitle("Force Voltage");

	for (int i = 1 ; i <= channels ; i++)
	{
		// SPR 127081
		int  test_count = 0;

		hundredVGain  [i - 1][0] = 1.0; // ???
		hundredVOffset[i - 1][0] = 0.0; // ???

		ConnectVCalRelayToMeter (slot, i);
		HvviConnectLocalGroundSense (slot, HVVI_RELAY_CLOSE);
		hvvi->WaitForPulseReady(slot, i);
		hvvi->GateOn(slot, i);
		DcvMeter::Measure_Range previousRange = DcvMeter::DCVM_NULL_RANGE;
		// 10 msec is the minimum safe delay based on shmoo analysis.  We use 12
		// msec here for margin.
		const unsigned int dmmDelay = 12000;
		for (int j = HVVI_RANGE_100V ; j <= HVVI_RANGE_2P5V ; j++)
		{
			if (hvvi->IsVRangeValid(slot, (HVVI_RANGES) j))
			{
				// Clear calibration values;
				maxRange = hvvi->RangeMaximum((HVVI_RANGES) j);
				for (int k = HVVI_RAIL_POSITIVE ; k <= maxRails ; k++)
				{
 				    if (!g_sysPhx) //x-series
				    	snprintf(comment,sizeof(comment),"%s", GetRangeString((HVVI_RANGES) j));
				    else //phx system
				    {
				    	snprintf(comment,sizeof(comment),"%s, %s", GetRangeString((HVVI_RANGES) j), GetRailsString((HVVI_POWER_RAIL) k));
				    	hvvi->SetPowerRails (slot, i, (HVVI_POWER_RAIL) k);
					hdwDelay(dmmDelay);
				    }

					if ( ! ( j == HVVI_RANGE_X50_MOD_POS || j == HVVI_RANGE_X50_MOD_NEG
							|| j == HVVI_RANGE_X5_MOD_POS  || j == HVVI_RANGE_X5_MOD_NEG))
					//if (j != HVVI_RANGE_X50_MOD_POS && j != HVVI_RANGE_X50_MOD_NEG)
					{
						if (previousRange != getDmmRange((HVVI_RANGES) j))
						{
							ConfigMeterMeasureVoltage ((HVVI_RANGES) j);
							previousRange = getDmmRange((HVVI_RANGES) j);
						}
						hvvi->RailsMaxMin ((HVVI_POWER_RAIL) k, maxValue, minValue);
						if (maxRange < maxValue)
							maxValue = maxRange;
						if (-maxRange > minValue)
							minValue = -maxRange;
						rangeSize = maxValue - minValue;

						hvvi->SetIClamps(slot, i, 20.0, -20.0, HVVI_RANGE_5MA);
						hvvi->SetVClamps(slot, i, maxRange, -maxRange, HVVI_RANGE_100V);
						MeterSetVoltageRange ((HVVI_RANGES) j);
						hdwDelay(dmmDelay);
						hvvi->SetVoltage  (slot, i, 0.0, (HVVI_RANGES) j, bandWidth);
						hdwDelay(dmmDelay);
						MeterMeasure ();//  Dummy measurement to stabilize.
						offset = MeterMeasure ();

						hvvi->SetVoltage  (slot, i, maxValue, (HVVI_RANGES) j, bandWidth);
						hdwDelay(dmmDelay);

						//The following is needed to get a stable measurement. It is a one time wait to get the instrument settled when measuring the 100v.
						// After some experiments with looping on measurments it was found that 100mS delay will give a stable reading.
						// setting the delay for 150mS to be safe.
						MeterMeasureVoltage ((HVVI_RANGES) j); // Dummy measurement to stabilize.
						if (j == HVVI_RANGE_100V){ // do this the 100V measurement per channel.
							hdwDelay(150000); // Settling delay of 150ms
						}

						measuredMax = MeterMeasure ();

						hvvi->SetVoltage  (slot, i, minValue, (HVVI_RANGES) j, bandWidth);
						hdwDelay(dmmDelay);
						MeterMeasure ();//  Dummy measurement to stabilize.
						measuredMin = MeterMeasure ();
						gain = CalculateGain (rangeSize, measuredMax - measuredMin);

						hvvi->SetVoltage  (slot, i, 0.0, (HVVI_RANGES) j);
						hdwDelay(dmmDelay);
					}
					else
					{
						gain   = hundredVGain  [i - 1][k];
						offset = hundredVOffset[i - 1][k];
					}

					//Set Calibration values.
					hvvi->SetForceGain  (slot, i, (HVVI_RANGES) j, gain, (HVVI_POWER_RAIL) k);
					hvvi->SetForceOffset(slot, i, (HVVI_RANGES) j, offset, (HVVI_POWER_RAIL) k);
					if (j == HVVI_RANGE_100V)
					{
						hundredVGain  [i - 1][k] = gain;
						hundredVOffset[i - 1][k] = offset;
					}

					if (!enableOverRangeTest)
					{
						passFlag &= tester->DLog ((j == HVVI_RANGE_100V && k == HVVI_RAIL_POSITIVE) ? abs(HVVICAL_AUTONUM) : HVVICAL_AUTONUM,"Force Voltage Gain", gain, 0.9, 1.1, U_NULL, comment, slot, i);
					}
					else
					{
						// SPR 127081
						passFlag &= tester->DLog (abs(HVVICAL_AUTONUM) * (test_count * 2 + 1) + k, "Force Voltage Gain", gain, 0.9, 1.1, U_NULL, comment, slot, i);
					}
					passFlag &= tester->DLog (HVVICAL_AUTONUM,"Force Voltage Offset", offset, -0.5, 0.5,U_V, comment, slot, i);

					// SPR 127081 begin
					if (enableOverRangeTest)
					{

						//*******************************************************************
						//*  For the ideal case of force voltage
						//*  The DAC value for +(max_voltage_for_the range)	===> 0x0000
						//*  The DAC value of positive one LSB				===> 0x7FFE
						//*  The DAC value for 0 							===> 0x7FFF
						//*  The DAC value of negative one LSB				===> 0x8000
						//*  The DAC value for -(max_voltage_for the_range)	===> 0xFFFF
						//*
						//*  The equation is derived from device driver ForceDac() of
						//*  /vobs/test_scape/Source/IDrivers/Hvvi/HvviIDriver.cpp.
						//*  The code must be updated, if the device driver changes the equation.
						//******************************************************************
						double Umax_DAC    = HvviGetRangeFullScale((HVVI_RANGES) j, HVVI_FULL_SCALE_FORCE);
						double resolution  = (Umax_DAC * 2) / ((double)0xFFFF);

						// For +(max_voltage_for_the_range)
						double set_val     = (maxValue - offset) * gain;
						int    count       = (int)(set_val / resolution);
						int    dac_count   = count + 32768 + 1;

						passFlag &= tester->DLog (abs(HVVICAL_AUTONUM) * (test_count * 2 + 31) + k, "DAC value for range maximum", dac_count, 0, 65535, U_NULL, comment, slot, i);

						// For -(max_voltage_for_the_range)
						set_val   = (minValue - offset) * gain;
						count     = (int)(set_val / resolution);
						dac_count = count + 32768 - 1;

						passFlag &= tester->DLog (HVVICAL_AUTONUM,"DAC value for range minimum", dac_count, 0, 65535, U_NULL, comment, slot, i);
					}
					// SPR 127081 end
				}
				test_count++;
			}
		}
		hvvi->GateOff(slot, i);
		OpenCalRelay (slot, i);
		HvviConnectLocalGroundSense (slot, HVVI_RELAY_OPEN);
	    if (g_sysPhx) //phx system
	    	hvvi->SetPowerRails (slot, i, (HVVI_POWER_RAIL) HVVI_RAIL_POSITIVE);
	}

	g_passFlag &= passFlag;
	return passFlag;
}

