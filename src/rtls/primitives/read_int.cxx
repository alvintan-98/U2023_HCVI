/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: read_int.cxx

    Created:  Mark Deome, 3-9-90

    Purpose: Implementation of the read_int() RTLS and call_back read_ints. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	5-1-90  .MED.	Added rtls_id class interface to for id, trace, semaphore, and datalog calling.
       3-17-93   vas    Revised for Delta Series
	4-5-93   vas    Revised call to 'tr_read_int()' to rely on custom wrapper merge
	6-7-93   vas    Added external merge routine for RPC wrapper
       6-23-93   vas    Revised #ifdef DS/MM for multiple TPAs
       3-31-94   vas    Revised return data structure for custom merge routine
       6-29-95   vas    Revised to process no register data read
      12-18-96   vas    Updated for Delta NT (SPR LTXtr08407)
      07-29-97   MWS    Removed M_TPA code.

   ***************************************************************************** */
#include <stdio.h> 
#include <math.h>

#include "etic/EVe_ReadInt.hxx"


/* ***************************************************************************** */
/* RTLS */
/* ***************************************************************************** */

int ev_rtls_read_int(reg_names reg_name, int32 pin_def, const ev_MinorId& minor_id, const char *source_file, unsigned32 line_num)
{
  // Use the interface defined in /vobs/src/include/etic/EVe_ReadInt.hxx
  int result = 0;

  EVt_reg_type_enum reg_type = reg_limits[reg_name].format;
  if (reg_type == EVt_FMT0)  // global register
  {
    result = read_int(reg_name,
             minor_id,
             source_file,
             line_num);
  }
  else // per pin register
  {
    result = read_int_first_site(reg_name,
             EV_Pgid(pin_def),
             minor_id,
             source_file,
             line_num);
  }

  return(result);
}	/* read_int() */

/* ***************************************************************************** */
int read_int(reg_names reg_name, int32 pin_def, const char *source_file, unsigned32 line_num, boolean /* param_check */) 
{
   return(ev_rtls_read_int(reg_name, pin_def, ev_MinorId(0), source_file, line_num));
}

