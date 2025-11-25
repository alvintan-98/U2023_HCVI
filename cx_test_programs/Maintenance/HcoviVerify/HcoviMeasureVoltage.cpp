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
#include "Multipliers.h"       // For mA, uA, etc.  Should be last #include

bool VerifyMeasureVoltage (UINT slot)
{
	BOOL passFlag = TRUE;
    char comment[512];
    double HPmeasured1;
    double measured1, vdiff;
    double voltage, posVoltage, maxRange;
    double rangeSpec;
    double valueSpec;
    double fullSpec;
    // Use parameter to determine looping.
    int startChannel = 1;
    int lastChannel  = hcovi->ChannelCount(slot);
    int channelParm  = GetChannelParameter(slot);
    if (channelParm)
        startChannel = lastChannel = channelParm;
    int startRange = HCOVI_RANGE_8V;
    int lastRange  = HCOVI_RANGE_1V;
    int rangeParm  = GetVRangeParameter(slot);
    if (rangeParm >= 0)
        startRange = lastRange = rangeParm;

    double specMultiplier = GetSpecMultiplier();

    tester->DLogTestTitle("HCOVI Verify Measure Voltage");

    for (int i = startChannel ; i <= lastChannel ; i++)
    {
        ConnectVCalRelayToMeter (slot, i);
        hcovi->SetCompensation (slot, i, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_10US);
		hcovi->ConnectLocalGroundSense (slot, HCOVI_RELAY_CLOSE);
		hcovi->GateOn(slot, i);
		for (int j = startRange ; j <= lastRange ; j++)
		{
			if (hcovi->IsMVRangeValid(slot, (HCOVI_RANGES) j))
            { 
                Set_Meter_Config_HCOVI((HCOVI_RANGES) j);
                maxRange = hcovi->MVRangeMaximum((HCOVI_RANGES) j);
                rangeSpec = maxRange * VRANGE_SPEC;
				HCOVI_RANGES setRange = HCOVI_RANGE_8V;
        		for (int k = -VERIFY_RESOLUTION ; k <= VERIFY_RESOLUTION ; k++)
		        {
        			voltage = (maxRange * k) / VERIFY_RESOLUTION;
					if (voltage < -2.0)
						voltage = -2.0;

                    posVoltage = voltage;
                    if (posVoltage < 0.0)
                        posVoltage = - posVoltage;
                    valueSpec = posVoltage * VVAL_SPEC;
            		hcovi->SetVoltage  (slot, i, voltage, 1.0 mA, -1.0 mA, HCOVI_RANGE_5MA, setRange);
					milliSecDly(slot, 10); // Settling time for SetVoltage
		        	g_dcv_meter->make_meter_measurement(HPmeasured1);
					// hcovi->MeasureVoltage (slot, i, &measured1, (HCOVI_RANGES) j, 1, 1);
		            measured1 = hcovi->MeasureAverageVoltage( slot, i, (HCOVI_RANGES) j, 10);

					vdiff = measured1 - HPmeasured1;
    	            sprintf(comment,"%s volts %g resolution %d", GetRangeString((HCOVI_RANGES) j), voltage, k);
                    fullSpec = rangeSpec + valueSpec;
                    fullSpec *= specMultiplier;
		        	passFlag &= tester->DLog (((j==startRange)&&(k==-VERIFY_RESOLUTION)) ? abs(HCOVIVFY_AUTONUM) : HCOVIVFY_AUTONUM,"Measure Voltage Difference", vdiff, 
				        	- fullSpec, fullSpec,U_V, comment, slot, i);
        		}
        		hcovi->SetVoltage  (slot, i, 0.0, 1.0 mA, -1.0 mA, HCOVI_RANGE_5MA, setRange);
            }
		}
		hcovi->GateOff(slot, i);
        OpenCalRelay (slot, i);
	}

	if (! passFlag)
		TraceMessage("Verify of Measure V failed.");

	g_passFlag &= passFlag;
	return passFlag;
}

