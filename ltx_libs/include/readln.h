/*************************************************************
 *
 *      This source file is the property of LTX Corporation
 *              Copyright 1991, LTX Corporation, Westwood, MA
 *
 *************************************************************/
 
/*
 *  readln.h - function prototypes for file ../util/readln.c
 */
 
/*
 *  Revision History:
 *  
 *  09-12-91    FLB     Created to be ANSI compliant when ANSI is defined and
 *                          properly import functinos otherwise.
 */

#ifndef READLN_H 
#define READLN_H 

#include <stdio.h>

#include "include/ltx_std.h"

#ifdef _LTX_CXX
extern "C" 
    {
#endif


#ifdef _LTX_PROTOTYPES

extern    TEXT *readln 
    (
    TEXT    *sbuff, 
    COUNT   maxl, 
    FILE    *fp
    );

#else
        /* _LTX_PROTOTYPES not defined */

extern    TEXT *readln ();

#endif
 
#ifdef _LTX_CXX
    }
#endif

#endif

