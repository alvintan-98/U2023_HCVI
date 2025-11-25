/*******************************************************************************
 *             Copyright 1999, LTX Corporation, Westwood, MA
 *
 * Author: Jerry Rubino
 * strlib_subs.c  --  The subset of stringlib that can work in drivers and
 *                    the TC without mods.
 * 
 *******************************************************************************
 */
/*
 *      Copyright 1984 - 1988, LTX Corporation
 */
/*
 *  Revision History:
 *
 *  99-10-04    gjr     Added get_string_into_apk function
 *  99-09-01    gjr     Created from strlib
 *  97-05-13    bobg    Added char_count().
 *  96-10-07    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9374).
 *  96-04-16    inna    SPR 8654: fixed compiler's warning message.
 *  96-03-25    shm     Fixed cygnus 95q4 compiler on solaris 2.4  warning,  
 *                      search for "95q4 warning" comment. 
 *  08-04-94    Ken     Fixed Sun Compiler problem by taking va_arg out of for loop in
 *                          cpy_str.
 *  02-04-94    sherryl in cpy_str took out FAST; in is_all_white_space changed NULL to '\0'
 *                          in order to compile on SUN.
 *  ??-??-??    ?????   ClearCase version of strmake has been changed and
 *                          is being repl'd into merged CM world.
 *  06-02-93    dmax    Fixed cpy_str to use va_arg. (POSIX compliant)
 *  12-17-91    FLB     Moved routines in_chset and add_chset to new file ch_sets.c
 *                          so that they can be bound into the TC without the
 *                          overhead associated with some of the routines in this file.
 *  09-19-91    FLB     Moved routine readln to new file readln.c
 *                          so that strlib.h would not depend upon stdio.h.
 *                      Moved routine sub_str_in_file  to new file sub_str_in_file .c
 *                          so that strlib.c need not depend upon stdio.h.
 *  09-11-91    FLB     Converted code to be ANSI compliant when ANSI is defined.
 *                      Moved routines streq and streq_nc to new file streq.c
 *                          so that their code could be made common with the TC's.
 *                      Moved routines lower_case and upper_case to new file str_case.c
 *                          so that their code could be made common with the TC's.
 *  04-26-91    EYM     Deleted <memory.h> for bsd4.3
 *  10-09-90    JHP     Increased some buffer sizes
 *  06-28-90    ALB     Moved routine catstr() to the separate file catstr.c
 *  08-30-89    KPB     Added function rootname to return the root part of a pathname
 *  07-11-89    FLB     Added function is_all_white_space for use by the csubs tools.
 *  11-26-88    Dick    - fixed str_trunc_copy () to return ptr to dst
 *  07-26-88    Dick    - added "include/ltx_std.h"
 *  03-11-88    Dale    - changed reference to calloc_ptr to be
 *                            mm_calloc ()
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdarg.h>
#include "include/values.h"
#include "include/strlib_subs.h"

/* The define below is copied from util.h so these functions can be used
 * in the TCOS.
 */
#define UTIL_LINE       1024   





/*-h-   TEXT *leafname (fullname) 
 * 
 *      TEXT *fullname      - the (possibly) full pathname of 
 *                            a file 
 * 
 *      Returns a pointer to the leaf name of fullname.  If fullname 
 *      is a leaf name, fullname is returned. 
 */ 
const char *leafname 
    (
    const char *fullname
    )
    { 
    const char *c;
 
    if (!fullname) return (NULL); 

    for (c = fullname; *c; c++)
        ;
    while ((c-- > fullname) && (*c != '/') && (*c != '\\') )
        ;
 
    return (++c);
    } 

/*-h-   TEXT *ltxDirname (buffer, fullname) 
 * 
 *      TEXT    *buffer     - buffer to place the directory name in
 *      TEXT    *fullname   - the (possibly) full pathname of 
 *                            a file 
 * 
 *      Returns a pointer to the directory name of fullname.  If fullname 
 *      is a leaf name, an empty string is retuned. 
 */ 
TEXT *ltxDirname 
    (
    TEXT *buffer,
    TEXT *fullname
    )
    { 
    TEXT *c ;
    // warning: crash prone: assuming buffer properly sized!
    if (!fullname) {
      *buffer = '\0'; // needed since some caller rely on buffer, not on return
      // cannot assign buffer to NULL since it may be an array
      return NULL;
    }

    strcpy (buffer, fullname);
    for (c = buffer; *c; c++)
        ;

    while ((c-- > buffer) && (*c != '/') && (*c != '\\') && (*c != '~'))
        ;

    *(c+1) = '\0';
 
    return (buffer);
    } 
       
/*-h-   TEXT *remove_quotes (str, qc) 
 * 
 *      TEXT    *str        - string to remove the quotes from 
 *      TEXT    qc          - quote character 
 * 
 *      Removes quotes (if present) and any leading or trailing 
 *      blanks from the string.  Returns pointer to string.   
 *      Interprets two occurrences of the quote character in a 
 *      row to indicate that one occurrence should be placed in 
 *      the string.
 */ 
 
TEXT *remove_quotes 
    (
    TEXT *str,
    TEXT qc 
    )
    { 
    TEXT *c; 
    TEXT *d;
 
    for (c = str; (*c == ' '); c++) 
        ;
    if (*c == qc)  
        c++; 
    for (d = str; *c; c++)
        { 
        if (*c == qc)  
            {
            c++;
            if (*c != qc) 
                break;
            else 
                *d++ = *c; 
            } 
        else 
            *d++ = *c; 
        } 
    *d = '\0';            
 
    return (str);
    }
 
/*-h-   TEXT *strip (str, pre, post) 
 * 
 *      TEXT    *str        - string to strip 
 *      TEXT    pre         - character to strip from the front, 
 *                            0 implies no strip 
 *      TEXT    post        - character to strip from the rear, 
 *                            0 implies no strip 
 * 
 *      Strip strips the specified characters from the front and 
 *      rear of the string.  Str is returned. 
 */ 
TEXT *strip 
    (
    TEXT *str, 
    TEXT pre, 
    TEXT post 
    )
    { 
    FAST TEXT   *bp; 
    FAST TEXT   *ep;
    TEXT temp[UTIL_LINE+1];
 
    if (!str) 
        return (NULL);

  /*find the first non-pre*/ 
    for (bp = str; *bp && (*bp == pre); bp++) 
        ;
  /*find the last non-post*/ 
    for (ep = bp; *ep; ep++) 
        ; 
    for (ep--; (ep >= bp) && (*ep == post); ep--) 
        ;

  /*check for empty string*/ 
    if (ep < bp) 
        { 
        *str = '\0'; 
        return (str); 
        } 
 
  /*copy the string down*/ 
    *++ep = '\0';
    /* it's obvious using strcpy on 'str' and 'bp' can cause PAR error, 
       so make a copy of it first to avoid PAR error.(Yufeng Xiong) */
    if (bp > str)        
        {
        strcpy(temp, bp);
        strcpy (str, temp);
        }
 
    return (str);
    }

/*-h-   TEXT *tab_text (indent) 
 * 
 *      INT     indent      - number of tab stops to indent 
 * 
 *      Tab_text returns 4 spaces for each indent (tab stop) 
 */ 
TEXT *tab_text 
    (
    INT indent 
    )
    { 
    static TEXT    tstop[UTIL_LINE+1]; 
    INT             i; 
    TEXT            *t;
 
    for (i = (4 * indent), t = tstop; i--; t++) 
        *t = ' '; 
    *t = '\0'; 
 
    return (tstop); 
    }

/*-h-   TEXT *str_trunc_copy (dest, src, maxlen) 
 * 
 *      TEXT        *dest       - destination buffer 
 *      TEXT        *src        - source string 
 *      INT         maxlen      - maximum number of characters  
 *                                desired in dest 
 * 
 *      Str_trunc_copy copies src to dest.  If the number of 
 *      characters in src exceeds maxlen only maxlen characters 
 *      are copied.  The null byte is appended after the last 
 *      character (thus making the maximum number of bytes needed 
 *      in dest, maxlen + 1).  Returns a pointer to dest.
 */ 
TEXT *str_trunc_copy 
    (
    FAST TEXT *dest, 
    FAST TEXT *src, 
    FAST INT  maxlen 
    )
    { 
    TEXT *d;

    d = dest;

    while (maxlen && (*dest++ = *src++))
        maxlen--; 
 
    *dest = '\0'; 

    return (d);
    }    

/* gotta do tolower by hand for microtec */
#define LTX_TOLOWER(x) ( ( ((x) >= 'A') && ((x) <= 'Z') ) ? (x)+('a'-'A') : (x) )
/*-h-   INT     stricmp (s1, s2)
 *
 *      TEXT    *s1     - string to compare
 *      TEXT    *s2     - string to compare
 *
 *      Compares s1 to s2, and returns
 *              -1 if s1 < s2
 *               0 if s1 == s2
 *              +1 if s1 > s2
 */
INT     stricmp 
    (
    const char *s1,
    TEXT        *s2
    )
    {
    while (*s1 && *s2 && (LTX_TOLOWER (*s1) == LTX_TOLOWER (*s2)) )
        {
        ++s1;
        ++s2;
        }

    if ((*s1 == EOS) && (*s2 == EOS))
        return (0);
    else if (*s1 == EOS)
        return (1);
    else if (*s2 == EOS)
        return (2);

    return (*s1 < *s2 ? -1 : 1);
    }


/*-h-  LWORD   char_count (TEXT *str, TEXT ch)
 *
 *     TEXT    *str    - string to search
 *     TEXT    ch      - character to look for
 *
 *     Returns the number of characters "ch" in "str".
 */

LWORD char_count(TEXT *str, TEXT ch)
{
    LWORD n;
    TEXT  *p;

    n = 0;
    for (p = str; *p; p++)
        {
        if (*p == ch)
            n++;
        }
    return n;
}

/*-h- TEXT *itoa_ltx (INT val, TEXT *str, INT base ) 
 * 
 *       val  - value to turn into a string
 *       *str - string to be created.  Must be already allocated.
 *       base - numeric base up to base 16
 *
 *  This function generates a string from the integer input.
 *  Returned is a pointer to the output string.
 */
TEXT  *itoa_ltx (INT val, TEXT *str, INT base )
    {
    const char *hexdig = "0123456789abcdef";
    BOOL   is_pos = TRUE;
    TEXT   buf;
    INT    i = 0;
    INT    j;
    INT    aft;
    INT    num_swaps;

    if ( ( ! str ) || ( 2 > base ) || ( 16 < base ) )  return NULL;
                     
    if ( val < 0 )
        {
        is_pos = FALSE;
        val = -val;
        }

    /* Write the string backwards */
    do
        {
        str[i++] = hexdig [ val % base ];
        val /= base;
        }  while ( val > 0 );
    
    if ( ! is_pos ) str[i++] = '-';
    str[i] = '\0';
    num_swaps = i/2;
    i--;   /* get back off the null */
    
    /* Now reverse the string */
    for ( j = 0; j < num_swaps; j++ )
        {
        aft      = i-j;
        buf      = str[aft];
        str[aft] = str[j];
        str[j]   = buf;
        }

    return ( str );
    }
    
/*-h- TEXT *strncat_ltx(TEXT *dst, TEXT *src, size_t n) 
 * 
 *       *dst - Destination string
 *       *src - Source string
 *       n    - Max chars to append
 *
 *  Works just like the standard C strncat.  This function
 *  is included for drivers.
 */
TEXT *strncat_ltx(TEXT *dst, const char *src, size_t n)
    {
    size_t cnt;
    TEXT *loc_dst = dst;

    /* First find the end of the first string */
    for ( ; ; )
        {
        if ( '\0' == *loc_dst ) break;
        loc_dst++;
        }

    /* Then start appending */
    for ( cnt = 0; cnt < n; cnt++ )
        {
        loc_dst[cnt] = src[cnt];
        if ( '\0' == src[cnt] ) break;
        }
    return dst;
    }


/*-h- WORD put_string_into_word_array ( WORD *apk, TEXT *str, WORD maxlen ) 
 * 
 *       *arr   - WORD array
 *       *str   - The string to input.
 *       maxlen - The max string words to add to the array
 *
 *  This function formats a string into an WORD array in the format:
 *
 *            [ WORD strlen      ] (chars not including null)
 *            [ WORD char1&2     ]
 *            [ WORD char3&4     ]
 *            ...
 *            [ WORD char N-1 & N]
 *
 *  It returns the number of WORDs added to the array.
 */
WORD put_string_into_word_array ( WORD *arr, TEXT *str, WORD maxlen )
    {
    WORD string_len = 0;
    WORD string_words = 0;
    WORD i;
    WORD idx;
    TEXT k,j;

    if ( (NULL == str) || (NULL == arr) ) return 0;

    /* Pack the string length into the array */
    idx = 0;
    string_len    = strlen(str);
    arr[idx++]    = string_len;

    /* Find how many WORDS are in the string */
    string_words  = (string_len + 1) / 2;
    if ( string_words > maxlen ) string_words = maxlen;

    /* Pack the string into the array */
    for ( i = 0; i < string_words; i++ )
        {
        k = str[2*i];
        j = str[2*i + 1];
        arr[idx++] = (WORD)(k << BITS(TEXT)) + (WORD)j;
        }

    return idx;
    }


