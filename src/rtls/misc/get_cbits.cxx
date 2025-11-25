/* *****************************************************************************
    Copyright (C) LTX 1992.  All rights reserved.      

    File: get_cbits.cxx

    Created:  B. Sharma, 5/13/92

    Purpose: Implementation of the get_cbits() RTLS and call_back routine. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
     3-17-93  vas  Revised for Delta Series
     5-27-93  vas  Updated for Delta Series
     6-23-93  vas  Revised #ifdef DS/MM for multiple TPAs
     2- 1-93  JFA  Added support for RTLS MicroFlow callback.
     1-02-97  vas  Revised for Delta NT (SPR LTXtr08407)
     8-01-97  MWS  Remove `#ifdef S_TPA #else' code.
                   Remove unneeded S_TPA #defines.

   ***************************************************************************** */
#include <stdio.h> 
#include <math.h>
#include "param_limits.h" 

#define CBITS_PER_WORD 32

/* ***************************************************************************** */
/* Micromaster/Delta Series RTLS */
/* ***************************************************************************** */


