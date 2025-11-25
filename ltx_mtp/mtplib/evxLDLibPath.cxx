////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      evxLDLibPath.cxx
// Created:     Feb 20, 2004
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              02/20/04  rst  Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

#include <limits.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <stdio.h>

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include "evxLDLibPath.hxx"

// CONSTANT DECLARATION ********************************************************

static const char*  ENVDEBUG_LIBRARY = 0;
const char*         LD_LIB           = "LD_LIBRARY_PATH";

// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************

envDbgData::envDbgData( const char* the_report,
                        const char* the_error,
                        const char* the_unknownArgs,
                        const char* the_help )
   : my_report( NULL ),
     my_error( NULL ),
     my_unknownArgs( NULL ),
     my_help( NULL )
{
   if( the_report )      setReport( the_report );
   if( the_error )       setErrorMsg( the_error );
   if( the_unknownArgs ) setUnknownArgs( the_unknownArgs );
   if( the_help )        setHelp( the_help );
}

envDbgData::~envDbgData( void )
{
   destroy();
}

void envDbgData::destroy( void )
{
   if( my_report )      free( my_report );
   if( my_error )       free( my_error );
   if( my_unknownArgs ) free( my_unknownArgs );
   if( my_help )        free( my_help );

   my_report      = NULL;
   my_error       = NULL;
   my_unknownArgs = NULL;
   my_help        = NULL;
}

bool envDbgData::setReport( const char* the_str )
{
   if( my_report ) free( my_report );
   if( the_str )   my_report = strdup( the_str );
   return true;
}

bool envDbgData::setErrorMsg( const char* the_str )
{
   if( my_error ) free( my_error );
   if( the_str )  my_error = strdup( the_str );
   return true;
}

bool envDbgData::setUnknownArgs( const char* the_str )
{
   if( my_unknownArgs ) free( my_unknownArgs );
   if( the_str )        my_unknownArgs = strdup( the_str );
   return true;
}
bool envDbgData::setHelp( const char* the_str )
{
   if( my_help ) free( my_help );
   if( the_str ) my_help = strdup( the_str );
   return true;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
void resetENVDebugLibrary( void )       { ENVDEBUG_LIBRARY = 0;    }
const char* ENVDebugLibraryPath( void ) { return ENVDEBUG_LIBRARY; }

//------------------------------------------------------------------------------
int ENVDebugLibrary( void )
{
   return(( ENVDEBUG_LIBRARY && ENVDEBUG_LIBRARY[0] ) ? 1 : 0  );
}

//------------------------------------------------------------------------------
void updateENVDebugLibrary( int the_reset )
{
   if( the_reset ) ENVDEBUG_LIBRARY = 0;
   if( ENVDEBUG_LIBRARY ) return;

   ENVDEBUG_LIBRARY = getenv( "ENVDEBUG" );
   if( ENVDEBUG_LIBRARY == NULL ) ENVDEBUG_LIBRARY = "";
}

//------------------------------------------------------------------------------
// RETURNS: the resolved path for the link using malloc.
// RECEIVE: the_path - the path to be resolved
//          the_copy - if unable to resolved, do copy the path and returns when
//                     value of the_copy is non-zero.
static char* resolvedSymLink( const char* the_path, int the_copy = 0 )
{
   if( the_path == NULL ) return NULL;

   static char cwd_storage[ PATH_MAX + 1 ] = "";
   static const char* startup = NULL;
   if( startup == NULL ) startup = getcwd( cwd_storage, PATH_MAX );

   char* path = NULL;
   if( chdir( the_path ) == 0 )
   {
      path = getcwd( path, PATH_MAX );
      if( startup ) chdir( startup );  // change back
   }
   else if( the_copy ) path = strdup( the_path );

   return path;
}

//------------------------------------------------------------------------------
static const char* CustomerLdLibDirHelper( const char* the_library,
                                           char        the_environment[],
                                           int         the_max_len,
                                           int         the_num_libraries,
                                           const char* the_libraries[],
                                           int         the_prepend = 0 )
{
   if(( the_library == NULL ) || ( the_library[0] == 0 )) return NULL;

   // Lookup the libraries array, if found, dont append/prepend the library.
   for( int ii = 0; ii < the_num_libraries; ii++ )
      if( the_libraries[ii] && ( strcmp( the_libraries[ii], the_library ) == 0 ))
         return NULL;

   if(( strlen( the_environment ) + strlen( the_library )) >= the_max_len )
   {
      static char error[PATH_MAX] = "";
      sprintf( error, "Can not add %s to %s, your environment "
               "variable is too long!\n", the_library, LD_LIB );
      return error;
   }

   if( the_prepend )
   {
      char* orig = strdup( the_environment );
      sprintf( the_environment, "%s%s%s", the_library, ( orig[0] ? ":" : "" ),
               orig );
      free( orig );
   }

   else
   {
      if( the_environment[0] ) strcat( the_environment, ":" );
      strcat( the_environment, the_library );
   }
   return NULL;
}

//------------------------------------------------------------------------------
static const char* resolveNaddLibPath( const char* the_library,
                                       char        the_environment[],
                                       int         the_max_len,
                                       int         the_total,
                                       int&        the_index,
                                       const char* the_libraries[],
                                       int         the_error_exit,
                                       int         the_prepend = 0,
                                       int         the_copy    = 0 )
{
   char* dir = resolvedSymLink( the_library, the_copy );
   const char* error = CustomerLdLibDirHelper( dir,
                                               the_environment, the_max_len,
                                               the_total, the_libraries,
                                               the_prepend );

   the_libraries[the_index] = dir;
   the_index++;
   if( the_error_exit && error && error[0] )
      for( the_index--; the_index >= 0; the_index-- )
      {
         if( the_libraries[the_index] ) free(( char* )the_libraries[the_index] );
         the_libraries[the_index] = NULL;
      }
   
   return error;
}

//------------------------------------------------------------------------------
static const char* addCustomerLibPath( const char* the_ltxhome,
                                       const char* the_tester,
                                       char        the_environment[],
                                       int         the_max_len,
                                       int&        the_num_libraries,
                                       const char* the_libraries[],
                                       int         the_error_exit )
{
   char custLib[PATH_MAX] = "";
   sprintf( custLib, "%s/customer/$LIB", the_ltxhome );

   int  total = the_num_libraries;
   char addLdPath[PATH_MAX] = "";
   const char* error = NULL;

   if( ENVDebugLibrary() )
   {
      const char* path = ENVDebugLibraryPath();
      snprintf( addLdPath, sizeof(addLdPath), "%s/debug/%s", custLib, the_tester );
      if(( path == NULL ) || ( path[0] == 0 ) || ( access( path, R_OK | X_OK ) != 0 ))
         path = addLdPath;

      error = resolveNaddLibPath( path,
                                  the_environment, the_max_len, total,
                                  the_num_libraries, the_libraries,
                                  the_error_exit, 1 );
      if( the_error_exit && error && error[0] ) return error;
   }
   
   // adding /opt/EDTpcd hss library path before cadence lib path (libedt.so)
   snprintf( addLdPath, sizeof(addLdPath), "/opt/EDTpcd"  );
   error = resolveNaddLibPath( addLdPath,
                                the_environment, the_max_len, total,
                                the_num_libraries, the_libraries,
                                the_error_exit, 0 );
    if( the_error_exit && error && error[0] ) return error;
    
   // adding customer/lib
   error = resolveNaddLibPath( custLib,
                               the_environment, the_max_len, total,
                               the_num_libraries, the_libraries,
                               the_error_exit, 0 );

   return error;
}

//------------------------------------------------------------------------------
// Any error will be returning as an error message in the string (static)
// This will set the LD_LIBRARY_PATH according to this path:
//   1. If debug lib,  customer/lib/debug/<TESTER> to the front
//   2. cadence library
//   3. customer/lib/<TESTER>/<TESTER>
//   4. customer/lib/<TESTER>
//   5. customer/lib
//   6. extra library given
static int setLDLibraryBefore = 0;
const char* settingEnVisionLDLibraryPath( const char*  the_ltxhome,
                                          const char*  the_tester,
                                          int          the_num_library,
                                          const char** the_libraries,
                                          int          the_error_exit )
{
   if(( the_ltxhome == NULL ) || ( the_ltxhome[0] == '\x0' )) return NULL;
   if( the_tester == NULL ) the_tester = "DNT";
   if( setLDLibraryBefore && ( the_num_library <= 0 )) return NULL;

   char* ldLibEnv = getenv( LD_LIB );
   char newLdLibEnv[PATH_MAX] = "";
   const char* ldLibAry[100];
   memset( ldLibAry, 0, sizeof( char* ) * 100 );

   int idx = 0;
   if( ldLibEnv && ldLibEnv[0] )
   {
      strncpy( newLdLibEnv, ldLibEnv, PATH_MAX-1);
      char* tmp   = ldLibEnv;
      char* colon = NULL;
      char* l;
      while(( colon = strtok_r( tmp, ":", &l )) != NULL )
      {
         tmp = NULL;
         ldLibAry[idx] = resolvedSymLink( colon, 1 );
         idx++;
      }
   }

   const char* error = NULL;
   if( !setLDLibraryBefore )
      error = addCustomerLibPath( the_ltxhome, the_tester,
                                  newLdLibEnv, PATH_MAX - 1,
                                  idx, ldLibAry,
                                  the_error_exit );

   // adding extra libraries
   for( int ii = 0; ii < the_num_library; ii++ )
      if( the_libraries[ii] )
      {
         error = resolveNaddLibPath( the_libraries[ii], newLdLibEnv, PATH_MAX - 1,
                                     idx, idx, ldLibAry, the_error_exit, 0, 1 );
         if( the_error_exit && error && error[0] ) return error;
      }

   static char LDLibPath[PATH_MAX+20] = "";
   sprintf( LDLibPath, "%s=%s", LD_LIB, newLdLibEnv );

   for( idx--; idx >= 0; idx-- )
      if( ldLibAry[idx] ) free(( char* )ldLibAry[idx] );

   if( putenv( LDLibPath ) != 0 )
   {
      static char errstr[PATH_MAX] = "";
      snprintf( errstr, PATH_MAX, "Environment not set:\n  %s", newLdLibEnv );
      return errstr;
   }

   setLDLibraryBefore = 1;
   return NULL;
}

//==============================================================================
