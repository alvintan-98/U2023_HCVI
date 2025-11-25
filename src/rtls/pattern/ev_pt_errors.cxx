/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: ev_pt_errors.cxx

    Created:  Mark Deome,

    Purpose: Implementation of the ev_pt_errors() RTLS and call_back routine. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	4-16-93  vas  Removed #ifdef for Micromaster
       01-09-98  vas  Compiler warnings cleanup (SPR LTXtr14591).

   ***************************************************************************** */
#include <stdio.h> 
#include <math.h>
#include "rtls_id.hxx"

/* ***************************************************************************** */
/* RTLS */
/* ***************************************************************************** */

boolean ev_PT_errors(int32 ret_code, statement_id statement, const char *source_file, unsigned32 line_num)
{
  int32 pindef = 0;
  if (ret_code < EVe_RTTS_ERRORS)
      return(TRUE);

  switch(ret_code) {
      case EVe_PT_MEM_FULL:
          tr_error_handler(ERR_XSEVERE, statement, ERR_TR, "RTLS_PT_MEM_FULL", 0, source_file, line_num);
          break;
      case EVe_PT_BAD_ID:
          tr_error_handler(ERR_XSEVERE, statement, ERR_TR, "RTLS_PT_BAD_ID", 0, source_file, line_num);
          break;
      case EVe_PT_SHARED_ID:
          tr_error_handler(ERR_XSEVERE, statement, ERR_TR, "RTLS_PT_SHARED_ID", 0, source_file, line_num);
          break;
      default:				/* must be RTLS error .. call RTLS error processor */
          {
              ev_rtls_id bad_oint(pindef, EVr_OBJ_INT, TRUE, statement, source_file, line_num, 1, NULL);
              bad_oint.bad_result((reg_names)EVe_RTTS_ERRORS, ret_code);
          }
          break;
  }
  
  return(FALSE);
}	/* ev_pt_errors() */

/* ***************************************************************************** */

