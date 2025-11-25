/*
 * Copyright (c) 2004 LTX Corporation.
 * All Rights Reserved
 */

// =========================================================================
// Gate ON/OFF Check
// ========================================================================= 

#include "HcoviChecker.h"
#include "LbSupport.h"          // For DcvLoadboardInterface::


bool Test_GateOnOff( UINT slot)
{
	// =========================================================================
	// 
	// ========================================================================= 
    char comment[512];
    double measured1;
    int m_time = 3;
	int channel;
	BOOL Gate_off_state, Gate_on_state;
	BOOL passFlag = TRUE;

    tester->DLogTestTitle("hcovi_ck: Gate OnOff");

	hcovi->BoardInit( slot);
	WaitmSec (10);

		/* Check inital state of Gate On/Off */
		for ( channel = 1 ; channel <= 8 ; channel++)
        {

			sprintf(comment,"Initial Gate ON/OFF state");

			Gate_on_state = hcovi->IsGatedOn( slot, channel);
			passFlag &= tester->DLog(abs(HCOVICHK_AUTONUM),"Gate On, IsGatedOn state", Gate_on_state, 0, 0, U_INT, comment, slot, channel); 

			Gate_off_state = hcovi->IsGatedOff( slot, channel);
			passFlag &= tester->DLog(HCOVICHK_AUTONUM,"Gate On, IsGatedOff state", Gate_off_state, 1, 1, U_INT, comment, slot, channel); 

		}


		/* Setup a voltage and measure it with Gate Off and with Gate On */
        int numDlog = 2; // number of DLog call in above for loop, this is to keep testID allign
		for ( channel = 1 ; channel <= 8 ; channel++)
        {

			hcovi->SetCompensation( slot, channel, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_50US);

			sprintf(comment,"Force V 4V with Gate OFF state");

			hcovi->SetVoltage( slot, channel, 4.0, 0.0005, -0.0005, HCOVI_RANGE_500UA, HCOVI_RANGE_8V);
			//hcovi->GateOff( slot, channel);  
            WaitmSec (m_time);
            hcovi->MeasureVoltage (slot, channel, &measured1, HCOVI_RANGE_8V, 1, 10e-6);
  	        passFlag &= tester->DLog(abs(HCOVICHK_AUTONUM)*(numDlog + 1), "Gate Off Measure V", measured1, -0.2, 0.2, U_V, comment, slot, channel);

			Gate_on_state = hcovi->IsGatedOn( slot, channel);
			passFlag &= tester->DLog(HCOVICHK_AUTONUM,"Gate On, IsGatedOn state", Gate_on_state, 0, 0, U_INT, comment, slot, channel); 

			Gate_off_state = hcovi->IsGatedOff( slot, channel);
			passFlag &= tester->DLog(HCOVICHK_AUTONUM,"Gate On, IsGatedOff state", Gate_off_state, 1, 1, U_INT, comment, slot, channel); 

			sprintf(comment,"Force V 4V with Gate ON state");

			hcovi->GateOn( slot, channel);  
            WaitmSec (m_time);
            hcovi->MeasureVoltage (slot, channel, &measured1, HCOVI_RANGE_8V, 1, 10e-6);
  	        passFlag &= tester->DLog(HCOVICHK_AUTONUM, "Gate On Measure V", measured1, 3.5, 4.5, U_V, comment, slot, channel);

			Gate_on_state = hcovi->IsGatedOn( slot, channel);
			passFlag &= tester->DLog(HCOVICHK_AUTONUM,"Gate On, IsGatedOn state", Gate_on_state, 1, 1, U_INT, comment, slot, channel); 

			Gate_off_state = hcovi->IsGatedOff( slot, channel);
			passFlag &= tester->DLog(HCOVICHK_AUTONUM,"Gate On, IsGatedOff state", Gate_off_state, 0, 0, U_INT, comment, slot, channel); 

			hcovi->GateOff( slot, channel);  
		}

	hcovi->BoardInit( slot);

	g_passFlag &= passFlag;
	return passFlag;
}
