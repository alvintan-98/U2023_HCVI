/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1997, LTX Corporation.
 */

/*  tmu_plus_stmts.h - functions used to parse tmu plus commands.
 *
 *  Revision History:
 *
 *  00-04-03  ctucker Created
 *  96-11-07  ctucker Created
 */
 
#ifndef TMU_PLUS_STMTS_H 
#define TMU_PLUS_STMTS_H 
 
#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES

extern VOID tmu_p_conn_stmts    (STMT    *s);
extern VOID tmu_p_init_stmts    (STMT    *s);
extern VOID tmu_p_lstn_stmts    (STMT    *s);
extern VOID tmu_p_read_stmts    (STMT    *s, LEX_VAL t , BOOL ctmux );
extern VOID tmu_p_send_stmts    (STMT    *s);
extern VOID tmu_p_set_stmts     (STMT    *s, BOOL ctmux );
extern VOID tmu_p_talk_stmts    (STMT    *s);
extern VOID tmu_p_start_stmts   (STMT    *s);
extern VOID tmu_p_load_stmts    (STMT    *s);
extern VOID tmu_p_store_stmts   (STMT    *s);
extern VOID tmu_p_enable_stmts  (STMT    *s);
extern VOID tmu_p_disable_stmts (STMT    *s);

#else

extern VOID tmu_p_conn_stmts ();
extern VOID tmu_p_init_stmts ();
extern VOID tmu_p_lstn_stmts ();
extern VOID tmu_p_read_stmts ();
extern VOID tmu_p_send_stmts ();
extern VOID tmu_p_set_stmts  ();
extern VOID tmu_p_talk_stmts ();
extern VOID tmu_p_start_stmts ();
extern VOID tmu_p_load_stmts ();
extern VOID tmu_p_store_stmts ();
extern VOID tmu_p_enable_stmts ();
extern VOID tmu_p_disable_stmts ();

#endif

#ifdef  _LTX_CXX
    }
#endif

#endif /* TMU_PLUS_STMTS_H */
