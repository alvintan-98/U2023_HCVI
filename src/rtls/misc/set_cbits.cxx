/* *****************************************************************************
    Copyright (C) LTX 1992.  All rights reserved.      

    File: set_cbits.cxx

    Created:  B. Sharma, 5/13/92

    Purpose: Implementation of the set_cbits() RTLS and call_back routine. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	3-17-93  vas  Revised for Delta Series
	5-27-93  vas  Updated for Delta Series
       10-21-94  vas  Corrected coding error in evC_set_cbits()
        1-02-97  vas  Revised for Delta NT (SPR LTXtr08407)

   ***************************************************************************** */
#include <stdio.h> 
#include <math.h>
#include "param_limits.h" 

#define CBITS_PER_WORD 32

/* ***************************************************************************** */
/* Micromaster/Delta Series RTLS */
/* ***************************************************************************** */


