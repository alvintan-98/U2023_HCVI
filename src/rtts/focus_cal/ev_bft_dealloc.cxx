

/*******************************************************************************
 *  Copyright (C) LTX 1989.  All rights reserved.
 *
 *  Routine	: ev_bft_dealloc
 *
 *  Created	: Mei-Mei Su
 *  Date   	: Aug 26, 1991
 *
 *  Purpose	: Deallocate a BFT table
 ******************************************************************************/

#include <stdio.h>
#include <tpa_context.h>
#include <rtts_stubs.h>

void
ev_bft_dealloc(int32 bft_num)
{
	TR_DEBUG1(EV_BFT_DEALLOC, BIT_0 , 0, "enter ev_bft_dealloc(%d)",
		bft_num);

        EV_ASSERT0 (cxt != NULL, "ev_bft_dealloc: no context !");
	

	cxt->FocusCal.DeallocateCal(bft_num);
	
	TR_DEBUG0(EV_BFT_DEALLOC, BIT_0 , 0, "return from ev_bft_dealloc()");
}
