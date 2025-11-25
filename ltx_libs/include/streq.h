/*************************************************************
 *
 *      This source file is the property of LTX Corporation
 *              Copyright 1991, LTX Corporation, Westwood, MA
 *
 *************************************************************/
 
/*
 *  streq.h - function prototypes for file ../util/streq.c
 */
 
/*
 *  Revision History:
 *  
 *  10-15-91    FLB     Added TCOS-ANSI conditionals to allow Whitesmith's to build.
 *  09-12-91    FLB     Created to be ANSI compliant when ANSI is defined and
 *                          properly import functinos otherwise.
 */

#ifndef STREQ_H
#define STREQ_H

#include "include/ltx_std.h"

#include <string.h>
#define streq(s1,s2)    ((strcmp(s1,s2) == 0) ? YES : NO)


#ifdef _LTX_CXX
extern "C" {
#endif

#ifdef _LTX_PROTOTYPES

#ifdef OBSOLETE_4_4
extern    BOOL streq 
    (
    const TEXT *str1,
    const TEXT *str2
    );
#endif
extern    BOOL streq_nc 
    (
    const TEXT *str1,
    const TEXT *str2
    );
extern    BOOL streq_nc_n 
    (
    const TEXT *str1,
    const TEXT *str2,
    LWORD numch
    );

#else
        /* _LTX_PROTOTYPES not defined */

#ifdef TCOS
extern    BOOL streq ();
#endif
extern    BOOL streq_nc   ();
extern    BOOL streq_nc_n ();

#endif
 
#ifdef _LTX_CXX
    }
#endif

#endif


