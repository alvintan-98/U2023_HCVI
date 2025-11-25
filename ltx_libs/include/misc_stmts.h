/* 
 *  misc_stmts.h -- Prototype include file for misc_stmts.c
 *
 *  Revision History:
 *  
 */
#ifndef MISC_STMTS_H 
#define MISC_STMTS_H 

#include <util/ltx_trans_path.h>
#include "include/ltx2.h"


#ifdef _LTX_CXX
extern "C" 
    {
#endif

#ifdef _LTX_PROTOTYPES
        /* Place full ANSI prototypes here */
extern VOID rs_set_stmts (STMT    *s);
extern VOID rs_open_stmts (STMT    *s);
extern VOID rs_close_stmts (STMT    *s);
extern VOID rs_read_stmts (STMT *s, LEX_VAL t);
extern VOID rs_write_stmts (STMT    *s);
extern VOID sync_conn_stmts (STMT    *s);
extern VOID sync_clr_stmts (STMT    *s);
extern VOID sync_load_stmts (STMT    *s);
extern VOID sync_pulse_stmts (STMT    *s);
extern VOID sync_set_stmts (STMT    *s);
extern VOID sync_rst_stmts (STMT    *s);
extern VOID sync_store_stmts (STMT    *s);
extern VOID sgpib_init_stmts (STMT    *s);
extern VOID sgpib_set_stmts (STMT    *s);
extern VOID sgpib_send_stmts (STMT    *s);
extern VOID sgpib_poll_stmts (STMT    *s);
extern VOID sgpib_get_stmts (STMT    *s);
extern VOID sgpib_talk_stmts (STMT    *s);
extern VOID sgpib_lstn_stmts (STMT    *s);
extern VOID gpib_stmts (STMT    *s);
extern VOID talk_stmts (STMT    *s);
extern VOID lstn_stmts (STMT    *s);
extern VOID gpib_init_stmts (STMT    *s);
extern VOID gpib_set_stmts (STMT    *s);
extern VOID gpib_send_stmts (STMT    *s);
extern VOID gpib_poll_stmts (STMT    *s);
extern VOID gpib_get_stmts (STMT    *s);
extern VOID gpib_talk_stmts (STMT    *s);
extern VOID gpib_lstn_stmts (STMT    *s);
extern VOID gpib_read_stmts (STMT    *s);
extern VOID gpib_pass_stmts (STMT    *s);
extern VOID ocs_set_stmts (STMT    *s);
extern VOID wait_stmts (STMT    *s);
extern VOID set_next_stmts (STMT    *s);
    
                               
#else
        /* _LTX_PROTOTYPES not defined, place old style routine definitions here */
extern VOID rs_set_stmts ();
extern VOID rs_open_stmts ();
extern VOID rs_close_stmts ();
extern VOID rs_read_stmts ();
extern VOID rs_write_stmts ();
extern VOID sync_conn_stmts ();
extern VOID sync_clr_stmts ();
extern VOID sync_load_stmts ();
extern VOID sync_pulse_stmts ();
extern VOID sync_set_stmts ();
extern VOID sync_rst_stmts ();
extern VOID sync_store_stmts ();
extern VOID sgpib_init_stmts ();
extern VOID sgpib_set_stmts ();
extern VOID sgpib_send_stmts ();
extern VOID sgpib_poll_stmts ();
extern VOID sgpib_get_stmts ();
extern VOID sgpib_talk_stmts ();
extern VOID sgpib_lstn_stmts ();
extern VOID gpib_stmts ();
extern VOID talk_stmts ();
extern VOID lstn_stmts ();
extern VOID gpib_init_stmts ();
extern VOID gpib_set_stmts ();
extern VOID gpib_send_stmts ();
extern VOID gpib_poll_stmts ();
extern VOID gpib_get_stmts ();
extern VOID gpib_talk_stmts ();
extern VOID gpib_lstn_stmts ();
extern VOID gpib_read_stmts ();
extern VOID gpib_pass_stmts ();
extern VOID ocs_set_stmts ();
extern VOID wait_stmts ();
extern VOID set_next_stmts ();


#endif /* _LTX_PROTOTYPES */


#ifdef _LTX_CXX
    }
#endif

#endif




