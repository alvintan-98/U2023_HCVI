
 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : event_timeout.hxx                
        VERSION NO.     : 1.8
        FILE CREATED    : 11/29/12 14:31:28
        PREVIOUS DELTA  : 03/08/12 10:46:45
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.event_timeout.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  event_timeout.hxx                ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     04/27/00    First SCCS release of Fusion stdprog ***/
/***  dvo   1.2     04/27/00    Unique name for SCCS string var      ***/
/***  dvo   1.3     07/25/00    Add define VX250 for R10.5.2         ***/
/***        1.4     10/07/00    Last major release from LTX          ***/
/***  dvo   1.5     01/23/01    Eliminate EV_SCCS_STRINGS            ***/
/***  dvo   1.6     02/19/04    Cleanup and bug fixes from Michael   ***/
/***                            Holman visit February 2004           ***/
/***  dvo   1.7     05/04/06    Linux compile updates                ***/
/***  dvo   1.8     03/08/12    Initialize tvTimer in constructor    ***/
/***                                                                 ***/
/***********************************************************************/
/*****************************************************************************************

  Copyright (C) LTX Corp. 1999-2001 ALL RIGHTS RESERVED

  Module : event_timeout.hxx
  Purpose: Implements timer classes.

  Tabs   : 4 places.

  History:
	1999.08.31 - Michael Holman
		-Original
	2000.03.16 - Michael Holman
		-Got rid of some magic numbers (replaced with THOUSAND etc.)
	2001.06.25 - Michael Holman
		-Added functions to ms_timer to make it useful for seconds (double) and micro
		 seconds. Also improved code.

  Notes:
	Requires library: compiler option -lposix4
*****************************************************************************************/


#ifndef _EVENT_TIMEOUT_HXX_ 
#define _EVENT_TIMEOUT_HXX_ 

#include <sys/time.h> 
#include <sys/types.h> 
#include <fcntl.h> 
#include <unistd.h> 
#include <errno.h> 
#include "std_globs.hxx"
#include "debug_goodies.hxx"

#if !defined(__USE_POSIX_SEM__) && !defined(LINUX)
#	define sem_t		sema_t
#	define sem_post 	sema_post
#	define sem_trywait	sema_trywait
#	include <synch.h>
#else
#	include <semaphore.h>
#endif



// BEWARE: for sleep times less than this in xs_sleep() a loop just burns up CPU time
// This is because attempts to sleep 1us were taking 20ms. The value can be adjusted
// by defining the macro prior to including this header file.
#ifndef MIN_EFFECTIVE_SLEEP_TIME_NS
#	define MIN_EFFECTIVE_SLEEP_TIME_NS 10000000
#endif

// seconds to millisec, microsec etc.
inline long sec_to_msec(double sec)
{	return static_cast<long>(sec * 1000);
}
inline long sec_to_usec(double sec)
{	return static_cast<long>(sec * 1000000);
}
inline long sec_to_nsec(double sec)
{	return static_cast<long>(sec * 1000000000);
}
inline double msec_to_sec(long msec)
{	return static_cast<double>(msec)/1000.0;
}
inline double usec_to_sec(long usec)
{	return static_cast<double>(usec)/1000000.0;
}
inline double nsec_to_sec(long nsec)
{	return static_cast<double>(nsec)/1000000000.0;
}
inline double msec_to_sec(unsigned long msec)
{	return static_cast<double>(msec)/1000.0;
}
inline double usec_to_sec(unsigned long usec)
{	return static_cast<double>(usec)/1000000.0;
}
inline double nsec_to_sec(unsigned long nsec)
{	return static_cast<double>(nsec)/1000000000.0;
}
// these set the result to zero if negative
struct timeval  sec_to_timeval(double sec);
struct timespec sec_to_timespec(double sec);
struct timeval  msec_to_timeval(long msec);
struct timespec msec_to_timespec(long msec);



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



#define simple_timer ms_timer	// alias for old name
#define s_timer ms_timer
/*****************************************************************************
* *** ms_timer class ***
*
*  DESCRIPTION:
*	Implements non-callback timers (elapsed or timeout).
*	Times are available and the timer can be set in s(double), ms, & us.
*****************************************************************************/
class ms_timer
{
public:
					ms_timer()                  { start(); set_s(0); }
					ms_timer(long millisecs)    { start_ms(millisecs); }
					ms_timer(double secs)       { start_s(secs); }
					~ms_timer() {}

	void			set(long millisecs) { set_ms(millisecs); }
	void			set(double secs)    { set_s(secs); }
	void			set_s(double secs);
	void			set_ms(long millisecs);
	void			set_us(long microsecs);

	long			get()        const; // msec
	double			get_s()      const;
	long			get_ms()     const;
	long			get_us()     const;

	long 			elapsed()	 const { return elapsed_ms(); } // msec
	double 			elapsed_s()  const;	// sec since start or last split
	long 			elapsed_ms() const;	// msec since start or last split
	long 			elapsed_us() const;	// usec since start or last split

	long 			split() 	{ return split_ms(); }
	double 			split_s();	// sec since start or last split and resets start time
	long 			split_ms();	// msec since start or last split and resets start time
	long 			split_us();	// usec since start or last split and resets start time

	void	 		start();
	void	 		start(long millisecs)       { start_ms(millisecs); }
	void	 		start(double secs)          { start_s(secs); }
	void	 		start_s(double secs)        { set_s(secs); start(); }
	void	 		start_ms(long millisecs)	{ set_ms(millisecs); start(); }
	void	 		start_us(long microsecs)    { set_us(microsecs); start(); }
	void	 		restart() { start(); }
	void	 		reset()   { start(); }
	boolean 		is_done() const; // TRUE when current_time >= start_time + timer_time
	boolean 		done()    const { return is_done(); } // alias
	boolean 		is_set()  const { return (tvTimer.tv_sec != 0 || tvTimer.tv_usec != 0) ? TRUE : FALSE; }

private:
	struct timeval	diff(struct timeval* ptvNow, struct timeval tvRef) const; // difference since specified time
	struct timeval	tvTimer;
	struct timeval	tvStart;
	struct timeval	tvSplit;
};

inline double ms_timer::get_s() const
{
	return static_cast<const double>(tvTimer.tv_sec) + static_cast<const double>(tvTimer.tv_usec)/MILLION;
}
inline long ms_timer::get_ms() const
{
	return tvTimer.tv_sec*THOUSAND + tvTimer.tv_usec/THOUSAND;
}
inline long ms_timer::get_us() const
{
	return tvTimer.tv_sec*MILLION + tvTimer.tv_usec;
}
inline long	ms_timer::get() const
{
	return get_ms();
}

inline ostream& operator<<(ostream& ost, const ms_timer& obj)
{	ost << obj.elapsed_s() << "s"; return ost;
}




/*****************************************************************************
* *** s_sleep ***
*
*  DESCRIPTION:
*	Sleeps for secs seconds including the fractional part (resolution in nanoseconds).
*****************************************************************************/
void s_sleep(double secs);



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
	xs_sleep(millisecs, THOUSAND, MILLION);
}

inline void us_sleep(long microsecs)
{
	xs_sleep(microsecs, MILLION, THOUSAND);
}

inline void ns_sleep(long nanosecs)
{
	xs_sleep(nanosecs, BILLION, 1L);
}

#ifdef MOLECULAR_TERA_COMPUTER
inline void ps_sleep(long long long picosecs)
{
}
#endif


#endif // _EVENT_TIMEOUT_HXX_



/*                                     ////
                                      |. .|
                                     <| ^ |>
                                     (  -  )
                               ooo   -------   ooo
********************************************************************************/
