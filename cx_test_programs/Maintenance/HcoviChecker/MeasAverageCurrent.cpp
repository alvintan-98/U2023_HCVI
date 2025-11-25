/*
 * Copyright (c) 2004 LTX Corporation.
 * All Rights Reserved
 */

// =========================================================================
// Measure Average Current Check
// ========================================================================= 

#include "HcoviChecker.h"
#include "LbSupport.h"          // For DcvLoadboardInterface::


bool Test_MeasAverageCurrent( UINT slot)
{
	// ===========================================================================
	// This test will Force Current and Measure "Average" current on all the force
    // current ranges (5uA, 50uA, 500uA, 5mA, 50mA,1A). Two Channels on the HCOVI 
    // will be used for this test, one channel will be used as a load channel and 
    // will be in FV mode forcing 0V, the other channel will be used as a test 
    // channel and will be in FI mode. Current measurements will be done with both
    // the load channel and the test channel.
	// =========================================================================== 
    char comment[512];
    double measured1;
	double meas_average;
	double measure_array[4100];
	int m_time = 3;
	int test_channel, load_channel;
	int sample;
	int failures;
	int units;
	int irange;
	double imax, imaxNom, imaxHigh, imaxLow;
	BOOL passFlag = TRUE;	

    tester->DLogTestTitle("hcovi_ck: MeasureI Average Single");

	hcovi->BoardInit( slot);
	WaitmSec (10);

		/*  Perform 100 single measurements at 5.04us intervals */
		for ( test_channel = 1 ; test_channel <= 8 ; test_channel++)
        {

			/* Setup test_channel FI mode, load_channel FV mode 0V */
			if (test_channel == 1)
				load_channel = 2;
			else 
				load_channel = 1;

			hcovi->SetCompensation( slot, test_channel, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_50US);
			hcovi->SetCompensation( slot, load_channel, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_50US);

			/* connect the test channel to the load channel via the CAL bus. */
			hcovi->SetRelays( slot, load_channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
            WaitmSec (m_time);  // Delay for time issue VBG
			hcovi->SetRelays( slot, test_channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);

			hcovi->ConnectLocalGroundSense(slot, HCOVI_RELAY_CLOSE);

            int sampleID;
			for (irange = HCOVI_RANGE_5UA, sampleID = 1; irange >= HCOVI_RANGE_1A ; irange--, sampleID++)
			{

				/* Determine Units */
				if (irange > HCOVI_RANGE_5MA)
					units = (STI_UNITS)U_uA;
				else if (irange > HCOVI_RANGE_1A)
					units = (STI_UNITS)U_mA;
				else
					units = (STI_UNITS)U_A;

				imax = hcovi->RangeMaximum((HCOVI_RANGES)irange);

				imaxNom = imax * 0.5;   // Test at 50% of range
				imaxLow = imaxNom * 0.90;	// low limit
				imaxHigh = imaxNom * 1.10;	// high limit
                double imid = imaxHigh + imaxLow;
                double error;
                double worstError = 0.0;
                bool passed = false;

				hcovi->SetVoltage( slot, load_channel, 0.0, imax, -imax, (HCOVI_RANGES)irange, HCOVI_RANGE_8V);
				hcovi->SetCurrent( slot, test_channel, imaxNom, 8.0, -2.0, (HCOVI_RANGES)irange);

				hcovi->GateOn( slot, load_channel);  
				hcovi->GateOn( slot, test_channel);  

				WaitmSec (m_time);

				hcovi->MeasureCurrent( slot, test_channel, measure_array, 100, 5.04e-6);

				meas_average = 0.0;
				failures = 0;
				for ( sample = 0 ; sample < 100 ; sample++)
				{
					sprintf(comment,"Sample %i", sample);

					if ((measure_array[sample] > imaxHigh) || (measure_array[sample] < imaxLow)) // Fail
					{
                        if (failures < 21)
                        {
                            // Keep testID same for all fail dlog
						    passFlag &= tester->DLog(sampleID, "Single Measure I", measure_array[sample], imaxLow, imaxHigh, ((STI_UNITS)units), comment, slot, test_channel);
						    failures++;
                        }
					}
                    else // Pass
                    {
                        passed = true;
                        error = measure_array[sample] - imid;
                        if ( fabs(error) > fabs(worstError))
                            worstError = error;
                    }
					meas_average = meas_average + measure_array[sample];
				}

				meas_average = meas_average / 100.0;

				sprintf(comment,"100 samples @ 5.04uS Interval, %s", GetRangeString((HCOVI_RANGES) irange));
                if (passed)
                {
                    // Keep testID same for all fail dlog and worst pass
				    passFlag &= tester->DLog(sampleID, "Single Measure I Worst Pass", worstError + imid, imaxLow, imaxHigh, ((STI_UNITS)units), comment, slot, test_channel);
                }

				passFlag &= tester->DLog((irange == HCOVI_RANGE_5UA) ? (abs(HCOVICHK_AUTONUM) + sampleID) : (HCOVICHK_AUTONUM * sampleID), "Single Measure I Averaged", meas_average, imaxLow, imaxHigh, ((STI_UNITS)units), comment, slot, test_channel);

				hcovi->GateOff( slot, test_channel);  
				hcovi->GateOff( slot, load_channel);  
			}

			WaitmSec (m_time);

			/* disconnect the test channel to the load channel via the CAL bus. */
			hcovi->SetRelays( slot, load_channel, HCOVI_RELAY_OPEN, HCOVI_RELAY_CALIBRATION);
			hcovi->SetRelays( slot, test_channel, HCOVI_RELAY_OPEN, HCOVI_RELAY_CALIBRATION);
			hcovi->ConnectLocalGroundSense(slot, HCOVI_RELAY_OPEN);

		}


        tester->DLogTestTitle("hcovi_ck: MeasureI Average");
		/*  Perform 100 averaged measurements at 5.04us intervals */
		for ( test_channel = 1 ; test_channel <= 8 ; test_channel++)
        {

			/* Setup test_channel FI mode, load_channel FV mode 0V */
			if (test_channel == 1)
				load_channel = 2;
			else 
				load_channel = 1;

			hcovi->SetCompensation( slot, test_channel, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_50US);
			hcovi->SetCompensation( slot, load_channel, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_50US);

			/* connect the test channel to the load channel via the CAL bus. */
			hcovi->SetRelays( slot, load_channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
            WaitmSec (m_time);  // Delay for time issue VBG
			hcovi->SetRelays( slot, test_channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);

			hcovi->ConnectLocalGroundSense(slot, HCOVI_RELAY_CLOSE);

			for ( irange = HCOVI_RANGE_5UA ; irange >= HCOVI_RANGE_1A ; irange--)
			{

				/* Determine Units */
				if (irange > HCOVI_RANGE_5MA)
					units = (STI_UNITS)U_uA;
				else if (irange > HCOVI_RANGE_1A)
					units = (STI_UNITS)U_mA;
				else
					units = (STI_UNITS)U_A;

				imax = hcovi->RangeMaximum((HCOVI_RANGES)irange);

				imaxNom = imax * 0.5;   // Test at 50% of range
				imaxLow = imaxNom * 0.90;	// low limit
				imaxHigh = imaxNom * 1.10;	// high limit

				hcovi->SetVoltage( slot, load_channel, 0.0, imax, -imax, (HCOVI_RANGES)irange, HCOVI_RANGE_8V);
				hcovi->SetCurrent( slot, test_channel, imaxNom, 8.0, -2.0, (HCOVI_RANGES)irange);

				hcovi->GateOn( slot, load_channel);  
				hcovi->GateOn( slot, test_channel);  

				WaitmSec (m_time);

				measured1 = hcovi->MeasureAverageCurrent (slot, test_channel, 100, 5.04e-6);

				sprintf(comment,"100 samples @ 5.04uS Interval, %s", GetRangeString((HCOVI_RANGES) irange));
				passFlag &= tester->DLog((irange == HCOVI_RANGE_5UA) ? abs(HCOVICHK_AUTONUM) : HCOVICHK_AUTONUM, "Measure I Averaged", measured1, imaxLow, imaxHigh, ((STI_UNITS)units), comment, slot, test_channel);

				hcovi->GateOff( slot, test_channel);  
				hcovi->GateOff( slot, load_channel);  
			}

			WaitmSec (m_time);

			/* disconnect the test channel to the load channel via the CAL bus. */
			hcovi->SetRelays( slot, load_channel, HCOVI_RELAY_OPEN, HCOVI_RELAY_CALIBRATION);
			hcovi->SetRelays( slot, test_channel, HCOVI_RELAY_OPEN, HCOVI_RELAY_CALIBRATION);
			hcovi->ConnectLocalGroundSense(slot, HCOVI_RELAY_OPEN);

		}


	hcovi->BoardInit( slot);

	g_passFlag &= passFlag;
	return passFlag;
}
