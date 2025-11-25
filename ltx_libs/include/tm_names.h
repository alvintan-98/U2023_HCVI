/*************************************************************
 *
 *      This source file is the property of LTX Corporation
 *              Copyright 1991, LTX Corporation, Westwood, MA
 *
 *************************************************************/
 
/*
 *  tm_names.h - function prototypes for file ../util/tm_names.blt.c
 */
 
/*
 *  Revision History:
 *  
 *  09-12-91    FLB     Created to be ANSI compliant when ANSI is defined and
 *                          properly import functions otherwise.
 */

#ifndef TM_NAMES_H 
#define TM_NAMES_H 

#include "include/token_search.h"

#ifdef _LTX_CXX
extern "C" {
#endif

extern    TOK_TAB  tm_names[];
extern    INT      tm_name_size;

#ifdef _LTX_CXX
    }
#endif

#endif


