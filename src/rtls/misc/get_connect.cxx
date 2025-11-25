/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: get_connect.cxx

    Created:  Mark Deome,

    Purpose: Implementation of the get_connect_pins() RTLS and call_back routine. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
     3-17-93  vas  Revised for Delta Series
     6-23-93  vas  Revised #ifdef DS/MM for multiple TPAs
     2- 1-94  JFA  Added support for RTLS MicroFlow callback.
     1-02-97  vas  Revised for Delta NT (SPR LTXtr08407)
     8-01-97  MWS  Remove `#ifdef S_TPA #else' code.
                   Remove unneeded S_TPA #defines.

   ***************************************************************************** */
#include <stdio.h> 
#include <math.h>
#include "param_limits.h" 

/* ***************************************************************************** */
/* Micromaster/Delta Series RTLS */
/* ***************************************************************************** */


/* ***************************************************************************** */
//boolean get_connect_pins(int32 pin_def, ev_RTLS_relays *relay_cntl, float *delay, char *source_file, unsigned32 line_num, boolean param_check) {
//   EV_CURTP->SetMinorId(0);
//   return (ev_rtls_get_connect_pins( pin_def, relay_cntl, delay, source_file, line_num, param_check));
//}
