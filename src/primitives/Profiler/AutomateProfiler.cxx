////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2002
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      AutomateProfiler.cxx
// Created:     Apr 19, 2002
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              04/19/02  rst  Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <unistd.h>
#include <sys/swap.h>
#include <signal.h>
#include <errno.h>
#include <fstream>
#include <sstream>
#include <ctime>

#include <sys/types.h>
#include <sys/sysinfo.h>
#include <sys/utsname.h>
#include <libcpuid.h>

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <StrForFormat.hxx>
#include <stdlib.h>
#include "AutomateProfiler.hxx"
// #include <format>
#include <cmath>
#include <chrono>

using namespace std;
using namespace LTXC;

// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

AutoProfilerTestSummary* AutoProfilerTestSummary::my_summary = NULL;

// CLASS IMPLEMENTATION ********************************************************
AutoProfilerTestSummary::AutoProfilerTestSummary( const EV_RefString& the_path)
   : my_path( the_path ),
     my_max_length( 0 ),
     my_list(),
     my_sort( PointerKeeper<TestResult>::NO_DELETE ),
     my_names()
{}

//------------------------------------------------------------------------------
int AutoProfilerTestSummary::chkNadd_test( const char* the_name )
{
   if( my_summary == NULL ) return 0;
   if(( the_name == NULL ) || ( the_name[0] == 0 )) return 0;
   return my_summary->lookupNadd( the_name );
} // AutoProfilerTestSummary::chkNadd_test */

//------------------------------------------------------------------------------
int AutoProfilerTestSummary::lookupNadd( const char* the_name )
{
   int pos = -1;
   for( int ii = 0; ( pos < 0 ) && ( ii <= my_names.get_last() ); ii++ )
      if( my_names[ii] && ( strcmp( my_names[ii]->my_name, the_name ) == 0 ))
      {
         char buffer[1024] = "";
         sprintf( buffer, "%s.%02d", the_name, my_names[ii]->my_instance );
         pos = my_list.add_pointer_address( new TestResult( buffer ));
         my_names[ii]->my_instance++;
      }

   if( pos < 0 )
   {
      pos = my_list.add_pointer_address( new TestResult( the_name ));
      my_names.add_pointer_address( new NameInstance( my_list[pos]->my_name ));
   }

   unsigned len = strlen( my_list[pos]->my_name );
   if( my_max_length < len ) my_max_length = len;
   return pos;
} // AutoProfilerTestSummary::lookupNadd */

//------------------------------------------------------------------------------
int AutoProfilerTestSummary::set_time( int the_pos, double the_time )
{
   if(( my_summary == NULL ) || ( the_pos < 0 )) return 0;
   my_summary->my_list[the_pos]->my_time = the_time;
   return 1;
} // AutoProfilerTestSummary::set_time */

//------------------------------------------------------------------------------
const char* AutoProfilerTestSummary::get_name( int the_pos )
{
   return((( my_summary == NULL ) || ( the_pos < 0 ))
          ? NULL
          : my_summary->my_list[the_pos]->my_name );
} // AutoProfilerTestSummary::get_name */

//------------------------------------------------------------------------------
void AutoProfilerTestSummary::show_summarize( const char*              the_file,
                                              ProfilerList::SortedENUM the_sort,
                                              bool                     the_ascending,
                                              const char*              the_program,
                                              const ProfilerHow&       the_how )
{
   if( my_summary == NULL ) return;
   const char* file = the_file;
   if(( file == NULL ) || ( file[0] == 0 )) file = "AutoProfilerSummary";
   bool csv = the_how.isSet(ProfilerHow::GENERATE_CSV);
   my_summary->pretty_print( file, the_sort, the_ascending, the_program, the_how, csv );
} // AutoProfilerTestSummary::summarize */

//------------------------------------------------------------------------------
int AutoProfilerTestSummary::sorting( ProfilerList::SortedENUM the_sort,
                                      bool                     the_ascending )
{
   my_sort.remove_all_pointers();
   for( int ii = 0; ii <= my_list.get_last(); ii++ )
   {
      TestResult* info = my_list[ii];
      if( info && info->my_name && info->my_name[0] )
      {
         int index = lookup_list( info, the_sort, the_ascending );
         if( index >= 0 )
            my_sort.addto_pointer_address( index, info );
         else
            my_sort.add_pointer_address( info );
      }
   }
   return 1;
} // AutoProfilerTestSummary::sorting */

//------------------------------------------------------------------------------
void AutoProfilerTestSummary::pretty_print( const char*              the_file,
                                            ProfilerList::SortedENUM the_sort,
                                            bool                     the_ascending,
                                            const char*              the_program,
                                            const ProfilerHow&       the_how,
                                            bool                     generate_csv  )
{
   EV_RefString filename;
   if( my_path.hasString() && ( the_file && the_file[0] ))
      filename = my_path + SLASH + the_file;

   ProfilerList::SortedENUM start = (( the_sort > ProfilerList::NONE )
                                     ? the_sort : ProfilerList::NAMES );
   ProfilerList::SortedENUM stop  = (( the_sort > ProfilerList::NONE )
                                     ? the_sort : ProfilerList::TIMES );
   if (generate_csv)
   {
       start = stop = ProfilerList::NONE;
   }
   for( ProfilerList::SortedENUM ii = start; ( int )ii <= ( int )stop;
        ii = ( ProfilerList::SortedENUM )((( int )ii ) + 1 ))
   {
      sorting( ii, ( ( the_sort != ProfilerList::NONE )
                     ? the_ascending
                     : bool( ii != ProfilerList::TIMES )));

       if (the_how.isOneSet())
      {
           if (filename.hasString())
           {
               EV_RefString file(filename + ProfilerHow::extension(ProfilerList::HowValue(ii), generate_csv));
               ofstream os(file);
         if (generate_csv)
             RT_Timer::enterCsvMode();
               display_result(os, the_program);
         if (generate_csv)
             RT_Timer::exitCsvMode();
         os.close();
      }
      else
               display_result(cout, the_program);
       }

      if( the_how.isSet( ProfilerHow::DO_HTML ) && filename.hasString() &&
          (( the_sort > ProfilerList::NONE ) || ( ii == ProfilerList::TIMES )))
         {
            EV_RefString file( filename +
                               ProfilerHow::extension( ProfilerHow::DO_HTML ));
            ofstream os( file );
            display_html( os, the_program, the_how );
            os.close();
         }
   }
} // AutoProfilerTestSummary::pretty_print */

//------------------------------------------------------------------------------
int AutoProfilerTestSummary::lookup_list( const TestResult*        the_info,
                                          ProfilerList::SortedENUM the_sort,
                                          bool                     the_ascending )
{
   char*  info_name = NULL;
   double info_time = 0.0;

   switch( the_sort )
   {
      case ProfilerList::TIMES: info_time = the_info->my_time; break;
      case ProfilerList::NAMES: info_name = the_info->my_name; break;
      default: break;
   }

   for( int ii = 0; ii <= my_sort.get_last(); ii++ )
   {
      const TestResult* sort = my_sort[ii];
      double       sort_time = 0.0;
      char*        sort_name = NULL; 

      if( sort )
      {
         switch( the_sort )
         {
            case ProfilerList::TIMES: sort_time = sort->my_time; break;
            case ProfilerList::NAMES: sort_name = sort->my_name; break;
            default: break;
         }

         if( the_ascending )
            switch( the_sort )
            {
               case ProfilerList::TIMES:
                  if( info_time < sort_time ) return ii;
                  break;
               case ProfilerList::NAMES:
                  if( strcmp( info_name, sort_name ) < 0 ) return ii;
                  break;
               default: break;
            }
         else
            switch( the_sort )
            {
               case ProfilerList::TIMES:
                  if( info_time > sort_time ) return ii;
                  break;
               case ProfilerList::NAMES:
                  if( strcmp( info_name, sort_name ) > 0 ) return ii;
                  break;
               default: break;
            }
      } // if
   } // for ii

   return -1;
} // AutoProfilerTestSummary::lookup_list */

//==============================================================================
// Helpers:

std::string GetCPUBrandString()
{
    // See: http://libcpuid.sourceforge.net/documentation.html

    struct cpu_raw_data_t raw;
    struct cpu_id_t data;

    if (!cpuid_present() ||
        cpuid_get_raw_data(&raw) < 0 ||
        cpu_identify(&raw, &data) < 0 ||
        !data.brand_str)
        return "Unknown CPU";

    std::stringstream strm;
    strm << data.brand_str << " x" << sysconf(_SC_NPROCESSORS_ONLN);
    return strm.str();
}

std::string GetRedhatIssueImpl()
{
    std::string release;
    std::ifstream io("/etc/issue");
    if (io.good())
        std::getline(io, release);
    return release;
}

static std::string issue = GetRedhatIssueImpl();

std::string GetRedhatIssue()
{
    return issue;
}

//==============================================================================


ProfilerControl::system_info_append_list_type & ProfilerControl::SystemInfoAppendList()
{
   static system_info_append_list_type * append_list = NULL;
   return *(append_list ? append_list : (append_list = new system_info_append_list_type()));
}

void ProfilerControl::systemInformation( void )
{
   if( my_run.isEmpty() ) return;

   char str[1024] = "";

   // Print Host:
   gethostname( str, sizeof( str ));
   my_head.sprintf( "        Host: %s\n", str );

   struct utsname uname_info;
   if(TEMP_FAILURE_RETRY(uname (&uname_info)) != -1 &&
      uname_info.sysname && uname_info.release)
      my_head.concatSprintf( "          OS: %s (%s)\n", uname_info.sysname, uname_info.release );
   else
      my_head.concatSprintf("           OS: Linux\n");

   std::string issue = GetRedhatIssue();
   if(!issue.empty())
      my_head.concatSprintf("       Issue: %s\n", issue.c_str());

   struct sysinfo linux_info;
   sysinfo( &linux_info );
   unsigned long long amt_ram = linux_info.totalram;
   amt_ram *= linux_info.mem_unit;
   amt_ram >>= 10; // divide by 1024 to get Kilobytes
   my_head.concatSprintf( "         RAM: %u KB\n", amt_ram );

   unsigned long long amt_swap = linux_info.totalswap;
   amt_swap *= linux_info.mem_unit;
   amt_swap >>= 10; // divide by 1024 to get to Kilobytes
   my_head.concatSprintf( "        SWAP: %d KB\n", amt_swap );

   std::string brand_str = GetCPUBrandString();
   my_head.concatSprintf("   Processor: %s\n", brand_str.c_str());

   // Print Envision:
   my_head.concatSprintf( "    Unison: %s\n", ev_GetTargetName() );

   // PUT # of runs:
   if(PUTControl::put_enabled())
      my_head.concatSprintf( "        Runs: %u\n", PUTControl::num_runs());

   updateShmemSegment();

   system_info_append_list_type::iterator it = SystemInfoAppendList().begin(), end = SystemInfoAppendList().end();
   for(; it != end; ++it)
   {
      if(it->second)
         it->second(my_head);
   }

} // system_information */

//------------------------------------------------------------------------------
void ProfilerControl::setup( bool the_dateTimeAppend )
{
   // PUT - past the first run, don't re-run setup
   if( ProfilerControl::PUTControl::current_runs() != 0 )
      return;

   if( !updatePathnameNwfName() ) return;

   AutoProfilerTestSummary::reset();
   if( my_pathname.isEmpty() ) return;

   my_run = my_pathname;
   if (isInstanced())
   {
        my_run.concatSprintf("%s", ProfilerControl::profilerStartStringInstanced.getSafeString());
        my_run.concatSprintf("/%s", instanceName().c_str());
   }
   else if( the_dateTimeAppend )
   {
      time_t s_time = time( NULL );
      tm t;
      struct tm* a_time = localtime_r( &s_time, &t );
      if( a_time )
         my_run.concatSprintf( "/%04d%02d%02d-%02d%02d%02d",
                               a_time->tm_year + 1900,
                               a_time->tm_mon + 1,
                               a_time->tm_mday,
                               a_time->tm_hour,
                               a_time->tm_min,
                               a_time->tm_sec );
   }

   if (my_how.isSet(ProfilerHow::DO_SUMMARY))
   {
       if (access(my_run, R_OK | W_OK | X_OK) == -1)
   {
      static char cmd[4096] = "";
           sprintf(cmd, "mkdir -p %s; chmod 0777 %s",
               my_run.getSafeString(),
                   my_run.getSafeString());
           system(cmd); // run command
       }
   }

   systemInformation();

   std::string processor= GetCPUBrandString();
   uint64_t ram = (size_t)sysconf( _SC_PHYS_PAGES ) * ((size_t)sysconf( _SC_PAGESIZE ) / 1024);
   uint64_t swapSpace = 0;

   string os;
   struct utsname uname_info;
   if (TEMP_FAILURE_RETRY(uname(&uname_info)) != -1 &&
       uname_info.sysname && uname_info.release)
       os = uname_info.release;

   if (my_how.isSet( ProfilerHow::DO_COLLECT ))
       WorkstationSpecifiers::Instance().Initialize(processor, ram, swapSpace, os);
}

//------------------------------------------------------------------------------
void ProfilerControl::generateInfoFile()
{
   if( !my_infoWritten && my_run.hasString() )
   {
      FILE* header_fp = NULL;
      EV_RefString infoname( my_run + SLASH + "info" );
      if(( header_fp = fopen( infoname, "w" )) != NULL )
      {
         my_infoWritten = true;

         // Date in GMT / UTC time

         time_t rawtime;
         struct tm * timeinfo;
         char buffer [80];

         time (&rawtime);
         timeinfo = gmtime (&rawtime);

         strftime (buffer,80,"%Y-%m-%d %X %Z",timeinfo);
         fprintf( header_fp, "        Date: %s\n", buffer);

         fprintf( header_fp, "%s", my_head.getSafeString() );

         // Include uptime and load before run:

         struct sysinfo linux_info;
         sysinfo( &linux_info );
         signed int days  = linux_info.uptime / 86400;
         signed int hours = (linux_info.uptime / 3600) - (days * 24);
         signed int mins  = (linux_info.uptime / 60) - (days * 1440) - (hours * 60);
         fprintf( header_fp, "      Uptime: %d days, %d hours, %d minutes, %ld seconds\n", days, hours, mins, linux_info.uptime % 60);
         double load[3];
         if(getloadavg(load, 3) != -1)
            fprintf( header_fp, "        Load: %.2f, %.2f, %.2f\n", load[0], load[1], load[2]);

         double sec;
         double usec = std::modf(RT_Timer::getStampTime(), &sec) * 1000000;
         timeval tv;
         tv.tv_sec = (long)sec;
         tv.tv_usec = (long)usec;
         timeinfo = localtime (&tv.tv_sec);
         strftime (buffer,80,"%Y-%m-%d %X",timeinfo);
         fprintf( header_fp, "   Run Start: %s.", buffer);
         fprintf( header_fp, "%06d\n", (int)tv.tv_usec);
         fclose( header_fp );
      }
   }
}

//------------------------------------------------------------------------------
bool ProfilerControl::toPresentInHTML_File( void )
{
    if (my_how.isSet(ProfilerHow::DO_SUMMARY))
    {
   AutoProfilerTestSummary::show_summarize( NULL,
                                            ProfilerList::NONE,
                                            my_ascending,
                                            "",
                                            my_how );
   AutoProfilerTestSummary::reset();
    }
   my_infoWritten = false;
   return true;
}

//==============================================================================
