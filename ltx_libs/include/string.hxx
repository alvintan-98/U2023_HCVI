/* /util/string.c  -- string rutines
 * 
 * 
 *  Copyright 1990-1991, LTX Corporation, Westwood, MA
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  93-08-20    ALSKI   added strupr.
 *  28-Jun-91   JHP     added is_absolute_path()
 *  21-Jun-91   JHP     Added alloc_str inline
 *  21-May-91   EYM     Created.
 */


#ifndef STRING_HXX
#define STRING_HXX

#include <string.h>
#include "include/ltx_std.h"

extern "C" int  ascii_qsort(const void *s1, const void *s2);

extern TEXT *str_make (const TEXT *str) ;


/*-h-   TEXT *alloc_str (str) 
 * 
 *      TEXT        *str        - source string 
 * 
 *      allocates (using new) a string and copies str into it.  If str is NULL 
 *      returns NULL 
 */

inline TEXT *alloc_str (TEXT *str) 
{ 
    TEXT *newstr = NULL;

    if (str) 
        {
        newstr = new TEXT[strlen ((const char *)str) + 1]; 
        strcpy ((char *)newstr, (const char *)str); 
        }
 
    return (newstr); 
} 

#endif /* STRING_HXX */
