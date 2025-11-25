/* 
 *  ap_stmts.h  --  prototypes for ap_stmts.c
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  04-Nov-91   judd	Created 
 */ 
 
#ifndef AP_STMTS_H 
#define AP_STMTS_H 
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/symbol.h"
#include "include/lex.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES

extern VOID ap_prep_stmts (STMT    *s);
extern VOID ap_set_stmts ( STMT    *s);
extern VOID ap_mask_stmts (STMT    *s);
extern VOID ap_upgrd_stmts (STMT    *s);
extern VOID ap_dngrd_stmts (STMT *s);
extern VOID ap_open_stmts (STMT    *s);
extern VOID ap_store_stmts (STMT    *s);
extern VOID ap_load_stmts (STMT    *s, LEX_VAL t);
extern VOID ap_conn_stmts (STMT    *s);
extern VOID ap_dcon_stmts (STMT    *s);
extern VOID ap_enb_stmts (STMT    *s);
extern VOID ap_gate_stmts (STMT    *s, WORD    g_state);
extern VOID ap_read_stmts (STMT    *s);
extern VOID ap_meas_stmts (STMT    *s);
extern VOID ap_unmask_stmts (STMT *s);
extern VOID ap_close_stmts (STMT *s);
extern VOID ap_send_stmts (STMT *s);
extern VOID ap_clr_stmts (STMT *s);
extern VOID ap_disabl_stmts (STMT *s);

#else 

extern VOID ap_prep_stmts ();
extern VOID ap_set_stmts ();
extern VOID ap_mask_stmts ();
extern VOID ap_upgrd_stmts ();
extern VOID ap_dngrd_stmts ();
extern VOID ap_open_stmts ();
extern VOID ap_store_stmts ();
extern VOID ap_load_stmts ();
extern VOID ap_conn_stmts ();
extern VOID ap_dcon_stmts ();
extern VOID ap_enb_stmts ();
extern VOID ap_gate_stmts ();
extern VOID ap_read_stmts ();
extern VOID ap_meas_stmts ();
extern VOID ap_unmask_stmts ();
extern VOID ap_close_stmts ();
extern VOID ap_send_stmts ();
extern VOID ap_clr_stmts ();
extern VOID ap_disabl_stmts ();
 
#endif

#ifdef  _LTX_CXX
    }
#endif

#endif /* AP_STMTS_H */
