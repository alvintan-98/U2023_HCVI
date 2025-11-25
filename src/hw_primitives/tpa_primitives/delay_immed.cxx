/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Primitive: delay_immediate

	Created: Don Organ, March 14, 1989

	Purpose: Suspend the calling program for a precise amount of time.

	Example:
		delay_immediate( 25e-6 );

	Bugs:	Not Complete! This is routine has not yet been
		implemented.

        History: 09/16/93 Modified to build under C++ -Neela

 ***************************************************************************/








#ifdef TEST
/*************************************************
		Self Tests
 *************************************************/
#include <stdio.h>
#include <sys/types.h>
#include <time.h>

/*-------------------------------------------
	Global Data
  -------------------------------------------*/
#define TIME_SAMPLES 100000	       /* # of times to average the time measurement */



 /* Use ASSERT like the assert() macro (in ANSI C). Differences are: 1) ASSERT doesn't abort program when a failure is found. 2)
    ASSERT keeps track of number of times invoked (tested) and the number of failures found. */
int tested;			       /* number of tests that have been performed */
int fail_count;			       /* number of failures that have been detected */

#define MAX_FAILS 20		       /* stop diagnostics if this many errors have been found */
#define ASSERT(a) {tested++;if(!(a)){fail_count++;if(fail_count<MAX_FAILS){ \
	fprintf(stderr,"Test %d failed [fail#%d](%s,%d)\n", tested,fail_count,EV_NS(__FILE__),__LINE__); \
	}}}

/*-------------------------------------------
	testit()
  -------------------------------------------*/
void testit( char *file, int line, float delay, float min_limit, float max_limit, int verbose )
{
	int loop;
	time_t start, stop;
	float average;

	float required_resolution = (max_limit - min_limit) / 8.0 /* 8 is arbitrary */;
	int num_loops = (int) 1/required_resolution;


	start = time ((time_t *) 0);
	for (loop = 0; loop < num_loops/5; loop++) {
		delay_immediate( delay );
		delay_immediate( delay );
		delay_immediate( delay );
		delay_immediate( delay );
		delay_immediate( delay );
	}			       /* for loop */
	stop = time ((time_t *) 0);
	average = (float) (stop - start) / (float) num_loops;
	ASSERT( average >= min_limit );
	ASSERT( average <= max_limit );
	if ( verbose )
		printf("Measured delay_immediate(%sS)=%sS, min_limit=%sS, max_limit=%sS (used %d loops to get %sS resolution).\n", 
			EV_NS(feng(delay,3)), EV_NS(feng(average,3)), EV_NS(feng(min_limit,3)), EV_NS(feng(max_limit,3)), num_loops, EV_NS(feng(required_resolution,3) ));
} /* testit() */

/*-------------------------------------------
	tr_main()
  -------------------------------------------*/
/* Controls the testing, prints summary message. */
tr_main (int argc,char *argv[])

{
    char hostname[80];
    time_t clock;
    int ii;
    int trace_flag = 0;

    /* Generate a header message, identifying everything that should be logged. */
    gethostname (hostname, sizeof (hostname));
    if (hostname == NULL)
	strcpy (hostname, "NULL");

    char tb[32];
    clock = time ((time_t *) 0);
    fprintf (stderr,
	     "\nProgram: %s, Source: %s, Host: %s, Run-time: %s\n", 
	     EV_NS(argv[0]), EV_NS(__FILE__), EV_NS(hostname), EV_NS(ctime_r (&clock, tb)));

    for ( ii=1; ii<argc; ii++ )
	if ( argv[ii][0] == '-' )
	    switch ( argv[ii][1] ) {
		case 't':
		case 'T':
			trace_flag = 1;
			break;
		} /* switch */


    /* The small delays are not accurate with this implementation
    testit( __FILE__, __LINE__,	1e-6,	0.8e-6,	1.2e-6,	trace_flag );
    testit( __FILE__, __LINE__,	5e-6,	3e-6,	7e-6,	trace_flag );
    testit( __FILE__, __LINE__,	10e-6,	8e-6,	12e-6,	trace_flag );
    */
    testit( __FILE__, __LINE__,	20e-6,	16e-6,	24e-6,	trace_flag );
    testit( __FILE__, __LINE__,	50e-6,	40e-6,	60e-6,	trace_flag );
    testit( __FILE__, __LINE__,	100e-6,	80e-6,	120e-6,	trace_flag );
    testit( __FILE__, __LINE__,	1e-3,	0.8e-3,	1.2e-3,	trace_flag );
    testit( __FILE__, __LINE__,	10e-3,	8e-3,	12e-3,	trace_flag );


    /* Print out summary (to standard output) */
    if (fail_count) printf ("FAILED: %s %s: Failed %d of %d tests.\n", EV_NS(argv[0]), EV_NS(__FILE__), fail_count, tested);
		else printf ("\t %s %s: Passed %d tests.\n", EV_NS(argv[0]), EV_NS(__FILE__), tested);

    return (fail_count);
}				       /* main */

#endif				       /* TEST */

