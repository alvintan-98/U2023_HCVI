////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1997
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      Source_Selection.cxx
// Created:     Sep 18, 1997
//
// Description: Because of the mulitple methods per one library file, this class
//              is being created to store the .cxx filename of the method to be
//              used for creating the Makefile.  It is also used for generating
//              the error message for the dynamic linked method.
//
// History:     Date     Init. Comments
//              -------- ----- -------------------------------------------------
//              09/18/97  rst  Initial implementation by rajanee
//              08/18/98  rst  Bug in set_evso_fullname, when only filename is
//                             given. 
//              08/31/98  rst  Modify so it can be compiled under STAND_ALONE.
//              04/01/99  rst  Memory leak in getcwd(), so add a static char.
//              03/02/00  rst  Modify so that Both resolving a path and
//                             expanding a path can accept a file as well.
//              08/13/01  ming LTXun16180: LTX_TESTER_TYPE replaced with TESTER.
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************


#include <string.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>
#include <limits.h>
#include <signal.h>

#if defined(STAND_ALONE)
#include <stdio.h>
#include <assert.h>
#endif

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <Source_Selection.hxx>
#include <EV_Buf.hxx>

#if defined(PHASE_EXEC_LIB) || defined(PHASE_EV_LIB)
#include <primitives.h>
#endif

#include <CompileUnderSystem.hxx>
#include "include/DLLFileStatus.hxx"

using namespace std;

// CONSTANT DECLARATION ********************************************************

const int   MAX_PATH   = PATH_MAX;  // use PATH_MAX from <limits.h>
const char* TXT_MK_EXT = ".tmk";   // extension for the ascii for makefile
const char* DLL_EXT    = ".evso";

//this one is only for SS's debug message, not important - yux 10/20/2003
static const char* SS_DISPLAY = ( const char* )getenv( "SS_DISPLAY" );

//this one is class variable becomes global, need to take care of it
EV_RefString Source_Selection::TESTER_TYPE;
const char*  Source_Selection::CUSTOMER_TM  = "/customer/test_methods";
const char*  Source_Selection::COMMON_TM    = "/common/test_methods";

// GLOBAL VARIABLE DECLARATION *************************************************

Source_Selection* Source_Selection::my_unique_selection = 0;  // unique instance

// CLASS IMPLEMENTATION ********************************************************

// PURPOSE: Source Node constructor.
// RECEIVE: the_filename - the name of the file.
//          the_type     - the type of the file.
Source_Selection::Source_Node::Source_Node( const char*                   the_filename,
                                            Source_Selection::type_select the_type )
   : my_type( the_type )
{
   my_filename = new char[ strlen( the_filename ) + 1 ];
   assertion( my_filename, "Unable to create Source_Node::my_filename" );
   strcpy( my_filename, the_filename );
} // Source_Node::Source_Node */

//------------------------------------------------------------------------------
// PURPOSE: Source Node destructor
Source_Selection::Source_Node::~Source_Node( void )
{
   if( my_filename ) delete[] my_filename;
   my_filename = 0;
   my_type     = UNKNOWN;
} // Source_Node::~Source_Node */

//------------------------------------------------------------------------------
// PURPOSE: Source Selection constructor
// RECEIVE: the_size - the size of the max files allowed
Source_Selection::Source_Selection( unsigned int the_size )
   : my_evso_filename( 0 ),
     my_evso_directory( 0 ),
     my_working_directory( 0 ),
     my_startup_directory( 0 ),
     my_path_as_in_eva( 0 ),
     my_source_list( new Source_Node*[ the_size ] ),
     my_error_buf(),
     my_max_files( the_size ),
     my_total_files( 0 ),
     my_total_dynamic( 0 ),
     my_total_static( 0 ),
     my_total_unlink( 0 ),
     my_build_dynamic( 0 ),
     my_relink_ev_exec( 0 ),
     my_makefile_edit( 1 ),
     my_flavor()
{
   assertion( my_source_list, "Unable to create list of source file" );
   for( unsigned ii = 0; ii < my_max_files; ii++ ) my_source_list[ ii ] = 0;
} // Source_Selection::Source_Selection */

//------------------------------------------------------------------------------

int Source_Selection::is_select( int the_index ) const
{
   return( is_dynamic( the_index ) || is_static( the_index ));
} // Source_Selection::is_select */


//------------------------------------------------------------------------------
// RETURNS: an instance of Source_Selection
Source_Selection* Source_Selection::instance( void )
{
   if( my_unique_selection == 0 ) my_unique_selection = new Source_Selection();
   return my_unique_selection;
} // RT_List::instance */


//------------------------------------------------------------------------------
// PURPOSE: To reset all the type of the files in source selection to UNKNOWN.
void Source_Selection::reset_all( void )
{
   for( int ii = 0; ii < total_files(); ii++ )
      my_source_list[ ii ]->set_type( UNKNOWN );

   my_total_dynamic = 0;
   my_total_static  = 0;
   my_total_unlink  = 0;
} // Source_Selection::reset_all */

//------------------------------------------------------------------------------
// RETURNS: The name of the file at the index given.  If the index is out of the
//          range, an empty string is returned.
// RECEIVE: the_index - the index of the file to be retrieved.
const char* Source_Selection::filename( int the_index ) const
{
   return ( validate( the_index )
            ? my_source_list[ the_index ]->filename()
            : "" );
} // Source_Selection::filename */

//------------------------------------------------------------------------------
// RETURNS: The name of the file at the index given.  If the index is out of the
//          range, an empty string is returned.
// RECEIVE: the_index - the index of the file to be retrieved.
const char* Source_Selection::get_fullname( int the_index ) const
{
   if( !validate( the_index )) return "";
   static char fullname[ MAX_PATH ];
   const char* path = evso_dir();
   if(( path == 0 ) || ( path[0] == 0 )) path = working_dir();
   if(( path == 0 ) || ( path[0] == 0 )) path = startup_dir();
   sprintf( fullname, "%s/%s", path, filename( the_index ));
   return fullname;
} // Source_Selection::get_fullname */

//------------------------------------------------------------------------------
// RETURNS: The name of the file at the index given.  If the index is out of the
//          range, an empty string is returned.
// RECEIVE: the_index - the index of the file to be retrieved.
const char* Source_Selection::get_subdir_fullname( int the_index, unsigned the_level ) const
{
   if( !validate( the_index )) return "";
   static char fullname[ MAX_PATH ];
   const char* path = evso_subdir( the_level );
   if(( path == 0 ) || ( path[0] == 0 )) path = working_dir();
   if(( path == 0 ) || ( path[0] == 0 )) path = startup_dir();
   sprintf( fullname, "%s/%s", path, filename( the_index ));
   return fullname;
} // Source_Selection::get_subdir_fullname */
//------------------------------------------------------------------------------
// RETURNS: the DLL_EXT full name -- including the path and the name.
const char* Source_Selection::evso_fullname( void ) const
{
   static char fullname[ MAX_PATH ] = "";
   memset( fullname, 0, sizeof( char[MAX_PATH] ));
   sprintf( fullname, "%s/%s", evso_dir(), evso_filename() );
   return fullname;
} // Source_Selection::evso_fullname */

//------------------------------------------------------------------------------
// RETURNS: the DLL_EXT full name -- including the path and the name.
const char* Source_Selection::evso_subdir_fullname( unsigned the_level ) const
{
   static char fullname[ MAX_PATH ];
   memset( fullname, 0, sizeof( char[MAX_PATH] ));
   sprintf( fullname, "%s/%s", evso_subdir( the_level ), evso_filename() );
   return fullname;
} // Source_Selection::evso_fullname */

//------------------------------------------------------------------------------
const char* Source_Selection::evso_subdir( unsigned the_level ) const
{
   static EV_RefString fullname;
   if( TESTER_TYPE.isEmpty() || ( the_level <= 0 )) return evso_dir();

   fullname = evso_dir() + get_justSubdir( the_level, false );
   return fullname.getSafeString();
} // Source_Selection::evso_subdir */

//------------------------------------------------------------------------------
// PURPOSE: To set both the DLL path and DLL_EXT filename.
// RECEIVE: the_filename - the full name of the DLL_EXT file.
void Source_Selection::set_evso_fullname( const char* the_filename )
{
   if(( the_filename == 0 ) || ( the_filename[0] == 0 )) return;
   if( chk_enVision_dll( the_filename ) == 0 ) return;

   const char* evso_file = strrchr( the_filename, '/' );
   char        path[ PATH_MAX ] = "";
   if( evso_file == 0 )
   {
      set_evso_file( the_filename );
      getcwd( path, PATH_MAX );
      if (path[0]) set_evso_dir(path);
      return;
   }

   set_evso_file( evso_file+1 );
   strcpy( path, the_filename );
   path[ ( strlen( path ) - strlen( evso_file )) ] = 0;
   set_evso_dir( path );
} // Source_Selection::set_evso_fullname */

//------------------------------------------------------------------------------
// PURPOSE: To set the DLL_EXT filename.
// RECEIVE: the_filename - the name of the DLL_EXT file.
void Source_Selection::set_evso_file( const char* the_filename )
{
   if(( the_filename == 0 ) || ( the_filename[0] == 0 )) return;
   if( chk_enVision_dll( the_filename ) == 0 ) return;
   if( my_evso_filename )
   {
      if( strcmp( my_evso_filename, the_filename ) == 0 ) return;
      delete[] my_evso_filename;
      my_evso_filename = 0;
   }

   my_evso_filename = new char[ strlen( the_filename ) + 1 ];
   assertion( my_evso_filename, "Unable to create my_evso_filename" );
   strcpy( my_evso_filename, the_filename );
   my_makefile_edit = 0;        // change in Source_Selection list.
} // Source_Selection::set_evso_file

//------------------------------------------------------------------------------
// PURPOSE: To set the DLL directory.
// RECEIVE: the_path - the path of where the DLL_EXT file is in.
void Source_Selection::set_evso_dir( const char* the_path )
{
   if(( the_path == 0 ) || ( the_path[0] == 0 )) return;
   if( my_evso_directory )
   {
      if( strcmp( my_evso_directory, the_path ) == 0 ) return;
      delete[] my_evso_directory;
      my_evso_directory = 0;
   }

   const char* path = expanding_path( the_path );
   my_evso_directory = new char[ strlen( path ) + 1 ];
   assertion( my_evso_directory, "Unable to create my_evso_working" );
   strcpy( my_evso_directory, path );
   my_makefile_edit = 0;        // change in Source_Selection list.
} // Source_Selection::set_evso_dir */

//------------------------------------------------------------------------------
// PURPOSE: To set the working directory.
// RECEIVE: the_path - the path of where the user is currently working on.
void Source_Selection::set_working_dir( const char* the_path )
{
   if( my_working_directory )
   {
      delete[] my_working_directory;
      my_working_directory = 0;
   }

   if(( the_path == 0 ) || ( the_path[0] == 0 )) return;

   const char* path = expanding_path( the_path );
   my_working_directory = new char[ strlen( path ) + 1 ];
   assertion( my_working_directory, "Unable to create my_working_directory" );
   strcpy( my_working_directory, path );
} // Source_Selection::set_working_dir */


//------------------------------------------------------------------------------
// RETURNS: The path that is accessible.  This function checks the path in the
//          following order:
//             1. if a dynamic link is requested, only the directory where
//                DLL_EXT file is in.
//          OR
//             1. the directory where the user is working on.
//             2. the directory where the tool starts.
const char* Source_Selection::chk_path_accessible( int the_write ) const
{
   int mode = R_OK | X_OK | ( the_write ? W_OK : 0 );
   if(( total_dynamic() > 0 ) && ( access( evso_dir(), mode ) == 0 ))
      return evso_dir();        // if dynamic, only the evso directory

   if( access( working_dir(), mode ) == 0 ) return working_dir();
   if( access( startup_dir(), mode ) == 0 ) return startup_dir();
   return "";
} // Source_Selection::chk_path_accessible */

//------------------------------------------------------------------------------
// RETURNS: number of source files not found in the directory given by the_path.
// RECEIVE: the_date_chk    - integer indicating whether to look at the date
//                            differences in the source file in the list and
//                            the DLL_EXT file.
//          the_array       - a storage for the result.
//                                0 - the file is in the current directory.
//                                1 - no file found in the current directory.
//                               -1 - the file is newer than the DLL_EXT file.
//          the_path        - the path where the file is to be checked.
//          the_out_of_date - a storage for indicating whether an DLL_EXT file
//                            is out-of-date or not.
//          the_diff_build  - a storage for indicating whether an DLL_EXT file
//                            is from different build, by comparing the time of
//                            last data modification with the time of last data
//                            modifiction of target_name.h
int Source_Selection::chk_source_existence( int         the_date_chk,
                                            int         the_array[],
                                            const char* the_path,
                                            int&        the_out_of_date,
                                            int&        the_diff_build ) const
{
   char evso_full_filename[ MAX_PATH ];
   sprintf( evso_full_filename, "%s/%s", the_path, evso_filename() );

   the_diff_build = 0;
   const char* tester_type = TESTER_TYPE;
   if( !tester_type ) tester_type = "DNT";
   if( getenv( "CUSTOMER_DIR" ))
   {
      char        tgt_filename[ MAX_PATH ];
      snprintf( tgt_filename, MAX_PATH, "%s/include/%s/target_name.h",
               getenv( "CUSTOMER_DIR" ), tester_type );
      if( the_date_chk &&
          ( check_file_date( tgt_filename, evso_full_filename ) > 0 ))
         the_diff_build = 1;
   }

   int no_source_file = 0;
   for( int ii = 0; ii < total_files(); ii++ )
      if( is_select( ii ) || is_unlink( ii ))
      {
         char source_filename[ MAX_PATH ];
         sprintf( source_filename, "%s/%s", the_path, filename( ii ));
         if( access( source_filename, F_OK ) == -1 )
         {
            no_source_file++;
            the_array[ ii ] = 1;
         }
         else if( the_date_chk &&
                  ( check_file_date( source_filename, evso_full_filename ) > 0 ))
         {
            the_array[ ii ] = -1;
            the_out_of_date = 1;
         }
         else
            the_array[ ii ] = 0;
      } // if select or unlink
   return no_source_file;
} // Source_Selection::chk_source_existence */

//------------------------------------------------------------------------------
// RETURNS: success if able to copy the file at the given index from the_from to
//          the_to.
// RECEIVE: the_index - the index of the source file
//          the_from  - the directory where the source is in.
//          the_to    - the directory where the source will be in.
int Source_Selection::copy_source_file( int         the_index,
                                        const char* the_from,
                                        const char* the_to ) const
{
   if( !(( 0 <= the_index ) && ( the_index < total_files() ))) return 0;

   const char* file = filename( the_index  );

   char  name[ 256 ];
   strcpy( name, file );
   char* ext  = strstr( name, ".cxx" );
   if( ext ) ext[0] = 0;

   char  buf[ MAX_PATH ];
   sprintf( buf, "cp -p %s/%s* %s", the_from, name, the_to );
   system( buf ); // run command

   sprintf( buf, "%s/%s.cxx", the_to, name );
   chmod( buf, 00660 );

   return 1;
} // Source_Selection::copy_source_file */


//------------------------------------------------------------------------------
// PURPOSE: To remove all the files from the list.
void Source_Selection::remove_all_files( void )
{
   for( int ii = ( total_files() - 1 ); ii >= 0; ii-- )
   {
      Source_Node* killed = my_source_list[ ii ];
      decrement_type( killed->get_type() );
      if( killed ) delete killed;
      my_source_list[ ii ] = 0;
   }

   my_total_files = 0;
} // Source_Selection::remove_all_files */


//------------------------------------------------------------------------------
// RETURNS: number of file no in the access path.  Check if the list of the file
//          is in the path which is accessible.  If not, from the path_from.
//          This function is being called most likely when the user
//          dynamic/static linking from the build dir.
// RECEIVE: the_from - the name of the path where it is from.
// NOTES:   The access path is a path that is accessible.  It is one of the
//          evso directory, the working directory or the startup directory.
//          Please refer to the member function "chk_path_accessible()".  It is
//          the user's responsibility for check which is the accessible path.
int Source_Selection::chk_N_copy_files( const char* the_from ) const
{
   const char* path = chk_path_accessible( 1 );
   if(( path == 0 ) || ( path[0] == 0 )) return 0;

   int   out_of_date = 0;
   int   diff_build  = 0;
   int*  array       = new int[ total_files() ];
   assertion( array, "Unable to create array of int" );
   int   no_file     = chk_source_existence( 0, array, path, out_of_date,
                                             diff_build );

   if( no_file )
      for( int ii = 0; ii < total_files(); ii++ )
         if( is_select( ii ) && array[ ii ] )
            copy_source_file( ii, the_from, path );

   if( array ) delete[] array;
   return no_file;
} // Source_Selection::chk_N_copy_files */


//------------------------------------------------------------------------------
// PURPOSE: To create the error message with the file in the Source_Selection.
// RECEIVE: the_error - the error to be displayed.
//          the_notes - integer adding NOTES.
void Source_Selection::list_error( const char* the_error, int the_notes )
{
   set_error_result( the_error, 1, 0, the_notes );
} // Source_Selection::listing_error */


//------------------------------------------------------------------------------
const char* Source_Selection::error_result( void ) const
{
   return ( !my_error_buf.isEmpty() ? my_error_buf.getSafeString() : "Dynamic Link Test Methods:\n" );
} // Source_Selection::startup_dir */

//------------------------------------------------------------------------------
// PURPOSE: To set the error with listing of the filename and type.
// RECEIVE: the_error - error to be displayed.
//          the_list  - integer indicating if want a list of file
//          the_array - an array indicating whether a file is missing from the
//                      directory checked or is newer than the DLL_EXT file.  If
//                      an array is given, the size must be >= total_files().
//                      No check for the index in the array.
//          the_notes - integer indicating if want a notes attached.
void Source_Selection::set_error_result( const char* the_error, int the_list,
                                         const int*  the_array, int the_notes )
{
   if(( the_error == 0 ) || ( the_error[0] == 0 ))
   {
      my_error_buf = NULL;
      return;
   }

   EV_RefString buffer;
   if( the_list )
   {
      for( int ii = 0; ii < total_files(); ii++ )
      {
         if( is_select( ii ) || is_unlink( ii ))
         {
            if( the_array && ( the_array[ ii ] > 0 ))
               buffer.concatSprintf( "\n\t  %-8s", "missing" );
            else if( the_array && ( the_array[ ii ] < 0 ))
               buffer.concatSprintf( "\n\t  %-8s", "newer" );
            else
               buffer.concatSprintf( "\n\t  %-8s", "" );
         }

         if( is_dynamic( ii ))
            buffer.concatSprintf( "D: %s", filename( ii ));
         else if( is_static( ii ))
            buffer.concatSprintf( "S: %s", filename( ii ));
         else if( is_unlink( ii ))
            buffer.concatSprintf( "U: %s", filename( ii ));
      } // for
      if( the_notes )
         buffer.concatSprintf( "\n\nNotes:  S - static;  D - dynamic;  U - unlink" );
   } // if asking for a list

   char buf1[ 256 ] = "";
   char buf2[ 256 ] = "";
   if( total_dynamic() > 0 )
   {
      if( strlen( evso_dir() ) > 0 )
         sprintf( buf1, "\tDirectory = %s\n", evso_dir() );
      if( strlen( evso_filename() ) > 0 )
         sprintf( buf2, "\tFilename  = %s\n", evso_filename() );
   }
   else
   {
      if( strlen( working_dir() ) > 0 )
         sprintf( buf1, "\tWorking Dir = %s\n", working_dir() );
      if( strlen( startup_dir() ) > 0 )
         sprintf( buf2, "\tStartup Dir = %s\n", startup_dir() );
   }

   const char* DLL_HEADER = "Dynamic Link Test Methods:\n";

   my_error_buf = DLL_HEADER;
   my_error_buf += buf1;
   my_error_buf += buf2;
   my_error_buf += "\n\t";
   my_error_buf += the_error;
   my_error_buf += "\n" + buffer;
} // Source_Selection::set_error_result */

//------------------------------------------------------------------------------
// PURPOSE: To decrement the type.
// RECEIVE: the_type - the type to be decremented.
void Source_Selection::decrement_type( Source_Selection::type_select the_type )
{
   switch( the_type )
   {
//       case STATIC:  my_total_static--; break;
      case DYNAMIC: my_total_dynamic--; break;
      case UNLINK:  my_total_unlink--; break;
      case UNKNOWN:
      default:      break;
   }
} // Source_Selection::decrement_type */


//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
off_t get_file_size( const char* the_filename )
{
   struct stat buf;    memset( &buf, 0, sizeof( struct stat ));
   if( the_filename && the_filename[0] && ( stat( the_filename, &buf ) != -1 ))
      return buf.st_size;
   return 0;
} // get_file_size */

//------------------------------------------------------------------------------
// RETURNS: positive if the first file is later than or same time as the second
//          negative if the second file is later than the first
//          zero     if one of the argument given is empty string
// RECEIVE: the_first  - the fullname of the first file
//          the_second - the fullname of the second file
int Source_Selection::check_file_date( const char* the_first, const char* the_second )
{
   if(( the_first  == 0 ) || ( the_first[0]  == 0 )) return 0;
   if(( the_second == 0 ) || ( the_second[0] == 0 )) return 0;

   time_t first_time_stamp  = get_file_time( the_first );
   time_t second_time_stamp = get_file_time( the_second );
   
   if( first_time_stamp >= second_time_stamp ) return 1;
   return -1;
} // Source_Selection::check_file_date */

//------------------------------------------------------------------------------
bool Source_Selection::isTesterTypeEmpty( void )
{
   if( TESTER_TYPE.isEmpty() ) update_TESTER_TYPE();
   return TESTER_TYPE.isEmpty();
}

//------------------------------------------------------------------------------
const char* Source_Selection::get_TESTER_TYPE( void )
{
   if( TESTER_TYPE.isEmpty() ) update_TESTER_TYPE();
   return TESTER_TYPE.getSafeString();
}

//------------------------------------------------------------------------------
const char* Source_Selection::get_SYSTEM_TYPE( void )
{
   return CompileUnderSystem::CurSystemSubdir();
}

//------------------------------------------------------------------------------
void Source_Selection::update_TESTER_TYPE( void )
{
   TESTER_TYPE = getenv( "TESTER" );
   if( TESTER_TYPE.isEmpty() ) TESTER_TYPE = getenv( "LTX_TESTER_TYPE" );
} // Source_Selection::update_TESTER_TYPE */

//------------------------------------------------------------------------------
unsigned Source_Selection::get_subdirEVSOLevels( void )
{
   return 2;
}

//------------------------------------------------------------------------------
EV_RefString Source_Selection::get_justSubdir( unsigned the_level,
                                               bool     the_individual,
                                               bool     the_environment )
{
   EV_RefString evso;
   if( the_level <= 0 ) return evso;

   if( the_level >= 1 )
   {
      if( !isTesterTypeEmpty() ) evso += "/" + TESTER_TYPE;
      if( the_individual && ( the_level <= 1 )) return evso;
   }

   if( the_individual ) evso = NULL;
   if( the_level >= 2 )
      evso.concatSprintf( "/%s",
                          ( the_environment
                            ? CompileUnderSystem::ArchNameEnv().getSafeString()
                            : get_SYSTEM_TYPE() ));
   return evso;
}

//------------------------------------------------------------------------------
EV_RefString Source_Selection::createSubdirEVSO( const char* the_evso,
                                                 unsigned    the_level,
                                                 bool        the_subdir_ignore,
                                                 bool        the_environment )
{
   EV_RefString evso( the_evso );
   if( the_evso == NULL ) return evso;

   // Taking care of the filename, so the path is just a path
   int file = -1;
   if( chk_enVision_dll( the_evso ))
   {
      file = evso.locate( '/', 0, 1 );
      evso.truncate( file );
   }

   if( !the_subdir_ignore )
      for( unsigned ii = 1; ii <= get_subdirEVSOLevels(); ii++ )
      {
         EV_RefString str = get_justSubdir( ii, true, the_environment );
         int          pos = -1;
         while(( pos = evso.locate( str, 0, 1 )) >= 0 ) evso.truncate( pos );
      }

   evso += get_justSubdir( the_level, false, the_environment );
   evso.concatSprintf( "/%s", the_evso + file + 1 );
   return evso;
}


//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// PURPOSE: To change the extension of the file to the extension given
const char* change_extension( const char* the_file, const char* the_extension )
{
   if(( the_file == 0 ) || ( the_file[0] == 0 )) return "";

   static char buf[ PATH_MAX ] = "";
   sprintf( buf, "%s", the_file );

   char* filename  = strrchr( buf, '/' );   // name of the files
   char* extension = strrchr((( filename && filename[0] ) ? filename : buf ), '.' );
   if( extension )
      strcpy( extension, (( the_extension && the_extension[0] )
                          ? the_extension
                          : "" ));
   else if( the_extension && the_extension[0] )
      strcat( buf, the_extension );

   return buf;
} // change_extension */

//------------------------------------------------------------------------------
const char* dll_extension( void )
{
   return DLL_EXT;
} // dll_extension */

//------------------------------------------------------------------------------
const char* txt_mk_extension( void )
{
   return TXT_MK_EXT;
} // txt_mk_extension */

//------------------------------------------------------------------------------
// RETURNS: resolving into a relative path.  To resolve the_resolved_path into a
//          relative path where the starting point is the_from_path.
// RECEIVE: the_from_path       -- the full pathname.  It is a starting path or
//                                 the path where a relative path is referencing
//                                 from.
//          the_resolved_path   -- the full pathname.  It is a path to be
//                                 resolved into a relative path
//          the_from_a_file     -- integer indicating the from is a file
//          the_resolved_a_file -- integer indeicating the resolved is a file
// NOTES:   If either path is actually a file, the file portion will be ignored
//          when resolving.  However, the filename from the_resolved_path will
//          be appended to the relative path before returning to the caller.
//
// EXAMPLE: the_from_path:     /net/ABC/ENVISION/testcase/DNT
//          the_resolved_path: /net/ABC/ENVISION/testcase/DNT/cache
//          RESULT:            ./cache
//
// EXAMPLE: the_from_path:     /net/ABC/ENVISION/testcase/DNT/abc.cxx
//          the_resolved_path: /net/ABC/ENVISION/testcase/DNT/cache/xyz.cxx
//          RESULT:            ./cache/xyz.cxx
const char* resolving_path( const char* the_from_path,
                            const char* the_resolved_path,
                            int         the_from_a_file,
                            int         the_resolved_a_file )
{
   EV_RefString path( resolvingPath( the_from_path, the_resolved_path,
                                     the_from_a_file,
                                     the_resolved_a_file ));
   return EV_Buffer::Submit( path );
} // resolving_path */

//------------------------------------------------------------------------------
// RETURNS: the expanded path
// RECEIVE: the_relative_path   -- the path which may contains . or ..
//          the_startup         -- the startup directory
//          the_relative_a_file -- integer indicating the from is a file
//          the_startup_a_file  -- integer indeicating the resolved is a file
//          the_expand_each     -- for each '/', check if it is a link
// NOTES:   If either path is actually a file, the file portion will be ignored
//          when expanding.  However, the filename from the_relative_path will
//          be appended to the expanded path before returning to the caller.
//          Also, any environment variable, i.e. anything start with '$' will be
//          reserved when returned.
//
// EXAMPLE: the_relative_path: ./cache
//          the_startup:       $HOME/ENVISION/testcase/DNT
//          RESULT:            $HOME/ENVISION/testcase/DNT/cache
//
// EXAMPLE: the_relative_path: ./cache/abc.cxx
//          the_startup:       $HOME/ENVISION/testcase/DNT/xyz.cxx
//          RESULT:            $HOME/ENVISION/testcase/DNT/cache/abc.cxx
const char* expanding_path( const char* the_relative_path,
                            const char* the_startup,
                            int         the_relative_a_file,
                            int         the_startup_a_file,
                            int         the_expand_each )
{
   EV_RefString path( expandingPath( the_relative_path, the_startup,
                                     the_relative_a_file,
                                     the_startup_a_file,
                                     the_expand_each ));
   return EV_Buffer::Submit( path );
} // expanding_path */

//------------------------------------------------------------------------------
const char* strip_spaces( const char* the_string )
{
   EV_String str( the_string );
   str.stripAll( ' ' );
   return EV_Buffer::Submit( str.getSafeString() );
} // strip_spaces */

//------------------------------------------------------------------------------
int removing_a_file( const char* the_from, int the_directory, int the_force )
{
   if(( the_from == NULL ) || ( the_from[0] == 0 )) return 0;
   if( the_directory )
      rmdir( the_from );
   else
      unlink( the_from );

   if( the_force && ( access( the_from, F_OK ) == 0 ))
   {
      int   len = strlen( the_from ) + 10;
      char* buf = new char[len];  memset( buf, 0, sizeof( char ) * len );
      sprintf( buf, "rm -rf %s", the_from );
      system( buf ); // run command
      if( buf ) delete[] buf;
   }
   return( access( the_from, F_OK ) == -1 );
} // removing_a_file */

//------------------------------------------------------------------------------
// RETURNS: non-zero if the filename given has the_extension as an extension.
//          However, if no extension is given, non-zero will be returned.
// RECEIVE: the_filename  - the name of the file to be checked.
//          the_extension - the extension for checking.
int chk_extension( const char* the_filename, const char* the_extension )
{
   if(( the_filename == 0 ) || ( the_filename[0] == 0 )) return 0;
   if(( the_extension == 0 ) || ( the_extension[0] == 0 )) return 1;
   if( strlen( the_filename ) < strlen( the_extension )) return 0;

   // search until the end of the filename
   const char* prev = 0;
   const char* next = strstr( the_filename, the_extension );
   while( next )
   {
      prev = next;
      next = strstr( prev + strlen( the_extension ), the_extension );
   } // while

   return ( prev ? ( prev[ strlen( the_extension ) ] == 0 ) : 0 );
} // chk_extension */

//------------------------------------------------------------------------------
// RETURNS: non-zero if the filename given has DLL_EXT as an extension.
// RECEIVE: the_filename - the name of the file to be checked.
int chk_enVision_dll( const char* the_filename )
{
   return( chk_extension( the_filename, dll_extension() ));
} // chk_enVision_dll */

//------------------------------------------------------------------------------
// RETURNS: non-zero if the filename given has TXT_MK_EXT as an extension.
// RECEIVE: the_filename - the name of the file to be checked.
int chk_enVision_tmk( const char* the_filename )
{
   return( chk_extension( the_filename, txt_mk_extension() ));
} // chk_enVision_tmk */

//------------------------------------------------------------------------------
#if defined(PHASE_LTX_COM)
void assertion( void* the_ptr, const char* the_str )
{
   if( the_ptr ) return;
   cerr << "ASSERT: " << ( the_str ? the_str : "" ) << endl;
   assert( the_ptr );
} // assertion */
#else
void assertion( void* FOR_ASSERT( the_ptr ), const char* FOR_ASSERT( the_str ) )
{
   EV_ASSERT0( the_ptr, ( char* )the_str );
} // assertion */
#endif

//==============================================================================
