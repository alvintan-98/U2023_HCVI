/* 
 *  dps_stmts.h  --  prototypes for dps_stmts.c
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  04-Nov-91   judd	ANSI Task Force
 */ 
 
#ifndef DPS_STMTS_H 
#define DPS_STMTS_H 
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/symbol.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES

extern VOID dps_prep_stmts (STMT    *s);
extern VOID dps_set_stmts (STMT    *s);
extern VOID dps_mask_stmts (STMT    *s);
extern VOID dps_unmask_stmts (STMT    *s);
extern VOID dps_upgrd_stmts (STMT    *s);
extern VOID dps_dngrd_stmts (STMT    *s);
extern VOID dps_store_stmts (STMT    *s);
extern VOID dps_load_stmts (STMT    *s,  LEX_VAL t);
extern VOID dps_conn_stmts (STMT    *s, LEX_VAL t);
extern VOID dps_dcon_stmts (STMT    *s, LEX_VAL t);
extern VOID dps_clr_stmts (STMT    *s);
extern VOID dps_gate_stmts (STMT    *s, WORD    g_state);
extern VOID dps_read_stmts (STMT    *s, LEX_VAL t);
extern void dps_write_stmts (STMT    *s);
extern VOID dps_meas_stmts (STMT    *s);

#else

extern VOID dps_prep_stmts ();
extern VOID dps_set_stmts ();
extern VOID dps_mask_stmts ();
extern VOID dps_unmask_stmts ();
extern VOID dps_upgrd_stmts ();
extern VOID dps_dngrd_stmts ();
extern VOID dps_store_stmts ();
extern VOID dps_load_stmts ();
extern VOID dps_conn_stmts ();
extern VOID dps_dcon_stmts ();
extern VOID dps_clr_stmts ();
extern VOID dps_gate_stmts ();
extern VOID dps_read_stmts ();
extern void dps_write_stmts ();
extern VOID dps_meas_stmts ();

#endif

#ifdef  _LTX_CXX
    }
#endif

#endif /* DPS_STMTS_H */
