/*************************************************************
 *
 *      This source file is the property of LTX Corporation
 *              Copyright 1990, LTX Corporation, Westwood, MA
 *
 *************************************************************/
 
/*
 *  heap.h - function prototypes for file ../ltx2/heap.cxx
 *  
 *  Revision History:
 *  
 *  10-31-91  EYM   Changed lfree() to accept VOID * instead of TEXT *.
 *  10-31-91  EYM   Made cxx_set_mem_funcs() accept CALLOC_FCT_PTR
 *                  and FREE_FCT_PTR types of parameters.
 */
                   
#ifndef HEAP_H 
#define HEAP_H 

#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/mm.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

extern     VOID     lfree (VOID *ptr);
extern     VOID     cxx_set_mem_funcs(CALLOC_FCT_PTR, FREE_FCT_PTR);

#ifdef  _LTX_CXX
    }
#endif

#endif /* heap_h */

