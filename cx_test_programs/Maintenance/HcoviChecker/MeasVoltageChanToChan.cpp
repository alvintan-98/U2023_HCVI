/*
 * Copyright (c) 2004 LTX Corporation.
 * All Rights Reserved
 */

// =========================================================================
// Measure Voltage Between Channels Check
// ========================================================================= 

#include "HcoviChecker.h"
#include "LbSupport.h"          // For DcvLoadboardInterface::


bool Test_MeasV_Chan_to_Chan( UINT slot)
{
	// =========================================================================
	// The purpose of this test is to verify the hardware can measure voltage 
	// between channels. This test will Force 6V on one channel and force 4V on
	// another channel. The voltage between the two channels are them measured.
	// All the possible combinations are tested to ensure all switches are present
	// and functional.
	// =========================================================================

    char comment[512];
    double measured1;
    int m_time = 3;
	int channel_i, channel_j;
	BOOL passFlag = TRUE;

    tester->DLogTestTitle("hcovi_ck: MeasureV Channel to Channel");

	hcovi->BoardInit( slot);
	WaitmSec (10);

		/* Preform single measurement */
        for (channel_i = 1 ; channel_i <= 8 ; channel_i++)
        {
            for (channel_j = 1 ; channel_j <= 8 ; channel_j++)
            {
                if (channel_i != channel_j)
                {
					sprintf(comment,"Channels %d to %d", channel_i, channel_j);

					hcovi->SetCompensation( slot, channel_i, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_50US);
					hcovi->SetCompensation( slot, channel_j, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_50US);

					hcovi->GateOn( slot, channel_i);  
					hcovi->GateOn( slot, channel_j);  

					hcovi->SetVoltage( slot, channel_i, 6.0, 0.0005, -0.0005, HCOVI_RANGE_500UA, HCOVI_RANGE_8V);
					hcovi->SetVoltage( slot, channel_j, 4.0, 0.0005, -0.0005, HCOVI_RANGE_500UA, HCOVI_RANGE_8V);

					WaitmSec (m_time);
	                hcovi->MeasureDifferential (slot, channel_i, channel_j, &measured1, HCOVI_RANGE_8V, 1, 5.04e-6);
 			        passFlag &= tester->DLog((channel_j == 1) ? abs(HCOVICHK_AUTONUM) : HCOVICHK_AUTONUM, "Measure V Differential", measured1, 1.5, 2.5, U_V, comment, slot, channel_i);
 
					hcovi->SetVoltage( slot, channel_i, -4.0, 0.0005, -0.0005, HCOVI_RANGE_500UA, HCOVI_RANGE_8V);
					hcovi->SetVoltage( slot, channel_j, 4.0, 0.0005, -0.0005, HCOVI_RANGE_500UA, HCOVI_RANGE_8V);

					WaitmSec (m_time);
	                hcovi->MeasureDifferential (slot, channel_i, channel_j, &measured1, HCOVI_RANGE_8V, 1, 5.04e-6);
 			        passFlag &= tester->DLog(HCOVICHK_AUTONUM, "Measure V Differential", measured1, -8.5, -7.5, U_V, comment, slot, channel_i);

					hcovi->SetVoltage( slot, channel_i, 0.0, 0.0005, -0.0005, HCOVI_RANGE_500UA, HCOVI_RANGE_8V);
					hcovi->SetVoltage( slot, channel_j, 0.0, 0.0005, -0.0005, HCOVI_RANGE_500UA, HCOVI_RANGE_8V);

					hcovi->GateOff( slot, channel_i);  
					hcovi->GateOff( slot, channel_j);  

                }
            }
        }

	hcovi->BoardInit( slot);

	g_passFlag &= passFlag;
	return passFlag;
}
