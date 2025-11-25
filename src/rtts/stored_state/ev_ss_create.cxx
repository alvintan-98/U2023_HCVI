

/*******************************************************************************
 *  Copyright (C) LTX 1989.  All rights reserved.
 *
 *  Routine     : ev_ss_create
 *
 *  Created     : Mei-Mei Su
 *  Date        : Sep. 30, 1991
 *
 *  Purpose     : Allocate a Stored State.
 ******************************************************************************/


#include <stdio.h>
#include <tpa_context.h>
#include <rtts_stubs.h>
#include <ev_stored_state.h>

int32
ev_ss_create(tr_tpa_number tpa_num, int32 Type)
{
	TR_DEBUG2(EV_SS_CREATE, BIT_0, 0, "ev_ss_create(%d, %d)",tpa_num,Type);


	if (! cxt->ValidSSID()) { /* if no stored state yet */
		cxt->CreateSSID();	/* create it first */
	}

	int ss_id = cxt->StoredStateID().GetId();	/* get a context-ish id */

	EV_ASSERT0(ss_id != EV_SS_ID_INVALID, "ev_ss_create:: Got an EV_SS_ID_INVALID");

	/* now allocate a global Id */
	ev_StoredState *ptr = Global_SS_Array -> Allocate(cxt->TCID(),ss_id,(ev_ss_type) Type);


	if (ptr == (ev_StoredState *) NULL) { /* no stored state allocated */
		TR_DEBUG0(EV_SS_CREATE, BIT_0, 0, 
			"ev_ss_create() Returning EV_SS_ID_INVALID");
		return(EV_SS_ID_INVALID);
	} else {
		TR_DEBUG3(EV_SS_CREATE, BIT_0, 0, 
			"ev_ss_create(%d) Returning %d created ptr = %08x",
			ptr->ID(), ss_id, ptr);
		/* make connection between the two id's */
		cxt->StoredStateID().Set(ss_id, ptr->ID()); 
		return(ss_id);
	}
}


