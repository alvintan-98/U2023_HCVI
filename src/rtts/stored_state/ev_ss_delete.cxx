

/*******************************************************************************
 *  Copyright (C) LTX 1989.  All rights reserved.
 *
 *  Routine     : ev_ss_delete
 *
 *  Created     : Mei-Mei Su
 *  Date        : Sep. 30, 1991
 *
 *  Purpose     : Delete a stored state
 ******************************************************************************/


#include <stdio.h>
#include <tpa_context.h>
#include <rtts_stubs.h>
#include <ev_stored_state.h>

void
ev_ss_delete(int32 Id)
{
	TR_DEBUG2(EV_SS_DELETE, BIT_0, 0, "ev_ss_delete(%d) Current_SS_Open = %08x",
		Id, Current_SS_Open);

	EV_ASSERT0 (cxt->ValidSSID(), "ev_ss_delete:: no valid SSID yet !");
	EV_ASSERT2 (cxt->StoredStateID().Size() > Id, 
		"ev_ss_delete: Id too big! %d < %d", cxt->StoredStateID().Size(), Id);

	int global_id = (cxt->StoredStateID())[Id];
	if (global_id != EV_SS_ID_INVALID) {	/* if it there */
		ev_StoredState *ptr = Global_SS_Array -> GetSS(global_id);
		if (ptr == (ev_StoredState *) NULL) { /* no stored state matching */
			TR_DEBUG1(EV_SS_DELETE, BIT_0, 0, 
				"ev_ss_delete(%d) No matching stored state",
				global_id);
		} else {
			Global_SS_Array -> DeAllocate(ev_SS_Owner::TestContext, cxt->TCID(),Id, global_id);
			cxt->StoredStateID().FreeId(Id);
			TR_DEBUG1(EV_SS_DELETE, BIT_0, 0, "ev_ss_delete(%d) Killed !",Id);
		}
	}
	
}


