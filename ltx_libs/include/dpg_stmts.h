/* 
 *  dpg_stmts.h  --  prototypes for dpg_stmts.c
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  04-Nov-91   judd	ANSI Task Force
 */ 
 
#ifndef DPG_STMTS_H 
#define DPG_STMTS_H 
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/symbol.h"
#include "include/ltx2.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES

extern VOID dpg_read_stmts (STMT  *s);
extern VOID dpg_set_stmts (STMT *s, FP_LIST *fp_chan);

#else

extern VOID dpg_read_stmts ();
extern VOID dpg_set_stmts ();

#endif

#ifdef  _LTX_CXX
    }
#endif

#endif /* DPG_STMTS_H */
