/*
 *   This source file is the property of LTX Corporation.
 *             Copyright 1986, LTX Corporation
 */
/*
 * tc_delay.c   --  routines to handle TC delaying without timer support
 *
 *  This file contains the routines needed to allow the TC to performed limited
 *  amounts of timing, for delays and timeouts, without the need to use a timer
 *  which may be in use by a Cadence program running at the time.  The code
 *  provides for calibration to account for differences between board and
 *  processor speeds.
 * 
 *                  Note that timer support is required to calibrate the delay
 *                  routines at boot time.
 */
/*
 *  Revision History:
 *  
 *  02-07-92    FLB     Added new routine tc_polled_wait to replace tc_polling_wait
 *                          which is inaccurate due to both overhead and variable
 *                          access times of the various types of hardware being polled.
 *  09-23-91    FLB     Converted code to be ANSI compliant.
 *  05-07-90    FLB     Fixed bug in tc_polling_wait to set timeout = 0 where
 *                          appropriate to eliminate the wait from being infinite.
 *  04-16-90    FLB     Added routine tc_us_delay because there seem to be a large
 *                          number of locations where only a few microseconds need to
 *                          be wasted.  It this turns out to be less that 1 loop,
 *                          then a single loop will be considered to be 1 uS.
 *                          This caused the need for new objects loops_per_us,
 *                          max_us_loops and us_call_overhead.
 *  03-05-90    FLB     Created file to provide support functionality which has been 
 *                          needed for a long time.
 */
#include <stdio.h>
#include <time.h>

#include "include/tc_delay.ph"
#include "include/tc_timer_lib.ph"

//#define DEBUG_TC_DELAY

#ifdef LINUX_TARGET
#include <sys/time.h>
typedef unsigned long long hrtime_t;
extern hrtime_t gethrtime();
extern hrtime_t linux_gethrtime(); 

#endif    

extern hrtime_t wt_timer_endTime;

static LWORD loops_per_sec     = 834000;
static LWORD max_sec_delay     = 2500;
static LWORD loops_per_ms      = 834;
static LWORD max_ms_delay      = 2500000;
        LWORD us_call_overhead  = 1;


extern BOOL using_sim;


/*-h-*/
//this function calculate for a given delay, how many 'for' or 'while' busy loops
//the code can execute. Note this is only useful in some code where tc is waiting
//for tm status, but the tm may be hang so it needs to timeout mechanism, it calcualte
//how many loops to wait for a given timeout and if the loop reaches the limit, declare
//it as timeout.
//Note:
//  This loop number is most probably not correct at all, because the time delay completely
//  depends on what is checked for the loop condition, here in the function nothing is done
//  except 'i--', i.e. decrease an integer number; in the code where this is used, the loop
//  condition may be more complicated and takes much more time (e.g. 'while (!TM_STATUS(tm))')
//  The only thing we are sure is that the loop will be large enough and the timeout is still
//  bounded (probably bigger than what's specified because i-- is probably the fastest operation).
//
//  This function can not be optimized, otherwise the for loop will be optimized and loops_per_sec
//  will be too big (over limit) - yux 11/05/2003
static VOID tc_cal_delay 
    (
    FAST LWORD   delay,          /* number of units to delay */
         LWORD   loops_per_unit, /* number of loops per unit delay */
         LWORD   max_delay       /* maximum number of units in a single loop delay */
    )
/*
 * This routine implements the calibrated delay scheme based upon some calibrated
 * unit of delay.  It is used by internal routines to accomplish the three types of
 * delays.
 */
    {
    FAST LWORD  i;
    FAST LWORD  lcnt;

    while (delay > 0)
        {
        if (delay > max_delay)
            {
            lcnt    = max_delay * loops_per_unit;
            delay  -= max_delay;
            }
        else
            {
            lcnt    = delay * loops_per_unit;
            delay   = 0;
            }
        for (i=lcnt; i; i--)
            ;
        }
    }
/*-h-*/

VOID tc_us_delay 
    (
    LWORD   us      /* number of microseconds to delay */
    )
/*
 * This routine can be used by the TC at any time to delay a number of microseconds
 * while waiting for something to happen.  On slower boards, the actual delay may
 * be as much as 30% longer than that requested due to the poor granularity 
 * provided by looping speed.
 */
    {
    LCOUNT	ns = (LWORD)( us * 1000.0 );
    if ( us < 100000 )
        {
#ifndef LINUX_TARGET
        hrtime_t	tStart = gethrtime();
        hrtime_t	tEnd = tStart + ns;

        while ( gethrtime() < tEnd )
            ;
#else      
        hrtime_t start, end;  

        start = linux_gethrtime();    
        end =  start+us ;  
    
        while ( linux_gethrtime() < end )
            ;

#endif
        }
    else
        {
        struct 	timespec delay;

        delay.tv_sec  = us / 1000000;
        delay.tv_nsec = ( us % 1000000 ) * 1000;

        nanosleep( &delay, NULL );
        }
    }

/*-h-*/
//this function is used to calibrate how many loops it will take for tc to make
//a 1 second delay, it's only used to implement a limited busy loop (while waiting
//for tm status)
VOID cal_tc_delays ( VOID )
    {
    FLOAT   act_delay; //how long the actual delay is
    FLOAT   overhead; //call overhead of start/stop timer
    FLOAT   call_overhead;
    FLOAT   lps;

#ifdef DEBUG_TC_DELAY
    pr (P_LOG,"> cal_tc_delay...\n");
#endif

    start_timer(0.0);
    overhead = stop_timer();	/* overhead for timer calls in secs  */

    call_overhead = 1e-6; //hard code value

    start_timer(0.0);
    tc_cal_delay(1, loops_per_sec, max_sec_delay);  /* 1 second delay attempt */
    act_delay  = stop_timer();
    act_delay -= (overhead + call_overhead); //get the actual delayed time

    lps = loops_per_sec / act_delay; //get the calculated actual loops per second

    //loops_per_sec is LWORD, has to be bounded
    if (lps > (0x7FFFFFFF*1.0 - 1.0)) //this is to make loops_per_sec maximum 0x7FFFFFFF
        lps = 0x7FFFFFFF*1.0 - 1.0;
        
    loops_per_sec    = 1 + (LWORD)(lps); //this will make it maximum 0x7FFFFFFF so max_sec_delay is at least 1
    loops_per_ms     = 1 + (LWORD)(lps/1000);
    us_call_overhead = 1; //0 + (LWORD)(call_overhead * 1000000.0);
    
    max_sec_delay = 0x7FFFFFFF / loops_per_sec;
    max_ms_delay  = 0x7FFFFFFF / loops_per_ms;

#ifdef DEBUG_TC_DELAY
    pr (P_LOG,"> cal_tc_delay: overhead %9.6e, call_overhead %9.6e, act_delay %9.6e\n",
                            overhead, call_overhead, act_delay);
    pr (P_LOG,"                lps %u, lps_ms %u\n", 
                            loops_per_sec, loops_per_ms);
    pr (P_LOG,"                max_sec %u, max_ms %u, us_call_ovhd %u\n",
                            max_sec_delay, max_ms_delay, us_call_overhead);
#endif
    }




