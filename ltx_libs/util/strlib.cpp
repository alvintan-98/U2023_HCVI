/*
 *      Copyright 1984 - 1988, LTX Corporation
 */
/*
 * strlib.c  -  string library
 *
 *  Revision History:
 *
 *  99-09-01    gjr     Moved most of the functions that can be compiled by
 *                      drivers to strlib_subs.c
 *  99-08-26    yux     Added str_count()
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
#include "include/strlib.h"
#include "include/bomb.h"
/*-h- COUNT cpy_str (dst, len, srcn, ...)
 *
 *      FAST TEXT    *dst   - destination string
 *      FAST COUNT   len    - the maximum length of dst (not including \0)
 *      TEXT    *srcn       - any number of source strings plus a NULL param 
 *
 *      Concatinates source strings to create dst up to length len.  The
 *      number of src parameters is variable.  The last parameter must be
 *      a NULL.  Returns the number of characters copied.
 *
 *      ex:  num_chars = cpy_str (dst, dst_len, src1, str2, NULL);
 *
 */

COUNT cpy_str 
    (
    FAST TEXT   *dst,
    FAST COUNT  len,
    const char *srcn,
    ...
    )

    {
    FAST COUNT  n;
    const char *s, *p;    
    va_list     ap;
    
    va_start (ap, srcn);
    for ( n = 0, p = srcn; (p && *p && (n < len));  )
        {
        s = p;
        while (*s && (n < len))
            {
            *dst++ = *s++;
            ++n;
            }
        p = va_arg (ap, TEXT *);
        }
    *dst = EOS;
    va_end (ap);

    return (n);
    }


/*-h-   TEXT *strmake (str) 
 * 
 *      TEXT    *str        - str to make 
 * 
 *      Strmake allocates space for a string and copies str into 
 *      it.  The new string is returned. 
 */ 
TEXT *strmake 
    (
    const char *str 
    )

   {
   TEXT    *nstr;
#ifdef TCOS
   return NULL;
#else
   /*changed mm_calloc to calloc */
   nstr = (TEXT *)calloc (1, strlen(str) + 1); 
   if (!nstr)
   {
      fprintf(stderr, "calloc failed \n");
      bomb_tb ();
   }
   strcpy (nstr, str); 
   return (nstr); 
#endif
   }
    

