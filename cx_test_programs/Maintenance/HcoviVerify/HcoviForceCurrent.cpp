// --------------------------------------------------------------------------------------------------------------------
//  Revision History
//
//   12 May 2011 Armen Kharachtryan
//   Restored resolution parameter to all DVM setups.
//   Moved DVM setups to outside the loops, to avoid hot-switching of ranges.
//   Fixed "missing delay before DVM measurement" bug using 10mS as default
//
//    Date     Author      Description
//   011906   McFarland   Changed units to U_uA for range HCOVI_RANGE_500UA.
// --------------------------------------------------------------------------------------------------------------------


/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "TestExecApi.h"
#include "HcoviVerify.h"
#include "DcvMeter.h"          // For g_dcv_meter->
#include <Multipliers.h>       // For mA, uA, etc.  Should be last #include

static double MeasureSmallCurrent(UINT slot, int pin, double current, HCOVI_RANGES range)
{   // Measure current on 50uA and 5uA ranges.  Meter does not have the resolution.
    double averageSum = 0.0;
	WaitmSec(1); // Bob
	hcovi->SetRelays(slot, pin,  HCOVI_RELAY_CLOSE,  HCOVI_RELAY_CALIBRATION);
	WaitmSec(1); // Bob
    int channels = hcovi->ChannelCount(slot);
    double maxRange = hcovi->RangeMaximum(range);
  	for (int i = 1 ; i <= channels ; i++)
    {
        if (i != pin)
        {
			WaitmSec(1); // Bob
            hcovi->SetRelays(slot, i,  HCOVI_RELAY_CLOSE,  HCOVI_RELAY_CALIBRATION);
			WaitmSec(1); // Bob
            hcovi->SetCompensation (slot, i, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_50US);
            hcovi->SetVoltage(slot, i, 0.0, maxRange, -maxRange, range, HCOVI_RANGE_8V);
			hcovi->SetCurrent(slot, pin, current, 1.6, -1.6, range);
            WaitmSec(6); // was 25 Bob
            averageSum -= hcovi->MeasureAverageCurrent(slot, i, 1000, 7e-6);
			hcovi->SetCurrent(slot, pin, 0.0, 1.6, -1.6, range);
            hcovi->SetRelays(slot, i,  HCOVI_RELAY_OPEN,  HCOVI_RELAY_CALIBRATION);
			WaitmSec(1); // Bob
        }
    }

    hcovi->SetRelays(slot, pin,  HCOVI_RELAY_OPEN,  HCOVI_RELAY_CALIBRATION);
    return averageSum / (channels - 1);
}

bool VerifyForceCurrent (UINT slot)
{
	BOOL passFlag = TRUE;
    double HPmeasured1;
    char comment[512];
    double current, posCurrent;
    double maxRange;
    double rangeSpec;
    double valueSpec;
    double fullSpec;
	STI_UNITS units;
	int j;

    // Use parameter to determine looping.
    int startChannel = 1;
    int lastChannel  = hcovi->ChannelCount(slot);
    int channelParm  = GetChannelParameter(slot);
    if (channelParm)
        startChannel = lastChannel = channelParm;
    int startRange = HCOVI_RANGE_50MA; // 500MA ??
    int lastRange  = HCOVI_RANGE_500UA;
    int rangeParm  = GetHIRangeParameter(slot);
    if (rangeParm >= 0)
        startRange = lastRange = rangeParm;

    tester->DLogTestTitle("HCOVI Verify Force Current");

    for (int k = startChannel ; k <= lastChannel ; k++)
		hcovi->GateOff(slot, k);

    double specMultiplier = GetSpecMultiplier();
   	for (int i = startChannel ; i <= lastChannel ; i++)
    { 
		hcovi->SetCurrent(slot, i, 0.0, 1.6, -1.6, HCOVI_RANGE_5MA);

    	ConnectICalRelayToMeter (slot, i);
		hcovi->ConnectLocalGroundSense (slot, HCOVI_RELAY_CLOSE);
        hcovi->SetCompensation (slot, i, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_10US);
		hcovi->GateOn(slot, i);
//WaitmSec(1);
//hcovi->ClearGateAlarms( slot);

		for (j = startRange ; j <= lastRange ; j++)
		{ 

if (j == HCOVI_RANGE_50MA)
	hcovi->SetCompensation (slot, i, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_10US);
else
    hcovi->SetCompensation (slot, i, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_50US);

      if (j == HCOVI_RANGE_500UA)
        units = U_uA;
      else
			units = U_mA;

	        maxRange = hcovi->RangeMaximum((HCOVI_RANGES) j);
		    rangeSpec = maxRange * IRANGE_SPEC;
			if (hcovi->IsRangeValid(slot, (HCOVI_RANGES) j))
            {
                Set_Meter_Config_HCOVI((HCOVI_RANGES) j);
        		for (int k = -VERIFY_RESOLUTION ; k <= VERIFY_RESOLUTION ; k++)
    	    	{
    		    	current = (maxRange * k) / VERIFY_RESOLUTION;

					if (j == HCOVI_RANGE_1A)
						current = current/12.5; // ?? 40mA continuous
                    posCurrent = current;
                    if (posCurrent < 0.0)
                        posCurrent = - posCurrent;
                    valueSpec = posCurrent * IVAL_SPEC;
            		if (j == HCOVI_RANGE_1A)
                        valueSpec = posCurrent * BIG_IVAL_SPEC;
                    if (j == HCOVI_RANGE_500UA)
                        valueSpec = posCurrent * SMALL_IVAL_SPEC;
    
                    hcovi->SetCurrent(slot, i, current, 1.6, -1.6, (HCOVI_RANGES) j);
                    hcovi->WaitmSec(10); // Settling time for SetCurrent
                    g_dcv_meter->make_meter_measurement(HPmeasured1);

    	            sprintf(comment,"%s current %g", GetRangeString((HCOVI_RANGES) j), current);
    
                    fullSpec = rangeSpec + valueSpec;
                    fullSpec *= specMultiplier;
    				passFlag &= tester->DLog (((j==startRange)&&(k==-VERIFY_RESOLUTION)) ? abs(HCOVIVFY_AUTONUM) : HCOVIVFY_AUTONUM,"Force Current", HPmeasured1, 
    					current - fullSpec, current + fullSpec, units, comment, slot, i);
                }
				hcovi->SetCurrent(slot, i, 0.0, 1.6, -1.6, (HCOVI_RANGES) j);
				WaitmSec(1);
    			// hcovi->SetVoltage (slot, i, 0.0, HCOVI_RANGE_8V);
            }
		} // range loop

		hcovi->SetCurrent (slot, i, 0.0, 1.6, -1.6, HCOVI_RANGE_50MA);
		WaitmSec(1);
		j = HCOVI_RANGE_1A;		
		Set_Meter_Config_HCOVI((HCOVI_RANGES) j);
		current = 40e-3;
		hcovi->SetCompensation (slot, i, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_10US);
		maxRange = hcovi->RangeMaximum((HCOVI_RANGES) j);
	    rangeSpec = maxRange * IRANGE_SPEC;
		valueSpec = current * BIG_IVAL_SPEC;    
		fullSpec = rangeSpec + valueSpec;
		fullSpec *= specMultiplier;

		hcovi->SetCurrent(slot, i, current, 1.6, -1.6, (HCOVI_RANGES) j);
		hcovi->WaitmSec(10);
		g_dcv_meter->make_meter_measurement(HPmeasured1);

		sprintf(comment,"%s current %g", GetRangeString((HCOVI_RANGES) j), current);

		passFlag &= tester->DLog (HCOVIVFY_AUTONUM,"Force Current", HPmeasured1, 
    					current - fullSpec, current + fullSpec, units, comment, slot, i);

		current = -current;
		hcovi->SetCurrent(slot, i, current, 1.6, -1.6, (HCOVI_RANGES) j);
		hcovi->WaitmSec(10);
		g_dcv_meter->make_meter_measurement(HPmeasured1);

		sprintf(comment,"%s current %g", GetRangeString((HCOVI_RANGES) j), current);
		passFlag &= tester->DLog (HCOVIVFY_AUTONUM,"Force Current", HPmeasured1, 
    					current - fullSpec, current + fullSpec, units, comment, slot, i);


		hcovi->GateOff(slot, i);
        OpenCalRelay (slot, i);
    } // i loop

	if (! passFlag)
		TraceMessage("Verify of Force I failed.");

	g_passFlag &= passFlag;
	return passFlag;
}

bool VerifySmallForceCurrent (UINT slot)
{
	BOOL passFlag = TRUE;
    double measured;
    char comment[512];
    double current, posCurrent;
    double maxRange;
    double rangeSpec;
    double valueSpec;
    double fullSpec;
	int i,j,k;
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

    double specMultiplier = GetSpecMultiplier();
    // WaitmSec(100); // ???

    tester->DLogTestTitle("HCOVI Verify Force Small Current Ranges");

    for (i = startChannel ; i <= lastChannel ; i++) {
		hcovi->SetVoltage (slot, i, 0.0, 50 uA, -50 uA, HCOVI_RANGE_50UA, HCOVI_RANGE_8V);
	}

    // hcovi->SetRelays(slot, 1,  HCOVI_RELAY_CLOSE,  HCOVI_RELAY_CALIBRATION);
    // hcovi->SetRelays(slot, 2,  HCOVI_RELAY_CLOSE,  HCOVI_RELAY_CALIBRATION);
    hcovi->GateOn(slot);

	for (j = startRange ; j <= lastRange ; j++)
    { 
        maxRange = hcovi->RangeMaximum((HCOVI_RANGES) j);
        rangeSpec = maxRange * IRANGE_SPEC;
        if (hcovi->IsRangeValid(slot, (HCOVI_RANGES) j))
            for (i = startChannel ; i <= lastChannel ; i++)
            {
                hcovi->SetCompensation (slot, i, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_50US);
    	    	for (k = -VERIFY_RESOLUTION ; k <= VERIFY_RESOLUTION ; k++)
	    	    {
		    	    int kLoopRange = VERIFY_RESOLUTION-(-VERIFY_RESOLUTION)+1;
                    current = (maxRange * k) / VERIFY_RESOLUTION;
					// current *= 0.9;  // ????
                    posCurrent = current;
                    if (posCurrent < 0.0)
                        posCurrent = - posCurrent;
                    valueSpec = posCurrent * SMALL_IVAL_SPEC;

		           	hcovi->SetVoltage(slot, i, 0.0, maxRange, -maxRange, (HCOVI_RANGES) j, HCOVI_RANGE_8V);
                    measured = MeasureSmallCurrent (slot, i, current, (HCOVI_RANGES) j);
	                sprintf(comment,"%s current %g", GetRangeString((HCOVI_RANGES) j), current);

                    fullSpec = rangeSpec + valueSpec;
                    fullSpec *= specMultiplier;
    				passFlag &= tester->DLog (k==-VERIFY_RESOLUTION ? (abs(HCOVIVFY_AUTONUM)*(((j-startRange)*kLoopRange)+1)) : HCOVIVFY_AUTONUM,"Force Current", measured, 
					current - fullSpec, current + fullSpec, U_uA, comment, slot, i);
                }
               	hcovi->SetVoltage(slot, i, 0.0, maxRange, -maxRange, (HCOVI_RANGES) j, HCOVI_RANGE_8V);
            }
    }

    hcovi->GateOff(slot);
    // hcovi->SetRelays(slot, 1,  HCOVI_RELAY_OPEN,  HCOVI_RELAY_CALIBRATION);
    // hcovi->SetRelays(slot, 2,  HCOVI_RELAY_OPEN,  HCOVI_RELAY_CALIBRATION);
	if (! passFlag)
		TraceMessage("Verify of Force Small I failed.");

	g_passFlag &= passFlag;
	return passFlag;
}

