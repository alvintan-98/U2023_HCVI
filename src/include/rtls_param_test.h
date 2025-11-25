#ifndef RTLS_PARAM_TEST_H
#define RTLS_PARAM_TEST_H
/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: rtls_fail_param.h

    Created:  Mark Deome, 11/15/89

    Purpose: Header file for rtls parameter checking tests. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:

   ***************************************************************************** */
#if defined C_PLUSPLUS | defined __STDC__

#include <stdio.h>
#ifndef TR_TYPEDEFS
#endif
#ifndef STATEMENT_ID
#endif
#ifndef RTLS_PARAMS_H
#include <param_limits.h>
#endif
#ifndef RTUS_STUBS_H
#include <rtus_stubs.h>
#endif

#define MAX_TEST_PARAMS 10

/* ***************************************************************************** */

struct evR_rtls_fparm_t {
  int32 statement;		/* statement id */
  tr_float_t test_time;		/* timing test maximum value */
  int32 parms[MAX_TEST_PARAMS];	/* parameter ids */
};

extern struct evR_rtls_fparm_t evR_rtls_fparm[];

/* ***************************************************************************** */
		/* declaration of routines */

void evR_rtls_param_reset();
int32 evR_rtls_parameter_test(int32 statement, char *source_file, int32 line_num);
int32 evR_rtls_timing_test(int32 statement, char *source_file, int32 line_num);
int32 evR_get_rtls_fail_count();
int32 evR_get_rtls_fail_id(int32 index);

/* ***************************************************************************** */
#endif

#endif				/* ifndef RTLS_PARAM_TEST_H */
