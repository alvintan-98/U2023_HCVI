/*************************************************************
 *
 *      This source file is the property of LTX Corporation
 *              Copyright 1991, LTX Corporation, Westwood, MA
 *
 *************************************************************/
 
/*
 *  str_case.h - function prototypes for file ../util/str_case.c
 */
 
/*
 *  Revision History:
 *  
 *  09-12-91    FLB     Created to be ANSI compliant when ANSI is defined and
 *                          properly import functinos otherwise.
 */

#ifndef STR_CASE_H 
#define STR_CASE_H 

#include "include/ltx_std.h"

#ifdef _LTX_CXX
extern "C" {
#endif

#ifdef _LTX_PROTOTYPES

extern    TEXT *lower_case 
    (
    TEXT *str 
    );

#else
        /* _LTX_PROTOTYPES not defined */

extern    TEXT *lower_case ();

#endif
 
#ifdef _LTX_CXX
    }
#endif

#endif

