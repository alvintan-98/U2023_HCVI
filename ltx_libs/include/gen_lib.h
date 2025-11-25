/*************************************************************
 *
 *      This source file is the property of LTX Corporation
 *              Copyright 1990, LTX Corporation, Westwood, MA
 *
 *************************************************************/

/*
 *  gen_lib.h - function prototype for file ../ltx2/gen_lib.c
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  31-Oct-91   JHP     Changed code parameter to g_adjust_offsets to be a 
 *                      word rather than a byte
 */
                   

#ifndef GEN_LIB_H 
#define GEN_LIB_H 

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

extern     VOID    add_to_off_list (SYMBOL *sym, LCOUNT location, LCOUNT index_val);
extern     VOID    free_off_list (OFF_LIST *off_list);
extern     WORD   *adjust_set_const (COUNT setlen, WORD *setptr, BOOL extend, COUNT newlen);
extern     VOID    g_add_lab (STMT *stmt, ARG num, ARG addr);
extern     VOID    g_add_lab_ref (STMT *pstmt, ARG num, LWORD addr, WORD opcode);
extern     VOID    g_adjust_labels (STMT *s, LCOUNT adjust);
extern     VOID    g_adjust_offset_list (OFF_LIST *list, LCOUNT adjust);
extern     VOID    g_adjust_offsets (OFF_LIST *list, WORD *code);
extern     BOOL    g_alloc_cb (STMT *s);
extern     COUNT   g_byte_size (BASE_TYP base_typ);
extern     COUNT   g_find_addr_mode (SYMCLASS );
extern     LCOUNT  g_find_offset (SYMBOL *sym);
extern     WORD    g_find_op_fam (LEX_VAL op);
extern     COUNT   g_find_operand_size (TDEF t_def);
extern     SYMBOL *g_get_local (STMT *s, TDEF t_def);
extern     COUNT   g_get_list_len (SYMBOL *sym);
extern     COUNT   g_get_set_len (SYMBOL *sym);
extern     COUNT   g_get_set_wd_size (SYMBOL *sym);
extern     SYMBOL *g_get_static (STMT *s, TDEF t_def);
extern     VOID    g_init (LCOUNT array_size);
extern     VOID    g_make_code_block (STMT *s);
extern     VOID    g_panic (const char *s);
extern     VOID    g_put_code (CODE_BLOCK *cb);
extern     COUNT   g_word_size (BASE_TYP base_typ);
extern     COUNT   g_stk_word_size (BASE_TYP base_typ);
extern     WORD    g_swap_size(BASE_TYP base_typ);       
extern     TEXT    *indent_text (COUNT indent);
extern     BOOL    is_const (WORD e_type);
extern     BOOL    is_conf_slice (E_TERM *e);
 
#ifdef  _LTX_CXX
    }
#endif

#endif /* gen_lib_h */
