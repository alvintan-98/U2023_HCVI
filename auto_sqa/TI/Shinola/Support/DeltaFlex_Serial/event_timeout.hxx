/*****************************************************************************************

  Module : event_timeout.hxx
  Purpose: Implements timer classes.

  History:
	Original - Michael Holman 1999.08.31

  Notes:
	Requires library: compiler option -lposix4
*****************************************************************************************/


#ifndef _EVENT_TIMEOUT_HXX_ 
#define _EVENT_TIMEOUT_HXX_ 

#include <tm_globals.hxx>
#include <sys/time.h> 
#include <sys/types.h> 
#include <unistd.h> 
#include <errno.h> 
#include "debug_goodies.hxx"

EV_SCCS_STRINGS (SCCS_event_timeout_HXX, "%Z% %G% %I% %M% LTX") 


#ifndef __USE_POSIX_SEM__
#define sem_t		sema_t
#define sem_post	sema_post
#define sem_trywait	sema_trywait
#include <synch.h>
#else
#include <semaphore.h>
#endif



/*****************************************************************************
* *** event_timeout ***
*
* allow_post
*	Arm the post mechanism, allowing events to be posted. This MUST be called
*	prior to initiating the events that will cause the post function to be
*	called. Example order: allow_post(); <spawn posting thread>; wait();
*	Asserts if wait() called w/o first calling allow_post().
* post
*	Signals wait() that an event has occured.
*	Returns: EVENT if successfully posted; TIMEOUT if a timeout or another post
*	has already occured; ERROR if there was an error.
* timeout
*	Sets the timeout in milli-seconds to be used by wait. A negative value
*	will cause the wait function to block indefinitely.
* wait
*	Blocks until either the event or a timeout occurs.
*	Returns: event code; TIMEOUT if a timeout occurred; or ERROR.
*	The event code will be >= EVENT;
*
*****************************************************************************/
class event_timeout
{
public:
	enum { ERROR = -1, TIMEOUT = 0, EVENT };

					event_timeout();
					event_timeout(long millisecs) { event_timeout(); timeout(millisecs); }
					~event_timeout();

	void			timeout(long millisecs);
	long 			timeout() const { return time_ms; }
	void 			allow_post();
	int 			wait();
	int 			wait(long millisecs) { timeout(millisecs); return wait(); }
	int 			post(int event = EVENT);
	boolean 	 	is_error() const { return error; }
	void			clr_error() { error = FALSE; }
	int 			err_code() const { return _err_code; }

private:
	int 			set_error(int code = 0)
					{	_err_code = code; error = TRUE; return ERROR;
					}

	int 	 		error;
	int 			_err_code;
	boolean 		ready_for_post;
	long			time_ms;
	sem_t			event_sem;
	int 			fd[2];
	struct timeval	tv;
};



/*****************************************************************************
* *** simple_timer class ***
*
*  DESCRIPTION:
*	Implements non-callback millisecond timers (elapsed or timeout).
*	Multi-thread safe except for (re)start since it it non-atomic. But it
*	can still be used with care.
*****************************************************************************/
class simple_timer
{
public:
					simple_timer() { time_ms = 0; }
					simple_timer(long millisecs) { start(millisecs); }
					~simple_timer() {}

	void			set(long millisecs) { time_ms = millisecs >= 0 ? millisecs : 0; }
	long			get() const { return time_ms; }
	long 			elapsed()	// returns ms
					{	struct timeval	tvNow;
						int rval = gettimeofday(&tvNow, 0);
						ASSERT(rval >= 0);
						return (tvNow.tv_sec - tvStart.tv_sec)*1000 + (tvNow.tv_usec - tvStart.tv_usec)/1000;
					}
	void	 		start()
					{	ASSERT(time_ms >= 0);
						int rval = gettimeofday(&tvStart, 0);
						ASSERT(rval >= 0);
					}
	void	 		start(long millisecs)
					{  set(millisecs); start();
					}
	void	 		restart() { start(); }
	boolean 		done()
					{	return elapsed() >= time_ms ? TRUE : FALSE;
					}
private:
	long			time_ms;
	struct timeval	tvStart;
};



/*****************************************************************************
* *** xs_sleep ***
*
*  DESCRIPTION:
*	Sleeps for <prefix>seconds. Sleep time is divided by sec_denom to produce
*	seconds; the remainder is multiplied by nano_mul to produce nanoseconds.
*	To be called only by the following _s_sleep routines.
*****************************************************************************/
void xs_sleep(long xsecs, long sec_denom, long nano_mul);

inline void ms_sleep(long millisecs)
{
	xs_sleep(millisecs, 1000L, 1000000L);
}

inline void us_sleep(long microsecs)
{
	xs_sleep(microsecs, 1000000L, 1000L);
}

inline void ns_sleep(long nanosecs)
{
	xs_sleep(nanosecs, 1000000000L, 1L);
}

#ifdef MOLECULAR_TERA_COMPUTER
inline void ps_sleep(long long long picosecs)
{
}
#endif


#endif // _EVENT_TIMEOUT_HXX_
