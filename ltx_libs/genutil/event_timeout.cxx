/*****************************************************************************************

Copyright (C) LTX Corp. 1999-2008 ALL RIGHTS RESERVED

Module : event_timeout.cxx
Purpose: Implements timer classes and time representation conversion utilities.

Tabs   : 4 places.

History:
	1999.08.31 - Michael Holman
		-Original
	2001.06.25 - Michael Holman
		-Added functions to ms_timer to make it useful for seconds (double) and micro
		 seconds. Also improved code.
	2005.01.04 - Michael Holman
		-Modify for new C++ headers.
		-Move cerrno (errno.h), fcntrl.h to cxx from hxx.
		-Change "boolean" to "bool". Redundant conditionals may remain.
		-Add usec_to_timeval(), usec_to_timespec(), nsec_to_timespec().
		-Add timeval_to_sec(), timeval_to_msec(), timeval_to_usec().
		-Add timespec_to_sec(), timespec_to_msec(), timespec_to_usec(), timespec_to_nsec().
		-Change routines in both event_timeout and ms_timer classes to use the sec_to_timeval
		 & timeval_to_sec conversion routines.
		-Add some debug messages to event_timeout functions and specify class/func name in
		 debug messages. Change LOGENTRY to DBG_FUNC.
	2005.05.09 - Michael Holman
		-Rename ms_timer to interval_timer and derive ms_timer, us_timer and s_timer from it.
		-Add timeval_diff.
		-Modify interval_timer::diff to use timeval_diff.
		-Change debug statements for tv_sec and tv_usec to be debug-verbose only.
	2005.11.18 - Michael Holman
		-Add time_stamp.
	2007.01.06 - Michael Holman
		-Add time_stamp taking struct timeval
	2008.06.10 - Michael Holman
		-Fixed timeval_diff (wasn't handling rollovers on usec)
		-Add timespec_diff
	2008.07.21 - Michael Holman
		-Add sched_yield to do_nanosleep loop
		-Most DBG_FUNC messages in event_timeout changed to DBGV_FUNC (requires -DDEBUG_VERBOSE)

*****************************************************************************************/


#include "event_timeout.hxx"
#include <cmath>		// for floor
#include <cerrno> 		// for error codes
#include <unistd.h>		// for file open(), close() etc.
#include <fcntl.h>		// for file ops (e.g. F_GETFL, F_SETFL, fcntl, O_NONBLOCK)
#include <sys/time.h>	// gettimeofday
#include <cstring> 		// for memset
#include <debug_goodies.hxx>
#	include <limits.h>  // climits fails to compile under SC6.2
 #include <sched.h>     // sched_yield
#ifndef STD_STREAMS_INCLUDED
#	include <iomanip>
#endif

#include <cstdio>
#include <cstdlib>
#include <sys/ioctl.h>


using namespace std;


const size_t DATETIME_BUF_SIZE = 256;



// routines to convert time intervals to timeval struct (sec, usec)
struct timeval sec_to_timeval(double sec)
{
	struct timeval tv;
	if (sec > 0)
	{	double whole_secs = floor(sec);
		tv.tv_sec  = static_cast<time_t>(whole_secs);
		tv.tv_usec = static_cast<long>((sec - whole_secs)* +MILLION);
	}
	else
	{	tv.tv_sec  = 0;
		tv.tv_usec = 0;
	}
	return tv;
}

struct timeval  msec_to_timeval(signed int msec)
{
	struct timeval tv;
	if (msec > 0)
	{	ldiv_t rslt = ldiv(msec, THOUSAND); // msec to sec
		tv.tv_sec  = rslt.quot;
		tv.tv_usec = rslt.rem * THOUSAND; // msec to usec
	}
	else
	{	tv.tv_sec  = 0;
		tv.tv_usec = 0;
	}
	return tv;
}


struct timeval  usec_to_timeval(signed int usec)
{
	struct timeval tv;
	if (usec > 0)
	{	ldiv_t rslt = ldiv(usec, MILLION); // usec to sec
		tv.tv_sec  = rslt.quot;
		tv.tv_usec = rslt.rem; // usec
	}
	else
	{	tv.tv_sec  = 0;
		tv.tv_usec = 0;
	}
	return tv;
}



// difference between specified timeval times
struct timeval timeval_diff(const struct timeval& after, const struct timeval& before)
{
	struct timeval tdiff;
	tdiff.tv_sec = after.tv_sec - before.tv_sec;
	if (after.tv_usec < before.tv_usec)
	{	tdiff.tv_sec -= 1;
		tdiff.tv_usec = 1000000 + after.tv_usec - before.tv_usec;
	}
	else
	{	tdiff.tv_usec = after.tv_usec - before.tv_usec;
	}
	return tdiff;
}


// routines to convert time intervals to timespec struct (sec, nsec)

struct timespec sec_to_timespec(double sec)
{
	struct timespec ts;
	if (sec > 0)
	{	double whole_secs = floor(sec);
		ts.tv_sec  = static_cast<time_t>(whole_secs);
		ts.tv_nsec = static_cast<long>((sec - whole_secs)* +BILLION);
	}
	else
	{	ts.tv_sec  = 0;
		ts.tv_nsec = 0;
	}
	return ts;
}


// routines to convert timeval to time intervals
// no checks are made for overflows (possible in routines w/ integer return values)

double timeval_to_sec(const struct timeval& tv)
{
	return static_cast<double>(tv.tv_sec) + static_cast<double>(tv.tv_usec)*1E-6;
}

signed int timeval_to_msec(const struct timeval& tv)
{
	return implicit_cast<signed int>(tv.tv_sec)*THOUSAND + implicit_cast<signed int>(tv.tv_usec)/THOUSAND;
}


/*****************************************************************************
* *** interval_timer class ***
*
*  DESCRIPTION:
*	Implements non-callback timers (elapsed or timeout).
*	Times are available and the timer can be set in s(double), ms, & us.
*****************************************************************************/
void interval_timer::set_s(double secs)
{
	DBGV_FUNC1("interval_timer::set_s", secs);
	if (secs <= 0) { return; }
	tvTimer = sec_to_timeval(secs);
	DBGV_VAL(tvTimer.tv_sec);
	DBGV_VAL(tvTimer.tv_usec);
}

void interval_timer::set_ms(signed int millisecs)
{
	DBGV_FUNC1("interval_timer::set_ms", millisecs);
	if (millisecs <= 0) { return; }
	tvTimer = msec_to_timeval(millisecs);
	DBGV_VAL(tvTimer.tv_sec);
	DBGV_VAL(tvTimer.tv_usec);
}

void interval_timer::set_us(signed int microsecs)
{
	DBGV_FUNC1("interval_timer::set_us", microsecs);
	if (microsecs <= 0) { return; }
	tvTimer = usec_to_timeval(microsecs);
	DBGV_VAL(tvTimer.tv_sec);
	DBGV_VAL(tvTimer.tv_usec);
}

double interval_timer::elapsed_s() const// sec since start
{
	struct timeval tvNow;
	struct timeval tvDiff = diff(&tvNow, tvStart);
	return timeval_to_sec(tvDiff);
}

signed int interval_timer::elapsed_ms() const // msec since start
{
	struct timeval tvNow;
	struct timeval tvDiff = diff(&tvNow, tvStart);
	return timeval_to_msec(tvDiff);
}

bool interval_timer::is_done() const	// timer finished?
{
	struct timeval tvNow;
	struct timeval tvElap = diff(&tvNow, tvStart);
	if (tvElap.tv_sec > tvTimer.tv_sec || (tvElap.tv_sec == tvTimer.tv_sec && tvElap.tv_usec >= tvTimer.tv_usec))
	{	return true;
	}
	return false;
}

struct timeval interval_timer::diff(struct timeval* ptvNow, struct timeval tvRef) const // difference since specified time
{
	gettimeofday(ptvNow, 0);
	return timeval_diff(*ptvNow, tvRef);
}

void interval_timer::start()
{
	gettimeofday(&tvStart, 0);
	tvSplit = tvStart;
}



/*****************************************************************************
* *** do_nanosleep ***
*
*  DESCRIPTION:
*	Helper function for using nanosleep.
*****************************************************************************/
void do_nanosleep(timespec sleeptime)
{
	if (sleeptime.tv_sec == 0 && sleeptime.tv_nsec < MIN_EFFECTIVE_SLEEP_TIME_NS)
	{	interval_timer timer;
		timer.start_us(sleeptime.tv_nsec/THOUSAND);
		while (!timer.done()) { sched_yield(); }
		return;
	}
#ifdef NO_NANOSLEEP
	unsigned sec = static_cast<unsigned>(sleeptime.tv_sec);
	if (sleeptime.tv_nsec > BILLION/2) { sec += 1; }
	sleep(sec ? sec : 1);
#else
	for (;;)
	{	if (nanosleep(&sleeptime, &sleeptime) == 0) { break; }
		ASSERT(errno == EINTR);
	}
#endif
}



/*****************************************************************************
* *** s_sleep ***
*
*  DESCRIPTION:
*	Sleeps for secs seconds including the fractional part (resolution in nanoseconds).
*****************************************************************************/
void s_sleep(double secs)
{
	if (secs <= 0) { return; }

	do_nanosleep(sec_to_timespec(secs));
}



/*****************************************************************************
* *** xs_sleep ***
*
*  DESCRIPTION:
*	Sleeps for <prefix>seconds. Sleep time is divided by sec_denom to produce
*	seconds; the remainder is multiplied by nano_mul to produce nanoseconds.
*****************************************************************************/
void xs_sleep(signed int xsecs, signed int sec_denom, signed int nano_mul)
{
	if (xsecs <= 0) { return; }

	ldiv_t rslt = ldiv(xsecs, sec_denom);
	timespec sleeptime;
	sleeptime.tv_sec = static_cast<time_t>(rslt.quot);
	sleeptime.tv_nsec = rslt.rem * nano_mul;
	do_nanosleep(sleeptime);
}






