/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: tr_get_connect.cxx

    Created:  Mark Deome,  Date 4-3-90

    Purpose: RTTS routine for tr_get_connect. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:  5-25-93 wrd Added DS code, removed NGN section
        1-02-97  vas  Revised for Delta NT (SPR LTXtr08407)

   ***************************************************************************** */
#include "tpa_context.h"

extern tr_error_codes_t eve_get_connect(const EV_Pgid& pin_def, ev_RTLS_relays& relay_cntl, float delay);


