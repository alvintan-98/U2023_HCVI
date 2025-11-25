/*************************************************************
 *
 *      This source file is the property of LTX Corporation
 *              Copyright 1990, LTX Corporation, Westwood, MA
 *
 *************************************************************/
 
/*
 *  loops.h - function prototypes for file ../ltx2/loops.cxx
 */                                 

/*  
 *         REVISION HISTORY : most recent first 
 * 
 *    11/06/91  Wendy       ANSI task force
 *    ???        ??         created
*/

#ifndef LOOPS_H 
#define LOOPS_H 

#include <util/ltx_trans_path.h>
#include "include/symbol.h"


/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif


 
/*
 *  prototype only in ANSI C and C++
 */
 
#ifdef _LTX_PROTOTYPES
 
extern  VOID       p_for (STMT *s);
extern  VOID       p_while (STMT *s);
extern  COUNT      use_jmp (STMT *s);
extern  COUNT      use_jmp_error (STMT *s);
extern  STMT_LIST **find_jmp_list 
	(
	STMT *s, 
	BOOL *loop
	);
 
#else
 
extern  VOID       p_for ();
extern  VOID       p_while ();
extern  COUNT      use_jmp ();
extern  COUNT      use_jmp_error ();
extern  STMT_LIST **find_jmp_list ();
 
#endif

#ifdef  _LTX_CXX
    }
#endif

#endif  /* loops_h */

