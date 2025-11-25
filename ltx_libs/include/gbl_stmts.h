/* 
 *  gbl_stmts.h -- Prototype include file for gbl_stmts.c
 *
 *  Revision History:
 *  
 *  10-Feb-92   FLB     Added gbl_load_stmts and gbl_store_stmts to support system
 *                          stored states.
 * 	04-Nov-91   Wendy  	Created 
 */
#ifndef GBL_STMTS_H 
#define GBL_STMTS_H 

#include <util/ltx_trans_path.h>
#include "include/ltx2.h"

#ifdef _LTX_CXX
extern "C" 
    {
#endif

#ifdef _LTX_PROTOTYPES
        /* Place full ANSI prototypes here */

extern   VOID gbl_clr_stmts ( STMT    *s);
extern   VOID gbl_enb_stmts (STMT    *s);
extern   VOID gbl_disabl_stmts (STMT    *s);
extern   VOID gbl_gate_stmts 
	(
	STMT    *s, 
	WORD    g_state
	);
extern   VOID gbl_read_stmts 
	(
	STMT    *s,  
	LEX_VAL t
	);
extern   VOID gbl_load_stmts  (STMT *s);
extern   VOID gbl_store_stmts (STMT *s);
extern   E_LIST *glbl_set_elist 
	(
	STMT    **sptr, 
	WORD    dir
	);
extern   WORD glbl_io_phrase 
	(
	STMT *s, 
	WORD    num, 
	FP_LIST *wmfp[], 
	WORD dir
	);
extern   WORD glbl_set_stmts (STMT    *s);
extern   WORD glbl_reset_stmts (STMT    *s);
extern   WORD glbl_connect_stmts (STMT    *s);
extern   WORD glbl_disconnect_stmts (STMT    *s);

#else
        /* _LTX_PROTOTYPES not defined, place old style routine definitions here */
extern   VOID gbl_clr_stmts ();
extern   VOID gbl_enb_stmts ();
extern   VOID gbl_disabl_stmts ();
extern   VOID gbl_gate_stmts ();
extern   VOID gbl_read_stmts ();
extern   VOID gbl_load_stmts ();
extern   VOID gbl_store_stmts ();
extern   E_LIST *glbl_set_elist ();
extern   WORD glbl_io_phrase ();
extern   WORD glbl_set_stmts ();
extern   WORD glbl_reset_stmts ();
extern   WORD glbl_connect_stmts ();
extern   WORD glbl_disconnect_stmts ();

#endif /* _LTX_PROTOTYPES */


#ifdef _LTX_CXX
    }
#endif

#endif




