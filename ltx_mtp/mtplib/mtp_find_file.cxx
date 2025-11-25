//////////////////////////////////////////////////////////////////////
//             Copyright 1997, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// mtp_find_file.cxx  --  
// 
//////////////////////////////////////////////////////////////////////

#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <stdio.h>
#include "limits.h"

/**********************************************************************
search rulse for mtp_find_file:
1) search LTXPATH for filename.  If it exists then return the path to the filename.
2) search path for filename.  If it exists then return the path tot the filename.
3) if filename doesn't exist return empty string.
***********************************************************************/

void
mtp_find_file(char (&result)[PATH_MAX], const char* filename, const char* path)
    // The file util/cad_find_file.c has the same implementation as this. If you
    // change this code in any way, the changes should be made there too.
{
   memset( result, 0, sizeof( result ));
   if ((path == NULL) || (filename == NULL))
      return;

  char *ltxpath = getenv("LTXPATH");
  char* l;

  if(ltxpath != NULL) { //ltxpath is defined

     char* path_buf = new char[ strlen( ltxpath ) + 1 ];
     strcpy( path_buf, ltxpath );
    char* buf_ptr = &path_buf[0]; //use buf_ptr to pass to strtok_r
    char* tmp = NULL;
   
    //search LTXPATH first. If something is found then return.  If nothing found then check the path
    //that was passed into this function.

    // result of the strtok_r call. This should point to a null terminated string
    // that is a directory to check for the existance of filename.
    while ((tmp = strtok_r (buf_ptr, ":", &l)) != NULL)
      // Loop through - grabbing each of the colon separated directory names,
      // then seeing if filename is in this directory. Return on the first
      // match. Strtok is ANSI C - it parses out the directory names. stat()
      // is Posix - it determines whether a named file exist (plus returns
      // attributes of the file which we ignore).
      {
	struct stat stat_buf;
	// need this as a dummy to pass to stat. ignore the results.

	buf_ptr = NULL;
	// strtok_r wants the address of the string to be parsed, only on the first
	// call. Subsequent calls should pass in NULL instead.k 

	sprintf (result, "%s/%s", tmp, filename);

	if (stat (result, &stat_buf) == 0) {
           if( path_buf ) delete[] path_buf;
          return;
        }
      }
    if( path_buf ) delete[] path_buf;
  }
    
  //search the path that was passed in.

  char* path_buf = NULL;
  if( path )
  {
     path_buf = new char[ strlen( path ) + 1 ];
     strcpy( path_buf, path );
  }

  if( path_buf == NULL )  // no path to search
  {
     memset( result, 0, sizeof( result ));
     return;
  }

  char* buf_ptr = &path_buf[0]; //use buf_ptr to pass to strtok_r
  char* tmp = NULL;

  // result of the strtok_r call. This should point to a null terminated string
  // that is a directory to check for the existance of filename.
  while ((tmp = strtok_r (buf_ptr, ":", &l)) != NULL)
    // Loop through - grabbing each of the colon separated directory names,
    // then seeing if filename is in this directory. Return on the first
    // match. Strtok is ANSI C - it parses out the directory names. stat()
    // is Posix - it determines whether a named file exist (plus returns
    // attributes of the file which we ignore).
    {
      struct stat stat_buf;
      // need this as a dummy to pass to stat. ignore the results.

      buf_ptr = NULL;
      // strtok_r wants the address of the string to be parsed, only on the first
      // call. Subsequent calls should pass in NULL instead.k 

      sprintf (result, "%s/%s", tmp, filename);

      if (stat (result, &stat_buf) == 0) {
         if( path_buf ) delete[] path_buf;
	return;
      }
    }
  memset( result, 0, sizeof( result ));
  if( path_buf ) delete[] path_buf;
  return;
}

//
// Local Variables:
// c-file-style: "envision"
// End:
//

