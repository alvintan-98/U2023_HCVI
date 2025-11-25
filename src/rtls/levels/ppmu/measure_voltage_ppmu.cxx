/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: measure_voltage_ppmu.cxx

    Created:  Vincent Schommer,

    Purpose: Implementation of the measure_voltage_ppmu() RTLS and call_back routine. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	7-1-93  vas  Created for Delta Series
       9-14-94  vas  Added averaging parameter
       1-02-97  vas  Revised for Delta NT (SPR LTXtr08407)
       8-01-97  MWS  Remove `#ifdef S_TPA #else' code.
                     Remove unneeded S_TPA #defines.

   ***************************************************************************** */
#include <stdio.h> 
#include <math.h>
#include "param_limits.h" 

#define SAMPLES 25   /* default number of measurements to average */

/* ***************************************************************************** */
/* Delta Series RTLS */
/* ***************************************************************************** */


/* ***************************************************************************** */

