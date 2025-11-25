/*****************************************************************************************

Copyright (C) LTX Corp. 1999-2008 ALL RIGHTS RESERVED

Module : event_timeout.hxx
Purpose: Implements timer classes and time representation conversion utilities.

Tabs   : 4 places.

History:
	1999.08.31 - Michael Holman
		-Original
	2000.03.16 - Michael Holman
		-Got rid of some magic numbers (replaced with THOUSAND etc.)
	2001.06.25 - Michael Holman
		-Added functions to ms_timer to make it useful for seconds (double) and micro
		 seconds. Also improved code.
	2005.01.04 - Michael Holman
		-Modify for new C++ headers.
		-Change "boolean" to "bool". Redundant conditionals may remain.
		-Remove include sys/types.h, unistd.h & move cerrno (errno.h), fcntrl.h to cxx.
		-ms_timer: Add remaining() functions. Change get() functions to use timeval_to_xsec
		 functions. Add operator=(), operator!() operator bool(), operator long(),
		 operator double().
		-Add usec_to_timeval(), usec_to_timespec(), nsec_to_timespec().
		-Add timeval_to_sec(), timeval_to_msec(), timeval_to_usec().
		-Add timespec_to_sec(), timespec_to_msec(), timespec_to_usec(), timespec_to_nsec().
		-event_timeout: Add sec and microsec functions. Add operator=(), and
		 operator<<(ostream, event_timeout&), operator!() operator bool(), operator long(),
		 operator double().
	2005.05.09 - Michael Holman
		-Rename ms_timer to interval_timer and derive ms_timer, us_timer and s_timer from it.
		-Add timeval_diff.
		-Add split_elapsed and units functions to interval_timer class.
	2005.11.18 - Michael Holman
		-Add time_stamp.
	2007.01.06 - Michael Holman
		-Add time_stamp taking struct timeval
	2008.03.26 - Michael Holman
		-Add overloaded double functions to event_timeout and change timeout() to return
		 double instead of long (ms).
	2008.06.10 - Michael Holman
		-Fixed timespec_to_secX() function declarations (had timeval instead of timespec).
		-Fix timeval_diff usec rollover; take const reference args instead of value
		-Add operator<<(ostream& ost, const struct timeval& tv)
		-Add operator<<(ostream& ost, const struct timespec& ts)
		-Add timespec_diff

Notes:
	Requires library: compiler option -lposix4
*****************************************************************************************/


#ifndef EVENT_TIMEOUT_HXX
#define EVENT_TIMEOUT_HXX

#include <std_globs.hxx>
#ifndef STD_STREAMS_INCLUDED
#	include <iostream>
	using std::ostream;
#endif

#if defined (__GNUC__) && !defined (USE_POSIX_SEM)
#	define USE_POSIX_SEM 1
#endif

#if !defined(USE_POSIX_SEM)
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
inline signed int sec_to_msec(double sec)
{	return static_cast<signed int>(sec * 1000);
}
inline signed int sec_to_usec(double sec)
{	return static_cast<signed int>(sec * 1000000);
}
inline signed int sec_to_nsec(double sec)
{	return static_cast<signed int>(sec * 1000000000);
}
inline double msec_to_sec(signed int msec)
{	return static_cast<double>(msec)/1000.0;
}
inline double usec_to_sec(signed int usec)
{	return static_cast<double>(usec)/1000000.0;
}
inline double nsec_to_sec(signed int nsec)
{	return static_cast<double>(nsec)/1000000000.0;
}
inline double msec_to_sec(unsigned int msec)
{	return static_cast<double>(msec)/1000.0;
}
inline double usec_to_sec(unsigned int usec)
{	return static_cast<double>(usec)/1000000.0;
}
inline double nsec_to_sec(unsigned int nsec)
{	return static_cast<double>(nsec)/1000000000.0;
}

// these set the result to zero/zero if negative
// routines to convert time intervals to timeval struct (sec/usec)
struct timeval  sec_to_timeval(double sec);
struct timeval  msec_to_timeval(signed int msec);
struct timeval  usec_to_timeval(signed int usec);
// routines to convert time intervals to timespec struct (sec/nsec)
struct timespec sec_to_timespec(double sec);

// routines to convert timeval to time intervals
// no checks are made for overflows (possible in routines w/ integer return values)
double timeval_to_sec(const struct timeval& tv);
signed int   timeval_to_msec(const struct timeval& tv);

// difference between specified timeval times
struct timeval timeval_diff(const struct timeval& after, const struct timeval& before);

inline ostream& operator<<(ostream& ost, const struct timeval& tv)
{
	return ost << "tv_sec=" << tv.tv_sec << "; tv_usec=" << tv.tv_usec;
}

inline ostream& operator<<(ostream& ost, const struct timespec& ts)
{
	return ost << "tv_sec=" << ts.tv_sec << "; tv_nsec=" << ts.tv_nsec;
}


/*******************************************************************************
* *** interval_timer class ***
*
*  DESCRIPTION:
*	Implements a non-callback timer (elapsed and/or timeout).
*	Times are available and the timer can be set in s(double), ms, & us.
*	All of the contructors start the timer so for simple cases just create the
*	object and read the elapsed time later.
*
*	The split_elapsed function is provided to avoid having to call split and
*	elapsed and ending up with a slight elapsed time difference between the
*	two calls. There is also a performance benefit to split_elapsed.
*
*	This is an "error free" class. That is, it returns or reports no errors since
*	there really are none possible other than specifying negative time intervals
*	which are silently ignored (0 interval).
*
*	NOTE: No CPU time is used to run the timer in this class except when
*	member functions are called. Even then it only checks the elapsed time
*	by examining the system clock which is always running.
*
*	Critique:
*	Okay, its a little odd in that the base class implements the various forms
*	of seconds (milliseconds etc.). However, this class is a little different
*	than than other cases in that it's still all time and seconds, not fruit,
*	apples and oranges. That is, the class provides different ways of looking
*	at or using the same exact thing rather than providing a base for a general
*	type with derived superset types. The derived classes are here provided only
*	for syntactic benefits and for backward compatibility since originally there
*	were only the millisecond values in a class called simple_timer and later
*	ms_timer.
*******************************************************************************/
class interval_timer
{
public:
					interval_timer()                  { start(); }
					interval_timer(signed int millisecs)    { start_ms(millisecs); }
					interval_timer(double secs)       { start_s(secs); }
	virtual			~interval_timer() {}
	// note: default copy constructor/object assignment is ok

	// set the time interval and start the timer
	void			set(signed int millisecs) { set_ms(millisecs); }
	void			set(double secs)    { set_s(secs); }
	void			set_s(double secs);
	void			set_ms(signed int millisecs);
	void			set_us(signed int microsecs);

	// get the programmed time interval
	double			get_s()      	const { return timeval_to_sec(tvTimer); }
	signed int			get_ms()     	const { return timeval_to_msec(tvTimer); }

	// get the elapsed time interval since start
	double 			elapsed_s() 	const;	// sec since start or last split
	signed int 			elapsed_ms()	const;	// msec since start or last split

	operator double()			 	const { return elapsed_s(); }  // elapsed sec if object is used as a double
	virtual operator signed int()			const { return elapsed_ms(); } // elapsed msec if object is used as a long

	// get the time remaining in the programmed interval (negative if past)
	double 			remaining_s()   const { return get_s()  - elapsed_s(); }  // sec
	signed int 			remaining_ms()  const { return get_ms() - elapsed_ms(); } // millisec

	// time between start and last split w/o updating split (only valid after a split)
	double			split_elapsed_s()  const; // sec between start and last split
	signed int			split_elapsed_ms() const; // msec between start and last split
	signed int			split_elapsed_us() const; // usec between start and last split

	// start a timer (done implcitly by constructors but no problem to start again)
	// these actually just record the time when they are called
	void	 		start();	// use the programmed interval
	void	 		start(signed int millisecs)       { start_ms(millisecs); }
	void	 		start(double secs)          { start_s(secs); }
	void	 		start_s(double secs)        { set_s(secs); start(); }
	void	 		start_ms(signed int millisecs)	{ set_ms(millisecs); start(); }
	void	 		start_us(signed int microsecs)    { set_us(microsecs); start(); }
	void	 		restart() { start(); }	// alias
	void	 		reset()   { start(); }	// alias
	void			operator=(double secs)		{ start_s(secs); }
	virtual void	operator=(signed int millisecs)	{ start_ms(millisecs); }

	// check status
	bool 			is_done() 	const; // true when current_time >= start_time + timer_time
	bool 			done()    	const { return is_done(); } // alias
	bool 			is_set()  	const { return tvTimer.tv_sec != 0 || tvTimer.tv_usec != 0; }
	operator bool()			  	const { return is_done(); } 	// done
	bool			operator!()	const { return !is_done(); }	// not done

	// get the text units
	virtual const char* units()	    	const { return units_s(); }
	virtual const char* short_units()	const { return short_units_s(); }
	const char* units_s()	    const { return "seconds"; }
	const char* short_units_s()	const { return "s"; }
	const char* units_ms()	    const { return "milliseconds"; }
	const char* short_units_ms()const { return "ms"; }
	const char* units_us()	    const { return "microseconds"; }
	const char* short_units_us()const { return "us"; }

private:
	struct timeval	diff(struct timeval* ptvNow, struct timeval tvRef) const; // difference since specified time
	struct timeval	tvTimer;
	struct timeval	tvStart;
	struct timeval	tvSplit;
};


inline ostream& operator<<(ostream& ost, const interval_timer& obj)
{	ost << obj.elapsed_s() << obj.units_s(); return ost;
}


inline double interval_timer::split_elapsed_s() const // sec between start and last split
{
	return timeval_to_sec(timeval_diff(tvSplit, tvStart));
}

inline signed int interval_timer::split_elapsed_ms() const	// msec between start and last split
{
	return timeval_to_msec(timeval_diff(tvSplit, tvStart));
}


// derived class for seconds
class s_timer : public interval_timer
{
public:
					s_timer()                  : interval_timer() {}
					s_timer(signed int millisecs)    : interval_timer(millisecs) {}
					s_timer(double secs)       : interval_timer(secs) {}
					~s_timer() {}
	double			get()        	const { return get_s(); }
	double 			elapsed()		const { return elapsed_s(); }
	double 			remaining()	    const { return remaining_s(); }
	double			split_elapsed() const { return split_elapsed_s(); }
	const char* 	units()	    	const { return units_s(); }
	const char* 	short_units()	const { return short_units_s(); }
};


// derived class for slightly simplified syntax for milliseconds
#define simple_timer ms_timer	// alias for old name
class ms_timer : public interval_timer
{
public:
					ms_timer()                  : interval_timer() {}
					ms_timer(signed int millisecs)    : interval_timer(millisecs) {}
					ms_timer(double secs)       : interval_timer(secs) {}
					~ms_timer() {}

	signed int			get()        	const { return get_ms(); }
	signed int 			elapsed()		const { return elapsed_ms(); }
	signed int 			remaining()	    const { return remaining_ms(); }
	const char* 	units()	    	const { return units_ms(); }
	const char* 	short_units()	const { return short_units_ms(); }
};

inline ostream& operator<<(ostream& ost, const ms_timer& obj)
{	ost << obj.elapsed_ms() << obj.units_ms(); return ost;
}


// derived class for slightly simplified syntax for microseconds
class us_timer : public interval_timer
{
public:
					us_timer()                  : interval_timer() {}
					us_timer(signed int microsecs)    { start_us(microsecs); }
					us_timer(double secs)       : interval_timer(secs) {}
					~us_timer() {}
	signed int			split_elapsed() const { return split_elapsed_us(); }

	void			operator=(signed int microsecs)	{ start_us(microsecs); }
	const char* 	units()	    	const { return units_us(); }
	const char* 	short_units()	const { return short_units_us(); }
};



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
void xs_sleep(signed int xsecs, signed int sec_denom, signed int nano_mul);

inline void ms_sleep(signed int millisecs)
{
	xs_sleep(millisecs, THOUSAND, MILLION);
}

inline void us_sleep(signed int microsecs)
{
	xs_sleep(microsecs, MILLION, THOUSAND);
}

inline void ns_sleep(signed int nanosecs)
{
	xs_sleep(nanosecs, BILLION, 1L);
}

#ifdef MOLECULAR_TERA_COMPUTER
inline void ps_sleep(long long long picosecs)
{
	xs_tera_sleep(picosecs, ZILLION, 1L);
}
#endif

const int time_res_secs        = 0;
const int time_res_msecs       = 3;
const int time_res_usecs       = 6;
const int time_res_tenths      = 1;
const int time_res_hundredths  = 2;
const int time_res_thousandths = 3;
const int time_res_millionths  = 6;


#endif // EVENT_TIMEOUT_HXX



/*                                     ////
                                      |. .|
                                     <| ^ |>
                                     (  -  )
                               ooo   -------   ooo
********************************************************************************/
