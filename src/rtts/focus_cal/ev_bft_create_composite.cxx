/*******************************************************************************
 *  Copyright (C) LTX 2006.  All rights reserved.
 *
 *  Routine	: ev_bft_create_composite
 *
 *  Created	: Diana Snitily added the stub, Mike Bruno completed
 *  Date   	: May 10, 2006
 *
 *  Purpose	: Create a composite BFT table
 ******************************************************************************/

#include <stdio.h>
#include <tpa_context.h>
#include <rtts_stubs.h>

void ev_bft_create_composite(int32 comp_bft_num, tr_int_array cal_ids,
                             tr_send_block_size num_cal_ids)
{
  // note tr_int_array is typedef's as an int32* and tr_send_block_size is a int32
  // you can find these in /vobs/ltx_libs/mtplib/evx_typedefs.hxx
  
   TR_DEBUG1(EV_BFT_ALLOC, BIT_0 , 0, "enter ev_bft_create_composite(%d)", comp_bft_num);

   EV_ASSERT0 (cxt != NULL, "ev_bft_alloc: no context !");

   if (TR_DEBUG(EV_BFT_ALLOC, BIT_0, 0))
   {
      fprintf(stderr, "It contains the following %d cals:\n", num_cal_ids);
      for (int i = 0; i < num_cal_ids; i++)
         fprintf(stderr, "     %d\n", cal_ids[i]);
   }

   cxt->FocusCal.CreateCompositeBFT(comp_bft_num, cal_ids, num_cal_ids);

   TR_DEBUG0(EV_BFT_ALLOC, BIT_0 , 0, "return from ev_bft_create_composite()");
}
