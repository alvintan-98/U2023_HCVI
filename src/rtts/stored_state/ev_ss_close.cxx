

/*******************************************************************************
 *  Copyright (C) LTX 1989.  All rights reserved.
 *
 *  Routine     : ev_ss_close
 *
 *  Created     : Mei-Mei Su
 *  Date        : Sep. 30, 1991
 *
 *  Purpose     : Close the openned stored state.
 ******************************************************************************/


#include <stdio.h>
#include <tpa_context.h>
#include <rtts_stubs.h>
#include <ev_stored_state.h>

void
ev_ss_close()
{
	TR_DEBUG1(EV_SS_CLOSE, BIT_0, 0, "ev_ss_close() Current_SS_Open = %08x",
		Current_SS_Open);

	if ((Current_SS_Open != (ev_StoredState *) NULL) && (evInStoredState() == TRUE)) {	
		Current_SS_Open->Close();
		int CalID = Current_SS_Open->GetCal();
		EV_BREAK(EV_SS_CLOSE, BIT_0, Current_SS_Open->Dump());
		Current_SS_Open = (ev_StoredState *) NULL;
		ev_SwitchToNormal();	/* switch back to regular Tester I/O */
		if ((CalID >= 0) && (cxt != NULL))
		        cxt->FocusCal.SetCal(CalID, FALSE);
	}
        /*volatile unsigned int debugword;
        if (EV_BREAK_SET(EV_SS_CLOSE, BIT_31))  {
		debugword = *((unsigned int *) DVMA_ADDR_MASK);
	}*/

	
}


