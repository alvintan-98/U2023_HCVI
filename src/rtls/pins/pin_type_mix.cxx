/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: pin_type_mix.cxx

    Created:  Mark Deome,

    Purpose: Implementation of the pin_type_mix() RTLS and call_back routine. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
     3-17-93  vas  Revised for Delta Series
     6- 2-93  vas  Revised for 10V DUTP (Delta Series)
     2- 1-94  JFA  Added support for RTLS MicroFlow callback.
     1-07-97  vas    Revised for Delta NT (SPR LTXtr08407)

   ***************************************************************************** */
#include <stdio.h> 
#include <stdlib.h>
#include <math.h>
#include "param_limits.h" 
