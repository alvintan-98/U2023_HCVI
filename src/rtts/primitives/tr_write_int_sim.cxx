/* ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

    Copyright (C) LTX 1989.  All rights reserved.      

    ----------------------------------
    | FUNCTION:  tr_write_int_sim () |
    ----------------------------------

    Created:  Sharma,  March 17, 1994   RTTS (run-time tester support) function


    Purpose:  To set the values to be returned for read in simulate mode.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
    3-17-94  BS     Created.
    4- 5-94  JFA    Coded.
    8-28-96  JFA    Added support for D50 pins over 256.
   12-17-96  vas    Revised for Delta NT (SPR LTXtr08407).
   04-07-97  vas    Revised for Delta NT TPAT/TPATNT usage (SPR LTXtr08407).
   06-16-05  gaa    Add support for EV_Pgid TCH() encoding

   +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */
#include <stdio.h>
#include "rtts_stubs.h"
#include "hwp.h"
#include "simreg.hxx"

void tr_write_int_sim (int32 reg_name, int32 pins, int32 value)
{
  if (tr_sp->hwp_to_hw == 0) {
    if (pins == -1) {
        if (second_tpat)
            registerbuf.setup_write(reg_name, 256, value);
	registerbuf.setup_write(reg_name, 0, value);   // write to channel 0
    }
    else {
        if (pins >= EV_MAX_POSSIBLE_PINS && pins < (EV_MAX_POSSIBLE_PINS + EV_MAX_POSSIBLE_TESTER_PINS)) {
	    int channel = pins - EV_MAX_POSSIBLE_PINS;
	    registerbuf.setup_write(reg_name, channel, value);
        }
        else {
	    TPAChannelIterator Loop(pins, reg_info[reg_name].mapped); 
	    for(int channel = Loop.Next(); !Loop.Done(); channel = Loop.Next()) {
	        registerbuf.setup_write(reg_name, channel, value);
	    }
        }
    }
  }
}                                      /* tr_write_b */
