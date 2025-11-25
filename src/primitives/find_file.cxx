/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: tr_find_file

	Created: Don Organ - July 19, 1989

	Purpose: Searches for a given file through a list of directory paths.
		Returns the full pathname of the first match. Provides a
		searching capability for files, similar to that used by the
		Unix shells to find executables.

	Example: fopen ( tr_find_file( getenv("PATH"), my_file ), "r" )
		tr_find_file in the above example will look for a filenamed "my_file"
		in each of the directories listed in the user's PATH shell variable.
		When found, the full pathname (unambiguous) would be returned.
		(Note: the above usage is not robust, since tr_find_file() returns
		NULL, if my_file is not found in any of the directories).

	Performance: Varies greatly depending on CPU, filesystem, the number
		of directories searched before a match, etc. However, typically
		takes between 1/2mS and 50mS.

	Bugs:

	Limitations & Side effects:
		tr_find_file() returns the found pathname in a single static buffer.
		This means the returned pathname will be overwritten on the next
		call to tr_find_file(); therefore copy this pathname to your own local
		buffer first if you intend on calling tr_find_file() again.

	Coding and Maintenance Information:
		This routine usages system calls defined in ANSI C, and Posix.

 ***************************************************************************/

#include <stdio.h>
#include <limits.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <primitives.h>
#include <EV_Buf.hxx>
#include <mtplib/mtp_find_file.hxx>


/*-------------------------------------------
	tr_find_file()
  -------------------------------------------*/
 /* Consider the first parameter (path) to be a list of directories, separated by colons (:) (! not
    spaces !). tr_find_file() looks through this list of directories in order, and finds the first
    occurance of filename (the 2nd parameter) in any of these directories. tr_find_file returns the
    full pathname of this located file. If filename is not found in any of the directories, NULL is
    returned. Note: the pathname returned (the character string) resides in memory allocated by
    tr_find_file(), and it will be reused (i.e. overwritten) on the next call to tr_find_file().

    tr_find_file now calls mtp_find_file.  mtp_find_file is in /mtplib/mtp_find_file.cxx.
 */

#define BUF_SIZE PATH_MAX	/* use the MAX_PAHT  from <sys/limits.h> */

// 118045 2007-12-27 MEM
const char *
tr_find_file ( const char *path, const char *filename )
{
  char fileLocation[BUF_SIZE] = "";

  if( filename == NULL ) return NULL;

  //call mtp_find_file to find the file location.
  mtp_find_file(fileLocation, filename, path ? path : "");

  if (fileLocation[0] == '\0')
    return NULL;

  return EV_Buffer::Submit(fileLocation); // 118045 2007-12-27 MEM

 
}				       /* tr_find_file */



/*-------------------------------------------
	ev_find_n_file()
  -------------------------------------------*/
 /* Similar to tr_find_file(), except find the Nth file in the list. */
const char *
ev_find_n_file ( const char *path, const char *filename, int occurance )
{
    char path_buf[BUF_SIZE];
    char *buf_ptr, *return_ptr;
    int loop_count;

    if ((path == NULL) || (filename == NULL) || (occurance <= 0))
	return NULL;

    if (strlen (path) > sizeof (path_buf)) {
	fprintf (stderr, "ERROR: %s %d: 1st parameter string is too long in ev_find_n_file(%s,%s,%d)\n", 
		 EV_NS(__FILE__), __LINE__, EV_NS(path), EV_NS(filename), occurance);
	return NULL;
    }

    strcpy (path_buf, path);	       /* Need a local copy of this string since strtok() modifies
				          it (don't want to modify the user's string */

    buf_ptr = path_buf;		       /* strtok wants the address of the string to be parsed, only
				          on the first call. Subsequent calls should pass in NULL
				          instead. */

    loop_count = occurance - 1;
    /* Loop through - grabbing each of the colon separated directory names, then seeing if filename
       is in this directory. */
    char* l;
    while (((return_ptr = strtok_r (buf_ptr, ":", &l)) != NULL) && (loop_count >= 0)) {
	char file_buf[BUF_SIZE];
	int stat_result;
	struct stat stat_buf;

	buf_ptr = NULL;

	sprintf (file_buf, "%s/%s", EV_NS(return_ptr), EV_NS(filename));

	stat_result = stat (file_buf, &stat_buf);
	if (stat_result == 0)	       /* found a match! */
    {
	    if (loop_count == 0)
            return (EV_Buffer::Submit(file_buf));
	    else
            loop_count--;
    }

    }				       /* while */

    return NULL;

}				       /* ev_find_n_file() */
