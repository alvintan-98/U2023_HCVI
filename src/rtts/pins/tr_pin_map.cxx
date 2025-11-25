
/*******************************************************************************
 *  Copyright (C) LTX 1989.  All rights reserved.
 *
 *  Routine	: tr_pin_map
 *
 *  Created	: Mei-Mei Su
 *  Date   	: Feb. 22, 1990
 *
 *  Purpose	: Map an array of tester number to an array of pin number.
 *		  The arrays must be of same size.  If the pin number array
 *		  is NULL, then all pins will be iniitallized to be one to one
 *                with the test pin numbers.  If the tester pin number is NULL,
 *                then all the pins in the pin number array will be 
 *                initiallized to one to one with the tester pin number.
 *
 ******************************************************************************/

#include <stdio.h>
#include <rtts_stubs.h>
#include <tpa_context.h>

/*
 *  Routine to run on the TPA or in simulation.
 */
void tr_pin_map(int32 SiteNumber, int32 *pin_num, int32 p_size, int32 *tpin, int32 c_size )
{
	TR_DEBUG4(TR_PIN_MAP, BIT_0 , 0, 
		"enter tr_pin_map(): pin_num = %08x tpin = %08x and size = %d %d",
		pin_num,tpin,c_size,p_size);

	if (SiteNumber < 1) {			/* Resource map loader, this RTTS has a dual function */
		EV_ASSERT3 (((c_size % p_size) == 0), "tr_pin_map - load resource map (%d, %d, %d) = data not multiple of pins",
				SiteNumber, p_size, c_size);
		int ArrSize = c_size / p_size;

		int *Arr = tpin;
		for (int ii = 0; ii < p_size; ii++) {
		    	cxt ->  ResMap.SetMap (pin_num[ii], Arr, ArrSize);
			Arr += ArrSize;
		}

		TR_DEBUG0(TR_PIN_MAP, BIT_0 , 0, "finish tr_pin_map()");
		return;
	}
	else if (SiteNumber == ev_NoSite) {
		// Change of AdapterBoard needs clearing of SinglePinFilter, otherwise it crashes when new AdapterBoard has additional sites
		extern int evSinglePinFilter;
		if (evSinglePinFilter != 0) {
	    		cxt -> PinGroup.DeallocGroup (evSinglePinFilter);
			evSinglePinFilter = 0;
	        }
		/* Resource map clearing, this RTTS has a multiple function */
		ev_conf.ResetResourceLookup ();
	}

	/* BETTER HAVE A CONTEXT AND A PIN ARRAY ALLOCATED */
	EV_ASSERT2(p_size == c_size, " pin list size(%d) != channel list size (%d)", p_size,c_size);
	int ii = 0; 
        UTL_RESOURCE_MANAGER *RM = UTL_RESOURCE_MANAGER::instance();
        std::vector<int> dig_pins;
        std::vector<int> dig_pin_num;
        std::vector<int> xtpin(p_size, -1);;
        for (ii = 0; ii < p_size; ii++) {
            int leg_res_type = RM -> GetLegacyResourceType(tpin[ii]);
            if ((leg_res_type == EVc_LogicPin) || (leg_res_type == EVc_HighSpeedPin)) {
                xtpin[ii] = evX_ResourceInstance((ev_TesterResource)tpin[ii]);
                dig_pins.push_back(xtpin[ii]);
                dig_pin_num.push_back(pin_num[ii]);
            }
            else
                xtpin[ii] = tpin[ii];
        }

	cxt->PinMap().SetMapping(p_size /* size of the pin list */,
				pin_num	/* list of pins to be mapped */,
				(xtpin.size() > 0) ? &xtpin[0] : tpin	/* list of channel number to map to */,
				SiteNumber );
  	if (SiteNumber != ev_NoSite) {
	    int max_tpin = -1, zz = 0;
	    for (zz = 0; zz < dig_pins.size(); zz++)
		if ((dig_pins[zz] > max_tpin) && (dig_pins[zz] < MAX_TESTER_PINS_ARRAYSIZE))
		    max_tpin = dig_pins[zz];
	    ev_SiteManager &mgr = cxt -> GetSiteManager();
	    mgr.SetNumChansPerSite(SiteNumber, max_tpin);
	    for (zz = 0; zz < dig_pins.size(); zz++)
		mgr.SetChannel(SiteNumber, dig_pins[zz]);
	}
	unsigned32 pin_to_site_reg[PINS_PER_TPA / 4];
	boolean used[PINS_PER_TPA / 4];
	memset (pin_to_site_reg, char (0), sizeof (pin_to_site_reg));
	memset (used, char (FALSE), sizeof (used));
	for ( ii = 0; ii < dig_pins.size(); ii++) {
		evTestChAttr *TestChAttrPtr = ev_conf.GetTesterChannelAttr (dig_pins[ii]);
		if (TestChAttrPtr != NULL) {
			ev_conf.AddPinAttr (dig_pin_num[ii], *TestChAttrPtr, SiteNumber);
		}
		if (dig_pins[ii] < PINS_PER_TPA) {
			pin_to_site_reg[dig_pins[ii] / 4] |= ((0x20 | (SiteNumber - 1)) << ((dig_pins[ii] % 4) * 8));
			used[dig_pins[ii] / 4] = TRUE;
			cxt -> PinToSite[dig_pins[ii]] = SiteNumber;/* Set pin to site mapping. This array is created since  */
								/* there is no readback capability on the FAFFLGS register */
			cxt -> FarmUsed[dig_pins[ii] / 8] = TRUE;	/* Farm board is used by test program */
		}
	}
	if (SiteNumber != ev_NoSite) {
		cxt -> PinToSiteSSIds[SiteNumber] = ev_ss_create (cxt -> this_tpa, EV_SS_TY_SEQ);
		(void) ev_ss_open (cxt -> this_tpa, cxt -> PinToSiteSSIds[SiteNumber]);
		for (ii = 0; ii < PINS_PER_TPA / 4; ii++) {
			if (used[ii]) {
				evReg.Write (FAFFLGS, ii * 4, pin_to_site_reg[ii]);/* This register bind pin to site on the hardware. */
				TR_DEBUG2 (TR_PIN_MAP, BIT_13 , 0, "Read back channel %d to be 0x%X", ii * 4, evReg.Read (FAFFLGS, ii * 4));
			}							/* The mapping affects the output of FAFFLG (DUT fail */
		}								/* register). These SSids are reexecuted each time */
					                        		/* this context is selected (see cxt_set.cxx). */
		ev_ss_close ();
	} // if (SiteNumber != ev_NoSite)
	else {
		for (int site = 0; site <= ev_MaxSite; site++) {
			if (cxt->PinToSiteSSIds[site] != EV_SS_ID_INVALID) {	/* Deallocate the StoredState for pin to site mapping */
				ev_ss_delete (cxt->PinToSiteSSIds[site]);
				cxt->PinToSiteSSIds[site] = EV_SS_ID_INVALID;
			} // if (cxt->PinToSiteSSIds[site] != EV_SS_ID_INVALID)
		} // for (int site = 0; ...)
	} // else part of if (SiteNumber != ev_NoSite)

	TR_DEBUG0(TR_PIN_MAP, BIT_0 , 0, "finish tr_pin_map()");
}
