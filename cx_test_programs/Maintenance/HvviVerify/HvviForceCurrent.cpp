/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "TestExecApi.h"
#include "HvviVerify.h"

#include "Hvvi/HvviIDriver.h"
#include <Multipliers.h>       // For mA, uA, etc.  Should be last #include

extern bool g_sysPhx;

static double MeasureSmallCurrent(UINT slot, int pin, double current, HVVI_RANGES range)
{   // Measure current on 50uA and 5uA ranges.  Meter does not have the resolution.
    double averageSum = 0.0;
	double bandWidth = 20.9 KHz;
	hvvi->WaitWithSlotWrite(1000 * 1, slot);
	hvvi->SetRelays(slot, pin,  HVVI_RELAY_CLOSE,  HVVI_RELAY_CALIBRATION);
	hvvi->WaitWithSlotWrite(1000 * 1, slot);
    int channels = hvvi->ChannelCount(slot);
	hvvi->SetIClamps(slot, pin, 100.0, -100.0, range);
	hvvi->SetVClamps(slot, pin, 3.0, -3.0, HVVI_RANGE_100V);

    for (int i = 1 ; i <=channels ; i++)
    {
        if (i != pin)
        {
			hvvi->WaitWithSlotWrite(1000 * 1, slot);
            hvvi->SetRelays(slot, i,  HVVI_RELAY_CLOSE,  HVVI_RELAY_CALIBRATION);
			hvvi->WaitWithSlotWrite(1000 * 1, slot);
			hvvi->SetIClamps (slot, i, 109.0, -109.0, range);
			hvvi->SetVClamps (slot, i, 3.0, -3.0, HVVI_RANGE_100V);
			hvvi->SetCurrent(slot, pin, current, range, bandWidth);
			hvvi->WaitWithSlotWrite(1000 * 25, slot);
            averageSum -= hvvi->MeasureAverageCurrent(slot, i, 1000, 7e-6);
			hvvi->SetCurrent(slot, pin, 0.0, range, bandWidth);
            hvvi->SetRelays(slot, i,  HVVI_RELAY_OPEN,  HVVI_RELAY_CALIBRATION);
			hvvi->WaitWithSlotWrite(1000 * 1, slot);
        }
    }

    hvvi->SetRelays(slot, pin,  HVVI_RELAY_OPEN,  HVVI_RELAY_CALIBRATION);
    return averageSum / (channels - 1);
}

bool VerifyForceCurrent (UINT slot)
{
	BOOL passFlag = TRUE;
    double HPmeasured1;
    char comment[512];
	double bandWidth = 20.9 KHz;
    double current, posCurrent;
    double maxRange;
    double rangeSpec;
    double valueSpec;
    double fullSpec;
	STI_UNITS units;
	int j;
	int maxRails = (g_sysPhx) ? HVVI_RAIL_FULL : HVVI_RAIL_POSITIVE;

	// 10 msec is the minimum safe delay based on shmoo analysis.  We use 12
	// msec here for margin.
	const unsigned int dmmDelay = 12000;

	const char * testName = "hvvi_vrf: Force Current";
    tester->DLogTestTitle (testName);

    // Use parameter to determine looping.
	int testID;
    int startChannel = 1;
    int lastChannel  = hvvi->ChannelCount(slot);
    int channelParm  = GetChannelParameter(slot);
    if (channelParm)
        startChannel = lastChannel = channelParm;
    int startRange = HVVI_RANGE_50MA; // 500MA ??
    int lastRange  = HVVI_RANGE_500UA;
    int rangeParm  = GetHIRangeParameter(slot);
    if (rangeParm >= 0)
        startRange = lastRange = rangeParm;

    for (int k = startChannel ; k <= lastChannel ; k++)
        hvvi->GateOff(slot, k);

    double specMultiplier = GetSpecMultiplier();
   	for (int i = startChannel ; i <= lastChannel ; i++)
    { 
		hvvi->SetIClamps (slot, i, 10.0, -10.0, HVVI_RANGE_5MA);
		hvvi->SetVClamps (slot, i, 3.0, -3.0, HVVI_RANGE_100V);
		hvvi->SetCurrent(slot, i, 0.0, HVVI_RANGE_5MA, bandWidth);

    	ConnectICalRelayToMeter (slot, i);
		HvviConnectLocalGroundSense (slot, HVVI_RELAY_CLOSE);
		hvvi->WaitForPulseReady(slot, i);
		hvvi->GateOn(slot, i);
		//	hvvi->WaitWithSlotWrite(1000 * 1, slot);
		//	hvvi->ClearGateAlarms( slot);

		for (j = startRange ; j <= lastRange ; j++)
		{ 
			units = U_mA;
	        maxRange = hvvi->RangeMaximum((HVVI_RANGES) j);
		    rangeSpec = maxRange * IRANGE_SPEC;
			if (hvvi->IsRangeValid(slot, (HVVI_RANGES) j))
            {
				ConfigMeterMeasureCurrent ((HVVI_RANGES) j);
				for (int l = HVVI_RAIL_POSITIVE ; l <= maxRails ; l++)
				{
					if (g_sysPhx) //phx system
						hvvi->SetPowerRails(slot, i, (HVVI_POWER_RAIL) l);
					hvvi->SetIClamps(slot, i, 10.0, -10.0, (HVVI_RANGES) j);
					hvvi->SetVClamps(slot, i, 4.0, -4.0, HVVI_RANGE_100V);
					for (int k = -VERIFY_RESOLUTION ; k <= VERIFY_RESOLUTION ; k++)
					{
						current = (maxRange * k) / VERIFY_RESOLUTION;

						if (j == HVVI_RANGE_500MA)
							current = current/12.5; // ?? 40mA continuous
						posCurrent = current;
						if (posCurrent < 0.0)
							posCurrent = - posCurrent;
						valueSpec = posCurrent * IVAL_SPEC;
						if (j == HVVI_RANGE_500MA)
							valueSpec = posCurrent * BIG_IVAL_SPEC;
						if (j == HVVI_RANGE_500UA)
						{
							valueSpec = posCurrent * SMALL_IVAL_SPEC;
							units = U_uA;   //  SPR 106334
						} else {
							units = U_mA;
						}
						hvvi->SetCurrent(slot, i, current, (HVVI_RANGES) j, bandWidth);
						hvvi->WaitWithSlotWrite(dmmDelay, slot);
						HPmeasured1 = MeterMeasure ();

						if (!g_sysPhx) //x-series
		    	            sprintf(comment,"%s current %g", GetRangeString((HVVI_RANGES) j), current);
						else //phx system
		    	            sprintf(comment,"%s, %s, current %g", GetRangeString((HVVI_RANGES) j), GetRailsString((HVVI_POWER_RAIL) l), current);
    
						fullSpec = rangeSpec + valueSpec;
						fullSpec *= specMultiplier;

						if (k == -VERIFY_RESOLUTION)
							testID = abs(HVVIVRF_AUTONUM) * 5 * (j-startRange+1) + l;
						else
							testID = HVVIVRF_AUTONUM;

						passFlag &= tester->DLog (testID,"IForce", HPmeasured1,
								current - fullSpec, current + fullSpec, units, comment, slot, i);
					}
					hvvi->SetIClamps (slot, i, 10.0, -10.0, HVVI_RANGE_5MA);
					hvvi->SetVClamps (slot, i, 4.0, -4.0, HVVI_RANGE_100V);
					hvvi->SetCurrent(slot, i, 0.0, (HVVI_RANGES) j, bandWidth);
					hvvi->WaitWithSlotWrite(1000 * 1, slot);
					// hvvi->SetVoltage (slot, i, 0.0, HVVI_RANGE_10V, bandWidth);
				}
            }
		} // range loop

		units = U_mA;
		hvvi->SetCurrent(slot, i, 0.0, HVVI_RANGE_50MA, bandWidth);
		hvvi->SetVClamps (slot, i, 4.0, -4.0, HVVI_RANGE_100V);
		hvvi->WaitWithSlotWrite(1000 * 1, slot);
		j = HVVI_RANGE_500MA;
		current = 35e-3;

		maxRange = hvvi->RangeMaximum((HVVI_RANGES) j);
	    rangeSpec = maxRange * IRANGE_SPEC;
		valueSpec = current * BIG_IVAL_SPEC;    
		fullSpec = rangeSpec + valueSpec;
		fullSpec *= specMultiplier;

		ConfigMeterMeasureCurrent ((HVVI_RANGES) j);
		for (int l = HVVI_RAIL_POSITIVE ; l <= maxRails ; l++)
		{
			if (g_sysPhx) //phx system
				hvvi->SetPowerRails(slot, i, (HVVI_POWER_RAIL) l);
			hvvi->SetCurrent(slot, i, current, (HVVI_RANGES) j, bandWidth);
			hvvi->WaitWithSlotWrite(dmmDelay, slot);
			HPmeasured1 = MeterMeasure ();

			if (!g_sysPhx) //x-series
				sprintf(comment,"%s current %g", GetRangeString((HVVI_RANGES) j), current);
			else //phx system
				sprintf(comment,"%s, %s, current %g", GetRangeString((HVVI_RANGES) j), GetRailsString((HVVI_POWER_RAIL) l), current);

			passFlag &= tester->DLog (abs(HVVIVRF_AUTONUM) * 20 + l, "IForce", HPmeasured1,
							current - fullSpec, current + fullSpec, units, comment, slot, i);

			current = -current;
			hvvi->SetCurrent(slot, i, current, (HVVI_RANGES) j, bandWidth);
			hvvi->WaitWithSlotWrite(dmmDelay, slot);
			HPmeasured1 = MeterMeasure ();

			if (!g_sysPhx) //x-series
				sprintf(comment,"%s current %g", GetRangeString((HVVI_RANGES) j), current);
			else //phx system
			{
				sprintf(comment,"%s, %s, current %g", GetRangeString((HVVI_RANGES) j), GetRailsString((HVVI_POWER_RAIL) l), current);
			}
			passFlag &= tester->DLog (abs(HVVIVRF_AUTONUM) * 21 + l,"IForce", HPmeasured1,
							current - fullSpec, current + fullSpec, units, comment, slot, i);
			current = -current;
		}

		hvvi->GateOff(slot, i);
        OpenCalRelay (slot, i);
		if (g_sysPhx) //phx system
			hvvi->SetPowerRails (slot, i, (HVVI_POWER_RAIL) HVVI_RAIL_POSITIVE);
    } // i loop

	g_passFlag &= passFlag;
	return passFlag;
}

bool VerifySmallForceCurrent (UINT slot)
{
	BOOL passFlag = TRUE;
    double measured;
    char comment[512];
	double bandWidth = 20.9 KHz;
    double current, posCurrent;
    double maxRange;
    double rangeSpec;
    double valueSpec;
    double fullSpec;
	int i,j,k;
	int maxRails = (g_sysPhx) ? HVVI_RAIL_FULL : HVVI_RAIL_POSITIVE;

	const char * testName = "hvvi_vrf: Force Small Current";
    tester->DLogTestTitle (testName);

    // Use parameter to determine looping.
	int testID;
    int startChannel = 1;
    int lastChannel  = hvvi->ChannelCount(slot);
    int channelParm  = GetChannelParameter(slot);
    if (channelParm)
        startChannel = lastChannel = channelParm;
    int startRange = HVVI_RANGE_50UA;
    int lastRange  = HVVI_RANGE_5UA;
    int rangeParm  = GetSIRangeParameter(slot);
    if (rangeParm >= 0)
        startRange = lastRange = rangeParm;

    double specMultiplier = GetSpecMultiplier();
	//	hvvi->WaitWithSlotWrite(1000 * 100, slot);

	for (i = startChannel ; i <= lastChannel ; i++) {
		hvvi->WaitForPulseReady(slot, i);
		hvvi->SetIClamps(slot, i, 100.0, -100.0, HVVI_RANGE_50UA);
		hvvi->SetVClamps(slot, i, 3.0, -3.0, HVVI_RANGE_100V);
		hvvi->SetVoltage (slot, i, 0.0, HVVI_RANGE_10V, bandWidth);
	}

    // hvvi->SetRelays(slot, 1,  HVVI_RELAY_CLOSE,  HVVI_RELAY_CALIBRATION);
    // hvvi->SetRelays(slot, 2,  HVVI_RELAY_CLOSE,  HVVI_RELAY_CALIBRATION);
	// hvvi->WaitForPulseReady(slot, 1);
	// hvvi->WaitForPulseReady(slot, 2);
    hvvi->GateOn(slot);

	for (j = startRange ; j <= lastRange ; j++)
    { 
        maxRange = hvvi->RangeMaximum((HVVI_RANGES) j);
        rangeSpec = maxRange * IRANGE_SPEC;
        if (hvvi->IsRangeValid(slot, (HVVI_RANGES) j))
            for (i = startChannel ; i <= lastChannel ; i++)
            {
				for (int l = HVVI_RAIL_POSITIVE ; l <= maxRails ; l++)
				{
					if (g_sysPhx) //phx system
						hvvi->SetPowerRails(slot, i, (HVVI_POWER_RAIL) l);
					hvvi->SetIClamps(slot, i, 100.0, -100.0, (HVVI_RANGES) j);
					hvvi->SetVClamps(slot, i, 3.0, -3.0, HVVI_RANGE_100V);
					for (k = -VERIFY_RESOLUTION ; k <= VERIFY_RESOLUTION ; k++)
					{
						current = (maxRange * k) / VERIFY_RESOLUTION;
						// current *= 0.9;  // ????
						posCurrent = current;
						if (posCurrent < 0.0)
							posCurrent = - posCurrent;
						valueSpec = posCurrent * SMALL_IVAL_SPEC;

						hvvi->SetIClamps (slot, i, 100.0, -100.0, (HVVI_RANGES) j);
						hvvi->SetVClamps (slot, i, 3.0, -3.0,HVVI_RANGE_100V);
						hvvi->SetVoltage(slot, i, 0.0, HVVI_RANGE_10V, bandWidth);
//						hvvi->WaitWithSlotWrite(1000 * 100, slot);
						measured = MeasureSmallCurrent (slot, i, current, (HVVI_RANGES) j);
						if (!g_sysPhx) //x-series
							sprintf(comment,"%s current %g", GetRangeString((HVVI_RANGES) j), current);
						else //phx system
							sprintf(comment,"%s, %s, current %g", GetRangeString((HVVI_RANGES) j), GetRailsString((HVVI_POWER_RAIL) l), current);

						fullSpec = rangeSpec + valueSpec;
						fullSpec *= specMultiplier;

						if (k == -VERIFY_RESOLUTION)
							testID = abs(HVVIVRF_AUTONUM) * 8 * (j-startRange+1) + l;
						else
							testID = HVVIVRF_AUTONUM;

						passFlag &= tester->DLog (testID,"IForce", measured,
								current - fullSpec, current + fullSpec, U_uA, comment, slot, i);
					}
					hvvi->SetVoltage(slot, i, 0.0, HVVI_RANGE_10V, bandWidth);
				}
				if (g_sysPhx) //phx system
					hvvi->SetPowerRails (slot, i, (HVVI_POWER_RAIL) HVVI_RAIL_POSITIVE);
            }
    }

    hvvi->GateOff(slot);
    // hvvi->SetRelays(slot, 1,  HVVI_RELAY_OPEN,  HVVI_RELAY_CALIBRATION);
    // hvvi->SetRelays(slot, 2,  HVVI_RELAY_OPEN,  HVVI_RELAY_CALIBRATION);

	g_passFlag &= passFlag;
	return passFlag;
}

