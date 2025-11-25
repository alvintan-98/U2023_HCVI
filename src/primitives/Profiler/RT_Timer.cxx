////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      RT_Timer.cxx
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
//                        rst  Adding ev_GetTime() for phase BULID_PREP.
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <sys/time.h>

#include <time.h>
#include <unistd.h>

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <Profiler/ProfilerControl.hxx>

using namespace std;

// CONSTANT DECLARATION ********************************************************

double RT_Timer::my_stamp = 0.0;

// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************
void RT_Timer::updateStampTime( double the_time )
{
   my_stamp = the_time;
}

//------------------------------------------------------------------------------
extern void header_for_nestcount(std::ostream&os);
void RT_Timer::displayHeader( ostream& os, RT_Timer::TimeType the_type )
{
   if( the_type == ELAPSED_ALL )
   {
      if( !ProfilerControl::PUTControl::enabled() )
      {
         os << HeaderString( ELAPSED_START )
            << HeaderString( ELAPSED_STOP )
            << HeaderString( ELAPSED_TIME );
      }
      else
      {
         os << HeaderString( MINIMUM_TIME )
            << HeaderString( MEAN_TIME )
            << HeaderString( STDDEV );
         header_for_nestcount(os);
      }
   }
   else
      os << HeaderString( the_type );
}

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
double RT_Timer::timeEngNotion( double the_time, const char* the_unit )
{
   if( the_unit == NULL ) return the_time;
   switch( the_unit[0] )
   {
      case 'a': return ( the_time / 1e-18 );
      case 'f': return ( the_time / 1e-15 );
      case 'p': return ( the_time / 1e-12 );
      case 'n': return ( the_time / 1e-9 );
      case 'u': return ( the_time / 1e-6 );
      case 'm': return ( the_time / 1e-3 );
      case 'K': return ( the_time / 1e3 );
      case 'M': return ( the_time / 1e6 );
      case 'G': return ( the_time / 1e9 );
      case 'T': return ( the_time / 1e12 );
      case 'P': return ( the_time / 1e15 );
      case 'E': return ( the_time / 1e18 );
      default:  break;
   }

   return the_time;
}

//------------------------------------------------------------------------------
double RT_Timer::get_time( RT_Timer::TimeType the_type ) const
{
   switch( the_type )
   {
      case SHOW_START:    return get_start();
      case SHOW_STOP:     return get_stop();
      case ELAPSED_START: return elapsed_start();
      case ELAPSED_STOP:  return elapsed_stop();
      case ELAPSED_TIME:  return elapsed();
      default:            break;
   }

   return 0.0;
}

//------------------------------------------------------------------------------
ostream& RT_Timer::displayTime( ostream& os, RT_Timer::TimeType the_type ) const
{
   if( the_type == ELAPSED_ALL )
      return ( os << getTimeString( ELAPSED_START )
                  << getTimeString( ELAPSED_STOP )
                  << getTimeString( ELAPSED_TIME ) );

   return ( os << getTimeString( the_type ));
}

//------------------------------------------------------------------------------
ostream& operator<<( ostream& os, const RT_Timer* the_time )
// PURPOSE: prints out the RT_Timer information.  If start time exists, prints
//          start time, stop time and elapsed time.  The stop time and elapsed
//          time are printed if both start time and stop time exist.  If no
//          start time exists, time stamp is printed.
// RECEIVE: os   - output stream where the region timer time is to be shown.
//          time - a region timer timer information.
// OUTPUT:       xx.xxxxx    xx.xxxxx    xx.xxxxx     OR   xxxxxx.xxxxx
{
   if( the_time == 0 ) return os;
   return operator<<( os, *the_time );
} // overload operator<< for RT_Timer */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
/*-------------------------------------------
	ev_GetTime()
  -------------------------------------------*/
double
ev_GetTime ()
{
   double Ret = 0;

   struct timeval value;
   if (gettimeofday(&value, NULL) == 0)
      Ret = ((double) value.tv_sec + ((double) value.tv_usec * 1e-6));

   return Ret;
}				       /* ev_GetTime() */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
