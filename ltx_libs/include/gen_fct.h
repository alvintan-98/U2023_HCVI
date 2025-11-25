/* 
 *  gen_fct.h  --  prototypes for gen_fct.c 
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  31-Oct-91   JHP     Created 
 */ 
 
#ifndef GEN_FCT_H 
#define GEN_FCT_H 
 
/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

extern COUNT g_bif (E_TERM *e);
extern STMT *g_bif_proc (STMT *s, LWORD code_size);
extern COUNT g_discard_ret_val (TDEF typ);
extern COUNT g_gen_bif (WORD func_no);
extern COUNT g_service_func_call (E_TERM *e);
extern STMT *g_service_proc_call (STMT *s, LWORD code_size);
extern COUNT g_user_or_service_func_call (E_TERM *e);
extern STMT *g_user_queue_proc_call (STMT *s, LWORD code_size);
extern STMT *g_user_or_service_proc_call (STMT *s, LWORD code_size);
extern STMT *g_user_proc_body (STMT *s, LWORD code_size);
extern STMT *g_user_proc_def (STMT *s, LWORD code_size);
extern STMT *g_user_proc_end (STMT *s, LWORD code_size);
extern STMT *g_user_return (STMT *s, LWORD code_size);

extern INT push_dim_size (E_TERM *expr, INT dim);
extern INT push_conf_bound (LVAL *lval, INT dim_num);
extern LVAL *find_arr_lval (E_TERM *expr);
extern INT calc_conf_descr (E_TERM *expr, SYMBOL *parm, SYMBOL *size);
extern INT push_conf_descr (LVAL *lval, SYMBOL *parm, BOOL queue);

#ifdef  _LTX_CXX
    }
#endif

#endif /* gen_fct_h */
