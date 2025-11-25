/* *****************************************************************************
    Copyright (C) LTX 1993.  All rights reserved.      

    File:	ret_data_merge.cxx

    Created:  Vincent A. Schommer,  Date: April 20, 1993

    Purpose: Return data merge routines for multiple TPA DPR Return Data Structures.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:
        No checking is performed to assure that the parameter 'index' is within the
	returns[] bounds.

    Coding and Maintenance Information:
	These routines are utilized to "merge" the data returned, from multiple TPAs,
	in the Dual Port RAM Return Data Structures for "test" RTLSs. The routines
	utilize the fact that a pin or pin group is key to performing the test and
	determines which TPAs are involved. The calling RTLS routine stores the pin
	number or pin group in 'rtls_dlog_pin_def' prior to calling the RTTS. RTLSs
	without a pin or pin group parameter (i.e.test_patterns()) need to set the
	global RTLS pin definition to TR_NULL_PIN and define the TPAs involved in
	the RTLS execution by setting a TPA bit map value in 'rtls_tpas_used'.

    History:
	4/21/93  vas  First version
	5/18/94  vas  Temporary version with global rtls_dlog_pin_def variable
	              Added ev_set_result_attr()
	5/25/94  vas  Added temporary code for functional test merge routines
	7/07/94  vas  Revised for functional test results
	
***************************************************************************** */

#include <stdio.h>
#include <tpa_stage3.h>


#if 1	/* this code executes on the TC only */

extern int rtls_dlog_pin_def;       /* pin definition for RTLS */
extern ev_tpa_num rtls_tpas_used;   /* TPAs involved in RTLS execution */

/* ***************************************************************************** */








/* ***************************************************************************** */

#endif  /* #ifdef ENVISION_TC */
