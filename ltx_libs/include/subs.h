/*
 *  subs.h - function prototypes for file ../ltx2/subs.cxx
 *
 *      This source file is the property of LTX Corporation
 *         Copyright 1990, LTX Corporation, Westwood, MA
 *
 *  Revision History:
 *  07-Nov-91   Wendy	ANSI task force
 *   ???         ??	    Created 
 */

#ifndef SUBS_H 
#define SUBS_H 
 
#include <util/ltx_trans_path.h>
#include "include/ltx2.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX

extern LCOUNT num_dims (const TDEF &tdef);
extern VOID need_lval(TDEF *typ, LVAL *lval,
                                         WORD flags = DEFAULT_TC);
extern "C" {
#endif
 
extern   BOOL      need (LEX_VAL t);
extern   BOOL      need_id(const char *id);

extern   VOID      get_lval 
	(
	TDEF *typ, 
	LVAL *lval, 
	WORD flags
	);
extern   VOID      expr_to_lval 
	(
	E_TERM *expr, 
	LVAL *lval
	);
extern   BOOL      lval_expr (E_TERM *expr);
extern   E_TERM   *need_constant_expr 
	(
	TDEF typ, 
	WORD flags
	);
extern   BOOL      found (LEX_VAL t);
extern   LEX_VAL   next_tok (VOID);
extern   LEX_VAL   next_tok_id (TEXT *id);
extern   BOOL      found_id(const char *id);
extern   BOOL      found_id_bak(const char *id);
extern   VOID      warning 
	(
	TEXT *s, 
	SYMBOL *p
	);
extern   COUNT     setup_error_info
	(
	COUNT error_no, 
	COUNT pos, 
	...
	);
extern   LCOUNT    b_size_lval (LVAL *lv);
extern   LCOUNT    b_size_sym (SYMBOL *sym);
extern   LCOUNT    b_size_expr (E_TERM *e);
extern   LCOUNT    d_size_lval (LVAL *lv);
extern   LCOUNT    d_size_expr (E_TERM *e);
extern   LCOUNT    num_elements (DIM_LIST *dim);
extern   INT       get_decl_size (SYMBOL *sym);
extern   ARG_LIST *get_const_arg
        (
        BASE_TYP base_typ, 
        VALS *value
        );
extern   ARG_LIST *get_expr_arg 
	(
	TDEF typ, 
	WORD flags = DEFAULT_TC
	);
extern   ARG_LIST *get_lval_arg (TDEF typ);
extern   ARG_LIST *getf_lval_arg 
	(
	TDEF typ, 
	WORD flags
	);
extern   ARG_LIST *fill_expr_arg (E_TERM *term);
extern   ARG_LIST *fill_lval_arg (LVAL *lval);
extern   VOID      fill_proc_call 
	(
	STMT *s, 
	INT bif, 
	TDEF rtyp, 
	ARG_LIST *args
	);
extern   BOOL      typ_eq 
	(
	TDEF typ1, 
	TDEF typ2
	);
extern   BOOL      typ_compat 
	(
	TDEF typ1, 
	TDEF typ2
	);
extern   COUNT     next_pos (VOID);
extern   TDEF      cpy_typ (TDEF typ);
extern   BASE_TYP  type_of_list (BASE_TYP typ);
extern   const char *err_msg(COUNT err);
extern   BOOL      inset
	(
	FAST LEX_VAL t, 
	FAST LEX_VAL *set
	); 

#ifdef  _LTX_CXX
    }
#endif
     
#endif /* subs_h */
