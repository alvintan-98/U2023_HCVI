/* *****************************************************************************
    Copyright (C) LTX 1995.  All rights reserved.

    File: measure_voltage_calibrator.cxx

    Created:  Vincent A. Schommer

    Purpose: Implementation of the measure_voltage_calibrator() RTLS and call_back routine.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
    3-24-95  vas   Initial creation
    4-07-95  GJL   Added support for the Fluke 8505A meter for MM tester types
    1-10-96  vas   Added integration time parameter for HP 3458A
    3-15-96  vas   Added check for TR_NO_FLOAT delay
    1-02-97  vas   Revised for Delta NT (SPR LTXtr08407)

   ***************************************************************************** */
#include <stdio.h>
#include <math.h>
#include "param_limits.h"


#define HP_ADDRESS 22
#define FLUKE_8505_ADDRESS 4



