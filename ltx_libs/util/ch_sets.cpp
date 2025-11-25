/*
 *      Copyright 1984 - 1988, LTX Corporation
 */
/*
 * ch_sets.c  -  character set function library
 *
 *  Revision History:
 *  
 *  12-17-91    FLB     Created file by moving routines in_chset and add_chset
 *                          from strlib.c so that they can become part of the
 *                          TC without all the overhead associated with strlib.
 */
#include <string.h>
#include "include/ch_sets.h"

/*-h-   BOOL in_chset (c, set)
 *
 *      TEXT    c       - the character to be looked for
 *      TEXT    *set    - string of characters that comprise 
 *                        the set
 *
 *      Returns YES if c is in set, otherwise returns NO.
 */

BOOL in_chset 
    (
    FAST TEXT c,
    FAST const char *set
    )
    {
    while (*set)
        {
        if (*set++ == c) 
            {
            return (YES);
            }
        }
    return (NO);
    }



