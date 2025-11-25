
 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : event_timeout.cxx                
        VERSION NO.     : 1.7
        FILE CREATED    : 11/29/12 14:31:28
        PREVIOUS DELTA  : 03/08/12 10:46:45
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.event_timeout.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  event_timeout.cxx                ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     04/27/00    First SCCS release of Fusion stdprog ***/
/***        1.2     10/07/00    Last major release from LTX          ***/
/***  dvo   1.3     02/19/04    Pulled event_timeout code from dir   ***/
/***                            /test1/holman/c/lib/1.54 to get a    ***/
/***                            self-consistent, compilable copy     ***/
/***  dvo   1.4     05/04/06    Linux compile updates                ***/
/***  phb   1.5     10/05/11    Fix -Wall warnings                   ***/
/***  dvo   1.6     10/06/11    Accidental SCCS rev                  ***/
/***  dvo   1.7     03/08/12    Initialize tvTimer in constructor    ***/
/***                                                                 ***/
/***********************************************************************/


/*****************************************************************************************

  Copyright (C) LTX Corp. 1999-2001 ALL RIGHTS RESERVED

  Module : event_timeout.cxx
  Purpose: Implements timer classes.

  Tabs   : 4 places.

  History:
	1999.08.31 - Michael Holman
		-Original
	2001.06.25 - Michael Holman
		-Added functions to ms_timer to make it useful for seconds (double) and micro
		 seconds. Also improved code.

*****************************************************************************************/


#include "event_timeout.hxx"
#include <stropts.h>	// for ioctl codes
#include <math.h>		// for floor
#include <string.h>		// for memset



struct timeval sec_to_timeval(double sec)
{
	struct timeval tv;
	if (sec > 0)
	{	double whole_secs = floor(sec);
		tv.tv_sec  = static_cast<long>(whole_secs);
		tv.tv_usec = static_cast<long>((sec - whole_secs)*MILLION);
	}
	else
	{	tv.tv_sec  = 0;
		tv.tv_usec = 0;
	}
	return tv;
}

struct timespec sec_to_timespec(double sec)
{
	struct timespec ts;
	if (sec > 0)
	{	double whole_secs = floor(sec);
		ts.tv_sec  = static_cast<time_t>(whole_secs);
		ts.tv_nsec = static_cast<long>((sec - whole_secs)*BILLION);
	}
	else
	{	ts.tv_sec  = 0;
		ts.tv_nsec = 0;
	}
	return ts;
}

struct timeval  msec_to_timeval(long msec)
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

struct timespec msec_to_timespec(long msec)
{
	struct timespec ts;
	if (msec > 0)
	{	ldiv_t rslt = ldiv(msec, THOUSAND); // msec to sec
		ts.tv_sec  = rslt.quot;
		ts.tv_nsec = rslt.rem * MILLION; // msec to nsec
	}
	else
	{	ts.tv_sec  = 0;
		ts.tv_nsec = 0;
	}
	return ts;
}



/*****************************************************************************
* *** event_timeout::constructor/destructors ***
*****************************************************************************/
event_timeout::event_timeout()
{
	error = FALSE;
	_err_code = 0;
	ready_for_post = FALSE;
	time_ms = -1;	// by default block indefintely
	tv.tv_sec = 0;
	tv.tv_usec = 0;

	// create/set-up pipe
	if (pipe(fd) == 0)
	{	int flags = fcntl(fd[0], F_GETFL);
		if (flags >= 0)
		{	if (fcntl(fd[0], F_SETFL, flags | O_NONBLOCK) < 0)
			{	set_error(errno); DBG_MSG("Error setting pipe flags");
			}
		}
		else { set_error(errno); DBG_MSG("Error getting pipe flags"); }
	}
	else { set_error(errno); DBG_MSG("Error creating pipe"); }

	// init semaphore
#if defined(__USE_POSIX_SEM__) || defined(LINUX)
	int rval = sem_init(&event_sem, 0, 0);
#else
	int rval = sema_init(&event_sem, 0, USYNC_THREAD, NULL);
#endif
	if (rval < 0 && !is_error()) { set_error(errno); DBG_MSG("Error init'ing sem"); }

	VERIFY(!is_error());
}

event_timeout::~event_timeout()
{	close(fd[0]);
	close(fd[1]);
}


/*****************************************************************************
* *** event_timeout::allow_post ***
*
* DESCRIPTION:
*	Arm the post mechanism, allowing events to be posted. This MUST be called
*	prior to initiating the events that will cause the post function to be
*	called. Example order: allow_post(); <spawn posting thread>; wait();
*****************************************************************************/
void event_timeout::allow_post()
{
	LOGENTRY("event_timeout::allow_post");
	if (VERIFYF(is_error())) { return; }
	sem_post(&event_sem);	// grant access
	ready_for_post = TRUE;
}


/*****************************************************************************
* *** event_timeout::post ***
*
* DESCRIPTION:
*	Signals wait() that an event has occured.
*	Returns: EVENT if successfully posted; TIMEOUT if a timeout or another post
*	has already occured; ERROR if there was an error.
*****************************************************************************/
int event_timeout::post(int event)
{
	LOGENTRY("event_timeout::post");
	if (VERIFYF(is_error())) { return ERROR; }
	if (event < EVENT || event > CHAR_MAX)
	{	DBG_MSG("Bad event code");
		return set_error(EINVAL);
	}

	// gain access
	if (sem_trywait(&event_sem) != 0)
	{	if (errno == EAGAIN)
		{	DBG_MSG("Post too late; already timed out");
			return TIMEOUT; // too late; timeout/event already
		}
		else
		{	DBG_MSG("Error in sem_trywait");
			return set_error(errno);
		}
	}

	// write event value to pipe (makes select return)
	char	event_ch = static_cast<char>(event);
	for (;;)
	{	int nbytes = write(fd[1], &event_ch, 1);
		if (nbytes == 1) { break; }
		if (errno == EINTR) { continue; }
		DBG_MSG("Error writing pipe");
		return set_error(errno);
	}
	DBG_MSG("Event posted");
	return EVENT;
}


/*****************************************************************************
* *** event_timeout::timeout ***
*
* DESCRIPTION:
*	Sets the timeout in milli-seconds to be used by wait. A negative value
*	will cause wait to block indefinitely.
*****************************************************************************/
void event_timeout::timeout(long millisecs)
{
	LOGENTRY("event_timeout::timeout");
	time_ms = millisecs;
	if (time_ms < 0) { return; }
	ldiv_t rslt = ldiv(time_ms, THOUSAND);
	tv.tv_sec = rslt.quot;
	tv.tv_usec = rslt.rem * THOUSAND;
	DBG_VAL(tv.tv_sec);
	DBG_VAL(tv.tv_usec);
}


/*****************************************************************************
* *** event_timeout::wait ***
*
* DESCRIPTION:
*	Blocks until either the event or a timeout occurs.
*	Returns: event code; TIMEOUT if a timeout occurred; or ERROR.
*	The event code will be >= EVENT;
*****************************************************************************/
int event_timeout::wait()
{
	LOGENTRY("event_timeout::wait");
	ASSERT(ready_for_post);
	ready_for_post = FALSE;
	if (VERIFYF(is_error())) { return ERROR; }

	// set up event pipe monitoring & wait for event
	fd_set readfds;
	FD_ZERO(&readfds);
	FD_SET(fd[0], &readfds);
	for (;;)
	{	// don't care about writefds and exceptfds
		DBG_MSG3("Waiting for ", time_ms, " ms");
		if (select(fd[0]+1, &readfds, NULL, NULL, (time_ms >= 0 ? &tv : NULL)) == -1)
		{	if (errno == EINTR) { continue; }
			DBG_MSG("Error in select");
			return set_error(errno);
		}
		break;
	}

	// check for event or timeout
	int rval;
	if (FD_ISSET(fd[0], &readfds))
	{	// something was written into the pipe (event code)
		char	event_ch;
		for (;;)
		{	int nbytes = read(fd[0], &event_ch, 1);
			if (nbytes == 1) { break; }
			if (errno == EINTR) { continue; }
			DBG_MSG("Error reading pipe");
			return set_error(errno);
		}
		rval = static_cast<int>(event_ch);
		DBG_MSG2("wait() Got event: ", rval);
	}
	else	// timeout
	{	// get the sem so that post routine will not write to pipe
		// if a post slipped in then flush the pipe
		DBG_MSG("wait() Timed out");
		if (sem_trywait(&event_sem) != 0)
		{	if (errno == EAGAIN)
			{	ioctl(fd[0], I_FLUSH, FLUSHRW); // flush pipe
			}
			else
			{	DBG_MSG("Error in sem_trywait");
				return set_error(errno);
			}
		}
		rval = TIMEOUT;
	}
	ready_for_post = FALSE;
	return rval;
}



/*****************************************************************************
* *** ms_timer class ***
*
*  DESCRIPTION:
*	Implements non-callback timers (elapsed or timeout).
*	Times are available and the timer can be set in s(double), ms, & us.
*****************************************************************************/
void ms_timer::set_s(double secs)
{
	tvTimer = sec_to_timeval(secs);
}

void ms_timer::set_ms(long millisecs)
{
	if (millisecs <= 0) { return; }
	ldiv_t rslt = ldiv(millisecs, THOUSAND);
	tvTimer.tv_sec  = rslt.quot;
	tvTimer.tv_usec = rslt.rem*THOUSAND;
}

void ms_timer::set_us(long microsecs)
{
	if (microsecs <= 0) { return; }
	ldiv_t rslt = ldiv(microsecs, MILLION);
	tvTimer.tv_sec  = rslt.quot;
	tvTimer.tv_usec = rslt.rem;
}

double ms_timer::elapsed_s() const// sec since start or last split
{
	struct timeval tvNow;
	struct timeval tvDiff = diff(&tvNow, tvStart);
	return static_cast<double>(tvDiff.tv_sec) + static_cast<double>(tvDiff.tv_usec)/MILLION;
}

long ms_timer::elapsed_ms() const // msec since start or last split
{
	struct timeval tvNow;
	struct timeval tvDiff = diff(&tvNow, tvStart);
	return tvDiff.tv_sec*THOUSAND + tvDiff.tv_usec/THOUSAND;
}

long ms_timer::elapsed_us() const // usec since start or last split
{
	struct timeval tvNow;
	struct timeval tvDiff = diff(&tvNow, tvStart);
	return tvDiff.tv_sec*MILLION + tvDiff.tv_usec;
}

double ms_timer::split_s()	// sec since start or last split and resets start time
{
	struct timeval tvNow;
	struct timeval tvDiff = diff(&tvNow, tvSplit);
	tvSplit = tvNow; // do split time (next split/elapsed time will be from now)
	return static_cast<double>(tvDiff.tv_sec) + static_cast<double>(tvDiff.tv_usec)/MILLION;
}

long ms_timer::split_ms()	// msec since start or last split and resets start time
{
	struct timeval tvNow;
	struct timeval tvDiff = diff(&tvNow, tvSplit);
	tvSplit = tvNow; // do split time (next split/elapsed time will be from now)
	return tvDiff.tv_sec*THOUSAND + tvDiff.tv_usec/THOUSAND;
}

long ms_timer::split_us()	// usec since start or last split and resets start time
{
	struct timeval tvNow;
	struct timeval tvDiff = diff(&tvNow, tvSplit);
	tvSplit = tvNow; // do split time (next split/elapsed time will be from now)
	return tvDiff.tv_sec*MILLION + tvDiff.tv_usec;
}

boolean ms_timer::is_done() const	// timer finished?
{
	struct timeval tvNow;
	struct timeval tvElap = diff(&tvNow, tvStart);
	if (tvElap.tv_sec > tvTimer.tv_sec || (tvElap.tv_sec == tvTimer.tv_sec && tvElap.tv_usec >= tvTimer.tv_usec))
	{	return TRUE;
	}
	return FALSE;
}

struct timeval ms_timer::diff(struct timeval* ptvNow, struct timeval tvRef) const // difference since specified time
{
	struct timeval tvDiff;
	gettimeofday(ptvNow, 0);
	tvDiff.tv_sec  = ptvNow->tv_sec  - tvRef.tv_sec;
	tvDiff.tv_usec = ptvNow->tv_usec - tvRef.tv_usec;
	return tvDiff;
}

void ms_timer::start()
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
	{	ms_timer timer;
		timer.start_us(sleeptime.tv_nsec/THOUSAND);
		while (!timer.done()) {}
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
void xs_sleep(long xsecs, long sec_denom, long nano_mul)
{
	if (xsecs <= 0) { return; }

	ldiv_t rslt = ldiv(xsecs, sec_denom);
	timespec sleeptime;
	sleeptime.tv_sec = static_cast<time_t>(rslt.quot);
	sleeptime.tv_nsec = rslt.rem * nano_mul;
	do_nanosleep(sleeptime);
}


