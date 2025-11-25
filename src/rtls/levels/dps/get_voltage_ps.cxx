/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: get_voltage_ps.cxx

    Created:  Mark Deome,  11/16/89

    Purpose: Implementation of the get_voltage_ps() RTLS and call_back routines. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
     1-17-90 .MED. Added ifdefs for Micromaster port.
     3- 9-90 .MED. Changed parameter enums over to new values.
     3-16-90 .MED. Changed over to standard RTLS macros and fixed TPA calculation.
     5- 1-90 .MED. Added rtls_id class interface to for id, trace, semaphore, and datalog calling.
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

