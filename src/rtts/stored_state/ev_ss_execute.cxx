

/*******************************************************************************
 *  Copyright (C) LTX 1989.  All rights reserved.
 *
 *  Routine     : ev_ss_execute
 *
 *  Created     : Mei-Mei Su
 *  Date        : Sep. 30, 1991
 *
 *  Purpose     : Execute a stored state
 ******************************************************************************/


#include <stdio.h>
#include <tpa_context.h>
#include <rtts_stubs.h>
#include <ev_stored_state.h>

void
ev_ss_execute(int32 Id)
{
	TR_DEBUG2(EV_SS_EXECUTE, BIT_0, 0, "ev_ss_execute(%d) Current_SS_Open = %08x",
		Id, Current_SS_Open);

        if (tr_sp !=NULL && tr_sp->hwp_to_reg_sim)
                return;


	Region_Timer rt("ev_ss_execute", __FILE__, __LINE__, 0);

	/*volatile unsigned int debugword;
	if (EV_BREAK_SET(EV_SS_EXECUTE, BIT_31))  {
		debugword = *((unsigned int *) DVMA_ADDR_MASK);
	}*/


	EV_ASSERT0 (cxt->ValidSSID(),"ev_ss_execute:: no valid SSID yet!");
	EV_ASSERT2 (cxt->StoredStateID().Size() > Id,
		"ev_ss_execute: Id too big! %d < %d", cxt->StoredStateID().Size(), Id);

	int global_id = (cxt->StoredStateID())[Id];

	EV_ASSERT0 (global_id != EV_SS_ID_INVALID,"ev_ss_execute:: Got an EV_SS_ID_INVALID");

	ev_StoredState *ptr = Global_SS_Array -> GetSS(global_id);
	if (ptr == (ev_StoredState *) NULL) { /* no stored state matching */
		TR_DEBUG1(EV_SS_EXECUTE, BIT_0, 0, 
			"ev_ss_execute(%d) No matching stored state",
			global_id);
	} else if ((ptr != (ev_StoredState *) NULL) && (Current_SS_Open == (ev_StoredState *) NULL) && (evInStoredState() == FALSE)) { /* not creating a SubStoredState */
		ptr->Execute();
		TR_DEBUG1(EV_SS_EXECUTE, BIT_0, 0, "ev_ss_execute(%d) Done !",Id);
	} else if (Current_SS_Open != (ev_StoredState *) NULL) { /* create a sub stored state */
		Current_SS_Open->Write(ev_sb_blk::SubStoredState, 0, global_id);
		TR_DEBUG1(EV_SS_EXECUTE, BIT_0, 0, "ev_ss_execute(%d) Done creating sub-stored state!",Id);
	}
	/*if (EV_BREAK_SET(EV_SS_EXECUTE, BIT_31)) {
		 debugword = *((unsigned int *) DVMA_ADDR_MASK);
	}*/
	
}

