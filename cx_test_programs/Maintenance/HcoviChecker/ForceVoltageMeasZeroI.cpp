/*
 * Copyright (c) 2004 LTX Corporation.
 * All Rights Reserved
 */

// =========================================================================
// Force Voltage Measure Zero Current Check
// ========================================================================= 

#include "HcoviChecker.h"
#include "LbSupport.h"          // For DcvLoadboardInterface::


bool Test_ForceV_MeasZeroI( UINT slot)
{
	// =========================================================================
	// This test will Force Voltage a voltage on the 4V and 8V ranges and 
	// Measure the Current on all the ammeter ranges with onload present. 
	// There should not be any current flow therefore Zero Current should be measured. 
	// ========================================================================= 

	char comment[512];
    double measured1;
    int m_time = 5;
	int channel;
	BOOL passFlag = TRUE;
	int units;
	int irange, vrange;
	double imax, imaxHigh, imaxLow;

    tester->DLogTestTitle("hcovi_ck: ForceV MeasureI Zero");

	hcovi->BoardInit( slot);
	WaitmSec (10);

		for ( channel = 1 ; channel <= 8 ; channel++)
        {
			for ( irange = HCOVI_RANGE_5UA ; irange >= HCOVI_RANGE_1A ; irange--)
            {
				for ( vrange = HCOVI_RANGE_4V ; vrange >= HCOVI_RANGE_8V ; vrange--)
				{
					/* Determine Units */
					if (irange > HCOVI_RANGE_5MA)
						units = (STI_UNITS)U_uA;
					else if (irange > HCOVI_RANGE_1A)
						units = (STI_UNITS)U_mA;
					else
						units = (STI_UNITS)U_A;

					hcovi->SetCompensation( slot, channel, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_50US);

					sprintf(comment,"%s, %s", GetRangeString((HCOVI_RANGES) vrange), GetRangeString((HCOVI_RANGES) irange));

					imax = hcovi->RangeMaximum((HCOVI_RANGES)irange);
					imaxLow = -imax /100.0;	// low limit
					imaxHigh = imax /100.0;	// high limit

					hcovi->GateOn( slot, channel);  

					if (vrange == HCOVI_RANGE_4V)
					{
						hcovi->SetVoltage( slot, channel, 4.0, imax, -imax, (HCOVI_RANGES)irange, HCOVI_RANGE_4V);
   						WaitmSec (m_time);	
						hcovi->MeasureCurrent (slot, channel, &measured1, 1, 1);
						passFlag &= tester->DLog((irange == HCOVI_RANGE_5UA) ? abs(HCOVICHK_AUTONUM) : HCOVICHK_AUTONUM, "Force 4 V Measure Zero I", measured1, imaxLow, imaxHigh, ((STI_UNITS)units), comment, slot, channel);

						hcovi->SetVoltage( slot, channel, -2.0, imax, -imax, (HCOVI_RANGES)irange, HCOVI_RANGE_4V);
						WaitmSec (m_time);
						hcovi->MeasureCurrent (slot, channel, &measured1, 1, 1);
				        passFlag &= tester->DLog(HCOVICHK_AUTONUM, "Force -2 V Measure Zero I", measured1, imaxLow, imaxHigh, ((STI_UNITS)units), comment, slot, channel);
					}
					else	//8V Range
					{
						hcovi->SetVoltage( slot, channel, 8.0, imax, -imax, (HCOVI_RANGES)irange, HCOVI_RANGE_8V);
   						WaitmSec (m_time);	
						hcovi->MeasureCurrent (slot, channel, &measured1, 1, 1);
						passFlag &= tester->DLog(HCOVICHK_AUTONUM, "Force 8 V Measure Zero I", measured1, imaxLow, imaxHigh, ((STI_UNITS)units), comment, slot, channel);

						hcovi->SetVoltage( slot, channel, -2.0, imax, -imax, (HCOVI_RANGES)irange, HCOVI_RANGE_8V);
						WaitmSec (m_time);
						hcovi->MeasureCurrent (slot, channel, &measured1, 1, 1);
				        passFlag &= tester->DLog(HCOVICHK_AUTONUM, "Force -2 V Measure Zero I", measured1, imaxLow, imaxHigh, ((STI_UNITS)units), comment, slot, channel);
					}

					hcovi->GateOff( slot, channel);
				}
            }
        }

	hcovi->BoardInit( slot);

	g_passFlag &= passFlag;
	return passFlag;
}
