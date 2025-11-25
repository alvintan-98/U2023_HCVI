/*
 * Trans_Expr.h - Unison trans_expr types
 *
 *  Revision History:
 *
 *      08-08-20    ken     Created
 */
                                             
#ifndef TRANS_EXPR_H
#define TRANS_EXPR_H

#include <util/ltx_trans_path.h>
#include "include/cmanag.h" 
#include "include/sock_ipc.hxx" 
#include "include/ltx_std.h"  

extern char *xlt_constant_list (LIST list);
extern char *xlt_constant (LEX_VAL e_type, VAL  value, TDEF    tdef);
extern char *xlt_tree (E_TERM  *e);
extern char *xlt_queue_proc_args (ARG_LIST *args, const char* ms_index);
extern char *translate_single_arg (ARG_LIST *args);
extern char *translate_bif_args (ARG_LIST *args);
extern char **translate_bif_args_array (ARG_LIST *args);
extern char *translate_set (LVAL    *lval);
extern char *translate_list (LVAL    *lval);
extern char *translate_string (LVAL    *lval);
extern char *translate_array (LVAL    *lval);
extern char *translate_struct (LVAL    *lval);
extern char *translate_index (E_TERM   *index_expr, TDEF typ);
extern int   xlt_op_type (LEX_VAL op);
extern const char *xlt_op_fam (LEX_VAL op);
extern char *xlt_format_str(int len, char* sptr );
    
#endif
