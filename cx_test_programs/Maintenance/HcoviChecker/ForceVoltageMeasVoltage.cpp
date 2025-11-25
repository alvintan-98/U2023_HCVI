/*
 * Copyright (c) 2004 LTX Corporation.
 * All Rights Reserved
 */

// =========================================================================
// Force Voltage Measure Voltage Check
// ========================================================================= 

#include "HcoviChecker.h"
#include "LbSupport.h"          // For DcvLoadboardInterface::


bool Test_ForceV_MeasV( UINT slot)
{
	// =========================================================================
	// This test will Force Voltage Measure Voltage on all the force voltage 
	// ranges (4V, 8V).
	// ========================================================================= 
    char comment[512];
    double measured1;
    int m_time = 3;
    int channel;
	BOOL passFlag = TRUE;

    tester->DLogTestTitle("hcovi_ck: ForceV MeasureV");

	hcovi->BoardInit( slot);
	WaitmSec (10);

		for ( channel = 1 ; channel <= 8 ; channel++)
        {

			hcovi->SetCompensation( slot, channel, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_50US);

			hcovi->GateOn( slot, channel);  

			/************************/
			/* Test FVMV 4V Range   */
			/************************/
			sprintf(comment,"%s", GetRangeString(HCOVI_RANGE_4V));

			hcovi->SetVoltage( slot, channel, 0.0, 0.0005, -0.0005, HCOVI_RANGE_500UA, HCOVI_RANGE_4V);
            WaitmSec (m_time);
            hcovi->MeasureVoltage (slot, channel, &measured1, HCOVI_RANGE_4V, 1, 10e-6);
	    	passFlag &= tester->DLog(abs(HCOVICHK_AUTONUM), "Force V Measure V", measured1, -0.2, 0.2, U_V, comment, slot, channel);

			hcovi->SetVoltage( slot, channel, 4.0, 0.0005, -0.0005, HCOVI_RANGE_500UA, HCOVI_RANGE_4V);
   			WaitmSec (m_time);	
            hcovi->MeasureVoltage (slot, channel, &measured1, HCOVI_RANGE_4V, 1, 10e-6);
	    	passFlag &= tester->DLog(HCOVICHK_AUTONUM, "Force V Measure V", measured1, 3.5, 4.5, U_V, comment, slot, channel);

			hcovi->SetVoltage( slot, channel, -2.0, 0.0005, -0.0005, HCOVI_RANGE_500UA, HCOVI_RANGE_4V);
			WaitmSec (m_time);
            hcovi->MeasureVoltage (slot, channel, &measured1, HCOVI_RANGE_4V, 1, 10e-6);
    		passFlag &= tester->DLog(HCOVICHK_AUTONUM, "Force V Measure V", measured1, -2.5, -1.5, U_V, comment, slot, channel);

			hcovi->SetVoltage( slot, channel, 2.0, 0.0005, -0.0005, HCOVI_RANGE_500UA, HCOVI_RANGE_4V);
			WaitmSec (m_time);
            hcovi->MeasureVoltage (slot, channel, &measured1, HCOVI_RANGE_4V, 1, 10e-6);
    		passFlag &= tester->DLog(HCOVICHK_AUTONUM, "Force V Measure V", measured1, 1.5, 2.5, U_V, comment, slot, channel);

			hcovi->SetVoltage( slot, channel, -1.0, 0.0005, -0.0005, HCOVI_RANGE_500UA, HCOVI_RANGE_4V);
			WaitmSec (m_time);
            hcovi->MeasureVoltage (slot, channel, &measured1, HCOVI_RANGE_4V, 1, 10e-6);
    		passFlag &= tester->DLog(HCOVICHK_AUTONUM, "Force V Measure V", measured1, -1.5, -0.5, U_V, comment, slot, channel);

			/************************/
			/* Test FVMV 8V Range   */
			/************************/
			sprintf(comment,"%s", GetRangeString(HCOVI_RANGE_8V));

			hcovi->SetVoltage( slot, channel, 0.0, 0.0005, -0.0005, HCOVI_RANGE_500UA, HCOVI_RANGE_8V);
            WaitmSec (m_time);
            hcovi->MeasureVoltage (slot, channel, &measured1, HCOVI_RANGE_8V, 1, 10e-6);
	    	passFlag &= tester->DLog(HCOVICHK_AUTONUM, "Force V Measure V", measured1, -0.2, 0.2, U_V, comment, slot, channel);

			hcovi->SetVoltage( slot, channel, 8.0, 0.0005, -0.0005, HCOVI_RANGE_500UA, HCOVI_RANGE_8V);
   			WaitmSec (m_time);	
            hcovi->MeasureVoltage (slot, channel, &measured1, HCOVI_RANGE_8V, 1, 10e-6);
	    	passFlag &= tester->DLog(HCOVICHK_AUTONUM, "Force V Measure V", measured1, 7.5, 8.5, U_V, comment, slot, channel);

			hcovi->SetVoltage( slot, channel, -2.0, 0.0005, -0.0005, HCOVI_RANGE_500UA, HCOVI_RANGE_8V);
			WaitmSec (m_time);
            hcovi->MeasureVoltage (slot, channel, &measured1, HCOVI_RANGE_8V, 1, 10e-6);
    		passFlag &= tester->DLog(HCOVICHK_AUTONUM, "Force V Measure V", measured1, -2.5, -1.5, U_V, comment, slot, channel);

			hcovi->SetVoltage( slot, channel, 4.0, 0.0005, -0.0005, HCOVI_RANGE_500UA, HCOVI_RANGE_8V);
			WaitmSec (m_time);
            hcovi->MeasureVoltage (slot, channel, &measured1, HCOVI_RANGE_8V, 1, 10e-6);
    		passFlag &= tester->DLog(HCOVICHK_AUTONUM, "Force V Measure V", measured1, 3.5, 4.5, U_V, comment, slot, channel);

			hcovi->SetVoltage( slot, channel, -1.0, 0.0005, -0.0005, HCOVI_RANGE_500UA, HCOVI_RANGE_8V);
			WaitmSec (m_time);
            hcovi->MeasureVoltage (slot, channel, &measured1, HCOVI_RANGE_8V, 1, 10e-6);
    		passFlag &= tester->DLog(HCOVICHK_AUTONUM, "Force V Measure V", measured1, -1.5, -0.5, U_V, comment, slot, channel);

			hcovi->GateOff( slot, channel);
		}

	hcovi->BoardInit( slot);

	g_passFlag &= passFlag;
	return passFlag;
}
