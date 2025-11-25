/*
 * Copyright (c) 2004 LTX Corporation.
 * All Rights Reserved
 */

// =========================================================================
// Clamp Alarm Check
// ========================================================================= 

#include "HcoviChecker.h"
#include "LbSupport.h"          // For DcvLoadboardInterface::

bool Test_ClampAlarm ( UINT slot)
{
	// =========================================================================
	// 
	// 
	// ========================================================================= 
    char comment[512];
	int m_time = 3;
	int channel;
	BOOL Clamped;
	STEPREG A_state;
	BOOL passFlag = TRUE;
	UINT sbaSlot = SbaSlotForCageSlot(slot);

    tester->DLogTestTitle("hcovi_ck: Clamp Alarm");

	sba->BoardInit(sbaSlot);
	hcovi->BoardInit( slot);
	WaitmSec (10);

		/* Test +/- Voltage clamp Alarm in FI mode */

		for ( channel = 1 ; channel <= 8 ; channel++)
        {

			hcovi->SetCompensation( slot, channel, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_50US);

			hcovi->SetCurrent( slot, channel, 100e-6, 4.0, -1.0, HCOVI_RANGE_500UA);
			hcovi->GateOn( slot, channel);
			WaitmSec (m_time);
			hcovi->ClearClampAlarms( slot);
			A_state = hcovi->ClampAlarms( slot, channel);
			sprintf(comment,"Plus Voltage Clamp");
			passFlag &= tester->DLog(abs(HCOVICHK_AUTONUM),"Clamp Alarm", A_state, 1, 1, U_INT, comment, slot, channel); 
			hcovi->GateOff( slot, channel);

			hcovi->SetVoltage( slot, channel, 0.0, 0.0005, -0.0005, HCOVI_RANGE_500UA, HCOVI_RANGE_8V);
			hcovi->GateOn( slot, channel);
			WaitmSec (m_time);
			hcovi->ClearClampAlarms( slot);
			Clamped = hcovi->ClampAlarms( slot);
			passFlag &= tester->DLog(HCOVICHK_AUTONUM,"Clamp Alarm Clear", Clamped, 0, 0, U_INT, comment, slot, channel); 
			hcovi->GateOff( slot, channel);

			hcovi->SetCurrent( slot, channel, -100e-6, 4.0, -1.0, HCOVI_RANGE_500UA);
			hcovi->GateOn( slot, channel);
			WaitmSec (m_time);
			hcovi->ClearClampAlarms( slot);
			A_state = hcovi->ClampAlarms( slot, channel);
			sprintf(comment,"Minus Voltage Clamp");
			passFlag &= tester->DLog(HCOVICHK_AUTONUM,"Clamp Alarm", A_state, 2, 2, U_INT, comment, slot, channel); 
			hcovi->GateOff( slot, channel);

			hcovi->SetVoltage( slot, channel, 0.0, 0.0005, -0.0005, HCOVI_RANGE_500UA, HCOVI_RANGE_8V);
			hcovi->GateOn( slot, channel);
			WaitmSec (m_time);
			hcovi->ClearClampAlarms( slot);
			Clamped = hcovi->ClampAlarms( slot);
			passFlag &= tester->DLog(HCOVICHK_AUTONUM,"Clamp Alarm Clear", Clamped, 0, 0, U_INT, comment, slot, channel); 
			hcovi->GateOff( slot, channel);

		}

		/* Test +/- Current clamp Alarm in FV mode */

		sba->SetCalBusRelay( sbaSlot, SBA_RELAY_HI_FORCE_CAL, SBA_RELAY_CLOSE); //SSBA relay K4
		sba->SetCalBusRelay( sbaSlot, SBA_RELAY_HI_FORCE_ANA1, SBA_RELAY_CLOSE); //SSBA relay K10
		sba->SetCalBusRelay( sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_CLOSE); //SSBA relay K8
		sba->SetCalBusRelay( sbaSlot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_CLOSE); //SSBA relay K14

        int numDlog = 4; // number of DLog call above channel loop
		for ( channel = 1 ; channel <= 8 ; channel++)
        {

			/* connect the channel to GND via the CAL bus. */
			hcovi->SetRelays( slot, channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
			WaitmSec (m_time);

			hcovi->SetVoltage( slot, channel, 0.5, 0.0005, -0.0005, HCOVI_RANGE_500UA, HCOVI_RANGE_8V);
			hcovi->GateOn( slot, channel);
			WaitmSec (m_time);
			hcovi->ClearClampAlarms( slot);
			A_state = hcovi->ClampAlarms( slot, channel);
			sprintf(comment,"Plus Current Clamp");
			passFlag &= tester->DLog(abs(HCOVICHK_AUTONUM)*(numDlog + 1),"Clamp Alarm", A_state, 1, 1, U_INT, comment, slot, channel); 
			hcovi->GateOff( slot, channel);

			hcovi->SetCurrent( slot, channel, 0.0, 8.0, -2.0, HCOVI_RANGE_500UA);
			hcovi->GateOn( slot, channel);
			WaitmSec (m_time);
			hcovi->ClearClampAlarms( slot);
			Clamped = hcovi->ClampAlarms( slot);
			passFlag &= tester->DLog(HCOVICHK_AUTONUM,"Clamp Alarm Clear", Clamped, 0, 0, U_INT, comment, slot, channel); 
			hcovi->GateOff( slot, channel);

			hcovi->SetVoltage( slot, channel, -0.5, 0.0005, -0.0005, HCOVI_RANGE_500UA, HCOVI_RANGE_8V);
			hcovi->GateOn( slot, channel);
			WaitmSec (m_time);
			hcovi->ClearClampAlarms( slot);
			A_state = hcovi->ClampAlarms( slot, channel);
			sprintf(comment,"Minus Current Clamp");
			passFlag &= tester->DLog(HCOVICHK_AUTONUM,"Clamp Alarm", A_state, 2, 2, U_INT, comment, slot, channel); 
			hcovi->GateOff( slot, channel);

			hcovi->SetCurrent( slot, channel, 0.0, 8.0, -2.0, HCOVI_RANGE_500UA);
			hcovi->GateOn( slot, channel);
			WaitmSec (m_time);
			hcovi->ClearClampAlarms( slot);
			Clamped = hcovi->ClampAlarms( slot);
			passFlag &= tester->DLog(HCOVICHK_AUTONUM,"Clamp Alarm Clear", Clamped, 0, 0, U_INT, comment, slot, channel); 
			hcovi->GateOff( slot, channel);

			hcovi->SetRelays( slot, channel, HCOVI_RELAY_OPEN, HCOVI_RELAY_CALIBRATION);
			WaitmSec (m_time);

		}

		/* disconnect the channel from GND and the CAL bus. */
		sba->SetCalBusRelay( sbaSlot, SBA_RELAY_HI_FORCE_CAL, SBA_RELAY_OPEN); //SSBA relay K4
		sba->SetCalBusRelay( sbaSlot, SBA_RELAY_HI_FORCE_ANA1, SBA_RELAY_OPEN); //SSBA relay K10
		sba->SetCalBusRelay( sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_OPEN); //SSBA relay K8
		sba->SetCalBusRelay( sbaSlot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_OPEN); //SSBA relay K14


	hcovi->BoardInit( slot);
	sba->BoardInit(sbaSlot);

	g_passFlag &= passFlag;
	return passFlag;
}
