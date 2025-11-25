 
/*
 *  internal.h - function prototypes for file ../ltx2/internal.cxx
 *
 *************************************************************
 *
 *      This source file is the property of LTX Corporation
 *           Copyright 1990 - 1997, LTX Corporation, Westwood, MA
 *
 *************************************************************
 *
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 *
 *  97-10-20    jrm     Added parse_or_call() prototype.
 */

#ifndef INTERNAL_H 
#define INTERNAL_H 

/*  Required for C++ V2.0  */

#ifdef  _LTX_CXX
    extern "C" {
#endif

#include <util/ltx_trans_path.h>
#include "include/ftab.h"
                                    
extern   const char *internal_code[];
 
/*
 *  prototype only in ANSI C and C++
 */
 
#ifdef _LTX_PROTOTYPES
 
extern     VOID       parse_call (STMT *s);
extern     VOID       parse_or_call (STMT *s);
extern     VOID       parse_trap (STMT *s);
extern     VOID       parse_dummy_proc (STMT *s);
extern     IFF_DESCR *dummy_subr_descr (TEXT *name);
extern     LWORD      dummy_subr_names (TEXT *name);
extern     const char *dummy_subr_text (COUNT proc_num);
extern     const char *trap_text (COUNT trap);

#else
 
extern     VOID       parse_call ();
extern     VOID       parse_or_call ();
extern     VOID       parse_trap ();
extern     VOID       parse_dummy_proc ();
extern     IFF_DESCR *dummy_subr_descr ();
extern     LWORD      dummy_subr_names ();
extern     TEXT      *dummy_subr_text ();
extern     TEXT      *trap_text ();

#endif

#ifdef  _LTX_CXX
    }
#endif

#endif /* internal_h */
