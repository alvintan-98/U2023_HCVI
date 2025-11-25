/*************************************************************
 *
 *      This source file is the property of LTX Corporation
 *              Copyright 1990, LTX Corporation, Westwood, MA
 *
 *************************************************************/
 
/*
 *  os_revision.h - function prototypes for file ../util/os_revision.c
 */                                   
/*
 *  Revision History:
 *  
 *  09-12-91    FLB     Converted to be ANSI compliant when ANSI is defined and
 *                          properly import functinos otherwise.
 */
#ifndef OS_REVISION_H 
#define OS_REVISION_H 

#include "include/ltx_std.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES

extern    TBOOL pre_sr10 ( void );
extern    TEXT *lower_case_swing 
    (
    TEXT *str, 
    COUNT strlength
    );

#else
        /* _LTX_PROTOTYPES not defined */

extern    TBOOL pre_sr10 ();
extern    TEXT *lower_case_swing ();

#endif
 
#ifdef  _LTX_CXX
    }
#endif


#endif /* OS_REVISION_H */
