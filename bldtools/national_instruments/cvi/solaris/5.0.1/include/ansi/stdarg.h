/*============================================================================*/
/*                    L a b W i n d o w s / C V I                             */
/*----------------------------------------------------------------------------*/
/*        Copyright (c) National Instruments 1987-1996.  All Rights Reserved. */
/*----------------------------------------------------------------------------*/
/*                                                                            */
/* Title:    stdarg.h                                                         */
/* Purpose:  Include file for ANSI Standard C support of access to unnamed    */
/*              additional arguments of a function that accepts a varying     */
/*              number of arguments.                                          */
/*                                                                            */
/*============================================================================*/

#ifndef _CVI_STDARG_H
#define _CVI_STDARG_H

#ifdef _CVI_
#pragma EnableLibraryRuntimeChecking
#endif

#include "cvidef.h"
#include "cvirte.h"

#ifndef _VA_LIST
#define _VA_LIST
typedef void *va_list;
#endif

#if defined(__BUILTIN_VA_ARG_INCR) /* For Sun compiler compatibility */

#define va_start(list, name) (void) (list = (va_list) &__builtin_va_alist)
#define va_arg(list, mode) ((mode *)__builtin_va_arg_incr((mode *)list))[0]

#else

#define va_start(list, start) \
  ((list) = (void*)(((unsigned)&(start) + ((sizeof(start) + 0x3)& ~0x3))))

#define __va_arg(list, type, n, m) \
  ((type *)(list = (char *)list + ((sizeof(type)+n)&~n)))[-1]

#define va_arg(list, mode) __va_arg(list, mode, 0x3, 0x0)

#endif

#define va_end(list)





#endif /* _CVI_STDARG_H */
