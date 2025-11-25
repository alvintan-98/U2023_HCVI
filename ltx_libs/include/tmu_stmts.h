/* 
 *  tmu_stmts.h  --  prototypes for tmu_stmts.c
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  04-Nov-91   judd	ANSI Task Force
 */ 
 
#ifndef TMU_STMTS_H 
#define TMU_STMTS_H 
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/symbol.h"
#include "include/lex.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES

extern VOID tmu_prep_stmts (STMT    *s);
extern VOID tmu_set_stmts (STMT    *s);
extern VOID tmu_mask_stmts (STMT    *s);
extern VOID tmu_unmask_stmts (STMT    *s);
extern VOID tmu_upgrd_stmts (STMT    *s);
extern VOID tmu_dngrd_stmts (STMT    *s);
extern VOID tmu_open_stmts (STMT    *s);
extern VOID tmu_close_stmts (STMT    *s);
extern VOID tmu_store_stmts (STMT    *s);
extern VOID tmu_stop_stmts (STMT    *s);
extern VOID tmu_clr_stmts (STMT    *s);
extern VOID tmu_load_stmts (STMT    *s, LEX_VAL t);
extern VOID tmu_read_stmts (STMT    *s, LEX_VAL t);
extern VOID tmu_conn_stmts (STMT *s, LEX_VAL t);
extern VOID tmu_enb_stmts (STMT    *s);
extern VOID tmu_start_stmts (STMT    *s);
extern VOID tmu_dcon_stmts (STMT    *s);

#else

extern VOID tmu_prep_stmts ();
extern VOID tmu_set_stmts ();
extern VOID tmu_mask_stmts ();
extern VOID tmu_unmask_stmts ();
extern VOID tmu_upgrd_stmts ();
extern VOID tmu_dngrd_stmts ();
extern VOID tmu_open_stmts ();
extern VOID tmu_close_stmts ();
extern VOID tmu_store_stmts ();
extern VOID tmu_stop_stmts ();
extern VOID tmu_clr_stmts ();
extern VOID tmu_load_stmts ();
extern VOID tmu_read_stmts ();
extern VOID tmu_conn_stmts ();
extern VOID tmu_enb_stmts ();
extern VOID tmu_start_stmts ();
extern VOID tmu_dcon_stmts ();

#endif

#ifdef  _LTX_CXX
    }
#endif

#endif /* TMU_STMTS_H */
