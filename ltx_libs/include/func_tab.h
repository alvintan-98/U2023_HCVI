/* 
 *  func_tab.h  --  prototypes for func_tab.cxx
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  2003-05-30  ll      Added dim1_6
 *  04-Nov-91   judd	ANSI Task Force
 */ 
 
#ifndef FUNC_TAB_H 
#define FUNC_TAB_H 
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/symbol.h"
#include "include/ltx2.h"
#include "include/ftab.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

/************************************************************************************/
/*               external declarations                                              */
/************************************************************************************/

/* two element dimlist (for result of fvm) */ 
extern DIM_LIST dim1_2;

/* Three element dimlist */ 
extern DIM_LIST dim1_3;

/* four element dimlist (for result of xtrm) */ 
extern DIM_LIST dim1_4;

/* six element dimlist (for result of meas_freq) */
extern DIM_LIST dim1_6;

/* 16 element list for restricted_board_eeprom */
extern DIM_LIST dim1_16;

/* 17 element list for read_eeprom */
extern DIM_LIST dim1_17;

/* one dimensional dimlist of anysize */
extern DIM_LIST dim1_anysize;

/* two dimensional dimlist of anysize */ 
extern DIM_LIST dim2_anysize;

/* dimlist of any size and any number of dimensions */ 
extern DIM_LIST dimx_anysize;

/* two dimensional dimlist of size [N,2] for complex arrays */
extern DIM_LIST dim2_any_2;

/* multisite dimlist */
extern DIM_LIST dim_multisite;

/*-p-   Internal String built-ins 
 */

extern PARM p_str_index[];
extern FNUM n_str_index[];
                 
extern PARM p_substring[];
extern FNUM n_substring[];

extern PARM p_insert_string[];
extern FNUM n_insert_string[];

extern PARM p_len_string[];
extern FNUM n_len_string[];

/*-p-   Internal List Built-ins 
 */

extern PARM p_list_index[];
extern FNUM n_list_index[];

extern PARM p_sublist[];
extern FNUM n_sublist[];

extern PARM p_insert_list[];
extern FNUM n_insert_list[];
                           
extern PARM p_len_list[];
extern FNUM n_len_list[];

/*-p-   Internal conformant array (and struct) and slice built-ins
 */ 
 
extern PARM p_conf_offset[];
extern FNUM n_conf_offset[];
 
extern PARM p_n_elem[];
extern FNUM n_n_elem[];
 
extern PARM p_conf_size[];
extern FNUM n_conf_size[];
 
extern PARM p_get_dim_size[];
extern FNUM n_get_dim_size[];

/* Pattern Manager functions
 */
     
extern PARM p_pmgr_dp_cpm_map[];

extern FNUM n_pmgr_dp_cpm_map[];

extern PARM p_pmgr_dp_dpm_map[];

extern FNUM n_pmgr_dp_dpm_map[];

extern PARM p_pmgr_dp_dspi_map[];

extern FNUM n_pmgr_dp_dspi_map[];

extern PARM p_pmgr_dp_dspo_map[];

extern FNUM n_pmgr_dp_dspo_map[];

extern PARM p_pmgr_dp_load_pattern[];
      
extern FNUM n_pmgr_dp_load_pattern[];

extern PARM p_pmgr_dp_unload_pattern[];

extern FNUM n_pmgr_dp_unload_pattern[];

extern FUNC_DESCR proc_tab[];
extern COUNT nprocs;
 
extern SPEC_PROC spec_proc_tab [];

extern COUNT nsprocs;


#ifdef _LTX_PROTOTYPES

extern SYMBOL *bif_to_sym(COUNT bif_number);

#else
extern SYMBOL *bif_to_sym();


#endif

#ifdef  _LTX_CXX
    }
#endif

#endif /* FUNC_TAB_H */
