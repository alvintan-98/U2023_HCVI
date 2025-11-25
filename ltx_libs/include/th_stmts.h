/* 
 *  th_stmts.h  --  prototypes for th_stmts.c
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  04-Nov-91   judd	ANSI Task Force
 */ 
 
#ifndef TH_STMTS_H 
#define TH_STMTS_H 
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/symbol.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES

extern VOID th_set_stmts (STMT    *s);
extern VOID th_open_stmts (STMT    *s);
extern VOID th_close_stmts (STMT    *s);
extern VOID th_load_stmts (STMT *s);
extern VOID th_store_stmts (STMT *s);

#else

extern VOID th_set_stmts ();
extern VOID th_open_stmts ();
extern VOID th_close_stmts ();
extern VOID th_load_stmts ();
extern VOID th_store_stmts ();

#endif

#ifdef  _LTX_CXX
    }
#endif

#endif /* TH_STMTS_H */
