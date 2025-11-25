/* 
 *  ph_stmts.h  --  prototypes for ph_stmts.c
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  04-Nov-91   judd	ANSI Task Force
 */ 
 
#ifndef PH_STMTS_H 
#define PH_STMTS_H 
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/symbol.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES

extern VOID ph_set_stmts (STMT    *s);
extern VOID ph_open_stmts (STMT    *s);
extern VOID ph_enb_stmts (STMT    *s);
extern VOID ph_disabl_stmts (STMT    *s);
extern VOID ph_init_stmts (STMT    *s);
extern VOID ph_read_stmts (STMT    *s, LEX_VAL t);
extern VOID ph_write_stmts (STMT    *s);
extern VOID ph_send_stmts (STMT    *s);
extern VOID ph_poll_stmts (STMT    *s);

#else

extern VOID ph_set_stmts ();
extern VOID ph_open_stmts ();
extern VOID ph_enb_stmts ();
extern VOID ph_disabl_stmts ();
extern VOID ph_init_stmts ();
extern VOID ph_read_stmts ();
extern VOID ph_write_stmts ();
extern VOID ph_send_stmts ();
extern VOID ph_poll_stmts ();

#endif

#ifdef  _LTX_CXX
    }
#endif

#endif /* PH_STMTS_H */
