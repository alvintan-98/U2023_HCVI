/* 
 *  dp_mclk_stmts.h  --  prototypes for dp_mclk_stmts.c
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  04-Nov-91   judd	ANSI Task Force
 */ 
 
#ifndef DP_MCLK_STMTS_H 
#define DP_MCLK_STMTS_H 
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/symbol.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES

extern VOID dp_mclk_conn_stmts (STMT *s);
extern VOID dp_mclk_dcon_stmts (STMT *s);
extern BOOL dp_mclk_set_stmts (STMT *s);

#else

extern VOID dp_mclk_conn_stmts ();
extern VOID dp_mclk_dcon_stmts ();
extern BOOL dp_mclk_set_stmts ();

#endif

#ifdef  _LTX_CXX
    }
#endif

#endif /* DP_MCLK_STMTS_H */
