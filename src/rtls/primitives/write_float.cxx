/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: write_float.cxx

    Created:  Mark Deome, 3-9-90

    Purpose: Implementation of the write_float() RTLS and call_back write_floats. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	5-1-90  .MED.	Added rtls_id class interface to for id, trace, semaphore, and datalog calling.
	3-29-94  vas    Added overloaded function for TPA parameter
       11-22-96  vas    Added special callback routines to reg_limits.cxx (SPR LTXtr0xxxx)

   ***************************************************************************** */
#include <stdio.h> 
#include <math.h>
#include "rtls_stubs.h"

/* ***************************************************************************** */
/* RTLS */
/* ***************************************************************************** */

void ev_rtls_write_float(tr_tpa_number tpa_num, reg_names reg_name, int32 pin_def, float value, 
  const ev_MinorId& minor_id, const char *source_file, unsigned32 line_num)
{
  EVt_reg_type_enum reg_type = reg_limits[reg_name].format;
  if (tpa_num == NO_TPA)
  {
    if (reg_type == EVt_FMT0)  // global register
    {
      write_float(
	    reg_name, value,
	    minor_id, source_file, line_num);
    }
    else // per pin register
    {
      write_float(
	    reg_name, EV_Pgid(pin_def), value,
	    minor_id, source_file, line_num);
    }
  }
  else
  {
    if (reg_type == EVt_FMT0)  // global register
    {
      write_float(
        tpa_num,
	    reg_name, value,
	    minor_id, source_file, line_num);
    }
    else // per pin register
    {
      write_float(
        tpa_num,
	    reg_name, EV_Pgid(pin_def), value,
	    minor_id, source_file, line_num);
    }
  }

  return;
}

/* ***************************************************************************** */
void write_float(reg_names reg_name, int32 pin_def, float value,
                 const char *source_file, unsigned32 line_num, boolean /* param_check */) 
{
   ev_rtls_write_float(NO_TPA,reg_name, pin_def, value, ev_MinorId(0), source_file, line_num);
}

/* ***************************************************************************** */
