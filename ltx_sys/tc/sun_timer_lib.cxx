/*
**   This source file is the property of LTX Corporation.
**             Copyright 1985-1994, LTX Corporation
**  
** sim_timer_lib.c -- contains the functions that setup the timers in simulator.
**
**
** Revision History:
**
**  08-05-02    son     Added snap_timer() (LTXun20699)
**  03-10-95    bkd     Modified start_timer() and stop_timer() to use times()
**                          system call to track real elapsed time, instead of
**                          cpu time, since this is more accurate and useful, and
**                          also becuase it mimics the hardware TC more closely.
**                      Added block_sig()/cond_unblock_sig() pair around ltx_wait()
**                          in sec_w, to prevent INTP_ABORT and INTP_HALT signals
**                          from interrupting system call and crashing TC.
**  06-10-94    bkd     Removed all OBSOLETE'd code.  Switched from using 
**                          apolloism-based long_cpu_time() to cpu_time(),
**                          switched time global to be LCOUNT to match cpu_time().
**  02-07-92    FLB     Added new timer interface routines, set_wt_tmr and clr_wt_tmr, 
**                          so that the wait timer can be started and then watched 
**                          while polling something else.
**                      Fixed clr_wt_tmr to match its prototype to resolve link error.
**  11-07-91    FLB     Added copyright text and changed from including <ltx_std.h>.
**                      Altered start_timer to accept FLOAT argument as expected
**                          by system prototype.
**                      Moved sec_w and min_w here from tc_bifs/waitfct.c
**                          so that the prototypes can be checked
**                          against the system wide expectations.
**                      Obsoleted routine min_w since the real TC doesn't have one
**                          the simulator should not need one.
*/

// NOTE: The file limits.h defines CLK_TCK on Apollo only if _INCLUDE_SYS5_SOURCE
// is defined.

#include <unistd.h>
#include <limits.h>
//#include <time.h>
#include <stdio.h>
#include <sys/time.h>
#include <sys/times.h>

#include "include/tc_timer_lib.ph"

#if defined(LINUX_TARGET)
extern "C" signed int _sysconf (int);
#endif

static	struct timespec startTime;
static struct tms proc_time;
static FLOAT     tc_last_timeDiff=0.0;

#ifdef LINUX_TARGET

extern double cpuSpeed;  
typedef unsigned long long hrtime_t;  
hrtime_t linux_gethrtime ()   /* Linux replacement for accurate timing intervals */
{
    unsigned long long result;
    asm ("rdtsc":"=A" (result));
    return (unsigned long long) (result / cpuSpeed);
};


hrtime_t gethrtime()   /* Linux replacement for general timng intervals */
    {
    timeval tv;
    gettimeofday(&tv, NULL);                
    return (unsigned long long)(((tv.tv_sec)*1e9+(tv.tv_usec*1000)) ); //start time conv to nsec
    };  
#endif    

static hrtime_t  wt_timer_currTime;
hrtime_t   wt_timer_endTime;
static hrtime_t  wt_timer_corrVal;

static hrtime_t  tc_start_time;
static hrtime_t  tc_timeout;
static BOOL      tc_timer_running=NO;

extern  LWORD us_call_overhead;

/*-h- VOID start_timer(FLOAT timeout) 
** 
**  start_timer() sets the start of a timer interval,
**  by storing the time value in start_time.
*/
VOID start_timer(FLOAT timeout)
    {
    tc_start_time=gethrtime();
    if(timeout >0.0)
        tc_timeout = (hrtime_t)(timeout * 1e9) + tc_start_time;
    else
        tc_timeout=0;
    tc_timer_running=YES;
    }
                                     

/*-h- FLOAT stop_timer(VOID)
** 
**  Stop_timer returns the elapsed time (in real-time seconds) 
**  since the last call to start timer. 
*/
FLOAT stop_timer(VOID)
    {
    tc_last_timeDiff = (FLOAT)( (gethrtime() - tc_start_time) * 1e-9);
    tc_timer_running=NO;
    return(tc_last_timeDiff);
    }

VOLATILE BOOL waiting = NO;
