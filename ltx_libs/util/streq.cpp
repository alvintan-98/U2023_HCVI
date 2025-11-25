/*
 *      Copyright 1984 - 1988, LTX Corporation
 */
/*
 * strlib.c  -  string library
 *
 *  Revision History:
 *  
 *  12-07-91	judd	Added 'lower' to fix definition of 'streq_nc'.
 *  10-15-91    FLB     Added TCOS-ANSI conditionals to allow Whitesmith's to build.
 *  09-11-91    FLB     Created file by moving routines streq and streq_nc from 
 *                          strlib.c and tcos_util.c so that their code could be made 
 *                          common with the TC's.
 *                      Obsoleted routine streq and replaced it with a macro using
 *                          standard library routine strcmp.  Macro resides in streq.h
 *                          with the prototype for streq_nc.
 */

/* The following definition is to prevent ltx_std from defining this pointer
 * incorrectly for MRI.  The file streq.h includes <string.h> which has a
 * definiiton for NULL in the MicroTec environment.
 */
#define NULL ((void*)0)

#include <ctype.h>

#include "include/streq.h"

#ifdef TCOS

/*-h- BOOL streq (str1, str2)
 *
 *      TEXT    *str1
 *      TEXT    *str2
 *
 *      Returns YES if strings are equal.
 */


/*
 *BOOL streq 
 *    (
 *    TEXT    *str1,
 *    TEXT    *str2
 *    )
 */
#endif

/*-h- TEXT lower (TEXT c)
 *
 *    Return the lowercase version of the letter 'c'.  If 'c'
 *    is not uppercase, 'c' itself is returned.  The problem
 *    with 'tolower' itself is that its return value is
 *    undefined if the character passed is not not uppercase.
 */
static TEXT lower (TEXT c)
    {
    return isupper(c) ? tolower(c) : c;
    }


/*-h- BOOL streq_nc (str1, str2)
 *
 *      TEXT    *str1
 *      TEXT    *str2
 *
 *      Returns YES if strings are equal ignoring case.
 */

BOOL streq_nc 
    (
    const TEXT    *str1,
    const TEXT    *str2
    )
    {
    while (*str1 && (lower(*str1) == lower(*str2)))
        {
        str1++;
        str2++; 
        };
    return ((lower(*str1) == lower(*str2)) ? YES : NO) ;
    }


/*-h- BOOL streq_nc_n ( const TEXT *str1, const TEXT *str2, LWORD numch )#elseBOOL streq_nc_n (str1, str2, numch) TEXT *str1; TEXT *str2; LWORD numch;#endif 
 * 
 *       numch - The number of chars to compare
 * Same as streq_nc except limits the number of chars
 */
BOOL streq_nc_n 
    (
    const TEXT    *str1,
    const TEXT    *str2,
    LWORD         numch
    )
    {
    while (*str1 && (lower(*str1) == lower(*str2)))
        {
        if (0 == --numch) break;
        str1++;
        str2++; 
        };
    return ((lower(*str1) == lower(*str2)) ? YES : NO) ;
    }

