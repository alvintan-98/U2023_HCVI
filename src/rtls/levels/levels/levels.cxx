/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: levels.cxx

    Created:  Mark Deome, 3-28-90.

    Purpose: Implementation of the levels() RTLS and call_back routine. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	5-1-90  .MED.	Added rtls_id class interface to for id, trace, semaphore, and datalog calling.
	2-4-90	.MED.	Converted to c++ parameter checking.
	3-24-93  vas    Revised for Delta Series (added comparator clamps)
	5-13-93  vas    Revised input parameter checking for Delta Series
	 6-2-93  vas    Reversed 'tcl' and 'tch' parameters in calling sequence
	6-13-94  vas    Added parameter check for pin_def containing power or CBIT pins
       10-21-94  vas    Revised minimum separation check for "vih" to "vil" for MM
        1-02-97  vas    Revised for Delta NT (SPR LTXtr08407)

   ***************************************************************************** */
#include <stdio.h> 
#include <math.h>
#include "param_limits.h" 

/* ***************************************************************************** */
/* Micromaster/Delta Series RTLS */
/* ***************************************************************************** */


