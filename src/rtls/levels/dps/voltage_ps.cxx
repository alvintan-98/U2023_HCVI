/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: voltage_ps.cxx

    Created:  Mark Deome,  11/10/89

    Purpose: Implementation of the voltage_ps() RTLS and call_back routines. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	1-17-90 .MED. Added ifdefs for Micromaster port.
	3-9-90  .MED. Changed parameter checking enums to new values.
	3-16-90 .MED. Added usage of new RTLS macros.
	5-1-90  .MED.	Added rtls_id class interface to for id, trace, semaphore, and datalog calling.
	3-17-93  vas  Revised for Delta Series
	6-13-94  vas  Added parameter check for pin_def containing signal pins
        1-02-97  vas  Revised for Delta NT (SPR LTXtr08407)

   ***************************************************************************** */
#include <stdio.h> 
#include <math.h>
#include "param_limits.h" 

/* ***************************************************************************** */
/* Micromaster/Delta Series RTLS */
/* ***************************************************************************** */


