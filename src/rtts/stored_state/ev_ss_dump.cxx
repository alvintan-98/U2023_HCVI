

/*******************************************************************************
 *  Copyright (C) LTX 1989.  All rights reserved.
 *
 *  Routine     : ev_ss_dump
 *
 *  Created     : Mei-Mei Su
 *  Date        : Oct. 22, 1991
 *
 *  Purpose     : Dump a Stored State to screen.
 ******************************************************************************/


#include <stdio.h>
#include <tpa_stage3.h>
#include <tpa_context.h>
#include <rtts_stubs.h>
#include <ev_stored_state.h>

void
ev_ss_dump(int32 /*tpa_num*/, int32 ss_id)
{
	TR_DEBUG1(EV_SS_DUMP, BIT_0, 0, "ev_ss_dump(%d)",ss_id);


	EV_ASSERT0 (cxt != NULL,  "No Context yet!");
	EV_ASSERT0 (cxt->ValidSSID() != 0,  "No Stored State Array yet!");

	if (ss_id < 0) { /* if negative number, then dump the stored state array */
		void *Stream = evFOpen( tpa_dpr -> tpa_to_tc_fifo );
		Global_SS_Array -> Dump( Stream );
		evFClose( Stream );
		return;
	}
	EV_ASSERT0 (cxt->StoredStateID().Size() > ss_id, "Yeek Id too big!");

	int GlobalId = (cxt->StoredStateID())[ss_id];

	EV_ASSERT0(GlobalId != EV_SS_ID_INVALID, "ev_ss_dump:: Got an EV_SS_ID_INVALID");

	ev_StoredState *State = Global_SS_Array -> GetSS(GlobalId);
	
	if (State == (ev_StoredState *) NULL) {
		fprintf(stderr,"Stored State Id %d (global id = %d) is NULL\n",
			ss_id, GlobalId);
	} else {
		void *Stream = evFOpen( tpa_dpr -> tpa_to_tc_fifo );
		State->Dump( Stream );
		evFClose( Stream );
	}

}


