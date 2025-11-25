////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      ProfilerTimer.hxx
// Created:     Feb 28, 2007
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              02/28/07  rst  Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: 
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(PROFILERTIMER_HXX)
#define PROFILERTIMER_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************
#include "EV_StrBase.hxx"
#include "string_typedefs.hxx"
#include <stdlib.h>
#include <set>

namespace LTXC
{
    extern __thread bool bProfilerTimerEnabled;
}

// IMPORT -- LOCAL LIBRARIES ***************************************************

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

class BaseSymbol;            // base symbol object
class EVe_BaseEtic;          // base etic object
class Expr;                  // expression object

class ProfilerTimer
{
   public:
      ProfilerTimer( void );

      ProfilerTimer( const char*         the_description,
                     const char*         the_filename,
                     int                 the_linenumber,
                     const BaseSymbol*   the_object,
                     const char*         the_comment  = NULL,
                     unsigned            the_end_user = 0xFFFFFFF,
                     bool                the_enabled = true
                   );                     // construct with information

      ProfilerTimer( const char*         the_description,
                     const char*         the_filename,
                     int                 the_linenumber,
                     const BaseSymbol*   the_object,
                     const char*         the_comment,
                     int                 the_id,
                     unsigned            the_end_user = 0xFFFFFFF,
                     bool                the_enabled = true
                   );                     // construct with information

      ProfilerTimer( const char*         the_description,
                     const char*         the_filename,
                     int                 the_linenumber,
                     const EVe_BaseEtic* the_object,
                     const char*         the_comment  = NULL,
                     unsigned            the_end_user = 0xFFFFFFF,
                     bool                the_enabled = true
                   );                     // construct with information

      ProfilerTimer( const char*         the_description,
                     const char*         the_filename,
                     int                 the_linenumber,
                     const Expr*         the_object,
                     const char*         the_comment  = NULL,
                     unsigned            the_end_user = 0xFFFFFFF,
                     bool                the_enabled = true
                   );                     // construct with information

      ProfilerTimer( const char*         the_description,
                     const char*         the_filename,
                     int                 the_linenumber,
                     int                 the_object,
                     const char*         the_comment  = NULL,
                     unsigned            the_end_user = 0xFFFFFFF,
                     bool                the_enabled = true
                   );                     // construct with information

      ProfilerTimer( const char*         the_description,
                     const char*         the_filename,
                     int                 the_linenumber,
                     const char*         the_comment,
                     unsigned            the_end_user = 0xFFFFFFF,
                     bool                the_enabled = true
                   );                     // construct with information

      ~ProfilerTimer( void );

      bool is_empty( void ) const;    // check if empty information

      const char*     dscp( void ) const;              // get the description
      const char*     file( void ) const;              // get the filename
      int             line( void ) const;              // get the linenumber
      unsigned int   instance_number( void ) const;   // get the instance number
      const void*     object( void ) const;            // get the object
      const char*     comment( void ) const;           // get the comment
      unsigned        end_user( void ) const;
      bool            enabled() const;                 // true if this timer is enabled, false if not

      static bool isEnabled( void ) { return my_unique_enable_flag; }
      static bool isEnableInstrumentCollection () { return my_enable_instrument_collection; }
      static void enable( void ) { my_unique_enable_flag = true; }
      static void disable( void ) { my_unique_enable_flag = false; }
      static void enableInstrumentCollection( bool enable_flag ) { my_enable_instrument_collection = enable_flag; }
      static bool enableProfileMCL() { return my_enable_profile_mcl; }
      static void addGlobalInstrumentList (const char* instruments);
      static void clearGlobalInstrumentList ();
      static const char* getGlobalInstrumentList ();

   private:
      enum tag_enum { UNKNOWN, ETIC, SYMBOL, EXPR, STRING };

      void add_an_event_to_list( bool        the_entry,
                                 const char* the_comment  = NULL,
                                 bool        the_id_given = false,
                                 int         the_id = 0 );

      const char*     my_description;      // description of the region
      const char*     my_filename;         // filename of region being described
      int             my_linenumber;       // line where region is being described
      unsigned int   my_instance_number;  // instance number of the object
      const void*     my_object;           // object of the region
      tag_enum        my_tag;              // tag of the object
      char*           my_comment;          // comment of the region
      unsigned        my_end_user;         // Profiler for end_user usage
      bool            my_enabled;          // Bool to enable or disable this specific timer

      static bool my_unique_enable_flag;   // true enabled
      static bool my_enable_profile_mcl; // True when LTXC_UT_PROFILER is set
      static bool my_enable_instrument_collection;
      static EV_RefString my_globalInstrumentList;
};

// FUNCTION & PROCEUDRE DECLARATION ********************************************

// INLINE DEFINITIONS **********************************************************
inline ProfilerTimer::ProfilerTimer( void )
   : my_description( 0 ),
     my_filename( 0 ),
     my_linenumber( 0 ),
     my_instance_number( 0 ),
     my_object( 0 ),
     my_tag( UNKNOWN ),
     my_comment(),
     my_end_user( false ),
     my_enabled( true )
{
   // we only want to run this from the main thread
   if (!LTXC::bProfilerTimerEnabled)
      return;
} // ProfilerTimer::ProfilerTimer */

//------------------------------------------------------------------------------
inline ProfilerTimer::ProfilerTimer( const char*       the_description,
                                     const char*       the_filename,
                                     int               the_linenumber,
                                     const BaseSymbol* the_object,
                                     const char*       the_comment,
                                     unsigned          the_end_user,
                                     bool              the_enabled
                                   )
   : my_description( the_description ),
     my_filename( the_filename ),
     my_linenumber( the_linenumber ),
     my_instance_number( 0 ),
     my_object( the_object ),
     my_tag( SYMBOL ),
     my_comment( NULL ),
     my_end_user( the_end_user ),
     my_enabled( the_enabled )
{
   // we only want to run this from the main thread
   if (!LTXC::bProfilerTimerEnabled)
        return;
   if( enabled() ) add_an_event_to_list( true, the_comment );
} // ProfilerTimer::ProfilerTimer */

//------------------------------------------------------------------------------
inline ProfilerTimer::ProfilerTimer( const char*       the_description,
                                     const char*       the_filename,
                                     int               the_linenumber,
                                     const BaseSymbol* the_object,
                                     const char*       the_comment,
                                     int               the_id,
                                     unsigned          the_end_user,
                                     bool              the_enabled
                                   )
   : my_description( the_description ),
     my_filename( the_filename ),
     my_linenumber( the_linenumber ),
     my_instance_number( 0 ),
     my_object( the_object ),
     my_tag( SYMBOL ),
     my_comment( NULL ),
     my_end_user( the_end_user ),
     my_enabled( the_enabled )
{
   // we only want to run this from the main thread
   if (!LTXC::bProfilerTimerEnabled)
        return;
   if( enabled() ) add_an_event_to_list( true, the_comment, true, the_id );
} // ProfilerTimer::ProfilerTimer */

//------------------------------------------------------------------------------
inline ProfilerTimer::ProfilerTimer( const char*         the_description,
                                     const char*         the_filename,
                                     int                 the_linenumber,
                                     const EVe_BaseEtic* the_object,
                                     const char*         the_comment,
                                     unsigned            the_end_user,
                                     bool                the_enabled
                                   )
   : my_description( the_description ),
     my_filename( the_filename ),
     my_linenumber( the_linenumber ),
     my_instance_number( 0 ),
     my_object( the_object ),
     my_tag( ETIC ),
     my_comment( NULL ),
     my_end_user( the_end_user ),
     my_enabled( the_enabled )
{
   // we only want to run this from the main thread
   if (!LTXC::bProfilerTimerEnabled)
        return;
   if( enabled() ) add_an_event_to_list( true, the_comment );
} // ProfilerTimer::ProfilerTimer */

//------------------------------------------------------------------------------
inline ProfilerTimer::ProfilerTimer( const char*         the_description,
                                     const char*         the_filename,
                                     int                 the_linenumber,
                                     const Expr*         the_object,
                                     const char*         the_comment,
                                     unsigned            the_end_user,
                                     bool                the_enabled
                                   )
   : my_description( the_description ),
     my_filename( the_filename ),
     my_linenumber( the_linenumber ),
     my_instance_number( 0 ),
     my_object( the_object ),
     my_tag( EXPR ),
     my_comment( NULL ),
     my_end_user( the_end_user ),
     my_enabled( the_enabled )
{
   // we only want to run this from the main thread
   if (!LTXC::bProfilerTimerEnabled)
        return;
   if( enabled() ) add_an_event_to_list( true, the_comment );
} // ProfilerTimer::ProfilerTimer */

//------------------------------------------------------------------------------
inline ProfilerTimer::ProfilerTimer( const char*       the_description,
                                     const char*       the_filename,
                                     int               the_linenumber,
                                     int               /*  the_object  */,
                                     const char*       the_comment,
                                     unsigned          the_end_user,
                                     bool              the_enabled
                                   )
   : my_description( the_description ),
     my_filename( the_filename ),
     my_linenumber( the_linenumber ),
     my_instance_number( 0 ),
     my_object( 0 ),
     my_tag( UNKNOWN ),
     my_comment( NULL ),
     my_end_user( the_end_user ),
     my_enabled( the_enabled )
{
   // we only want to run this from the main thread
   if (!LTXC::bProfilerTimerEnabled)
        return;
   if( enabled() ) add_an_event_to_list( true, the_comment );
} // ProfilerTimer::ProfilerTimer */

//------------------------------------------------------------------------------
inline ProfilerTimer::ProfilerTimer( const char* the_description,
                                     const char* the_filename,
                                     int         the_linenumber,
                                     const char* the_comment,
                                     unsigned    the_end_user,
                                     bool        the_enabled
                                   )
   : my_description( the_description ),
     my_filename( the_filename ),
     my_linenumber( the_linenumber ),
     my_instance_number( 0 ),
     my_object( 0 ),
     my_tag( STRING ),
     my_comment( NULL ),
     my_end_user( the_end_user ),
     my_enabled( the_enabled )
{
   // we only want to run this from the main thread
   if (!LTXC::bProfilerTimerEnabled)
        return;
   if( enabled() ) add_an_event_to_list( true, the_comment );
} // ProfilerTimer::ProfilerTimer */

//------------------------------------------------------------------------------
inline ProfilerTimer::~ProfilerTimer( void )
{
   // we only want to run this from the main thread
   if (!LTXC::bProfilerTimerEnabled)
        return;
   if( enabled() ) add_an_event_to_list( false, NULL );
} // ProfilerTimer::~ProfilerTimer */

//------------------------------------------------------------------------------
inline bool ProfilerTimer::is_empty( void ) const
{
   return( bool(( my_description == 0 ) || ( my_description[0] == 0 )));
} // ProfilerTimer::is_empty */

//------------------------------------------------------------------------------
inline const char* ProfilerTimer::dscp( void ) const
{
   return ( my_description ? my_description : "" );
} // ProfilerTimer::dscp */

//------------------------------------------------------------------------------
inline const char* ProfilerTimer::file( void ) const
{
   return ( my_filename ? my_filename : "" );
} // ProfilerTimer::file */

//------------------------------------------------------------------------------
inline int ProfilerTimer::line( void ) const
{
   return my_linenumber;
} // ProfilerTimer::line */

//------------------------------------------------------------------------------
inline unsigned int ProfilerTimer::instance_number( void ) const
{
   return my_instance_number;
} // ProfilerTimer::instance_number */

//------------------------------------------------------------------------------
inline const void* ProfilerTimer::object( void ) const
{
   return my_object;
} // ProfilerTimer::object */

//------------------------------------------------------------------------------
inline const char* ProfilerTimer::comment( void ) const
{
   return my_comment;
} // ProfilerTimer::comment */

//------------------------------------------------------------------------------
inline unsigned ProfilerTimer::end_user( void ) const
{
   return my_end_user;
} // ProfilerTimer::end_user */

//------------------------------------------------------------------------------
inline bool ProfilerTimer::enabled( void ) const
{
   return isEnabled() && my_enabled;
} // ProfilerTimer::end_user */

inline const char* ProfilerTimer::getGlobalInstrumentList ()
{
    return my_globalInstrumentList.getSafeString();
}

inline void ProfilerTimer::addGlobalInstrumentList (const char* the_instrument_list)
{
    my_globalInstrumentList = the_instrument_list;
}

inline void ProfilerTimer::clearGlobalInstrumentList ()
{
    my_globalInstrumentList = NULL;
}

//------------------------------------------------------------------------------
#endif // PROFILERTIMER_HXX
