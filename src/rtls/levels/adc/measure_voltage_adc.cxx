/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: measure_voltage_adc.cxx

    Created:  Mark Deome,

    Purpose: Implementation of the measure_voltage_adc() RTLS and call_back routine. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	3-17-93  vas  Revised for Delta Series
	6-22-93  vas  Revised #ifdef MM/DS for multiple TPAs
       12-15-93  vas  Added limit check for v_range parameter
       10-13-94  vas  Added overloaded function for averages parameter
        1-02-97  vas  Revised for Delta NT (SPR LTXtr08407)
        8-01-97  MWS  Remove `#ifdef S_TPA #else' code.
                      Remove unneeded S_TPA #defines.

   ***************************************************************************** */
#include <stdio.h> 
#include <math.h>
#include "param_limits.h" 

#define SAMPLES 1    /* default number of ADC measurements to average for a result */

/* ***************************************************************************** */
/* Micromaster/Delta Series RTLS */
/* ***************************************************************************** */


/* ***************************************************************************** */

