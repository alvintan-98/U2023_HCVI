/* *****************************************************************************
    Copyright (C) LTX 1992.  All rights reserved.      

    File: get_pin_mode.cxx

    Created:  B. Sharma

    Purpose: Implementation of the get_pin_mode() RTLS and call_back routine. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
    10-29-92  vas  Revised for Deltamaster EFM pin mode
     3-17-93  vas  Revised for Delta Series
     6-23-93  vas  Revised #ifdef DS/MM for multiple TPAs
     2- 1-94  JFA  Added support for RTLS MicroFlow callback.
     7-22-97  vas  Revised preliminary Delta NT conditional compile symbol (SPR LTXtr12059)
     8-01-97  MWS  Remove `#ifdef S_TPA #else' code.
                   Remove unneeded S_TPA #defines.

   ***************************************************************************** */
#include <stdio.h> 
#include <math.h>
#include "param_limits.h" 

/* ***************************************************************************** */
/* Micromaster-Deltamaster-Delta Series RTLS */
/* ***************************************************************************** */


/* ***************************************************************************** */

