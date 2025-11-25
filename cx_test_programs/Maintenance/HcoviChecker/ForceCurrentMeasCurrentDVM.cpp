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
// Force Current Measure Current Check
// ========================================================================= 

#include "HcoviChecker.h"
#include "LbSupport.h"          // For DcvLoadboardInterface::
#include "DcvMeter.h"          // For g_dcv_meter->

bool Test_ForceI_MeasI_DVM( UINT slot)
{
	// =========================================================================
	// This test will Force Current Measure current on 5 of the 6 force current 
	// ranges (500uA, 5mA, 50mA,1A).  This is due to the accurracy limitations
	// of the system DVM. The Test channel will be connect to GND via the system DVM
	// and CalBus.
	// ========================================================================= 
    char comment[512];
    double measured1;
    double DVMmeasured1;
    double forceI;
    int m_time = 3;
	int channel;
	int units;
	int irange, per_irange;
	double imax, imaxNom, imaxHigh, imaxLow;
	BOOL passFlag = TRUE;
	UINT sbaSlot = SbaSlotForCageSlot(slot);

    tester->DLogTestTitle("hcovi_ck: ForceI MeasureI DVM");

	sba->BoardInit(sbaSlot);
	hcovi->BoardInit( slot);
	WaitmSec (10);

		/* connect System DVM (Current mode) to the CAL bus with reference to GND. */
		//sba->ConnectDVMCurrent(slot);
		sba->SetDVMRelay(slot, SSBA_RELAY_IMEASURE_DVM, SBA_RELAY_CLOSE);
		sba->SetDVMRelay(slot, SSBA_RELAY_LF_DVM, SBA_RELAY_CLOSE);
		sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_CLOSE);
		sba->SetCalBusRelay(slot, SBA_RELAY_HI_FORCE_CAL, SBA_RELAY_CLOSE);

		for ( channel = 1 ; channel <= 8 ; channel++)
        {

			hcovi->SetCompensation( slot, channel, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_50US);

			/* connect the test channel to the load channel via the CAL bus. */
			hcovi->SetRelays( slot, channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
			hcovi->ConnectLocalGroundSense(slot, HCOVI_RELAY_CLOSE);

			for ( irange = HCOVI_RANGE_5UA ; irange >= HCOVI_RANGE_1A ; irange--)
            {
				if (!hcovi->IsRangeValid(slot, (HCOVI_RANGES) irange))
				{
					continue;
				}

				if (irange < HCOVI_RANGE_5UA)
				{
					Set_Meter_Config_HCOVI((HCOVI_RANGES) irange);
				}
				for ( per_irange = -100 ; per_irange <= 100 ; per_irange = per_irange + 25)
				{

					/* Determine Units */
					if (irange > HCOVI_RANGE_5MA)
						units = (STI_UNITS)U_uA;
					else if (irange > HCOVI_RANGE_1A)
						units = (STI_UNITS)U_mA;
					else
						units = (STI_UNITS)U_A;

					imax = hcovi->RangeMaximum((HCOVI_RANGES)irange);

					forceI = imax * per_irange/100;

					if (forceI >= -0.25) /* Can't do less than -0.5A  to ground via DVM (I mode) due to system wiring */
					{

						hcovi->SetCurrent( slot, channel, forceI, 8.0, -2.0, (HCOVI_RANGES)irange);
						hcovi->GateOn( slot, channel);  
						WaitmSec (m_time);

						if (forceI == 0.0)
						{
							imaxNom = forceI;
							imaxLow = imaxNom - (imax * 0.01);	// low limit
							imaxHigh = imaxNom + (imax * 0.01);	// high limit
						}
						else if (forceI < 0.0)
						{
							imaxNom = forceI;
							imaxLow = imaxNom * 1.10;	// low limit
							imaxHigh = imaxNom * 0.90;	// high limit
						}
						else
						{
							imaxNom = forceI;
							imaxLow = imaxNom * 0.90;	// low limit
							imaxHigh = imaxNom * 1.10;	// high limit
						}

						sprintf(comment,"%s", GetRangeString((HCOVI_RANGES) irange));

						if (irange < HCOVI_RANGE_5UA)
						{
							g_dcv_meter->make_meter_measurement(DVMmeasured1);
	    					passFlag &= tester->DLog(HCOVICHK_AUTONUM, "Force I DVM Measure I", DVMmeasured1, imaxLow, imaxHigh, ((STI_UNITS)units), comment, slot, channel);
						}
						else
						{
							hcovi->MeasureCurrent( slot, channel, &measured1, 1, 10e-6);
			    			passFlag &= tester->DLog((irange == HCOVI_RANGE_5UA && per_irange == -100) ? abs(HCOVICHK_AUTONUM) : HCOVICHK_AUTONUM, "Force I Measure I", measured1, imaxLow, imaxHigh, ((STI_UNITS)units), comment, slot, channel);
						}

						hcovi->MeasureCurrent( slot, channel, &measured1, 1, 10e-6);
		    			passFlag &= tester->DLog(HCOVICHK_AUTONUM, "Measure I", measured1, imaxLow, imaxHigh, ((STI_UNITS)units), comment, slot, channel);
 

						hcovi->GateOff( slot, channel);
					}
				}
            }

			WaitmSec (m_time);

			/* disconnect the channel from the CAL bus. */
			hcovi->SetRelays( slot, channel, HCOVI_RELAY_OPEN, HCOVI_RELAY_CALIBRATION);
			hcovi->ConnectLocalGroundSense(slot, HCOVI_RELAY_OPEN);
		}

		/* disconnect the DVM. */
        sba->DisconnectDVM();
		sba->SetDVMRelay(slot, SSBA_RELAY_IMEASURE_DVM, SBA_RELAY_OPEN);
		sba->SetDVMRelay(slot, SSBA_RELAY_LF_DVM, SBA_RELAY_OPEN);
		sba->SetCalBusRelay(slot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_OPEN);
		sba->SetCalBusRelay(slot, SBA_RELAY_HI_FORCE_CAL, SBA_RELAY_OPEN);


	hcovi->BoardInit( slot);
	sba->BoardInit(sbaSlot);

	g_passFlag &= passFlag;
	return passFlag;
}

