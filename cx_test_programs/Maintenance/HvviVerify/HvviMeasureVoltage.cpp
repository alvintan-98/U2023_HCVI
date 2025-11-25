/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "TestExecApi.h"
#include "HvviVerify.h"

#include "Hvvi/HvviIDriver.h"
#include <Multipliers.h>       // For mA, uA, etc.  Should be last #include

bool VerifyMeasureVoltage (UINT slot)
{
	BOOL passFlag = TRUE;
    char comment[512];
	double bandWidth = 20.9 KHz;
    double HPmeasured1;
    double measured1, vdiff;
    double voltage, posVoltage, maxRange;
    double rangeSpec;
    double valueSpec;
    double fullSpec;
    // 10 msec is the minimum safe delay based on shmoo analysis.  We use 12
    // msec here for margin.
    const unsigned int dmmDelay = 12000;

	const char * testName = "hvvi_vrf: Measure Voltage";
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
    for (int i = startChannel ; i <= lastChannel ; i++)
    {
        ConnectVCalRelayToMeter (slot, i);
		HvviConnectLocalGroundSense (slot, HVVI_RELAY_CLOSE);
		hvvi->WaitForPulseReady(slot, i);
		hvvi->GateOn(slot, i);
		DcvMeter::Measure_Range previousRange = DcvMeter::DCVM_NULL_RANGE;
		for (int j = startRange ; j <= lastRange ; j++)
		{
			if (hvvi->IsMVRangeValid(slot, (HVVI_RANGES) j))
            { 
				if (previousRange != getDmmRange((HVVI_RANGES) j))
				{
					hdwDelay(dmmDelay);
					ConfigMeterMeasureVoltage ((HVVI_RANGES) j);
					previousRange = getDmmRange((HVVI_RANGES) j);
				}
                maxRange = hvvi->MVRangeMaximum((HVVI_RANGES) j);
                rangeSpec = maxRange * VRANGE_SPEC;
                hvvi->SetIClamps(slot, i, 20.0, -20.0, HVVI_RANGE_5MA);
                hvvi->SetVClamps(slot, i, maxRange, -maxRange, HVVI_RANGE_100V);
				HVVI_RANGES setRange = (HVVI_RANGES) j;
        		for (int k = -VERIFY_RESOLUTION ; k <= VERIFY_RESOLUTION ; k++)
		        {
        			voltage = (maxRange * k) / VERIFY_RESOLUTION;
					if (voltage < -40.0)
						voltage = -40.0;

                    posVoltage = voltage;
                    if (posVoltage < 0.0)
                        posVoltage = - posVoltage;
                    valueSpec = posVoltage * VVAL_SPEC;
                    MeterSetVoltageRange ((HVVI_RANGES) j);
                    hdwDelay(dmmDelay);
                    hvvi->SetVoltage  (slot, i, voltage, setRange, bandWidth);

                    int numAverages= 500;
                    hdwDelay(dmmDelay);
                    if(k == -VERIFY_RESOLUTION)
                        hdwDelay(dmmDelay);
                    HPmeasured1 = MeterMeasure ();
                    measured1 = hvvi->MeasureAverageVoltage( slot, i, (HVVI_RANGES) j, numAverages);
                    if((k == -VERIFY_RESOLUTION) && (j == (int) HVVI_RANGE_10V))
                    	measured1 = hvvi->MeasureAverageVoltage( slot, i, (HVVI_RANGES) j, numAverages);

					vdiff = measured1 - HPmeasured1;
    	            sprintf(comment,"%s volts %g", GetRangeString((HVVI_RANGES) j), voltage);
                    fullSpec = rangeSpec + valueSpec;
                    fullSpec *= specMultiplier;

					if (k ==  -VERIFY_RESOLUTION)
						testID = (abs(HVVIVRF_AUTONUM)) * 6 * (j - startRange + 1);
					else
						testID = HVVIVRF_AUTONUM;
		        	passFlag &= tester->DLog (testID,"VMeas Difference", vdiff, 
				        	- fullSpec, fullSpec,U_V, comment, slot, i);
        		}
        		hvvi->SetVoltage  (slot, i, 0.0, setRange, bandWidth);
            }
		}
		hvvi->GateOff(slot, i);
        OpenCalRelay (slot, i);
	}

	g_passFlag &= passFlag;
	return passFlag;
}

