/* suntc_ebus_ck.h-    prototype and data header for suntc_ebus_ck.h
 *
 *  Revision History
 *
 *  02-09-13    dlr     Created
 *
 */
                                          
#ifndef TC_SUNTC_EBUS_CK_H
#define TC_SUNTC_EBUS_CK_H

#include "include/ltx_std.h"

#ifdef _LTX_PROTOTYPES

extern BOOL show_s_r (WORD stim, WORD resp);   
#else
extern BOOL show_s_r (/* WORD stim, WORD resp */); 
#endif /* _LTX_PROTOTYPES */

#endif  /* TC_SUNTC_EBUS_CK_H */
