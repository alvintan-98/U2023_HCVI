/* 
 *  pvi_stmts.h -- Prototype include file for pvi_stmts.c
 *
 *  Revision History:
 *  		05-Nov-91   Wendy	Created  ANSI task force
 */
#ifndef PVI_STMTS_H 
#define PVI_STMTS_H 

#include <util/ltx_trans_path.h>
#include "include/ltx2.h"

#ifdef _LTX_CXX
extern "C" 
    {
#endif


#ifdef _LTX_PROTOTYPES
        /* Place full ANSI prototypes here */
extern   VOID pvi_abort_stmts (STMT *s);
extern   VOID pvi_begin_stmts (STMT *s);
extern   VOID pvi_clear_stmts (STMT *s);
extern   VOID pvi_close_stmts (STMT *s);
extern   VOID pvi_conn_stmts 
	(
	STMT*s, 
	LEX_VAL t
	);
extern   VOID pvi_disconn_stmts (STMT *s);
extern   VOID pvi_end_stmts (STMT *s);
extern   VOID pvi_gate_stmts (STMT *s);
extern   VOID pvi_load_stmts 
	(
	STMT *s, 
	LEX_VAL t
	);
extern   VOID pvi_meas_stmts (STMT *s);
extern   VOID pvi_open_stmts (STMT *s);
extern   VOID pvi_read_stmts 
	(
	STMT *s, 
	LEX_VAL t
	);
extern   VOID pvi_reset_stmts(STMT*s);  
extern   VOID pvi_set_stmts (STMT *s);
extern   VOID pvi_start_stmts (STMT *s);
extern   VOID pvi_stop_stmts (STMT *s);
extern   VOID pvi_store_stmts (STMT *s);
extern   VOID pvi_write_stmts (STMT *s);


#else
        /* _LTX_PROTOTYPES not defined, place old style routine definitions here */
extern   VOID pvi_abort_stmts ();
extern   VOID pvi_begin_stmts ();
extern   VOID pvi_clear_stmts ();
extern   VOID pvi_close_stmts ();
extern   VOID pvi_conn_stmts ();
extern   VOID pvi_disconn_stmts ();
extern   VOID pvi_end_stmts ();
extern   VOID pvi_gate_stmts ();
extern   VOID pvi_load_stmts ();
extern   VOID pvi_meas_stmts ();
extern   VOID pvi_open_stmts ();
extern   VOID pvi_read_stmts ();
extern   VOID pvi_reset_stmts();  
extern   VOID pvi_set_stmts ();
extern   VOID pvi_start_stmts ();
extern   VOID pvi_stop_stmts ();
extern   VOID pvi_store_stmts ();
extern   VOID pvi_write_stmts ();


#endif /* _LTX_PROTOTYPES */


#ifdef _LTX_CXX
    }
#endif

#endif




