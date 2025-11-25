/* 
 *  wbs_stmts.h -- Prototype include file for wbs_stmts.c
 *
 *  Revision History:
 *  				05-Nov-91   Wendy	Created 
 */
#ifndef WBS_STMTS_H 
#define WBS_STMTS_H 

#include <util/ltx_trans_path.h>
#include "include/ltx2.h"


#ifdef _LTX_CXX
extern "C" 
    {
#endif


#ifdef _LTX_PROTOTYPES
        /* Place full ANSI prototypes here */
extern   VOID wbs_list_to_set 
	(
	FP_LIST   *fp_wbs_list_to_set
	);
extern   FP_LIST *parse_wbs_id (VOID) ;
extern   FP_LIST *parse_loop_id (VOID) ;
extern   VOID wbs_start_stmts (STMT *s);
extern   VOID wbs_wait_stmts (STMT *s);
extern   VOID wbs_disconnect_stmts (STMT *s);
extern   VOID wbs_store_stmts (STMT *s);
extern   VOID wbs_load_stmts (STMT *s);
extern   VOID wbs_connect_stmts (STMT *s);
extern   VOID wbs_set_stmts (STMT *s);


#else
        /* _LTX_PROTOTYPES not defined, place old style routine definitions here */
extern   VOID wbs_list_to_set ();
extern   FP_LIST *parse_wbs_id () ;
extern   FP_LIST *parse_loop_id () ;
extern   VOID wbs_start_stmts ();
extern   VOID wbs_wait_stmts ();
extern   VOID wbs_disconnect_stmts ();
extern   VOID wbs_store_stmts ();
extern   VOID wbs_load_stmts ();
extern   VOID wbs_connect_stmts ();
extern   VOID wbs_set_stmts ();


#endif /* _LTX_PROTOTYPES */


#ifdef _LTX_CXX
    }
#endif

#endif




