/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: set_pins.cxx

    Created:  Mark Deome,

    Purpose: Implementation of the set_pins() RTLS and call_back routine. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	3-17-93  vas  Revised for Delta Series
	7-22-97  vas  Revised preliminary Delta NT conditional compile symbol (SPR LTXtr12059)

   ***************************************************************************** */
#include <stdio.h> 
#include <math.h>
#include "param_limits.h" 


/* ***************************************************************************** */
//void set_pins(int32 pin_def, ev_RTLS_pin_states pin_state, char *source_file, unsigned32 line_num, boolean param_check) {
//   EV_CURTP->SetMinorId(0);
//   /* return (ev_rtls_set_pins( pin_def, pin_state, source_file, line_num, param_check)); */
//   ev_rtls_set_pins( pin_def, pin_state, source_file, line_num, param_check);
//}
//void set_pins(int32 pin_def, ev_RTLS_pin_states pin_state, int minor_id, char *source_file, unsigned32 line_num, boolean param_check) {
//   EV_CURTP->SetMinorId(minor_id);
//   /* return (ev_rtls_set_pins( pin_def, pin_state, source_file, line_num, param_check)); */
//   ev_rtls_set_pins( pin_def, pin_state, source_file, line_num, param_check);
//}
//void set_pins(int32 pin_def, ev_RTLS_pin_states pin_state, const char *minor_id, char *source_file, unsigned32 line_num, boolean param_check) {
//   EV_CURTP->SetMinorId(minor_id);
//   /* return (ev_rtls_set_pins( pin_def, pin_state, source_file, line_num, param_check)); */
//   ev_rtls_set_pins( pin_def, pin_state, source_file, line_num, param_check);
//}

/* ***************************************************************************** */
