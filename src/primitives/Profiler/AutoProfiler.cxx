////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1997
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      AutoProfiler.cxx
// Created:     Jan 30, 1997
//
// Description: 
//
// History:     Date        Comments
//              --------    ----------------------------------------------------
//              01/30/97    Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <errno.h>

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include "GhostExec.hxx"
#include "TestProg.hxx"
#include "Profiler/Region_Timer.hxx"
#include "AutomateProfiler.hxx"
#include "UTLErrorHandlerSA.hxx"
#include "mtplib/ev_iostream.hxx"
#include "include/UTLErrorHandlerEnum.hxx"
#include "include/statement_id.h"
#include "StrForFormat.hxx"
#include <sstream>

using namespace std;

namespace {
    EV_RefString internalWFName;
}

// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************
static void retrieve_start_N_stop( const char str[],
                                   double& start,
                                   double& stop
                                 )
// PURPOSE: Retrieve start and stop time from a string given.  Both start time
//          and stop time are separated by whitespace.
// RECEIVE: str   - string containing start time and stop time.
//          start - storage for start time
//          stop  - storage for stop time
{
   char** ptr = new char*;            // for second section of string
   errno = 0;
   double result = strtod( str, ptr );
   if( errno == 0 ) start = result;

   errno = 0;
   result = strtod( *ptr, ptr );
   if( errno == 0 ) stop = result;

   delete ptr;
} // retrieve_start_N_stop */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//                              RUN IN EV EXEC ONLY
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
void processing_profiler( msgstruct& msg_local )
// PURPOSE: Processing the message given to do the appropriate action.
// RECEIVE: msg - structure containing more than 5 different fields.  There are
//                5 fields in this structure needed -- param1, param2, param3,
//                param4, and data.
//       param1 - integer > 0 if and only if action is to enable AutoProfiler,
//                and that integer represents which processor to enable.
//       param2 - integer > 0 if and only if action is to disable AutoProfiler.
//                and that integer represents which processor to disable.
//       param3 - integer > 0 if and only if action is to reset AutoProfiler.
//                and that integer represents which processor to reset.
//       param4 - integer > 0 if action is
//                   1. to transfer the region timer list
//                   2. to show the region timer list as it is stored
//                OR 3. to show the region timer list as a level of functions.
//                and that integer represents which processor to do the action.
//       data   - If param4 > 0, data field is the name of the waveform if the
//                action is to transfer or the time frame if the action is to
//                show the regiont timer list.
// NOTE: Currently each param can have value 0 to 3, which is set by 4
//       functions -- enable_profiler, disable_profiler, reset_profiler, and
//       transfer_profiler -- above.  The exception is in param4.  The value of
//       "0 to 3" + _LIMIT in param4 is to distinguish between the type of
//       actions param4 can carry out, as indicated in param4 argument.  Those
//       values "0, 1, 2, or 3" are the representation of processor.
{
   TR_DEBUG2( GHOST, BIT_30, FALSE, "processing_profiler data = (%x,%s))",
              msg_local.data.dref(), msg_local.data.to_cmd_line());

   if( msg_local.param1 )
   {
      EV_CURTP->set_profiler_status(( int )PROFILER_START );
      if( !ProfilerControl::toEnable( EV_CURTP->get_profiler_tctpa() ))
         cerr << "HEY!! no processor given for enabling AutoProfiler" << endl;
   }

   else if( msg_local.param2 )
   {
      ProfilerControl::toDisable();
      EV_CURTP->set_profiler_status(( int )PROFILER_IDLE );
   }

   else if( msg_local.param3 )
   {
      EV_CURTP->set_profiler_status(( int )PROFILER_RESET );
      ProfilerControl::toReset();
      EV_CURTP->set_profiler_status(( int )PROFILER_IDLE );
   }

   else if( msg_local.param4 )
   {
      BaseSharedString* temp = ( BaseSharedString* )msg_local.data.dref();
      EV_String str( temp->GetString() );
      double start = -1, stop = -1;
      retrieve_start_N_stop( str, start, stop );

      RT_Timer time( start, stop );
      bool ascending = true;
      if( str.found( ProfilerControl::ReverseString )) ascending = false;

      int pos = str.locate( ProfilerControl::PrecisionString );
      if( pos >= 0 )
      {
         int value = strtol( str.getSafeString() + pos + strlen( ProfilerControl::PrecisionString ),
                             NULL, 10 );
         if( value ) RT_Timer::updatePrecision( value );
      }

      pos = str.locate( ProfilerControl::UnitGivenString );
      if( pos >= 0 )
      {
         pos += strlen( ProfilerControl::UnitGivenString );
         while( str.found( ' ', pos )) pos++;
         RT_Timer::updateUnit(( pos >= 0 ) ? str.getSafeString() + pos : "" );
      }

      SharedMemory::lock shmLock;
      ProfilerControl::toPresent( EV_CURTP->get_profiler_tctpa(),
                                  msg_local.param4,
                                  EV_CURTP->get_profiler_file(),
                                  EV_CURTP->get_profiler_path(),
                                  internalWFName,
                                  ascending,
                                  time );
      EV_CURTP->Notify( EV_TP_NT_PROFILER );
   }
} // processing_profiler

bool ProfilerControl::isInstanced()
{
   SharedMemory::lock shmLock;
   return (tr_sp ? tr_sp->isInstanced() : false);
}

std::string ProfilerControl::instanceName()
{
   SharedMemory::lock shmLock;
   return (tr_sp ? tr_sp->tester_name : "");
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
bool ProfilerControl::updatePathnameNwfName( void )
{
   SharedMemory::lock shmLock;
   if(( EV_CURTP->get_profiler_mode() != EVX_PROFILER_TEST ) &&
      ( EV_CURTP->get_profiler_mode() != EVX_PROFILER_PROGRAM ))
      return my_how.isSet( ProfilerHow::DO_HTML );

   my_pathname = EV_CURTP->get_profiler_path();
    {
        // if string's first char is "/", it's coming from miuserver
        if (EV_CURTP->get_profiler_name() && EV_CURTP->get_profiler_name()[0] == '/')
        {
            profilerStartStringInstanced = EV_CURTP->get_profiler_name();
            my_wfName = "DefaultProfiler";
        }
        else
            my_wfName   = EV_CURTP->get_profiler_name();
        internalWFName = my_wfName;
    }
   my_how      = EV_CURTP->get_profiler_presentation();

   unsigned precision = EV_CURTP->get_profiler_precision();
   if( precision ) RT_Timer::updatePrecision( precision );

   const char* unit = EV_CURTP->get_profiler_unit();
   if( unit && unit[0] ) RT_Timer::updateUnit( unit );

   return true;
} // autoprofiler_setup */

//------------------------------------------------------------------------------
std::pair<int, EV_RefString> ProfilerControl::doingStartup( const char        the_filename[],
                                                            EVX_PROFILER_MODE the_mode )
{
   std::pair<int, EV_RefString> retVal;

   const char * filename = the_filename;

   // SPR149506
   // Run the auto profiler summary info collection for both modes
   // instance() creates the summary instance data to output later
   // chkNadd_test creates an entry for this event (Total for whole program or the test for individual test)
   if( EV_CURTP->get_profiler_mode() == EVX_PROFILER_TEST ||
       EV_CURTP->get_profiler_mode() == EVX_PROFILER_PROGRAM )
   {
      retVal.first = AutoProfilerTestSummary::instance( my_run )->chkNadd_test( the_filename );
      filename = AutoProfilerTestSummary::get_name(retVal.first);
      if( filename == NULL ) filename = the_filename;
   }

   if( EV_CURTP->get_profiler_mode() == the_mode )
   {
       if( my_run.hasString() ) 
           retVal.second = my_run + SLASH + filename;

      // To enable all processes
      ProfilerControl::toReset();
      ProfilerControl::toEnable( EV_CURTP->get_profiler_tctpa() );
   }

   return retVal;
} // doingProfilerStartup */

//------------------------------------------------------------------------------
void ProfilerControl::doneWprofiler( const std::pair<int, EV_RefString> & the_data,
                                     EVX_PROFILER_MODE   the_mode,
                                     bool                the_programEnd,
                                     double elapsed )
{
    try
    {
    const EV_RefString & the_fullname = the_data.second;

   ProfilerHow how( EV_CURTP->get_profiler_presentation() );
   if (how.isSet(ProfilerHow::DO_FUNC))
       how += (ProfilerHow::DO_CALLS | ProfilerHow::DO_TIMES | ProfilerHow::DO_NAMES);

   if( EV_CURTP->get_profiler_mode() == the_mode )
   {
      ProfilerControl::toPresent( EV_CURTP->get_profiler_tctpa(),
                                  how - ProfilerHow::DO_HTML,
                                  the_fullname,
                                  "",
                                  ProfilerControl::my_wfName,
                                  false );

   }
   // If we have collected anything, store the summary data
   if( !isEmpty() )
      AutoProfilerTestSummary::set_time( the_data.first, elapsed );

   if( the_programEnd )
   {

          if (how.isSet( ProfilerHow::DO_SUMMARY ))
          {
      AutoProfilerTestSummary::show_summarize( NULL, ProfilerList::NONE, 1,
                                               EV_CURTP->GetProgName(),
                                               how );
      AutoProfilerTestSummary::reset();
          }
          my_infoWritten = false;
          //
          // if we were doing performance testing set the result so that the unit test infrastructure can see it.
          if (how.isSet( ProfilerHow::DO_VALIDATE ))
          {
              const char* resultValue = ProfilerControl::PUTControl::get_validation_result() ? "PASS" : "FAIL";
              EV_CURTP->set_expr("TestProgData.PUTResult", resultValue);
          }
       }
    }
    catch (std::exception &e)
    {
        stringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " exception: " << e.what();
        UTL_ReportError (UTL_ERR_INTERNAL, errMsg.str().c_str());
   }
} // doneWProfiler */

void ProfilerControl::cleanupProfiler()
{
   AutoProfilerTestSummary::reset();
   my_infoWritten = false;
}

//------------------------------------------------------------------------------
void ProfilerControl::updateShmemSegment( void )
{
   // Print Segment Size:
   my_head.concatSprintf( "Segment Size: %d MB\n",
                          EV_SharedMemory::SegmentSize() / 1048576 );
}

//------------------------------------------------------------------------------

void ProfilerControl::PUTControl::setup()
{
   bool enabled = ProfilerControl::PUTControl::enabled();
   bool enable_stats = EV_CURTP->get_profiler_enable_statistics();
   size_t runs = EV_CURTP->get_profiler_sample_size();
   EVX_PROFILER_MODE mode = EV_CURTP->get_profiler_mode();
   ProfilerHow how(EV_CURTP->get_profiler_presentation());
   if (enable_stats && getenv("LTXC_UT_PROFILER")) // backdoor method to enable PUT testing
   {
       cout << "Enabling performance unit testing." << endl;
       how += ProfilerHow::DO_COLLECT | ProfilerHow::DO_VALIDATE | ProfilerHow::DO_XML | ProfilerHow::DO_SUMMARY;
       EV_CURTP->set_profiler_presentation((unsigned int)how);
   }
   ProfilerTimer::enableInstrumentCollection(how.isSet(ProfilerHow::DO_COLLECT));

   // Enable PUT if mode == PROGRAM && is not already enabled &&
   // PUT mode enabled in profiler settings &&
   // PUT mode has # of runs set in profiler settings
   // Only run if # runs > 1, otherwise stats don't work
   if( !enabled && mode == EVX_PROFILER_PROGRAM && enable_stats && runs > 1)
   {
      ProfilerControl::PUTControl::enable(true, runs);
   }
   // Otherwise, if PUT should be disabled, disable it
   else if( !enable_stats || runs <= 1 || mode != EVX_PROFILER_PROGRAM )
      ProfilerControl::PUTControl::enable(false, 0);

   my_site_count = EV_CURTP -> GetSelectedSites ().NumberOfSites();
   ProfilerControl::PUTControl::set_prog_name(EV_CURTP->GetProgName());
}

//------------------------------------------------------------------------------

void OutputEVCURTPSystemInfo(EV_RefString & str)
{
   if( !EV_CURTP )
      return;
   const char * name = EV_CURTP->GetProgName();
   if( name )
      str.concatSprintf( "Program Name: %s\n", name );

   double tpLoad = EV_CURTP->evTestProgLoadTime();
   double ptLoad = EV_CURTP->evPatternLoadTime();
   double rsLoad = EV_CURTP->evTimingResolveTime();

   str.concatSprintf("Program Load: %.4fs\n", tpLoad);
   str.concatSprintf("Pattern Load: %.4fs\n", ptLoad);
   str.concatSprintf("Resolve Load: %.4fs\n", rsLoad);

   ev_SiteInfo &SelectedSites = EV_CURTP -> GetSelectedSites ();
   ev_SiteIterator Iter (&SelectedSites);

   // Output selected sites to the info file for PTE usage
   std::stringstream sitesData;
   sitesData << "       Sites: ";
   ev_SiteNumber site = Iter.Start ();
   sitesData << "SITE_" << site;

   for (site = Iter.Next (); Iter.Done () == FALSE; site = Iter.Next ()) 
   {
      sitesData << ", SITE_" << site;
   }
   str.concatSprintf("%s\n", sitesData.str().c_str());
}

struct SetupSystemInfoAppend
{
    SetupSystemInfoAppend()
    {
        ProfilerControl::SystemInfoAppendList()["EVCURTP"] = OutputEVCURTPSystemInfo;
    }
    ~SetupSystemInfoAppend()
    {
        ProfilerControl::SystemInfoAppendList().erase("EVCURTP");
    }
};

static SetupSystemInfoAppend setupAppendInstance;


//==============================================================================
