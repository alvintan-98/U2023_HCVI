/* 
 *  tsc_eval_subs.h  --  prototypes for tsc_eval_subs.c
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  04-Nov-91   judd	ANSI Task Force
 */ 
 
#ifndef TSC_EVAL_SUBS_H 
#define TSC_EVAL_SUBS_H 
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/ltx2.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES

E_LIST *tsc_eval_on_off_to_bool (void);

#else 

E_LIST *tsc_eval_on_off_to_bool ();

#endif

#ifdef  _LTX_CXX
    }
#endif

#endif /* TSC_EVAL_SUBS_H */
