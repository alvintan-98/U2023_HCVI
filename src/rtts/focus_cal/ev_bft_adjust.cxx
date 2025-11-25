

/*******************************************************************************
 *  Copyright (C) LTX 1989.  All rights reserved.
 *
 *  Routine	: ev_bft_adjust
 *
 *  Created	: Mei-Mei Su
 *  Date   	: Jan 13, 1992
 *
 *  Purpose	: Adjust the values in the BFT by the specified offset
 ******************************************************************************/

#include <stdio.h>
#include <tpa_context.h>
#include <rtts_stubs.h>


/*
 *  Add the offset value to the bft.
 */
void
ev_bft_adjust(int32 bft_num, int32 reg, tr_float_t offset)
{
	TR_DEBUG3(EV_BFT_ADJUST, BIT_0, 0, "enter ev_bft_adjust(%d, %d, %g)",
		bft_num, reg, offset);

        EV_ASSERT0 (cxt != NULL, "ev_bft_adjust: no context !");
	

	cxt->FocusCal.Adjust(bft_num, (reg_names) reg, (ev_cal_type) offset);
	
	TR_DEBUG0(EV_BFT_ADJUST, BIT_0 , 0, "ev_bft_adjust() Done");
}
