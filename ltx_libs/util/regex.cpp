/*
 * regex.c - implementation of module 'regex.c'
 *
 * Revision History
 * 99-10-28  yux  Changed the API so that the use of re_del is optional
 * 99-07-27  yux  Add function re_del to free compiled_pattern instead of free it in re_exec,
 *                otherwize this leads to FMR and FMW errors reported by Purify
 * 99-07-15  alam Rewrote the functions for Solaris 7, added function headers and comments
 * 96-10-08  tomb Commented out "defined but not used" variable
 *                "placemarker".
 * Oct-05-94 jfs  Created.  This file is to be used on the SUN platform
 *                          to provide the old re_comp, re_exec interface
 *                          available on the APOLLO bsd platform.
 */


/*  This variable simply gives some substance to the .o file on the APOLLO
 *  
 */

#include "ltx_trans_path.h"
#include "include/ltx_std.h"
#include "include/regex.h"

#if defined(LINUX_TARGET)
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <regex.h>


static regex_t  compiled_pattern;
static TEXT  errmsg[1024];
static BOOL  first_time = YES;

/*-h- TEXT *re_comp (const TEXT *pattern)
 *
 *	pattern  -  pattern to compile
 *
 *	Compiles the pattern passed in. Returns non-null errormsg for error.
 *      Empty string seems to be OK.
 */
TEXT *re_comp (const TEXT *pattern)
    {
    int result = 0;

    if (strlen (pattern) == 0)
	return (NULL);

    if (!first_time)
        regfree(&compiled_pattern);

    result = regcomp (&compiled_pattern, pattern, REG_NOSUB);
    first_time = NO;

    if (result)
	{
	sprintf (errmsg, "Error in regular expression:  \" %s \"\n", pattern);
	return (errmsg);
	}

    return NULL;
    }


/*-h- TEXT re_exec (const TEXT *subject)
 *
 *	subject  -  string to match
 *
 *	Matches the subject to the previously matched pattern.
 *      Return Values:
 *              0  	Error in pattern matching
 *		1	Pattern Matched OK
 */
INT re_exec (const TEXT *subject)
    {
    int result = 0;

    /* regexec() returns non-zero on error */
    result = regexec (&compiled_pattern, subject, (size_t) 0, NULL, 0);
    return (result? 0 : 1);
    
    }

/*-h- void re_del ()
 *
 *     Free compiled_pattern, this function will be called in the destructor of FIELD (defined 
 *     in field.cxx).
 */
void re_del ()
    {
    regfree(&compiled_pattern);
    first_time = YES;
    }

#endif
