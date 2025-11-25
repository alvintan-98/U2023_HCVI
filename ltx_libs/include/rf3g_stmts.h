/* 
 *  rf3g_stmts.h -- Prototype include file for rf3g_stmts.c
 *
 *  Revision History:   (Most Recent First)
 *
 *  97-07-30   rice   File created.
 *  
 */
#ifndef RF3G_STMTS_H 
#define RF3G_STMTS_H 
 
#include "include/ltx2.h"

#ifdef _LTX_CXX
extern "C" 
    {
#endif


extern    VOID rf3g_set_stmts (STMT *s);
extern    VOID rf3g_connect_stmts (STMT *s);
extern    VOID rf3g_disconnect_stmts (STMT *s); 
extern    VOID rf3g_store_stmts (STMT *s);
extern    VOID rf3g_load_stmts (STMT *s);
extern    VOID rf3g_measure_stmts (STMT *s);
extern    VOID rf3g_reset_stmts (STMT *s);
extern    VOID rf3g_read_stmts (STMT *s);
extern    VOID rf3g_write_stmts (STMT *s);
extern    VOID rf3g_send_stmts (STMT *s);
extern    VOID rf3g_talk_stmts (STMT    *s);
extern    VOID rf3g_lstn_stmts (STMT    *s);
extern    VOID rf3g_wait_stmts (STMT    *s);

#ifdef _LTX_CXX
    }
#endif

#endif
