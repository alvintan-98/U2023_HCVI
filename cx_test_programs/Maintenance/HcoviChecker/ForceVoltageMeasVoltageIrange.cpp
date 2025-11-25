/*
 * Copyright (c) 2004 LTX Corporation.
 * All Rights Reserved
 */

// =========================================================================
// Force Voltage Measure Voltage on all Current ranges Check
// ========================================================================= 

#include "HcoviChecker.h"
#include "LbSupport.h"          // For DcvLoadboardInterface::


bool Test_ForceV_MeasV_Irange( UINT slot)
{
	// =========================================================================
	// This test will Force Voltage Measure Voltage on all the ammeter ranges
	// to ensure all the resistors and switches are present and functional.  
	// The ammeter ranges are set via setting IClamp.
	// ========================================================================= 

	char comment[512];
    double measured1;
    int m_time = 3;
	int channel;
	double imax;
	BOOL passFlag = TRUE;
	int irange;

    tester->DLogTestTitle("hcovi_ck: ForceV MeasureV IRange");

	hcovi->BoardInit( slot);
	WaitmSec (10);

		for ( channel = 1 ; channel <= 8 ; channel++)
        {
			for ( irange = HCOVI_RANGE_5UA ; irange >= HCOVI_RANGE_1A ; irange--)
			{

				imax = hcovi->RangeMaximum((HCOVI_RANGES)irange);

				hcovi->SetCompensation( slot, channel, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_50US);

				sprintf(comment,"%s, %s", GetRangeString(HCOVI_RANGE_8V), GetRangeString((HCOVI_RANGES) irange));

				hcovi->GateOn( slot, channel);  


				hcovi->SetVoltage( slot, channel, 8.0, imax, -imax, (HCOVI_RANGES)irange, HCOVI_RANGE_8V);
   				WaitmSec (m_time);	
				hcovi->MeasureVoltage (slot, channel, &measured1, HCOVI_RANGE_8V, 1, 10e-6);
		        passFlag &= tester->DLog((irange == HCOVI_RANGE_5UA) ? abs(HCOVICHK_AUTONUM) : HCOVICHK_AUTONUM, "Force V Measure V Different Iranges", measured1, 7.5, 8.5, U_V, comment, slot, channel);

				hcovi->SetVoltage( slot, channel, -2.0, imax, -imax, (HCOVI_RANGES)irange, HCOVI_RANGE_8V);
				WaitmSec (m_time);
				hcovi->MeasureVoltage (slot, channel, &measured1, HCOVI_RANGE_8V, 1, 10e-6);
    	        passFlag &= tester->DLog(HCOVICHK_AUTONUM, "Force V Measure V Different Iranges", measured1, -2.5, -1.5, U_V, comment, slot, channel);

				hcovi->GateOff( slot, channel);
			}
        }

	hcovi->BoardInit( slot);

	g_passFlag &= passFlag;
	return passFlag;
}
