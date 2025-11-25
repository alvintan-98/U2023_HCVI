/*      Copyright 1988, LTX Corporation, Westwood, MA  
 *******************************************************************************
 */

/*******************************************************************************
 *  tsc_subs.h  --  prototypes for tsc_subs.c
 *
 *  REVISION HISTORY: 
 *
 *  10-Dec-92   JEC     Added E_LIST *tsc_fill_expr_el(E_TERM *expr)
 *  04-Nov-91	judd	ANSI Task Force (created from tsc.h).
 *  01-Nov-91   JHP     Changed externs with no parameters to use (VOID)
 *  28-Apr-91   Izzy    Added IMPORTs for bool_set_list_typ and bool_set_typ.
 *  09-05-90    FLB     Added IMPORTs for set_int_typ, set_list_typ,
 *                          fill_fp, fill_wd_fp, fill_int_fp, fill_flt_fp,
 *                          fill_int_expr, fill_flt_expr, fill_bool_expr, fill_str_expr,
 *                          fill_ap_rd, fill_ap_wrt, filla_ap_wrt, fillad_ap_wrt,
 *                          fill_int_elist, fill_flt_elist,
 *                          get_elist, get_list, get_wd_set_list, and get_wd_set
 *                          since they were missing.
 *  14-Dec-89   ALEX    Imported TDEFs "bwlifd_arr_typ", "bool_arr_anydim_typ",
 *                      "wd_flt_array_typ" and routines "tsc_append_al()",
 *                      "tsc_parse_pattern_list()".
 *  01-Nov-89   ALEX    Imported "all_num_array_typ" TDEF.
 *  24-Oct-89   ALEX    Imported "lword_typ" TDEF.
 *  20-Oct-89   ALEX    Changed "flt_ar1x2_typ" and "flt_ar1x3_typ" TDEFs to
 *                      "flt_arr2_typ" and "flt_arr3_typ" respectively.
 *  16-Oct-89   ALEX    Added "wd_bool_typ" TDEF.
 *  26-Sep-89   ALEX    Added "flt_ar1x2_typ" and "flt_ar1x3_typ".
 *  06-Aug-89   ALEX    Added "wd_lwd_array_typ", "short_typ", "d_find_type()",
 *                      "next_tok()" and "next_tok_id()".
 *  09-Feb-89   DAW     Added import of int_typ.
 *  28-Dec-88   DAW     Added import of tsc_eval_on_off_to_bool ().
 *  16-Nov-88   DAW     Created file, formerly tsc_subs.h.
 *
 *  Depends on:     ltx2.h
 *                  lex.h
 *                  symbol.h
 *******************************************************************************
 */

#ifndef TSC_SUBS_H 
#define TSC_SUBS_H 
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/symbol.h"
#include "include/ltx2.h"
#include "include/lex.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

/*
 *  Structure for option error handling.
 */

typedef struct
    {
    BOOL    found;
    TEXT    err_txt[256];
    }
    TSC_OPT;

VOID tsc_link_al (ARG_LIST *&head, int count, ...);
VOID tsc_append_al (ARG_LIST  **al_head, ARG_LIST   *al);
VOID tsc_append_el (E_LIST  **el_head, E_LIST  *el);
VOID tsc_append_fp (FP_LIST **fp_head, FP_LIST *fp);
VOID tsc_build_and_append_fp (FP_LIST **fp_head, LCOUNT  opcode, E_LIST  *el);
VOID tsc_build_and_append_fp_fast (FP_LIST **fp_head, LCOUNT  opcode, BASE_TYP type, LCOUNT  data);
STMT *tsc_build_and_append_new_stmt ( STMT *s, WORD tmid );
VOID tsc_build_and_append_read_ap (STMT *s_head, WORD opcode, LVAL *lval);
FP_LIST *tsc_build_fp (LCOUNT  opcode, E_LIST  *el);
FP_LIST *tsc_build_fp_fast (LCOUNT opcode, BASE_TYP type, LCOUNT data);
ARG_LIST *tsc_push_all_lval_array_dims(ARG_LIST *arg, DIM_LIST *dim, LWORD *count);
VOID tsc_build_read_ap (STMT *s, WORD opcode, LVAL *lval);
VOID tsc_build_write_ap (STMT *s, E_LIST  *el_block, FP_LIST *fp, ...);
VOID tsc_check_opt_errs (TSC_OPT  *opt, ...);
VOID tsc_fill_and_append_flt_el (E_LIST  **el_head, BASE_TYP typ, DOUBLE  data);
VOID tsc_fill_and_append_int_el (E_LIST  **el_head, BASE_TYP typ, LCOUNT  data);
E_LIST *tsc_fill_flt_el (BASE_TYP typ, DOUBLE  data);
E_LIST *tsc_fill_int_el (BASE_TYP typ, LCOUNT  data);
E_TERM *tsc_fill_flt_expr (BASE_TYP typ, DOUBLE  data);
E_TERM *tsc_fill_int_expr (BASE_TYP typ, LCOUNT  val);
VOID tsc_get_and_append_el (E_LIST  **el_head, TDEF typ, WORD flags);
E_LIST *tsc_get_el (TDEF typ, WORD flags);
E_LIST *tsc_fill_expr_el(E_TERM *expr);
E_LIST *tsc_get_int_cast_to_lword (void);
VOID tsc_need_ck_opt_errs(LEX_VAL t, const char *id, TSC_OPT *opt, ...);
VOID tsc_need_id_ck_opt_errs (const char *id, TSC_OPT *opt, ...);
FP_LIST *tsc_parse_at_event (LCOUNT opcode, TSC_OPT *at_opt);
FP_LIST *tsc_parse_bank_option (WORD    opcode);
FP_LIST *tsc_parse_ch_expr (TDEF typ, WORD set_size, LCOUNT w_op,
                            LCOUNT s_op, LCOUNT l_op, LCOUNT l_vd_op);
FP_LIST *tsc_parse_ch_pin_expr (TDEF typ, WORD set_size, LCOUNT w_op,
                                LCOUNT s_op, LCOUNT l_op, LCOUNT l_vd_op,
                                LCOUNT p_op, LCOUNT pl_op, LCOUNT pl_vd_op);
FP_LIST *tsc_make_ch_expr (E_LIST *el, WORD set_size, LCOUNT w_op,
                           LCOUNT s_op, LCOUNT l_op, LCOUNT l_vd_op);
FP_LIST *tsc_make_ch_pin_expr (E_LIST *el, WORD set_size, LCOUNT w_op,
                           LCOUNT s_op, LCOUNT l_op, LCOUNT l_vd_op,
                           LCOUNT p_op, LCOUNT pl_op, LCOUNT pl_vd_op);
ARG_LIST    *tsc_get_pattern_list (ARG_LIST *igen);
ARG_LIST    *tsc_parse_pattern_list (void);

#ifdef  _LTX_CXX
    }
#endif

#endif /* TSC_SUBS_H */
