
/***************************************************************************

	Module: FX1_cxt_set.cxx

	Created: Geetesh - Feb 16, 2005

	History:

 ***************************************************************************/

#include <stdio.h>

#include <tpa_context.h>
#include <ev_stored_state.h>
extern int evSinglePinFilter;

#include <rtts_stubs.h>

#if !defined(TPA_BUS_H)
#include <tpa_bus.h>
#endif /* TPA_BUS_H */


extern void evR_set_power_vi_channels(int pins);

/*-------------------------------------------
	tpa_cxt_set (TPA version)
  -------------------------------------------*/
 /* This is the real routine, that runs on the TPA and does the work expected by the TC.  */
int tpa_cxt_set ( int32 TPID )
{
    TR_DEBUG1 (TPA_CXT_SET, BIT_0, 0, "Enter tpa_cxt_set(TPID=%d)", TPID);

    if ((cxt == NULL) || (cxt->TCID() != TPID)) {	/* if not already set */

	    if ((cxt != NULL) && (cxt->TCID() != TPID)) {
		if (evSinglePinFilter != 0) {
		    cxt->PinGroup.DeallocGroup(evSinglePinFilter);
		    evSinglePinFilter = 0;
	        }
            }
	    tp_rec_t *ptr = context_list().FindContext(TPID);
	    if (ptr == (tp_rec_t *) NULL) {	/* context not found */
		EV_ASSERT1((ptr != (tp_rec_t *) NULL), 
			"tpa_cxt_set(TPID=%d) test context not found!", TPID);
	    } else {	/* set the current context */
		EV_ASSERT0 (Current_SS_Open == (ev_StoredState *) NULL, 
			"cxt_set(): Someone left the stored state open!");
		cxt = ptr;
		cxt->Pins.SetWorkingMap(cxt->EnableSites);
		working_grps = cxt->PinGroup;
		for (int site = 0; site <= ev_MaxSite; site++) {
		    if (cxt->PinToSiteSSIds[site] != EV_SS_ID_INVALID) {	/* Reset the pin to site mapping */
			ev_ss_execute (cxt->PinToSiteSSIds[site]);		/* for this context */
		    } 
		}
	    }
    } else {
	if (cxt != NULL) {
		EV_WARNING0 (Current_SS_Open == (ev_StoredState *) NULL, 
			"cxt_set(): Someone left the stored state open!");

		if ((Current_SS_Open != (ev_StoredState *) NULL) && (evInStoredState() == TRUE)) {
			ev_ss_close();
		}

		for (int site = 0; site <= ev_MaxSite; site++) {
		    if (cxt->PinToSiteSSIds[site] != EV_SS_ID_INVALID) {	/* Reset the pin to site mapping */
			ev_ss_execute (cxt->PinToSiteSSIds[site]);		/* for this context */
		    } 
		}
	}
    }

    if(TR_NULL_GROUP != cxt->init_dps_pins)evR_set_power_vi_channels(cxt->init_dps_pins); // parallel power supplies setup

							/* make sure the following tpa_t stuff is first */
    ev_tpa_t_set_head(cxt->test_head);			/* set the test head */
    ev_tpa_t_set_mux(TRUE);				/* turn on the mux */

    ev_scal.SetActive(cxt->test_head);			/* set standard cal tables active */
//    ev_bft_set(0);					/* set focus cal to use standard cal */


    if (cxt->test_head) { /* select head in ANALOG */
	    /* if head 1 do this */
    } 
    else {
	    /* if head 0 do this */
    }

    /* enable AMUX */

    /* set test head impedance */


    TR_DEBUG3 (TPA_CXT_SET, BIT_0, 0, "Exit tpa_cxt_set(TPID=%d): cxt=%08x s_tpa = %02X", TPID, cxt,
		(cxt != NULL ? cxt->s_tpa : 0) );

    return(TPID); /* for confirmation */
}				       /* tr_tpa_cxt_set () */
