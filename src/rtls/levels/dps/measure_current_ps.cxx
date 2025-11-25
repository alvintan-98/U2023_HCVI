/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: measure_current_ps.cxx

    Created:  Mark Deome, 3-28-90.

    Purpose: Implementation of the measure_current_ps() RTLS and call_back routine. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	5-1-90  .MED.	Added rtls_id class interface to for id, trace, semaphore, and datalog calling.
	3-17-93  vas    Revised for Delta Series
	6-23-93  vas    Revised #ifdef DS/MM for multiple TPAs
        1-02-97  vas    Revised for Delta NT (SPR LTXtr08407)
        8-01-97  MWS    Remove `#ifdef S_TPA #else' code.
                        Remove unneeded S_TPA #defines.

   ***************************************************************************** */
#include <stdio.h> 
#include <math.h>
#include "param_limits.h" 

/* ***************************************************************************** */
/* Micromaster/Delta Series RTLS */
/* ***************************************************************************** */


/* ***************************************************************************** */

