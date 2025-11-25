/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: ev_levels.cxx

    Created:  Mark Deome,  Date 4-3-90

    Purpose: RTTS routine for tr_levels. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	8-1-91	.MED.	Converted from evLevels.c
        4-9/93  .WRC.   Added DS support
	6-2-93   vas    Reversed 'tch' and 'tcl' parameters in calling sequence
       07-14-93 -JNN-   Added HiPer support to the MM build.
       1-02-97   vas    Revised for Delta NT (SPR LTXtr08407)

   ***************************************************************************** */
#include <rtts_macros.h>
#include <rtts_stubs.h>
#include <tpa_context.h>


/* ***************************************************************************** */
/* Micromaster RTTS */
/* ***************************************************************************** */
void tr_levels(int32 pin_def, tr_float_t vil, tr_float_t vih, tr_float_t vol, tr_float_t voh, tr_float_t ioh, tr_float_t ioh_range, 
               tr_float_t iol, tr_float_t iol_range, tr_float_t vref, tr_float_t tcl, tr_float_t tch)
{
  TR_DEBUG12(TR_LEVELS,BIT_0,0,"tr_levels(%d, %f, %f, %f, %f, %f, %f, %f, %f, %f, %f, %f)",
				pin_def, vil, vih, vol, voh, ioh, ioh_range, iol, iol_range, vref, tcl, tch);
  TR_DEBUG2(TR_LEVELS,BIT_0,0,"  head = %d type = %d",
				cxt->test_head, ev_conf.GetHeadType(cxt->test_head));

  if (F_SPECIFIED(tch))
    tr_write_f((reg_names)EVp_TCHI,pin_def,tch);

  if (F_SPECIFIED(tcl))
    tr_write_f((reg_names)EVp_TCLO,pin_def,tcl);

  if (F_SPECIFIED(vil))
    tr_write_f((reg_names)EVp_VIL,pin_def,vil);

  if (F_SPECIFIED(vih))
    tr_write_f((reg_names)EVp_VIH,pin_def,vih);

  if (F_SPECIFIED(vol))
    tr_write_f((reg_names)EVp_VOL,pin_def,vol);

  if (F_SPECIFIED(voh))
    tr_write_f((reg_names)EVp_VOH,pin_def,voh);

  if (F_SPECIFIED(ioh))
    tr_write_f((reg_names)EVp_IOH,pin_def,ioh);

  if (F_SPECIFIED(iol))
    tr_write_f((reg_names)EVp_IOL,pin_def,iol);

  if (F_SPECIFIED(vref))
    tr_write_f((reg_names)EVp_VREF,pin_def,vref);

  ev_set_delay(EVr_LEVEL_DELAY);	/* que settling time delay */

  TR_DEBUG0(TR_LEVELS,BIT_0,0,"tr_levels complete");
}


#ifdef NGM
/* ***************************************************************************** */
/* NGM RTTS */
/* ***************************************************************************** */
void tr_levels()
{
  TR_DEBUG0(TR_LEVELS,BIT_0,0,"tr_levels(0x%X)");

  TR_DEBUG0(TR_LEVELS,BIT_0,0,"tr_levels complete");
}

#endif		/* ifdef NGM */
