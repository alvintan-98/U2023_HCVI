/* 
 *  rf01_stmts.h -- Prototype include file for rf01_stmts.c
 *
 *  Revision History:
 *  	05-Nov-91   Wendy	ANSI task force 
 */
#ifndef RF01_STMTS_H 
#define RF01_STMTS_H 
 
#include <util/ltx_trans_path.h>
#include "include/ltx2.h"

#ifdef _LTX_CXX
extern "C" 
    {
#endif


#ifdef _LTX_PROTOTYPES
        /* Place full ANSI prototypes here */
extern     VOID rf01_conn_stmts (STMT    *s);
extern     VOID rf01_close_stmts (STMT    *s);
extern     VOID rf01_dcon_stmts (STMT    *s);
extern     VOID rf01_gate_stmts 
	(
	STMT    *s, 
	WORD    g_state
	);
extern     VOID rf01_init_stmts (STMT    *s);
extern     VOID rf01_load_stmts (STMT    *s);
extern     VOID rf01_meas_stmts (STMT    *s);
extern     VOID rf01_open_stmts (STMT    *s);
extern     VOID rf01_set_stmts (STMT    *s);
extern     VOID rf01_store_stmts (STMT   *s);
extern     VOID rf01_set_level_stmts 
	(
	STMT *s, 
	E_LIST  *el_set, 
	FP_LIST	*fp_set
	);
extern     VOID rf01_set_meas_stmts 
	(
	STMT *s, 
	E_LIST  *el_set, 
	FP_LIST	*fp_set
	);
extern     VOID rf01_set_modul_stmts 
	(
	STMT *s, 
	E_LIST  *el_set, 
	FP_LIST	*fp_set
	);
 
#else
        /* _LTX_PROTOTYPES not defined, place old style routine definitions here */
                                        
extern     VOID rf01_conn_stmts ();
extern     VOID rf01_close_stmts();
extern     VOID rf01_dcon_stmts ();
extern     VOID rf01_gate_stmts ();
extern     VOID rf01_init_stmts ();
extern     VOID rf01_load_stmts ();
extern     VOID rf01_meas_stmts ();
extern     VOID rf01_open_stmts ();
extern     VOID rf01_set_stmts ();
extern     VOID rf01_store_stmts ();
extern     VOID rf01_set_level_stmts ();
extern     VOID rf01_set_meas_stmts ();
extern     VOID rf01_set_modul_stmts ();


#endif /* _LTX_PROTOTYPES */


#ifdef _LTX_CXX
    }
#endif

#endif




