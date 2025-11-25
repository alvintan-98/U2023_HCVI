/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: test_pin_type.cxx

    Created:  Mark Deome,

    Purpose: Implementation of the test_pin_type() RTLS and call_back routine. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
     3-17-93  vas Revised for Delta Series
    11-24-93  vas  Changed call of evR_result() to ev_rtls_id.process_result()
     2- 1-94  JFA  Added support for RTLS MicroFlow callback.
*   12-19-96  vas  Revised for Delta NT (SPR LTXtr08407)

   ***************************************************************************** */
#include <stdio.h> 
#include <math.h>
#include "param_limits.h" 

/* ***************************************************************************** */
/* Micromaster/Delta Series RTLS */
/* ***************************************************************************** */


