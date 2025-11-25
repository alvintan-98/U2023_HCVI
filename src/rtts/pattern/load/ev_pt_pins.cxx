/* *****************************************************************************
    Copyright (C) LTX 1990.  All rights reserved.

    File:

    Created:  Mark Deome,  Date 11-26-90

    Purpose: RTTS routine for ev_PT_pins.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
       11-05-97  vas  Revised Delta NT (SPR LTXtr13916)

   ***************************************************************************** */
#include "rtts_stubs.h"
#include "reg_exceptions.h"

/* global variables */
struct ev_pattern_load_t ev_super;
struct ev_pattern_load_t ev_sub;

int ev_PatSitesProcessed = 0;
int ev_PatSiteNum = 0;

void 
ev_PT_pins (int32 super_pat, tr_int_array pins, int32 size, int32 site)
/* ***************************************************************************** */
/* Micromaster RTTS */
/* ***************************************************************************** */
{
    int32 ii, t_pin;
    struct ev_pattern_load_t *pl;
    int32 *tc_ptr;

    RTTS_TRACE6 (EV_PT_PINS, "ev_PT_pins(%d, 0x%X, %d, %d), ev_PatSitesProcessed = %d, ev_PatSiteNum = %d",
                super_pat, pins, size, site, ev_PatSitesProcessed, ev_PatSiteNum);

    if (super_pat)		       /* get the correct array */
	pl = &ev_super;
    else
	pl = &ev_sub;

    for (ii = 0; ii < PINS_PER_TPA; ii++) {
	pl -> sigs[ii].vecs = NULL;     /* clear previous pins out */
	pl -> sigs[ii].tchan = NULL;
	pl -> pga[ii] = NULL;
    }
    pl -> HasAnalogPins = FALSE;

    for (ii = 0; ii < MAX_TESTER_PINS*4; ii++) {
	pl -> tester_channels[ii] = TR_NULL_PIN;     /* clear previous tester channels out */
    }
    tc_ptr = &(pl -> tester_channels[0]);   /* set tester channel list pointer to start of array */

    if (site == ev_AllSites) {
	ev_SiteIterator loaded_sites_iter (cxt -> LoadedSites);
	for (ii = 0; ii < size; ii++) {    /* link sigs to pga */
	    pl -> sigs[ii].tchan = tc_ptr;              /* set the start of the tester channel list for this pin */
	    if (pins[ii] != TR_NULL_PIN) {
		evPin pin_used ((EV_Pgid)(pins[ii]));
		for (ev_SiteNumber loaded_site = loaded_sites_iter.Start();
                	!loaded_sites_iter.Done();
                	loaded_site = loaded_sites_iter.Next()) {
		    t_pin = pin_used.MapToTestCh (loaded_site);
		    TR_DEBUG3 (EV_PT_PINS, BIT_4, 0, "   ev_PT_pins () - Index %3d connected to tester pin %d (%d).", ii, t_pin, cxt -> GetPEType (t_pin));
		    if (cxt -> GetPEType (t_pin) == EVc_AnalogPin)
			pl -> HasAnalogPins = TRUE;
	            pl -> pga[t_pin] = &pl -> sigs[ii];	/* link them up */
		    *tc_ptr++ = t_pin;                  /* store the tester channel number for this pin */
		}
	    }
	    *tc_ptr++ = TR_NULL_PIN;                    /* terminate the tester channel number list for this pin */
	} 
	// create list of loaded sites for use in loading mixed card types
	int site_index = 0;
	for (ev_SiteNumber loaded_site = loaded_sites_iter.Start();
	     !loaded_sites_iter.Done();
	     loaded_site = loaded_sites_iter.Next()) {
	    pl -> site_list[site_index++] = loaded_site;
	}
	    
        ev_PatSitesProcessed = 0;
        ev_PatSiteNum = 0;
    } else {
	for (ii = 0; ii < size; ii++) {    /* link sigs to pga */
	    pl -> sigs[ii].tchan = tc_ptr;              /* set the start of the tester channel list for this pin */
	    if (pins[ii] != TR_NULL_PIN) {
		evPin pin_used ((EV_Pgid)(pins[ii]));
		t_pin = pin_used.MapToTestCh (site);
		if (cxt -> GetPEType (t_pin) == EVc_AnalogPin)
		    pl -> HasAnalogPins = TRUE;
	        pl -> pga[t_pin] = &pl -> sigs[ii];	/* link them up */
		*tc_ptr++ = t_pin;                      /* store the tester channel number for this pin */
	    }
	    *tc_ptr++ = TR_NULL_PIN;                    /* terminate the tester channel number list for this pin */
	}
	pl -> site_list[0] = site;          // create list of loaded sites for use in loading mixed card types
        if (ev_PatSiteNum >= site)
            ev_PatSitesProcessed = 0;;
        ev_PatSitesProcessed++;
        ev_PatSiteNum = site;
    }

    pl -> pin_count = size;
    pl -> inited = TRUE;	       /* show structure has been initialized */

    RTTS_TRACE0 (EV_PT_PINS, "ev_PT_pins complete");
}



