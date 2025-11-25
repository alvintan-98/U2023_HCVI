/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: test_current_ps.cxx

    Created:  Mark Deome, 3-28-90.

    Purpose: Implementation of the test_current_ps() RTLS and call_back routine. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
     5- 1-90  .MED.	Added rtls_id class interface to for id, trace, semaphore, and datalog calling.
     3-17-93  vas    Revised for Delta Series
     6-23-93  vas    Revised #ifdef DS/MM for multiple TPAs
    12-15-93  vas  Changed call of evR_result() to ev_rtls_id.process_result()
     2- 1-94  JFA  Added support for RTLS MicroFlow callback.
     5-25-94  vas  Revised for multiple TPA datalog merge
    10/12/94  vas  Added measure range parameter to test_current_ps() by overloading
     1-02-97  vas  Revised for Delta NT (SPR LTXtr08407)
     8-01-97  MWS  Remove `#ifdef S_TPA #else' code.
                   Remove unneeded S_TPA #defines.

   ***************************************************************************** */
#include <stdio.h> 
#include <math.h>
#include "ev_datalog.hxx"

extern int rtls_dlog_pin_def;  /* current RTLS pin def parameter */

/* ***************************************************************************** */

/* Micromaster/Delta Series RTLS */
/* ***************************************************************************** */


