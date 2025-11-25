/*  heap.cxx
 *  
 *          Copyright 1986 - 1991, LTX Corporation
 *  
 *  Heap allocation routines for data structures which go into
 *  a Cadence module object file.
 *  
 *  Revision history : most recent first    mm/dd/yr  
 * 
 *  97-08-19    sherryl SPR 10508: Changed free_ptr to ltx_free_ptr.
 *  02-15-94    Leo     changed include of modules.h to one of module_lib.h
 *  01-28-94    judd    Using system 'calloc' instead of mapped segment calls.
 *  10-31-91    EYM     Changed lfree() to accept VOID * instead of TEXT *.
 *  10-31-91    FLB     Added typedefs CALLOC_FCT_PTR, MALLOC_FCT_PTR and FREE_FCT_PTR
 *                          to allow proper ANSI use of these pointers.
 *  01-20-91   EYM   : Created cxx_set_mem_funcs() with LWORD args to function setted
 */

#include <util/ltx_trans_path.h>
#include <stdlib.h>
#include "include/heap.h"


/*-h-   VOID lfree (ptr) 
 *
 *      VOID    *ptr    - pointer to item to be returned 
 * 
 *      Does nothing.
 */ 
 
VOID lfree (VOID *)
{ 
}


/*-h-   VOID cxx_set_mem_funcs (ap, fp)
 *
 *      TEXT * (*ap)()  - pointer to allocation function
 *      VOID   (*fp)()  - pointer to free function
 *                                     
 *      Analog of util's set_mem_funcs(TEXT *(*ap)(WORD,WORD) , VOID (*fp)(char *));
 *      cxx_set_mem_funcs sets up (*ap)(LWORD, LWORD ).
 *      Sets up the memory allocation and free function to be
 *      used by all C++ and ANSI C modules.
 * 
 */

VOID cxx_set_mem_funcs (CALLOC_FCT_PTR ap, FREE_FCT_PTR fp )
    {
    calloc_ptr = ap;
    ltx_free_ptr = fp;
    }          
