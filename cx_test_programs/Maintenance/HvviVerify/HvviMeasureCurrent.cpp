/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "TestExecApi.h"
#include "HvviVerify.h"

#include "Hvvi/HvviIDriver.h"
#include <Multipliers.h>       // For mA, uA, etc.  Should be last #include

static double MeasureSmallI_One_Chan(UINT slot, int pin, double current, HVVI_RANGES range)
{   // Measure current on 50uA and 5uA ranges.  Meter does not have the resolution.
//  all measures on the same pin

    int averageSet = 1000;
    double averageSum = 0.0;
	double bandWidth = 20.9 KHz;
	hvvi->WaitWithSlotWrite(1000 * 1, slot);
    hvvi->SetRelays(slot, pin,  HVVI_RELAY_CLOSE,  HVVI_RELAY_CALIBRATION);
    int channels = hvvi->ChannelCount(slot);
  	for (int i = 1 ; i <= channels ; i++)
    {
        if (i != pin)
        {
            hvvi->SetRelays(slot, i,  HVVI_RELAY_CLOSE,  HVVI_RELAY_CALIBRATION);
			hvvi->WaitWithSlotWrite(1000 * 1, slot);
			hvvi->SetIClamps (slot, i, 100.0, -100.0, range);
			hvvi->SetVClamps (slot, i, 3.0, -3.0, HVVI_RANGE_100V);
			hvvi->SetCurrent(slot, i, current, range, bandWidth);
			hvvi->WaitWithSlotWrite(1000 * 25, slot);
            averageSum -= hvvi->MeasureAverageCurrent(slot, pin, averageSet, 7e-6); // was 1000
            // SPR 109989 Force a small current to keep Voltage clamps from flailing per Bob Smith by Chuck Brooks 6/15/07
			hvvi->SetCurrent(slot, i, 5.0e-7, range, bandWidth);
            hvvi->SetRelays(slot, i,  HVVI_RELAY_OPEN,  HVVI_RELAY_CALIBRATION);
			hvvi->WaitWithSlotWrite(1000 * 1, slot);
        }
    }

    hvvi->SetRelays(slot, pin,  HVVI_RELAY_OPEN,  HVVI_RELAY_CALIBRATION);
    return averageSum / (channels - 1);
}

bool VerifyMeasureCurrent (UINT slot)
{
	BOOL passFlag = TRUE;
    char comment[512];
	double bandWidth = 20.9 KHz;
    double HPmeasured;
    double measured, idiff;
    double current, posCurrent;
    double maxRange;
    double rangeSpec;
    double valueSpec;
    double fullSpec;
	int averageSet;
	double period = 7e-6;

	// 10 msec is the minimum safe delay based on shmoo analysis.  We use 12
	// msec here for margin.
	const unsigned int dmmDelay = 12000;


	const char * testName = "hvvi_vrf: Measure Current";
    tester->DLogTestTitle (testName);

    // Use parameter to determine looping.
    int startChannel = 1, testID;
    int lastChannel  = hvvi->ChannelCount(slot);
    int channelParm  = GetChannelParameter(slot);
    if (channelParm)
        startChannel = lastChannel = channelParm;
    int startRange = HVVI_RANGE_50MA;  // was 500MA
    int lastRange  = HVVI_RANGE_500UA;
    int rangeParm  = GetHIRangeParameter(slot);
    if (rangeParm >= 0)
        startRange = lastRange = rangeParm;

    double specMultiplier = GetSpecMultiplier();
    for (int i = startChannel ; i <= lastChannel ; i++)
    {


//todo debug only. remove
//if (i!= 7) continue;


       	ConnectICalRelayToMeter (slot, i); 
		HvviConnectLocalGroundSense (slot, HVVI_RELAY_CLOSE);
		hvvi->WaitForPulseReady(slot, i);
		hvvi->GateOn(slot, i);
		for (int j = startRange ; j <= lastRange ; j++)
		{
			maxRange = hvvi->RangeMaximum((HVVI_RANGES) j);
	        rangeSpec = maxRange * IRANGE_SPEC;
			averageSet = 1000; // was 250 15   1000
	        if (hvvi->IsRangeValid(slot, (HVVI_RANGES) j))
            {
				ConfigMeterMeasureCurrent ((HVVI_RANGES) j);
                hvvi->SetIClamps(slot, i, 100.0, -100.0, (HVVI_RANGES) j);
                hvvi->SetVClamps(slot, i, 5.0, -5.0, HVVI_RANGE_100V);
        		for (int k = -VERIFY_RESOLUTION ; k <= VERIFY_RESOLUTION ; k++) 
    	    	{
                    current = (maxRange * k) / VERIFY_RESOLUTION;
                    posCurrent = current;
                    if (posCurrent < 0.0)
                        posCurrent = - posCurrent;
                    valueSpec = posCurrent * IVAL_SPEC;
                    if (j == HVVI_RANGE_500MA)
                        valueSpec = posCurrent * BIG_IVAL_SPEC;
                    if (j == HVVI_RANGE_500UA)
                        valueSpec = posCurrent * SMALL_IVAL_SPEC;
                        

                    int averageNumHP = 1;
                    if (j == HVVI_RANGE_500UA)
                    {
                        hvvi->SetCurrent(slot, i, current, (HVVI_RANGES) j, bandWidth,true);
                        averageNumHP =1;
                        averageSet = 2000;
                    }
                    else
                    {
                        hvvi->SetCurrent(slot, i, current, (HVVI_RANGES) j, bandWidth);
                        averageNumHP =1;
                        averageSet = 1000;
                    }
					hvvi->WaitWithSlotWrite(1000 * 25, slot);
                    //measured = hvvi->MeasureAverageCurrent(slot, i, averageSet, period);
                    measured =0.0;
                    
                    double measureArray[averageSet];
                    for (int n=0;n<averageSet;n++)
                    {
                    
                        measureArray[n] =  hvvi->MeasureAverageCurrent(slot, i, 1, period);// was min * 10 
                        measured +=measureArray[n];
                    }
                    measured =measured/averageSet;
                  //  for (int n=0;n<averageSet;n++)
                   //     cout << measureArray[n]<<endl;
    
                    HPmeasured =0.0;
                    hvvi->WaitWithSlotWrite(dmmDelay, slot);
                    for (int n =0 ; n < averageNumHP ; n++)
                        HPmeasured += MeterMeasure ();
                    HPmeasured = HPmeasured/averageNumHP; 
    
                    //cout<<measured<<","<<HPmeasured <<endl;
    
                    idiff = measured - HPmeasured;
                    sprintf(comment,"%s current %g", GetRangeString((HVVI_RANGES) j), current);
                    fullSpec = rangeSpec + valueSpec;
                    fullSpec *= specMultiplier;
    
                    if (k == -VERIFY_RESOLUTION)
                        testID = abs(HVVIVRF_AUTONUM) * 5 * (j-startRange+1);
                    else
                        testID = HVVIVRF_AUTONUM;
    
                    passFlag &= tester->DLog (testID,"IMeas Difference", idiff, 
                            - fullSpec, fullSpec, (j==HVVI_RANGE_500UA)?U_uA:U_mA, comment, slot, i);   //  SPR 106334
// for debug
// passFlag &= tester->DLog (AUTONUM,"HP Value", HPmeasured,-0.1, 0.1, U_mA, comment);
                }
    			hvvi->SetCurrent(slot, i, 0.0, (HVVI_RANGES) j, bandWidth);
            }
		}
        averageSet = 1000;
		current = 0.0;
		hvvi->SetCurrent(slot, i, current,HVVI_RANGE_500MA, bandWidth);
		hvvi->SetIClamps(slot, i, 10.0, -10.0, HVVI_RANGE_500MA);
		ConfigMeterMeasureCurrent (HVVI_RANGE_500MA);
		valueSpec = 0.0;
		rangeSpec = 500e-3 * IRANGE_SPEC;
		hvvi->WaitWithSlotWrite(dmmDelay, slot);
		HPmeasured = MeterMeasure();
		measured = hvvi->MeasureAverageCurrent(slot, i, averageSet, period);
		idiff = measured - HPmeasured;
		sprintf(comment,"%s current %g", GetRangeString( HVVI_RANGE_500MA), current);
		fullSpec = rangeSpec + valueSpec;
		fullSpec *= specMultiplier;
		passFlag &= tester->DLog (HVVIVRF_AUTONUM,"IMeas Difference", idiff, 
    					- fullSpec, fullSpec, U_mA, comment, slot, i);

		current = -35e-3;
		hvvi->SetCurrent(slot, i, current, HVVI_RANGE_500MA, bandWidth);
		valueSpec = 35e-3 * BIG_IVAL_SPEC;
		hvvi->WaitWithSlotWrite(dmmDelay, slot);
		HPmeasured = MeterMeasure();
		measured = hvvi->MeasureAverageCurrent(slot, i, averageSet, period);
		idiff = measured - HPmeasured;
		sprintf(comment,"%s current %g", GetRangeString( HVVI_RANGE_500MA), current);
		fullSpec = rangeSpec + valueSpec;
		fullSpec *= specMultiplier;
		passFlag &= tester->DLog (HVVIVRF_AUTONUM,"IMeas Difference", idiff, 
    					- fullSpec, fullSpec, U_mA, comment, slot, i);

		current = 35e-3;
		hvvi->SetCurrent(slot, i, current, HVVI_RANGE_500MA, bandWidth);
		hvvi->WaitWithSlotWrite(dmmDelay, slot);
		HPmeasured = MeterMeasure();
		measured = hvvi->MeasureAverageCurrent(slot, i, averageSet, period);
		idiff = measured - HPmeasured;
		sprintf(comment,"%s current %g", GetRangeString( HVVI_RANGE_500MA), current);
		passFlag &= tester->DLog (HVVIVRF_AUTONUM,"IMeas Difference", idiff, 
    					- fullSpec, fullSpec, U_mA, comment, slot, i);

		hvvi->SetCurrent(slot, i, 0.0, HVVI_RANGE_500UA, bandWidth);
		hvvi->GateOff(slot, i);
    	OpenCalRelay (slot, i);
    }

	g_passFlag &= passFlag;
	return passFlag;
}

bool VerifySmallMeasureCurrent (UINT slot)
{
	BOOL passFlag = TRUE;
    char comment[512];
	double bandWidth = 20.9 KHz;
    double measured, idiff;
    double current, posCurrent;
    double maxRange;
    double rangeSpec;
    double valueSpec;
    double fullSpec;
	int i,ii,j,k;

	const char * testName = "hvvi_vrf: Measure Small Current";
    tester->DLogTestTitle (testName);

    // Use parameter to determine looping.
    int startChannel = 1, testID;
    int lastChannel  = hvvi->ChannelCount(slot);
    int channelParm  = GetChannelParameter(slot);
    if (channelParm)
        startChannel = lastChannel = channelParm;
    int startRange = HVVI_RANGE_50UA;
    int lastRange  = HVVI_RANGE_5UA;
    int rangeParm  = GetSIRangeParameter(slot);
    if (rangeParm >= 0)
        startRange = lastRange = rangeParm;

    int channels = hvvi->ChannelCount(slot);
    double specMultiplier = GetSpecMultiplier();

	for (i = startChannel ; i <= lastChannel ; i++) {
		hvvi->WaitForPulseReady(slot, i);
                hvvi->SetIClamps(slot, i, 100.0, -100.0, HVVI_RANGE_50UA);
                hvvi->SetVClamps(slot, i, 3.0, -3.0, HVVI_RANGE_100V);
		hvvi->SetVoltage (slot, i, 0.0, HVVI_RANGE_10V, bandWidth);
	}

    // hvvi->SetRelays(slot, 1,  HVVI_RELAY_CLOSE,  HVVI_RELAY_CALIBRATION);
    // hvvi->SetRelays(slot, 2,  HVVI_RELAY_CLOSE,  HVVI_RELAY_CALIBRATION);
	hvvi->WaitForPulseReady(slot, 1);
	hvvi->WaitForPulseReady(slot, 2);
    hvvi->GateOn(slot);
	for (j = startRange ; j <= lastRange ; j++)
    {
        maxRange = hvvi->RangeMaximum((HVVI_RANGES) j);
        rangeSpec = maxRange * IRANGE_SPEC;
   	 
        if (hvvi->IsRangeValid(slot, (HVVI_RANGES) j))
            for ( i = startChannel ; i <= lastChannel ; i++)
            {
        		for ( k = -VERIFY_RESOLUTION ; k <= VERIFY_RESOLUTION ; k++)
	        	{
		        	current = (maxRange * k) / VERIFY_RESOLUTION;
                    posCurrent = current;
                    if (posCurrent < 0.0)
                        posCurrent = - posCurrent;
                    valueSpec = posCurrent * SMALL_IVAL_SPEC;
                    for ( ii = 1 ; ii <= channels ; ii++)
                    {
                    	if (ii != i)
                    	{
                    	    hvvi->SetIClamps (slot, ii, 100.0, -100.0, (HVVI_RANGES) j);
                    	    hvvi->SetVClamps (slot, ii, 2.0, -2.0, HVVI_RANGE_100V);
							// SPR 109989 Force a small current to keep Voltage clamps from flailing per Bob Smith by Chuck Brooks 6/15/07
							// hvvi->SetCurrent(slot, ii, 0.0, (HVVI_RANGES) j, bandWidth);
							hvvi->SetCurrent(slot, ii, 5.0e-7, (HVVI_RANGES) j, bandWidth);
                    	}
                    }
                    
              	    hvvi->SetIClamps (slot, i, 109.0, -109.0, (HVVI_RANGES) j);
              	    hvvi->SetVClamps (slot, i, 3.0, -3.0, HVVI_RANGE_100V);
					hvvi->SetVoltage(slot, i, 0.0, HVVI_RANGE_10V, bandWidth);
	    			measured = MeasureSmallI_One_Chan (slot, i, current, (HVVI_RANGES) j);
                    idiff = current - measured;
	                sprintf(comment,"%s current %g", GetRangeString((HVVI_RANGES) j), current);
                    fullSpec = rangeSpec + valueSpec;
                    fullSpec *= specMultiplier;

					if (k == -VERIFY_RESOLUTION)
						testID = abs(HVVIVRF_AUTONUM) * 5 * (j-startRange+1);
					else
						testID = HVVIVRF_AUTONUM;

    				passFlag &= tester->DLog (testID,"IMeas Difference", idiff, 
	    				- fullSpec, fullSpec, U_uA, comment, slot, i);
                }
               	hvvi->SetVoltage(slot, i, 0.0, HVVI_RANGE_10V, bandWidth);
//    		    OpenCalRelay (slot, i);
            }
    }

    hvvi->GateOff(slot);
    // hvvi->SetRelays(slot, 1,  HVVI_RELAY_OPEN,  HVVI_RELAY_CALIBRATION);
    // hvvi->SetRelays(slot, 2,  HVVI_RELAY_OPEN,  HVVI_RELAY_CALIBRATION);
	if (! passFlag)
		tester->DLogTestMessage(1,"Verify of Measure Small I failed.");

	g_passFlag &= passFlag;
	return passFlag;
}


