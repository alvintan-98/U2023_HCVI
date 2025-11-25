////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      ProfilerControl.cxx
// Created:     Jan 25, 2007
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              01/25/07  rst  Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <Profiler/ProfilerSummary.hxx>
#include <Profiler/ProfilerTimer.hxx>
#include "ProfilerNested.hxx"
#include <StrForFormat.hxx>
#include <sstream>
#include <stdexcept>
#include <Profiler/PUTMeasurements.h>
#include <UTLErrorHandlerSA.hxx>

// GZIP file output support for PUT samples data
/*#include <boost/iostreams/filtering_stream.hpp>
#include <boost/iostreams/device/file.hpp>
#include <boost/iostreams/stream.hpp>
#include <boost/iostreams/concepts.hpp>
#include <boost/iostreams/filter/gzip.hpp>*/

using namespace std;
using namespace LTXC;
// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

int           num_be_threads                = 0;
unsigned      ProfilerWhere::my_everywhere  = 0;

unsigned      ProfilerWho::my_Who = ProfilerWho::EnvironmentType( getenv( "Profiler4Who" ));
unsigned      ProfilerWho::my_envVariableWho = my_Who;


ProfilerHow::HowType ProfilerHow::Ary[] = { ProfilerHow::DO_TIMES,
                                            ProfilerHow::DO_CALLS,
                                            ProfilerHow::DO_NAMES,
                                            ProfilerHow::DO_WFC,
                                            ProfilerHow::DO_LEVEL,
                                            ProfilerHow::DO_LIST,
                                            ProfilerHow::DO_NESTED,
                                            ProfilerHow::DO_FUNC,
                                            ProfilerHow::DO_HTML };

ProfilerWhere ProfilerControl::my_where( 1 );
ProfilerHow   ProfilerControl::my_how( ProfilerHow::DO_ALL );
EV_RefString  ProfilerControl::my_filename;
EV_RefString  ProfilerControl::my_pathname;
RT_Timer      ProfilerControl::my_time_frame;

EV_RefString   ProfilerControl::my_head;
EV_RefString   ProfilerControl::my_run;
EV_RefString   ProfilerControl::my_wfName;
EV_RefString   ProfilerControl::profilerStartStringInstanced;
bool           ProfilerControl::my_infoWritten  = false;
bool           ProfilerControl::my_ascending    = true;

const char*   ProfilerControl::ArgumentName       = "-AutoProfiler";
const char*   ProfilerControl::ReverseString      = " -reverse";
const char*   ProfilerControl::UnitGivenString    = " -unit ";
const char*   ProfilerControl::PrecisionString    = " -precision ";

bool          ProfilerControl::my_argument_enable = false;
bool          ProfilerControl::my_enable_flag     = false;

double        ProfilerControl::lastElapsedTime = 0;
double        ProfilerControl::lastStartTime = 0;

// PUT controls
bool ProfilerControl::PUTControl::my_enabled = false;
bool ProfilerControl::PUTControl::m_validationResult = true;
bool ProfilerControl::PUTControl::my_collectData = false;
size_t ProfilerControl::PUTControl::my_numRuns = 0;
size_t ProfilerControl::PUTControl::my_currentRuns = 0;
RT_Iterator * ProfilerControl::PUTControl::my_iterator = NULL;
int ProfilerControl::PUTControl::my_site_count = 1;
std::string ProfilerControl::PUTControl::prog_name;

PointerKeeper<ProfilerControl::PCtrlHelper> ProfilerControl::my_info( NULL, NUM_TINDEXS );
PointerKeeper<ProfilerPresent>              ProfilerControl::my_show( NULL, NUM_TINDEXS );
std::set<ProfilerNested,ProfilerControl::NestCompare>    ProfilerControl::my_func;
std::list<ProfilerNested>               ProfilerControl::my_nest;
bool ProfilerControl::NestCompare::operator() (const ProfilerNested& a, const ProfilerNested &b) const {
    if (my_ascending)
        return(a.elapsed_less_than(b));
    else
        return(b.elapsed_less_than(a));
}

// CLASS IMPLEMENTATION ********************************************************

__thread bool ProfilerControl_enable_per_thread  = true;
void ProfilerControl::setEnablePerThread(bool val)
{
   ProfilerControl_enable_per_thread = val;
}
bool ProfilerControl::getEnablePerThread()
{
   return ProfilerControl_enable_per_thread;
}

ProfilerWhere ProfilerWhere::Everywhere( void )
{
   if( my_everywhere <= 0 )
      for( unsigned ii = 0; ii < NUM_TINDEXS; ii++ )
         my_everywhere |= bitCorresponding(( ThreadIndex )ii );

   return ProfilerWhere( my_everywhere );
}

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
const char* ProfilerWho::EnvironmentName( ProfilerWho::WhoType the_who )
{
   switch( the_who )
   {
      case InternalUsed: return "InternalUsed";
      case PublicUsed:   return "";
      default:           break;
   }
   return "";
}

//------------------------------------------------------------------------------
ProfilerWho::WhoType ProfilerWho::EnvironmentType( const char* the_who )
{
   if(( the_who == NULL ) || ( the_who[0] == 0 )) return PublicUsed;
   if( strcmp( the_who, EnvironmentName( InternalUsed )) == 0 )
       return InternalUsed;

   return PublicUsed;
}

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
const char* ProfilerHow::extension( ProfilerHow::HowType the_enum, bool csv )
{
   static string rval;
   rval.clear();
   switch( the_enum )
   {
      case DO_TIMES  : rval = ".time"; break;
      case DO_CALLS  : rval = ".call"; break;
      case DO_NAMES  : rval = ".name"; break;

      case DO_WFC    : rval = ".wfc"; break;
      case DO_LEVEL  : rval = ".level"; break;
      case DO_LIST   : rval = ".list"; break;
      case DO_NESTED : rval = ".nest"; break;
      case DO_FUNC   : rval = ".ftime"; break;
      case DO_HTML   : rval = ".html"; break;
      case DO_XML    : rval = ".xml"; break;

      default        : break;
   }
   if (csv && rval != ".html" && rval != ".wfc")
       rval += ".csv";

   return rval.c_str();
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
ProfilerControl::ProfilerControl( unsigned the_size )
   : my_pc_dscp( StringKeeper::USING_FREE, NULL, the_size ),
     my_pc_file( StringKeeper::USING_FREE, NULL, the_size ),
     my_pc_info( NULL, the_size )
{}

//------------------------------------------------------------------------------
ProfilerControl::~ProfilerControl( void ) 
{}

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
bool ProfilerControl::toEnable( void )
{
   if( my_where.isNone() ) return false;
   if( whereToProfile( TPA_TINDEX )) enable();
   return true;
}

//------------------------------------------------------------------------------
bool ProfilerControl::toEnable( const ProfilerWhere& the_where )
{
   my_where = the_where;
   return the_where.isOneSet() ? toEnable() : false;
}

//------------------------------------------------------------------------------
bool ProfilerControl::toDisable( void )
{
   disable();
   return true;
}

//------------------------------------------------------------------------------
bool ProfilerControl::toReset( void )
{
   if( my_where.isNone() ) return false;
   if( whereToProfile( TPA_TINDEX )) reset();
   return true;
}

//------------------------------------------------------------------------------
bool ProfilerControl::toReset( const ProfilerWhere& the_where )
{
   my_where = the_where;
   return the_where.isOneSet() ? toReset() : false;
}

//------------------------------------------------------------------------------
bool ProfilerControl::toPresent( void )
{
   if( my_how.isNone() || my_where.isNone() ) return false;

   resetMaxCharDscp();
   ProfilerControl pc;
   profilerPresent( pc );

   if( my_show.get_last() < 0 ) return false;

   // Need to update all the necessary stuff, like info file, the path with
   // subdir as yyyymmdd-hhmmss.
   int pos = my_filename.locate( '/', 0, true );
   if( my_how.isSet( ProfilerHow::DO_HTML ) && my_run.hasString() && my_filename.hasString() )
   {
      setup( false );
      EV_RefString file( my_run + SLASH );
      file += ( my_filename.getSafeString() + pos + 1 );
      my_filename = file;
   }
   else if( my_pathname.hasString() && my_filename.hasString() )
   {
      EV_RefString file( my_pathname + SLASH );
      file += ( my_filename.getSafeString() + pos + 1 );
      my_filename = file;
   }
   updateAllStampTime();
   if( my_how.isSet( ProfilerHow::DO_HTML ) || my_how.isSet( ProfilerHow::DO_INFO ))
      generateInfoFile();

   bool success = true;
   if( my_how.isSet( ProfilerHow::DO_WFC ) && !toPresentInWFCBinary() )
        success = false;
   // if csv is disabled, only output none-csv files
   // else if csv is enabled, only output csv files
   // excluding .wfc files that is done above
   if (my_how.isSet(ProfilerHow::GENERATE_CSV) == false)
   {
        if( my_how.isSet( ProfilerHow::DO_LEVEL ) && !toPresentInLevelInfo() )
            success = false;

        if( my_how.isSet( ProfilerHow::DO_NESTED ) && !toPresentInNestedLvl() ) 
            success = false;

        if( my_how.isSet( ProfilerHow::DO_FUNC ) && !toPresentInFuncTimed() )
            success = false;

        // Doing the summary for different type of sorting
        if( ( my_how.isSet( ProfilerHow::DO_NAMES ) ||
                my_how.isSet( ProfilerHow::DO_TIMES ) ||
                my_how.isSet( ProfilerHow::DO_CALLS )) &&
            !toPresentInPfSummary() )
            success = false;

        if( my_how.isSet( ProfilerHow::DO_HTML ) && !toPresentInHTML_File() )
            success = false;
   }
   else
   {
        RT_Timer::enterCsvMode();
        updateAllStampTime();
        
        if( my_how.isSet( ProfilerHow::DO_NESTED ) && !toPresentInNestedLvl() ) 
            success = false;
        
        if( my_how.isSet( ProfilerHow::DO_FUNC ) && !toPresentInFuncTimed() )
            success = false;

        if( PUTControl::enabled() && !toPresentInPUTSamples() )
            success = false;
        
        // Doing the summary for different type of sorting
        if( ( my_how.isSet( ProfilerHow::DO_NAMES ) ||
                my_how.isSet( ProfilerHow::DO_TIMES ) ||
                my_how.isSet( ProfilerHow::DO_CALLS )) &&
            !toPresentInPfSummary() )
            success = false;
        
        RT_Timer::exitCsvMode();
   }

    if( my_how.isSet( ProfilerHow::DO_LIST ) && !toPresentInListArray() )
        success = false;

   // store the statistical measurements into the PUT class.
   // Need to do this before the XML output output or the validation
   if (my_how.isSet( ProfilerHow::DO_COLLECT ) && !storePUTMeasurements())
       success = false;

   // Output the PUT measurements as an XML file
   if (my_how.isSet( ProfilerHow::DO_XML ) && !toPresentInXML())
       success = false;

   // Validate the PUT measurements against the specs
   if (my_how.isSet( ProfilerHow::DO_VALIDATE ) && !doPUTValidation())
       success = false;

   my_show.remove_all_pointers();
   my_func.clear();
   my_nest.clear();
   return success;
}

//------------------------------------------------------------------------------
bool ProfilerControl::toPresent( const ProfilerWhere& the_where,
                                 const ProfilerHow&   the_how,
                                 const EV_RefString&  the_filename,
                                 const EV_RefString&  the_pathname,
                                 const EV_RefString&  the_wfcName,
                                 bool                 the_ascending,
                                 const RT_Timer&      the_timeFrame )
{
   my_where      = the_where;
   my_how        = the_how;
   my_time_frame = the_timeFrame;
   my_filename   = the_filename;
   my_pathname   = the_pathname;
   my_wfName     = the_wfcName;
   my_ascending  = the_ascending;
   bool success = toPresent();
   resetTimeFrame();
   return success;
}

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
bool ProfilerControl::toPresentInListArray( void )
{
   if( my_filename.hasString() )
   {
      bool csv = my_how.isSet ( ProfilerHow::GENERATE_CSV );
      EV_RefString file( my_filename + ProfilerHow::extension( ProfilerHow::DO_LIST, csv ));
      ofstream os( file );
      bool success = showAllEventList( os );
      os.close();
      return success;
   }

   return showAllEventList( cout );
}

//------------------------------------------------------------------------------
bool ProfilerControl::toPresentInLevelInfo( void )
{
   if( my_filename.hasString() )
   {
      bool csv = my_how.isSet ( ProfilerHow::GENERATE_CSV );
      EV_RefString file( my_filename + ProfilerHow::extension( ProfilerHow::DO_LEVEL, csv ));
      ofstream os( file );
      bool success = showAllLevelInfo( os );
      os.close();
      return success;
   }

   return showAllLevelInfo( cout );
}

//------------------------------------------------------------------------------
bool ProfilerControl::toPresentInNestedLvl( void )
{
   my_nest.clear();
   unsigned max = 0;
   for( int ii = 0; ii <= my_show.get_last(); ii++ )
      if( my_show[ii] )
      {
         updateNestedLvl( my_show[ii]->name(), my_show[ii]->func() );
         unsigned int lvl = my_show[ii]->func()->cardinality();
         if( lvl > max ) max = lvl;
      }

   if( my_filename.hasString() )
   {
      bool csv = my_how.isSet ( ProfilerHow::GENERATE_CSV );
      EV_RefString file( my_filename + ProfilerHow::extension( ProfilerHow::DO_NESTED, csv ));
      ofstream os( file );
      bool success = showAllNestedLvl( os, max );
      os.close();
      return success;
   }
   return showAllNestedLvl( cout, max );
}

//------------------------------------------------------------------------------
bool ProfilerControl::toPresentInFuncTimed( void )
{
   my_func.clear();
   for( int ii = 0; ii <= my_show.get_last(); ii++ )
      if( my_show[ii] )
         updateFuncTimed( my_show[ii]->name(), my_show[ii]->func() );

   if( my_filename.hasString() )
   {
      bool csv = my_how.isSet ( ProfilerHow::GENERATE_CSV );
      EV_RefString file( my_filename + ProfilerHow::extension( ProfilerHow::DO_FUNC, csv ));
      ofstream os( file );
      bool success = showAllFuncTimed( os );
      os.close();
      return success;
   }

   return showAllFuncTimed( cout );
}

//------------------------------------------------------------------------------
bool ProfilerControl::toPresentInPfSummary( void )
{
   bool success = true;
   for( int ii = (int)ProfilerList::NAMES; ii < (int)ProfilerList::LAST_SORTED; ii++ )
   {
      ProfilerHow::HowType howType = ProfilerList::HowValue(( ProfilerList::SortedENUM )ii);
      ProfilerHow how( howType );
      if( my_how.isSet( how ))
      {
         bool csv = my_how.isSet ( ProfilerHow::GENERATE_CSV );
         const char* ext = ProfilerHow::extension( howType, csv );
         if( my_filename.hasString() )
         {
            EV_RefString file( my_filename + ext );
            ofstream os( file );
            if( !showAllPfSummary( os, how )) success = false;
            os.close();
         }
         else if( !showAllPfSummary( cout, how )) success = false;
      }
   }

   return success;
}

//------------------------------------------------------------------------------

bool ProfilerControl::toPresentInPUTSamples ()
{
   bool success = true;

   // Only generate for CSV
   if( my_filename.hasString() && my_how.isSet(ProfilerHow::GENERATE_CSV) )
   {
      EV_RefString file(my_filename + ".samples.csv");
      ofstream os(file);

      for( int ii = 0; ii <= my_show.get_last(); ii++ )
         if( my_show[ii] )
         {
            my_show[ii] -> showSamplesList(os);
         }

      os.close();
   }

   return success;
}

bool ProfilerControl::storePUTMeasurements()
{
    bool rval = true;

    PUTSpecifications &putSpecifications = PUTSpecifications::Instance();
    int siteCount = ProfilerControl::PUTControl::get_site_count();

    for( int ii = 0; ii <= my_show.get_last(); ii++ )
        my_show[ii] -> storeSamplesInMeasurementSet();

    PUTSpecifications::Instance().ProcessSamples();
    return rval;
}

bool ProfilerControl::doPUTValidation()
{
    bool rval = true;

    ProfilerControl::PUTControl::set_validation_result (PUTSpecifications::Instance().EvaluatePerformance());
    return rval;
}

bool ProfilerControl::toPresentInXML()
{
    bool rval = true;

    if( my_filename.hasString())
        PUTSpecifications::Instance().WriteMeasurements(my_filename, ProfilerControl::PUTControl::get_prog_name().c_str());
    return rval;

}

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
void ProfilerControl::enable( void )
{
   my_enable_flag = true;
   ProfilerTimer::enable();
}

//------------------------------------------------------------------------------
void ProfilerControl::disable( void )
{
   my_enable_flag = false;
   ProfilerTimer::disable();
}

//------------------------------------------------------------------------------
void ProfilerControl::reset( void )
{
   for( int ii = 0; ii <= my_info.get_last(); ii++ )
      if( my_info[ii] && my_info[ii]->my_list )
         my_info[ii]->my_list->reset();
}

//------------------------------------------------------------------------------
bool ProfilerControl::updateProfilerPresent( RT_List*    the_list,
                                             const char* the_name )
{
   if( the_list == NULL ) return false;

   my_show.add_pointer_address( new ProfilerPresent( the_name,
                                                     the_list,
                                                     ( my_how.isSet( ProfilerHow::DO_NAMES ) ||
                                                       my_how.isSet( ProfilerHow::DO_TIMES ) ||
                                                       my_how.isSet( ProfilerHow::DO_CALLS ))));
   if( (  my_how.isSet( ProfilerHow::DO_WFC ) )
       || my_how.isSet( ProfilerHow::DO_LEVEL )
       || my_how.isSet( ProfilerHow::DO_LIST )
       || my_how.isSet( ProfilerHow::DO_NESTED )
       || my_how.isSet( ProfilerHow::DO_FUNC )
       || my_how.isSet( ProfilerHow::DO_COLLECT )
       || my_how.isSet( ProfilerHow::DO_VALIDATE )
       || my_how.isSet( ProfilerHow::DO_XML )
     )
      the_list->updateNameNId();

   return true;
}

//------------------------------------------------------------------------------
bool ProfilerControl::updateProfilerPresent( ProfilerControl& the_pc,
                                             const char*      the_name )
{
   if( the_pc.my_pc_info.get_last() >= 0 )
      my_show.add_pointer_address( new ProfilerPresent( the_name,
                                                        &the_pc.my_pc_info,
                                                        ( my_how.isSet( ProfilerHow::DO_NAMES ) ||
                                                          my_how.isSet( ProfilerHow::DO_TIMES ) ||
                                                          my_how.isSet( ProfilerHow::DO_CALLS ))));
   return true;
}

//------------------------------------------------------------------------------
bool ProfilerControl::isEmpty( void )
{
   RT_List* rt = RTList();
   return bool(( rt == NULL ) || ( rt->is_empty() ));
}

//------------------------------------------------------------------------------
RT_List* ProfilerControl::RegionTimer( const ProfilerWho& the_who )
{
   if( ProfilerWho::isMe( the_who ) ) return RTList();
   return NULL;
}

//------------------------------------------------------------------------------
bool ProfilerControl::isArgumentEnabled( void )
{
   return my_argument_enable;
}

//------------------------------------------------------------------------------
// PURPOSE: To enable the autoprofiler from the argument given.  That argument
//          must be '-profile'.  If the next argument is a filename, that will
//          be copied into profiler_filename to be written when called
//          to_transfer_autoprofiler_tofile().
// RECEIVE: argc - the number of arguments
//          argv - the list of argument strings
bool ProfilerControl::argumentEnable( int the_argc, const char* the_argv[] )
{
   my_argument_enable = false;
   my_filename.destroy();
   disable();

   for( int ii = 1; ii < the_argc; ii++ )
      if( the_argv[ii] && the_argv[ii][0] &&
          ( strcmp( the_argv[ii], ArgumentName ) == 0 ))
      {
         enable();
         my_argument_enable = true;
         ii++;
         if( ( ii < the_argc ) &&
             ( the_argv[ii][0] != '-' ) && ( the_argv[ii][0] != '@' ) &&
             ( the_argv[ii][0] != '+' ) && ( the_argv[ii][0] != '?' ))
            my_filename = the_argv[ii];
         return isEnabled();
      }

   return isEnabled();
}

//------------------------------------------------------------------------------
bool ProfilerControl::argumentFileGiven( void )
{
   return my_filename.hasString();
}

//------------------------------------------------------------------------------
EV_RefString ProfilerControl::argumentFilename( void )
{
   return my_filename;
}

//------------------------------------------------------------------------------
// PURPOSE: To transfer the result to a profiler_filename.
// RECEIVE: the_process - the name of the process to be appened.
//          the_ignore  - to ignore the name of the profiler_filename if there
//                        isn't one.
bool ProfilerControl::argumentTransfer( const char* the_process,
                                        bool        the_waveform,
                                        bool        the_ignore )
{
   if( isEmpty() ) return false;

   if( !the_ignore && my_filename.isEmpty() ) return false;

   my_how = ( ProfilerHow::DO_ALL - ProfilerHow::DO_WFC );
   if( the_waveform ) my_how += ProfilerHow::DO_WFC;

   EV_RefString filename( my_filename );
   if( my_filename.isEmpty() ) my_filename = "DefaultAutoProfiler";
   if( my_pathname.isEmpty() ) my_pathname = ".";

   int pos = my_filename.locate( '/', 0, true );
   if( pos >= 0 )
   {
      my_pathname = my_filename;
      my_pathname.truncate( pos );
   }

   if( the_process ) my_pathname += SLASH + the_process;

   toPresent();

   my_filename = filename;
   return true;
}

//------------------------------------------------------------------------------
void ProfilerControl::resetTimeFrame( void )
{
   my_time_frame.start( -1.0 );
   my_time_frame.stop( -1.0 );
}

//------------------------------------------------------------------------------
bool ProfilerControl::withinTimeFrame( const RT_Timer& the_time )
// RETURNS: TRUE if the object's time is within the time given.
// RECEIVE: time - the time to be checked against time frame.
{
   // time's start is given and start_time is not within the range -- too early.
   if(   ( my_time_frame.get_start() >= 0 )
         && ( the_time.elapsed_start() < my_time_frame.get_start()))
      return false;

   // If up to here, start_time is within the range -- later than specific.
   // time_frame's stop is given, TRUE if within the range -- not too late.
   if( my_time_frame.get_stop() >= 0 )
   {
      if( the_time.elapsed_stop() >= 0 )        // stop time is given
         return bool( the_time.elapsed_stop() <= my_time_frame.get_stop());
      else
         return bool( the_time.elapsed_start() <= my_time_frame.get_stop());
   }

   return true;                        // start and stop given is -1
}

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
bool ProfilerControl::whereToProfile( const ProfilerWhere& the_exception )
{
   ProfilerWhere where( my_where - the_exception );
   return where.isOneSet();
}

//------------------------------------------------------------------------------
bool ProfilerControl::showAllEventList( ostream& os )
{
   EV_String underline( 80, '-' );
   bool      draw_line = false;
   bool      success   = true;

   for( int ii = 0; ii <= my_show.get_last(); ii++ )
      if( my_show[ii] )
      {
         if( draw_line ) os << underline << endl;
         if( !my_show[ii]->showEventList( os )) success = false;
         draw_line = true;
      }
   return success;
}

//------------------------------------------------------------------------------
bool ProfilerControl::showAllLevelInfo( ostream& os )
{
   EV_String underline( 80, '-' );
   bool      draw_line = false;
   bool      success   = true;

   for( int ii = 0; ii <= my_show.get_last(); ii++ )
      if( my_show[ii] )
      {
         if( draw_line ) os << underline << endl;
         if( !my_show[ii]->showLevelInfo( os )) success = false;
         draw_line = true;
      }
   return success;
}

//------------------------------------------------------------------------------
bool ProfilerControl::showAllFuncTimed( ostream& os )
{
   bool success = true;
   bool showFr  = bool( my_show.get_last() > 0 );
   header_for_functime( os, showFr );
   for (std::set<ProfilerNested,ProfilerControl::NestCompare>::iterator funcIter = my_func.begin(); funcIter != my_func.end(); funcIter++)
       success &= funcIter->showFuncTimed( os, showFr );
   return success;
}

//------------------------------------------------------------------------------
bool ProfilerControl::showAllNestedLvl( ostream& os, unsigned the_maxLevel )
{
   bool success = true;
   bool showFr  = bool( my_show.get_last() > 0 );
   header_for_nestlevl( os, the_maxLevel, showFr );
   for (std::list<ProfilerNested>::iterator nestIter = my_nest.begin(); nestIter != my_nest.end(); nestIter++)
       success &= nestIter->showNestedLvl( os, showFr );
   return success;
}

//------------------------------------------------------------------------------
bool ProfilerControl::showAllPfSummary( ostream& os, const ProfilerHow& the_how )
{
   EV_String underline( 80, '-' );
   bool      draw_line = false;
   bool      success   = true;

   for( int ii = 0; ii <= my_show.get_last(); ii++ )
      if( my_show[ii] )
      {
         if( draw_line ) os << underline << endl;
         if( !my_show[ii]->showPfSummary( os, the_how )) success = false;
         draw_line = true;
      }
   return success;
}

//------------------------------------------------------------------------------
void ProfilerControl::updateAllStampTime( void )
{
   double time = ev_GetTime();

   for( int ii = 0; ii <= my_show.get_last(); ii++ )
      if( my_show[ii] )
      {
         double start = my_show[ii]->getFirstEventTime();
         if(( 0 <= start ) && ( start < time )) time = start;
      }
   RT_Timer::updateStampTime( time );

   updateMaxChar4Time();
}

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
ProfilerControl::PCtrlHelper::PCtrlHelper( int the_location )
   : my_list( NULL ),
     my_instanceNum( 0 ),
     my_location( the_location )
{
   my_list = new RT_List;
}

//------------------------------------------------------------------------------
ProfilerControl::PCtrlHelper::~PCtrlHelper( void )
{
   if( my_list ) { delete my_list;    my_list = NULL; }
   my_instanceNum = 0;
}

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
ProfilerPresent::ProfilerPresent( const char* the_name,
                                  RT_List*    the_list,
                                  bool        the_summary )
   : my_name( the_name ),
     my_rt( the_list ),
     my_ri( NULL ),
     my_pl( NULL ),
     my_fl( the_list ? new Function_Level( the_list ) : NULL )
{
   if( the_summary && my_fl )
      my_pl = new ProfilerList( my_fl, ProfilerList::NONE,
                                ProfilerControl::isAscending() );
}

//------------------------------------------------------------------------------
ProfilerPresent::ProfilerPresent( const char*                 the_name,
                                  PointerKeeper<Region_Info>* the_list,
                                  bool                        the_summary )
   : my_name( the_name ),
     my_rt( NULL ),
     my_ri( the_list ),
     my_pl( NULL ),
     my_fl( the_list ? new Function_Level( the_list ) : NULL )
{
   if( the_summary && my_fl )
      my_pl = new ProfilerList( my_fl, ProfilerList::NONE,
                                ProfilerControl::isAscending() );
}

//------------------------------------------------------------------------------
ProfilerPresent::~ProfilerPresent( void )
{
   my_rt = NULL;
   my_ri = NULL;
   if( my_pl ) { delete my_pl;   my_pl = NULL; }
   if( my_fl ) { delete my_fl;   my_fl = NULL; }
}

//------------------------------------------------------------------------------
bool ProfilerPresent::showEventList( ostream& os ) const
{
   if( my_rt ) return showRTList( os );
   if( my_ri ) return showRgInfo( os );
   return false;
}

//------------------------------------------------------------------------------
bool ProfilerPresent::showLevelInfo( ostream& os ) const
{
   if( my_fl == NULL ) return false;

   if( my_name.hasString() ) os << "Level display for " << my_name << endl;
   os << my_fl << endl
      << "Number of events: ";

   if( my_rt ) os << my_rt->cardinality();
   if( my_ri ) os << my_ri->get_last() + 1;
   os << endl;

   return true;
}

//------------------------------------------------------------------------------
bool ProfilerPresent::showPfSummary( ostream& os, const ProfilerHow& the_how )
{
   if( my_pl == NULL ) return false;

   if( the_how.isSet( ProfilerHow::DO_NAMES ))
      my_pl->sorting( ProfilerList::NAMES, ProfilerControl::isAscending() );

   if( the_how.isSet( ProfilerHow::DO_TIMES ))
      my_pl->sorting( ProfilerList::TIMES, ProfilerControl::isAscending() );

   if( the_how.isSet( ProfilerHow::DO_CALLS ))
      my_pl->sorting( ProfilerList::CALLS, ProfilerControl::isAscending() );

   return showPSInfo( os );
}

//------------------------------------------------------------------------------

bool ProfilerPresent::showSamplesList( std::ostream & strm ) const
{
   if( !my_rt ) return true;

   //namespace io = boost::iostreams;
   //io::filtering_ostream strm;
   //strm.push(io::gzip_compressor());
   //strm.push(os);
   //strm.set_auto_close(false);

   Iterator_Ptr it( my_rt->create_iterator() );
   for( it->beginning(); !it->at_end(); it->forward() )
   {
      const Region_Info * info = static_cast<const Region_Info*>(it->current_item());
      if( info && info->entrance() )
      {
         bool first = true;
         for(double sample : info->get_stats().samples)
         {
            if( !first )
               strm << "; ";
            strm <<  RT_Timer::engFormat( sample, true );
         }
         strm << ", " << info->dscp() << std::endl;
      }
   }
   //strm.flush();
   return true;
}

bool ProfilerPresent::storeSamplesInMeasurementSet() const
{
   if( !my_rt ) return true;
   
   PUTSpecifications &putSpecifications = PUTSpecifications::Instance();
   int siteCount = ProfilerControl::PUTControl::get_site_count();
   
   Iterator_Ptr it( my_rt->create_iterator() );
   for( it->beginning(); !it->at_end(); it->forward() )
   {
      const Region_Info * info = static_cast<const Region_Info*>(it->current_item());
      if( info && info->dscp() && info->entrance() && !info->get_stats().samples.empty())
          putSpecifications.AddMeasurement (siteCount, info->full_dscp(), info->context(), info->instrument(), info->get_stats().samples);
   }
   return true;
}

//------------------------------------------------------------------------------
double ProfilerPresent::getFirstEventTime( void ) const
{
   if( my_rt ) return my_rt->get_first_event_time();
   if( my_ri && ( *my_ri )[0] ) return ( *my_ri )[0]->time().get_start();
   return ev_GetTime();
}

//------------------------------------------------------------------------------
// PURPOSE: prints out the event array information.  It prints the description
//          and the whole event array.
// RECEIVE: os    - output stream where the event list is to be shown.
bool ProfilerPresent::showRTList( ostream& os ) const
{
   if( my_name.hasString() ) os << "Event display for " << my_name << endl;
   os << my_rt;
   os << endl << "Number of events: " << my_rt->cardinality() << endl;
   return true;
}

//------------------------------------------------------------------------------
// PURPOSE: prints out the event array information.  It prints the description
//          and the whole event array.
// RECEIVE: os    - output stream where the event list is to be shown.
bool ProfilerPresent::showRgInfo( ostream& os ) const
{
   if( my_name.hasString() ) os << "Event display for " << my_name << endl;
   header_for_sequence( os );
   for( int ii = 0; ii <= my_ri->get_last(); ii++ )
      if( ( *my_ri )[ii] )
         os << my_ri->get_pointer_address( ii );

   os << endl << "Number of events: " << my_ri->get_last()+1 << endl;
   return true;
}

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
bool ProfilerControl::updateFuncTimed( const char*           the_name,
                                       const Function_Level* the_func )
{
   if( the_func == NULL ) return true;

   Iterator_Ptr it( the_func->create_iterator() );
   for( it->beginning(); !it->at_end(); it->forward() )
   {
       const Level_Info* the_list = ( const Level_Info* ) it->current_item();
       if (( the_list == NULL ) || the_list->is_empty() ) continue;
       Iterator_Ptr it2( the_list->get_function()->create_iterator() );
       for ( it2->beginning(); !it2->at_end(); it2->forward() )
       {
           const Function_Info* info = ( const Function_Info*  )it2->current_item();
           if ( info && !info->is_empty() )
               my_func.insert(ProfilerNested(info, the_name));
       }
   }
   return true;
}


//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
bool ProfilerControl::updateNestedLvl( const char*           the_name,
                                       const Function_Level* the_func )
{
   if( the_func == NULL ) return true;

   Iterator_Ptr it( the_func->create_iterator() );
   unsigned level = 0;
   for( it->beginning(); !it->at_end(); it->forward(), level++ )
   {
      const Level_Info* the_list =  ( const Level_Info* )it->current_item();

      std::list<ProfilerNested>::iterator last_pos = my_nest.begin();

      Iterator_Ptr it2( the_list->get_function()->create_iterator() );
      for( it2->beginning(); !it2->at_end(); it2->forward() )
      {
	  const Function_Info* info = ( const Function_Info*  )it2->current_item();
	  if( info && !info->is_empty() )
	  {
	      ProfilerNested new_element(info, the_name, level);

	      while (last_pos != my_nest.end() && last_pos->start_less_than (new_element))
		  last_pos++;
	      if (last_pos == my_nest.end())
		  my_nest.push_back (new_element);
	      else
		  my_nest.insert (last_pos, new_element);
	  }
      }
   }
   return true;
}

//==============================================================================
// PUTControl
void ProfilerControl::PUTControl::setup_iterator(RT_Iterator * ptr)
{
   if (my_iterator)
      delete my_iterator;
   my_iterator = ptr;
}
void ProfilerControl::PUTControl::reset_iterator()
{
   if (my_iterator)
      my_iterator->beginning();
   else
   {
      RT_List * rtlist = RTList();
      if( rtlist )
         my_iterator = new RT_Iterator(RTList());
   }
}
void ProfilerControl::PUTControl::check_iterator()
{
   if (my_iterator)
   {
      if (!my_iterator->at_end())
      {
        UTL_ReportError (UTL_ERR_GENERIC_WARNING, "Profiler EnableStatistics: Inconsistent list of events from run to run.");
      }
   }
}
void ProfilerControl::PUTControl::reserve_times()
{
   RT_List * rtlist = RTList();
   if( rtlist )
   {
      RT_Node * cur = rtlist->get_head();
      while( cur )
      {
         cur->reserve_times();
         cur = cur->next_ptr();
      }

      RT_Iterator it(rtlist);

      while( !it.at_end() )
      {
         RT_Node * node = it.current_node();
         if( node )
         {
            Region_Info * info = reinterpret_cast<Region_Info*>(it.current_item());
            info->set_put_data(node, it.current_position());
         }
         it.forward();
      }

   }
}

void ProfilerControl::PUTControl::insert_event(double time,
                                               const char * desc,
                                               const char * file,
                                               int line,
                                               const char * comment)
{
   // Get the current iterator that was set up at the end of the first run
   RT_Iterator * it = ProfilerControl::PUTControl::iterator();
   if( it )
   {
      // Make sure we have more events in the list, otherwise we've got more events this run than last run
      if( !it->at_end() )
      {
         RT_Node * node = it->current_node();
         // Push the time onto the node vector
         // This will result in a vector stored as times per run instead of times per event
         // ie: event1, event2, event3, event1, event2, event3 instead of event1, event1, event2, event2, event3, event3
         if( !node || !node->push_time(time))
         {
            // ERROR - ran out of room in the times vector
            ProfilerControl::PUTControl::reset();
            ProfilerControl::toReset();
            std::stringstream errstrm;
            errstrm <<  "Profiler EnableStatistics: event: '" << desc << "' was not present in previous runs.";
            UTL_ReportError (UTL_ERR_GENERIC_WARNING, errstrm.str().c_str());
         }
         // Advance to the next event
         it->forward();
      }
      else
      {
         // ERROR - ran out of room in the RT_List
         ProfilerControl::PUTControl::reset();
         ProfilerControl::toReset();
         std::stringstream errstrm;
         errstrm <<  "Profiler EnableStatistics: event: '" << desc << "' was not present in previous runs.";
         UTL_ReportError (UTL_ERR_GENERIC_WARNING, errstrm.str().c_str());
      }
   }
   else
   {
      // ERROR - iterator not set up, internal error
      ProfilerControl::PUTControl::reset();
      ProfilerControl::toReset();
      std::stringstream errstrm;
      errstrm <<  "Profiler EnableStatistics: internal error at event: '" << desc << "'";
      UTL_ReportError (UTL_ERR_GENERIC_WARNING, errstrm.str().c_str());
   }
}
