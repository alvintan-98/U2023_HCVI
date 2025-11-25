/*
 * Copyright (c) 2004 LTX Corporation.
 * All Rights Reserved
 */

// =========================================================================
// Current Clamp Check
// ========================================================================= 

#include "HcoviChecker.h"
#include "LbSupport.h"          // For DcvLoadboardInterface::

bool Test_IClamps ( UINT slot)
{
	// ==========================================================================
	// This test will set the current clamps to a Percentage (5% and 100%) of the
	// current range. It forces voltage (0.5V) and with no load (connected to GND
	// via CalBus and the SBA board). 
	// The current will be measured to ensure it is at the Iclamp value.
	// ========================================================================== 
    char comment[512];
    double measured1;
    int m_time = 3;
	int channel;
	int units;
	int irange;
	int per_range;
	double iclamp, iclampNom, iclampHi, iclampLo;
	BOOL passFlag = TRUE;
	UINT sbaSlot = SbaSlotForCageSlot(slot);
	
    tester->DLogTestTitle("hcovi_ck: IClamp");

	sba->BoardInit(sbaSlot);
	hcovi->BoardInit( slot);
	WaitmSec (10);

		/* connect the channel to GND via the CAL bus. */
		sba->SetCalBusRelay( sbaSlot, SBA_RELAY_HI_FORCE_CAL, SBA_RELAY_CLOSE); //SSBA relay K4
		sba->SetCalBusRelay( sbaSlot, SBA_RELAY_HI_FORCE_ANA1, SBA_RELAY_CLOSE); //SSBA relay K10
		sba->SetCalBusRelay( sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_CLOSE); //SSBA relay K8
		sba->SetCalBusRelay( sbaSlot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_CLOSE); //SSBA relay K14

		for ( channel = 1 ; channel <= 8 ; channel++)
        {

			hcovi->SetCompensation( slot, channel, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_50US);

			/* connect the channel to GND via the CAL bus. */
			hcovi->SetRelays( slot, channel, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);

			for ( irange = HCOVI_RANGE_1A ; irange >= HCOVI_RANGE_1A ; irange--)   // Changed for -01, Only one Iclamp range 1A
            {
				for ( per_range = 5 ; per_range <= 100 ; per_range= per_range + 5)
				{

					/* Determine Units */
					if (irange > HCOVI_RANGE_5MA)
						units = (STI_UNITS)U_uA;
					else if (irange > HCOVI_RANGE_1A)
						units = (STI_UNITS)U_mA;
					else
						units = (STI_UNITS)U_A;

					if (!(((HCOVI_RANGES)irange == HCOVI_RANGE_1A) & (per_range > 50)))// Don't force more than 0.5A through the calbus
					{
						hcovi->GateOn( slot, channel);  

						sprintf(comment,"%d Percent of IClamp %s", per_range, GetRangeString((HCOVI_RANGES)irange));
						iclamp = hcovi->RangeMaximum((HCOVI_RANGES)irange);

						iclampNom = iclamp * (float(per_range)/100.0);
						iclampLo = (iclampNom + 0.05) * 0.8;  // Added 0.05 for Iclamp offset for -01
						iclampHi = (iclampNom + 0.05) * 1.2;  // Added 0.05 for Iclamp offset for -01


						hcovi->SetVoltage( slot, channel, 3.0, iclampNom, -iclampNom, (HCOVI_RANGES)irange, HCOVI_RANGE_8V);
						WaitmSec (m_time);
						hcovi->MeasureCurrent( slot, channel, &measured1, 1, 10e-6);
   				        passFlag &= tester->DLog((irange == HCOVI_RANGE_1A && per_range == 5) ? abs(HCOVICHK_AUTONUM) : HCOVICHK_AUTONUM, "IClamps, Force V Measure I", measured1, iclampLo, iclampHi, ((STI_UNITS)units), comment, slot, channel);

						hcovi->SetVoltage( slot, channel, -3.0, iclampNom, -iclampNom, (HCOVI_RANGES)irange, HCOVI_RANGE_8V);
						WaitmSec (m_time);
						hcovi->MeasureCurrent( slot, channel, &measured1, 1, 10e-6);
   				        passFlag &= tester->DLog(HCOVICHK_AUTONUM, "IClamps, Force V Measure I", measured1, -iclampHi, -iclampLo, ((STI_UNITS)units), comment, slot, channel);

						hcovi->GateOff( slot, channel);
					}
					
				}

            }

			WaitmSec (m_time);

			/* disconnect the channel from GND and the CAL bus. */
			hcovi->SetRelays( slot, channel, HCOVI_RELAY_OPEN, HCOVI_RELAY_CALIBRATION);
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
