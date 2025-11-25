/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: get_set_pins.cxx

    Created:  Mark Deome,

    Purpose: Implementation of the get_set_pins() RTLS and call_back routine. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	3-17-93  vas  Revised for Delta Series
	5-18-93  vas  Corrected errors in callback routine
	6-23-93  vas  Revised #ifdef DS/MM for multiple TPAs
	7-22-97  vas  Revised preliminary Delta NT conditional compile symbol (SPR LTXtr12059)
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

