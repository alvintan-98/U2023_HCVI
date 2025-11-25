/* 
 *  ipg_stmts.h -- Prototype include file for ipg_stmts.c
 *
 *  Revision History:
 *      01-Jan-91       BET     Added *d_find_type ()
 *  	04-Nov-91       Wendy	Created 
 */
#ifndef IPG_STMTS_H 
#define IPG_STMTS_H 

#include <util/ltx_trans_path.h>
#include "include/ltx2.h"

#ifdef _LTX_CXX
extern "C" 
    {
#endif


#ifdef _LTX_PROTOTYPES
        /* Place full ANSI prototypes here */
extern   VOID ipg_clear_stmts (STMT    *s);
extern   VOID ipg_conn_stmts  (STMT    *s);
extern   VOID ipg_dcon_stmts  (STMT    *s);
extern   VOID ipg_start_stmts (STMT    *s);
                               


extern   VOID ipg_read_stmts 
	(
	STMT *s, 
	FP_LIST *fp_chan
	);
extern   VOID ipg_set_stmts 
	(
	STMT *s, 
	FP_LIST *fp_chan
	);


#else
        /* _LTX_PROTOTYPES not defined, place old style routine definitions here */
extern   VOID ipg_clear_stmts ();
extern   VOID ipg_conn_stmts ();
extern   VOID ipg_dcon_stmts ();
extern   VOID ipg_read_stmts ();
extern   VOID ipg_set_stmts ();
extern   VOID ipg_start_stmts ();
                                        


#endif /* _LTX_PROTOTYPES */


#ifdef _LTX_CXX
    }
#endif

#endif




