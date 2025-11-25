/*
 * Copyright (c) 2004 LTX Corporation.
 * All Rights Reserved
 */

// =========================================================================
// Voltage Clamp Check
// ========================================================================= 

#include "HcoviChecker.h"
#include "LbSupport.h"          // For DcvLoadboardInterface::

bool Test_VClamps( UINT slot)
{
	// =========================================================================
	// This test will set the voltage clamps to a Percentage (25%, 50%, 75% and 
	// 100%) of the voltage range. It forces current (100uA) and with no load
	// (open circuit). The voltage will be measured to ensure it is at the
	// Vclamp value.
	// ========================================================================= 
    char comment[512];
    double measured1;
    int m_time = 3;
	int channel;
	int per_range;
	double vclamp, vclampLo, vclampHi;
	double Pvclamp, Nvclamp;
	BOOL passFlag = TRUE;

    tester->DLogTestTitle("hcovi_ck: VClamp");

	hcovi->BoardInit( slot);
	WaitmSec (10);

		for ( channel = 1 ; channel <= 8 ; channel++)
        {
			for ( per_range = 25 ; per_range <= 100 ; per_range= per_range + 25)
			{

				hcovi->SetCompensation( slot, channel, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_50US);

				hcovi->GateOn( slot, channel);  

				sprintf(comment,"%d Percent of VClamp range +8V/-2V", per_range);
				vclamp = hcovi->RangeMaximum(HCOVI_RANGE_8V);

				/* Percent of range*/
				Pvclamp = vclamp * (float(per_range)/100.0);
				Nvclamp = -2.0 * (float(per_range)/100.0);

				hcovi->SetCurrent( slot, channel, 0.0001, Pvclamp, Nvclamp, HCOVI_RANGE_500UA);
				WaitmSec (m_time);
				hcovi->MeasureVoltage (slot, channel, &measured1, HCOVI_RANGE_8V, 1, 10e-6);
				vclampLo = (Pvclamp + 0.16) * 0.8; // Added 0.16 for Vclamp offset for -01
				vclampHi = (Pvclamp + 0.16) * 1.2; // Added 0.16 for Vclamp offset for -01
 		        passFlag &= tester->DLog((per_range == 25) ? abs(HCOVICHK_AUTONUM) : HCOVICHK_AUTONUM, "VClamps, Force I Measure V", measured1, vclampLo, vclampHi, U_V, comment, slot, channel);

				hcovi->SetCurrent( slot, channel, -0.0001, Pvclamp, Nvclamp, HCOVI_RANGE_500UA);
				WaitmSec (m_time);
				hcovi->MeasureVoltage (slot, channel, &measured1, HCOVI_RANGE_8V, 1, 10e-6);
				vclampLo = (Nvclamp - 0.16) * 0.8; // Added 0.16 for Vclamp offset for -01
				vclampHi = (Nvclamp - 0.16) * 1.2; // Added 0.16 for Vclamp offset for -01
 		        passFlag &= tester->DLog(HCOVICHK_AUTONUM, "VClamps, Force I Measure V", measured1, vclampHi, vclampLo, U_V, comment, slot, channel);

				hcovi->GateOff( slot, channel);
            }
		}

	g_passFlag &= passFlag;
	return passFlag;
}
