/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: disconnect.cxx

    Created:  Mark Deome,

    Purpose: Implementation of the disconnect_pins() RTLS and call_back routine. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	3-17-93  vas  Revised for Delta Series
        1-02-97  vas  Revised for Delta NT (SPR LTXtr08407)

   ***************************************************************************** */
#include <stdio.h> 
#include <math.h>
#include "param_limits.h" 

/* ***************************************************************************** */
/* Micromaster/Delta Series RTLS */
/* ***************************************************************************** */


/* ***************************************************************************** */
//void disconnect_pins(int32 pin_def, ev_RTLS_relays relay_cntl, float delay, char *source_file, unsigned32 line_num, boolean param_check) {
//   EV_CURTP->SetMinorId(0);
//   /* return (ev_rtls_disconnect_pins( pin_def, relay_cntl, delay, source_file, line_num, param_check)); */
//   ev_rtls_disconnect_pins( pin_def, relay_cntl, delay, source_file, line_num, param_check);
//}
