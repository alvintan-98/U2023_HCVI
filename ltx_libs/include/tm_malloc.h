/*  tm_malloc.h    Standard header for LTX Corporation   
 *  
 *  CONFIDENTIAL and PROPRIETARY INFORMATION
 *  OF LTX CORPORATION, LTX PARK, WESTWOOD MA. 02090
 *
 *  Revision History:
 *
 */
#ifndef TM_MALLOC_H
#define TM_MALLOC_H

#ifdef VXWORKS
typedef struct
    {
    NODE lnode;
    VOID *malloc_ptr;
    } TM_MALLOC_ENTRY;

#ifdef _LTX_CXX
extern "C" 
    {
#endif

        /* Place prototypes objects here */
extern LIST *pBoot;
extern LIST *pDyn;
extern BOOL tm_release_mem(LIST *pList);
    
#ifdef _LTX_CXX
    }
#endif

#endif	/* VXWORKS */
#endif	/* TM_MALLOC_H */

