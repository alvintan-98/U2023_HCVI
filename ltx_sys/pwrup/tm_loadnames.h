/* tcif_loadnames.h  -   prototype header for tcif_loadnames.c
 */
/* Revision History
 *
 *  91-11-14    jfs     Created (ANSI Conversion).
 *  03-01-22    yux     Moved from tcif into pwrup, renamed to be tm_loadnames.h
 */
                                                  
#ifndef TM_LOADNAMES_H
#define TM_LOADNAMES_H

#include "include/ltx_std.h"

#ifdef _LTX_CXX
    extern "C" {
#endif       

#ifdef _LTX_PROTOTYPES

extern VOID add_tm_loadname    (WORD tmid, TEXT *tag_str, TEXT *fname);

#else

extern TEXT *tm_loadname       (/* WORD tmid, TEXT *tag_str */);
extern VOID add_tm_loadname    (/* WORD tmid, TEXT *tag_str, TEXT *fname */);

#endif /* _LTX_PROTOTYPES */

#ifdef _LTX_CXX
    }
#endif       

#endif /* TM_LOADNAMES_H */
