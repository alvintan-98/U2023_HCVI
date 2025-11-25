////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      ProfilerSetup.hxx
// Created:     Feb 11, 2007
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              02/11/07  rst  Initial implementation by rajanee
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/primitives/Profiler/ProfilerSetup.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(PROFILERSETUP_HXX)
#define PROFILERSETUP_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <envdebug/ENVDebugOptionData.hxx>
#include <Profiler/ProfilerControl.hxx>

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

// This is a command line interface for AutoProfiler
class ProfilerSetup
{
   public:
      ProfilerSetup( int argc = 0, const char** argv = NULL );
      ~ProfilerSetup( void );

      const ENVDebugOptionData& data( void ) const { return my_data; }
      bool  setupControl( void );

      static EV_RefString help( bool the_detail = false );

      static bool toEnable( const ProfilerWhere& the_where );
      static bool toDisable( void );
      static bool toPresent( const ProfilerSetup& the_ps );
      static bool toPresent( const ProfilerWhere& the_where,
                             const ProfilerHow&   the_how );
      static bool toReset( void );

   private:
      bool parsing( void );
      bool parseMode( void );
      bool parseWhere( bool the_enable );
      bool parseHow( bool the_setting );
      bool parseTime( void );

      bool howHelper( bool                 the_setting,
                      ProfilerHow::HowType the_type,
                      const char*          the_argv );

      bool updateReport( void );
      static EV_RefString updateWhere( const ProfilerWhere& the_where );
      static EV_RefString updateHow( const ProfilerHow& the_how );

      ENVDebugOptionData my_data;
      bool               my_help;

      bool               my_modeGiven;
      EVX_PROFILER_MODE  my_mode;

      bool               my_pathGiven;
      bool               my_pathClear;
      const char*        my_path;

      bool               my_fileGiven;
      bool               my_fileClear;
      const char*        my_file;

      bool               my_nameGiven;
      bool               my_nameClear;
      const char*        my_name;

      bool               my_start;
      bool               my_stop;
      bool               my_reset;
      bool               my_show;
      bool               my_reverse;

      RT_Timer           my_time;
      const char*        my_startTime;
      const char*        my_stopTime;

      bool               my_unitGiven;
      bool               my_unitClear;
      const char*        my_unit;

      bool               my_precisionGiven;
      const char*        my_precisionStr;
      int                my_precision;

      bool               my_whereGiven;
      ProfilerWhere      my_where;
      bool               my_howGiven;
      ProfilerHow        my_how;

      EV_RefString       my_whereStr;
      EV_RefString       my_howStr;
};


// FUNCTION & PROCEUDRE DECLARATION ********************************************

// INLINE DEFINITIONS **********************************************************

//------------------------------------------------------------------------------

#endif // PROFILERSETUP_HXX
