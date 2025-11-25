/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1988. All rights reserved.

	Primitive: tr_dbg_proc (Trillium's internal debug processing routine).

	Created: Don Organ, November 8, 1988

	Purpose: Provides a common and consistent debugging interface
		for most of Trillium's internally developed software.
		The philosophy is that by providing a single, versatile
		and efficient interface, programmers A) need not
		develop their own, and B) can more easily use the built
		in debug features in other programmers' software. The
		routine supplied here is intended to be called by the
		TR_DEBUG macro, and not directly by a programmer.

	Example:
		if (TR_DEBUG(LEVELS,1,1,"After DVL=%sV, before DVH", feng(dvl,0),0)) {
			... // special debug actions
		}

	Bugs:	None known.

	Limitations & Side effects:
		TR_DEBUG always requires exactly 2 arguments for the
		fmt string, even if these are unneeded.

	Performance: The TR_DEBUG macro is intended to be FAST:
		Using the TR_DEBUG macro in an if statement (with
		the macro returning false - i.e. no debugging action
		is selected) takes about 1uS on a Sun4.

	Coding and Maintenance Information:
		It is expected that a flexible user interface will be
		provided to allow controlling the tr_dbg array.

		This routine is intended to be called from the TR_DEBUG
		macro, which is presently defined in "primitives.h".
		An external user interface will need access to the
		tr_dbg array to allow the programmer to modify values
		at run-time.

	History: Modified to build under C++ 09/16/93  -Neela

 ***************************************************************************/


#include <stdio.h>
#include "primitives.h"

std::mutex tr_debug_mutex;
int tr_debug_count = 0;		       /* Number of TR_DEBUG statements encountered at run-time. */
ev_StatementIdData *ev_sid_ptr = NULL;  // moved this from globals.cxx for epc visibility.
ev_StatementIdData *ev_dpr_sid_ptr = NULL; 
char *tr_program_name = NULL;	// moved this here for general visibility (build in LTX_COM) 

#include <stdarg.h>
/*-------------------------------------------
	tr_dbg_proc (ANSI C Version)
  -------------------------------------------*/
boolean
tr_dbg_proc (const char *srcfile,
	     int lineno,
	     statement_id stmnt_id,
	     int32 /*  bit_switch  */,
	     boolean suspend,
	     const char *fmt,
	     ...)
{
    va_list args;		       /* point to each unnamed arg in turn */

    FILE *ofp = stdout;
    /* Check that the parameters make sense */
    tr_assert (fmt != NULL);
    tr_assert (stmnt_id >= 0);
    tr_assert (stmnt_id < LAST_ID);
    tr_assert (srcfile != NULL);
    tr_assert (lineno >= 1);
    /* The following two strlen() are very slow - they increase minimum execution time from 8uS to
       24uS on a typical test case! (DVO 6/2/89) */
    /* tr_assert (strlen (fmt) <= 500 ); *//* The 500 is arbitrary */
    /* tr_assert (strlen (srcfile) <= 200 ); *//* The 200 is arbitrary */

    /* Check a global flag - causes all active TR_DEBUGs to be traced. */
    /*if (tr_sp -> tr_dbg_flags[TR_DBG_PROC] & BIT_0) */

     if (ev_sid_ptr -> data[TR_DBG_PROC].DebugFlags & BIT_0)

/* HELP - the followinig line use stdout because the TADPOLE doesn't yet support stderr.
	It should be changed to stderr!!!  (DVO 8/1/89) */
	fprintf (ofp, "(%s,%d) debug[%0x]: ", EV_NS(srcfile), lineno, stmnt_id);

    va_start (args, fmt);	       /* ala K&R (2nd ed.) pg. 174 */
    if (*fmt) {			       /* Print the message (if any) */
/* HELP - the followinig two lines use stdout because the TADPOLE doesn't yet support stderr.
	They should be changed to stderr!!!  (DVO 8/1/89) */
	vfprintf (ofp, fmt, args);
	fprintf (ofp, "\n");
    }				       /* if */
    va_end (args);

    /* Should this stop here ? */
    /*if ((!tr_sp -> defeat_brkpt_pause) && (suspend || tr_sp -> tr_dbg_flags[TR_DBG_PROC] & BIT_1)) */
 if ((!tr_sp -> defeat_brkpt_pause) && (suspend || ev_sid_ptr -> data[TR_DBG_PROC].DebugFlags & BIT_1))
{
/* HELP - the followinig line use stdout because the TADPOLE doesn't yet support stderr.
	It should be changed to stderr!!!  (DVO 8/1/89) */
	fprintf (ofp, "\nPaused at line %d of %s: Hit RETURN to continue.\n", lineno, EV_NS(srcfile));
	(void) getchar ();
    }

    return TRUE;		       /* Always return true (required by the TR_DEBUGx macros -
				          see primitives.h) */

}				       /* tr_debg_proc */

#ifndef DEBUG_LOG_DEPTH
#define DEBUG_LOG_DEPTH 256
#endif

int tr_debug_log_line[DEBUG_LOG_DEPTH];
const char *tr_debug_log_file[DEBUG_LOG_DEPTH];

/* tr_debug_count is the index into tr_debug_log_xxx[] - tr_debug_count starts at 0 and is incremented
	after assignment into the array (i.e. it is the index of the next slot to be written) */

//#ifdef ENVISION_TC
/*-------------------------------------------
	tr_dump_debug_log
  -------------------------------------------*/
int
tr_dump_debug_log (FILE *fid)
{
    int count = tr_debug_count > DEBUG_LOG_DEPTH ? DEBUG_LOG_DEPTH : tr_debug_count; /* Number
			of log records yet to be written */
    int loop_count = 0;			/* how log records have been written */

    fprintf (fid, "TR_DEBUG trace back dump of %s:\n", EV_NS(tr_program_name));
    while (count > 0) {
	fprintf (fid, "%7d: %5d %s\n",
		 tr_debug_count - loop_count -1,
		 tr_debug_log_line[(tr_debug_count - loop_count - 1) & (DEBUG_LOG_DEPTH - 1)],
		 EV_NS(tr_debug_log_file[(tr_debug_count - loop_count - 1) & (DEBUG_LOG_DEPTH - 1)]));
	count--;
	loop_count++;
    }				       /* while count */
    return loop_count;
}				       /* tr_debug_dump_log() */

/*-------------------------------------------
	tr_dump_debug_log
  -------------------------------------------*/
int
tr_dump_debug_log (const char* filename)
{
    FILE *fid;
    if ((fid = fopen (filename, "a")) == NULL)
	return -1;

    return tr_dump_debug_log( fid );
}				       /* tr_debug_dump_log() */

/*-------------------------------------------
	tr_dump_debug_log
  -------------------------------------------*/
int
tr_dump_debug_log ()
{
    return tr_dump_debug_log(stdout);
}				       /* tr_debug_dump_log() */
//#endif
