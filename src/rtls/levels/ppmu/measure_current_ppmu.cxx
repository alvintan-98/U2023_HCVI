/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: measure_current_ppmu.cxx

    Created:  Mark Deome,

    Purpose: Implementation of the measure_current_ppmu() RTLS and call_back routine. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	3-17-93  vas  Revised for Delta Series
	6-23-93  vas  Revised #ifdef DS/MM for multiple TPAs
	6-30-93  vas  Revised for updated PPMU RTLS
	9-14-94  vas  Added averaging parameter
        1-02-97  vas  Revised for Delta NT (SPR LTXtr08407)
        8-01-97  MWS  Remove `#ifdef S_TPA #else' code.
                      Remove unneeded S_TPA #defines.

   ***************************************************************************** */
#include <stdio.h> 
#include <math.h>
#include "param_limits.h" 

#define SAMPLES 5   /* default number of measurements to average */

/* ***************************************************************************** */
/* Micromaster/Delta Series RTLS */
/* ***************************************************************************** */


