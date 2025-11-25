/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "TestExecApi.h"
#include "HcoviVerify.h"
#include <Multipliers.h>       // For mA, uA, etc.  Should be last #include

bool VerifyDifferentialMeasure (UINT slot)
{
	BOOL passFlag = TRUE;
    double result, v1, v2, delta, deltaSpec;
    char comment[512];
    int startChannel1 = 1;
    int lastChannel1  = ovi->ChannelCount(slot);
    int channelParm  = GetDiffChannelParameter(slot, FALSE);
    if (channelParm)
        startChannel1 = lastChannel1 = channelParm;
    int startChannel2 = 1;
    int lastChannel2  = ovi->ChannelCount(slot);
    channelParm  = GetDiffChannelParameter(slot, TRUE);
    if (channelParm)
        startChannel2 = lastChannel2 = channelParm;
    int startRange = HCOVI_RANGE_8V;
    int lastRange  = HCOVI_RANGE_1V;
    int rangeParm  = GetMVRangeParameter(slot);
    if (rangeParm >= 0)
        startRange = lastRange = rangeParm;

    hcovi->GateOn(slot);

    tester->DLogTestTitle("HCOVI Verify Differential Measure");

    for (int k = startRange ; k <= lastRange ; k++)
    {
		HCOVI_RANGES setRange = HCOVI_RANGE_8V;
        if (hcovi->IsMVRangeValid(slot, (HCOVI_RANGES) k))
            for (int i = startChannel1 ; i <= lastChannel1 ; i++)
                for (int j = startChannel2 ; j <= lastChannel2 ; j++)
                    if (i != j)
                    {
                        sprintf (comment, "Channels %d and %d, range %s.", i, j, GetRangeString((HCOVI_RANGES) k));
                        v1 = hcovi->MVRangeMaximum((HCOVI_RANGES) k);
                        delta = v1 / 4.0;       // 25%
                        v2 = v1 - delta;
                        deltaSpec = delta / 10.0;
                        hcovi->SetCompensation (slot, i, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_10US);
                        hcovi->SetCompensation (slot, j, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_10US);
                    	hcovi->SetVoltage (slot, i, v1, 3.0 mA, -3.0 mA, HCOVI_RANGE_5MA, setRange);
                    	hcovi->SetVoltage (slot, j, v2, 3.0 mA, -3.0 mA, HCOVI_RANGE_5MA, setRange);
                        WaitmSec (10);
                    	result = hcovi->MeasureDifferential (slot, i, j, (HCOVI_RANGES) k);
                    	passFlag &=tester->DLog(abs(HCOVIVFY_AUTONUM)*k*2,"Measure Differential", result, delta - deltaSpec, delta + deltaSpec, U_V, comment, slot, j);
                
                        v1 = - delta;
                        v2 = 0.0;
                        hcovi->SetVoltage (slot, i, v1, 3.0 mA, -3.0 mA, HCOVI_RANGE_5MA, setRange);
                    	hcovi->SetVoltage (slot, j, v2, 3.0 mA, -3.0 mA, HCOVI_RANGE_5MA, setRange);
                    	WaitmSec (10);
                    	result = hcovi->MeasureDifferential (slot, i, j, (HCOVI_RANGES) k);
                    	passFlag &=tester->DLog(HCOVIVFY_AUTONUM,"Measure Differential", result, - delta - deltaSpec, - delta + deltaSpec, U_V, comment, slot, j);
                    }
    }
    hcovi->GateOff(slot);
	if (! passFlag)
		TraceMessage("Verify of Differential Measurement failed.");

	g_passFlag &= passFlag;
	return passFlag;
}
