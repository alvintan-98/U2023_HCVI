/*************************************************************
 *
 *      This source file is the property of LTX Corporation
 *              Copyright 1991, LTX Corporation, Westwood, MA
 *
 *************************************************************/
 
/*
 *  unit_tab.h - function prototypes for file ../util/unit_tab.blt.c
 */
 
/*
 *  Revision History:
 *  
 *  09-12-91    FLB     Created to be ANSI compliant when ANSI is defined and
 *                          properly import functions otherwise.
 */

#ifndef UNIT_TAB_H 
#define UNIT_TAB_H 

#include "include/token_search.h"
#include "include/units.h"

#ifdef _LTX_CXX
extern "C" {
#endif

extern    TOK_TAB unit_tok_tab[];
extern    INT nunits;
extern    UNIT_INFO unit_info_tab[];

#ifdef _LTX_CXX
    }
#endif

#endif


