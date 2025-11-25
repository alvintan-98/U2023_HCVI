////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      ProfilerSetup.cxx
// Created:     Feb 11, 2007
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              02/11/07  rst  Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <errno.h>

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <Profiler/ProfilerSetup.hxx>
#include <StrForFormat.hxx>

// CONSTANT DECLARATION ********************************************************

// CLASS IMPLEMENTATION ********************************************************
ProfilerSetup::ProfilerSetup( int argc, const char** argv )
   : my_data( argc, argv ),
     my_help( false ),
     my_modeGiven( false ),
     my_mode( EVX_PROFILER_OFF ),
     my_pathGiven( false ),
     my_pathClear( false ),
     my_path( NULL ),
     my_fileGiven( false ),
     my_fileClear( false ),
     my_file( NULL ),
     my_nameGiven( false ),
     my_nameClear( false ),
     my_name( NULL ),
     my_start( false ),
     my_stop( false ),
     my_reset( false ),
     my_show( false ),
     my_reverse( false ),
     my_time(),
     my_startTime( NULL ),
     my_stopTime( NULL ),
     my_unitGiven( false ),
     my_unitClear( false ),
     my_unit( NULL ),
     my_precisionGiven( false ),
     my_precisionStr( NULL ),
     my_precision( 0 ),
     my_whereGiven( false ),
     my_where( 0x0 ),
     my_howGiven( false ),
     my_how( ProfilerHow::NoOut ),
     my_whereStr(),
     my_howStr()
{
   if( argc && argv ) parsing();
}

//------------------------------------------------------------------------------
ProfilerSetup::~ProfilerSetup( void )
{}

//------------------------------------------------------------------------------
bool ProfilerSetup::parsing( void )
{
   const char* argv = my_data.NextArg();

   while( argv )
   {
      if( strcmp( argv, "-mode" ) == 0 )          parseMode();
      else if( strcmp( argv, "-enable" ) == 0 )   parseWhere( true );
      else if( strcmp( argv, "-disable" ) == 0 )  parseWhere( false );
      else if( strcmp( argv, "-yes" ) == 0 )      parseHow( true );
      else if( strcmp( argv, "-no" ) == 0 )       parseHow( false );
      else if( strcmp( argv, "-time" ) == 0 )     parseTime();

      else if( strcmp( argv, "help" ) == 0 )         my_help = true;
      else if( strcmp( argv, "-start" ) == 0 )      my_start = true;
      else if( strcmp( argv, "-stop" ) == 0 )        my_stop = true;
      else if( strcmp( argv, "-reset" ) == 0 )      my_reset = true;
      else if( strcmp( argv, "-transfer" ) == 0 )    my_show = true;
      else if( strcmp( argv, "-reverse" ) == 0 )  my_reverse = true;

      else if( strcmp( argv, "-unit" ) == 0 )
      {
         my_unitGiven = true;
         my_unit = "=";
         const char* str = my_data.getNextArg();
         if( str && ( *str != '-' ))
            my_unit = my_data.NextArg();

         my_unitClear = bool( my_unit && my_unit[0] && ( strcmp( my_unit, "no" ) == 0 ));
         if( my_unitClear ) my_unit = NULL;
      }

      else if( strcmp( argv, "-precision" ) == 0 )
      {
         my_precisionGiven = true;
         const char* str = my_data.getNextArg();
         if( str && (( '0' <= *str ) && ( *str <= '9' )))
         {
            int value = strtol( str, NULL, 10 );
            if( errno == 0 )
            {
               my_precisionStr = str;
               my_precision = value;
               my_data.IncArg();
            }
            else
               my_data.AppendError( "unknown precision argument," + SPACE + str
                                    + EOLINE );
         }
         else
            my_data.AppendError( "missing precision argument\n" );
      }

      else if( strcmp( argv, "-path" ) == 0 )
      {
         my_pathGiven = true;
         my_path = NULL;
         const char* str = my_data.getNextArg();
         if( str && ( *str != '-' ))
            my_path = my_data.NextArg();

         my_pathClear = bool( my_path && my_path[0] && ( strcmp( my_path, "no" ) == 0 ));
         if( my_pathClear ) my_path = NULL;
      }

      else if( strcmp( argv, "-file" ) == 0 )
      {
         my_fileGiven = true;
         my_file = NULL;
         const char* str = my_data.getNextArg();
         if( str && ( *str != '-' ))
            my_file = my_data.NextArg();

         my_fileClear = bool( my_file && my_file[0] && ( strcmp( my_file, "no" ) == 0 ));
         if( my_fileClear ) my_file = NULL;
      }

      else if( strcmp( argv, "-name" ) == 0  )
      {
         my_nameGiven = true;
         my_name = NULL;
         const char* str = my_data.getNextArg();
         if( str && ( *str != '-' ))
            my_name = my_data.NextArg();

         my_nameClear = bool( my_name && my_name[0] && ( strcmp( my_name, "no" ) == 0 ));
         if( my_nameClear ) my_name = NULL;
      }
      else
         my_data.AppendUnknownArgs( argv );

      argv = my_data.NextArg();
   }

   if( my_help ) my_data.AppendHelp( help( true ) );
   return true;
}

//------------------------------------------------------------------------------
bool ProfilerSetup::parseMode( void )
{
   const char* argv = my_data.getNextArg();
   if(( argv == NULL ) || ( argv[0] == '-' ))
   {
      my_data.AppendError( "missing mode argument\n" );
      return false;
   }

   my_modeGiven = true;
   bool success = true;
   if( strcmp( argv, "auto" ) == 0 )
      my_mode = EVX_PROFILER_AUTOMATIC;
   else if( strcmp( argv, "manual" ) == 0 )
      my_mode = EVX_PROFILER_MANUAL;
   else if( strcmp( argv, "test" ) == 0 )
      my_mode = EVX_PROFILER_TEST;
   else if( strcmp( argv, "program" ) == 0 )
      my_mode = EVX_PROFILER_PROGRAM;
   else
   {
      EV_RefString str( "unknown mode argument, " );
      str += argv + EOLINE;
      my_data.AppendError( str );
      success = false;
   }
   my_data.IncArg();

   return success;
}

//------------------------------------------------------------------------------
bool ProfilerSetup::parseWhere( bool the_enable )
{
   const char* argv = my_data.getNextArg();
   
   if(( argv == NULL ) || ( argv[0] == '-' ))
   {
      my_data.AppendError( "missing enable/disable argument\n" );
      return false;
   }

   // When requesting -enable, the option given will be turn on, so has to start
   // out with nothing.  Whereas, -disable, the option given is to turn off that
   // feature, so has to start out with everything.
   my_whereGiven = true;
   my_where = ProfilerWhere::Nowhere();
   if( !the_enable ) my_where = ProfilerWhere::Everywhere();

   EV_RefString str( "unknown enable/disable argument," );
   bool success = true;
   bool unknown = false;
   bool all     = false;

   while( argv && ( argv[0] != '-' ))
   {
      if( strcmp( argv, "all" ) == 0 ) all = true;
      else if( strcmp( argv, "tpa" ) == 0 )
      {
         if( the_enable )
            my_where += TPA_TINDEX;
         else
            my_where -= TPA_TINDEX;
      }
      else if( strcmp( argv, "tc" ) == 0  )
      {
         if( the_enable )
            my_where = ProfilerWhere::Everywhere() - TPA_TINDEX;  // every where except tpa
         else
            my_where = TPA_TINDEX;   // no tc, only tpa
      }
      else // must be specific thread
      {
            str += SPACE + argv;
            unknown = true;
            success = false;
      }

      my_data.IncArg();
      argv = my_data.getNextArg();
   }

   if( unknown ) my_data.AppendError( str + EOLINE );
   if( all )
   {
      if( the_enable ) my_where = ProfilerWhere::Everywhere();
      else             my_where = ProfilerWhere::Nowhere();
   }
   return success;
}

//------------------------------------------------------------------------------
bool ProfilerSetup::howHelper( bool                 the_setting,
                               ProfilerHow::HowType the_type,
                               const char*          the_argv )
{
   if( the_argv &&
       ( strcmp( the_argv, ProfilerHow::extension( the_type ) + 1 ) == 0 ))
   {
      if( the_setting )
         my_how += the_type;
      else
         my_how -= the_type;
      return true;
   }
   return false;
}

//------------------------------------------------------------------------------
bool ProfilerSetup::parseHow( bool the_setting )
{
   const char* argv = my_data.getNextArg();
   if(( argv == NULL ) || ( argv[0] == '-' ))
   {
      my_data.AppendError( "missing yes/no argument\n" );
      return false;
   }

   // When requesting -yes, the option given will be turn on, so has to start
   // out with nothing.  Whereas, -no, the option given is to turn off that
   // feature, so has to start out with everyting
   my_howGiven = true;
   my_how = ProfilerHow::NoOut;
   if( !the_setting ) my_how = ProfilerHow::DO_ALL;

   EV_RefString str( "unknown yes/no argument," );
   bool success = true;
   bool unknown = false;
   bool all     = false;

   while( argv && ( argv[0] != '-' ))
   {
      if( strcmp( argv, "all" ) == 0 ) all = true;

      else if( !( howHelper( the_setting, ProfilerHow::DO_NAMES,  argv ) ||
                  howHelper( the_setting, ProfilerHow::DO_TIMES,  argv ) ||
                  howHelper( the_setting, ProfilerHow::DO_CALLS,  argv ) ||
                  howHelper( the_setting, ProfilerHow::DO_LEVEL,  argv ) ||
                  howHelper( the_setting, ProfilerHow::DO_LIST,   argv ) ||
                  howHelper( the_setting, ProfilerHow::DO_NESTED, argv ) ||
                  howHelper( the_setting, ProfilerHow::DO_WFC,    argv ) ||
                  howHelper( the_setting, ProfilerHow::DO_HTML,   argv )))
      {
         str += SPACE + argv;
         unknown = true;
         success = false;
      }

      my_data.IncArg();
      argv = my_data.getNextArg();
   }

   if( unknown ) my_data.AppendError( str + EOLINE );

   if( all )
   {
      if( the_setting ) my_how = ProfilerHow::DO_ALL;
      else              my_how = ProfilerHow::NoOut;
   }

   return success;
}

//------------------------------------------------------------------------------
bool ProfilerSetup::parseTime( void )
{
   const char* argv = my_data.getNextArg();
   if(( argv == NULL ) || (( argv[0] == '-' ) &&
                           !(( '0' <= argv[1] ) && ( argv[1] <= '9' ))))
   {
      my_data.AppendError( "missing time argument\n" );
      return false;
   }

   EV_RefString str( "unknown time argument," );
   bool success = true;
   bool unknown = false;

   for( int ii = 0; ii < 2; ii++ )
      if( argv &&
          ( (( argv[0] == '+' ) ||
             ( argv[0] == '.' ) ||
             (( '0' <= argv[0] ) && ( argv[0] <= '9' ))) ||
            (( argv[0] == '-' ) &&
             (( '0' <= argv[1] ) && ( argv[1] <= '9' )))))
      {
         double time = strtod( argv, NULL );
         if( errno == 0 )
         {
            if( ii == 0 )
            {
               my_startTime = argv;
               my_time.start( time );
            }
            else
            {
               my_stopTime = argv;
               my_time.stop( time );
            }
         }
         else
         {
            str += SPACE + argv;
            unknown = true;
            success = false;
         }

         my_data.IncArg();
         argv = my_data.getNextArg();
      }

   if( unknown ) my_data.AppendError( str + EOLINE );
   return success;
}

//------------------------------------------------------------------------------
bool ProfilerSetup::setupControl( void )
{
   if( !my_whereGiven ) my_where = ProfilerControl::whereToCollect();
   if( !my_howGiven   ) my_how   = ProfilerControl::howToPresent();
   updateReport();

   if(( my_mode == EVX_PROFILER_AUTOMATIC ) || my_start )
      ProfilerControl::toEnable( my_where );

   if( my_stop  )
      ProfilerControl::toDisable();

   if( my_show )
   {
      if( my_precisionGiven && my_precision ) RT_Timer::updatePrecision( my_precision );
      if( my_unitGiven ) RT_Timer::updateUnit( my_unit );

      ProfilerControl::toPresent( my_where,
                                  my_how,
                                  my_file,
                                  my_path,
                                  my_name,
                                  my_reverse,
                                  my_time );
   }

   if(( my_mode == EVX_PROFILER_AUTOMATIC ) || my_reset )
      ProfilerControl::toReset( my_where );

   return true;
}

//------------------------------------------------------------------------------
EV_RefString ProfilerSetup::help( bool the_detail )
{
   EV_RefString help( ProfilerControl::ArgumentName + 1 );
   help += ( " <command | help> [options]\n"
             "\n"
             "  -mode                off auto manual test program\n"
             "  -enable | -disable   all" + updateWhere( ProfilerWhere::Everywhere() ) + EOLINE +
             "  -yes    | -no        all" + updateHow( ProfilerHow::DO_ALL ) + EOLINE +
             "  -time                start stop\n"
             "  -path                no pathname\n"
             "  -file                no filename\n"
             "  -name                no waveform_name\n"
             "  -unit                no a f p n u m K M G T P E\n"
             "  -precision           number\n"
             "  -start\n"
             "  -stop\n"
             "  -reset\n"
             "  -transfer\n"
             "  -reverse\n"
             "\n" );

   if( !the_detail ) return help;

   help += ( "commands:\n"
             "  -mode               To set the AutoProfiler mode.\n"
             "  -enable | -disable  To enable/disable thread specific within TC or TPA.\n"
             "  -yes    | -no       To show the result in different format.  When -no is given,\n"
             "                      the given format will be removed\n"
             "  -time               To display result within time frame given\n"
             "  -path               To save result in the path given\n"
             "  -file               To save each different format into file given\n"
             "  -name               waveform name\n"
             "  -unit               To request time to display in a unit given.  'no' means unit is in seconds.\n"
             "  -precision          To request time to display in num precision given\n"
             "  -start              start region time record\n"
             "  -stop               stop region time record\n"
             "  -reset              reset region time record\n"
             "  -transfer           transfer region time record into the format given\n"
             "  -reverse            Reverse the sorting\n"
             "\n" );
   return help;
}

//------------------------------------------------------------------------------
EV_RefString ProfilerSetup::updateWhere( const ProfilerWhere& the_where )
{
   EV_RefString str;
   if( the_where.isSet( TPA_TINDEX )) str += " tpa";

   bool allTC = true;
   for( int ii = 0; allTC && ( ii < NUM_TINDEXS ); ii++ )
      if(( ii != TPA_TINDEX ) && !the_where.isSet( ii )) allTC = false;

   if( allTC ) return str + " tc";

   return str;
}

//------------------------------------------------------------------------------
EV_RefString ProfilerSetup::updateHow( const ProfilerHow& the_how )
{
   EV_RefString str;
   for( int ii = 0; ProfilerHow::Ary[ii] != ProfilerHow::DO_HTML; ii++ )
      if( the_how.isSet( ProfilerHow::Ary[ii] ))
         str += SPACE + ( ProfilerHow::extension( ProfilerHow::Ary[ii] )+1 );

   if( the_how.isSet( ProfilerHow::DO_HTML ))
      str += SPACE + ( ProfilerHow::extension( ProfilerHow::DO_HTML )+1 );

   return str;
}

//------------------------------------------------------------------------------
bool ProfilerSetup::updateReport( void )
{
   if( !my_nameGiven || my_nameClear )
   {
      my_name  = "DefaultAutoProfiler";
      if(( my_time.get_start() >= 0 ) || ( my_time.get_stop() >= 0 ))
         my_name = "TimeFrameAutoProfiler";
   }

   my_whereStr = updateWhere( my_where );
   my_howStr   = updateHow( my_how );

   if(( my_mode == EVX_PROFILER_AUTOMATIC ) || my_start )
      my_data.AppendReport( "--------------- Enabling :" + my_whereStr + EOLINE );

   if( my_stop )
      my_data.AppendReport( "--------------- Disabling:" + my_whereStr + EOLINE );

   if( my_show )
   {
      my_data.AppendReport( "--------------- Showing  :" + my_howStr + EOLINE );
      if( my_how.isSet( ProfilerHow::DO_WFC ))
         my_data.AppendReport( "                WFC Name :" + SPACE + my_name + EOLINE );

      if(( my_time.get_start() >= 0 ) || ( my_time.get_stop() >= 0 ))
         my_data.AppendReport( "                TimeFrame:" + SPACE +
                               my_startTime + SPACE + "to" + SPACE + my_stopTime + EOLINE );

      if( my_path && my_how.isSet( ProfilerHow::DO_HTML ) && !my_pathClear )
         my_data.AppendReport( "                Pathname :" + SPACE + my_path + EOLINE );

      if( my_file && !my_fileClear )
         my_data.AppendReport( "                Filename :" + SPACE + my_file + EOLINE );

      if( my_unitGiven && !my_unitClear )
      {
         const char* unit = my_unit;
         if( my_unit && ( strcmp( my_unit, "=" ) == 0 )) unit = "All";
         my_data.AppendReport( "                Unit Name:" + SPACE + unit + EOLINE );
      }

      if( my_precisionGiven )
         my_data.AppendReport( "                Precision:" + SPACE + my_precisionStr + EOLINE );
   }

   if( my_reset )
      my_data.AppendReport( "--------------- Resetting:" + my_whereStr + EOLINE );

   return true;
}

//******************************************************************************
#if defined(AUTOPROFILER_TEST)
void profiler_setup_test( int argc, const char* argv[] )
{
//    cout << ProfilerSetup::help( true )
//         << "--------------------------------------------------------------------------------"
//         << endl << endl;

   ProfilerSetup ps( argc, argv );
   const ENVDebugOptionData& data = ps.data();

   if( data.hasErrorMsg() )
      cout << "ERRORS! " << data.GetErrorMsg() << endl;
   if( data.hasUnknownArgs() )
      cout << "Unknown: " << data.GetUnknownArgs() << endl;

   ps.setupControl();

   if( data.hasReport() )
      cout << data.GetReport() << endl;
}

#endif
//==============================================================================
