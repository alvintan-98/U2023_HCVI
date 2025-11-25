/*******************************************************************************
 *             Copyright 1999, LTX Corporation, Westwood, MA
 *
 * Author: Jerry Rubino
 * token_search.h  --  
 * 
 *******************************************************************************
 */

#ifndef TOKEN_SEARCH_H
#define TOKEN_SEARCH_H
/*  Required for C++ V2.0  */
#include "include/ltx_std.h"

#ifdef  _LTX_CXX
    extern "C" {
#endif
    
/* Lookup table structure for keywords
 */
typedef struct {
    const char *name;
    COUNT   typ;
    } TOK_TAB;

/*
 * function prototypes for file token.c
 */

extern  COUNT tok_search    (TOK_TAB *tab, int hi,TEXT *s);


#ifdef  _LTX_CXX
    }
#endif

#endif  /* TOKEN_SEARCH_H */


