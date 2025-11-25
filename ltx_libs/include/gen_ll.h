/*************************************************************
 *
 *      This source file is the property of LTX Corporation
 *              Copyright 1990, LTX Corporation, Westwood, MA
 *
 *************************************************************/
 
/*
 *  gen_ll.h - function prototypes for file ../util/gen_ll.c
 *
 *  Revision History:
 *  
 *  11-11-91    FLB     Added GEN_LL_CMP_FCT_PTR and its usage.
 */

#ifndef GEN_LL_H 
#define GEN_LL_H 
#include "ltx_std.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

typedef struct link { 
    struct link     *next; 
    } LINK;

typedef BOOL (*GEN_LL_CMP_FCT_PTR)
    (
    LINK *left,
    LINK *right
    );

extern    LINK *gen_delete 
    (
    LINK   *link,
    LINK   *list
    );
extern    LINK *remove_link 
    (
    LINK *link,
    LINK *prev_link,
    LINK *list
    );
extern    VOID gen_insert 
    (
    LINK   *new_link,
    LINK   **list 
    );
extern    LINK *add_sorted_list 
    (
    LINK *list, 
    LINK *elem, 
    GEN_LL_CMP_FCT_PTR cmp
    );
extern    VOID my_gen_insert 
    (
    LINK   *new_link,
    LINK   **list 
    );

#ifdef  _LTX_CXX
    }
#endif

#endif
