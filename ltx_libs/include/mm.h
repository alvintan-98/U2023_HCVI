/*************************************************************
 *
 *      This source file is the property of LTX Corporation
 *              Copyright 1990, LTX Corporation, Westwood, MA
 *
 *************************************************************/
 
/*
 *  mm.h - function prototypes for file ../util/mm.c
 */                
/*
 *  Revision History:
 *  
 *  97-06-17    sherryl SPR 10508: Changed free_ptr to ltx_free_ptr.
 *  11-12-91    FLB     Changed calloc_ptr, malloc_ptr and free_ptr to use the
 *                          proper types rather than a hard coded type.
 *                          Made similar change to set_mem_funcs.
 *  10-31-91    FLB     Changed qcalloc to accept LWORDs instead of WORDs
 *  10-31-91    FLB     Added typedefs CALLOC_FCT_PTR, MALLOC_FCT_PTR and FREE_FCT_PTR
 *                          to allow proper ANSI use of these pointers.
 *  09-17-91    FLB     Converted to be ANSI compliant when ANSI is defined and
 *                          properly import functions otherwise.
 *                      Changed from using (TEXT *) to (VOID *) as a generic pointer
 *                          type because this provides automatic type casting.
 */ 

#ifndef MM_H 
#define MM_H 

#include "include/ltx_std.h"
#include <stdio.h>

/*  Required for C++ V2.0  */
#if  defined(_LTX_CXX)
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES

typedef VOID *(*CALLOC_FCT_PTR)
    (
    LWORD   num,
    LWORD   size 
    );
typedef VOID *(*MALLOC_FCT_PTR)
    (
    LWORD   bytes
    );
typedef VOID (*FREE_FCT_PTR)
    (
    VOID    *ptr
    );

#else

typedef VOID *(*CALLOC_FCT_PTR) ();
typedef VOID *(*MALLOC_FCT_PTR) ();
typedef VOID (*FREE_FCT_PTR) ();

#endif

extern    CALLOC_FCT_PTR calloc_ptr;
extern    MALLOC_FCT_PTR malloc_ptr;
extern    FREE_FCT_PTR   ltx_free_ptr;

#ifdef _LTX_PROTOTYPES

extern    LCOUNT qheap_used ( void );
extern    VOID *qcalloc 
    (
    LWORD num, 
    LWORD size 
    );
extern    VOID qfree 
    (
    VOID *ptr 
    );
extern    VOID *mm_calloc 
    (
    LWORD   num,
    LWORD   size 
    );
extern    VOID mm_free 
    (
    VOID    *ptr
    );
extern    VOID dump_sm_size_arr 
    (
    FILE *fp 
    );
extern    VOID dump_sm_stats 
    (
    FILE *fp 
    );

#else
        /* _LTX_PROTOTYPES not defined */

extern    LCOUNT qheap_used ();
extern    VOID *qcalloc ();
extern    VOID qfree ();
extern    VOID *mm_calloc ();
extern    VOID mm_free ();
extern    VOID dump_sm_size_arr ();
extern    VOID dump_sm_stats ();

#endif


#ifdef  _LTX_CXX
    }
#endif

#endif /* mm_h */

