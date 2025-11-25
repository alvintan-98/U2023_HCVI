/*============================================================================*/
/*                        L a b W i n d o w s / C V I                         */
/*----------------------------------------------------------------------------*/
/*    Copyright (c) National Instruments 1987-1996.  All Rights Reserved.     */
/*----------------------------------------------------------------------------*/
/*                                                                            */
/* Title:       assert.h                                                      */
/* Purpose:     Include file for ANSI Standard C assertion handler            */
/*                                                                            */
/*============================================================================*/

#ifndef _CVI_ASSERT_H
#define _CVI_ASSERT_H

#ifdef _CVI_
#pragma EnableLibraryRuntimeChecking
#endif

#include "cvidef.h"
#include "cvirte.h"

#ifdef __cplusplus
    extern "C" {
#endif

#if _NI_sparc_ == 1
extern void _assert(const char *, const char *, int);
#else
extern void __assert(const char *, const char *, int);
#endif

#ifdef __cplusplus
    }
#endif

#endif /* ndef _CVI_ASSERT_H */

#if _NI_sparc_ == 1

#undef assert

#ifdef NDEBUG
#define assert(exp) ((void)  0)

#else

#define assert(exp) ((exp) ? (void) 0 : _assert(#exp, __FILE__, __LINE__))
#endif

#endif /* _NI_sparc_ == 1 */


#if _NI_sparc_ != 1

#include _cvi_SYSINCLUDE(assert.h)

#endif
