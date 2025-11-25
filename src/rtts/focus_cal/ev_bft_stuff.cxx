
/*******************************************************************************
 *  Copyright (C) LTX 1989.  All rights reserved.
 *
 *  Routine	: ev_bft_stuff
 *
 *  Created	: Mei-Mei Su
 *  Date   	: Aug 26, 1991
 *
 *  Purpose	: Stuff an entry into the BFT.
 *
 *  History     :
 *                 8/12/95 -mpb- Added Stuff function for DS BFTs.
 *                 7/15/97 -mpb- Removed MM code.
 *                 2/28/98 -mpb- Added DNT version.
 ******************************************************************************/

#include <stdio.h>
#include <tpa_context.h>
#include <rtts_stubs.h>


/*
 *  Routine to run on the TPA or in simulation.
 */
void
ev_bft_stuff(int32 bft_num, int32 mkrnum, int32 channel, int32 dattype, tr_float_t offset)
{
	TR_DEBUG5(EV_BFT_STUFF, BIT_0 , 0, "enter ev_bft_stuff(BFT #%d Channel %d, Marker %d, Event %d, Offset %g)",
		bft_num, channel, mkrnum, dattype, offset);
        EV_ASSERT0 (cxt != NULL, "ev_bft_stuff: no context !");
	
	cxt->FocusCal.Stuff(bft_num,channel,  mkrnum, dattype, (ev_cal_type) offset);
	
	TR_DEBUG0(EV_BFT_STUFF, BIT_0 , 0, "return from ev_bft_stuff()");
}


