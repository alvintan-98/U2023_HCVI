/* 
 *  ltx2_debug.h  --  prototypes for ltx2/debug.h 
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  11-May-94	bsa	Since we are depending on symbol.h, I included it.
 *  31-Oct-91   JHP     Created 
 */ 
 
#ifndef LTX2_DEBUG_H 
#define LTX2_DEBUG_H 

#include <util/ltx_trans_path.h>
#include "include/symbol.h"
#include "include/editor.h"
 
// tab macro: Declares variable "tab__cnt" (chosen to avoid name conflicts).
#define  tab(indent) \
    for (INT tab__cnt = 0; tab__cnt < (indent); ++tab__cnt) debug_pf(" ");

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

extern TEXT   *d_find_name (LEX_VAL tok, DEF_TAB *tab, COUNT size);
extern const char *d_find_op(LEX_VAL op);
extern TEXT   *d_find_pinfo_flags (WORD flags);
extern const char *d_find_s_name(SYMBOL *p);
extern const char *d_find_simple_type(BASE_TYP ty);
extern TEXT   *d_find_stmt_flags (WORD flags);
extern const char *d_find_sym_class(SYMCLASS sym_class);
extern TEXT   *d_find_sym_flags (SYMFLAGS flags);
extern TEXT   *d_find_type (BASE_TYP ty);
extern const char *d_find_types(TDEF typ);

extern const char *d_pinfo_name(PROC_INFO *pinfo);
extern const char *d_sym_descr(SYMBOL *sym);

extern VOID   d_print_arg_list (ARG_LIST *args, INT indent = 4);
extern VOID   d_print_code_block (CODE_BLOCK *pcb);
extern VOID   d_print_decl (DECL_VAL *decl);
extern VOID   d_print_decl_list (DECL_LIST *id_decl, BOOL service_args = NO, 
                                 INT indent = 4);
extern VOID   d_print_edbuff_stmt_code(EDBUFF *ebuff);
extern VOID   d_print_eterm (E_TERM *p, INT indent = 4);
extern VOID   d_print_id_list (ID_LIST *id);
extern VOID   d_print_internal_sym_di (SYM_LIST *sl);
extern VOID   d_print_labels (CODE_BLOCK *pcb);
extern VOID   d_print_list (LIST *list);
extern VOID   d_print_lval (LVAL *p, INT indent = 4);
extern VOID   d_print_name (SYMBOL *p);
extern VOID   d_print_parms (SYM_LIST *s);
extern VOID   d_print_set (T_SET *set);
extern VOID   d_print_sht_sq (STMT *s_q);
extern LCOUNT d_print_sht_stmt (STMT *s, LCOUNT  pc);
extern VOID   d_print_stmt (STMT *p);
extern VOID   d_print_stmt_list (STMT_LIST *sl);
extern VOID   d_print_stmt_q (STMT *q, BOOL  internal);
extern VOID   d_print_stmt_symbols (STMT *p);
extern VOID   d_print_stmt_txt (STMT *p);
extern VOID   d_print_single_stmt(const char *header, STMT *s, BOOL print_null = NO);
extern VOID   d_print_stmts(STMT *s);
extern VOID   d_print_sym_list (SYM_LIST *sl, INT indent = 4);
extern VOID   d_print_symbol (SYMBOL *p, INT indent = 4);
extern VOID   d_print_tree (E_TERM *p, INT indent = 4);
extern VOID   d_print_typ (TDEF typ, INT indent = 4);
 
#ifdef  _LTX_CXX
    }
#endif

#endif /* ltx2_debug_h */
