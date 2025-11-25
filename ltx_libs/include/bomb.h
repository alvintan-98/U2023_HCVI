/*************************************************************
 *
 *      This source file is the property of LTX Corporation
 *              Copyright 1991, LTX Corporation, Westwood, MA
 *
 *************************************************************/
 
/*
 *  bomb.h - function prototypes for file ../util/bomb.c
 */
 
/*
 *  Revision History:
 *  
 *  09-12-91    FLB     Created to be ANSI compliant when ANSI is defined and
 *                          properly import functinos otherwise.
 */

#ifndef BOMB_H
#define BOMB_H

#include "ltx_std.h"

#ifdef _LTX_CXX
extern "C" {
#endif

#ifdef _LTX_PROTOTYPES

extern    VOID bomb ( void );
extern    VOID bomb_tb ( void );

#else
        /* _LTX_PROTOTYPES not defined */

extern    VOID bomb ();
#ifndef TCOS
extern    VOID bomb_tb ();
#endif

#endif
 
#ifdef _LTX_CXX
    }
#endif

#endif

