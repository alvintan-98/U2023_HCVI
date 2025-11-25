/*************************************************************
 *
 *      This source file is the property of LTX Corporation
 *              Copyright 1991, LTX Corporation, Westwood, MA
 *
 *************************************************************/
 
/*
 *  pat_subs.hxx - some function prototypes for file ../ltx2/subs.cxx
 *                      which are needed for pattern compiler
 */

/*
 *  Revision History:
 *  02-18-94   Leo     Changed name from subs.hxx to pat_subs.hxx for clarity.
 *     ???     ???     Created
 */

/* Note: This file is a subset of subs.h file but it only includes the function
 *        prototypes that are needed for the pattern compiler, so that there is no
 *        need to include things like ltx2.h, lex.h, symbol.h, etc.
 */

#ifndef SUBS_HXX 
#define SUBS_HXX 

typedef WORD LEX_VAL; /* lexical token value */

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

 
/*
 *  prototype only in ANSI C and C++
 */
 
#ifdef _LTX_PROTOTYPES
 
extern     BOOL      found (LEX_VAL t);
extern     BOOL      found_id (const char *id);

#else
 
extern     BOOL      found ();
extern     BOOL      found_id ();
 
#endif

#ifdef  _LTX_CXX
    }
#endif
     
#endif /* subs_hxx */
