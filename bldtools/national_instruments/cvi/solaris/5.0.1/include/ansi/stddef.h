/*============================================================================*/
/*                        L a b W i n d o w s / C V I                         */
/*----------------------------------------------------------------------------*/
/*    Copyright (c) National Instruments 1987-1996.  All Rights Reserved.     */
/*----------------------------------------------------------------------------*/
/*                                                                            */
/* Title:       stddef.h                                                      */
/* Purpose:     Include file for ANSI Standard C that defines several types   */
/*              and macros that are of general use in a program.              */
/*                                                                            */
/*============================================================================*/

#ifndef _CVI_STDDEF_H
#define _CVI_STDDEF_H

#ifdef _CVI_
#pragma EnableLibraryRuntimeChecking
#endif

#include "cvidef.h"
#include "cvirte.h"

#if _NI_sparc_ == 1

#include <sys/stdtypes.h>

#ifndef NULL
#define NULL 0
#endif

#else

#include _cvi_SYSINCLUDE(stddef.h)

#endif

#undef offsetof
#define offsetof(t, mem) ((size_t) ((char *)&(((t *)8)->mem) - (char *)8))

#endif /* _CVI_STDDEF_H */
