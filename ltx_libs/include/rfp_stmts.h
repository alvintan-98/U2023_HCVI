/* 
 *  rfp_stmts.h -- Prototype include file for rfp_stmts.c
 *
 *  Revision History:   (Most Recent First)
 *
 *  98-11-30   rjn   File created.
 *  
 */
#ifndef RFP_STMTS_H 
#define RFP_STMTS_H 
 
#include "include/ltx2.h"

#ifdef _LTX_CXX
extern "C" 
    {
#endif

extern    VOID rfp_clr_stmts (STMT *s);
extern    VOID rfp_connect_stmts (STMT *s);
extern    VOID rfp_disconnect_stmts (STMT *s); 
extern    VOID rfp_enable_stmts (STMT *s);
extern    VOID rfp_disable_stmts (STMT *s);
extern    VOID rfp_gate_stmts (STMT *s, WORD g_state);
extern    VOID rfp_load_stmts (STMT *s);
extern    VOID rfp_lstn_stmts (STMT *s);
extern    VOID rfp_measure_stmts (STMT *s);
extern    VOID rfp_add_stmts (STMT *s);
extern    VOID rfp_read_stmts (STMT *s);
extern    VOID rfp_reset_stmts (STMT *s);
extern    VOID rfp_send_stmts (STMT *s);
extern    VOID rfp_set_stmts (STMT *s);
extern    VOID rfp_store_stmts (STMT *s);
extern    VOID rfp_talk_stmts (STMT *s);
extern    VOID rfp_wait_stmts (STMT *s);
extern    VOID rfp_write_stmts (STMT *s);

#ifdef _LTX_CXX
    }
#endif

#endif




