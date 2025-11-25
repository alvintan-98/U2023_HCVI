/* 
 *  sms_stmts.h  --  prototypes for sms_stmts.c
 * 
 */ 
 
#ifndef SMS_STMTS_H 
#define SMS_STMTS_H 
 
#include "include/ltx_std.h"
#include "include/symbol.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

extern VOID sms_prepare_stmts    (STMT *s);
extern VOID sms_begin_stmts      (STMT *s);
extern VOID sms_connect_stmts    (STMT *s);
extern VOID sms_disconnect_stmts (STMT *s);
extern VOID sms_end_stmts        (STMT *s);
extern VOID sms_execute_stmts    (STMT *s);
extern VOID sms_init_stmts       (STMT *s);
extern VOID sms_load_stmts       (STMT *s);
extern VOID sms_read_stmts       (STMT *s);
extern VOID sms_dist_read_stmts  (STMT *s);
extern VOID sms_set_stmts        (STMT *s);
extern VOID sms_clear_stmts      (STMT *s);
extern VOID sms_dist_set_stmts   (STMT *s);
extern VOID sms_start_stmts      (STMT *s);
extern VOID sms_stop_stmts       (STMT *s);
extern VOID sms_store_stmts      (STMT *s);
extern VOID sms_wait_stmts       (STMT *s);
extern VOID sms_create_stmts     (STMT *s);
extern VOID sms_add_stmts        (STMT *s);
extern VOID sms_compile_stmts    (STMT *s);
extern VOID sms_select_stmts     (STMT *s);

#ifdef _LTX_CXX
    }
#endif

#endif /* SMS_STMTS_H */
