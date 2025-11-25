
/* ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

    Copyright (C) LTX 1989.  All rights reserved.      

    --------------------------------
    | FUNCTION:  tr_write_float () |
    --------------------------------

    Created:  Mark Deome,  July 14, 1989   RTTS (run-time tester support) function

    Purpose:  To implement the Trillium test language statement: write_float();

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	11/06/89 .MED. Removed wrapper and handler to use tpa_rpc_gen created routines.
	8-1-91	.MED.	Converted from trWriteF.c
	3-22-94  vas   Modified for tester channels on multiple TPAs
	3-30-94  vas   Revised for updated EVr_CHAN_CHECK macro
	               Added tr_write_int_tpa()
	2-16-95  vas   Added check for tester channel on D50 second TPAT
       12-17-96  vas   Revised for Delta NT (SPR LTXtr08407).
       04-07-97  vas   Revised for Delta NT TPAT/TPATNT usage (SPR LTXtr08407).
       06-18-97  vas   Revised for improved register R/W (SPR LTXtr11584)
       08-01-97  MWS   Remove `#ifdef S_TPA #else' code.
                       Remove unneeded S_TPA #defines.
       06-16-05  gaa   Add support for EV_Pgid TCH() encoding
   +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */
#include <stdio.h>
#include "utility_macros.h"
#include "rtts_stubs.h"
#include "hwp.h"

void tr_write_float (int32 register_name, int32 instance, tr_float_t fl_value, int32 security_code)
{
    if (CHECK_SECURITY(register_name, security_code)) {         /* if OK to use this register */
      if ((instance < 0) ||     // using negative channel encoding
	  ((instance >= EV_MAX_POSSIBLE_PINS) && (instance < (EV_MAX_POSSIBLE_PINS + EV_MAX_POSSIBLE_TESTER_PINS)))) { // using EV_Pgid TCH(#) encoding
	    /* process using tester channel */
	    int inst;
	    if (instance < 0)
                inst = ((instance * -1) - 1);
	    else
                inst = instance - EV_MAX_POSSIBLE_PINS;
	    if (second_tpat && ((inst >= 0) && (inst < EV_MAX_HW_RESOURCES))) {
		TR_DEBUG2(TR_WRITE_FLOAT, BIT_0, 0, "tr_write_float: tester channel - %d, register - %s\n",
			  inst, reg_info[register_name].name);
		int32 int_value = reg_info[register_name].write_cal((reg_names)register_name, inst, fl_value, 0);
                evReg.Write ((reg_names)register_name, inst, int_value);
            }
	    else if (!second_tpat && EVr_TPAT_CHAN_CHECK(inst)) {  /* second TPAT is not present, check for valid 1st TPAT channel */
		if ((reg_info[register_name].mapped) || ((!reg_info[register_name].mapped) && (inst == 0))) {
		    TR_DEBUG2(TR_WRITE_FLOAT, BIT_0, 0, "tr_write_float: tester channel - %d, register - %s\n",
			      inst, reg_info[register_name].name);
		    int32 int_value = reg_info[register_name].write_cal((reg_names)register_name, inst, fl_value, 0);
		    evReg.Write ((reg_names)register_name, inst, int_value);
		} else
		    TR_DEBUG2(TR_WRITE_FLOAT, BIT_0, 0, "tr_write_float: Invalid tester channel - %d, register - %s\n",
			      inst, reg_info[register_name].name);
	    } else
		TR_DEBUG2(TR_WRITE_FLOAT, BIT_0, 0, "tr_write_float: Invalid tester channel - %d, register - %s\n",
			  inst, reg_info[register_name].name);
        }
        else
            tr_write_f((reg_names)register_name, instance, fl_value);     /* call HWP */
    }
  return;						/* done */
}			/* end tr_write_float */


/***********************************************************/
/*         write_float routine for a selected TPA            */
/***********************************************************/

void tr_write_float_tpa (tr_tpa_number /*tpa_num*/, int32 register_name, int32 instance, tr_float_t fl_value, int32 security_code)
{
    tr_write_float (register_name, instance, fl_value, security_code);
}			/* end tr_write_float_tpa */
