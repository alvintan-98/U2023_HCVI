

/*******************************************************************************
 *  Copyright (C) LTX 1989.  All rights reserved.
 *
 *  Routine	: tr_grp_alloc()
 *
 *  Created	: Mei-Mei Su
 *  Date   	: Feb. 22, 1990
 *
 *  Purpose	: 
 *		Allocate a pin group number.  If the argument, grp_index is 
 *		NULL_GROUP, then allocate and return the next available pin group 
 *		number, otherwise, allocate and return the number specified in
 *		grp_index.  If no more pin group number can be allocated, then
 *		TRE_PG_OVERFLOW is returned.  If no more memory can be allocated,
 *		then TRE_TPA_MEMORY is returned.
 ******************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <rtts_stubs.h>
#include <tpa_context.h>

/*
 *  Routine to run on the TPA or in simulation.
 */
int32 tr_grp_alloc(tr_tpa_number /*tpa_number*/,int32 grp_index)
{

	RTTS_TRACE1(TR_GRP_ALLOC, "entering tr_grp_alloc(): requesting group # %d",grp_index);

	/* BETTER HAVE A CONTEXT AND A PIN ARRAY ALLOCATED */
	EV_ASSERT0 (cxt != NULL, "tr_grp_alloc: no context !");

	if (grp_index == TR_NULL_GROUP) {	/* pick the local ones */
		grp_index = cxt->PinGroup.AllocGroup();	/* allocate a group number */
	} else cxt->PinGroup.SetGroup(grp_index);	/* otherwise initiallize a global one */
	TR_DEBUG1(TR_GRP_ALLOC,BIT_0,0,"TR_GRP_ALLOC(): group number = %d",
		grp_index);
	return(grp_index);
	
}
