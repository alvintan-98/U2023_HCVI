/* 
 *  rfmp_stmts.h -- Prototype include file for rfmp_stmts.c
 *
 *  Revision History:   (Most Recent First)
 *
 *  00-08-07    dlr     Created from rfp_stmts.h
 *  
 */
#ifndef RFMP_STMTS_H 
#define RFMP_STMTS_H 
 
#include "include/ltx2.h"

#ifdef _LTX_CXX
extern "C" 
    {
#endif

extern    VOID rfmp_clr_stmts (STMT *s);
extern    VOID rfmp_connect_stmts (STMT *s);
extern    VOID rfmp_disconnect_stmts (STMT *s); 
extern    VOID rfmp_enable_stmts (STMT *s);
extern    VOID rfmp_disable_stmts (STMT *s);
extern    VOID rfmp_gate_stmts (STMT *s, WORD g_state);
extern    VOID rfmp_load_stmts (STMT *s);
extern    VOID rfmp_lstn_stmts (STMT *s);
extern    VOID rfmp_measure_stmts (STMT *s);
extern    VOID rfmp_add_stmts (STMT *s);
extern    VOID rfmp_read_stmts (STMT *s);
extern    VOID rfmp_reset_stmts (STMT *s);
extern    VOID rfmp_send_stmts (STMT *s);
extern    VOID rfmp_quad_port_set_stmts (STMT *s);
extern    VOID rfmp_set_stmts (STMT *s);
extern    VOID rfmp_store_stmts (STMT *s);
extern    VOID rfmp_talk_stmts (STMT *s);
extern    VOID rfmp_wait_stmts (STMT *s);
extern    VOID rfmp_write_stmts (STMT *s);

#ifdef _LTX_CXX
    }
#endif

#endif




