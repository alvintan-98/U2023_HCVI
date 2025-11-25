

/*******************************************************************************
 *  Copyright (C) LTX 1989.  All rights reserved.
 *
 *  Routine     : ev_ss_open
 *
 *  Created     : Mei-Mei Su
 *  Date        : Sep. 30, 1991
 *
 *  Purpose     : Open an stored state ID for writing.
 ******************************************************************************/


#include <stdio.h>
#include <tpa_context.h>
#include <rtts_stubs.h>
#include <ev_stored_state.h>

int32
ev_ss_open(tr_tpa_number tpa_num, int32 Id)
{
	TR_DEBUG3(EV_SS_OPEN, BIT_0, 0, 
		"ev_ss_open(%d, %d) Current_SS_Open = %08x",
		tpa_num, Id, Current_SS_Open);
        /*volatile unsigned int debugword;
        EV_BREAK(EV_SS_OPEN, BIT_31, debugword = *((unsigned int *) DVMA_ADDR_MASK));*/


	EV_ASSERT0 (cxt->ValidSSID(),"ev_ss_open:: no valid SSID yet!");

	if ((Current_SS_Open != (ev_StoredState *) NULL) && (evInStoredState() == TRUE)) {	
		/* Some stored state is already open for writing! */
		TR_DEBUG0(EV_SS_OPEN, BIT_0, 0, 
			"ev_ss_open() Returning EV_SS_ID_INVALID");
		return(EV_SS_ID_INVALID);
	} else {	
		EV_ASSERT2 (cxt->StoredStateID().Size() > Id,
			"ev_ss_open: Id too big! %d < %d", 
			cxt->StoredStateID().Size(), Id);

		int global_id = (cxt->StoredStateID())[Id];

		EV_ASSERT0 (global_id != EV_SS_ID_INVALID,
			"ev_ss_open:: Got an EV_SS_ID_INVALID");

		ev_StoredState *ptr = Global_SS_Array -> GetSS(global_id);
		if (ptr == (ev_StoredState *) NULL) { /* Not found */
			TR_DEBUG0(EV_SS_OPEN, BIT_0, 0, 
				"ev_ss_open() Returning EV_SS_ID_INVALID");
			return(EV_SS_ID_INVALID);
		} else {
			ptr->Open();	/* open up the stored state */
			Current_SS_Open = ptr;	/* set the current working pointer */
			TR_DEBUG3(EV_SS_OPEN, BIT_0, 0, 
				"ev_ss_open(%d) Returning %d openned ptr = %08x",
				global_id, Id, ptr);
			ev_SwitchToSS();	/* switch to Stored State Mode */
			return(Id);
		}
	}
	
}


