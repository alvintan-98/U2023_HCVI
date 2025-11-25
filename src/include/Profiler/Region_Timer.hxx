////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      Region_Timer.hxx
// Created:     Oct 30, 1996
//
// Description: The class, Region_Timer, provides the user with a way of
//              analyzing the performance of their program.  At run-time, a very
//              large array is filled with timer values and pointers to Region
//              Timer Information objects.  This very large array is RT_List
//              object called event.  The array, event, can be reset for
//              re-analyzing the performance.  When resetting, the information
//              in the array is wiped out.  Hence, unable to retrieve it.
//
// History:     Date           Comments
//              --------  ---  -------------------------------------------------
//              10/30/96  rst  Initial implementation by rajanee
//              08/31/98  rst  Modify so it can be compiled under BUILD_PREP.
//______________________________________________________________________________
//
// NOTES:       The class, Region_Timer, never copies the string.  Just do the
//              pointer copier.  A caution must be taken in implementing this
//              class.
//______________________________________________________________________________
//
// Definition for member functions for Region_Timer class:
//    constructor      creates a Region_Timer object.  You must supply
//                     arguments, the list of arguments are as follows: 
//                        description
//                        filename
//                        linenumber
//                        base symbol object / base etic object / expr object.
//                     The object will be created from those arguments, and
//                     added to the event array.  The ENTRY is provided and the
//                     start time is recorded when creating a Region_Timer 
//                     object.  The description given must not be a null pointer
//                     nor an empty string.
//
//    destructor       creates an EXIT event and stores in the event array.  The
//                     stop time is recorded when exiting from the region being
//                     measured.
//
//    set_event        sets an EVENT event and stores in the event array.  The
//                     time is stamped when calling this function.  The
//                     description given must not be a null pointer nor an empty
//                     string.
//
//    is_enable        checks if the region timer is being enabled or disabled.
//
//    is_empty         checks if the Region_Timer is an empty information,
//                     i.e. the description is neither a null pointer nor an
//                     empty string.
//
//    enable           enables the region timer.
//
//    disable          disables the region timer.
//
//    reset            resets the event array, not destroying it.
//
//    dscp             returns the description of the region information.
//
//    file             returns the filename of the region informaiton.
//
//    line             returns the line number.
//
//    instance_number  returns the instance number.
//
//    object           returns the object.
//
//    tag_name         returns the name of the object -- UNKNOWN, ETIC, SYMBOL,
//                     or EXPRESSION
//
//    total_instance_number   returns the total number of instance this class
//                            created.
//
//    operator <<      prints out the Region Timer information.
//______________________________________________________________________________
//
// Other functions and procedures:
//    region_timer_list           returns the event array.
//
//    enable_autoprofiler         interface to enable the region timer without
//                                declaring the region timer object.
//
//    disable_autoprofiler        interface to disable the region timer without
//                                declaring the region timer object.
//
//    reset_autoprofiler          interface to reset the region timer without
//                                declaring the region timer object.
//
//    is_enable_autoprofiler      returns TRUE if and only if the AutoProfiler
//                                is enabled.
//
//    is_empty_autoprofiler       returns TRUE if and only if the AutoProfiler's
//                                region timer list is empty, i.e. no events
//
//    get_starttime_autoprofiler  returns the start time of the first event in
//                                the region timer array.  The time that the
//                                first event in the list occurred.
//
//    show_event_list             shows the whole event list as a sequence of
//                                event being occurred.
//
//    show_nested_level           shows the whole event list as a nested level
//                                of event being measured.
//
//    is_argument_enable_autoprofiler  returns non-zero if one of the argument
//                                     is -profile.
//
//    to_enable_autoprofiler      to enable the autoprofiler from one of the
//                                argument list.  The argument is -profile.  If
//                                -profile <filename>, write the result into
//                                that file as well.
//
//    to_transfer_autoprofiler_tofile  to write the result to the <filename>
//                                     given in the argument list from the
//                                     to_enable_autoprofiler().  The filename
//                                     will be appened by .<the_process> given
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/primitives/Profiler/Region_Timer.cxx
//
////////////////////////////////////////////////////////////////////////////////

#ifndef REGION_TIMER_HXX
#define REGION_TIMER_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

//#include <primitives.h>
//#include <mtplib/ev_iostream.hxx>
#include <Profiler/ProfilerControl.hxx>
#include <Profiler/ProfilerTimer.hxx>

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

class BaseSymbol;            // base symbol object
class EVe_BaseEtic;          // base etic object
class Expr;                  // expression object

class Region_Timer
// A timer for a region.
{
   public:
      // this constructor is for viewing the region timer measured, not for
      // recording 
      Region_Timer( void );              // viewing purpose
      Region_Timer( const char*         the_description,
                    const char*         the_filename,
                    int                 the_linenumber,
                    const BaseSymbol*   the_object,
                    const char*         the_comment  = NULL,
                    unsigned            the_end_user = ProfilerWho::InternalUsed
                  );                     // construct with information

      Region_Timer( const char*         the_description,
                    const char*         the_filename,
                    int                 the_linenumber,
                    const EVe_BaseEtic* the_object,
                    const char*         the_comment  = NULL,
                    unsigned            the_end_user = ProfilerWho::InternalUsed
                  );                     // construct with information

      Region_Timer( const char*         the_description,
                    const char*         the_filename,
                    int                 the_linenumber,
                    const Expr*         the_object,
                    const char*         the_comment  = NULL,
                    unsigned            the_end_user = ProfilerWho::InternalUsed
                  );                     // construct with information

      Region_Timer( const char*         the_description,
                    const char*         the_filename,
                    int                 the_linenumber,
                    int                 the_object,
                    const char*         the_comment  = NULL,
                    unsigned            the_end_user = ProfilerWho::InternalUsed
                  );                     // construct with information

      Region_Timer( const char*         the_description,
                    const char*         the_filename,
                    int                 the_linenumber,
                    const char*         the_comment,
                    unsigned            the_end_user = ProfilerWho::InternalUsed
                  );                     // construct with information

      ~Region_Timer( void );

      void set_event( const char*     the_description,
                      const char*     the_filename,
                      int             the_linenumber,
                      unsigned        the_end_user = ProfilerWho::InternalUsed
                    );                   // set timer for an event

      bool is_empty( void ) const;    // check if empty information

      const char*     dscp( void ) const;              // get the description
      const char*     file( void ) const;              // get the filename
      int             line( void ) const;              // get the linenumber
      unsigned int   instance_number( void ) const;   // get the instance number
      const void*     object( void ) const;            // get the object
      EV_RefString    comment( void ) const;           // get the comment
      unsigned        end_user( void ) const;
   private:
      enum tag_enum { UNKNOWN, ETIC, SYMBOL, EXPR, STRING };

      void add_an_event_to_list( bool the_entry, const char* the_comment = NULL );
      void add_event_event_to_list( const char* the_description,
                                    const char* the_filename,
                                    int         the_linenumber,
                                    unsigned    the_end_user = ProfilerWho::InternalUsed );
      bool isSameThread();

      const char*     my_description;      // description of the region
      const char*     my_filename;         // filename of region being described
      int             my_linenumber;       // line where region is being described
      unsigned int   my_instance_number;  // instance number of the object
      const void*     my_object;           // object of the region
      tag_enum        my_tag;              // tag of the object
      EV_RefString    my_comment;          // comment of the region
      unsigned        my_end_user;         // Profiler for end_user usage
}; // class Region_Timer

// FUNCTION & PROCEUDRE DECLARATION ********************************************

std::ostream& operator<<( std::ostream& os, const Region_Timer& the_info );
std::ostream& operator<<( std::ostream& os, const Region_Timer* the_info );

// INLINE DEFINITIONS **********************************************************
inline Region_Timer::Region_Timer( void )
   : my_description( 0 ),
     my_filename( 0 ),
     my_linenumber( 0 ),
     my_instance_number( 0 ),
     my_object( 0 ),
     my_tag( UNKNOWN ),
     my_comment(),
     my_end_user( false )
{
   // we only want to run this from the main thread
   if (!LTXC::bProfilerTimerEnabled)
        return;
} // Region_Timer::Region_Timer */

//------------------------------------------------------------------------------
inline Region_Timer::Region_Timer( const char*       the_description,
                                   const char*       the_filename,
                                   int               the_linenumber,
                                   const BaseSymbol* the_object,
                                   const char*       the_comment,
                                   unsigned          the_end_user
                                 )
   : my_description( the_description ),
     my_filename( the_filename ),
     my_linenumber( the_linenumber ),
     my_instance_number( 0 ),
     my_object( the_object ),
     my_tag( SYMBOL ),
     my_comment(),
     my_end_user( the_end_user )
{
   // we only want to run this from the main thread
   if (!LTXC::bProfilerTimerEnabled)
        return;
   if (ProfilerControl::isEnabled() && isSameThread())
   {
      my_instance_number = ProfilerControl::updateInstanceNumber();
      add_an_event_to_list( true, the_comment );
   } // if enabled
} // Region_Timer::Region_Timer */

//------------------------------------------------------------------------------
inline Region_Timer::Region_Timer( const char*         the_description,
                                   const char*         the_filename,
                                   int                 the_linenumber,
                                   const EVe_BaseEtic* the_object,
                                   const char*         the_comment,
                                   unsigned            the_end_user
                                 )
   : my_description( the_description ),
     my_filename( the_filename ),
     my_linenumber( the_linenumber ),
     my_instance_number( 0 ),
     my_object( the_object ),
     my_tag( ETIC ),
     my_comment(),
     my_end_user( the_end_user )
{
   // we only want to run this from the main thread
   if (!LTXC::bProfilerTimerEnabled)
        return;
   if (ProfilerControl::isEnabled() && isSameThread())
   {
      my_instance_number = ProfilerControl::updateInstanceNumber();
      add_an_event_to_list( true, the_comment );
   } // if enabled
} // Region_Timer::Region_Timer */

//------------------------------------------------------------------------------
inline Region_Timer::Region_Timer( const char*         the_description,
                                   const char*         the_filename,
                                   int                 the_linenumber,
                                   const Expr*         the_object,
                                   const char*         the_comment,
                                   unsigned            the_end_user
                                 )
   : my_description( the_description ),
     my_filename( the_filename ),
     my_linenumber( the_linenumber ),
     my_instance_number( 0 ),
     my_object( the_object ),
     my_tag( EXPR ),
     my_comment(),
     my_end_user( the_end_user )
{
   // we only want to run this from the main thread
   if (!LTXC::bProfilerTimerEnabled)
        return;
   if (ProfilerControl::isEnabled() && isSameThread())
   {
      my_instance_number = ProfilerControl::updateInstanceNumber();
      add_an_event_to_list( true, the_comment );
   } // if enabled
} // Region_Timer::Region_Timer */

//------------------------------------------------------------------------------
inline Region_Timer::Region_Timer( const char*       the_description,
                                   const char*       the_filename,
                                   int               the_linenumber,
                                   int               /*  the_object  */,
                                   const char*       the_comment,
                                   unsigned          the_end_user
                                 )
   : my_description( the_description ),
     my_filename( the_filename ),
     my_linenumber( the_linenumber ),
     my_instance_number( 0 ),
     my_object( 0 ),
     my_tag( UNKNOWN ),
     my_comment(),
     my_end_user( the_end_user )
{
   // we only want to run this from the main thread
   if (!LTXC::bProfilerTimerEnabled)
        return;
   if (ProfilerControl::isEnabled() && isSameThread())
   {
      my_instance_number = ProfilerControl::updateInstanceNumber();
      add_an_event_to_list( true, the_comment );
   } // if enabled
} // Region_Timer::Region_Timer */

//------------------------------------------------------------------------------
inline Region_Timer::Region_Timer( const char* the_description,
                                   const char* the_filename,
                                   int         the_linenumber,
                                   const char* the_comment,
                                   unsigned    the_end_user
                                 )
   : my_description( the_description ),
     my_filename( the_filename ),
     my_linenumber( the_linenumber ),
     my_instance_number( 0 ),
     my_object( 0 ),
     my_tag( STRING ),
     my_comment(),
     my_end_user( the_end_user )
{
   // we only want to run this from the main thread
   if (!LTXC::bProfilerTimerEnabled)
        return;
   if (ProfilerControl::isEnabled() && isSameThread())
   {
      my_instance_number = ProfilerControl::updateInstanceNumber();
      add_an_event_to_list( true, the_comment );
   } // if enabled
} // Region_Timer::Region_Timer */

//------------------------------------------------------------------------------
inline Region_Timer::~Region_Timer( void )
{
   // we only want to run this from the main thread
   if (!LTXC::bProfilerTimerEnabled)
        return;
   if (ProfilerControl::isEnabled() && (my_instance_number > 0))
      add_an_event_to_list( false, NULL );
} // Region_Timer::~Region_Timer */

//------------------------------------------------------------------------------
inline void Region_Timer::set_event( const char* the_description,
                                     const char* the_filename,
                                     int         the_linenumber,
                                     unsigned    the_end_user
                                   )
{
   if (ProfilerControl::isEnabled() && (my_instance_number > 0))
      add_event_event_to_list( the_description, the_filename, the_linenumber,
                               the_end_user );
} // Region_Timer::set_event */

//------------------------------------------------------------------------------
inline bool Region_Timer::is_empty( void ) const
{
   return( bool(( my_description == 0 ) || ( my_description[0] == 0 )));
} // Region_Timer::is_empty */

//------------------------------------------------------------------------------
inline const char* Region_Timer::dscp( void ) const
{
   return ( my_description ? my_description : "" );
} // Region_Timer::dscp */

//------------------------------------------------------------------------------
inline const char* Region_Timer::file( void ) const
{
   return ( my_filename ? my_filename : "" );
} // Region_Timer::file */

//------------------------------------------------------------------------------
inline int Region_Timer::line( void ) const
{
   return my_linenumber;
} // Region_Timer::line */

//------------------------------------------------------------------------------
inline unsigned int Region_Timer::instance_number( void ) const
{
   return my_instance_number;
} // Region_Timer::instance_number */

//------------------------------------------------------------------------------
inline const void* Region_Timer::object( void ) const
{
   return my_object;
} // Region_Timer::object */

//------------------------------------------------------------------------------
inline EV_RefString Region_Timer::comment( void ) const
{
   return my_comment;
} // Region_Timer::comment */

//------------------------------------------------------------------------------
inline unsigned Region_Timer::end_user( void ) const
{
   return my_end_user;
} // Region_Timer::end_user */

//------------------------------------------------------------------------------
#endif // REGION_TIMER_HXX
