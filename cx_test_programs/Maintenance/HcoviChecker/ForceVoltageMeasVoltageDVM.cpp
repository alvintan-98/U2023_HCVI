/*
 * Copyright (c) 2004 LTX Corporation.
 * All Rights Reserved
 *
 * 12 May 2011 Armen Kharachtryan
 * Restored resolution parameter to all DVM setups.
 * Moved DVM setups to outside the loops, to avoid hot-switching of ranges.
 * Fixed "missing delay before DVM measurement" bug using 10mS as default
 */

// =========================================================================
// Force Voltage Measure Voltage using system DVM Check
// ========================================================================= 

#include "HcoviChecker.h"
#include "LbSupport.h"          // For DcvLoadboardInterface::
#include "DcvMeter.h"          // For g_dcv_meter->

bool Test_ForceV_MeasV_DVM( UINT slot)
{
	// =========================================================================
	// This test will Force Voltage Measure Voltage on all the force voltage 
	// ranges (4V, 8V) and use the system DVM via the Calbus.
	// ========================================================================= 
    char comment[512];
    double measured1;
    double DVMmeasured1;
	double forceV;
	double vmax, vmaxNom, vmaxLow, vmaxHigh;
    int m_time = 3;
	int channel;
	int start;
	int vrange, per_vrange;
	BOOL passFlag = TRUE;
	UINT sbaSlot = SbaSlotForCageSlot(slot);

    tester->DLogTestTitle("hcovi_ck: ForceV MeasureV DVM");

	sba->BoardInit(sbaSlot);
	hcovi->BoardInit( slot);
	WaitmSec (10);

		/* connect System DVM (Voltage mode) to the CAL bus with reference to GND. */
	    sba->ConnectDVMVoltage(sbaSlot);

		for ( channel = 1 ; channel <= 8 ; channel++)
		{
			hcovi->SetCompensation( slot, channel, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_50US);

			/* connect the channel to the CAL bus. */
			hcovi->SetRelays(slot, channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
			hcovi->ConnectLocalGroundSense(slot, HCOVI_RELAY_CLOSE);

			for ( vrange = HCOVI_RANGE_4V ; vrange >= HCOVI_RANGE_8V ; vrange--)
			{
				Set_Meter_Config_HCOVI((HCOVI_RANGES) vrange);
				if (vrange == HCOVI_RANGE_4V)
					start = -50;
				else
					start = -25;

				for ( per_vrange = start ; per_vrange <= 100 ; per_vrange = per_vrange + 25)
				{

					vmax = hcovi->RangeMaximum((HCOVI_RANGES)vrange);

					forceV = vmax * per_vrange/100;

					hcovi->SetVoltage( slot, channel, forceV, 0.0005, -0.0005, HCOVI_RANGE_500UA, (HCOVI_RANGES)vrange);
					hcovi->GateOn( slot, channel);  
					WaitmSec (m_time);

					if (forceV == 0.0)
					{
						vmaxNom = forceV;
						vmaxLow = vmaxNom - (vmax * 0.01);	// low limit
						vmaxHigh = vmaxNom + (vmax * 0.01);	// high limit
					}
					else if (forceV < 0.0)
					{
						vmaxNom = forceV;
						vmaxLow = vmaxNom * 1.05;	// low limit
						vmaxHigh = vmaxNom * 0.95;	// high limit
					}
					else
					{
						vmaxNom = forceV;
						vmaxLow = vmaxNom * 0.95;	// low limit
						vmaxHigh = vmaxNom * 1.05;	// high limit
					}

					sprintf(comment,"%s", GetRangeString((HCOVI_RANGES)vrange));

					g_dcv_meter->make_meter_measurement(DVMmeasured1);
	    			passFlag &= tester->DLog((vrange == HCOVI_RANGE_4V && per_vrange == start) ? abs(HCOVICHK_AUTONUM) : HCOVICHK_AUTONUM, "Force V DVM Measure V", DVMmeasured1, vmaxLow, vmaxHigh, U_V, comment, slot, channel);

					hcovi->MeasureVoltage (slot, channel, &measured1, (HCOVI_RANGES)vrange, 1, 10e-6);
	    			passFlag &= tester->DLog(HCOVICHK_AUTONUM, "Measure V", measured1, vmaxLow, vmaxHigh, U_V, comment, slot, channel);

					hcovi->GateOff( slot, channel);
				}
			}

			WaitmSec (m_time);

			/* disconnect the channel to the CAL bus. */
			hcovi->SetRelays( slot, channel, HCOVI_RELAY_OPEN, HCOVI_RELAY_CALIBRATION);
			hcovi->ConnectLocalGroundSense(slot, HCOVI_RELAY_OPEN);

		}

		/* disconnect the DVM. */
	    sba->DisconnectDVM();

	hcovi->BoardInit( slot);
	sba->BoardInit(sbaSlot);

	g_passFlag &= passFlag;
	return passFlag;
}
