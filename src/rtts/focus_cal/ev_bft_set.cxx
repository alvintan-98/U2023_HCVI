

/*******************************************************************************
 *  Copyright (C) LTX 1989.  All rights reserved.
 *
 *  Routine	: ev_bft_set
 *
 *  Created	: Mei-Mei Su
 *  Date   	: Aug 26, 1991
 *
 *  Purpose	: Set the current working BFT table
 ******************************************************************************/

#include <stdio.h>
#include <tpa_context.h>
#include <rtts_stubs.h>


void
ev_bft_set(int32 bft_num)
{
	TR_DEBUG1(EV_BFT_SET, BIT_0 , 0, "enter ev_bft_set(%d)",
		bft_num);

        EV_ASSERT0 (cxt != NULL, "ev_bft_set: no context !");
	

	cxt->FocusCal.SetCal(bft_num);
	
	TR_DEBUG0(EV_BFT_SET, BIT_0 , 0, "return from ev_bft_set()");
}
