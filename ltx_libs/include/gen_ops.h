/* 
 *  gen_ops.h  --  prototypes for gen_ops.c 
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  10-Nov-91   judd	ANSI Task Force
 *  31-Oct-91   JHP     Created 
 */ 
 
#ifndef GEN_OPS_H 
#define GEN_OPS_H 
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/symbol.h"
#include "include/lex.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

extern COUNT g_array_op (E_TERM *e);
extern COUNT g_list_op (E_TERM *e);
extern COUNT g_array_scalar_op (E_TERM *e);
extern BOOL is_array_scalar_op (E_TERM *e);
extern BOOL is_array_or_struct_op (E_TERM *e);
extern WORD get_set_bif (LEX_VAL oper, LWORD lsize, LWORD rsize, LWORD *psize);
extern COUNT get_sclr_to_arr_bif (BASE_TYP e_type);
extern WORD get_scalar_bif (LEX_VAL oper, BASE_TYP   l_type,BASE_TYP    r_type, LWORD   *psize);
extern WORD get_list_bif (LEX_VAL oper, LWORD *psize);
extern WORD get_array_scalar_bif (LEX_VAL oper, E_TERM  *left_e, E_TERM  *right_e, LWORD   *psize);
extern WORD get_array_bif (LEX_VAL oper, BASE_TYP op_type, LWORD   *psize);
extern COUNT g_set_op (E_TERM *e);
extern COUNT g_compute_stack(E_TERM  *expr, LWORD   *psize);
extern COUNT g_scalar_op (E_TERM *e);
extern BOOL is_set_op (E_TERM *e);
extern BOOL is_scalar_op (E_TERM *e);
extern BOOL is_list_op (E_TERM *e);

#ifdef  _LTX_CXX
    }
#endif

#endif /* gen_ops_h */
