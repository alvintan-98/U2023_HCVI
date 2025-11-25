/* 
 *  aws_stmts.h  --  prototypes for aws_stmts.c
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  96-11-01  ctucker created
 */ 
#ifndef AWS_STMTS_H 
#define AWS_STMTS_H 
#ifdef  _LTX_CXX
    extern "C" {
#endif
extern VOID aws_set_stmts(STMT *s);
extern VOID aws_load_stmts(STMT *s);
extern VOID aws_unload_stmts(STMT *s);
extern VOID aws_start_stmts(STMT *s);
extern VOID aws_stop_stmts(STMT *s);
extern VOID aws_prescale_stmts(STMT *s);
extern VOID aws_init_stmts(STMT *s);
extern VOID aws_store_stmts(STMT *s);
extern VOID aws_read_stmts(STMT *s);

#ifdef  _LTX_CXX
    }
#endif

#endif /*AWS_STMTS_H*/
