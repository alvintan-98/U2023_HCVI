/*
**      This source file is the property of LTX Corporation
**              Copyright 1991-1994, LTX Corporation, Westwood, MA
**
**  tc_util.h - function prototypes for file ../tc/tc_util.c
**          Includes Generally useful types and constants for the TC 
**
** Revision History:
**
**  05-16-02    phu     Disabled ALIGN_WORD and ALIGN_BYTE in struct defs
**  10-10-94    bkd     Added ALIGN_BYTE and ALIGN_WORD macros to structures to 
**                          enable correct struct alignment on SUNs.
**  06-14-94    bkd     Cleaned up #ifdef ANSI mess, changed file path from
**                          ../util/tc_util.c to ../tc/tc_util.c since tc_util.c
**                          was moved from util to tc subsystem.
**  09-12-91    FLB     Created to be ANSI compliant when ANSI is defined and
**                          properly import functinos otherwise.
*/

#ifndef TC_UTIL_H
#define TC_UTIL_H

#include "include/ltx_std.h"

#ifdef _LTX_CXX
extern "C" {
#endif

/* General Purpose pointer */

typedef union gptr { 
    BYTE    *b ;
    WORD    *w ; 
    LWORD   *lw ; 
    LCOUNT  *lc ; 
    BYTE    **p ;
    LWORD   bits ;
} GPTR;


extern    LWORD bit [33];

extern VOID show_ap (WORD *ap, const char *txt);
extern WORD *cpw (LCOUNT len, VOID *srce, VOID *dest);
extern WORD *clear_word (WORD *ptr, FAST LCOUNT len);

#ifdef _LTX_CXX
           }
#endif

#endif

