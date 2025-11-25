
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//                                                                                                                            //
//  Module:  ev_timer.cxx                                                                                                     //
//                                                                                                                            //
//  Created: GJL  04/28/92                                                                                                    //
//                                                                                                                            //
//  Purpose: This module provides a consistent timer interface for enVision regardless of the computer type or speed.         //
//                                                                                                                            //
//  Note: Many of the overloaded functions are similar to each other.  Since these routines are small and very time critical, //
//        similar functions were simply duplicated and the differences were made.  Although sharing similar sections of the   //
//        routines may be more code efficient, it would be less time efficient (not something you want in a timer).           //
//                                                                                                                            //
//  History:                                                                                                                  //
//    05/15/92  GJL  Added the "synchro" functions so that multiple timers can be synchronized together.                      //
//    06/01/92  GJL  Added the DebugDump routine.                                                                             //
//    06/30/92  GJL  Remove newline that is inserted at the end of the 'date' member function.                                //
//    05/03/94  GJL  Remove tpa2 timer references for DS tester types.                                                        //
//    05/23/94  GJL  If in EXEC_LIB, return tpa2 timer type anytime it is available.                                          //
//    06/24/94  GJL  Add epif timer type for use on DS machine types.                                                         //
//    12/18/96  vas  Revised for Delta NT (SPR LTStr08407).                                                                   //
//                                                                                                                            //
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include <EV_Buf.hxx>
#include <ev_timer.hxx>

#include <epif_timer.hxx>
#include <time.h>
#include <sys/time.h>

#ifdef __STDC__
/* Static member initialization for C++3.0  Neela */
eV_timer::eVt_timer_type eV_timer::timer_type = type_unknown;
#endif

//*** eV_timer::eV_timer *****************************************************************************************************//

eV_timer::eV_timer (eVt_time time)

{ // eV_timer::eV_timer
  value = time;
  timer_running = FALSE;
  reference_time = 0.0;
} // eV_timer::eV_timer


//*** eV_timer::date *********************************************************************************************************//
const char* eV_timer::date (eVt_time time)

{ // eV_timer::date (time)
  char* date_text;
  char tb[32];

  time_t posix_time = time_t (time);
  date_text = (char *) EV_Buffer::Submit (ctime_r (&posix_time, tb));
  // The system call appends a newline at the end, get rid of it.
  int new_line_pos = strlen (date_text) - 1;
  if (date_text[new_line_pos] == '\n')
    date_text[new_line_pos] = '\0';
  return (date_text);
} // eV_timer::date (time)

// Same as evTimer::date (time), but allows customized formatting of time
// string...
#define TIME_BUFF_LEN 100
const char* eV_timer::date (eVt_time time, const char *format)

{ // eV_timer::date (time)
    char temp[TIME_BUFF_LEN];
    char* date_text = NULL;
    time_t posix_time = time_t (time);
    tm t;
    struct tm *timeptr = localtime_r(&posix_time, &t);

    int len = strftime(temp, TIME_BUFF_LEN, format, timeptr);
    if (len)
        date_text = (char *) EV_Buffer::Submit (temp);

    // The system call appends a newline at the end, get rid of it.
    int new_line_pos = strlen (date_text) - 1;
    if (date_text[new_line_pos] == '\n')
        date_text[new_line_pos] = '\0';
    return (date_text);
} // eV_timer::date (time, format)


//*** eV_timer::delay ********************************************************************************************************//

void eV_timer::delay (eVt_time time)

{ // eV_timer::delay
  const eVt_time sleep_threshold = 2.0;   // If requested delay is longer than this then sleep
  const eVt_time fastest_now     = 5E-12;  // The eV_timer::now routine can never run faster than this
  const int      safety_limit    = int (sleep_threshold / fastest_now); // Check present time no more than this many times
        eVt_time stop_time;

  if (time > sleep_threshold)
    { // put this process to sleep for a while
      int whole_seconds = int (time);
      sleep (whole_seconds);
      stop_time = (time - whole_seconds) + now ();
    } // put this process to sleep for a while
  else
    stop_time = time + now ();

  int safety = safety_limit;
  while ((now () <= stop_time) && (safety-- > 0));
} // eV_timer::delay


//*** eV_timer::determine_timer_type *****************************************************************************************//

eV_timer::eVt_timer_type eV_timer::determine_timer_type (void)

// This routine determines the best resolution for the timer system.  There are several timer resolutions used on the SUN
// computers.  Some models use 10mS while others use 1uS.  The 10mS resolution is too coarse for many uses, so there has
// been code to run on the TPA2 for timer purposes.  This routine first determines the computers resolution.  If it is 1uS,
// then it will be used for the timer routines.  If it is 10mS, however, a check is done to see if the TPA2 timer is
// available.  If it is, the TPA2 timer is used, if not, the 10mS timer is used.

{ // eV_timer::determine_timer_type
  const  int     time_checks = 3;
  struct timeval unix_time[time_checks];
         int     num;
         boolean same_second = FALSE;

  while (!same_second)
    { // get several readings in the same second
      for (num = 0; num < time_checks; num++)
        gettimeofday (&unix_time[num], NULL);

      same_second = TRUE; // now look at all readings to make sure they are in the same second
      for (num = 1; num < time_checks; num++)
        if (unix_time[num - 1].tv_sec != unix_time[num].tv_sec)
          same_second = FALSE;
    } // get several readings in the same second

  // **** IMPORTANT ****
  // The gettimeofday call takes longer than 1uS to execute.  If it ever becomes as fast or faster than 1uS, the
  // following code will have to be updated.

  for (num = 1; num < time_checks; num++)
    if ((unix_time[num].tv_usec - unix_time[num - 1].tv_usec) <= 1)
#ifdef PHASE_EXEC_LIB
      return ((eV_epif_timer::valid ()) ? (type_epif) : (type_cpu_10ms));
#else
      return (type_cpu_10ms);
#endif

#ifdef PHASE_EXEC_LIB
  return ((eV_epif_timer::valid ()) ? (type_epif) : (type_cpu_1us));
#else
  return (type_unknown);
#endif
} // eV_timer::determine_timer_type


//*** eV_timer::initialize ***************************************************************************************************//

boolean eV_timer::initialize (void)

{ // eV_timer::initialize
  return (boolean)((timer_type = determine_timer_type ()) != type_unknown);
} // eV_timer::initialize


//*** eV_timer::now **********************************************************************************************************//

eVt_time eV_timer::now (void)

{ // eV_timer::now
  switch (timer_type)
    { // switch
      case type_unknown : return (0.0);

      case type_cpu_10ms :
      case type_cpu_1us :
        { // cpu timer types
          struct timeval unix_time;

          gettimeofday (&unix_time, NULL);
          return (double (unix_time.tv_sec) + double (unix_time.tv_usec * 1.0E-6));
        } // cpu timer types
#ifdef PHASE_EXEC_LIB
      case type_tpa2 : return (0.0); // should never happen for DS tester types
      case type_epif : return (eV_epif_timer::read ());
#else
      case type_tpa2 : return (0.0); // should never happen if not in EXEC_LIB
      case type_epif : return (0.0); // should never happen if not in EXEC_LIB
#endif
    } // switch
    return((eVt_time)0.0);
} // eV_timer::now


//*** eV_timer::read *********************************************************************************************************//

eVt_time eV_timer::read (void)

{ // eV_timer::read (void)
  if (timer_running)
    { // timer is running
      eVt_time last_reference = reference_time;
      return (value += ((reference_time = now ()) - last_reference));
    } // timer is running
  else
    return (value);
} // eV_timer::read (void)

//*** overload ***//

//*** eV_timer::set **********************************************************************************************************//

eVt_time eV_timer::set (eVt_time time)

{ // eV_timer::set
  reference_time = now ();
  return (value = time);
} // eV_timer::set


//*** eV_timer::start ********************************************************************************************************//

eVt_time eV_timer::start (void)

{ // eV_timer::start (void)
  if (timer_running)
    { // timer is already running
      eVt_time last_reference = reference_time;
      return (value += ((reference_time = now ()) - last_reference));
    } // timer is already running
  else
    { // timer was stopped
      timer_running = TRUE;
      reference_time = now ();
      return (value);
    } // timer was stopped
} // eV_timer::start (void)

//*** overload ***//


//*** eV_timer::stop *********************************************************************************************************//

eVt_time eV_timer::stop (void)

{ // eV_timer::stop
  if (timer_running)
    { // timer is running
      timer_running = FALSE;
      return (value += (now () - reference_time));
    } // timer is running
  else
    return (value);
} // eV_timer::stop


eVt_timestamp eV_timer::synchro_start (eVt_timestamp timestamp)

{ // eV_timer::synchro_start (timestamp)
  if (timer_running)
    { // timer is already running
      eVt_time last_reference = reference_time;
      value += ((reference_time = timestamp.value) - last_reference);
      return (timestamp);
    } // timer is already running
  else
    { // timer was stopped
      timer_running = TRUE;
      reference_time = timestamp.value;
      return (timestamp);
    } // timer was stopped
} // eV_timer::synchro_start (timestamp)

//*** overload ***//

eVt_timestamp eV_timer::synchro_start (eVt_time time)

{ // eV_timer::synchro_start (time)
  eVt_timestamp output_timestamp;

  timer_running = TRUE;
  value = time;
  output_timestamp.value = reference_time = now ();
  return (output_timestamp);
} // eV_timer::synchro_start (time)

//*** overload ***//

eVt_timestamp eV_timer::synchro_start (eVt_timestamp timestamp, eVt_time time)

{ // eV_timer::synchro_start (timestamp, time)
  timer_running = TRUE;
  value = time;
  reference_time = timestamp.value;
  return (timestamp);
} // eV_timer::synchro_start (timestamp, time)


//*** eV_timer::synchro_stop *************************************************************************************************//

eVt_timestamp eV_timer::synchro_stop (void)

{ // eV_timer::synchro_stop (void)
  eVt_timestamp output_timestamp;

  output_timestamp.value = now ();

  if (timer_running)
    { // timer is running
      timer_running = FALSE;
      value += (output_timestamp.value - reference_time);
    } // timer is running

  return (output_timestamp);
} // eV_timer::synchro_stop (void)

//*** overload ***//

eVt_timestamp eV_timer::synchro_stop (eVt_timestamp timestamp)

{ // eV_timer::synchro_stop (timestamp)
  if (timer_running)
    { // timer is running
      timer_running = FALSE;
      value += (timestamp.value - reference_time);
    } // timer is running

  return (timestamp);
} // eV_timer::synchro_stop (timestamp)


//*** eV_timer::text *********************************************************************************************************//

const char* eV_timer::text (void)

{ // eV_timer::text (void)
  return (text (read ()));
} // eV_timer::text (void)

//*** overload ***//

const char* eV_timer::text (eVt_time time)

{ // eV_timer::text (time)
  char  buffer[25];

  int   hours   = (int) (time / 3600.0);
  int   minutes = (int) ((time - (hours * 3600)) / 60.0);
  float seconds = time - (hours * 3600) - (minutes * 60);

  sprintf (buffer, "%.1d:%.2d:%09.6f", hours, minutes, seconds);
  return (EV_Buffer::Submit (buffer));
} // eV_timer::text (time)


