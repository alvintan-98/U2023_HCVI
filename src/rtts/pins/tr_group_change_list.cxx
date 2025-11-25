

/*******************************************************************************
 *  Copyright (C) LTX 1989.  All rights reserved.
 *
 *  Routine	: tr_grp_change_list
 *
 *  Created	: Mei-Mei Su
 *  Date   	: Feb. 22, 1990
 *
 *  Purpose	: 
 *		Replace the entire item list of a pin group (grp_index) with the 
 *		item array given in (item) of (size) elements.
 *		NULL_PIN's are removed from the list.
 ******************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <tr_typedefs.h>
#include <primitives.h>
#include <shmem_struct.h>
#include <tr_magic.h>
#include <tpa.h>
#include <packet.h>
#include <tr_error_codes.h>
#include <hwp.h>
#include <rtts_stubs.h>
#include <tpa_context.h>

/*
 *  Routine to run on the TPA or in simulation.
 */
void tr_grp_change_list(int32 /*tpa_number*/,int32 grp_index, int32 *item, int size)
{

	TR_DEBUG2(TR_GRP_CHANGE_LIST, BIT_0 , 0, "enter tr_grp_change_list(): index = %d size = %d ",grp_index,size);

        EV_ASSERT0 (cxt != NULL,"tr_grp_change: No context !");
        EV_ASSERT0 (working_grps != NULL, "tr_grp_change: No working groups set!");

	cxt->PinGroup.SetGroup(grp_index,size,item);

}
