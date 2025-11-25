/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "TestExecApi.h"
#include "HvviVerify.h"

#include "Hvvi/HvviIDriver.h"
#include <Multipliers.h>       // For mA, uA, etc.  Should be last #include

extern bool g_sysPhx;

bool VerifyGateOff (UINT slot)
{
    char comment[512];
    double bandWidth = 20.9 KHz;
    
    const char * testName = "hvvi_vrf: Gate Off";
    tester->DLogTestTitle (testName);

    int startChannel = 1;
    int lastChannel  = hvvi->ChannelCount(slot);
    int channelParm  = GetChannelParameter(slot);
    if (channelParm)
        startChannel = lastChannel = channelParm;

    BOOL passFlag = TRUE;
    double offset = 0.0;
    double offsetLimit;
    int i,j;
    int maxRails = (g_sysPhx) ? HVVI_RAIL_FULL : HVVI_RAIL_POSITIVE;

   	for (i = startChannel ; i <= lastChannel ; i++)
    {
		ConnectVCalRelayToMeter (slot, i);
		HvviConnectLocalGroundSense (slot, HVVI_RELAY_CLOSE);
		hvvi->WaitForPulseReady(slot, i);
		j = HVVI_RANGE_5MA ;
		if (hvvi->IsRangeValid(slot, (HVVI_RANGES) j))
       	{
            hvvi->SetIClamps (slot, i, 100.0, -100.0, (HVVI_RANGES) j);
            hvvi->SetVClamps (slot, i, 5.0, -5.0, HVVI_RANGE_100V);
            hvvi->SetCurrent(slot, i, 0.0, (HVVI_RANGES) j, bandWidth);
			hvvi->GateOff(slot, i, HVVI_GATEOFF_LOW_Z);
			offsetLimit = 2 mV;
			for (int k = HVVI_RAIL_POSITIVE ; k <= maxRails ; k++)
			{
				if (g_sysPhx) //phx system
					hvvi->SetPowerRails(slot, i, (HVVI_POWER_RAIL) k);
				hvvi->WaitWithSlotWrite(1000 * 2, slot);
				offset = MeterMeasureVoltage (HVVI_RANGE_2P5V);
    
				if (!g_sysPhx) //x-series
					sprintf(comment,"%s", GetRangeString((HVVI_RANGES) j));
				else //phx system
					sprintf(comment,"%s, %s", GetRangeString((HVVI_RANGES) j), GetRailsString((HVVI_POWER_RAIL) k));
				passFlag &= tester->DLog (abs(HVVIVRF_AUTONUM) + k,"Low Z Voltage Offset", offset, -offsetLimit, offsetLimit, U_mV, comment, slot, i);
			}
   		}
		ConnectICalRelayToMeter (slot, i);
		HvviConnectLocalGroundSense (slot, HVVI_RELAY_CLOSE);
//		for (j = HVVI_RANGE_500MA ; j <= HVVI_RANGE_500UA ; j++)
		if (hvvi->IsRangeValid(slot, (HVVI_RANGES) j))
       	{
			hvvi->SetIClamps (slot, i, 100.0, -100.0, (HVVI_RANGES) j);
  	        hvvi->SetVClamps (slot, i, 5.0, -5.0, HVVI_RANGE_100V);
   	        hvvi->SetCurrent(slot, i, 0.0, (HVVI_RANGES) j, bandWidth);
			hvvi->GateOff(slot, i, HVVI_GATEOFF_HIGH_Z);
			offsetLimit = hvvi->RangeMaximum((HVVI_RANGES) j) * 0.002; // 0.2%
			for (int k = HVVI_RAIL_POSITIVE ; k <= maxRails ; k++)
			{
				if (g_sysPhx) //phx system
					hvvi->SetPowerRails(slot, i, (HVVI_POWER_RAIL) k);
				hvvi->WaitWithSlotWrite(1000 * 2, slot);
				offset = MeterMeasureCurrent ((HVVI_RANGES) j);
    
				if (!g_sysPhx) //x-series
					sprintf(comment,"%s", GetRangeString((HVVI_RANGES) j));
				else //phx system
					sprintf(comment,"%s, %s", GetRangeString((HVVI_RANGES) j), GetRailsString((HVVI_POWER_RAIL) k));
				passFlag &= tester->DLog (abs(HVVIVRF_AUTONUM) * 2 + k,"High Z Current Offset", offset, -offsetLimit, offsetLimit, U_uA, comment, slot, i);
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

