/*
 * Copyright (c) 2004 LTX Corporation.
 * All Rights Reserved
 */

// =========================================================================
// Measure Voltage Ranges Check
// ========================================================================= 

#include "HcoviChecker.h"
#include "LbSupport.h"          // For DcvLoadboardInterface::


bool Test_MeasV_Ranges( UINT slot)
{
	// =========================================================================
	// This test will Force Voltage 0.5V on the 8V range  on channel 1 and will  
	// Measure the Voltage on the 8V, 4V, 2V, and 1V. This will verify the gain
	// stage of the ADC circuit.
	// ========================================================================= 
    char comment[512];
    double measured1;
    int m_time = 3;
	int channel, vrange;
	BOOL passFlag = TRUE;

    tester->DLogTestTitle("hcovi_ck: MeasureV VRange");

	hcovi->BoardInit( slot);
	WaitmSec (10);

		for ( channel = 1 ; channel <= 1 ; channel++)
        {

			hcovi->SetCompensation( slot, channel, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_50US);

			hcovi->GateOn( slot, channel);  

			/********************************************************/
			/* Test Volt Meter (ADC Circuit) Measure Voltage Ranges */
			/********************************************************/
			hcovi->SetVoltage( slot, channel, 0.5, 0.0005, -0.0005, HCOVI_RANGE_500UA, HCOVI_RANGE_8V);
            WaitmSec (m_time);

			for ( vrange = HCOVI_RANGE_1V ; vrange >= HCOVI_RANGE_8V ; vrange--)
			{
				sprintf(comment,"%s", GetRangeString((HCOVI_RANGES) vrange));
                hcovi->MeasureVoltage (slot, channel, &measured1, (HCOVI_RANGES) vrange, 1, 10e-6);
  	            passFlag &= tester->DLog(abs(HCOVICHK_AUTONUM), "Measure V Ranges", measured1, 0.25, 0.75, U_V, comment, slot, channel);
			}

			hcovi->GateOff( slot, channel);
		}


	hcovi->BoardInit( slot);

	g_passFlag &= passFlag;
	return passFlag;
}
