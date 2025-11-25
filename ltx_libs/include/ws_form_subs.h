/* 
 *  ws_form_subs.h -- Prototype include file for ws_form_subs.c
 *
 *  Revision History:
 *  				05-Nov-91   Wendy	Created ANSI task force
 */
#ifndef WS_FORM_SUBS_H 
#define WS_FORM_SUBS_H 


#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/symbol.h"

#ifdef _LTX_CXX
extern "C" 
    {
#endif


#ifdef _LTX_PROTOTYPES
        /* Place full ANSI prototypes here */
extern    VOID ws_form_conn (STMT    *s);
extern    VOID ws_form_load (STMT    *s);
extern    VOID ws_form_read (STMT    *s);
extern    VOID ws_form_set (STMT    *s);

#else
        /* _LTX_PROTOTYPES not defined, place old style routine definitions here */
extern    VOID ws_form_conn ();
extern    VOID ws_form_load ();
extern    VOID ws_form_read ();
extern    VOID ws_form_set ();
                                        
#endif /* _LTX_PROTOTYPES */


#ifdef _LTX_CXX
    }
#endif

#endif




