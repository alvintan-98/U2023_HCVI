////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2000
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Rajaneekara Techasaratoole (rajanee)
// Module:      EVSOExtRef.cxx
// Created:     May 12, 2000
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              05/12/00  rst  Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/stat.h>

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <EVSOExtRef.hxx>
#include <filestuff.h>

#include <EVO_ExternalRef.hxx>
#include <object_load.hxx>
#include "EVSOToBeInstalled.hxx"
#include "Source_Selection.hxx"

#include "mtplib/mtp_client.hxx"
#include "mtplib/nicif_client.hxx"
#include "mtplib/generate_notification.hxx"
#include "mtplib/mtbf_log.hxx"

using namespace std;

// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

static int my_autocompilation = 0;

void StripSpaces( const char* old_name,  char* new_name );

// CLASS IMPLEMENTATION ********************************************************

EVSOExtRef::EVSOExtRef( const char* the_evso_fullname, BaseSymbol* the_extref,
                        int         the_chk_parent_dir )
   : my_evso_file(),
     my_linked( 0 ),
     my_extref( the_extref ),
     my_given_evso(),
     my_using_given( false ),
     my_method(),
     my_saved( false )
{
   set_evso( the_evso_fullname, the_chk_parent_dir );
} // EVSOExtRef::EVSOExtRef */

//------------------------------------------------------------------------------
EVSOExtRef::~EVSOExtRef( void )
{} // EVSOExtRef::~EVSOExtRef */

//------------------------------------------------------------------------------
void EVSOExtRef::set_evso( const char* the_fullname, int the_parent_dir )
{
   TR_DEBUG2( EXTERNAL_REF, BIT_12, 0, "EVSOExtRef::set_evso( FullName<%s>, "
              "Parent<%d> )", EV_NS( the_fullname ), the_parent_dir );

   if(( the_fullname == 0 ) || ( the_fullname[0] == 0 )) return;
   my_evso_file = the_fullname;
   my_given_evso = my_evso_file;

   for( unsigned ii = Source_Selection::get_subdirEVSOLevels(); ii > 0; ii-- )
   {
      EV_RefString dir( Source_Selection::get_justSubdir( ii ));
      int pos = my_evso_file.locate( dir );
      if( pos >= 0 ) my_evso_file.removeSection( pos, dir.length() );
   }

   bool usingEvso = false;
   for( int ii = Source_Selection::get_subdirEVSOLevels();
        !usingEvso && ( ii >= 0 );
        ii-- )
      if( access( evso_subdir_fullname( ii ).getSafeString(), F_OK ) == 0 )
         usingEvso = true;

   if( !usingEvso )
      for( int ii = Source_Selection::get_subdirEVSOLevels();
         !usingEvso && ( ii >= 0 );
           ii-- )
         if( access( given_evso_subdir_fullname( ii ).getSafeString(), F_OK ) == 0 )
         {
            my_using_given = true;
            usingEvso = true;
            my_evso_file = my_given_evso;
         }

   TR_DEBUG2( EXTERNAL_REF, BIT_12, 0, "EVSOExtRef::set_evso - Evso<%s>\n"
              "                 SubDirEvso<%s>", my_evso_file.getSafeString(),
              evso_subdir_fullname().getSafeString() );
} // EVSOExtRef::set_evso */

//------------------------------------------------------------------------------
int EVSOExtRef::add_source( const char* the_fullname,
                            const char* the_prev_path,
                            const char* the_prev_cpath )
{
   TR_DEBUG3( EXTERNAL_REF, BIT_12, 0, "EVSOExtRef::add_source( FullName<%s> "
              "PrevPath - S<%s>;C<%s> )", EV_NS( the_fullname ),
              EV_NS( the_prev_path ), EV_NS( the_prev_cpath ));

   if(( the_fullname == 0 ) || ( the_fullname[0] == 0 )) return 0;
   if( chk_extension( the_fullname, txt_mk_extension() ))
      return add_from_tmk( the_fullname, the_prev_path, the_prev_cpath );

   return add_source_file( the_fullname );
} // EVSOExtRef::add_source */

//------------------------------------------------------------------------------
int EVSOExtRef::compile_n_link( void )
{
#if defined(PHASE_EV_LIB)
   if( ObjectProcess::is_syntax_checked() ) return 1;
#endif
   {
      ostream& os = ObjectProcess::get_log_stream();
      os << endl << "      EVSO File: " << evso_fullname() << endl;
      for( int jj = 0; jj < total_files(); jj++ )
         os << "         Source: " << source_fullname( jj ) << endl;
      os << "       Compiled? " << BooleanName( is_compiled() ) << endl;
   }

   if( is_compiled() ) return my_linked;

   DLLFileStatus status = chk_exist_n_date();
   ObjectProcess::get_log_stream() << status.print() << endl;
   if( status.is_set( DLLFileStatus::EMPTY )) return 1;
   if( status.is_set( DLLFileStatus::NO_PATH ))
   {
      EVSOToBeInstalled::addEVSOLoadingErrorMsg( my_evso_file );
      return 0;
   }

   // Need to recompile, but request not to recompile and no evso or request to
   // compile but unable to compile, so no linking will occur.
   int link = 1;
   if( status.is_set( DLLFileStatus::COMPILE ) &&
       (( !auto_compilation() && status.is_set( DLLFileStatus::NO_EVSO )) ||
        ( auto_compilation() && !compile_method( status ))))
   {
      EVSOToBeInstalled::addEVSOLoadingErrorMsg( my_evso_file );
      link = 0;
   }

   if( link && status.is_set( DLLFileStatus::DIFFVER ))
   {
      EVSOToBeInstalled::addEVSOLoadingErrorMsg( my_evso_file );
      link = 0;
   }

   if( link ) link = link_method();
   my_linked = 1;
   return link;
} // EVSOExtRef::compile_n_link */

//------------------------------------------------------------------------------
int EVSOExtRef::saving_evso_file( const char* the_prev_path,
                                  const char* the_prev_cpath,
                                  const char* the_tmk_file )
{
   TR_DEBUG5( EXTERNAL_REF, BIT_11, 0, "EVSOExtRef::Saving( PrevSPath<%s->%s>,\n"
              "                    PrevCPath<%s->%s>,\n"
              "                    TMK File<%s> )",
              EV_NS( the_prev_path ), source_pathname(), EV_NS( the_prev_cpath ),
              evso_pathname(), EV_NS( the_tmk_file ));

   if( my_saved || ( total_files() <= 0 )) return 1;

   DLLFileStatus status = chk_sources_only( chk_evso_only( DLLFileStatus::OK ), 1 );
   EV_RefString err( my_method.updateMethodFrom( the_prev_path, the_prev_cpath ));
   if( err.hasString() )
      tr_error_handler( ERR_ADVISORY, DYNAMIC_LINK_MID, TR, "ERROR_1_STR", 0,
                        __FILE__, __LINE__, err.getSafeString() );
   my_saved = true;
   return 1;
} // EVSOExtRef::saving_evso_file */

//------------------------------------------------------------------------------
EV_RefString EVSOExtRef::evso_subdir_fullname( unsigned the_level ) const
{
   return Source_Selection::createSubdirEVSO( my_evso_file.getString(),
                                              the_level, my_using_given );
} // EVSOExtRef::evso_subdir_fullname */

//------------------------------------------------------------------------------
EV_RefString EVSOExtRef::given_evso_subdir_fullname( unsigned the_level ) const
{
   return Source_Selection::createSubdirEVSO( my_given_evso.getString(),
                                              the_level, true );
} // EVSOExtRef::given_evso_subdir_fullname */

//------------------------------------------------------------------------------
const char* EVSOExtRef::evso_filename( void ) const
{
   int pos = my_evso_file.locate( '/', 0, 1 );
   return my_evso_file.getSafeString() + pos + 1;
} // EVSOExtRef::evso_filename */

//------------------------------------------------------------------------------
const char* EVSOExtRef::evso_pathname( void ) const
{
   return dir_part( my_evso_file.getSafeString() );
} // EVSOExtRef::evso_pathname */

//------------------------------------------------------------------------------
const char* EVSOExtRef::given_evso_pathname( void ) const
{
   return dir_part( my_given_evso.getSafeString() );
} // EVSOExtRef::evso_pathname */

//------------------------------------------------------------------------------
const char* EVSOExtRef::source_fullname( int the_index ) const
{
   return my_method.cxx_full( the_index );
} // EVSOExtRef::source_fullname */

//------------------------------------------------------------------------------
const char* EVSOExtRef::source_pathname( void ) const
{
   return dir_part( source_fullname( 0 ));
} // EVSOExtRef::source_pathname */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
int EVSOExtRef::auto_compilation( void )
{
   return my_autocompilation;
} // EVSOExtRef::auto_compilation */

//------------------------------------------------------------------------------
void EVSOExtRef::set_auto_compilation( int the_autocompilation )
{
   my_autocompilation = the_autocompilation;
} // EVSOExtRef::set_auto_compilation */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
int EVSOExtRef::add_from_tmk( const char* the_fullname,
                              const char* the_prev_path,
                              const char* the_prev_cpath )
{
   EV_RefString filename( the_fullname );
   EV_RefString pathname( dir_part( the_fullname ));
   bool         usingPrev = false;

   if( the_prev_path && ( usingPrev = bool( access( the_fullname, R_OK ) == -1 )))
      filename.sprintf( "%s/%s", the_prev_path, file_part( the_fullname ));

   my_linked = 0;
   my_method.Zap();

   if( access( filename, R_OK ) == -1 )
   {
      EV_RefString tmkFile( filename );
      bool         found = false;
      if( my_using_given )
         for( int ii = Source_Selection::get_subdirEVSOLevels(); ii >= 0; ii-- )
         {
            EV_RefString dir( Source_Selection::get_justSubdir( ii ));
            int pos = filename.locate( dir );
            if( pos >= 0 ) filename.removeSection( pos, dir.length() );
            if( access( filename, R_OK ) == 0 )
            {
               found = true;
               if( pathname.hasString() && !usingPrev )
                  pathname = dir_part( filename.getSafeString() );
            }
         }

      if( !found )
      {
         add_source_file( tmkFile );
         return( the_prev_path
                 ? saving_evso_file( the_prev_path, the_prev_cpath, the_fullname )
                 : compile_n_link() );
      }
   } // if

   my_method.updateFrTMK( filename, true, pathname.getString() );

   return( the_prev_path
           ? saving_evso_file( the_prev_path, the_prev_cpath, the_fullname )
           : compile_n_link() );
} // EVSOExtRef::add_from_tmk */

//------------------------------------------------------------------------------
int EVSOExtRef::add_source_file( const char* the_fullname )
{
   TR_DEBUG1( EXTERNAL_REF, BIT_12, 0, "EVSOExtRef::AddSource( FullName<%s> )",
              EV_NS( the_fullname ));
   if( my_method.isMethodEmpty() )  // So not .tmk and no .evso, need to set
      my_method.update_evso( evso_fullname(), true );

   return ( my_method.adding_cxx( the_fullname ) >= 0 );
} // EVSOExtRef::add_source_file */

//------------------------------------------------------------------------------
const DLLFileStatus EVSOExtRef::chk_exist_n_date( void ) const
{
   if( total_files() <= 0 ) return DLLFileStatus::EMPTY;
   return chk_source_n_date( chk_evso_only( DLLFileStatus::OK ), my_using_given );
} // EVSOExtRef::chk_exist_n_date */

//------------------------------------------------------------------------------
const DLLFileStatus EVSOExtRef::chk_source_n_date( const DLLFileStatus& the_type,
                                                      bool        the_given ) const
{
   DLLFileStatus          status = the_type + DLLFileStatus::OK;
   Source_Selection* ss = Source_Selection::instance();

   EV_RefString path( evso_pathname() );
   EV_RefString full( evso_fullname() );
   if( the_given )
   {
      path = given_evso_pathname();
      full = my_given_evso;
   }


   if( !status.is_set( DLLFileStatus::NO_PATH ))
   {
      ss->remove_all_files();
      ss->set_working_dir( path );
      ss->set_evso_fullname( full );
   }

   VNamePool err_buf;
   {
      err_buf.AddName( "Dynamic Link Application Methods:" );
      EV_String buffer;
      buffer.sprintf( "   CachePath = %s", path.getSafeString() );
      err_buf.AddName( buffer );
      buffer.sprintf( "   AsciiPath = %s", source_pathname() );
      err_buf.AddName( buffer );
      buffer.sprintf( "   Filename  = %s\n", evso_filename() );
      err_buf.AddName( buffer );
   }

   char build_id[100] = "";
   status = chk_diff_build( chk_sources_only( status, 0, &err_buf, 1 ),
                            build_id );

   char buf[1000] = "";
   if( status.is_set( DLLFileStatus::NO_PATH ))
      snprintf( buf, sizeof(buf), "   Unable to access the path" );
   else if( status.is_set( DLLFileStatus::DIFFVER ))
      snprintf( buf, sizeof(buf), 
               "     Unable to install the library due to the differences in the BuildID\n\n"
               "            Current BuildID: <%s>\n   Dynamic-Linked's "
               "BuildID: <%s>", ev_GetBuildId(), build_id );
   else if( status.is_set( DLLFileStatus::NO_EVSO ))
      snprintf( buf, sizeof(buf), "   No dynamic linked file" );
   else if( status.is_set( DLLFileStatus::COMPILE ))
      snprintf( buf, sizeof(buf), "   Dynamic linked file is out-of-date" );

   if( status.is_set( DLLFileStatus::MISSING ))
   {
      int len = strlen(buf);
      if (len > 0)
         snprintf( &buf[len], sizeof(buf) - len, " and some of the source files are missing");
      else
         snprintf( buf, sizeof(buf), "   Some of the source files are missing" );
   }

   if (buf[0])
   {
      const char* name = "DLL_SS_LISTING";
      if( status.is_set( DLLFileStatus::NO_PATH ) ||
          status.is_set( DLLFileStatus::NO_EVSO + DLLFileStatus::MISSING ) ||
         ( !auto_compilation() && status.is_set( DLLFileStatus::NO_EVSO )))
         name = "DLL_SS_LISTING_COMMENT";

      err_buf.InsertName( 4, buf );
      tr_error_handler( EVERROR, DYNAMIC_LINK_MID, TR, name, 0, __FILE__,
                        __LINE__, err_buf.GetOneBigString(),
                        "Unable to install the library file" );
   }

   return status;
} // EVSOExtRef::chk_source_n_date */

//------------------------------------------------------------------------------
const DLLFileStatus EVSOExtRef::chk_evso_only( const DLLFileStatus& the_type ) const
{
   DLLFileStatus status = the_type + DLLFileStatus::OK;

   // When it is not CUSTOMER_TM or COMMON_TM, check if system can create directory
   if( !my_evso_file.found( Source_Selection::CUSTOMER_TM ) &&
       !my_evso_file.found( Source_Selection::COMMON_TM ) &&
       !my_given_evso.found( Source_Selection::CUSTOMER_TM ) &&
       !my_given_evso.found( Source_Selection::COMMON_TM ))
   {
      EV_RefString dir( evso_pathname() +
                        Source_Selection::get_justSubdir( Source_Selection::get_subdirEVSOLevels(),
                                                          false, true ));
      for( CUSIterator ci; ci.more(); ci.next() )
         EVO_ExternalRef::check_N_make_path( ci.curr().archNameReplacement( dir ));

      if(( access( evso_pathname(), ( R_OK | X_OK )) == -1 ) &&
         ( access( given_evso_pathname(), ( R_OK | X_OK )) == -1 ))
         status = status + DLLFileStatus::NO_PATH;
   }

   // At least one of the subdirectory found
   for( int ii = Source_Selection::get_subdirEVSOLevels(); ii >= 0; ii-- )
      if( access( evso_subdir_fullname( ii ).getSafeString(), F_OK ) == 0 )
         return status;

   // After strip-out all the <arch> and <tester>, this is a direct path from
   // the ObjectProcessor, so the evso must be there
   for( int ii = Source_Selection::get_subdirEVSOLevels(); ii >= 0; ii-- )
      if( access( given_evso_subdir_fullname( ii ).getSafeString(), F_OK ) == 0 )
         return status;

   return ( status + DLLFileStatus::NO_EVSO + DLLFileStatus::COMPILE );
}

//------------------------------------------------------------------------------
const DLLFileStatus EVSOExtRef::chk_sources_only( const DLLFileStatus& the_type,
                                                  int         the_missing,
                                                  VNamePool*  the_buf,
                                                  int         the_date ) const
{
   DLLFileStatus status = the_type + DLLFileStatus::OK;
   bool error  = false;
   if( my_method.missing_file() )
   {
      status = status + DLLFileStatus::MISSING;
      error  = true;
      if( the_missing ) ; // Do nothing
   }

   if( the_date && my_method.out_of_date() )
   {
      status = status + DLLFileStatus::COMPILE;
      error  = true;
   }

   if( the_buf && error )
      the_buf->AddName( my_method.listFileInformation( the_date ));

   return status;
} // EVSOExtRef::chk_sources_only */

//------------------------------------------------------------------------------
bool isDifferentVersion( const char* the_evso,
                         bool        the_subdir_lookup,
                         char        the_id[],
                         bool        the_subdir_ignore )
{
   const char* fullname = the_evso;
   EV_RefString name;
   if( the_subdir_lookup )
   {
      int index = 0;
      while(( index <= Source_Selection::get_subdirEVSOLevels() ) &&
            (( fullname == NULL ) || ( access( fullname, F_OK ) == -1 )))
      {
         name = Source_Selection::createSubdirEVSO( the_evso, index, the_subdir_ignore );
         fullname = name.getString();
         index++;
      }
   }

   if(( fullname == NULL ) || ( access( fullname, F_OK ) == -1 )) return false;

   char buf[2048] = "";
   sprintf( buf, "strings %s | grep :bl8:", fullname );
   FILE* file = popen( buf, "r" );
   memset( buf, 0, sizeof( buf ));

   bool diffver = false;
   while( !diffver && fgets( buf, 2048, file ))
   {
      int len = strlen( buf );
      // Remove new char from end of the string
      if( buf[len-1] == '\n' ) buf[len-1] = '\0';
      if( ev_ValidateBuild( buf, 1 ) == FALSE )
      {
         diffver = true;
         strcpy( the_id, buf );
      }
      memset( buf, 0, sizeof( buf ));
   }

   pclose( file );
   return diffver;
}

//------------------------------------------------------------------------------
const DLLFileStatus EVSOExtRef::chk_diff_build( const DLLFileStatus& the_type,
                                                char        the_id[] ) const
{
   the_id[0] = '\0';

   if( isDifferentVersion( evso_fullname(), true, the_id, my_using_given ))
      return( the_type + DLLFileStatus::DIFFVER + DLLFileStatus::COMPILE );
   return( the_type + DLLFileStatus::OK );
} // EVSOExtRef::chk_diff_build */

//------------------------------------------------------------------------------
const char* EVSOExtRef::make_subdirectory( void ) const
{
   const char* TGT_NAME_ENV = "TARGET_NAME";
   static char path[1024]   = "";

   const char* evso_dir     = evso_pathname();
   int         index        = 0;
   do
   {
      snprintf( path, 1024, "%s/%s.%s.%d", evso_dir, EV_NS( getenv( TGT_NAME_ENV )),
               ev_GetTesterName(), index );
      index++;
   } while( access( path, F_OK ) == 0 );
   if( mkdir( path, 0777 ) == 0 ) return path;

   snprintf( path, 1024, "/tmp/%s.%s", EV_NS( getenv( TGT_NAME_ENV )),
            ev_GetTesterName());
   if( ( access( path, R_OK | W_OK | X_OK ) == -1 ) &&
       ( mkdir( path, 0777 ) == -1 ))
      return "";

   return path;
} // EVSOExtRef::make_subdirectory */

//------------------------------------------------------------------------------
int EVSOExtRef::compile_method( const DLLFileStatus& the_type ) const
{
   Source_Selection* ss = Source_Selection::instance();
   if( the_type.is_set( DLLFileStatus::MISSING ))
   {
      link_method();
      const char* new_path = make_subdirectory();
      if(( new_path == 0 ) || ( new_path[0] == 0 )) return 0;

      char name[1024] = "";
      sprintf( name, "%s/NEW_%s", new_path, evso_filename() );
      ss->set_evso_fullname( name );
      ss->chk_N_copy_files( evso_pathname() );
   } // if

   if( the_type.is_set( DLLFileStatus::DIFFVER ))
   {
      for( int ii = 0; ii < ss->total_files(); ii++ )
         if( ss->is_select( ii ))
            removing_a_file( change_extension( ss->get_fullname( ii ), ".o" ));
      removing_a_file( ss->evso_fullname() );

      for( int jj = 0; jj < ss->total_files(); jj++ )
         if( ss->is_select( jj ))
            removing_a_file( change_extension( ss->get_subdir_fullname( jj ), ".o" ));
      removing_a_file( ss->evso_subdir_fullname() );
   }

   if( !my_method.updateMakefile( CompileUnderSystem::CurrentSystem(), false,
                                  false ))
   {
      tr_error_handler( EVERROR, DYNAMIC_LINK_MID, TR, "ERROR_1_STR", 0,
                        __FILE__, __LINE__, "Unable to create Makefile" );
      return 0;
   }

   if( invoke_make() == 0 )
   {
      tr_error_handler( EVERROR, DYNAMIC_LINK_MID, TR, "ERROR_1_STR", 0,
                        __FILE__, __LINE__, "Unable to invoke make" );
      return 0;
   }

   for( int ii = Source_Selection::get_subdirEVSOLevels(); ii >= 0; ii-- )
      if( access( my_method.evso_subdir_full( ii ), F_OK ) == 0 )
         return 1;

   tr_error_handler( EVERROR, DYNAMIC_LINK_MID, TR, "DLL_NO_EVSO_FOUND", 0,
                     __FILE__, __LINE__, ss->evso_subdir_fullname(),
                     ss->evso_fullname() );
   return 0;
} // EVSOExtRef::compile_method */

//==============================================================================
int EVSOExtRef::LoadAllEVSO( void )
{
   return EVSOToBeInstalled::loadAllLibraries(false);
}

//------------------------------------------------------------------------------
int EVSOExtRef::LoadDefaultUnso()
{
   return EVSOToBeInstalled::loadAllLibraries(true);
}

//------------------------------------------------------------------------------
int EVSOExtRef::link_method( void ) const
{
   Source_Selection* ss = Source_Selection::instance();

   EV_RefString filename;
   int          diffname;
   bool         found = false;
   for( int ii = Source_Selection::get_subdirEVSOLevels(); !found && ( ii >= 0 ); ii-- )
   {
      filename = evso_subdir_fullname( ii );
      diffname = filename.compare( ss->evso_subdir_fullname( ii ));
      if( diffname ) filename = ss->evso_subdir_fullname( ii );
      if( access( filename.getSafeString(), F_OK ) == 0 ) found = true;
   }

   if( !found ) filename = my_given_evso;
   EVSOToBeInstalled::addLibrary( filename, ( diffname ? NULL : my_extref ));
   return 1;
} // EVSOExtRef::link_method */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
ostream& operator<<( ostream& os, const EVSOExtRef& the_evso )
{
   os << "EVSO File: " << the_evso.evso_fullname() << endl;
   for( int ii = 0; ii < the_evso.total_files(); ii++ )
      os << "Source: " << the_evso.source_fullname( ii ) << endl;
   os << "Is compiled? " << BooleanName( the_evso.is_compiled() ) << endl;
   return os;
} // overload operator<< for EVSOExtRef */

//------------------------------------------------------------------------------
ostream& operator<<( ostream& os, const EVSOExtRef* the_evso )
{
   return ( the_evso ? operator<<( os, *the_evso ) : os );
} // overload operator<< for EVSOExtRef */

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
int notify_nicif( const char* the_filename, int the_success )
{
   if( ObjectProcess::is_stand_alone() ) return 1;


   STS       sts;
   SOCK_IPC* socket     = MTP_Client::GetSocket( eNicif, sts );
   ostream& os = ObjectProcess::get_log_stream();
   if( !sts.ok() )
   {
      os << "      Unable to setup the socket between ObjectProcessor and "
         << "Nicif because " << EV_NS( sts.msg() ) << endl;
      return 0;
   }

   sts.clear();
   NICIF_CLIENT nc( socket, ( int )tr_sp->test_head + 1, sts );
   if( !sts.ok() )
   {
      os << "      Unable to setup the NICIF_CLIENT because "
         << EV_NS( sts.msg() ) << endl;
      return 0;
   }

   sts.clear();


   nc.set_envision_loaded(( the_success ? YES : NO ), sts );

   if( !sts.ok() )
   {
      os << "      Unable to communicate with nicif because "
         << EV_NS( sts.msg() ) << endl;
      return 0;
   } // if sts is not ok

   sts.clear();
   return 1;
} // notify_nicif */
//------------------------------------------------------------------------------

static const char* get_tester_name( const char* the_error,
                                    const char* the_filename,
                                    int         the_is_cadence = 0 )
{
   static const char* TESTER_SIM_NAME = "LTX_TESTER";
   static const char* tester_sim_name = tr_sp->tester_name;
   if(( tester_sim_name == 0 ) || ( tester_sim_name[0] == 0 ))
      tester_sim_name = ( const char* )getenv( TESTER_SIM_NAME );

   if(( tester_sim_name == 0 ) || ( tester_sim_name[0] == 0 ))
   {
	   char *ts_name = getenv("TESTER_NAME");
	   if( ts_name != NULL )
	   {
		   char *buf = new char[strlen(ts_name) + 20];
		   sprintf(buf,"TESTER_SIM_NAME=%s",ts_name);
		   putenv(buf);
		   tester_sim_name = ts_name;
	   }
   }


   if(( tester_sim_name == 0 ) || ( tester_sim_name[0] == 0 ))
   {
      tr_error_handler( ERR_EVERROR, EV_OBJLOAD, TR, "AIO_NO_TESTER_NAME", 0,
                        __FILE__, __LINE__, ( the_is_cadence ? "Cadence " : "" ),
                        EV_NS( the_error ), EV_NS( the_filename ));
      return "ltx_sim";
   }
   return tester_sim_name;
} // get_tester_name */

//------------------------------------------------------------------------------
int notify_optool( const EVX_PROGRAM_STATE the_state, const char* the_comment,
                   const char*             the_filename )
{
   if( ObjectProcess::is_stand_alone() ) return 1;
   extern int tr_sw_test_program;
   if( tr_sw_test_program == 1 ) return 1;

   GenerateStateNotification *notify = ObjectProcess::get_state_notifier();
   if (notify == NULL) {
      const char* tester_sim_name = get_tester_name( "Unable to notify the EVX "
						     "Operator Tool about loading ",
						     EV_NS( the_filename ));

      STS sts;
      notify = new GenerateStateNotification( ( char* )tester_sim_name,
					      ( int )tr_sp->test_head + 1,
					      sts );
      if( !sts.ok() )
      {
	 ObjectProcess::get_log_stream() << "      Unable to create the "
					 << "GenerateStateNotification object "
					 << "for notify the EVX Operator Tool "
					 << "because " << EV_NS( sts.msg() )
					 << endl;
	 return 0;
      } // if sts is not ok

      ObjectProcess::set_state_notifier(notify);
   }

   STS sts;
   notify->programChange( the_state, EV_NS( the_comment ), sts );
   return 1;
} // notify_optool */

//------------------------------------------------------------------------------
int loging_event( const char* the_filename, int the_binary, int the_overlay )
{
   if(( the_filename == 0 ) || ( the_filename[0] == 0 )) return 0;

   STS sts;
   sts.clear();
   log_event( ( NC_TEXT )get_tester_name( "Logging event", the_filename,
   0
              ),

              (( NC_TEXT )( the_overlay ? "overlay" : "load" )),
              (( NC_TEXT )( the_binary ? "object" : "source" )),
              ( NC_TEXT )EV_NS( file_part( the_filename )),
              ( NC_TEXT )EV_NS( dir_part( the_filename )),
              &sts, ( tr_sp->test_head + 1 ));
   if( !sts.ok() )
      ObjectProcess::get_log_stream() << "ERROR  Unable to log the event: "
                                      << EV_NS( sts.msg() ) << endl;

   return 1;
} // loging_event */


//==============================================================================
