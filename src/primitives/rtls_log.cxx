/***************************************************************************
    Copyright (C) Trillium A Division of LTX 1988. All rights reserved.

    Primitives: RTLS transaction log (collection of several routines)

    Created: Don Organ, November 2, 1988

    Purpose: Efficiently record a history of RTLS transactions. (RTLS
            is Run Time Language Support), Transactions are the
            inputs to these routines (i.e. the procedure
            parameters) and the outputs (specifically the
            interaction with the hardware). This log is intended
            for Trillium's internal debug and analysis usage.
            The log is a memory resident LIFO list of fixed size.
            Transactions that are pushed out the bottom of the LIFO
            (by subsequent transactions) are lost forever from
            the LIFO. Optionally, a file log may also be created.
            The file may be of unlimited size, but the file
            the implementation requires a large throughput penalty.

    Usage & Example: The initialization routine must be called once,
            before any of the other routines are called. It is
            intended that each of the RTLS routines call
            rtls_identify() immediately upon entrance to the RTLS.
            Parameters to rtls_identify() include a call_back procedure,
            and a arbitrary number of untyped parameters. The call_back
            routine is supplied by the caller and format the
            passed parameters into an ASCII string (normally the
            callback routine consists primarily of a sprintf() call).

            This call_back technique is used for efficiency reasons:
                Rtls_identify is intended to be called at the
                beginning of every RTLS routine, and therefore,
                it must be very run-time efficient. The ASCII
                formatting is an inherently slow operation (~0.5ms)
                and is therefore to expensive to be performed in
                every RTLS routine. With the call_back technique,
                all of the parameters to the call_back routine
                are stored in the LIFO (unformatted), and the
                formatting routine is called_back only when
                necessary (i.e. when requested by the user, and
                therefore needs to operate only at user interface
                speeds).

            // An arbitrary RTLS routine
            static call_back(x,y,z)         // arbitrary parameters that
            int x; char *y; float z;        // match those of the RTLS below
            {
                static char buf[200];
                sprintf(buf,"rtls_routine(%d,%s,%sV)",
                        x,EV_NS(y),EV_NS(feng(z,0)) );
                return(buf);
            }
            rtls_routine(x,y,z,file,line)   // the RTLS routine
            int x; char *y; float z;
            char *file;
            int line;
            {
                long log_id;

                log_id = rtls_identify(RTLS_ID,    // enumeration for this routine
                        file,line,
                        call_back,    // pass the call_back routine
                        x,y,z);        // the parameter for the call_back routine

            // normal rtls stuff
                RTLS_RETURN(0);
            }    // end of the RTLS file


            // The system initialization should contain a call like:
            rtls_log_init(100, "/tmp/rtls"); // create a LIFO 100 long
                             // and create & open log file.


            During normal execution, all transactions with the rtls_routine
            will be recorded in the log, and via the user interface, the user
            may examine this log at any time to aid debugging and analysis.


    Performance: All measurements on a Sun4/110 using a remote server.
        Log to buffer, but not to disk: approximately 50uS per
            rtls_identify() and RTLS_RETURN() pair.
        Log to disk (includes log to buffer and formatting):
            approximately 1.2ms per pair. (includes the sprintf()
            overhead of approximately 500us). Experiments with
            larger disk buffers (using setbuf()) did not measurably
            increase throughput.

    Bugs:    None known.

    Limitations & Side effects:
        The log contains all of the parameters to rtls_identify(), which may
        be passed to the call_back routine. If a parameter is a pointer
        (as is the case for strings), and the contents of the memory pointed
        to is changed after rtls_identify(), but before the call_back (i.e.
        format_log_rec() or rtls_log() are called), then the call_back routine
        won't generate the expected results. To avoid this, these pointer
        parameters should point to static memory (i.e. not allocated on the
        stack) that will not change (i.e. strings seen by the compiler).
	Do not pass pointers to automatic variables.

    Coding and Maintenance Information:
        This file contains a collection of routines which must work together,
        sharing a common data structure. By implementation, data encapsulation
        is provided (no routine external to this file may access this data -
        at least not without "cheating" the C compiler or linker). By keeping
        all of these routines in the same source file, and be declaring the
        data structures as "static", no external entry point to the data is
        generated by the compiler.

	Rtls_identify is the routine used to enter data into this internal
	data-base, there are several routines which may access this data.

	The design of this parameter logging is not fully supported by ANSI
	(or K&R) C. Rtls_identify accepts a variable number of arbitrary
	typed parameters. These are to be saved in the log data structure and
	(possibly) latter sent to a call_back formatting routine (which was also
	identified as an Rtls_identify parameter). Effectively, what is desired
	is the re-passing of the parameters passed to rtls_identify to the
	formatting routine, without determining their number or type.
	Unfortunately, the ability to do this is not directly supported in C.
	The technique used here is a kluge, and may not be portable. Here, it
	is assumed that all procedural parameters are passed on the stack, and
	that they are passed in the order they are declared (i.e. either left
	to right or right to left; not biggest to smallest, etc.). Rtls_identify
	reads this stack by expecting a number of long parameters, rtls_identify
	simply copies these long parameters directly into a data
	structure, where they may be latter copied back as procedural parameters
	to the formatting routine. The actual parameters will, most likely,
	not line up directly with these longs (i.e. possibly two int parameters
	will be stored in one long, or possibly a single parameter may be split
	across two longs). However, it is expected that when these longs are
	passed to the formatting routine, they will re-create the original
	stack format, so that it is in the format expected by the formatting
	routine.

    Needed Enhancements:
            - add break point check capability to rtls_identify()
            - testing is inadequate - need to be testing the formatting.

    History:
        dvo 11/02/88 First coding.
	DVO 3/3/89	Added tr_entry_cnt to rtls_identify and to
			direct_log. Changed first parameter of tr_direct_log
			to statement_type;
        Neela 9/16/93 Modified to build under C++ -Neela

 ***************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <primitives.h>





/*-------------------------------------------
	Global Data
  -------------------------------------------*/

#define STRING_LNGTH PATH_MAX	/* use the PATH_MAX_  from </limits.h> */
#define LONG_STRING_LNGTH PATH_MAX	/* use the PATH_MAX_  from </limits.h> */
#define LOG_REV 0
#define NULL_STRING ""

struct log_struct {
    int magic_num, revision;	       /* to validate the data structure */
    statement_id statement_type;
    const char *filename;		       /* filename that called the RTLS routine */
    int lineno;			       /* location in the file that called the RTLS routine */
    signed int timestamp;		       /* HELP - not yet used */
    signed int p1, p2, p3, p4, p5,	       /* variable-arg parameters to the above routine */
     p6, p7, p8, p9, p10, p11, p12, p13, p14, p15;
    signed int sequence_no;		       /* record the transaction count (starting when the program
				          began) */
    int nest;			       /* nesting level of the RTLS routine */
};


static struct log_struct *log = NULL;  /* pointer to the array (used as circular buffer) containing
				          the log */
static int log_size = 0;	       /* how big (number of log_structs) is this log */
static FILE *log_fid;		       /* The log file (or NULL if the file is not open) */
static char log_file[STRING_LNGTH] = "";	/* save the name of the log file */
static int nest_level = 0;		       /* recursive level of RTLS routines (bumped on
				          rtls_identify(), decremented on RTLS_RETURN()) */
static int log_rec = 0;		       /* index into the array (points to the next struct to be
				          written to) */
static signed int rec_count = 0;	       /* total number of entries in the circular buffer (some may
				          have been overwritten by wrap-around) */






#include <stdarg.h>
/*-------------------------------------------
	rtls_direct_log()
  -------------------------------------------*/
 /* Enter information directly into the log file. Do not enter into the circular buffer (LIFO) and
    don't do any call back. Intended for messages sub-ordinate to the RTLS routines. */
void
rtls_direct_log (statement_id statement_type, const char *fmt/* printf style format string */, ... )
{
    va_list args;

    /*tr_sp -> tr_entry_cnt[statement_type]++; */	/* bump entry count */

    ev_sid_ptr -> data[statement_type].EntryCount++;    /* bump entry count */

#if !defined(TPA)
    /* write to log file if open */
    if (log_fid != NULL) {
	va_start ( args, fmt );
	vfprintf (log_fid, fmt, args );
	fprintf (log_fid, "\n");
	va_end( args );
    }				       /* if log_fid */
#endif

    /* write to standard output if selected */
    if (TRACE_CHK (statement_type)) {
	va_start ( args, fmt );
	vfprintf (stdout,fmt, args );
	fprintf (stdout,"\n");
	va_end( args );
    }				       /* if TRACE_CHK */

}				       /* rtls_direct_log */


