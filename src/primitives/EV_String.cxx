////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2002
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      EV_String.cxx
// Created:     Jul 30, 2002
//
// Description:
//
// History:
//    Date             Comments
//    ----------  ---  ---------------------------------------------------------
//    2002/07/30  rst  Initial implementation by rajanee
//    2008/02/29       Change to template
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************
#include <signal.h>
#include <unistd.h>
#include <dirent.h>
#include <errno.h>
#include <sys/stat.h>

// IMPORT -- LOCAL LIBRARIES ***************************************************
#include <filestuff.h>
#include <DLLFileStatus.hxx>
#include <StrForFormat.hxx>

// CONSTANT DECLARATION ********************************************************
const int          MAX_PATH   = PATH_MAX;  // use PATH_MAX from <limits.h>
static const char* SS_DISPLAY = ( const char* )getenv( "SS_DISPLAY" );

const char* DLLFileStatus::BACKUP_EXTENSION   = ".bak";
const char* DLLFileStatus::DEFAULT_NUM_BACKUP = "5";

// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************
void VMemString::DebugDump( int the_indent ) const
{
   int   len = ( the_indent * 3 ) + 1;
   char* buf = new char[the_indent * 3 + 1];
   memset( buf, 0, sizeof( char ) * len );
   for( int ii = 0; ii < the_indent; ++ii )
   {
      int jj = ii * 3;
      buf[jj]   = ' ';
      buf[jj+1] = ' ';
      buf[jj+2] = ' ';
   }

   std::cout << buf << "  VMemString<" << std::setw( 8 ) << std::hex << this << ">; "
        << "Data<" << std::setw( 8 ) << std::hex << my_data << ">; "
        << "Str<0x" << std::setw( 8 ) << std::hex << static_cast<const void *>(getString())
        << std::dec << ">: ";

   if( my_data )
      std::cout << "Len(" << length() << "), Alloc(" << allocated() << "), "
           << "Ref(" << references() << "), String(" << getSafeString() << ")";

   std::cout << std::endl;

   if( buf ) delete[] buf;
}

//------------------------------------------------------------------------------
char* VMemString::resizeNsaveOld( unsigned the_size, bool the_copy )
{
   // 2 or more reference to this, and did not request a copy of the original,
   // so need to disassociate
   if( my_data && !the_copy && ( my_data->my_reference > 1 )) disassociate();
   if( my_data == NULL ) my_data = new DataStr;
   if( the_size >= my_data->my_alloc )
   {
      int new_len = the_size + 1;
      char* temp = new char[new_len];
      memset( temp, 0, sizeof( char ) * new_len );

      if( the_copy && my_data->my_string )
         memcpy( temp, my_data->my_string, length() );

      if( !isNull() ) my_save = my_data->my_string;

      my_data->my_alloc  = new_len;
      my_data->my_string = temp;
      if( !the_copy ) my_data->my_length = 0;
   }

   return my_data->my_string;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
static EV_RefString strip_out_last_slash( const char* the_path, int the_file_given )
{
   EV_RefString path( the_path );
   path.stripAll( ' ' );
   int locate = path.locate( '/', 0, true );

   if( path.hasString() && ( the_file_given ||
                             (( locate+1 ) == (int)path.length() )))
   {
      if( locate < 0 ) locate = 0;
      path.replace( locate, '\x0' );
   }

   if( the_path && ( strcmp( the_path, "/" ) == 0 )) path = the_path;
   return path;
} // strip_out_last_slash */

//------------------------------------------------------------------------------
// RETURNS: the expanded path
// RECEIVE: the_relative_path -- the path which may contains . or ..
//          the_startup       -- the startup directory
//          the_expand_each   -- for each '/', check if it is a link
//          the_first_time    -- this is for a recursive call within.
// PRECOND: Both path has to be a directory and NOT a file.
// NOTES:   Any environment variable, i.e. anything start with '$' will be
//          reserved when returned.
//
// EXAMPLE: the_relative_path: ./cache
//          the_startup:       /net/ABC/ENVISION/testcase/DNT
//          RESULT:            /net/ABC/ENVISION/testcase/DNT
static EV_RefString expanding_path_helper( const EV_RefString& the_relative_path,
                                           const EV_RefString& the_startup,
                                           bool        the_expand_each = false,
                                           bool        the_first_time  = true )
{
   if( the_relative_path == "/" ) return the_relative_path;

   static EV_RefStrAry pool;
   static char cwd_storage[ MAX_PATH + 1 ] = "";
   EV_RefString startup( the_startup );
   if( startup.isEmpty() ) startup = getcwd( cwd_storage, MAX_PATH );
   if( startup.isEmpty() ) startup = "./";

   char temp[ MAX_PATH ] = "";
   strcpy( temp, the_relative_path.getSafeString() );
   char* buf_ptr = temp;
   char* path_ptr;

   EV_RefString path;

   if( the_first_time ) pool.clear();
   {
      EV_RefString tmp_buf;
      int  len = startup.length() - 1;
      if(( the_relative_path[0] == '/' ) || ( the_relative_path[0] == '$' ))
         tmp_buf = the_relative_path;
      else
         tmp_buf = ( startup + ( startup[len] == '/' ? "" : "/" ) +
                     the_relative_path );


      if( !the_first_time && ( pool.findItem( tmp_buf ) >= 0 ))
      {
         std::cerr << "WARNING: Recursinve path on the link, "
              << the_relative_path << std::endl;
         return path;
      }

      pool.add( tmp_buf );
   }
   char* l;
   while(( path_ptr = strtok_r( buf_ptr, "/", &l )) != 0 )
   {
      buf_ptr = 0;
      if( strcmp( path_ptr, "." ) == 0 )
      {
         if( path.isEmpty() ) path = startup;
      } // if .
      else if( strcmp( path_ptr, ".." ) == 0 )
      {
         if( path.isEmpty() ) path = startup;

         // because the path given can be a link, and taking out previous
         // section before path when found .. might resolved into unknown path.
         // EX: /opt/ltx/ltx_os is a link to /opt/ltx/releases/<target>/<tester>
         // When giving /opt/ltx/ltx_os/../customer,
         //   without readlink, result: /opt/ltx/customer -- ERROR
         //   with readlink, result: /opt/ltx/releases/<target>/<tester>
         //     Then take out the last item, the path will be
         //       /opt/ltx/releases/<target>/customer -- CORRECT
         // Also, if the resolved link is just another relative path, then just
         // take out the last section and replaced with link.
         // EX: /opt/ltx/ltx_os is a link to releases/<target>/<tester>
         // When giving /opt/ltx/ltx_os/../customer,
         //   without readlin, result: /opt/ltx/customer -- ERROR
         //   with readlink and take relative into consideration, result:
         //      /opt/ltx/releases/<target>/<tester>/../customer
         //   And at the end, do another expanding helper, but keep track of the
         // path to avoid recursive (circular link)
         char resolved[ MAX_PATH + 1 ] = "";
         readlink( path, resolved, MAX_PATH );
         if (resolved[0] && (resolved[0] != '/'))
         {
            int last = path.locate( '/', 0, true );
            if(( last >= 0 ) && path[last] && path[last+1] )
               path.replace( last + 1, '\x0' );
            path += resolved;
            path += "/..";
         }
         else
         {
            if (resolved[0]) path = resolved;
            int locate = path.locate( '/', 0, true );
            if( locate >= 0 ) path.replace( locate, '\x0' );  // take out one
         }
      }
      else if( path_ptr[0] == '$' )     // environment variable
      {
         EV_RefString env( getenv( path_ptr + 1 ));
         if( env.hasString() )
         {
            if( env[env.length() - 1] == '/' )
               env.replace( env.length() - 1, '\x0' );

            if( path[0] && ( env[0] != '/' )) path += SLASH;
            path += env;
         }
         else
         {
            if( path.hasString() ) path += SLASH;
            path += path_ptr;
         }
      }
      else
      {
         // When the relative path given is of "support/cache" without any
         // leading "./" or ".." or environment or "/", then need to append the
         // startup
         if( path.isEmpty() && ( the_relative_path.hasString() &&
                                 ( the_relative_path[0] != '/' )))
            path = startup;

         path += SLASH;

         EV_RefString item( path_ptr );

         // environment is with in a string, i.e. ABC_$TESTER -- should resolve
         // into ABC_DNT if $TESTER is DNT.  Cant have ABC_$TESTER_$TARGET.
         int env_found = item.locate( '$', 0, true );
         EV_RefString env;
         if( env_found >= 0 )
         {
            env = getenv( item.getString() + env_found + 1 );
            if( env.hasString() && ( env[env.length() - 1] == '/' ))
               env.replace( env.length() - 1, '\x0' );
            item.replace( env_found, '\x0' );
         }

         if( env.hasString() ) // Found environment
         {
            path += item;
            path += env;
         }
         else
            path += path_ptr;

         if( the_expand_each )
         {
            char resolved[ MAX_PATH + 1 ] = "";
            readlink( path, resolved, MAX_PATH );
            if (resolved[0])
            {
               if( resolved[0] != '/' )
               {
                  int last = path.locate( '/', 0, true );
                  if(( last >= 0 ) && path[last] && path[last+1] )
                     path.replace( last + 1, '\x0' );
                  path += resolved;
               }
               else path = resolved;
            }
         }
      }

      if( path.found( "/." ))
      {
         int pos = 0;
         while(( pos = path.locate( "/.", pos )) >= 0 )
            if(( path[pos+2] == '\x0' ) || ( path[pos+2] == '/' ))
               path.removeSection( pos, 2 );
            else pos += 2;  // path is /..
      }
   } // while

   if( path.isEmpty() ) path = startup;

   // After expanding, there is still ".." with in the path, so expand some more
   // but keep track of what has been expanding to avoid circular link.
   if( path.found( ".." ))
      path = expanding_path_helper( path, "", the_expand_each, false );

   return path;
} // expanding_path_helper */

//------------------------------------------------------------------------------
EV_RefString expandingPath( const char* the_relative_path,
                            const char* the_startup,
                            bool        the_relative_a_file,
                            bool        the_startup_a_file,
                            bool        the_expand_each )
{
   if( SS_DISPLAY )
      std::cerr << "expanding_path( the_relative_path = "
           << ( the_relative_a_file ? "F<" : "D<" )
           << ( the_relative_path ? the_relative_path : "" ) << ">," << std::endl
           << "                the_startup       = "
           << ( the_startup_a_file ? "F<" : "D<" )
           << ( the_startup ? the_startup : "" ) << "> )" << std::endl;

   EV_RefString startup( strip_out_last_slash( the_startup, the_startup_a_file ));
   if( startup.hasString() && ( startup[0] != '/' ))
      startup = expanding_path_helper( startup, "", the_expand_each );

   EV_RefString relative( strip_out_last_slash( the_relative_path,
                                                the_relative_a_file ));
   EV_RefString path( expanding_path_helper( relative, startup,
                                             the_expand_each ));

   if( the_relative_path && the_relative_a_file )
   {
      const char* filename = strrchr( the_relative_path, '/' );
      if( filename && filename[0] && filename[1] ) ++filename;
      if( path[path.length() - 1] != '/' ) path += SLASH;
      path += ( filename && filename[0] ? filename : the_relative_path );
   }

   if( SS_DISPLAY )
      std::cerr << "   Expanded to: <" << path << ">" << std::endl;
   return path;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// RETURNS: resolving into a relative path.  To resolve a path_to_be_resolved
//          into a relative path where the starting point is the_from_path.
// RECEIVE: the_from_path     -- the full pathname.  It is a starting path or
//                               the path where a relative path is referencing
//                               from.
//          the_resolved_path -- the full pathname.  It is a path to be resolved
//                               into a relative path
// PRECOND: Both path has to be a directory and NOT a file.
//
// EXAMPLE: the_from_path:     /net/ABC/ENVISION/testcase/DNT
//          the_resolved_path: /net/ABC/ENVISION/testcase/DNT/cache
//          RESULT:            ./cache
static EV_RefString resolving_path_helper( const EV_RefString& the_from_path,
                                           const EV_RefString& the_resolved_path )
{
   if( the_resolved_path == "/" ) return the_resolved_path;

   static char cwd_storage1[ MAX_PATH + 1 ] = "";
   EV_RefString from_path( the_from_path );
   if( from_path.isEmpty() ) from_path = getcwd( cwd_storage1, MAX_PATH );

   static char cwd_storage2[ MAX_PATH + 1 ] = "";
   EV_RefString resolved_path( the_resolved_path );
   if( resolved_path.isEmpty() ) resolved_path = getcwd( cwd_storage2, MAX_PATH );

   EV_RefString from( expanding_path_helper( from_path, "" ));
   EV_RefString resolved( expanding_path_helper( resolved_path, "" ));

   if( SS_DISPLAY )
      std::cerr << "   From:     <" << from << ">" << std::endl
           << "   Resolved: <" << resolved << ">" << std::endl;

   EV_RefString path( from );
   unsigned index  = 0;
   unsigned length = (( from.length() <= resolved.length() )
                      ? from.length()
                      : resolved.length() );

   while(( index < length ) && ( from[ index ] == resolved[ index ] ))
      index++;

   // look for the previous / before the difference in the two directories
   // will not get into body of while loop if from path string is being
   // completely read.
   // 2003-03-13, jhj - need to check both temp_from and temp_resolved
   // to handle the case where from = XXX/ and resolved = XXXyyyy/
   // When at the end of resolved, no need to move back the index, eg.
   // from = /aaa/bbb/ccc and resolved = /aaa/bbb
   // The last statement above is not true, e.g. from=/aaa/bbb, resolved=/aaa/bb
   // it still needs to move back the index.

   while (((index < from.length() && from[index] != '/') ||
           (index < resolved.length() && resolved[index] != '/')))
      --index;

   // a totally different directory
   if( index <= 0 )
   {
      if( resolved_path.hasString() ) path = resolved_path;
      return path;
   }

   // read till the end of from string
   if( index >= from.length() )
   {
      path = "";
      if( index < resolved.length() )  // doesn't read all of the resolved_path
      {
         path  = FULLSTOP;
         path += resolved.getString() + index;
      }
      return path;
   }

   path = "";

   char temp[ MAX_PATH ] = "";
   strcpy( temp, from.getString() + index );    // starting of the difference
   do
   {
      // backing up the from_path string until the path and the resolved path are
      // the same.
      char* item = strrchr( temp, '/' );
      if( item )
      {
         path += "../";
         item[0] = 0;
      }
   } while (temp[0]);

   // get rid of / because of the above when backing up the path
   if(( index < resolved.length() ) && ( resolved[ index ] == '/' )) index++;

   // doesn't read all the resolved path string, so append the path.
   if( index < resolved.length() ) path += resolved.getString() + index;

   if( path[path.length() - 1] == '/' ) path.replace( path.length() - 1, '\x0' );
   return path;
} // resolving_path_helper */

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
EV_RefString resolvingPath( const char* the_from_path,
                            const char* the_resolved_path,
                            bool        the_from_a_file,
                            bool        the_resolved_a_file )
{
   if( SS_DISPLAY )
      std::cerr << "resolving_path( the_from_path     = "
           << ( the_from_a_file ? "F<" : "D<" )
           << ( the_from_path ? the_from_path : "" ) << ">," << std::endl
           << "                the_resolved_path = "
           << ( the_resolved_a_file ? "F<" : "D<" )
           << ( the_resolved_path ? the_resolved_path : "" ) << "> )" << std::endl;

   EV_RefString from( strip_out_last_slash( the_from_path, the_from_a_file ));
   EV_RefString resolved( strip_out_last_slash( the_resolved_path,
                                                the_resolved_a_file ));

   EV_RefString path( resolving_path_helper( from, resolved ));
   
   if( the_resolved_path && the_resolved_a_file )
   {
      const char* filename = strrchr( the_resolved_path, '/' );
      if( path.isEmpty() ) path = FULLSTOP;
      path += filename;
   }

   if( SS_DISPLAY )
      std::cerr << "   Resolved to: <" << path << ">" << std::endl;
   return path;
} // resolving_path */

//------------------------------------------------------------------------------
int copying_a_file( const char* the_from, const char* the_to,
                    const char* the_option )
{
   if(( the_from == NULL ) || ( the_from[0] == 0 )) return 0;
   if(( the_to   == NULL ) || ( the_to[0]   == 0 )) return 0;
   if( access( the_from, F_OK ) != 0 ) return 0;

   EV_String buf( "cp " );
   if( the_option ) buf += the_option + SPACE;
   buf += the_from + SPACE + the_to;

   system( buf );

   return( access( the_to, F_OK ) == 0 );
} // copying_a_file */

//------------------------------------------------------------------------------
time_t get_file_time( const char* the_filename )
{
   struct stat buf;    memset( &buf, 0, sizeof( struct stat ));
   if( the_filename && the_filename[0] && ( stat( the_filename, &buf ) != -1 ))
      return buf.st_mtime;
   return 0;
} // get_file_time */

//==============================================================================
EV_RefString DLLFileStatus::print( void ) const
{
   EV_RefString str;
   if( is_set( NO_EVSO ))   str += " NO_EVSO";
   if( is_set( COMPILE ))   str += " COMPILE";
   if( is_set( MISSING ))   str += " MISSING";
   if( is_set( EMPTY ))     str += " EMPTY";
   if( is_set( NO_PATH ))   str += " NO_PATH";
   if( is_set( DIFFVER ))   str += " DIFFVER";
   if( is_set( NO_ACCESS )) str += " NO_ACCESS";
   if( is_set( NO_WRITE ))  str += " NO_WRITE";
   if( is_set( LOCKED ))    str += " LOCKED";
   return str;
}

//------------------------------------------------------------------------------
#define RST_DBG "--RST--<" << __FILE__ << "@" << __LINE__ << ">"
DLLFileStatus DLLFileStatus::checkNMakeDirectory( const char* the_path )
{
   if(( the_path == 0 ) || ( the_path[0] == 0 )) return NO_PATH;
   EV_RefString resolved( expandingPath( the_path, NULL, false, false, true ));
   if( access( resolved, ( R_OK | W_OK | X_OK )) == -1 )
      if( access( resolved, R_OK ) == -1 )
      {
         EV_String cmd( "mkdir -p -m 0777 " );
         cmd += resolved.getString();
         cmd += " 2> /dev/null";
         system( cmd );
      }

   if( access( resolved, ( R_OK | W_OK | X_OK )) == 0 ) return OK;
   if( access( resolved, ( R_OK | X_OK )) == 0 ) return NO_WRITE;
   return NO_ACCESS;
}

//------------------------------------------------------------------------------
int DLLFileStatus::nextBackupVersionNumber( const char* the_filename )
{
   if(( the_filename == 0 ) || ( the_filename[0] == 0 )) return 0;

   const char* version_backup = getenv( "MAX_BACKUPS" );
   if( version_backup == NULL ) version_backup = DEFAULT_NUM_BACKUP;
   if( version_backup == NULL ) return 0;

   const char* path = dir_part( the_filename );
   if( access( path, R_OK ) == -1 ) return 0;

   DIR* dfd = opendir( path );             // directory pointer
   if( dfd == 0 ) return 0;

   const char*   file = file_part( the_filename );
   int            ver = 1;
   time_t latest_time = 0;
   int     ver_latest = 1;
   errno = 0;

   while(true)  // reading contents of directory
   {
      struct dirent * dp = readdir(dfd);
      if (dp == 0)
        break;

      if( errno == EINTR )
      {
         errno = 0; // the readdir call was interruped, retry the readdir.
         continue;
      }
      else if (errno != 0)
         break;

      const char* d_name = dp->d_name;     // directory or file name
      const char* ext    = NULL;
      const char* fname  = NULL;

      // has the filename and BACKUP_EXTENSION, as well as version.  The
      // starting of the filename has to be the same as well.
      if((( strcmp( d_name, "." ) != 0 ) && ( strcmp( d_name, ".." ) != 0 )) &&
         (( fname = strstr( d_name, file )) != 0 ) && ( fname == d_name ) &&
         ((( ext = strstr( d_name, BACKUP_EXTENSION )) != 0 ) &&
          ( ext[0] && ext[4] && ext[5] )))
      {
         int num = atoi( ext+5 );

         EV_String buf( path + SLASH + d_name );
         time_t curr_time = get_file_time( buf );

         if( curr_time > latest_time )
         {
            latest_time = curr_time;
            ver_latest = num;
         }
         if( num >= ver ) ver = num + 1;
      } // if a filename found
   } // while

   int max_version = atoi( version_backup );
   if( ver > max_version ) ver = ( ver_latest % max_version ) + 1;

   closedir( dfd );
   return ver;
}

//------------------------------------------------------------------------------
EV_RefString DLLFileStatus::backupFile( const char* the_filename,
                                        bool        the_copy,
                                        bool        the_version )
{
   EV_RefString backup( the_filename );
   if( backup.isEmpty() ) return backup;
   if( access( backup, F_OK ) == -1 ) return "";

   backup += BACKUP_EXTENSION;
   if( the_version )
   {
      int version = nextBackupVersionNumber( the_filename );
      if( version > 0 ) backup.concatSprintf( ".%02d", version );
   }

   if( the_copy )
      copying_a_file( the_filename, backup, "-fp" );
   else
      rename( the_filename, backup );

   return backup;
}

//==============================================================================
struct OutputDisplay {
      OutputDisplay( void )
         : my_type( DLLSearchNInstall::ALWAYS_SHOW ),
           my_libs() {}

      OutputDisplay( DLLSearchNInstall::DLLShowType the_type,
                     const EV_RefString&            the_str )
         : my_type( the_type ),
           my_libs()
      {
         my_libs.add( the_str );
      }

      ~OutputDisplay( void ) {}

      DLLSearchNInstall::DLLShowType  my_type;
      EV_RefStrAry                    my_libs;
};

#include <list>
static std::list<OutputDisplay> my_display;

int DLLSearchNInstall::lookup( const EV_RefString& the_path,
                               const EV_RefString& the_extension,
                               const EV_RefStrAry& the_subdirs,
                               bool                the_buildID,
                               DLLShowType         the_type,
                               EV_RefStrAry       *filenames)
{
   addOutput( EV_RefString( EOLINE + "  Installing from " + the_path + ":" ),
              the_type );

   unsigned total = 0;
   for( unsigned ii = 0; ii < the_subdirs.getTotal(); ++ii )
   {
      EV_RefString path( the_path );
      if(( path[path.length() - 1] != '/' ) && ( the_subdirs[ii][0] != '/' ))
         path += SLASH;
      path += the_subdirs[ii];
      total += search( path, the_extension, the_buildID, filenames);
   }

   EV_RefString rst;
   rst.sprintf( "      Total dynamic-linked library files installed: %d", total );
   appendOutput( rst, the_type );
   return total;
}

//------------------------------------------------------------------------------
// To open the directory, walk that directory for any library with extension,
// then install.
int DLLSearchNInstall::search( const EV_RefString& the_path,
                               const EV_RefString& the_extension,
                               bool                the_buildID,
                               EV_RefStrAry       *filenames)
{
   unsigned total = 0;

   DIR* dfd = opendir( the_path );
   if( dfd == 0 )
   {
      if( the_path.found( the_extension,
                          the_path.length() - the_extension.length() ))
         total = install( the_path, the_buildID, my_display.back().my_type, filenames);
   }
   else
   {
      errno             = 0;
      std::vector<std::string> files;

      while(true)
      {
         struct dirent * dp = readdir(dfd);
         if (dp == 0)
            break;

         if( errno != EINTR )
         {
            const char* d_name = dp->d_name;
            if(( strcmp( d_name, "." ) != 0 ) && ( strcmp( d_name, ".." ) != 0 ))
            {
               EV_RefString name( the_path + SLASH + d_name );
               if( name.found( the_extension,
                               name.length() - the_extension.length() ))
                  files.push_back(name.getString());
            }
         }
         else if (errno != 0)
             break;

         errno = 0;  // reset errno, just in case readdir was interrupted
      }
      closedir( dfd );

      if (!files.empty())
         total = install(files, the_buildID, filenames);
   }

   return total;   
}

//------------------------------------------------------------------------------
void DLLSearchNInstall::search(const char   *path,
                               const char   *extension,
                               EV_RefStrAry &files)
{
   if (!path || *path == 0 || !extension)
      return;
   
   DIR *dir = opendir(path);
   if (!dir)
      return;

   std::string pathStr = path;
   if (path[strlen(path) - 1] != '/' )
      pathStr += "/";

   size_t len = strlen(extension);

   while (1) {
      struct dirent *ent = readdir(dir);
      if (!ent && errno != EINTR)
         break;

      errno = 0;
      if (!ent)
         continue;

      const char *d_name = ent->d_name;
      const char *ext    = (d_name ? strstr(d_name, extension) : 0);
      if (ext && strlen(ext) == len) {
         std::string name = pathStr + d_name;
         files.add(name.c_str());
      }
   }
   closedir(dir);
}

//------------------------------------------------------------------------------
int DLLSearchNInstall::install( const EV_RefString& the_filename,
                                bool                the_buildID,
                                DLLShowType         the_type,
                                EV_RefStrAry       *filenames)
{
   if( the_filename.isEmpty() ) return 0;

   if (filenames)
      filenames->add(the_filename);

   EV_RefString out( "   Opening " + the_filename );
   out += "... FAIL!!!";

   appendOutput( out, the_type );
   return 0;
}

//------------------------------------------------------------------------------
int DLLSearchNInstall::install(const std::vector<std::string> &files,
                               bool                            buildID,
                               EV_RefStrAry                   *filenames)
{
   if (filenames) {
      int size = files.size();
      for (int idx = 0; idx < size; ++idx)
         filenames->add(files[idx].c_str());
   }
   return 0;
}

//------------------------------------------------------------------------------
void DLLSearchNInstall::deletemydisplay()
{ 
    my_display.clear();
}

//------------------------------------------------------------------------------
void DLLSearchNInstall::addOutput( const EV_RefString& the_string,
                                   DLLShowType         the_type )
{
   my_display.emplace_back(OutputDisplay( the_type, the_string ));
}

//------------------------------------------------------------------------------
void DLLSearchNInstall::appendOutput( const EV_RefString& the_string,
                                      DLLShowType         the_type )
{
   if( the_type != NO_DISPLAY )
      my_display.back().my_libs.add( the_string );
}

//------------------------------------------------------------------------------
void DLLSearchNInstall::print( void )
{
   //if( toPrint()) ;
   
//       for( unsigned ii = 0; ii < the_output.getTotal(); ++ii )
//          cerr << the_output[ii] << endl;
}

//==============================================================================
