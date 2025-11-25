/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: read_float.cxx

    Created:  Mark Deome, 3-9-90

    Purpose: Implementation of the read_float() RTLS and call_back read_floats. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	5-1-90  .MED.	Added rtls_id class interface to for id, trace, semaphore, and datalog calling.
       3-17-93   vas    Revised for Delta Series
       6-23-93   vas    Revised #ifdef DS/MM for multiple TPAs
       6-29-95   vas    Revised to process no register data read
      12-18-96   vas    Updated for Delta NT (SPR LTXtr08407)
       8-01-97   MWS    Remove `#ifdef S_TPA #else' code.
                        Remove unneeded S_TPA #defines.

   ***************************************************************************** */
#include <stdio.h> 
#include <math.h>
#include "etic/EVe_ReadFloat.hxx"


/* ***************************************************************************** */
/* Micromaster/Delta Series RTLS */
/* ***************************************************************************** */

float ev_rtls_read_float(reg_names reg_name, int32 pin_def, const ev_MinorId& minor_id, const char *source_file, unsigned32 line_num)
{
  float result = 0.0;
  EVt_reg_type_enum reg_type = reg_limits[reg_name].format;
  if (reg_type == EVt_FMT0)  // global register
  {
    result = read_float(reg_name,
             minor_id,
             source_file,
             line_num);
  }
  else // per pin register
  {
    result = read_float_first_site(reg_name,
             EV_Pgid(pin_def),
             minor_id,
             source_file,
             line_num);
  }

  return(result);
}

/* ***************************************************************************** */
float read_float(reg_names reg_name, int32 pin_def, const char *source_file, unsigned32 line_num, boolean /* param_check */) {
   return(ev_rtls_read_float(reg_name, pin_def, ev_MinorId(0), source_file, line_num));
}

