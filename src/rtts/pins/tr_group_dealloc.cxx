
/*******************************************************************************
 *  Copyright (C) LTX 1989.  All rights reserved.
 *
 *  Routine	: tr_grp_dealloc
 *
 *  Created	: Mei-Mei Su
 *  Date   	: Feb. 22, 1990
 *
 *  Purpose	: Deallocate the specified group number, and return the 
 *		  group number. 
 ******************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include "rtts_stubs.h"
#include <tpa_context.h>

/*
 *  Routine to run on the TPA or in simulation.
 */
int32 tr_grp_dealloc(tr_tpa_number /*tpa_number*/,int32 grp_index)
{
	TR_DEBUG1(TR_GRP_DEALLOC, BIT_0 , 0, "enter tr_grp_dealloc(): group = %d ", grp_index);

        EV_ASSERT0 (cxt != NULL,"tr_grp_change: No context !");
        EV_ASSERT0 (working_grps != NULL, "tr_grp_change: No working groups set!");
        EV_ASSERT1 (cxt->PinGroup[grp_index] != 0,
                "tr_grp_change: No such group %d!", grp_index); /* there is a group there */


	cxt->PinGroup.DeallocGroup(grp_index);

	TR_DEBUG1(TR_GRP_DEALLOC, BIT_0 , 0, "return from tr_grp_dealloc() with: %d",grp_index);
	return(grp_index);
}
