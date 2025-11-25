/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: tr_fail_assert() - called from within the tr_assert macro.

	Created: Ivy Chow - July 19, 1989

	Purpose: Cleaning terminates a test program, after giving an assertion
		failed message. Communicates with RTM. Should only be used
		by programs that are controlled by sur_main (those with
		tr_main).

	Example: Called from within tr_assert().
		tr_assert is documented in the primitives.h file.

	Bugs:

	Coding and Maintenance Information:

        History: Modified to build under C++  09/16/93 -Neela

 ***************************************************************************/

#include <stdio.h>
#include <string.h>
#include <tr_sw_test.h>
//#if defined(PHASE_TPA)
//#include <tr_error_handler_c.h>
//#else
//#endif

void evDumpPacketList(char *output = NULL);

#include <rtm.hxx>
extern int ev_i_am_evtc;
extern int ev_i_am_evrt;
extern int ev_i_am_utlrt;

#include <stdarg.h>
/*-------------------------------------------
	ev_assert_fail() (ANSI C Version)
  -------------------------------------------*/

void
ev_assert_fail (const char *file, int line, int fatal, const char *fmt, ...)
{
    char buffer[0x8000];
    buffer[0] = '\0';
    va_list args;

    va_start (args, fmt);

    /* File definition do not match the temp.io_* in the MRI compiler */
    if (strlen(fmt) > sizeof(buffer)) {
	sprintf(&(buffer[0]),"Error message of %zd [%.100s] will not fit into buffer of %lu\n", 
		strlen(fmt), EV_NS(fmt), sizeof(buffer));
	fprintf(stderr,fmt,args);
    } else {
	    vsprintf (&(buffer[0]), fmt, args);
    }
    va_end (args);

    int result;
    if (tr_sw_test_program) {      /* Is this a part of a regression test? If so then don't
                                          die, but increment fail counter. */
            tr_sw_test_fail_assert ();
        }
    result =  fatal  ?
        tr_error_handler (ERR_FATAL, TRASSERT, TR, "EVASSERT", 0, file, line, buffer) :
        tr_error_handler (ERR_ADVISORY, TRASSERT, TR, "EVWARNING", 0, file, line, buffer);

    if ( result == -1 ) {
       fprintf (stderr, "%s failed, file %s, line %d: %s\n", 
                EV_NS(fatal ? "EV_ASSERT" : "EV_WARNING"), EV_NS(file), line, EV_NS(buffer));

       // non-ART programs on fatal errors should exit
       if( tr_sw_test_program == 0 ) {
	  if ( fatal ) {
             if (ev_i_am_evtc || ev_i_am_evrt || ev_i_am_utlrt)
		ev_RuntimeFault();
	     else
	        exit (1);
	  }
       }
    }
}                                      /* ev_assert_fail */




/*-------------------------------------------
	tr_fail_assert()
  -------------------------------------------*/
void
tr_fail_assert (const char* assertion, const char* file, int line)
{
	ev_assert_fail(file, line, TRUE, assertion);
}				       /* tr_fail_assert */

