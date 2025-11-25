/*****************************************************************************************

  Module : event_timeout.cxx
  Purpose: Implements timer classes.

  History:
	Original - Michael Holman 1999.08.31

*****************************************************************************************/


#include "event_timeout.hxx"
#include <stropts.h>	// for ioctl codes


/*****************************************************************************
* *** event_timeout::constructor/destructors ***
*****************************************************************************/
event_timeout::event_timeout()
{
	error = FALSE;
	_err_code = 0;
	ready_for_post = FALSE;
	time_ms = -1;	// by default block indefintely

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
#ifdef __USE_POSIX_SEM__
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
	ldiv_t rslt = ldiv(time_ms, 1000);
	tv.tv_sec = rslt.quot;
	tv.tv_usec = rslt.rem * 1000;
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
#ifdef NO_NANOSLEEP
	unsigned sec = static_cast<unsigned>(sleeptime.tv_sec);
	if (sleeptime.tv_nsec > 500000000) { sec += 1; }
	sleep(sec ? sec : 1);
#else
	for (;;)
	{	if (nanosleep(&sleeptime, &sleeptime) == 0) { break; }
		ASSERT(errno == EINTR);
	}
#endif
}

