/* 
 *  cbits_stmts.h  --  prototypes for cbits_stmts.c
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  04-Nov-91   judd	ANSI Task Force
 */ 
 
#ifndef CBITS_STMTS_H 
#define CBITS_STMTS_H 
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/symbol.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES

extern VOID cbits_set_stmts (STMT    *s);
extern VOID cbits_open_stmts (STMT    *s);
extern VOID cbits_close_stmts (STMT    *s);
extern VOID cbits_read_stmts (STMT    *s);
extern VOID cbits_clr_stmts (STMT    *s);
extern VOID cbits_load_stmts (STMT    *s);
extern VOID cbits_store_stmts (STMT    *s);

#else

extern VOID cbits_set_stmts ();
extern VOID cbits_open_stmts ();
extern VOID cbits_close_stmts ();
extern VOID cbits_read_stmts ();
extern VOID cbits_clr_stmts ();
extern VOID cbits_load_stmts ();
extern VOID cbits_store_stmts ();

#endif

#ifdef  _LTX_CXX
    }
#endif

#endif /* CBITS_STMTS_H */
