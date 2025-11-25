/* 
 *  spg_stmts.h  --  prototypes for spg_stmts.c
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 *
 *  11-Aug-92   Dan     Removed dp_parse_spg() since it is private to the file.
 *  30-Jan-92   BET     Added spg_dcon_stmts and dp_parse_spg
 *  04-Nov-91   judd	ANSI Task Force
 */ 
 
#ifndef SPG_STMTS_H 
#define SPG_STMTS_H 
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/symbol.h"
#include "include/ltx2.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES

extern VOID spg_read_stmts (STMT    *s);
extern VOID spg_load_stmts (STMT    *s);
extern VOID spg_set_stmts  (STMT    *s);
extern VOID spg_conn_stmts (STMT    *s);
extern VOID spg_dcon_stmts (STMT    *s);

#else

extern VOID spg_read_stmts ();
extern VOID spg_load_stmts ();
extern VOID spg_set_stmts  ();
extern VOID spg_conn_stmts ();
extern VOID spg_dcon_stmts ();

#endif

#ifdef  _LTX_CXX
    }
#endif

#endif /* SPG_STMTS_H */
