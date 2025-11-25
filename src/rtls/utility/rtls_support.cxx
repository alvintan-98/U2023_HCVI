/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.

    File: rtls_support.cxx

    Created:  Brijendra Sharma, 4-13-92.

    Purpose: Support functions for RTLS.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
        3-31-94  vas  Moved ev_PG_GetTPAs() here from PinGroupData.cxx
        5-16-94  vas  Added method ev_PG_GetTPANum()
	              Changed macro EV_RESULT_ATTR to EV_SET_RESULT_ATTR for assignments
	9-20-95  vas  Revised for TCH() tester channel handling
       10-20-95  vas  Revised ev_PG_GetTPAs() and added ev_PG_GetTPAsPerSite() for D100 multisite

   ***************************************************************************** */
#include <stdio.h>
#include <math.h>
#include "param_limits.h"




/* determine which TPAs need to be accessed for a pin, pin group or tester channel */

ev_tpa_num ev_PG_GetTPAs(int pgid)
{
    int tester_channel;
    int bit;

    tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);
	
    TR_DEBUG1(DEVICE_SUPPORT, BIT_0, FALSE, "ENTER ev_PG_GetTPAs(pgid = %d)",pgid);

    ev_tpa_num rval = ALL_TPAS;

    if ((pgid >= (int)TCH(0)) && (pgid < (int)TCH(EVr_MAX_HWR))) {
        /* tester channel */
	tester_channel = pgid - (int)TCH(0);
	bit = 1;
	for (int ii = 0; ii < ev_max_tpa; ii++, bit <<= 1)
	    if (EVr_CHAN_CHECK(tester_channel, ii)) {
		rval = (ev_tpa_num)bit;
		break;
	    }

    } else {    /* pin or pin group */
	if (IS_PGID(pgid)) {
	    EV_PinGroupData *group = ev_PG_Get_Group_Data(pgid);
	    rval = group->GetTPAs();
	} else {
	    if (IS_PIN(pgid)) {
		rval = NO_TPA;
		ev_SiteIterator Iter(&EV_CURTP->GetLoadedSites());
		for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
		    tester_channel = EV_CURTP->GetPinLog(pgid, site);
		    bit = 1;
		    for (int ii = 0; ii < ev_max_tpa; ii++, bit <<= 1)
			if (EVr_CHAN_CHECK(tester_channel, ii)) {
			    rval = (ev_tpa_num)((int)rval | bit);
			    break;
			}
		}
	    }
	}
    }
    TR_DEBUG1(DEVICE_SUPPORT, BIT_0, FALSE, "EXIT ev_PG_GetTPAs, returning %d",rval);
    return rval;
}


