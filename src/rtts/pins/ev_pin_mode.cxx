/* *****************************************************************************
    Copyright (C) LTX 1992.  All rights reserved.      

    File: ev_pin_mode.cxx

    Created:  B. Sharma, 4/27/92

    Purpose: RTTS routine for pin_mode (). 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	10/29/92  vas	Revised to include Deltamaster EFM pin mode
	07-27-93 .JNN.  Removed FARMP registers from D50 builds.
        11-03-93  wrc   Added D50 support for load mode
	11-08-94  vas   revised to call reg exception routine FAPFMSK for D50
	07-22-97  vas   Revised for Delta NT (SPR LTXtr12059)

   ***************************************************************************** */
#include "tester_config.h"

