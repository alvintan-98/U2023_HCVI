/* 
 *  ws_eval_subs.h -- Prototype include file for ws_eval_subs.c
 *
 *  Revision History:
 *  				05-Nov-91   Wendy	Created ANSI task force
 */
#ifndef WS_EVAL_SUBS_H 
#define WS_EVAL_SUBS_H 


#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/symbol.h"
#include "include/ltx2.h"

#ifdef _LTX_CXX
extern "C" 
    {
#endif


#ifdef _LTX_PROTOTYPES
        /* Place full ANSI prototypes here */
extern     E_LIST *ws_eval_into_mem (VOID);

#else
        /* _LTX_PROTOTYPES not defined, place old style routine definitions here */
extern     E_LIST *ws_eval_into_mem ();
                                        
#endif /* _LTX_PROTOTYPES */


#ifdef _LTX_CXX
    }
#endif

#endif




