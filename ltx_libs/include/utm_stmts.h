/* 
 *  utm_stmts.h  --  prototypes for utm_stmts.c
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  04-Nov-91   judd	ANSI Task Force
 */ 
 
#ifndef UTM_STMTS_H 
#define UTM_STMTS_H 
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/ltx2.h"
#include "include/symbol.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES

extern FP_LIST *get_utm_src (void);
extern FP_LIST *get_utm_dst (void);
extern FP_LIST *get_utm_op2 (void);
extern FP_LIST *get_utm_op1 (void);
extern FP_LIST *get_utm_opt (void);
extern FP_LIST *get_utm_at_opt (void);
extern FP_LIST *get_utm_for_opt (void);
extern VOID utm_option_error (FP_LIST *fp_at, FP_LIST *fp_opt, FP_LIST *fp_for, BOOL for_bool,
const char *opt_txt);
extern VOID utm_set_stmts (STMT    *s);
extern VOID utm_math_stmts (STMT *s, FP_LIST *fp_dst);
extern VOID utm_clr_stmts (STMT *s);
extern VOID utm_read_stmts (STMT *s);
extern VOID utm_move_stmts (STMT    *s);
extern VOID utm_load_stmts (STMT    *s);
extern VOID utm_store_stmts (STMT    *s);
extern VOID utm_begin_stmts (STMT    *s);
extern VOID utm_discard_stmts (STMT    *s);
extern VOID utm_end_stmts (STMT    *s);
extern VOID utm_start_stmts (STMT    *s);
extern VOID utm_stop_stmts (STMT    *s);
extern VOID utm_init_stmts (STMT    *s);
extern VOID utm_dump_stmts (STMT    *s);
extern VOID utm_upgrd_stmts (STMT    *s);
extern VOID utm_dngrd_stmts (STMT    *s);
extern VOID utm_mask_stmts (STMT    *s);
extern VOID utm_unmask_stmts (STMT    *s);

#else

extern FP_LIST *get_utm_src ();
extern FP_LIST *get_utm_dst ();
extern FP_LIST *get_utm_op2 ();
extern FP_LIST *get_utm_op1 ();
extern FP_LIST *get_utm_opt ();
extern FP_LIST *get_utm_at_opt ();
extern FP_LIST *get_utm_for_opt ();
extern VOID utm_option_error ();
extern VOID utm_set_stmts ();
extern VOID utm_math_stmts ();
extern VOID utm_clr_stmts ();
extern VOID utm_read_stmts ();
extern VOID utm_move_stmts ();
extern VOID utm_load_stmts ();
extern VOID utm_store_stmts ();
extern VOID utm_begin_stmts ();
extern VOID utm_discard_stmts ();
extern VOID utm_end_stmts ();
extern VOID utm_start_stmts ();
extern VOID utm_stop_stmts ();
extern VOID utm_init_stmts ();
extern VOID utm_dump_stmts ();
extern VOID utm_upgrd_stmts ();
extern VOID utm_dngrd_stmts ();
extern VOID utm_mask_stmts ();
extern VOID utm_unmask_stmts ();

#endif

#ifdef  _LTX_CXX
    }
#endif

#endif /* UTM_STMTS_H */
