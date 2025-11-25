/*
 *   This source file is the property of LTX Corporation.
 *             Copyright 1985-1994, LTX Corporation
 *
 * align.hxx    - Basic include file for align.c
 *
 * Revision History:
 *
 *  04-10-02    phud        Enclosed function defs with extern "C" closure for
 *                          __cplusplus compiler.
 *  08-23-94    Ken         Added  alignAssignFloat
 *  08-15-94    jfs         Added  alignGetFLoat
 *  08-03-94    Ken         Added  alignGetInt & alignCopyStruct
 *  07-27-94    jfs         Replaced macros for functions in
 *                             align.cxx for debugging.
 *  07-27-94    Ken & jfs   Added align* macros  
 */        

#ifndef ALIGN_HXX
#define ALIGN_HXX

#include "ltx_std.h"

#ifdef _LTX_CXX
extern "C"
    {
#endif
    

    VOID   alignAssignLong   (VOID *where, LWORD what);

#ifdef  _LTX_CXX
    }
#endif

#endif /* ALIGN_HXX */
