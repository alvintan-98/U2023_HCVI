/*************************************************************
 *
 *      This source file is the property of LTX Corporation
 *              Copyright 1990, LTX Corporation, Westwood, MA
 *
 *************************************************************/
 
/*
 *  reduce.h - function prototypes for file ../ltx2/reduce.cxx
 */

/*    REVISION HISTORY : most recent first 
 *   
 *    06-Nov-91 Wendy	ANSI task force 
 *      ??      ??      created
*/
#ifndef REDUCE_H 
#define REDUCE_H 

#include <util/ltx_trans_path.h>
#include "include/symbol.h"
#include "include/ltx2.h"


/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif


extern    BOOL    math_error_expected;
extern    COUNT   math_error_found;

 
/*
 *  prototype only in ANSI C and C++
 */
 
#ifdef _LTX_PROTOTYPES

extern     E_TERM    *reduce_expr(FAST E_TERM *p);
extern     VOID       reduce_int_term 
	(
	E_TERM *term, 
	LEX_VAL t, 
	LCOUNT val
	);
extern     VOID       reduce_real_term 
	(
	E_TERM *term, 
	LEX_VAL t, 
	DOUBLE val
	);
extern     VOID       reduce_vp_acc_term 
	(
	E_TERM *term, 
	TDEF typ
	);
extern     VOID       reduce_str_term 
	(
	E_TERM *term, 
	LEX_VAL t, 
	LSTR *val
	);
extern     VOID       reduce_set_term 
	(
	E_TERM *term, 
	LEX_VAL t, 
	T_SET *val
	);
extern     VOID       reduce_list_term 
	(
	E_TERM *term, 
	LEX_VAL t, 
	LIST *val
	);
extern     VOID       mult_identity (E_TERM *term);
extern     VOID       additive_identity (E_TERM *term);
extern     BOOL       const_term 
	(
	E_TERM *term, 
	LCOUNT val
	);
extern     LCOUNT     reduce_rel_op
	(
	LEX_VAL op, 
	DOUBLE l, 
	DOUBLE r
	);
extern     DOUBLE     reduce_op_float 
	(
	LEX_VAL op, 
	DOUBLE l, 
	DOUBLE r
	);
extern     BOOL       reduce_func 
	(
	E_TERM *term, 
	FUNC_DESCR *fdescr, 
	ARG_LIST *args
	);
extern     BOOL       const_arg (ARG_LIST *arg);
extern     BOOL       const_typ (LEX_VAL typ);

#else


extern     E_TERM    *reduce_expr();
extern     VOID       reduce_int_term ();
extern     VOID       reduce_real_term ();
extern     VOID       reduce_vp_acc_term ();
extern     VOID       reduce_str_term ();
extern     VOID       reduce_set_term ();
extern     VOID       reduce_list_term ();
extern     VOID       mult_identity ();
extern     VOID       additive_identity ();
extern     BOOL       const_term ();
extern     LCOUNT     reduce_rel_op();
extern     DOUBLE     reduce_op_float ();
extern     BOOL       reduce_func ();
extern     BOOL       const_arg ();
extern     BOOL       const_typ ();

#endif

#ifdef  _LTX_CXX
    }
#endif

#endif /* reduce_h */



