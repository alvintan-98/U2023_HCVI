/* 
 * Ptrlist.h  -  Generic list of pointers structure 
 */ 
 
/*  The Ptrlist structure stores lists of pointers in groups.  The 
 *  size of the group expands by a power of 2 each time the current 
 *  group size is exceeded.  This localizes the space needed to 
 *  store lists of pointers.
 * 
 *  Deleting an item simply nulls out its address.  The entire 
 *  group is freed only if every item in the group is empty and 
 *  it is the last group in the list.  This guarantees that an 
 *  empty list will take no space (ie be a null pointer).
 */ 
/*
 *  Revision History:
 *
 *  09-26-95    dano    Purify changes: Size ptrlist_size correctly.
 *  06-01-94    alski   Made the structures debuggable.
 *  09-12-91    FLB     Converted to be ANSI compliant when ANSI is defined and
 *                          properly import functinos otherwise.
 *  02-05-91    Ruth    modified for ansi and c++
 */

#ifndef PTRLIST_INC_H 
#define PTRLIST_INC_H 

#include "include/ltx_std.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

#define PTR_INIT_SIZE   10      /* starting size for groups */

typedef struct ptrlist PTRLIST;
struct ptrlist { 
    PTRLIST     *next;          /* next group of pointers */
    INT         size;           /* max number of pointers in this group */ 
    INT         last;           /* index of pointer following the 
                                   last valid one */
    BYTE        *ptrs[PTR_INIT_SIZE];       /* space for pointers */ 
    };
 
struct ptrlist_h_t { 
    PTRLIST     *next;          /* next group of pointers */
    INT         size;           /* max number of pointers in this group */ 
    INT         last;           /* index of pointer following the 
                                   last valid one */
    };
typedef struct ptrlist_h_t PTRLIST_H; 
 
/* Structure of info necessary to traverse ptr list
 */
struct pl_info_t { 
    PTRLIST     *clist;         /* current list */ 
    BYTE        **p;            /* current pointer (next one to look at)*/ 
    BYTE        **last;         /* address of pointer following the 
                                   last valid one */
    };
typedef struct pl_info_t PL_INFO;

/*-h-   LWORD ptrlist_size (num) 
 * 
 *      LWORD       num         - number of pointers desired 
 * 
 *      Ptrlist_size returns the size in bytes of a ptrlist structure 
 *      large enough to hold num pointers. 
 */ 
 
#define ptrlist_size(num)   (sizeof(PTRLIST_H) + (sizeof (BYTE *) * (num + 1)))

#ifdef _LTX_PROTOTYPES
extern    VOID dump_ptrlist 
    (
    PTRLIST *pl, 
    INT     indent
    );

#else
        /* _LTX_PROTOTYPES not defined */

extern    VOID dump_ptrlist ();

#endif

#ifdef  _LTX_CXX
    }
#endif          

#endif

