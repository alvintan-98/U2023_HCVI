/*  gen_instr.h  --  prototypes for gen_instr.c 
 * 
 *  Revision History: 
 *  31-Oct-91   JHP     Created 
 */ 
 
#ifndef GEN_INSTR_H 
#define GEN_INSTR_H 
#include "include/symbol_defs.h"

#define OPCODE_SIZE   4     /* all opcodes are now 4 bytes */

extern COUNT   g_make_bif_expr (COUNT   bif_no, E_TERM  *e1, E_TERM  *e2);
extern COUNT   g_make_bif_call (COUNT  func_no);
extern COUNT   g_make_branch (LWORD   type, LWORD   offset);
extern COUNT   g_make_branch_in_stmt (STMT *pstmt, ARG lab_num, LWORD addr, LWORD type);
extern COUNT   g_make_chk_indx (LCOUNT  max_ind);
extern COUNT   g_make_clr (LCOUNT n);
extern COUNT   g_make_cpy (SYMBOL *sym, LCOUNT n);
extern COUNT   g_make_cpy_ind (SYMBOL *sym, LCOUNT n);
extern COUNT   g_make_inc (SYMBOL  *sym);
extern COUNT   g_make_inc_ind (SYMBOL  *sym);
extern COUNT   g_make_dec (SYMBOL  *sym);
extern COUNT   g_make_dec_ind (SYMBOL  *sym);
extern COUNT   g_make_mathbool_op (LWORD   type, TDEF    t_def);
extern COUNT   g_make_nop (LCOUNT count);
extern COUNT   g_make_pop (SYMBOL *sym, LCOUNT index_val, LCOUNT n);
extern COUNT   g_make_pop_ind (SYMBOL *sym, LCOUNT index_val, LCOUNT n);
extern COUNT   g_make_ppx (SYMBOL *sym, LCOUNT index_val, LCOUNT n, BOOL use_swap_op = NO);
extern COUNT   g_make_ppx_ind (SYMBOL *sym, LCOUNT index_val, LCOUNT n, BOOL use_swap_op = NO);
extern COUNT   g_make_pea (SYMBOL *sym, LCOUNT index_val);
extern COUNT   g_make_psh_imm (LCOUNT n, void *data, BASE_TYP type);
extern COUNT   g_make_psh_imm_zeroes (LCOUNT n);
extern COUNT   g_make_psh (SYMBOL *sym, LCOUNT index_val, LCOUNT n);
extern COUNT   g_make_psh_ind (SYMBOL *sym, LCOUNT index_val, LCOUNT n);
extern COUNT   g_make_psx (SYMBOL *sym, LCOUNT index_val, LCOUNT n);
extern COUNT   g_make_psx_ind (SYMBOL *sym, LCOUNT index_val, LCOUNT n);
extern COUNT   g_make_pop_into_ap (SYMBOL  *sym, LCOUNT  index_val, COUNT n, BOOL use_swap_op = NO);
extern COUNT   g_make_ret_func (TDEF    typ);
extern COUNT   g_make_ret_proc (VOID);
extern COUNT   g_make_tmethod_arg_push (LCOUNT offset, LCOUNT n);
extern COUNT   g_make_trap (LWORD   type);
extern COUNT   g_make_user_call (PROC *proc, LCOUNT loc, LWORD psize);
extern INT     g_make_dim_size (SYMBOL *sym);
extern INT     g_make_push_tos(VOID); 
extern INT     g_make_save_tos (SYMBOL *sym);
extern INT     g_make_chk_size (LCOUNT size);
extern INT     g_make_n_elem(VOID); 
extern INT     g_make_conf_offset (INT num_dims, SYMBOL *sym);
extern INT     g_make_conf_size (INT dim_num, SYMBOL *sym);
extern INT     g_make_cstruct_offset(SYMBOL *sym, INT num_dims);
extern INT     g_make_cfield_offset(SYMBOL *sym, INT num_dims, INT field_no, INT tm_type);
extern const char    *instr_type_text (LWORD type);
extern COUNT   g_index_addr_data (SYMBOL *sym);
extern COUNT   g_index_addr_mode (SYMBOL *sym, LCOUNT n);
extern COUNT   g_index_data_type (TDEF    t_def);
extern LWORD   g_make_instr (LWORD type, WORD *addr, INT max_index, SYMBOL *sym, COUNT n, TDEF t_def);
extern COUNT   g_put_sym_offset (SYMBOL  *sym, LCOUNT  index_val);
extern COUNT   g_put_n (COUNT   n);
extern COUNT   g_put_lword (LWORD val);
extern COUNT   g_put_operands (COUNT  n, void  *oplist);
extern COUNT   g_put_opcode (LWORD    opcode);
extern COUNT   g_make_str_op (LWORD   type);
extern COUNT   g_put_offset (LWORD   offset);
extern COUNT   g_make_proc_que(VOID);
extern COUNT   g_make_exec_que(BOOL immed);
extern COUNT   g_make_que_imm (LCOUNT  n, void *data, BASE_TYP type);
extern COUNT   g_make_que_s_arg(COUNT wsize);
extern COUNT   g_make_que_ms_s_arg(COUNT wsize);
extern COUNT   g_make_que_si_arg(COUNT wsize);
extern COUNT   g_make_que_conf_s_arg(COUNT wsize);
extern COUNT   g_make_que_ms_conf_s_arg(COUNT wsize);
extern COUNT   g_queue_simple (SYMBOL *sym, BOOL index_on_stack, LCOUNT index_val, LCOUNT wd_size);
extern COUNT   g_make_que (SYMBOL  *sym, LCOUNT  index_val, LCOUNT n);
extern COUNT   g_make_que_ind (SYMBOL *sym, LCOUNT index_val, LCOUNT n);
extern COUNT   g_queue_simple (SYMBOL *sym, BOOL index_on_stack, LCOUNT index_val, LCOUNT wd_size);
extern COUNT   g_queue_simple_ref (SYMBOL  *sym, BOOL    index_on_stack, LCOUNT  index_val);
extern COUNT   g_queue_sym_ref (SYMBOL  *sym, BOOL    index_on_stack, LCOUNT  index_val);
extern COUNT   g_make_que_copy_op (LWORD opcode, LWORD *len);

#endif /* GEN_INSTR_H */
