/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: test_voltage_adc.cxx

    Created:  Mark Deome,

    Purpose: Implementation of the test_voltage_adc() RTLS and call_back routine. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
     3-17-93  vas  Revised for Delta Series
     6-22-93  vas  Revised #ifdef MM/DS fo multiple TPAs
    12-15-93  vas  Added limit checks for low_limit and high_limit parameters
		      Changed call of evR_result() to ev_rtls_id.process_result()
     2- 1-94  JFA  Added support for RTLS MicroFlow callback.
     5-25-94  vas  Revised for D100 (multiple TPA) datalogging
    10-13-94  vas  Added overloaded functions for measure range and averages parameters
     1-02-97  vas  Revised for Delta NT (SPR LTXtr08407)
     8-01-97  MWS  Remove `#ifdef S_TPA #else' code.
                   Remove unneeded S_TPA #defines.

   ***************************************************************************** */
#include <stdio.h> 
#include <math.h>
#include "ev_datalog.hxx"

extern int rtls_dlog_pin_def;  /* current RTLS pin def parameter */

#define SAMPLES 1    /* default number of ADC measurements to average for a result */

/* ***************************************************************************** */
/* Micromaster/Delta Series RTLS */
/* ***************************************************************************** */


/* ***************************************************************************** */

