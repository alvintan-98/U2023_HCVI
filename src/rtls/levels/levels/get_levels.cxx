/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: get_levels.cxx

    Created:  Mark Deome, 3-28-90.

    Purpose: Implementation of the get_levels() RTLS and call_back routine. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
     5- 1-90 .MED. Added rtls_id class interface to for id, trace, semaphore, and datalog calling.
     3-17-93  vas  Revised for Delta Series (added comparator clamps)
     6- 2-93  vas  Reversed 'tch' and 'tcl' parameters in calling sequence
     6-23-93  vas  Revised #ifdef DS/MM for multiple TPAs
     2- 1-94  JFA  Added support for RTLS MicroFlow callback.
    12-15-94  JFA  Corrected the order of tcl/tch in the callback..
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


