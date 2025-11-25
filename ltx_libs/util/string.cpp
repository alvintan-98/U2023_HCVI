/* string.cxx -- string rutines
 * 
 *  Copyright 1990-1991, LTX Corporation, Westwood, MA
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  94-03-04    Alski   Made str_make check to make sure its parameter is not
 *                      NULL.
 *  19-Aug-93   Alski	Added strupr. 
 *  30-Jun-91   JHP     Added is_absolute_path()
 *  13-May-91   EYM     Created.
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "include/string.hxx"


//-h- int ascii_qsort(const void *s1, const void *s2)
// 
//       *a - Pointer to text string
//       *b - Pointer to text string
//
// Compare routine for use with qsort(3C) string comparisons 

int ascii_qsort(const void *s1, const void *s2)
{
	char *aa = *(char **) s1;
	char *bb = *(char **) s2;

	return (strcmp(aa, bb));
}


/*-h-   TEXT *str_make (str) 
 * 
 *      TEXT    *str        - str to make 
 * 
 *      Str_make allocates space for a string and copies str into 
 *      it.  The new string is returned. If allocation  failes
 *      returns NULL.
 */ 
 
TEXT *str_make (const TEXT *str)
{
	TEXT    *nstr; 
	INT      len = (str == NULL ? 0 : strlen (str));
	
	nstr = new char[len + 1]; 
	if(!nstr) 
		return(NULL);

	if (str)
		strcpy (nstr, str); 
	else
		*nstr = (TEXT) NULL;
	
	return (nstr); 
}
 
