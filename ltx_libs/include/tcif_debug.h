/* tcif_debug.h - prototype header for tcif_debug.c
 */
/* Revision History
 * 
 *  96-11-05  tbuswell  Moved to include subsystem so that the inventory
 *                      "subsystem" can use these routines.
 *  91-11-14    jfs     Created (ANSI Conversion).
 */

#ifndef TCIF_DEBUG_H
#define TCIF_DEBUG_H

#ifdef _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES

extern VOID enter_subr (TEXT *str);
extern VOID exit_subr  (TEXT *str);
extern VOID pr_indent  (TEXT *str, LCOUNT n);

#else

extern VOID enter_subr (/* TEXT *str */);
extern VOID exit_subr  (/* TEXT *str */);
extern VOID pr_indent  (/* TEXT *str, LCOUNT n */);

#endif /* _LTX_PROTOTYPES */

#ifdef _LTX_CXX
    }
#endif

#endif  /* TCIF_DEBUG_H */
