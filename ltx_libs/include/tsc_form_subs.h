/* 
 *  tsc_form_subs.h  --  prototypes for tsc_form_subs.c
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  04-Nov-91   judd	ANSI Task Force
 */ 
 
#ifndef TSC_FORM_SUBS_H 
#define TSC_FORM_SUBS_H 
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/symbol.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES

extern VOID tsc_form_init_tm (STMT *s);
extern BOOL tsc_form_load_proc_mem (STMT    *s);
extern BOOL tsc_form_read_adr (STMT    *s);
extern BOOL tsc_form_read_proc_mem (STMT    *s);
extern BOOL tsc_form_set_adr (STMT    *s);
extern BOOL tsc_form_set_debug_flag (STMT    *s);

#else

extern VOID tsc_form_init_tm ();
extern BOOL tsc_form_load_proc_mem ();
extern BOOL tsc_form_read_adr ();
extern BOOL tsc_form_read_proc_mem ();
extern BOOL tsc_form_set_adr ();
extern BOOL tsc_form_set_debug_flag ();


#endif

#ifdef  _LTX_CXX
    }
#endif

#endif /* TSC_FORM_SUBS_H */
