/* ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

    Copyright (C) LTX 1989.  All rights reserved.

    ------------------------------
    | FUNCTION:  tr_read_float() |
    ------------------------------

    Created:  Mark Deome,  July 14, 1989   RTTS (run-time tester support) function

    Purpose:  To implement the Trillium test language statement: read_float().

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	11/06/89 .MED. Removed wrapper and handler to use tpa_rpc_gen generated routines.
	3/7/90   .MED. Changed pin expansion loop to use new pin_group software.
	8-1-91	.MED.	Converted from trReadF.c
	3-22-94  vas   Modified for tester channels on multiple TPAs
	3-28-94  vas   Revised for updated EVr_CHAN_CHECK macro
	4-21-94  vas   Revised to handle instance 0 for mapped registers on multiple TPAs
	6-06-95  vas   Added check for tester channel on D50 second TPAT
       11-18-95  vas   Revised tester channel processing for D100
       12-17-96  vas   Revised for Delta NT (SPR LTXtr08407).
       04-07-97  vas   Revised for Delta NT TPAT/TPATNT usage (SPR LTXtr08407).

   +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */
#include <stdio.h>
#include <rtts_stubs.h>
#include <hwp.h>

tr_float_t 
tr_read_float (tr_tpa_number /*tpa_number*/, int32 register_name, int32 instance)
{
    tr_float_t result_value = TR_NO_FLOAT;	/* value to be returned */
    int inst;                                   /* tester channel */

    if (instance < 0) { // using negative channel encoding
	inst = ((instance * -1) - 1);
	//The following "2048" is a hack to fix a problem where the Hsio diags are calling this function with a negative channel number. 
	//Prior to this change the negative channel number was limited to 1024 
	// (it used PINS_PER_TPA which is 1024)  which can only support 32 Hsio slots maximum (32*32ch=1024).
	//This is no problem to x-series system but it is a problem for DMDx system which has the ability to contain 40 slots.

	if (((inst >= 0) && (inst < 2048)) || ((inst >= hwp_first_hsio_instance) && (inst <= hwp_last_hsio_instance)))
	    result_value = evRead((reg_names) register_name, evTestCh(inst), result_value, 0);
    }
    else if ((instance >= EV_MAX_POSSIBLE_PINS) && (instance < (EV_MAX_POSSIBLE_PINS + EV_MAX_POSSIBLE_TESTER_PINS))) { // using EV_Pgid TCH(#) encoding
	/* process using tester channel */
	inst = instance - EV_MAX_POSSIBLE_PINS;
	if (reg_info[register_name].mapped) {
	    evPin Pin(inst);
	    if ((inst = Pin.MapToTestCh()) == TR_NULL_PIN) { /* pin is not valid for this TPA */
		TR_DEBUG2(TR_READ_FLOAT, BIT_0, 0, "tr_read_float: Invalid tester channel - %d, register - %s\n",
			  Pin.MapToTestCh(), reg_info[register_name].name);
	    } else {
		if (second_tpat)
		    result_value = evRead((reg_names) register_name, evTestCh(inst), result_value, 0);	/* call HWP  */
		else if (!second_tpat && EVr_TPAT_CHAN_CHECK(inst))   /* second TPAT is not present, check for valid 1st TPAT channel */
		    result_value = evRead((reg_names) register_name, evTestCh(inst), result_value, 0);	/* call HWP  */
		else
		    TR_DEBUG2(TR_READ_FLOAT, BIT_0, 0, "tr_read_float: Invalid tester channel - %d, register - %s\n",
			  Pin.MapToTestCh(), reg_info[register_name].name);
	    }
	}
	else
	    result_value = evRead((reg_names) register_name, evTestCh(inst), result_value, 0);
    }
    else {
	result_value = evRead((reg_names) register_name, (EV_Pgid) instance, result_value, 0);
    }
    TR_DEBUG2 (TR_READ_FLOAT, BIT_2, 0, " Read %f from %s", result_value, reg_info[register_name].name);
    return result_value;	       /* return result */
}				       /* end tr_read_float */
