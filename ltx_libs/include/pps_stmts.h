/* 
 *  pps_stmts.h -- Prototype include file for pps_stmts.c
 *
 *  Revision History:
 *          98-02-25    rtp      Created from pvi_stmts.h and the design spec
 */
#ifndef PPS_STMTS_H 
#define PPS_STMTS_H 

#include "include/ltx2.h"

#ifdef _LTX_CXX
extern "C" 
    {
#endif
        /* Place full ANSI prototypes here */
extern   VOID pps_abort_stmts (STMT *s);
extern   VOID pps_begin_stmts (STMT *s);
extern   VOID pps_clear_stmts (STMT *s);
extern   VOID pps_close_stmts (STMT *s);
extern   VOID pps_conn_stmts (STMT*s, LEX_VAL t);
extern   VOID pps_define_stmts (STMT *s);
extern   VOID pps_disconn_stmts (STMT *s);
extern   VOID pps_end_stmts (STMT *s);
extern   VOID pps_gate_stmts (STMT *s);
extern   VOID pps_load_stmts (STMT *s, LEX_VAL t);
extern   VOID pps_meas_stmts (STMT *s);
extern   VOID pps_open_stmts (STMT *s);
extern   VOID pps_read_stmts (STMT *s, LEX_VAL t);
extern   VOID pps_reset_stmts(STMT*s);
extern   VOID pps_set_stmts (STMT *s, ePPS_ENABLE_CMD enable);
extern   VOID pps_start_stmts (STMT *s);
extern   VOID pps_stop_stmts (STMT *s);
extern   VOID pps_store_stmts (STMT *s);
extern   VOID pps_write_stmts (STMT *s);
extern   VOID pps_wait_stmts (STMT *s);
extern   VOID pps_enable_disable_stmts (STMT *s, ePPS_ENABLE_CMD enable );

extern   VOID pps_dngrd_stmts (STMT *s);
extern   VOID pps_mask_stmts (STMT *s);
extern   VOID pps_unmask_stmts (STMT *s);
extern   VOID pps_upgrd_stmts (STMT *s);

extern   VOID pps_unload_stmts (STMT *s);

#ifdef _LTX_CXX
    }
#endif

#endif
