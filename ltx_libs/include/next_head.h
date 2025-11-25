/*************************************************************
 *
 *      This source file is the property of LTX Corporation
 *              Copyright 1991, LTX Corporation, Westwood, MA
 *
 *************************************************************/
 
/*
 *  next_head.h - function prototypes for file ../util/next_head.c
 */
 
/*
 *  Revision History:
 *  
 *  09-12-91    FLB     Created to be ANSI compliant when ANSI is defined and
 *                          properly import functinos otherwise.
 */

#ifndef NEXT_HEAD_H
#define NEXT_HEAD_H

#include "include/head_util.h"

#ifdef _LTX_CXX
extern "C" {
#endif

#ifdef _LTX_PROTOTYPES

extern    HEAD_ID_TYPE next_head 
    (
    HEAD_SET_TYPE   in_set,
    HEAD_ID_TYPE    after_head
    );

#else
        /* _LTX_PROTOTYPES not defined */

extern    HEAD_ID_TYPE next_head ();

#endif
 
#ifdef _LTX_CXX
    }
#endif

#endif

