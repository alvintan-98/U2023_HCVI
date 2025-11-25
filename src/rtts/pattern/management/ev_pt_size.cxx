/* *****************************************************************************
    Copyright (C) LTX 1990.  All rights reserved.

    File:

    Created:  Mark Deome,  Date 11-26-90

    Purpose: RTTS routine for ev_PT_size.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	3-10-93   vas   Revised TPA number type
	3-09-00   vas   Revised for MUX head split memory (SPR LTXun09930)

   ***************************************************************************** */
#include <stdlib.h>
#include "rtts_stubs.h"
#include "reg_exceptions.h"


/* ***************************************************************************** */
/* Micromaster RTTS */
/* ***************************************************************************** */
int32
ev_PT_size (tr_tpa_number tpas, int32 type, int32 id, int32 * group, int32 * users)
{
    int32 ii = 0, pt_size = 0, end_id = 0, counter = 0;

    RTTS_TRACE4 (EV_PT_SIZE, "ev_PT_size(%d, %d, 0x%X, 0x%X)", type, id, group, users);

    switch (type) {
    case EVr_PID:
	if (!EVr_VALID_PID (id))
	    return (EVe_PT_BAD_ID);

	pt_size = PatternManagement::GetPidSize (id);
	if (group != NULL)
	    *group = PatternManagement::GetPidPmid (id);
	if (users != NULL)
	    *users = 1;		// No sharing of patterns any more
	break;

    case EVr_FREE_SPACE:
	if (id == EVr_EFM) id = EVr_DPM;
	// EVr_AUTO_GEN patterns are allocated/loaded in CPM memory
	else if (id == EVr_AUTO_GEN) id = EVr_CPM;
	// EVr_SEQ_TABLE patterns are allocated/loaded in DPM memory
	else if (id == EVr_SEQ_TABLE) id = EVr_DPM;
	if ((id < 0) || (id >= EVr_MAX_PTYPE))
	    return (EVe_PT_BAD_ID);
	counter = GlobalAllocator::TotalFreeSpace ((int32) tpas, (ev_PT_patt_types) id);
	pt_size = counter;
	break;

    case EVr_LARGEST_CONTIG:
	if (id == EVr_EFM) id = EVr_DPM;
	// EVr_AUTO_GEN patterns are allocated/loaded in CPM memory
	else if (id == EVr_AUTO_GEN) id = EVr_CPM;
	// EVr_SEQ_TABLE patterns are allocated/loaded in DPM memory
	else if (id == EVr_SEQ_TABLE) id = EVr_DPM;
	if ((id < 0) || (id >= EVr_MAX_PTYPE))
	    return (EVe_PT_BAD_ID);
	counter = GlobalAllocator::LargestContigFreeSpace ((int32) tpas, (ev_PT_patt_types) id);
	pt_size = counter;
	break;
    case EVr_BASE_ADDRESS:
	if (!EVr_VALID_PID (id))
	    return (EVe_PT_BAD_ID);
	pt_size = PatternManagement::GetPidAddr (id);
	break;

    case EVr_CPM_REV_LOOKUP:
    case EVr_APG_REV_LOOKUP:
    case EVr_DPM_REV_LOOKUP: {
	    if (type == EVr_CPM_REV_LOOKUP) {
	    	if (ev_pt_reverse_lookup (EVr_CPM, id, &pt_size, &end_id) == FALSE)
		    pt_size = 0;
	    }
	    else if (type == EVr_APG_REV_LOOKUP) {
	    	if (ev_pt_reverse_lookup (EVr_APG, id, &pt_size, &end_id) == FALSE)
		    pt_size = 0;
	    }
	    else {
	    	if (ev_pt_reverse_lookup (EVr_DPM, id, &pt_size, &end_id) == FALSE)
		    pt_size = 0;
	    }
	    if (group != NULL)
		*group = end_id;
	}
	break;

    default:
	break;
    }

    RTTS_TRACE1 (EV_PT_SIZE, "ev_PT_size complete - size = %d", pt_size);
    return (pt_size);
}
