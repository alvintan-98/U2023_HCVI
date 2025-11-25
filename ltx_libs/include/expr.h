/* expr.h - include file for ltx2/expr.cxx
 *
 * This source file is the property of LTX Corporation
 * Copyright 1990, LTX Corporation, Westwood, MA
 *
 * REVISION HISTORY:
 *
 *  02-03-27	duan	Added p_extm_array for Open Platform
 */

#ifndef EXPR_H 
#define EXPR_H 

#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/symbol.h"
#include "include/ltx2.h"
#include "include/ftab.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

extern     VOID       bad_expr (WORD e_typ, WORD typ);
extern     LEX_VAL    stl_map (WORD st);
extern     E_TERM    *get_tmid (VOID);
extern     E_TERM    *get_expr (TDEF typ, WORD flags);
extern     E_TERM    *get_simple_expr (TDEF typ, WORD flags);
extern     E_TERM    *cast_expression (TDEF typ, E_TERM *p, WORD flags);
extern     E_TERM    *cast_expr_to_numeric (E_TERM *p, TDEF typ);
extern     WORD       type_width (BASE_TYP btyp);
extern     LEX_VAL    find_typecast_operator (BASE_TYP typ);
extern     SYMBOL    *find_typecast_bif (BASE_TYP typ);
extern     VOID       force_one_ty (E_TERM *p);
extern     VOID       mv_term(FAST E_TERM *src, FAST E_TERM *dest); 
extern     E_TERM    *p_set (COUNT pos);
extern     ARG_LIST  *p_range (ARG_LIST  *arg, BOOL set, LCOUNT *max_con, COUNT *arg_count ); 
extern     E_TERM    *p_list (COUNT pos, BOOL is_list_of_TMs = NO);
extern     E_TERM    *p_extm_array (COUNT pos);
extern     E_TERM    *p_object(SYMBOL *sym, TEXT *name, COUNT pos);
extern     E_TERM    *p_struct(SYMBOL *sym, TEXT *name, COUNT pos, BOOL is_lval);
extern     E_TERM    *fill_func_call (COUNT func_no, PARM *descr, BASE_TYP btyp, COUNT pos, COUNT nargs, E_TERM *arg1, ... );
extern     VOID      array_index (LVAL    *lval); 
extern     E_TERM    *tree( LEX_VAL ty, COUNT pos, E_TERM *l, E_TERM *r);
extern     E_TERM    *tree_typ (LEX_VAL ty, BASE_TYP    btyp, COUNT   pos, E_TERM  *l, E_TERM *r);
extern     E_TERM    *ty_check(E_TERM *p);
extern     VOID       check_typ (E_TERM *p, BASE_TYP etyp, BOOL arrays); 
extern     VOID       ty_force (E_TERM *l, E_TERM *r, BASE_TYP etyp, BOOL scalar, TDEF *typ); 
extern     DIM_LIST  *ty_merge_dims (DIM_LIST *l, DIM_LIST *r); 
extern     BOOL       check_dims (TDEF *ltyp, TDEF *rtyp, LWORD flags);
extern     VOID       check_base_size (TDEF typ1, TDEF typ2); 
extern     COUNT      get_fnum (FUNC_DESCR *fdescr, TDEF       rtyp, TDEF       *typ); 
extern     DIM_LIST  *calc_dim_size (DIM_LIST *dim, LCOUNT bsize);
extern     ARG_LIST  *reverse_args (ARG_LIST *args); 
extern     ARG_LIST  *fill_sym_arg (SYMBOL  *sym, TDEF    typ, E_TERM  *offset, E_TERM  *size); 
extern     E_TERM    *lval_to_expr (LVAL *lval);
extern     const char *get_type_name (TDEF typ);
 
#ifdef  _LTX_CXX
    }
#endif
     
#endif /* expr_h */
