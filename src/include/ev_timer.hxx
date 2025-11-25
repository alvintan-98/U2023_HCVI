#ifndef EV_TIMER_HXX
#define EV_TIMER_HXX

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//                                                                                                                            //
//  The eVt_timestamp class is used to mark a moment in time.  It is the number of seconds since January 1, 1970 UTC.  The    //
//  purpose for having this a separate class compared to simply eVt_time is so that the C++ compiler will protect the user    //
//  from accidentally mixing regular start/stop with synchro_start/synchro_stop.  The timestamp of a timer refers to the      //
//  timestamp when an action was performed on a timer.  Synchronized starting and stopping of timers may be achieved by using //
//  timestamps as references and using synchro_start and synchro_stop.                                                        //
//                                                                                                                            //
//  The eV_timer class is used to implement the timers.  A description is as follows:                                         //
//                                                                                                                            //
//  Private data members                                                                                                      //
//    timer_type                          Specifies timer type for this computer.                                             //
//                                                                                                                            //
//    running                             Status of this timer (running or stopped)                                           //
//                                                                                                                            //
//    reference_time                      Time when the last access to the timer's value was made                             //
//                                                                                                                            //
//    value                               Present value of the timer                                                          //
//                                                                                                                            //
//                                                                                                                            //
//  Public member functions                                                                                                   //
//                                                                                                                            //
//    DebugDump                           Outputs the contents of the timer object to the specified file                      //
//                                                                                                                            //
//    date (void)                         Return text of present time in format: Day Month Date Hour:Minute:Second Year       //
//                                                                                                                            //
//    date (eVt_time)                     Return text of specified time in format: Day Month Date Hour:Minute:Second Year     //
//                                        (Replacement for ev_GetTime (double))                                               //
//                                                                                                                            //
//    delay                               Wait for specified time (short values may use polling while long values may         //
//                                        put the process to sleep)                                                           //
//                                                                                                                            //
//    determine_timer_type                Do tests on the system to determine which type of timer is to be used               //
//                                                                                                                            //
//    eV_timer                            Make a new timer object and set it to the specified time (default 0.0)              //
//                                                                                                                            //
//    initialize                          Routine called from the static initializer                                          //
//                                                                                                                            //
//    now                                 Get the present time (seconds since Jan 1, 1970 UTC) (does not affect timer value)  //
//                                        (Replacement for ev_GetTime (void))                                                 //
//                                                                                                                            //
//    read (void)                         Read the present value of the timer and return it (does not affect running state)   //
//                                                                                                                            //
//    read (eVt_timestamp)                Read the present value of the timer based on specified timestamp and return         //
//                                        the value of the timer (does not affect running state)                              //
//                                                                                                                            //
//    resolution                          Return the resolution of the timer                                                  //
//                                                                                                                            //
//    running                             Returns TRUE if timer is running, FALSE if it is stopped                            //
//                                                                                                                            //
//    set                                 Set the value of the timer to the specified time (does not affect running state)    //
//                                        (default 0.0)                                                                       //
//                                                                                                                            //
//    start (void)                        Start the timer running, return the value of the timer                              //
//                                                                                                                            //
//    start (eVt_time)                    Set timer to specified time, start it running, return the value of the timer        //
//                                                                                                                            //
//    stop                                Stop the timer, return the value of the timer                                       //
//                                                                                                                            //
//    synchro_start (void)                Start the timer running, return the timestamp of the timer                          //
//                                                                                                                            //
//    synchro_start (eVt_timestamp)       Start the timer running based on the specified timestamp, return that timestamp     //
//                                                                                                                            //
//    synchro_start (eVt_time)            Set timer to specified time, start it running, return the timestamp of the timer    //
//                                                                                                                            //
//    synchro_start (eVt_timestamp,                                                                                           //
//                             eVt_time)  Set timer to specified time, start it running based on specified timestamp, return  //
//                                        that timestamp                                                                      //
//                                                                                                                            //
//    synchro_stop (void)                 Stop the timer, return the timestamp of the timer                                   //
//                                                                                                                            //
//    synchro_stop (eVt_timestamp)        Stop the timer based on the specified timestamp, return that timestamp              //
//                                                                                                                            //
//    text (void)                         Return text of timer's value in format: hhhh:mm:ss.ssssss                           //
//                                                                                                                            //
//    text (eVt_time)                     Return text of specified time in format: hhhh:mm:ss.ssssss                          //
//                                                                                                                            //
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


    //  07/16/98  jmd  Added type_glbif




#include <stdio.h>
#include <tr_typedefs.h>

typedef double eVt_time;

class eVt_timestamp
  { // eVt_timestamp
    public:
      eVt_time value;
      eVt_timestamp  (void) : value( 0.0 ) {};
      ~eVt_timestamp (void) {}
  };// eVt_timestamp

class eV_timer
  { // eV_timer
    public:
      enum eVt_timer_type
        { // eVt_timer_type
          type_unknown,
          type_cpu_10ms,
          type_cpu_1us,
          type_tpa2,
          type_epif
          ,type_glbif
        };// eVt_timer_type

             eV_timer       (eVt_time = 0.0);
             ~eV_timer      (void) {}
			 
      static const char*    date                 (eVt_time);
      static const char*    date                 (eVt_time, const char*);
      static boolean        initialize           (void);
      static void           delay                (eVt_time = 0.0);
      static eVt_timer_type determine_timer_type (void);
      static eVt_time       now                  (void);
             eVt_time       read                 (void);
             eVt_time       read                 (eVt_timestamp);
             boolean        running              (void) const;
             eVt_time       set                  (eVt_time = 0.0);
             eVt_time       start                (void);
             eVt_time       start                (eVt_time);
             eVt_time       stop                 (void);
             eVt_timestamp  synchro_start        (eVt_timestamp);
             eVt_timestamp  synchro_start        (eVt_time);
             eVt_timestamp  synchro_start        (eVt_timestamp, eVt_time);
             eVt_timestamp  synchro_stop         (void);
             eVt_timestamp  synchro_stop         (eVt_timestamp);
             const char*    text                 (void);
      static const char*    text                 (eVt_time);

    private:
      static eVt_timer_type timer_type;
             boolean        timer_running;
             eVt_time       reference_time;
             eVt_time       value;
  };// eV_timer

#endif
