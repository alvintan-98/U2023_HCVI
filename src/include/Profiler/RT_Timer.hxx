////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      RT_Timer.hxx
// Created:     Oct 18, 1996
//
// Description: A timer for the region information which includes
//              1. stamp_time is the time when the object is being created.
//              2. start_time is the start time elapsed from the stamp_time.
//              3. stop_time is the stop time elapsed from the stamp_time.
//
// History:     Date           Comments
//              --------  ---  -------------------------------------------------
//              10/18/96  rst  Initial implementation by rajanee
//              08/31/98  rst  Modify so it can be compiled under BUILD_PREP.
//______________________________________________________________________________
//
// Definition for member functions for Function_Info class:
//    constructor      creates a timer object.  No argument must be given.
//
//    start            starts timing if no argument is given.  Otherwise, set
//                     the start value to the corresponding value given.  The
//                     value given must be the elapsed time from the stamp
//                     time.
//
//    stop             stops timing if no argument is given.  Otherwise, set the
//                     stop value to the corresponding value given.  The value
//                     given must be the elapsed time from the stamp time.
//
//    stamp            stamp the time if no argument is given.  Otherwise, set
//                     the stamp value to the corresponding value given.
//
//    stamp_N_start    set both stamp time and start time.
//
//    get_stamp        returns the time stamped.
//
//    get_start        returns the start time.
//
//    get_stop         returns the stop time.
//
//    elasped          returns the elapsed time if and only if stop timing has
//                     been occurred.  Otherwise, 0 is returned.
//
//    operator =       does the assignment.
//
//    operator ==      checks for equality.
//
//    operator <<      prints out the start time.  If there is stop time, prints
//                     out the stop time and elapsed time.
//______________________________________________________________________________
//
// Other functions and procedures:
//    ev_GetTime         Function declaration for PHASE_TPA.  The
//                       implementation is in
//                          /vobs/src/primitives/ev_GetTime.cxx
//                       Future -- move to primitives.h
//
//    set_time_frame     sets the time frame.
//
//    reset_time_frame   resets the time frame to be -1.
//
//    within_time_frame  returns TRUE if the given argument time is within the
//                       time frame set (above function.)
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/primitives/Profiler/RT_Timer.hxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(RT_TIMER_HXX)
#define RT_TIMER_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include "stdlib.h"
#include "EV_StrBase.hxx"
#include "string_typedefs.hxx"

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

class RT_Timer
// Timer -- start, stop, or stamp.
{
   public:
      enum TimeType { SHOW_NON,
                      SHOW_START,
                      SHOW_STOP,
                      ELAPSED_START,
                      ELAPSED_STOP,
                      ELAPSED_TIME,
                      TOTAL_TIME, // Only for header file
                      ELAPSED_ALL,
                      TOTAL_MINIMUM_TIME,
                      TOTAL_MEAN_TIME,
                      TOTAL_STDDEV,
                      MINIMUM_TIME,
                      MEAN_TIME,
                      STDDEV,
                      COUNT };

      RT_Timer( void );                       // create empty stop watch
      RT_Timer( double the_start, double the_stop = -1.0 );

      void start( void );                         // start timing
      void start( double the_time );              // set start
      void start( const RT_Timer& the_time );     // set start

      void stop( void );                          // stop timing
      void stop( double the_time );               // set stop
      void stop( const RT_Timer& the_time );      // set stop

      void set( double the_start, double the_stop );

      double get_start( void ) const;                    // get start time
      double get_stop( void ) const;                     // get stop time
      double elapsed_start( void ) const;
      double elapsed_stop( void ) const;
      double elapsed( void ) const;                      // get elapsed time
      double get_time( TimeType the_type = ELAPSED_TIME ) const;

      std::ostream& displayTime( std::ostream& os, TimeType the_type = ELAPSED_ALL ) const;
      EV_RefString getTimeString( TimeType the_type) const;

      RT_Timer& operator=( const RT_Timer& the_time );         // assignment
      bool operator==( const RT_Timer& the_time ) const;    // equality

      static double getStampTime( void ) { return my_stamp; }

      static void updateStampTime( double the_time );
      static unsigned getPrecision ();
      static void updatePrecision( unsigned the_value );
      static const EV_RefString & getUnit();
      static void updateUnit( const char* the_unit );
      static void updateDelim ( const char *delim = "" );
      static void displayHeader( std::ostream& os, TimeType the_type = ELAPSED_ALL );
      static EV_RefString engFormat( double      the_time,
                                     bool        the_unitShown = false );
      static void enterCsvMode();
      static void exitCsvMode();

   private:
      static double       timeEngNotion( double the_time, const char* the_unit );
      static EV_RefString HeaderString( TimeType the_type );
      static EV_RefString engFmtHelper( double      the_time,
                                        bool        the_unitShown = false,
                                        const char* the_unitGiven = NULL );


      double my_start_time;         // for start time
      double my_stop_time;          // for stop time

      static double    my_stamp;
}; // class RT_Timer */

// FUNCTION & PROCEUDRE DECLARATION ********************************************

#if defined(PHASE_TPA) || defined(STAND_ALONE)
double ev_GetTime( void );           // hope to be move into primitives.h
#endif // PHASE_TPA || STAND_ALONE */
double get_system_time( void );

std::ostream& operator<<( std::ostream& os, const RT_Timer& the_time );
std::ostream& operator<<( std::ostream& os, const RT_Timer* the_time );

// INLINE DEFINITIONS **********************************************************

inline RT_Timer::RT_Timer( void )
   : my_start_time( -1.0 ),
     my_stop_time( -1.0 )
{} // RT_Timer::RT_Timer */

//------------------------------------------------------------------------------
inline RT_Timer::RT_Timer( double the_start, double the_stop )
   : my_start_time( the_start ),
     my_stop_time( the_stop )
{} // RT_Timer::RT_Timer */
//------------------------------------------------------------------------------

inline void RT_Timer::start( void )
{
   my_start_time = get_system_time(); //- my_stamp_time;
} // RT_Timer::start */

//------------------------------------------------------------------------------

inline void RT_Timer::start( double the_time )
{
   my_start_time = the_time;
} // RT_Timer::start */

//------------------------------------------------------------------------------

inline void RT_Timer::start( const RT_Timer& the_time )
{
   my_start_time = the_time.my_start_time;
} // RT_Timer::start */

//------------------------------------------------------------------------------

inline void RT_Timer::stop( void )
{
   my_stop_time = get_system_time(); //- my_stamp_time;
} // RT_Timer::stop */

//------------------------------------------------------------------------------

inline void RT_Timer::stop( double the_time )
{
   my_stop_time = the_time;
} // RT_Timer::stop */

//------------------------------------------------------------------------------
inline void RT_Timer::stop( const RT_Timer& the_time )
{
   my_stop_time = the_time.my_stop_time;
}

//------------------------------------------------------------------------------
inline void RT_Timer::set( double the_start, double the_stop )
{
   my_start_time = the_start;
   my_stop_time  = the_stop;
}

//------------------------------------------------------------------------------
inline double RT_Timer::get_start( void ) const
{
   return my_start_time;
} // RT_Timer::get_start */

//------------------------------------------------------------------------------

inline double RT_Timer::get_stop( void ) const
{
   return my_stop_time;
} // RT_Timer::get_stop */

//------------------------------------------------------------------------------
inline double RT_Timer::elapsed_start( void ) const
{
   return ( my_start_time - my_stamp );
} // RT_Timer::elasped */

//------------------------------------------------------------------------------
inline double RT_Timer::elapsed_stop( void ) const
{
   return ( my_stop_time - my_stamp );
} // RT_Timer::elasped */

//------------------------------------------------------------------------------
inline double RT_Timer::elapsed( void ) const
{
   return (( my_stop_time > 0 ) ? ( my_stop_time - my_start_time ) : 0 );
} // RT_Timer::elasped */

//------------------------------------------------------------------------------

inline RT_Timer& RT_Timer::operator=( const RT_Timer& the_time )
{
   if( this != &the_time )
   {
      my_start_time = the_time.my_start_time;
      my_stop_time  = the_time.my_stop_time;
   } // if this and time is not pointing to the same location

   return *this;
} // RT_Timer::operator= */

//------------------------------------------------------------------------------

inline bool RT_Timer::operator==( const RT_Timer& the_time ) const
{
   return ((( the_time.my_start_time - 0.001 ) <= my_start_time ) &&
           ( my_start_time <= ( the_time.my_start_time + 0.001 )))
          &&
          ((( the_time.my_stop_time - 0.001 ) <= my_stop_time ) &&
           ( my_stop_time <= ( the_time.my_stop_time + 0.001 )));
} // RT_Timer::operator== */

//------------------------------------------------------------------------------

#endif // RT_TIMER_HXX
