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
#include "HcoviCalibration.h"
#include "DcvMeter.h"          // For g_dcv_meter->
#include <Multipliers.h>       // For mA, uA, etc.  Should be last #include

#define CURRENT_PER_CHANNEL 25 mA

CCV_STATE CalMeasureParallelCurrent (UINT slot)
{
    UINT i;
    UINT j;
    UINT k;
    UINT channelCount;
	BOOL passFlag = TRUE;
    char comment[512];
    double meterMeasured1, meterMeasured2;
    double measured1, measured2;
    double offsetLimit;
    double offset = 0.0;
    double gain = 1.0;

    tester->DLogTestTitle("HCOVI Calibration Parallel Current Measure");

    Set_Meter_Config_HCOVI(HCOVI_RANGE_1A);

    hcovi->ConnectLocalGroundSense (slot, HCOVI_RELAY_CLOSE);
   	for (i = 1 ; i <= HCOVI_PINS ; i++)
        if (hcovi->PossibleMaster(slot, i))
        {
            for (k = 8 ; k > 1 ; k--)
            {
                channelCount = 1;
                for (j = i + 1 ; j <= HCOVI_PINS && channelCount < k ; j++)
                    if (hcovi->PossibleSlave(slot, i, j))
                    {
                        hcovi->SetParallel(slot, i, (UINT*) &j, 1, TRUE);
                        channelCount++;
		            }
                WaitmSec (1);
                if (channelCount == k)
                {
            		hcovi->SetCompensation (slot, i, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_10US);
                   	ConnectICalRelayToMeter (slot, i); 
                    //offset
                    hcovi->SetCurrent(slot, i, 0.0, 4.0, -4.0, HCOVI_RANGE_1A);
                    for (j = i + 1 ; j <= HCOVI_PINS ; j++)
                        if (hcovi->PossibleSlave(slot, i, j))
                        {
                            hcovi->SetRelays (slot, j, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
    		            }
                    hcovi->GateOn(slot, i);
                    WaitmSec(30);
                    g_dcv_meter->make_meter_measurement(meterMeasured1);
                    measured1 = hcovi->MeasureAverageParallelCurrent(slot, i, 1000, 1 ms);
                    hcovi->GateOff(slot, i);
        	        offset = measured1 - (meterMeasured1 / 1.064 );
        	        offset = measured1 - meterMeasured1;
                    WaitmSec(100);

                    // positive
                    hcovi->SetCurrent(slot, i, 0.2 , 4.0, -4.0, HCOVI_RANGE_1A);
                    for (j = i + 1 ; j <= HCOVI_PINS ; j++)
                        if (hcovi->PossibleSlave(slot, i, j))
                        {
                            hcovi->SetRelays (slot, j, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
    		            }
                    hcovi->GateOn(slot, i);
                    WaitmSec(30);
                    g_dcv_meter->make_meter_measurement(meterMeasured1);
                    measured1 = hcovi->MeasureAverageParallelCurrent(slot, i, 1000, 1 ms);
                    hcovi->GateOff(slot, i);
                    WaitmSec(100);
                    // negative
                    hcovi->SetCurrent(slot, i, - 0.2 , 4.0, -4.0, HCOVI_RANGE_1A);
                    for (j = i + 1 ; j <= HCOVI_PINS ; j++)
                        if (hcovi->PossibleSlave(slot, i, j))
                        {
                            hcovi->SetRelays (slot, j, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
    		            }
                    hcovi->GateOn(slot, i);
                    WaitmSec(30);
                    g_dcv_meter->make_meter_measurement(meterMeasured2);
                    measured2 = hcovi->MeasureAverageParallelCurrent(slot, i, 1000, 1 ms);
                    hcovi->GateOff(slot, i);
                    gain = CalculateGain (meterMeasured1 - meterMeasured2, measured1 - measured2);

                	hcovi->SetParallelMeasureGain  (slot, i, k - 1, HCOVI_RANGE_1A, gain);
                    hcovi->SetParallelMeasureOffset(slot, i, k - 1, HCOVI_RANGE_1A, offset);
                    sprintf (comment, "Master %d and %d slaves, 200 mA", i, channelCount - 1);
                    offsetLimit = hcovi->RangeMaximum(HCOVI_RANGE_1A) * 0.2;
        		    passFlag &= tester->DLog (abs(HCOVICAL_AUTONUM),"Measure Current Gain", gain, 0.8, 1.4,U_A, comment, slot, i);
       	    	    passFlag &= tester->DLog (HCOVICAL_AUTONUM,"Measure Current Offset", offset, -offsetLimit, offsetLimit, U_A, comment, slot, i);
                    hcovi->SetCurrent(slot, i, 0 mA, 4.0, -4.0, HCOVI_RANGE_1A);
                    for (j = i + 1 ; j <= HCOVI_PINS ; j++)
                        if (hcovi->PossibleSlave(slot, i, j))
                        {
                            hcovi->SetRelays (slot, j, HCOVI_RELAY_OPEN, HCOVI_RELAY_CALIBRATION);
                        }
                    OpenCalRelay (slot, i);
                }
                hcovi->ParallelReset();
            }
        }

    hcovi->ConnectLocalGroundSense (slot, HCOVI_RELAY_OPEN);
	g_passFlag &= passFlag;
	return passFlag ? CCV_PASSED : CCV_FAILED;
}

