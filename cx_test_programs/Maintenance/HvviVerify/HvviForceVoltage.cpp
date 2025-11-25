/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "TestExecApi.h"
#include "HvviVerify.h"

#include "Hvvi/HvviIDriver.h"
#include "Multipliers.h"       // For mA, uA, etc.  Should be last #include

extern bool g_sysPhx;

bool VerifyForceVoltage (UINT slot)
{
	BOOL passFlag = TRUE;
    double HPmeasured1;
    char message[512];
	double bandWidth = 20.9 KHz;
	double voltage, posVoltage;

	const char * testName = "hvvi_vrf: Force Voltage";
    tester->DLogTestTitle (testName);

    // Use parameter to determine looping.
    int startChannel = 1, testID;
    int lastChannel  = hvvi->ChannelCount(slot);
    int channelParm  = GetChannelParameter(slot);
    if (channelParm)
        startChannel = lastChannel = channelParm;
    int startRange = HVVI_RANGE_100V;
    int lastRange  = HVVI_RANGE_2P5V;
    int rangeParm  = GetVRangeParameter(slot);
    if (rangeParm >= 0)
        startRange = lastRange = rangeParm;

    double specMultiplier = GetSpecMultiplier();
    double maxRange;
    double rangeSpec;
    double valueSpec;
    double fullSpec;
	double maxValue, minValue;
	int maxRails = (g_sysPhx) ? HVVI_RAIL_FULL : HVVI_RAIL_POSITIVE;

   	for (int i = startChannel ; i <= lastChannel ; i++)
    {
	    ConnectVCalRelayToMeter (slot, i);
		HvviConnectLocalGroundSense (slot, HVVI_RELAY_CLOSE);
		hvvi->WaitForPulseReady(slot, i);
		hvvi->GateOn(slot, i);
		DcvMeter::Measure_Range previousRange = DcvMeter::DCVM_NULL_RANGE;
		// 10 msec is the minimum safe delay based on shmoo analysis.  We use 12
		// msec here for margin.
		const unsigned int dmmDelay = 12000;
		for (int j = startRange ; j <= lastRange ; j++)
		{
			if (hvvi->IsVRangeValid(slot, (HVVI_RANGES) j))
            {
				// if (j != HVVI_RANGE_X50_MOD_POS && j != HVVI_RANGE_X50_MOD_NEG)
				if ( ! ( j == HVVI_RANGE_X50_MOD_POS || j == HVVI_RANGE_X50_MOD_NEG 
					  || j == HVVI_RANGE_X5_MOD_POS  || j == HVVI_RANGE_X5_MOD_NEG))
				{
					if (previousRange != getDmmRange((HVVI_RANGES) j))
					{
						ConfigMeterMeasureVoltage ((HVVI_RANGES) j, 0.1);
						previousRange = getDmmRange((HVVI_RANGES) j);
					}
		            maxRange = hvvi->RangeMaximum((HVVI_RANGES) j);
			        rangeSpec = maxRange * VRANGE_SPEC;
          			hvvi->SetIClamps(slot, i, 20.0, -20.0, HVVI_RANGE_5MA);
          			hvvi->SetVClamps(slot, i, maxRange, -maxRange, HVVI_RANGE_100V);
					for (int l = HVVI_RAIL_POSITIVE ; l <= maxRails ; l++)
					{
						if (g_sysPhx) //phx system
							hvvi->SetPowerRails(slot, i, (HVVI_POWER_RAIL) l);
						hvvi->RailsMaxMin((HVVI_POWER_RAIL) l, maxValue, minValue);
						for (int k = -VERIFY_RESOLUTION ; k <= VERIFY_RESOLUTION ; k++)
						{
							voltage = (maxRange * k) / VERIFY_RESOLUTION;
							if (voltage > maxValue)
								voltage = maxValue;
							if (voltage < minValue)
								voltage = minValue;
						
							posVoltage = voltage;
							if (posVoltage < 0.0)
								posVoltage = - posVoltage;

							valueSpec = posVoltage * VVAL_SPEC;
							MeterSetVoltageRange ((HVVI_RANGES) j);
							hvvi->SetVoltage  (slot, i, voltage, (HVVI_RANGES) j, bandWidth);
							hdwDelay(dmmDelay);

							//The following is needed to get a stable measurement at the 100V. It is a one time wait to get the instrument settled when measuring the 100v.
							// After some experiments with looping on measurments it was found that 100mS delay will give a stable reading.
							// setting the delay for 150mS to be safe.
							MeterMeasure (); // Dummy measurement to set the meter to the right range (ie: 10v to 100v)
							if (voltage==100.0){ // do this on 100V measurement per channel. 
								hdwDelay(150000); // Settling delay of 150ms
							}
	
							HPmeasured1 = MeterMeasure ();
							if (!g_sysPhx) //x-series
								sprintf(message,"%s volts %g", GetRangeString((HVVI_RANGES) j), voltage);
							else //phx system
								sprintf(message,"%s, %s, volts %g", GetRangeString((HVVI_RANGES) j), GetRailsString((HVVI_POWER_RAIL) l), voltage);
							fullSpec = rangeSpec + valueSpec;
							fullSpec *= specMultiplier;

							if (k == -VERIFY_RESOLUTION)
								testID = (abs(HVVIVRF_AUTONUM))*5*(j-startRange+1) + l;
							else
								testID = HVVIVRF_AUTONUM;

							passFlag &= tester->DLog (testID,"VForce", HPmeasured1,
									voltage - fullSpec, voltage + fullSpec, U_V, message, slot, i);
						}
						hvvi->SetVoltage  (slot, i, 0.0, (HVVI_RANGES) j, bandWidth);
					}
				}
            }
		}
		hvvi->GateOff(slot, i);
        OpenCalRelay (slot, i);
		if (g_sysPhx) //phx system
			hvvi->SetPowerRails (slot, i, (HVVI_POWER_RAIL) HVVI_RAIL_POSITIVE);
	}

	g_passFlag &= passFlag;
	return passFlag;
}
