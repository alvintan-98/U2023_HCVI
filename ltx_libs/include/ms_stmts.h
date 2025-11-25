/* 
 *  ms_stmts.h -- Prototype include file for ms_stmts.c
 *
 *  Revision History:
 *  				05-Nov-91   Wendy	ANSI task force 
 */
#ifndef MS_STMTS_H 
#define MS_STMTS_H 
 
#include <util/ltx_trans_path.h>
#include "include/ltx2.h"

#ifdef _LTX_CXX
extern "C" 
    {
#endif


#ifdef _LTX_PROTOTYPES
        /* Place full ANSI prototypes here */
extern     VOID ms_clock_stmts (STMT    *s);
extern     VOID ms_conn_stmts (STMT    *s);
extern     VOID ms_dcon_stmts (STMT    *s);
extern     VOID ms_gate_stmts 
	(
	STMT    *s, 
	WORD    g_state
	);
extern     VOID ms_init_stmts (STMT    *s);
extern     VOID ms_load_stmts (STMT    *s);
extern     VOID ms_meas_stmts (STMT    *s);
extern     VOID ms_null_stmts (STMT    *s);
extern     VOID ms_prep_stmts (STMT    *s);
extern     VOID ms_prescale_stmts (STMT    *s);
extern     VOID ms_read_stmts (STMT    *s);
extern     VOID ms_reset_stmts (STMT    *s);
extern     VOID ms_set_stmts (STMT    *s);
extern     VOID ms_start_stmts (STMT    *s);
extern     VOID ms_stop_stmts (STMT    *s);
extern     VOID ms_store_stmts (STMT    *s);

#else
        /* _LTX_PROTOTYPES not defined, place old style routine definitions here */
                                        
extern     VOID ms_clock_stmts();
extern     VOID ms_conn_stmts ();
extern     VOID ms_dcon_stmts ();
extern     VOID ms_gate_stmts ();
extern     VOID ms_init_stmts ();
extern     VOID ms_load_stmts ();
extern     VOID ms_meas_stmts ();
extern     VOID ms_null_stmts ();
extern     VOID ms_prep_stmts ();
extern     VOID ms_prescale_stmts ();
extern     VOID ms_read_stmts ();
extern     VOID ms_reset_stmts ();
extern     VOID ms_set_stmts ();
extern     VOID ms_start_stmts ();
extern     VOID ms_stop_stmts ();
extern     VOID ms_store_stmts ();

#endif /* _LTX_PROTOTYPES */


#ifdef _LTX_CXX
    }
#endif

#endif




