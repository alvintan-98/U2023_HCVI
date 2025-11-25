/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: tester_init.cxx

    Created:  Mark Deome,

    Purpose: Implementation of the initialize_tester() RTLS and call_back routine. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	3-17-93  vas  Revised for Delta Series
	6-23-93  vas  Revised ifdef DS/MM for multiple TPAs
       12-19-96  vas  Revised for Delta NT (SPR LTXtr08407)
        8-01-97  MWS  Remove `#ifdef S_TPA #else' code.
                      Remove unneeded S_TPA #defines.
       01-08-98  vas  Compiler warning cleanup (SPR LTXtr14591)

   ***************************************************************************** */
#include <stdio.h> 
#include <math.h>
#include "param_limits.h" 

