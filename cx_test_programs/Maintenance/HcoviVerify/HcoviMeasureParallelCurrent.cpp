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
#include "HcoviVerify.h"
#include "DcvMeter.h"          // For g_dcv_meter->
#include <Multipliers.h>       // For mA, uA, etc.  Should be last #include

#define CURRENT_PER_CHANNEL 25 mA

bool VerifyMeasureParallelCurrent (UINT slot)
{
    int i, j;
    int channelCount;
	BOOL passFlag = TRUE;
    char comment[512];
    double HPmeasured;
    double measured, idiff;
    double valueSpec, rangeSpec, fullSpec;

    // Use parameter to determine looping.
    int startChannel = 1;
    int lastChannel  = hcovi->ChannelCount(slot);
    int channelParm  = GetChannelParameter(slot);
    if (channelParm)
        startChannel = lastChannel = channelParm;

    tester->DLogTestTitle("HCOVI Verify Parallel Current Measure");
    Set_Meter_Config_HCOVI(HCOVI_RANGE_1A);
    hcovi->ConnectLocalGroundSense (slot, HCOVI_RELAY_CLOSE);
    for (i = startChannel ; i <= lastChannel ; i++)
        if (hcovi->PossibleMaster(slot, i))
        {
            for (int k = 8 ; k > 1 ; k--)
            {
                channelCount = 1;
                for (j = i + 1 ; j <= lastChannel && channelCount < k ; j++)
                    if (hcovi->PossibleSlave(slot, i, j))
                    {
                        hcovi->SetParallel(slot, i, (UINT*) &j, 1, TRUE);
                        channelCount++;
                    }
//                hcovi->WriteRegister (slot, 0x0050, 0x0000);
                WaitmSec (1);
                if (channelCount == k)
                {
                    hcovi->SetCurrent(slot, i, 0.2, 4.0, -4.0, HCOVI_RANGE_1A);
                    for (j = i + 1 ; j <= lastChannel ; j++)
                        if (hcovi->PossibleSlave(slot, i, j))
                        {
                            hcovi->SetRelays (slot, j, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
                        }
                    hcovi->SetCompensation (slot, i, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_10US);
                    ConnectICalRelayToMeter (slot, i); 
                    hcovi->GateOn(slot, i);
                    WaitmSec(30);
                    g_dcv_meter->make_meter_measurement(HPmeasured);
                    measured = hcovi->MeasureAverageParallelCurrent(slot, i, 1000, 1 ms);
                    hcovi->GateOff(slot, i);
                    sprintf (comment, "Master %d and %d slaves, 200 mA", i, channelCount - 1);
                    valueSpec = 0.200 * 0.2;
                    valueSpec /= 100;
                    rangeSpec = 8.0 * 0.2;
                    rangeSpec /= 100;
                    fullSpec = rangeSpec + valueSpec;
            		idiff = measured - HPmeasured;
    				passFlag &= tester->DLog (abs(HCOVIVFY_AUTONUM),"Measure Current Difference", idiff, - fullSpec, fullSpec, U_mA, comment, slot, i);
                    hcovi->SetCurrent(slot, i, 0 mA, 4.0, -4.0, HCOVI_RANGE_1A);
                    for (j = i + 1 ; j <= lastChannel ; j++)
                        if (hcovi->PossibleSlave(slot, i, j))
                        {
//                            hcovi->SetCurrent(slot, j, 0 mA, 4.0, -4.0, HCOVI_RANGE_1A);
                            hcovi->SetRelays (slot, j, HCOVI_RELAY_OPEN, HCOVI_RELAY_CALIBRATION);
                        }
                    OpenCalRelay (slot, i);
                }
                hcovi->ParallelReset();
            }
        }

    hcovi->ConnectLocalGroundSense (slot, HCOVI_RELAY_OPEN);
	g_passFlag &= passFlag;
	return passFlag;
}

