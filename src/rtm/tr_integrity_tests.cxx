/***************************************************************************

	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	tr_integrity_tests - perform checks to verify the software is
		internally consistent.

	Created: Don Organ, March 15, 1989

	Bugs:	None known.

	Limitations & Side effects:

	Coding and Maintenance Information:

	History:

 ***************************************************************************/
#include <stdio.h>
#include "integrity_tests.h"


/*-------------------------------------------
	Global Data
  -------------------------------------------*/

/*-------------------------------------------
	tr_integrity_tests()
  -------------------------------------------*/
int
tr_integrity_tests ()
{
    int tests_that_fail = 0;
    return (tests_that_fail);

}				       /* tr_integrity_tests */


#ifdef TEST
/*************************************************
		Self Tests
 *************************************************/
#include <sys/types.h>
#include <time.h>

/*-------------------------------------------
	Global Data
  -------------------------------------------*/
#define MAX_FAILS 20		       /* stop diagnostics if this many errors have been found */
int verbose;			       /* flag, when set show results of all tests (not just
				          failures) */
int fail_count;			       /* number of failures that have been detected */
int tested;			       /* number of tests that have been performed */
char prog_name[80];		       /* buffer to hold name this program was invoked as */


#define TEST_FIFO_SIZE 200
#define BLOCK_SIZE 20
#define ASSERT(a) {tested++;if(!(a)){fail_count++;if(fail_count<MAX_FAILS){ \
	fprintf(stderr,"Test %d failed [fail#%d](%s,%d)\n", tested,fail_count,EV_NS(__FILE__),__LINE__); \
	}}}
/*-------------------------------------------
	main()
  -------------------------------------------*/
/* Controls the testing, prints summary message. */
main (argc, argv)
    int argc;
    char *argv[];

{
    char hostname[80];
    time_t clock;
    float average;
    statement_id id;
    magic_number magic;

    /* Generate a header message, identifying everything that should be logged. */
    gethostname (hostname, sizeof (hostname));
    if (hostname == NULL)
	strcpy (hostname, "NULL");
    clock = time ((time_t *) 0);
    char tb[32];
    fprintf (stderr,
	     "\nProgram: %s, Source: %s, Host: %s, Run-time: %s\n", 
	     EV_NS(argv[0]), EV_NS(__FILE__), EV_NS(hostname), EV_NS(ctime_r (&clock, tb)));


/* HELP - how do I test this? */

    /* Print out summary (to standard output) */
    if (fail_count)
	printf ("FAILED: %s %s: Failed %d of %d tests.\n",
		EV_NS(prog_name), EV_NS(__FILE__), fail_count, tested);
    else
	printf ("\t %s %s: Passed %d tests.\n",
		EV_NS(prog_name), EV_NS(__FILE__), tested);

    return (fail_count);
}				       /* main */

#endif				       /* TEST */
