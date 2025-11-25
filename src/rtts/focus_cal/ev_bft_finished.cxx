
/*******************************************************************************
 *  Copyright (C) LTX 1989.  All rights reserved.
 *
 *  Routine	: ev_bft_finished
 *
 *  Created	: Mei-Mei Su
 *  Date   	: Jan 13, 1992
 *
 *  Purpose	: Mark the bft as being done and ready for use.
 ******************************************************************************/

#include <stdio.h>

#if !defined(TR_TYPEDEFS)
#include <tr_typedefs.h>
#endif

#if !defined(PRIMITIVES_H)
#include <primitives.h>
#endif

#if !defined(TPA_CONTEXT_H)
#include <tpa_context.h>
#endif

#if !defined(__EV_BFT_H__)
#include <ev_bft.h>
#endif

#if !defined(RTTS_STUBS_H)
#include <rtts_stubs.h>
#endif

void
ev_bft_finished(int32 bft_num)
{
   TR_DEBUG1(EV_BFT_FINISHED, BIT_0 , 0, "enter ev_bft_finished(%d)", bft_num);

   EV_ASSERT0 (cxt != NULL, "ev_bft_finished: no context !");

   cxt->FocusCal.Finished(bft_num);

   TR_DEBUG0(EV_BFT_FINISHED, BIT_0 , 0, "return from ev_bft_finished()");
}

