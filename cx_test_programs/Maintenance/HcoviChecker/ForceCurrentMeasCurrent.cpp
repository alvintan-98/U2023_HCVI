/*
 * Copyright (c) 2004 LTX Corporation.
 * All Rights Reserved
 */

// =========================================================================
// Force Current Measure Current Check
// ========================================================================= 

#include "HcoviChecker.h"
#include "LbSupport.h"          // For DcvLoadboardInterface::

bool Test_ForceI_MeasI( UINT slot)
{
	// =========================================================================
	// This test will Force Current Measure current on all the force current 
	// ranges (5uA, 50uA, 500uA, 5mA, 50mA,1A). Two Channels on the HCOVI will be
	// used for this test, One channel will be used as a load channel and will be 
	// in FV mode forcing 0V, another channel will be used as test channel and 
    // will be in FI mode. Current measurements will be done with both the load 
    // channel and the test channel.
	// ========================================================================= 
    char comment[512];
    double measured_tt_ch,measured_ld_ch;
    int m_time = 3;
    int test_channel, load_channel;
	int units;
	int irange;
	double imax, imaxNom, imaxHigh, imaxLow;
	BOOL passFlag = TRUE;

    tester->DLogTestTitle("hcovi_ck: ForceI MeasureI");

	hcovi->BoardInit( slot);
	WaitmSec (10);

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

				hcovi->SetVoltage( slot, load_channel, 0.0, imax, -imax, (HCOVI_RANGES)irange, HCOVI_RANGE_8V);
				hcovi->SetCurrent( slot, test_channel, 0.0, 8.0, -2.0, (HCOVI_RANGES)irange);

				hcovi->GateOn( slot, load_channel);  
				hcovi->GateOn( slot, test_channel);  

				WaitmSec (m_time);

				imaxNom = imax;
				imaxLow = -imaxNom /100.0;	// low limit
				imaxHigh = imaxNom /100.0;	// high limit

				sprintf(comment,"%s", GetRangeString((HCOVI_RANGES) irange));
	            hcovi->MeasureCurrent( slot, load_channel, &measured_ld_ch, 1, 10e-6);
	 	        passFlag &= tester->DLog((irange == HCOVI_RANGE_5UA) ? abs(HCOVICHK_AUTONUM) : HCOVICHK_AUTONUM, "Force I", (-1.0 * measured_ld_ch), imaxLow, imaxHigh, ((STI_UNITS)units), comment, slot, test_channel);

				//imaxNom = measured_ld_ch;
				//imaxLow = imaxNom * 0.90;	// low limit
				//imaxHigh = imaxNom * 1.10;	// high limit

				hcovi->MeasureCurrent( slot, test_channel, &measured_tt_ch, 1, 10e-6);
	 	        passFlag &= tester->DLog(HCOVICHK_AUTONUM, "Measure I", measured_tt_ch, imaxLow, imaxHigh, ((STI_UNITS)units), comment, slot, test_channel);

				/* Test +Full scale */
				hcovi->SetCurrent( slot, test_channel, imax, 8.0, -2.0, (HCOVI_RANGES)irange);
				WaitmSec (m_time);

				imaxNom = imax;
				imaxLow = imaxNom * 0.90;	// low limit
				imaxHigh = imaxNom * 1.10;	// high limit

				sprintf(comment,"%s", GetRangeString((HCOVI_RANGES) irange));
	            hcovi->MeasureCurrent( slot, load_channel, &measured_ld_ch, 1, 10e-6);
	 	        passFlag &= tester->DLog(HCOVICHK_AUTONUM, "Force I", (-1.0 * measured_ld_ch), imaxLow, imaxHigh, ((STI_UNITS)units), comment, slot, test_channel);

				//imaxNom = measured_ld_ch;
				//imaxLow = imaxNom * 0.90;	// low limit
				//imaxHigh = imaxNom * 1.10;	// high limit

				hcovi->MeasureCurrent( slot, test_channel, &measured_tt_ch, 1, 10e-6);
	 	        passFlag &= tester->DLog(HCOVICHK_AUTONUM, "Measure I", measured_tt_ch, imaxLow, imaxHigh, ((STI_UNITS)units), comment, slot, test_channel);

				/* Test -Full scale */
				hcovi->SetCurrent( slot, test_channel, -imax, 8.0, -2.0, (HCOVI_RANGES)irange);
				WaitmSec (m_time);

				imaxNom = -imax;
				imaxLow = imaxNom * 1.10;	// low limit
				imaxHigh = imaxNom * 0.90;	// high limit

				sprintf(comment,"%s", GetRangeString((HCOVI_RANGES) irange));
	            hcovi->MeasureCurrent( slot, load_channel, &measured_ld_ch, 1, 10e-6);
	 	        passFlag &= tester->DLog(HCOVICHK_AUTONUM, "Force I", (-1.0 * measured_ld_ch), imaxLow, imaxHigh, ((STI_UNITS)units), comment, slot, test_channel);

				//imaxNom = measured_ld_ch;
				//imaxLow = imaxNom * 1.10;	// low limit
				//imaxHigh = imaxNom * 0.90;	// high limit

				hcovi->MeasureCurrent( slot, test_channel, &measured_tt_ch, 1, 10e-6);
	 	        passFlag &= tester->DLog(HCOVICHK_AUTONUM, "Measure I", measured_tt_ch, imaxLow, imaxHigh, ((STI_UNITS)units), comment, slot, test_channel);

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
