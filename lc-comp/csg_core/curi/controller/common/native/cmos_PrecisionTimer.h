/*!
 * \file cmos_PrecisionTimer.h
 *
 * \copyright 2003-2006 Credence Systems Corporation
 *
 */
#ifndef _CMOS_PRECISION_TIMER_HEADER_INCLUDED_ // Picket fence

//-------------------------------------------------------------------
// The windows standard timers are not very good, use the performance
// timer instead. Will move this to a timer header later.


#if (defined(WIN32) || defined(_WINDOWS))
// The Timer functions change between Linux and windows, use macros here
// to identify correctly the function.

#include <sys/types.h>
#include <sys/timeb.h>
#include <time.h>

#ifndef _TIMEVAL_

    struct __timeval__ {
        long tv_sec;
        long tv_usec;
    };

    #define _TIMEVAL_ struct __timeval__

#endif // ifndef _TIMEVAL_

#define _GETTIMEOFDAY_(a, b) { static _timeb _t; _ftime(&_t); (a)->tv_sec = (long)_t.time; (a)->tv_usec = ((long)_t.millitm) * 1000 ; }

#define _SLEEP_SEC_(a) Sleep(a*1000)
#define _SLEEP_MSEC_(a) Sleep(a)
// Windows does not have timer resolution below milli-seconds unless we go into for/while loops
// and query the Performance Frequency, as the idea of a sleep is to block, we just guestamate
// at this point.
// If it is Milli-seconds, then pass it up, otherwise do a block/release CPU call. Control will be passed
// back when the Windows scheduler time slices us back in.
#define _SLEEP_USEC_(a) { if (a > 1000) _SLEEP_MSEC_((unsigned long)(a/1000)); else Sleep(0); }
// Basically the if will add a fixed time, and return, not accurate, if we want usec sleep, pass it up to see if
// we can get close to the resolutuion.
#define _SLEEP_NSEC_(a) { if (a > 1000) _SLEEP_USEC_((unsigned long)(a/1000));  } 

#else // On a real platform

#include <time.h>
#include <sys/time.h>
#define _GETTIMEOFDAY_ gettimeofday

#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#define _SLEEP_SEC_(a) sleep(a)
#include <iostream>
// #define __NSLEEP__(t, r) { int ret = nanosleep(t, r); if (ret < 0) std::cout << "Sleep intr: " << errno << std::endl; }
#define __NSLEEP__(t, r) { int ret = nanosleep(t, r); while ((ret < 0) || (errno == EINTR)  { ret = nanosleep(r, r); } }
#define _SLEEP_MSEC_(a) usleep(a*1000)
#define _SLEEP_USEC_(a) usleep(a)
#define _SLEEP_NSEC_(a) { struct timespec t, r ; t.tv_sec = 0; t.tv_nsec = a ; __NSLEEP__(&t, &r); }}

#ifndef _TIMEVAL_ // Should be defined in cmos_phIF.h, however if using this class
                  // in another project, then we must define it for correct operation

#define _TIMEVAL_ struct timeval
#endif

#endif // _WIN32



/*! \class cmos_PrecisionTimer
 *
 * Cross platform Class & Methods of timing items to the micro second resolution
 *
 * <h4>Obtaining a Precision Timer Object</h4>
 *
 * A <code>cmos_PrecisionTimer</code> object can be obtained directly.
 *
 * <pre>
 *   cmos_PrecisionTimer l_theTimer;

 * </pre>
 *
 *
 * <h4>Class Overview</h4>
 *
 */

class cmos_PrecisionTimer {
private:
    double  m_Frequency;

    _TIMEVAL_ m_timeStamp;
    _TIMEVAL_ m_lastTime;
    _TIMEVAL_ m_markTime;
    _TIMEVAL_ m_runTime;
    _TIMEVAL_ m_diffTime;

#if (defined(WIN32) || defined(_WINDOWS))
  _int64  m_pt_startTime;
#endif

    inline void diff(_TIMEVAL_ &d, _TIMEVAL_ &m, _TIMEVAL_ &s) {
        d.tv_sec = m.tv_sec - s.tv_sec;
        d.tv_usec = m.tv_usec - s.tv_usec;
        if (d.tv_usec < 0) {
            d.tv_sec--;
            d.tv_usec += 1000000;
        }
    }


public:

    //! Create a precision timer
    /*!
      The precision timer, on creation marks the start time to the uSecond resolution
    */

    cmos_PrecisionTimer() {
#if (defined(WIN32) || defined(_WINDOWS))

      LARGE_INTEGER  liFrequency;

      QueryPerformanceFrequency(&liFrequency);
      m_Frequency = (double)liFrequency.QuadPart;
#else
      m_Frequency = 1.0/1e-6; // uSecond resolution.
#endif

      start();
    }
    virtual ~cmos_PrecisionTimer() {}

     //! Start a timer
    /*!
      Starts/Restarts a timer, marking all future runtime and diff time events from
      the current time when called.
    */
   inline void start(void) {
        memset(&m_diffTime, 0, sizeof(_TIMEVAL_));
        memset(&m_runTime, 0, sizeof(_TIMEVAL_));
        _GETTIMEOFDAY_(&m_timeStamp, NULL);
        memcpy(&m_lastTime, &m_timeStamp, sizeof(_TIMEVAL_));
        memcpy(&m_markTime, &m_timeStamp, sizeof(_TIMEVAL_));

#if (defined(WIN32) || defined(_WINDOWS))
      LARGE_INTEGER  liTime;
      QueryPerformanceCounter(&liTime);
      m_pt_startTime = liTime.QuadPart;
#endif
    }

    //! Restart a timer.
    /*!
      Restarts a timer, marking all future runtime and diff time events from
      the current time when called.
    */
    inline void reStart(void) {
        mark(); // This updates the runtime
        _GETTIMEOFDAY_(&m_timeStamp, NULL); // set new start time.
#if (defined(WIN32) || defined(_WINDOWS))
      LARGE_INTEGER  liTime;
      QueryPerformanceCounter(&liTime);
      m_pt_startTime = liTime.QuadPart;
#endif
        // recal diff and last time.
        memcpy(&m_lastTime, &m_timeStamp, sizeof(_TIMEVAL_));
        memset(&m_diffTime, 0, sizeof(_TIMEVAL_));

    }

    //! Seed a timer with a known timeval.
    /*!
      Seeds the start time of a timer, marking all future runtime and diff time events from
      the seed time when called.
    */
    inline void seed(const _TIMEVAL_& seedTime) {
        memset(&m_diffTime, 0, sizeof(_TIMEVAL_));
        memset(&m_runTime, 0, sizeof(_TIMEVAL_));
        memcpy(&m_timeStamp, &seedTime, sizeof(_TIMEVAL_));
        memcpy(&m_lastTime, &m_timeStamp, sizeof(_TIMEVAL_));
        memcpy(&m_markTime, &m_timeStamp, sizeof(_TIMEVAL_));
    }

    //! Mark a time
    /*!
      Mark a time, run time queries will be the time from the start time to this mark.
      The diff time will be the time from the previous mark time (or Start) to this time.
    */
    inline void mark(void) {
#if (defined(WIN32) || defined(_WINDOWS))
        LARGE_INTEGER  liTime;
        QueryPerformanceCounter(&liTime);
        _int64 mTime = ((_int64)liTime.QuadPart) - m_pt_startTime;
        double dTime = ((double)mTime)/m_Frequency; // Time in seconds with precision.
        int32_t sec = (int32_t)dTime; // loose the precision for seconds
        int32_t uSec = ((int32_t)((dTime-sec)*1000000));
        m_markTime.tv_usec = m_timeStamp.tv_usec + uSec;
        m_markTime.tv_sec = m_timeStamp.tv_sec + sec;
        while (m_markTime.tv_usec > 999999) {
            m_markTime.tv_sec++;
            m_markTime.tv_usec -= 1000000;
        }
#else
        _GETTIMEOFDAY_(&m_markTime, NULL);
#endif
        diff(m_runTime, m_markTime, m_timeStamp);
        diff(m_diffTime, m_markTime, m_lastTime);
        memcpy(&m_lastTime, &m_markTime, sizeof(_TIMEVAL_));
    }

    //! Get the frequency, in seconds at which the timer operates.
    /*!
      \return
      On UNIX platforms, this will be 1MHz (1uS resolution)\n
      On Windows platforms, this will depend on the current clock speed of the current
      Performance Counter.
    */
    inline double getFrequency(void) const { return m_Frequency; }

    //! Return the start time.
    /*!
      \return A const pass by reference _TIMEVAL_ structure\n
      The _TIMEVAL_ structure contains the start time relative to the epoch of the system

      \see _TIMEVAL_ start() reStart()
    */
    inline const _TIMEVAL_ & getStartTime(void) const { return m_timeStamp; }

    //! Return the run time.
    /*!
      \return A const pass by reference _TIMEVAL_ structure\n
      The _TIMEVAL_ structure contains the run time relative to the start time in micro seconds.

      \see _TIMEVAL_ start() reStart()
    */
    inline const _TIMEVAL_ & getRunTime(void)   const { return m_runTime; }

    //! Return the mark time.
    /*!
      \return A const pass by reference _TIMEVAL_ structure\n
      The _TIMEVAL_ structure contains the mark time relative to the epoch of the system.\n
      This does not reset the start time.

      \see _TIMEVAL_ start() reStart() mark()
    */
    inline const _TIMEVAL_ & getMarkTime(void)  const { return m_markTime; }

    //! Return the time difference.
    /*!
      \return A const pass by reference _TIMEVAL_ structure\n
       The time difference is relative to the start time set by start() or reStart()\n
       or the mark time set by mark() depending on what event occurred last.\n
      The time is in micro seconds.

      \see _TIMEVAL_ start() mark()
    */
    inline const _TIMEVAL_ & getDiffTime(void)  const { return m_diffTime; }


    //! Return a simple string representation of the run/diff time.
    /*!
        \param[in] useDiff \n true : Use the time difference\n false : Use the run time.
        \return The simple string representation of the selected time
        \see start() reStart() mark()

    */
    const char* getTimeStr(bool useDiff); // defined in cmos_curi_interface_events.cpp

};


#define _CMOS_PRECISION_TIMER_HEADER_INCLUDED_ // Picket fence
#endif // _CMOS_PRECISION_TIMER_HEADER_INCLUDED_ // Picket fence
