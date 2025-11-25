/*
**             Copyright 1984-1994, LTX Corporation, Westwood, MA
**
**  tc_mm.h - Header file for ../tc/tc_mm.c
**
** Revision History:
**
**  05-16-02    phu     Disabled ALIGN_WORD and ALIGN_BYTE in struct defs
**  10-10-94    bkd     Added ALIGN_BYTE and ALIGN_WORD macros to structures to 
**                          enable correct struct alignment on SUNs.
**  11-20-91    FLB     Changed size field from INT to LWORD to match the remainder
**                          of the code since the address space is 32 bits.
**  11-12-91    FLB     Added multiple inclusion protection.
*/
#ifndef TC_MM_H
#define TC_MM_H

#include "include/ltx_std.h"

#define tcalloc      calloc
#define tcfree       free
#define tc_realloc   realloc

/* 
 * Available memory structure used by tc_memsize and tcinitmem 
 */

typedef struct mem 
    { 
    BYTE    *addr ;      /* address of memory */ 
    LWORD   size ;       /* size of chunk in bytes */ 
} MEM;

#endif /* TC_MM_H */

