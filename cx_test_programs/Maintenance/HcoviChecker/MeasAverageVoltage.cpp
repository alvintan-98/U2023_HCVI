/*
 * Copyright (c) 2004 LTX Corporation.
 * All Rights Reserved
 */

// =========================================================================
// Measure Average Voltage Check
// ========================================================================= 

#include "HcoviChecker.h"
#include "LbSupport.h"          // For DcvLoadboardInterface::


bool Test_MeasAverageVoltage( UINT slot)
{
	// =========================================================================
	// This test will Force Voltage and Average Voltage Measurements
	// 1. FV = 2V preform 4096 single measurements at 5.04uS interval. Then calculate
	//    the average mesurement.
	// 2. FV = 5V preform 4096 average measurements at 5.04uS interval.
	// 3. FV = 3V preform 100 single measurements at 7.86mS interval. Then calculate
	//    the average mesurement.
	// 4. FV = 6V preform 100 average measurements at 7.86mS interval.
	// 
	// ========================================================================= 
    char comment[512];
    double measured1;
	double meas_average;
	double measure_array[4100];
	int m_time = 3;
	int channel;
	int sample, failures;
	BOOL passFlag = TRUE;

    tester->DLogTestTitle("hcovi_ck: MeasureV Average");

	hcovi->BoardInit( slot);
	WaitmSec (10);

        int sampleID;
		/*  Perform 4096 single measurements at 5.04us intervals */
		for ( channel = 1 ; channel <= 8 ; channel++)
        {

			hcovi->SetCompensation( slot, channel, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_50US);

			hcovi->GateOn( slot, channel);  


			hcovi->SetVoltage( slot, channel, 2.0, 0.0005, -0.0005, HCOVI_RANGE_500UA, HCOVI_RANGE_8V);
   			WaitmSec (m_time);	
            hcovi->MeasureVoltage (slot, channel, measure_array, HCOVI_RANGE_8V, 4096, 5.04e-6);

			meas_average = 0.0;
			failures = 0;
            sampleID = channel;
			for ( sample = 0 ; sample < 4096 ; sample++)
			{
				sprintf(comment,"Sample %i", sample);

				if (((measure_array[sample] > 2.5) || (measure_array[sample] < 1.5)) && (failures < 21))
				{
					passFlag &= tester->DLog(sampleID, "Single Measure V", measure_array[sample], 1.5, 2.5, U_V, comment, slot, channel);
					failures++;
				}
				meas_average = meas_average + measure_array[sample];
			}

			meas_average = meas_average / 4096.0;

			sprintf(comment,"4096 samples @ 5.04uS Interval");
			passFlag &= tester->DLog(abs(HCOVICHK_AUTONUM), "Single Measure V Averaged", meas_average, 1.5, 2.5, U_V, comment, slot, channel);

			hcovi->GateOff( slot, channel);
		}

		/*  Perform 4096 averaged measurements at 5.04us intervals */
        int numDlog = 1; // total number of tester->DLog() call above that does autoincrement
		for ( channel = 1 ; channel <= 8 ; channel++)
        {

			hcovi->SetCompensation( slot, channel, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_50US);

			hcovi->GateOn( slot, channel);  

			hcovi->SetVoltage( slot, channel, 5.0, 0.0005, -0.0005, HCOVI_RANGE_500UA, HCOVI_RANGE_8V);
   			WaitmSec (m_time);	
            measured1 = hcovi->MeasureAverageVoltage (slot, channel, HCOVI_RANGE_8V, 4096, 5.04e-6);

			sprintf(comment,"4096 samples @ 5.04uS Interval");
			passFlag &= tester->DLog(abs(HCOVICHK_AUTONUM) * (numDlog + 1), "Measure V Averaged", measured1, 4.5, 5.5, U_V, comment, slot, channel);

			hcovi->GateOff( slot, channel);
		}

		/*  Perform 100 single measurements at 7.86ms intervals */
        numDlog = 2; // total number of tester->DLog() call above that does autoincrement
		for ( channel = 1 ; channel <= 8 ; channel++)
        {

			hcovi->SetCompensation( slot, channel, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_50US);

			hcovi->GateOn( slot, channel);  

			hcovi->SetVoltage( slot, channel, 3.0, 0.0005, -0.0005, HCOVI_RANGE_500UA, HCOVI_RANGE_8V);
   			WaitmSec (m_time);	
            hcovi->MeasureVoltage (slot, channel, measure_array, HCOVI_RANGE_8V, 100, 7.86e-3);

			meas_average = 0.0;
			failures = 0;
            sampleID = channel;
			for ( sample = 0 ; sample < 100 ; sample++)
			{
				sprintf(comment,"Sample %i", sample);

				if (((measure_array[sample] > 3.5) || (measure_array[sample] < 2.5)) && (failures < 21))
				{
					passFlag &= tester->DLog(sampleID, "Single Measure V", measure_array[sample], 2.5, 3.5, U_V, comment, slot, channel);
					failures++;
				}
				meas_average = meas_average + measure_array[sample];
			}

			meas_average = meas_average / 100.0;

			sprintf(comment,"100 samples @ 7.86mS Interval");
			passFlag &= tester->DLog(abs(HCOVICHK_AUTONUM) * (numDlog + 1), "Single Measure V Averaged", meas_average, 2.5, 3.5, U_V, comment, slot, channel);

			hcovi->GateOff( slot, channel);
		}

		/*  Perform 100 averaged measurements at 7.86ms intervals */
        numDlog = 3; // total number of tester->DLog() call above that does autoincrement
		for ( channel = 1 ; channel <= 8 ; channel++)
        {

			hcovi->SetCompensation( slot, channel, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_50US);

			hcovi->GateOn( slot, channel);  

			hcovi->SetVoltage( slot, channel, 6.0, 0.0005, -0.0005, HCOVI_RANGE_500UA, HCOVI_RANGE_8V);
   			WaitmSec (m_time);	
            measured1 = hcovi->MeasureAverageVoltage (slot, channel, HCOVI_RANGE_8V, 100, 7.86e-3);

			sprintf(comment,"100 samples @ 7.86mS Interval");
			passFlag &= tester->DLog(abs(HCOVICHK_AUTONUM) * (numDlog + 1), "Measure V Averaged", measured1, 5.5, 6.5, U_V, comment, slot, channel);

			hcovi->GateOff( slot, channel);
		}


	hcovi->BoardInit( slot);

	g_passFlag &= passFlag;
	return passFlag;
}
