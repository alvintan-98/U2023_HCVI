/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: filestuff.c - some general purpose file handling routines.

	Created: Don Organ 3-23-89

	Purpose:

	Example:

	Performance:

	Bugs:

	Limitations & Side effects:

	Coding and Maintenance Information:

	History: Modified to build under C++ 09/16/93 -Neela

 ***************************************************************************/

#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <ctype.h>
#include <sys/types.h>
#include <sys/stat.h>
//#include <sys/filio.h>
#include <string.h>
#include <sys/ioctl.h>
#include "filestuff.h"
#include "primitives.h"

#define CURRENT_DIR "./"

/*-------------------------------------------
	file_part()
  -------------------------------------------*/
 /* return the filename of the pathname (exclude the directory part) */
const char *
file_part (const char* pathname)
{
    int ii;

    if ((pathname == NULL) || (pathname[0] == '\0'))
	return (pathname);

    /* start at the end, and search backwards for the last '/' */
    for (ii = strlen (pathname) - 1; (ii > 0) && (pathname[ii] != '/'); ii--)
	 /* nop */ ;
    return (pathname[ii] == '/' ? &pathname[ii + 1] : &pathname[ii]);
}

/*-------------------------------------------
	dir_part()
  -------------------------------------------*/
 /* return the directory portion of the pathname (exclude the filename part). Caution - dir_part()
    uses an internal static buffer to hold the returned string. This buffer will be re-written
    (corrupted) on the next dir_part() call. Therefore, it may be necessary to strcpy() this result
    into your own buffer to ensure that it does not get reused. */
const char *
dir_part (const char* pathname)
{
    static char buf[STRLEN];
    int ii;

    tr_assert (strlen (pathname) < STRLEN);

    strcpy (buf, pathname);

    for (ii = strlen (buf); ii >= 0; ii--)
	if (buf[ii] == '/') {
	    if (ii > 0)
		buf[ii] = '\0';	       /* zap out last slash */
	    else		       /* ii == 0 */
		buf[1] = '\0';	       /* unless it is 1st character - always leave a leading slash
				          (i.e dir_part of /home is /) */
	    break;
	}			       /* if */
    // Check if the pathname has no '/' character. ie. It may be a filename eg. pathname is just "test.eva"
    // In this case, we want to return the dir_part as "./", ie. the current directory. It is highly likely that
    // the user has started loading from a directory, where the file to be loaded is present.
    // LTXsj20306
    if (isalpha(buf[0]))
      strcpy(buf, CURRENT_DIR);
    return (buf);

}				       /* dir_part */

/*-------------------------------------------
	is_file()
  -------------------------------------------*/
int
is_file (const char* filename)
{
    struct stat buf;

    /* In the following expression, the order of the 2 operands is important - the stat must be
       successful before buf is accessed. See K&R index under "evaluation, order of" */
    return ((stat (filename, &buf) == 0) && (S_ISREG(buf.st_mode)));

}				       /* is_file */



/*-------------------------------------------
	clean_path()
  -------------------------------------------*/
/* Prints the path name passed in, removes excess /, ./, and
   resolves ../ if possible */
/* returns the revised path in the original string */
void
clean_path(char* path)
{
  int path_len = strlen(path);
  char* good_path  = new char [path_len+1];
  int index = 0;
  int out_index = 0;
  int prev_dot_dot_slash = FALSE;

  memset(good_path, 0, sizeof( char ) * ( path_len+1 ));
  while (index < path_len)
    {
      // find the fist . in the path
      while (index < path_len && path[index] != '.' && path[index] != '/')
	{
	  good_path[out_index] = path[index];
	  out_index++;
	  index++;
	}
      
      // check to see if the . is from a ./ or a ../
      int found_special = FALSE;
      if (index < path_len)
    {
	if (path[index] == '.')
	  {
	    if (index+1 < path_len)
	      {
		index++;
		if (path[index] == '/')
		  {                          // found ./
		    found_special = TRUE;
		    prev_dot_dot_slash = FALSE;
		    index++;
		    if (out_index == 0) {
		        good_path[out_index++] = '.';
			good_path[out_index++] = '/';
		    }
		  }
		else if (path[index] == '.')
		  {
		    if (index +1 < path_len)
		      {
			index++;
			if (path[index] == '/')
			  {                    // found ../
			    // remove previous directory unless it contains $ or the
			    // previous directory was ../ 
			    int add_dot_dot_slash = FALSE;
			    if (prev_dot_dot_slash || out_index == 0) add_dot_dot_slash = TRUE;

			    if (!add_dot_dot_slash && (out_index > 1) && (good_path[out_index-1] == '/') && (good_path[out_index-2] == '.'))
			      add_dot_dot_slash = TRUE;

			    if (!add_dot_dot_slash && out_index > 1 && good_path[out_index-1] == '/') {
			      char *slash = NULL;
			      char *dollar = NULL;
			      prev_dot_dot_slash = FALSE;
			      good_path[out_index-1] = '\0'; // remove slash for search
			      slash = strrchr(good_path,'/');
			      dollar = strrchr(good_path,'$');

			      if (slash && (dollar == NULL || dollar < slash)) {
				out_index = (slash - good_path) +1;
			      }
			      else {
				if (slash == NULL && dollar == NULL)
				  out_index = 0;
				else {
				  good_path[out_index-1] = '/'; // restore slash
				  add_dot_dot_slash = TRUE;
				}
			      }
			    }
			    if (add_dot_dot_slash) {
			      good_path[out_index++] = '.';
			      good_path[out_index++] = '.';
			      good_path[out_index++] = '/';
			      prev_dot_dot_slash = TRUE;
			    }
			    found_special = TRUE;
			    index++;
			  }
		      }
		  }
		else
		  {     // found . followed by another character
		    good_path[out_index++] = '.';
		    prev_dot_dot_slash = FALSE;
		  }
	      }
	    else
	      {        // found . no following character
		good_path[out_index++] = '.';
		index++;
	      }
	  }
	else
	  {  // found slash with no preceding .
	    if (path[index] == '/' && index > 0)
	      found_special = TRUE;
	    good_path[out_index++] = '/';
	    prev_dot_dot_slash = FALSE;
	    index++;
	  }
    }
      
      if (found_special)
	// remove excess slashes
	for (;index < path_len && path[index] == '/'; index++);
    }

  good_path[out_index] = '\0';
  strcpy(path,good_path);
  delete[] good_path;
}

