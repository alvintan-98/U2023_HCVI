/* 
 *  t_stmts_util.h  --  prototypes for t_stmts_util.c
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 *  94-Apr-20   alski   Put the fix back in.
 *  94-Apr-20   alski   Backed out last change temporarily (used #ifdef
 *                      LTX_FILL_AP_WRT_FIX).
 *  94-Apr-15	scott	Changed the definition for fill_ap_wrt to have the
 *			variable number of parameters be after "num"
 *  93-Jun-21   RTP     merge 4.4.1 into 4.5
 *  93-Mar-01   RTP     added arguments opcode and set_size to convert_list_to_set
 *  04-Nov-91   judd	ANSI Task Force
 */ 
 
#ifndef T_STMTS_UTIL_H 
#define T_STMTS_UTIL_H 
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/symbol.h"
#include "include/ltx2.h"
#include "include/lex.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif


E_LIST *get_elist (TDEF  typ);
E_LIST *get_elist_flg (TDEF  typ, WORD flags);
FP_LIST *fill_fp (LCOUNT  opcode, E_LIST  *elist);
E_TERM *fill_set_expr (WORD size, LWORD   value);
E_LIST *fill_set_elist (WORD    size, LWORD   value);
E_TERM *fill_int_expr (BASE_TYP typ, LCOUNT  val);
E_LIST *fill_int_elist (BASE_TYP    typ, LCOUNT  data);
E_LIST *fill_string_elist (TEXT *val);
E_LIST *fill_eterm_elist (E_TERM *e_term);
FP_LIST *fill_wd_fp (LCOUNT  opcode, WORD    data);
FP_LIST *fill_int_fp (LCOUNT  opcode, LWORD   data);
E_TERM *fill_flt_expr (BASE_TYP    typ, DOUBLE  val);
E_LIST *fill_flt_elist (BASE_TYP typ, DOUBLE  data);
FP_LIST *fill_flt_fp (LCOUNT  opcode, DOUBLE  data);
E_TERM *fill_bool_expr (BOOL    val);
E_TERM *fill_str_expr (const char  *val);
STMT *fill_ap_rd (STMT *s, WORD opcode, WORD len, LVAL *lval);
STMT *fill_ap_vd_wrt (STMT *s, COUNT num, ... );
STMT *fill_ap_wrt (STMT *s, COUNT num, ...);
STMT *filla_ap_wrt (STMT *s, COUNT num, FP_LIST *fp[]);
STMT *fillad_ap_wrt (STMT *s, COUNT   num, FP_LIST *fp[], E_LIST  *elp);
FP_LIST *get_dp_ch_fp (TDEF typ);
FP_LIST *get_ap_ch_fp (TDEF typ);
E_LIST *get_ap_alopt (void) ;
WORD get_dps_alopt (void) ;
E_LIST *get_tmu_alopt (void) ;
FP_LIST *get_dps_ch_fp (TDEF    typ);
E_LIST *get_sgpib_dev (void) ;
E_LIST *get_list (void) ;
E_LIST *get_ms_ptn_array (void) ;
E_LIST *get_thm_id (void) ;
E_LIST *get_wd_set_list (void);
E_LIST *get_wd_set (void);
BOOL stab (DEF_TAB *tab, int hi, TEXT *s, int size, LEX_VAL *val);
WORD rd_addr (WORD l_code, WORD w_code, WORD f_code, STMT *s);
VOID convert_list_to_set (FP_LIST *fp_chan_list_to_set, LCOUNT opcode, WORD set_size);


#ifdef  _LTX_CXX
    }
#endif

#endif /* T_STMTS_UTIL_H */
