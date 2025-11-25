/* 
 *  vms8_stmts.h  --  prototypes for vms8_stmts.c
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  93-Jun-24   RTP     moved extern E_LIST *vmsi_read_results () to dsp_subs and made static
 *  04-Nov-91   judd	ANSI Task Force
 */ 
 
#ifndef VMS8_STMTS_H 
#define VMS8_STMTS_H 
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/symbol.h"
#include "include/ltx2.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES

extern VOID vms8_clr_stmts (STMT *s);
extern VOID vms8_conn_stmts (STMT    *s);
extern VOID vms8_dcon_stmts (STMT    *s);
extern VOID vms8_gate_stmts (STMT   *s);
extern VOID vms8_load_stmts (STMT    *s);
extern VOID vms8_meas_stmts (STMT    *s);
extern VOID vms8_read_stmts (STMT *s, FP_LIST *fp_chan);
extern VOID vms8_reset_stmts (STMT    *s);
extern VOID vms8_set_stmts (STMT *s, FP_LIST *fp_chan);
extern VOID vms8_store_stmts (STMT *s);

#else

extern VOID vms8_clr_stmts ();
extern VOID vms8_conn_stmts ();
extern VOID vms8_dcon_stmts ();
extern VOID vms8_gate_stmts ();
extern VOID vms8_load_stmts ();
extern VOID vms8_meas_stmts ();
extern VOID vms8_read_stmts ();
extern VOID vms8_reset_stmts ();
extern VOID vms8_set_stmts ();
extern VOID vms8_store_stmts ();

#endif

#ifdef  _LTX_CXX
    }
#endif

#endif /* VMS8_STMTS_H */
