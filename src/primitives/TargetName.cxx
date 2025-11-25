/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1994. All rights reserved.

	Module: TargetName.cxx

	Created: Don Organ - June 29, 1994

 ***************************************************************************/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <target_name.h>
#include <primitives.h>

#include <string> // for std::string

const char*
ev_JustTargetName()
{
#ifdef TARGET_NAME
    return TARGET_NAME;
#else
    return "Unknown";
#endif
}

//------------------------------------------------------------------------------
const char* lookup4TargetName( const char* the_revision_data )
{
   if(( the_revision_data == 0 ) || ( the_revision_data[0] == 0 )) return 0;

   FILE* fin = fopen (the_revision_data, "r");
   if( fin == NULL ) return 0;

   static char CacheBuffer[200] = "";
   memset( CacheBuffer, 0, sizeof( CacheBuffer ));

   char input_line[500] = "";
   while (fgets (input_line, sizeof (input_line), fin) != NULL) {
      /* skip blank lines, and lines beginning with '#' (comments) */
      if ((input_line[0] == '#') || (input_line[0] == '\n') || (input_line[0] == '\0'))
	 continue;

      /* Here we are at the 1st non-blank, non-comment line. Grab the 1st string and
	 return it. */
      int input_index = 0;
      while ((input_line[input_index] == ' ') || (input_line[input_index] == '\t'))
	 input_index++;

      if ((input_line[input_index] == '#') || (input_line[input_index] == '\n') || (input_line[input_index] == '\0'))
	 continue;

      /* input_index now indexes to 1st non blank character */
      int buf_index = 0;
      while ((input_line[input_index] != ' ') &&
	     (input_line[input_index] != '#') &&
	     (input_line[input_index] != '\0') &&
	     (input_line[input_index] != '\n') &&
	     (input_line[input_index] != '\t') &&
	     (input_index < (signed)sizeof (input_line)) &&
	     (buf_index < (signed)sizeof (CacheBuffer)))
	 CacheBuffer[buf_index++] = input_line[input_index++];
      CacheBuffer[buf_index] = '\0';
   }
   fclose(fin);

   return CacheBuffer;
} // lookup4TargetName */

//------------------------------------------------------------------------------
char* searchPathGiven( const char* the_fullname, const char* the_path )
{
   if(( the_fullname == NULL ) || ( the_fullname[0] == 0 )) return 0;
   char* fullname = strdup( the_fullname );

   // Create storage for fullpathname of the target.
   char* tgt_path = NULL;
   {
      int length = ( strlen( fullname ) * 2 ) + 1;
      tgt_path   = new char[length];
      memset( tgt_path, 0, sizeof( char ) * length );
      if( tgt_path == NULL )
      {
	 if( fullname ) { free( fullname );     fullname = NULL; }
	 return 0;
      }
   }

   char* buf_ptr = fullname;
   char* dir_ptr = NULL;
   int   found   = 0;
   char* l;
   while( !found && (( dir_ptr = strtok_r( buf_ptr, "/", &l )) != 0 ))
   {
      buf_ptr = NULL;
      strcat( tgt_path, "/" );      strcat( tgt_path, dir_ptr );

      char tgt_temp[4096] = "";
      sprintf( tgt_temp, "%s/%s", tgt_path, the_path );
      if( access( tgt_temp, R_OK ) == 0 )
	 found = 1;
   }

   if( fullname ) { free( fullname );     fullname = NULL; }
   if( found )
   {
      strcat( tgt_path, "/" ); 
      strcat( tgt_path, the_path );
      return tgt_path;
   }
   if( tgt_path ) delete[] tgt_path;
   return 0;
} // searchPathGiven */

/*-------------------------------------------
  ev_GetTargetName()
  -------------------------------------------*/
const char* ev_GetTargetName ( const char* the_fullname )
{
  const char* home_dir = getenv("LTXHOME") ;
  const char* revisiondata = "customer/data/RevisionData";
  const char *ptr ;
  char       file_path[PATH_MAX]  ;

  if( home_dir == NULL ) // LTXHOME not set in a perfect world, we'd throw an exception
    home_dir = "" ;

  file_path[sizeof(file_path)-1] = 0 ; // ensure a null terminator

  snprintf(file_path, sizeof(file_path), "%s/%s", home_dir, revisiondata);
  if ( access( file_path, F_OK ) == -1 ) {
      ptr = searchPathGiven( the_fullname, revisiondata ) ;
      if( !ptr ) 
        return ev_JustTargetName(); // FILE NOT FOUND?
      strncpy(file_path, ptr, sizeof(file_path)-1) ;
      if( access( file_path, F_OK ) == -1 )
        return ev_JustTargetName(); // FILE NOT FOUND?
  }

  const char* tgt = lookup4TargetName( file_path );
  if ( tgt && tgt[0] )
    return tgt;

  return ev_JustTargetName();
}              /* ev_GetTargetName() */

