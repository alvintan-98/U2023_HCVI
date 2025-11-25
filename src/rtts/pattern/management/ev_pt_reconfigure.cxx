/* *****************************************************************************
    Copyright (C) LTX 1990.  All rights reserved.

    File: ev_pt_reconfigure.cxx

    Created:  Mark Deome,  Date 11-26-90

    Purpose: RTTS routine for ev_PT_reconfigure.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	3-10-93   vas   Revised TPA number type
	3-09-00   vas   Revised for MUX head split memory (SPR LTXun09930)

   ***************************************************************************** */
#include <stdlib.h>
#include "rtts_stubs.h"
#include "reg_exceptions.h"


/* ***************************************************************************** */
/* Micromaster RTTS */
/* ***************************************************************************** */
int32
ev_PT_reconfigure (tr_tpa_number /* tpa */, int32 threadReloadId, tr_int_array pids, int32 p_size, tr_int_array pid_contig_sizes, int32 c_size)
{
    tr_assert (cxt != NULL);
    tr_assert (p_size == c_size);
    if (p_size > 0) {
	/* Presize the array */
	cxt -> ThreadIdPatIdArray [threadReloadId][p_size];
	VIntArray &PatIdArray = cxt -> ThreadIdPatIdArray [threadReloadId];
	/* Set all data to DefaultValue, do not free memory  */
	PatIdArray.Zap ();
	int *pid_data_array = PatIdArray.GetArray ();
	tr_assert (pid_data_array != NULL);

	/* Presize the array */
	cxt -> ThreadIdPatIdAddressArray [threadReloadId][p_size];
	VIntArray &PatIdAddrArray = cxt -> ThreadIdPatIdAddressArray [threadReloadId];
	/* Set all data to DefaultValue, do not free memory  */
	PatIdAddrArray.Zap ();
	int *pid_addr_array = PatIdAddrArray.GetArray ();
	tr_assert (pid_addr_array != NULL);
	memcpy (pid_data_array, pids, p_size * sizeof (int32));
	memcpy (pid_addr_array, pid_contig_sizes, p_size * sizeof (int32));
    }
    else {
	// clear/free memory allocated for the threadReloadId'th row
	cxt -> ThreadIdPatIdArray.Zap (threadReloadId);

	cxt -> ThreadIdPatIdAddressArray.Zap (threadReloadId);
    }

    PatternManagement::SetCurrentExecuteThreadReloadId (-1);
    PatternManagement::SetCurrentLoadedThreadReloadId (-1);
    return 0;
}

/* Original version of ev_PT_reconfigure is as follows. */
/* It has been replaced/resured for totally different purpose above. */

