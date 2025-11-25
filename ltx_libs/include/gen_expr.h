/*************************************************************
 *
 *      This source file is the property of LTX Corporation
 *              Copyright 1990, LTX Corporation, Westwood, MA
 *
 *************************************************************/
 
/*
 *  gen_expr.h - function prototypes for file ../ltx2/gen_expr.c
 */              

#ifndef GEN_EXPR_H 
#define GEN_EXPR_H 

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

extern    BOOL   chk_index;
 
extern    COUNT   g_tree (E_TERM *e);
extern    COUNT   g_make_copy (SYMBOL *sym);
extern    COUNT   g_make_inc_dec (LWORD type, SYMBOL *sym, TDEF t_def);
extern    COUNT   g_pop_array (LVAL *lval, E_TERM *expr);
extern    COUNT   g_pop_list (SYMBOL *sym, BOOL index_on_stack, LCOUNT index_val);
extern    COUNT   g_pop_set (SYMBOL *sym, BOOL index_on_stack, LCOUNT index_val);
extern    COUNT   g_pop_set_into_ap (SYMBOL *sym, BOOL index_on_stack, LCOUNT index_val, BOOL swap_set);
extern    COUNT   g_pop_simple (SYMBOL *sym, BOOL index_on_stack, LCOUNT index_val, LCOUNT word_size);
extern    COUNT   g_pop_simple_into_ap (SYMBOL *sym, BOOL index_on_stack, LCOUNT index_val, LCOUNT word_size, BOOL use_swap_op);
extern    COUNT   g_pop_simple_into_array (LVAL *lval);
extern    COUNT   g_pop_string (SYMBOL *sym, BOOL index_on_stack, LCOUNT index_val);
extern    COUNT   g_pop_struct (LVAL *lval, BOOL index_on_stack, LCOUNT index_val);
extern    COUNT   g_push_array (LVAL *lval, BOOL index_on_stack, LCOUNT index_val);
extern    COUNT   g_push_array_ref (LVAL *lval, SYMBOL *parm, BOOL index_on_stack, LCOUNT index_val, BOOL in_queue);
extern    COUNT   g_push_constant (LEX_VAL e_type, VAL value, TDEF tdef);
extern    COUNT   g_push_dummy (TDEF typ, STMT *s);
extern    COUNT   g_push_list (SYMBOL *sym, BOOL index_on_stack, LCOUNT index_val);
extern    COUNT   g_push_list_ref (SYMBOL *sym, BOOL index_on_stack, LCOUNT index_val);
extern    COUNT   g_push_set (SYMBOL *sym, BOOL index_on_stack, LCOUNT index_val);
extern    COUNT   g_push_set_ref (SYMBOL *sym, BOOL index_on_stack, LCOUNT index_val);
extern    COUNT   g_push_simple (SYMBOL *sym, BOOL index_on_stack, LCOUNT index_val, LCOUNT word_size);
extern    COUNT   g_push_simple_ref (SYMBOL *sym, BOOL index_on_stack, LCOUNT index_val);
extern    COUNT   g_push_string (SYMBOL *sym, BOOL index_on_stack, LCOUNT index_val);
extern    COUNT   g_push_string_ref (SYMBOL *sym, BOOL index_on_stack, LCOUNT index_val);
extern    COUNT   g_push_struct (LVAL *lval, BOOL index_on_stack, LCOUNT index_val);
extern    COUNT   g_push_struct_descr (LVAL *lval);
extern    COUNT   g_push_sym_ref (SYMBOL *sym, BOOL index_on_stack, LCOUNT index_val);

extern    INT     adj_simple_size (LVAL *lval);
extern    INT     calc_dim_num (LVAL *lval);
extern    INT     push_arr_size (LVAL *lval, BOOL in_queue);
extern    INT     push_array_index (LVAL *lval, BOOL *index_on_stack, LCOUNT *index_val);
extern    INT     push_n_arr_elems (LVAL *lval);

#ifdef  _LTX_CXX
    }
#endif
     
#endif /* gen_expr_h */
