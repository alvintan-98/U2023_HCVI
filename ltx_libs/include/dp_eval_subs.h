/* 
 *  dp_eval_subs.h  --  prototypes for dp_eval_subs.c
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  04-Nov-91   judd	ANSI Task Force
 */ 
 
#ifndef DP_EVAL_SUBS_H 
#define DP_EVAL_SUBS_H 
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/tsc_subs.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES

extern E_LIST *dp_eval_clk_args (void);
extern E_LIST *dp_eval_cmp_a_b (WORD btype);
extern E_LIST *dp_eval_cmp_definition (WORD which_ppf);
extern E_LIST *dp_eval_cmp_fmt (void);
extern E_LIST *dp_eval_cmp_mode (WORD which_ppf);
extern E_LIST *dp_eval_control_opt (void);
extern E_LIST *dp_eval_drv_a_b (WORD btype);
extern E_LIST *dp_eval_drv_definition (WORD which_ppf);
extern E_LIST *dp_eval_drv_fmt (void);
extern E_LIST *dp_eval_drv_mode (WORD which_ppf);
extern E_LIST *dp_eval_data_options (WORD drv_mode);
extern E_LIST *dp_eval_for_n_times (TSC_OPT *for_opt_ptr);
extern E_LIST *dp_eval_format (WORD  type, TSC_OPT *marker_opt, TSC_OPT  *src_opt);
extern E_LIST *dp_eval_load_args (void);
extern E_LIST *dp_eval_marker_list (WORD which_ppf);
extern E_LIST *dp_eval_packed_and_width (void);
extern E_LIST *dp_eval_primative_adr (void);
extern E_LIST *dp_eval_primative_xfer (void);
extern E_LIST *dp_eval_ref (void);
extern E_LIST *dp_eval_static_args (void);
extern E_LIST *dp_eval_stat_drv (WORD which_ppf);
extern E_LIST *dp_eval_stat_cmp (WORD which_ppf);
extern E_LIST *dp_eval_static_mode (void);
extern E_LIST *dp_eval_t_list (BOOL    pass1_bool);
extern E_LIST *dp_eval_tristate_args (void);
extern E_LIST *dp_eval_tri_args (WORD which_ppf);

#else

extern E_LIST *dp_eval_clk_args ();
extern E_LIST *dp_eval_cmp_a_b ();
extern E_LIST *dp_eval_cmp_definition ();
extern E_LIST *dp_eval_cmp_fmt ();
extern E_LIST *dp_eval_cmp_mode ();
extern E_LIST *dp_eval_control_opt ();
extern E_LIST *dp_eval_drv_a_b ();
extern E_LIST *dp_eval_drv_definition ();
extern E_LIST *dp_eval_drv_fmt ();
extern E_LIST *dp_eval_drv_mode ();
extern E_LIST *dp_eval_data_options ();
extern E_LIST *dp_eval_for_n_times ();
extern E_LIST *dp_eval_format ();
extern E_LIST *dp_eval_load_args ();
extern E_LIST *dp_eval_marker_list ();
extern E_LIST *dp_eval_packed_and_width ();
extern E_LIST *dp_eval_primative_adr ();
extern E_LIST *dp_eval_primative_xfer ();
extern E_LIST *dp_eval_ref ();
extern E_LIST *dp_eval_static_args ();
extern E_LIST *dp_eval_stat_drv ();
extern E_LIST *dp_eval_stat_cmp ();
extern E_LIST *dp_eval_static_mode ();
extern E_LIST *dp_eval_t_list ();
extern E_LIST *dp_eval_tristate_args ();
extern E_LIST *dp_eval_tri_args ();

#endif

#ifdef  _LTX_CXX
    }
#endif

#endif /* DP_EVAL_SUBS_H */
