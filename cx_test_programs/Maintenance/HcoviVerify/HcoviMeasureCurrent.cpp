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

static double MeasureSmallI_One_Chan(UINT slot, int pin, double current, HCOVI_RANGES range)
{   // Measure current on 50uA and 5uA ranges.  Meter does not have the resolution.
//  all measures on the same pin

    double averageSum = 0.0;
	WaitmSec(1);
    hcovi->SetRelays(slot, pin,  HCOVI_RELAY_CLOSE,  HCOVI_RELAY_CALIBRATION);
    int channels = hcovi->ChannelCount(slot);
  	for (int i = 1 ; i <= channels ; i++)
    {
        if (i != pin)
        {
            hcovi->SetCompensation (slot, i, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_50US);
            hcovi->SetRelays(slot, i,  HCOVI_RELAY_CLOSE,  HCOVI_RELAY_CALIBRATION);
			WaitmSec(1);
			hcovi->SetCurrent(slot, i, current, 1.6, -1.6, range);
            WaitmSec(6);
            averageSum -= hcovi->MeasureAverageCurrent(slot, pin, 100, 7e-6); // was 1000
			// SPR 109989 Force a small current to keep Voltage clamps from flailing per Bob Smith by Chuck Brooks 6/15/07
			// hcovi->SetCurrent(slot, i, 0.0, 1.6, -1.6, range);
			hcovi->SetCurrent(slot, i, 5.0e-7, 1.6, -1.6, range);
            hcovi->SetRelays(slot, i,  HCOVI_RELAY_OPEN,  HCOVI_RELAY_CALIBRATION);
			WaitmSec(1);
        }
    }

    hcovi->SetRelays(slot, pin,  HCOVI_RELAY_OPEN,  HCOVI_RELAY_CALIBRATION);
    return averageSum / (channels - 1);
}

bool VerifyMeasureCurrent (UINT slot)
{
	BOOL passFlag = TRUE;
    char comment[512];
    double HPmeasured;
    double measured, idiff;
    double current, posCurrent;
    double maxRange;
    double rangeSpec;
    double valueSpec;
    double fullSpec;
	int averageSet;
	double period = 7e-6;
//double meas_average[500];

    // Use parameter to determine looping.
    int startChannel = 1;
    int lastChannel  = hcovi->ChannelCount(slot);
    int channelParm  = GetChannelParameter(slot);
    if (channelParm)
        startChannel = lastChannel = channelParm;
    int startRange = HCOVI_RANGE_50MA;  // was 500MA
    int lastRange  = HCOVI_RANGE_500UA;
    int rangeParm  = GetHIRangeParameter(slot);
    if (rangeParm >= 0)
        startRange = lastRange = rangeParm;

    double specMultiplier = GetSpecMultiplier();

    tester->DLogTestTitle("HCOVI Verify Measure Current");

    for (int i = startChannel ; i <= lastChannel ; i++)
    {
		hcovi->SetCompensation (slot, i, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_10US);
       	ConnectICalRelayToMeter (slot, i); 
		hcovi->ConnectLocalGroundSense (slot, HCOVI_RELAY_CLOSE);
		hcovi->GateOn(slot, i);
		for (int j = startRange ; j <= lastRange ; j++)
		{

if (j == HCOVI_RANGE_50MA)
{
	hcovi->SetCompensation (slot, i, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_10US);
} else {
    hcovi->SetCompensation (slot, i, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_50US);
}

			maxRange = hcovi->RangeMaximum((HCOVI_RANGES) j);
	        rangeSpec = maxRange * IRANGE_SPEC;
			averageSet = 250; // was 15   1000
	        if (hcovi->IsRangeValid(slot, (HCOVI_RANGES) j))
            {
                Set_Meter_Config_HCOVI((HCOVI_RANGES) j);
        		for (int k = -VERIFY_RESOLUTION ; k <= VERIFY_RESOLUTION ; k++)
    	    	{
    		    	current = (maxRange * k) / VERIFY_RESOLUTION;
                    posCurrent = current;
                    if (posCurrent < 0.0)
                        posCurrent = - posCurrent;
                    valueSpec = posCurrent * IVAL_SPEC;
            		if (j == HCOVI_RANGE_1A)
                        valueSpec = posCurrent * BIG_IVAL_SPEC;
                    if (j == HCOVI_RANGE_500UA)
                        valueSpec = posCurrent * SMALL_IVAL_SPEC;
                        
                    hcovi->SetCurrent(slot, i, current, 1.6, -1.6, (HCOVI_RANGES) j);
                    hcovi->SetMeasure(slot, i, HCOVI_MODE_CURRENT, (HCOVI_RANGES) j);
					if (j == HCOVI_RANGE_500UA)
						hcovi->SetCurrent(slot, i, current, 1.6, -1.6, (HCOVI_RANGES) j);
					WaitmSec(3);
					g_dcv_meter->make_meter_measurement(HPmeasured);
//averageSet = 1000;
//hcovi->MeasureCurrent(slot,i,meas_average, 400, period);
					//measured = hcovi->MeasureAverageCurrent(slot, i, averageSet, AVERAGE_MEASURE_TIME / 32);
					measured = hcovi->MeasureAverageCurrent(slot, i, averageSet, period);
					idiff = measured - HPmeasured;
    	            sprintf(comment,"%s current %g", GetRangeString((HCOVI_RANGES) j), current);
                    fullSpec = rangeSpec + valueSpec;
                    fullSpec *= specMultiplier;
    				passFlag &= tester->DLog (((j==startRange)&&(k==-VERIFY_RESOLUTION)) ? abs(HCOVIVFY_AUTONUM) : HCOVIVFY_AUTONUM,"Measure Current Difference", idiff, 
    					- fullSpec, fullSpec, U_uA, comment, slot, i);
// for debug
// passFlag &= tester->DLog (HCOVIVFY_AUTONUM,"HP Value", HPmeasured,-0.1, 0.1, U_mA, comment);
                }
    			hcovi->SetCurrent(slot, i, 0.0, 1.6, -1.6, (HCOVI_RANGES) j);
            }
		}

		Set_Meter_Config_HCOVI(HCOVI_RANGE_1A);
		current = 0.0;
		hcovi->SetCompensation (slot, i, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_10US);
		hcovi->SetCurrent(slot, i, current, 1.6, -1.6, HCOVI_RANGE_1A);
        hcovi->SetMeasure(slot, i, HCOVI_MODE_CURRENT, HCOVI_RANGE_1A);
		valueSpec = 0.0;
		rangeSpec = 500e-3 * IRANGE_SPEC;
		WaitmSec(1);
		g_dcv_meter->make_meter_measurement(HPmeasured);
		measured = hcovi->MeasureAverageCurrent(slot, i, averageSet, period);
		idiff = measured - HPmeasured;
		sprintf(comment,"%s current %g", GetRangeString( HCOVI_RANGE_1A), current);
		fullSpec = rangeSpec + valueSpec;
		fullSpec *= specMultiplier;
		passFlag &= tester->DLog (HCOVIVFY_AUTONUM,"Measure Current Difference", idiff, 
    					- fullSpec, fullSpec, U_mA, comment, slot, i);

		current = -50e-3;
		hcovi->SetCurrent(slot, i, -50e-3, 1.6, -1.6,HCOVI_RANGE_1A);
		valueSpec = 50e-3 * BIG_IVAL_SPEC;
		WaitmSec(1);
		g_dcv_meter->make_meter_measurement(HPmeasured);
		measured = hcovi->MeasureAverageCurrent(slot, i, averageSet, period);
		idiff = measured - HPmeasured;
		sprintf(comment,"%s current %g", GetRangeString( HCOVI_RANGE_1A), current);
		fullSpec = rangeSpec + valueSpec;
		fullSpec *= specMultiplier;
		passFlag &= tester->DLog (HCOVIVFY_AUTONUM,"Measure Current Difference", idiff, 
    					- fullSpec, fullSpec, U_mA, comment, slot, i);

		current = 50e-3;
		hcovi->SetCurrent(slot, i, current, 1.6, -1.6, HCOVI_RANGE_1A);
		WaitmSec(1);
		g_dcv_meter->make_meter_measurement(HPmeasured);
		measured = hcovi->MeasureAverageCurrent(slot, i, averageSet, period);
		idiff = measured - HPmeasured;
		sprintf(comment,"%s current %g", GetRangeString( HCOVI_RANGE_1A), current);
		passFlag &= tester->DLog (HCOVIVFY_AUTONUM,"Measure Current Difference", idiff, 
    					- fullSpec, fullSpec, U_mA, comment, slot, i);

		hcovi->SetCurrent(slot, i, 0.0, 1.6, -1.6, HCOVI_RANGE_500UA);
		hcovi->GateOff(slot, i);
    	OpenCalRelay (slot, i);
    }
	if (! passFlag)
		TraceMessage("Verify of Measure I failed.");

	g_passFlag &= passFlag;
	return passFlag;
}

bool VerifySmallMeasureCurrent (UINT slot)
{
	BOOL passFlag = TRUE;
    char comment[512];
    double measured, idiff;
    double current, posCurrent;
    double maxRange;
    double rangeSpec;
    double valueSpec;
    double fullSpec;
	int i,ii,j,k;
    // Use parameter to determine looping.
    int startChannel = 1;
    int lastChannel  = hcovi->ChannelCount(slot);
    int channelParm  = GetChannelParameter(slot);
    if (channelParm)
        startChannel = lastChannel = channelParm;
    int startRange = HCOVI_RANGE_50UA;
    int lastRange  = HCOVI_RANGE_5UA;
    int rangeParm  = GetSIRangeParameter(slot);
    if (rangeParm >= 0)
        startRange = lastRange = rangeParm;

    int channels = hcovi->ChannelCount(slot);
    double specMultiplier = GetSpecMultiplier();

    tester->DLogTestTitle("HCOVI Verify Small Current Ranges Measure");    

    for (i = startChannel ; i <= lastChannel ; i++) 
    {
        hcovi->SetCompensation (slot, i, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_50US);
		hcovi->SetVoltage (slot, i, 0.0, 50 uA, -50 uA, HCOVI_RANGE_50UA, HCOVI_RANGE_8V);
	}

    hcovi->GateOn(slot);
	for (j = startRange ; j <= lastRange ; j++)
    {
        maxRange = hcovi->RangeMaximum((HCOVI_RANGES) j);
        rangeSpec = maxRange * IRANGE_SPEC;
   	 
        if (hcovi->IsRangeValid(slot, (HCOVI_RANGES) j))
            for ( i = startChannel ; i <= lastChannel ; i++)
            {
        		for ( k = -VERIFY_RESOLUTION ; k <= VERIFY_RESOLUTION ; k++)
	        	{
                    int kLoopRange = VERIFY_RESOLUTION-(-VERIFY_RESOLUTION)+1;
		        	current = (maxRange * k) / VERIFY_RESOLUTION;
                    posCurrent = current;
                    if (posCurrent < 0.0)
                        posCurrent = - posCurrent;
                    valueSpec = posCurrent * SMALL_IVAL_SPEC;
                    for ( ii = 1 ; ii <= channels ; ii++)
                    {
                    	if (ii != i)
                    	{
							// SPR 109989 Force a small current to keep Voltage clamps from flailing per Bob Smith by Chuck Brooks 6/15/07
							// hcovi->SetCurrent(slot, ii, 0.0, 1.6, -1.6, (HCOVI_RANGES) j);
							hcovi->SetCurrent(slot, ii, 5.0e-7, 1.6, -1.6, (HCOVI_RANGES) j);
                    	}
                    }
                    
					hcovi->SetVoltage(slot, i, 0.0, maxRange, -maxRange, (HCOVI_RANGES) j, HCOVI_RANGE_8V);
	    			measured = MeasureSmallI_One_Chan (slot, i, current, (HCOVI_RANGES) j);
                    idiff = current - measured;
	                sprintf(comment,"%s current %g", GetRangeString((HCOVI_RANGES) j), current);
                    fullSpec = rangeSpec + valueSpec;
                    fullSpec *= specMultiplier;
    				passFlag &= tester->DLog (
                          (k==-VERIFY_RESOLUTION) ? (abs(HCOVIVFY_AUTONUM)*(((j-startRange)*kLoopRange)+1)): HCOVIVFY_AUTONUM,
                          "Measure Current Difference", idiff, - fullSpec, fullSpec, U_uA, comment, slot, i);
                }
               	hcovi->SetVoltage(slot, i, 0.0, 1.0 mA, -1.0 mA, HCOVI_RANGE_5MA, HCOVI_RANGE_8V);
//    		    OpenCalRelay (slot, i);
            }
    }

    hcovi->GateOff(slot);
    // hcovi->SetRelays(slot, 1,  HCOVI_RELAY_OPEN,  HCOVI_RELAY_CALIBRATION);
    // hcovi->SetRelays(slot, 2,  HCOVI_RELAY_OPEN,  HCOVI_RELAY_CALIBRATION);
	if (! passFlag)
		TraceMessage("Verify of Measure Small I failed.");

	g_passFlag &= passFlag;
	return passFlag;
}


