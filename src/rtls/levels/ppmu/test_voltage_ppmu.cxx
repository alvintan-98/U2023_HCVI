/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: test_voltage_ppmu.cxx

    Created:  Vincent Schommer,

    Purpose: Implementation of the test_voltage_ppmu() RTLS and call_back routine. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	6-30-93  vas  Created for Delta Series
       12-15-93  vas  Added limit checks for low_limit and high_limit parameters
		      Changed call of evR_result() to ev_rtls_id.process_result()
        5-25-94  vas  Revised for multiple TPA datalog merge
        9-14-94  vas  Added measure range and averaging parameters
        1-02-97  vas  Revised for Delta NT (SPR LTXtr08407)
        8-01-97  MWS  Remove `#ifdef S_TPA #else' code.
                      Remove unneeded S_TPA #defines.
       05-18-99  vas  Revised to use one datalog class for PMU and PPMU (SPR LTXun2291)

   ***************************************************************************** */
#include <stdio.h> 
#include <math.h>
#include "ev_datalog.hxx"

extern int rtls_dlog_pin_def;  /* current RTLS pin def parameter */

#define SAMPLES 1   /* default number of measurements to average */

/* ***************************************************************************** */
/* Delta Series RTLS */
/* ***************************************************************************** */


