////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2006
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      ShmLeak.cxx
// Created:     Oct 27, 2006
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              10/27/06  rst  Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include "4gl/envdebug/DebugOptions/DbgFilename.hxx"
#include "ShmLeak.hxx"
#include <StrForFormat.hxx>

// CONSTANT DECLARATION ********************************************************

const char* ShmLeak::m_command  = "ShmLeak";
ShmLeak*    ShmLeak::m_instance = NULL;

// GLOBAL VARIABLE DECLARATION *************************************************

extern char* tr_program_name;
static ENVDebugOptionCallback ShmLeakCallback( ShmLeak::CommandName(),
                                        ShmLeak::EnableFeature,
                                        ShmLeak::Parse,
                                        ShmLeak::EnableFeature,
                                        ShmLeak::HelpOptions,
                                        ShmLeak::HelpDescription,
                                        ShmLeak::HelpDetails,
                                        ShmLeak::Status,
                                        NULL,
                                        ShmLeak::Reset,
                                        true,
                                        true );

// CLASS IMPLEMENTATION ********************************************************

EV_RefString ShmLeak::HelpOptions( void )
{
   return "[off] [program | test]";
} // ShmLeak::HelpOptions */

//------------------------------------------------------------------------------
EV_RefString ShmLeak::HelpDescription( void )
{
   return "Turns on the shared memory leaking feature.";
} // ShmLeak::HelpDescription */

//------------------------------------------------------------------------------
EV_RefString ShmLeak::HelpDetails( void )
{
   return( "When the shared memory leak feature is turned on, for each "
           "individual test, a result regarding a memory usage will be display "
           "as well as the differences before the test executed and after the "
           "test has been executed. By default, the output will go where the "
           "'Test Method Stdout' has been directed from the I/O Streams Setup "
           "dialog in optool.  This is usually the DataViewer.  You can redirect "
           "the " + EV_RefString( ShmLeak::m_command ) +
           " output to a file by using the '" +
           ENVDebugOptionCallback::CmdName + SPACE +
           DbgFilename::CommandName() + "' command.\n" +

           ENVDebugOptionCallback::OptLine +
           ENVDebugOptionCallback::TabChar +
           "off turn off the feature." +

           ENVDebugOptionCallback::OptLine +
           ENVDebugOptionCallback::TabChar +
           "program turn on the feature for the whole program execution" +

           ENVDebugOptionCallback::OptLine +
           ENVDebugOptionCallback::TabChar +
           "test turn on the feature for the individual test execution" +

           "" );
} // ShmLeak::HelpDetails */

//------------------------------------------------------------------------------
bool ShmLeak::EnableFeature( ENVDebugOptionData& t_option )
{
   ShmLeakCallback.SetEnabled();
   ShmLeak::instance();
   return( m_instance ? Parse( t_option, OptionStartup ) : false );
} // ShmLeak::EnableFeature */

//------------------------------------------------------------------------------
bool ShmLeak::Status( EV_RefString& t_status )
{
   if( !isEnabled() ) return false;
   t_status = "on";
   switch( m_instance->m_mode )
   {
      case EVX_PROFILER_TEST:
         t_status += " test";
         break;

      case EVX_PROFILER_PROGRAM:
         t_status += " program";
         break;
   }

   return true;
} // ShmLeak::Status */

//------------------------------------------------------------------------------
bool ShmLeak::isEnabled( void )
{
   return ShmLeakCallback.IsEnabled() && m_instance && m_instance->m_enable;
} // ShmLeak::isEnabled */

//------------------------------------------------------------------------------
ShmLeak* ShmLeak::instance( void )
{
   if( m_instance == NULL )
   {
      m_instance = ( ShmLeak* )EV_DebugShmemCore::FindSection( CommandName() );
      if( m_instance == NULL )
         m_instance = ( ShmLeak* )EV_DebugShmemCore::SetSection( CommandName(),
                                                                 new ShmLeak() );
   }

   return m_instance;
} // ShmLeak::instance */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
ShmLeak::ShmLeak( void )
   : m_enable( false ),
     m_memory( 0 ),
     m_mode( EVX_PROFILER_TEST ),
     m_name()
{} // ShmLeak::ShmLeak */

//------------------------------------------------------------------------------
bool ShmLeak::Parse( ENVDebugOptionData&     t_option,
                     ENVDebugOptionParseMode t_mode )
{
   const char*       argv = t_option.GetArg();
   bool              done = false;
   bool              on   = true;
   EVX_PROFILER_MODE mode = EVX_PROFILER_TEST;
   while( argv && !done )
   {
      if( strcmp( argv, "off" ) == 0 )
         on = false;

      else if( strcmp( argv, "test" ) == 0 )
         mode = EVX_PROFILER_TEST;

      else if( strcmp( argv, "program" ) == 0 )
         mode = EVX_PROFILER_PROGRAM;

      else
         done = true;

      if( !done ) argv = t_option.NextArg();
   }

   if( t_mode != OptionSyntaxCheck )
   {
      m_instance->m_enable = on;
      m_instance->m_mode   = mode;
   }
   return true;
} // ShmLeak::Parse */

//------------------------------------------------------------------------------
bool ShmLeak::setMemoryUsage( const char the_name[], EVX_PROFILER_MODE the_mode )
{
   if( !isEnabled() ) return false;
   if( m_instance->m_mode == the_mode )
   {
      m_instance->m_name   = the_name;
      m_instance->m_memory = EV_SharedMemory::AllocatedMemorySize();
   }
   return true;
} // ShmLeak::setMemoryUsage */

//------------------------------------------------------------------------------
EV_RefString ShmLeak::displayMemoryLeak( EVX_PROFILER_MODE the_mode )
{
   if( !isEnabled() ) return "";
   return m_instance->showLeak( the_mode );
} // ShmLeak::displayMemoryLeak */

//------------------------------------------------------------------------------
EV_RefString ShmLeak::showLeak( EVX_PROFILER_MODE the_mode )
{
   EV_RefString str;
   if( m_enable && ( m_mode == the_mode ))
   {
      unsigned int mem = EV_SharedMemory::AllocatedMemorySize();
      str.sprintf( "%-20.20s  %-15u  %-15u  %10d", m_name.getSafeString(),
                   m_memory, mem, int(mem) - int(m_memory) );
   }
   return str;
}
//==============================================================================
#include <Profiler/ProfilerControl.hxx>
std::pair<int, EV_RefString> ProfilerControl::startup( const char the_filename[], EVX_PROFILER_MODE the_mode )
{
#if defined(PHASE_ENV_DEBUG)
   ShmLeak::setMemoryUsage( the_filename, the_mode );
#endif

   return doingStartup( the_filename, the_mode );
}

//------------------------------------------------------------------------------
void ProfilerControl::done( const std::pair<int, EV_RefString> & the_data,
                            EVX_PROFILER_MODE   the_mode,
                            bool                the_programEnd,
                            double elapsed )
{
   doneWprofiler( the_data, the_mode, the_programEnd, elapsed );

#if defined(PHASE_ENV_DEBUG)
   ENVDebugOption::displayResult( ShmLeak::displayMemoryLeak( the_mode ) );
#endif
   ENVDebugOption::EOTestSummary();
}

// This parent class deals with data storage for the WholeProgramProfilerWrapper and IndividualTestProfilerWrapper
// classes below.
// It stores the elapsed time, used by the AutoSummary data, and the 'filename' used by ProfilerControl::startup and ProfilerControl::done
ProfilerWrapper::ProfilerWrapper() : startTime(ev_GetTime()), elapsedTime()
{
    if (TR_DEBUG_PROD( PROFILER, BIT_4, FALSE))
        ProfilerWho::UpdateMyWho (ProfilerWho::InternalUsed);
     else
        ProfilerWho::UpdateMyWho (ProfilerWho::my_envVariableWho); // otherwise default to the setting that came from the environment variable
}
void ProfilerWrapper::setElapsedTime()
{
   elapsedTime = ev_GetTime() - startTime;
   ProfilerControl::setLastElapsedTime(elapsedTime);
   ProfilerControl::setLastStartTime(startTime);
}
ProfilerWrapper::~ProfilerWrapper()
{
   startTime = ev_GetTime();
}

std::pair<int, EV_RefString> & ProfilerWrapper::put_data()
{
   static std::pair<int, EV_RefString> * _instance = NULL;
   return _instance ? *_instance : *(_instance = new std::pair<int, EV_RefString>());
}

// PUT implementation

WholeProgramProfilerWrapper::WholeProgramProfilerWrapper() : ProfilerWrapper()
{
   if( ProfilerControl::PUTControl::current_runs() == 0 )
   {
      std::pair<int, EV_RefString> startup_data = ProfilerControl::startup( "Total", EVX_PROFILER_PROGRAM );
      if( ProfilerControl::PUTControl::enabled() )
      {
         setPutData(startup_data);
         ProfilerControl::PUTControl::enable_collection(true);
      }
      else
         setData(startup_data);
   }
   else
   {
      // PUT runs after the first
      // Things to do: reset iterator to start
      ProfilerControl::PUTControl::reset_iterator();
      ProfilerControl::PUTControl::enable_collection(true);
   }
}

WholeProgramProfilerWrapper::~WholeProgramProfilerWrapper()
{
   // Started with run '0' so increment first
   bool enabled = ProfilerControl::PUTControl::enabled();
   if( enabled )
   {
      ProfilerControl::PUTControl::enable_collection(false);
      // If this was the first run, reserve the vectors in the RT_Nodes
      if( ProfilerControl::PUTControl::current_runs() == 0 )
         ProfilerControl::PUTControl::reserve_times();
      // Otherwise, verify we got to the end of all the events logged by the profiler
      else
         ProfilerControl::PUTControl::check_iterator();

      // PUT runs before the last
      ProfilerControl::PUTControl::increment_runs();
   }
   // If PUT is not enabled or we're done with the last run, finish profiling and reset the iterator/current run count
   if( !enabled || 
        ProfilerControl::PUTControl::last_run() )
   {
      setElapsedTime();
      ProfilerControl::done( enabled ? getPutData() : getData(), EVX_PROFILER_PROGRAM, true, getElapsedTime() );
      ProfilerControl::PUTControl::reset();
   }
}

IndividualTestProfilerWrapper::IndividualTestProfilerWrapper(const EV_RefString & displayName) : ProfilerWrapper()
{
   setData(ProfilerControl::startup( displayName, EVX_PROFILER_TEST ));
}

IndividualTestProfilerWrapper::~IndividualTestProfilerWrapper()
{
   setElapsedTime();
   ProfilerControl::done( getData(), EVX_PROFILER_TEST, false, getElapsedTime() );
}
