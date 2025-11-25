/* 
 *  pm_stmts.h  --  prototypes for pm_stmts.c
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  04-Nov-91   judd	ANSI Task Force
 */ 
 
#ifndef PM_STMTS_H 
#define PM_STMTS_H 
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/symbol.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES

extern VOID pm_ss_stmts (STMT    *s, WORD     op);
extern VOID intrp_stmts (STMT    *s);
extern VOID pm_abrt_stmts (STMT    *s);
extern VOID pm_clear_stmts (STMT    *s);
extern VOID pm_conn_stmts (STMT    *s);
extern VOID pm_dcon_stmts (STMT    *s);
extern VOID pm_disabl_stmts (STMT    *s);
extern VOID pm_enb_stmts (STMT    *s);
extern VOID pm_genr_stmts (STMT    *s);
extern VOID pm_load_stmts (STMT    *s);
extern VOID pm_meas_stmts (STMT    *s);
extern VOID pm_read_stmts (STMT    *s);
extern VOID pm_rst_stmts (STMT    *s);
extern VOID pm_set_stmts (STMT    *s);
extern VOID pm_start_stmts (STMT    *s);
extern VOID pm_stop_stmts (STMT    *s);
extern VOID pm_store_stmts (STMT    *s);
extern VOID pm_lock_stmts (STMT    *s);
extern VOID mux_conn_stmts (STMT    *s);
extern VOID mux_dcon_stmts (STMT    *s);
extern VOID vxtrig_conn_stmts (STMT    *s);
extern VOID vxtrig_dcon_stmts (STMT    *s);

#else

extern VOID pm_ss_stmts ();
extern VOID intrp_stmts ();
extern VOID pm_abrt_stmts ();
extern VOID pm_clear_stmts ();
extern VOID pm_conn_stmts ();
extern VOID pm_dcon_stmts ();
extern VOID pm_disabl_stmts ();
extern VOID pm_enb_stmts ();
extern VOID pm_genr_stmts ();
extern VOID pm_load_stmts ();
extern VOID pm_meas_stmts ();
extern VOID pm_read_stmts ();
extern VOID pm_rst_stmts ();
extern VOID pm_set_stmts ();
extern VOID pm_start_stmts ();
extern VOID pm_stop_stmts ();
extern VOID pm_store_stmts ();
extern VOID pm_lock_stmts ();
extern VOID mux_conn_stmts ();
extern VOID mux_dcon_stmts ();
extern VOID vxtrig_conn_stmts ();
extern VOID vxtrig_dcon_stmts ();

#endif

#ifdef  _LTX_CXX
    }
#endif

#endif /* PM_STMTS_H */
