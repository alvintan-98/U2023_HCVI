/*============================================================================*/
/*                        L a b W i n d o w s / C V I                         */
/*----------------------------------------------------------------------------*/
/*    Copyright (c) National Instruments 1987-1996.  All Rights Reserved.     */
/*----------------------------------------------------------------------------*/
/*                                                                            */
/* Title:       signal.h                                                      */
/* Purpose:     Include file for ANSI Standard C support of asynchronous      */
/*              signal event handling.                                        */
/*                                                                            */
/*============================================================================*/

#ifndef _CVI_SIGNAL_H
#define _CVI_SIGNAL_H

#ifdef _CVI_
#pragma EnableLibraryRuntimeChecking
#endif

#include "cvidef.h"
#include "cvirte.h"

#ifdef _CVI_
#pragma DisableProtoChecking
#endif

#include _cvi_SYSINCLUDE(signal.h)

#ifdef _CVI_
#pragma EnableProtoChecking
#endif

#ifdef __cplusplus
extern "C" {
#endif

#if _NI_sparc_ == 1

#ifndef _SIG_ATOMIC_T
#define _SIG_ATOMIC_T
typedef int     sig_atomic_t;
#endif

#endif /* _NI_sparc_ == 1 */

#undef SIG_ERR
#undef SIG_DFL
#undef SIG_IGN

#define SIG_ERR (void (*)(int))-1
#define SIG_DFL (void (*)(int))0
#define SIG_IGN (void (*)(int))1

extern void (* signal(int, void (*)(int)))(int);
extern int raise(int);

#ifdef __cplusplus
}
#endif

#endif  /* _CVI_SIGNAL_H */
