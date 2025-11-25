

/*******************************************************************************
 *  Copyright (C) LTX 1989.  All rights reserved.
 *
 *  Routine	: ev_bft_alloc
 *
 *  Created	: Mei-Mei Su
 *  Date   	: Aug 26, 1991
 *
 *  Purpose	: Allocate a BFT table
 ******************************************************************************/

#include <stdio.h>
#include <tpa_context.h>
#include <rtts_stubs.h>

void
ev_bft_alloc(int32 bft_num)
{
	TR_DEBUG1(EV_BFT_ALLOC, BIT_0 , 0, "enter ev_bft_alloc(%d)",
		bft_num);

        EV_ASSERT0 (cxt != NULL, "ev_bft_alloc: no context !");
	

	cxt->FocusCal.AllocateCal(bft_num);
	
	TR_DEBUG0(EV_BFT_ALLOC, BIT_0 , 0, "return from ev_bft_alloc()");
}
