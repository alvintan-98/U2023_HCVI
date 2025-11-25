/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: write_int.cxx

    Created:  Mark Deome, 3-9-90

    Purpose: Implementation of the write_int() RTLS and call_back write_ints. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	5-1-90  .MED.	Added rtls_id class interface to for id, trace, semaphore, and datalog calling.
	3-29-94  vas    Added overloaded function for TPA parameter
	12-9-94  vas    Removed bad_parameter() check for 'value' parameter since any value may be written
       11-22-96  vas    Added special callback routines to reg_limits.cxx (SPR LTXtr0xxxx)

   ***************************************************************************** */
#include <stdio.h> 
#include <math.h>
#include "etic/EVe_WriteInt.hxx"

/* ***************************************************************************** */
/* Micromaster RTLS */
/* ***************************************************************************** */

void ev_rtls_write_int(tr_tpa_number tpa_num, reg_names reg_name, int32 pin_def, int value, const ev_MinorId& minor_id, const char *source_file, unsigned32 line_num)
{
/*
  ev_rtls_id rtls(pin_def, EVr_RTLS_NORM, param_check, WRITE_INT, source_file, line_num, 5, NULL, tpa_num, reg_name, pin_def, value);

  ev_param_union_t i_value;

  if (rtls.param_checking_on())
    if (rtls.bad_parameter((reg_names)EVp_PIN_DEF, pin_def) ||
        rtls.bad_parameter((reg_names)EVp_REG_NAME, reg_name))
      return;

  if (reg_limits[reg_name].sp_func != NULL) {  // invoke any special function
     i_value.iv = value;
     reg_limits[reg_name].sp_func(reg_name, pin_def, (ev_param_union_t) i_value);
  }
  if (reg_limits[reg_name].sp_func_1 != NULL) {  // invoke any special function
     i_value.iv = value;
     reg_limits[reg_name].sp_func_1(reg_name, pin_def, i_value.iv, EV_SP_INT);
  }

  if (EVr_NOT_RTLS_TEST())
      if (tpa_num == NO_TPA)
	  tr_write_int((int32)reg_name, pin_def, (int32)value, TR_SECURITY_CODE);
      else
	  tr_write_int_tpa(tpa_num, (int32)reg_name, pin_def, (int32)value, TR_SECURITY_CODE);
 */

  EVt_reg_type_enum reg_type = reg_limits[reg_name].format;
  if (tpa_num == NO_TPA)
  {
    if (reg_type == EVt_FMT0)  // global register
    {
      write_int(
	    reg_name, value,
	    minor_id, source_file, line_num);
    }
    else // per pin register
    {
      write_int(
	    reg_name, EV_Pgid(pin_def), value,
	    minor_id, source_file, line_num);
    }
  }
  else
  {
    if (reg_type == EVt_FMT0)  // global register
    {
      write_int(
        tpa_num,
	    reg_name, value,
	    minor_id, source_file, line_num);
    }
    else // per pin register
    {
      write_int(
        tpa_num,
	    reg_name, EV_Pgid(pin_def), value,
	    minor_id, source_file, line_num);
    }
  }

  return;
}	/* write_int() */

/* ***************************************************************************** */
void write_int(reg_names reg_name, int32 pin_def, int value, const char *source_file, unsigned32 line_num, boolean /* param_check */) {
   ev_rtls_write_int(NO_TPA, reg_name, pin_def, value, ev_MinorId(0), source_file, line_num);
}

void write_int(reg_names reg_name, int32 pin_def, int value, int minor_id, const char *source_file, unsigned32 line_num, boolean /* param_check */) {
   ev_rtls_write_int(NO_TPA,reg_name, pin_def, value, ev_MinorId(minor_id), source_file, line_num);
}

/* ***************************************************************************** */
