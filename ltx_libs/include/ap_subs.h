/* 
 *  ap_subs.h  --  prototypes for ap_subs.c
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  04-Nov-91   judd	ANSI Task Force
 */ 
 
#ifndef AP_SUBS_H 
#define AP_SUBS_H 
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/symbol.h"
#include "include/ltx2.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES

VOID ap_form_explicit_relays (STMT *s, WORD opcode, WORD relay);
FP_LIST *ap_parse_matrix_options (WORD opcode);
FP_LIST *ap_parse_on_chan (void);
FP_LIST *ap_parse_output_mode (void);

#else 

VOID ap_form_explicit_relays ();
FP_LIST *ap_parse_matrix_options ();
FP_LIST *ap_parse_on_chan ();
FP_LIST *ap_parse_output_mode ();
 
#endif

#ifdef  _LTX_CXX
    }
#endif

#endif /* AP_SUBS_H */
