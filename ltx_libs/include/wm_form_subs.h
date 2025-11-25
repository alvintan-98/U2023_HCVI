/* 
 *  wm_form_subs.h  --  prototypes for wm_form_subs.c
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  04-Nov-91   judd	ANSI Task Force
 */ 
 
#ifndef WM_FORM_SUBS_H 
#define WM_FORM_SUBS_H 
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/symbol.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES

extern VOID wm_form_conn (STMT    *s);
extern VOID wm_form_load (STMT    *s);
extern VOID wm_form_read (STMT    *s);
extern VOID wm_form_set (STMT    *s);

#else

extern VOID wm_form_conn ();
extern VOID wm_form_load ();
extern VOID wm_form_read ();
extern VOID wm_form_set ();

#endif

#ifdef  _LTX_CXX
    }
#endif

#endif /* WM_FORM_SUBS_H */
