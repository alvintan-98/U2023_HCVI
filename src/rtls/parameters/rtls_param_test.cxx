/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: rtls_param_tests.cxx

    Created:  Mark Deome,  11/15/89

    Purpose: Test environment for RTLS test suite. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	1-17-90 .MED. Added ifdefs for Micromaster port.
	1-19-90 .MED. Added ifdefs to evR_fire_param_test routine.
	3-9-90  .MED. Changed parameter enum names to match new param_limits.h.
	3-19-90 .MED. Change tr_float_t to tr_float_int32.
	3-28-90 .MED. Restructured tests to better fit the ART structure.
	5-2-90  .MED. Converted to RTLS id class.
	6-9-93   vas  Revised for updated calling sequence to PPMU RTLSs
      12-18-96   vas  Updated for Delta NT (SPR LTXtr08407)
       7-24-97   vas  Revised to remove obsolete RTLS/RTTS (SPR LTXtr08407)

   ***************************************************************************** */
#include <stdio.h>
#include <time.h>
#include "rtls_param_test.h"

/* ***************************************************************************** */

#define RTLS_MAX_PARAMS 100
#define RTLS_TIME_SAMPLES 100000
#define SKIP_PARAM -1

static int32 fail_param_ids[RTLS_MAX_PARAMS];	/* array of indexs into parameter enum */
static int32 fail_param_count;			/* count of elements in array */
/* ***************************************************************************** */

struct evR_rtls_fparm_t evR_rtls_fparm[1];

