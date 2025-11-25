/* tcif_lib_public.h  -   Public prototype header for tcif_lib.c
 *
 * Revision History
 *
 *  97-02-24    gjr     Created.  Moved pr_queue_add &   pr functions to 
 *                      tcif_lib_public.h to report inventory errors.
 */

#ifndef TCIF_LIB_PUBLIC_H
#define TCIF_LIB_PUBLIC_H

#ifdef _LTX_CXX
    extern "C" {
#endif

extern BOOL pr_queue_add ( VOID **hd, WORD flags, TEXT *format, ...);    
extern VOID pr           ( WORD flags, TEXT *format, ...);

#ifdef _LTX_CXX
    }
#endif

#endif /* TCIF_LIB_PUBLIC_H */

