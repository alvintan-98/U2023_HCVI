#ifndef FILESTUFF_H
#define FILESTUFF_H

/***************************************************************************

	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: filestuff.h

	Created: Don Organ March 23, 1989

	Purpose:

	Example:

	Performance:

	Bugs:

	Limitations & Side effects:

	Coding and Maintenance Information:

	History:

 ***************************************************************************/

#define STRLEN	PATH_MAX	/* use the PATH_MAX from <limits.h> */


/*-------------------------------------------
	file_part()
  -------------------------------------------*/
 /* return the filename of the pathname (exclude the directory part) */
const char *file_part ( const char * pathname );


/*-------------------------------------------
	dir_part()
  -------------------------------------------*/
 /* return the directory portion of the pathname (exclude the directory part). Caution - dir_part()
    uses an internal static buffer to hold the returned string. This buffer will be re-written
    (corrupted) on the next dir_part() call. Therefore, it may be necessary to strcpy() this result
    into your own buffer to ensure that it does not get reused. */
const char * dir_part ( const char *pathname );


/*-------------------------------------------
	is_directory()
  -------------------------------------------*/
int is_directory ( const char * pathname  );


/*-------------------------------------------
	get_env()
  -------------------------------------------*/
/* find if a name is a environment variable - if so return a pointer to it */
/*const char * get_env ( const char *name, const char *env[] );*/

int is_file (const char *) ;

/*-------------------------------------------
	clean_path()
  -------------------------------------------*/
/* clean up path names with extra /, ./, and resolve ../ if possible */
/* return result in the original string */
void clean_path ( char *path );

#endif
