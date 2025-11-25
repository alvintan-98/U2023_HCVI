/* 
 *  dp_stmts.h  --  prototypes for dp_stmts.c
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  04-Nov-91   judd	ANSI Task Force
 */ 
 
#ifndef DP_STMTS_H 
#define DP_STMTS_H 
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/symbol.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES

extern VOID dp_abort_stmts (STMT    *s);
extern VOID dp_clear_stmts (STMT    *s);
extern VOID dp_conn_stmts (STMT    *s);
extern VOID dp_dcon_stmts (STMT    *s);
extern VOID dp_disable_stmts (STMT *s);
extern VOID dp_enb_stmts (STMT *s);
extern VOID dp_gate_stmts (STMT    *s, WORD    g_state);
extern VOID dp_meas_stmts (STMT    *s);
extern VOID dp_move_stmts (STMT    *s);
extern VOID dp_read_stmts (STMT    *s);
extern VOID dp_reset_stmts (STMT    *s);
extern VOID dp_set_stmts (STMT    *s);
extern VOID dp_start_stmts (STMT    *s);
extern VOID dp_stop_stmts (STMT    *s);
extern VOID dp_store_stmts (STMT    *s);
extern VOID dp_unload_stmts (STMT    *s);

#else

extern VOID dp_abort_stmts ();
extern VOID dp_clear_stmts ();
extern VOID dp_conn_stmts ();
extern VOID dp_dcon_stmts ();
extern VOID dp_disable_stmts ();
extern VOID dp_enb_stmts ();
extern VOID dp_gate_stmts ();
extern VOID dp_meas_stmts ();
extern VOID dp_move_stmts ();
extern VOID dp_read_stmts ();
extern VOID dp_reset_stmts ();
extern VOID dp_set_stmts ();
extern VOID dp_start_stmts ();
extern VOID dp_stop_stmts ();
extern VOID dp_store_stmts ();
extern VOID dp_unload_stmts ();

#endif

#ifdef  _LTX_CXX
    }
#endif

#endif /* DP_STMTS_H */
