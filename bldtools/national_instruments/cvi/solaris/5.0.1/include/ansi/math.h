/*============================================================================*/
/*                        L a b W i n d o w s / C V I                         */
/*----------------------------------------------------------------------------*/
/*    Copyright (c) National Instruments 1987-1996.  All Rights Reserved.     */
/*----------------------------------------------------------------------------*/
/*                                                                            */
/* Title:       math.h                                                        */
/* Purpose:     Include file for ANSI Standard C math library functions and   */
/*              value domains.                                                */
/*                                                                            */
/*============================================================================*/

#ifndef _CVI_MATH_H
#define _CVI_MATH_H

#ifdef _CVI_
#pragma EnableLibraryRuntimeChecking
#endif

#include "cvidef.h"
#include "cvirte.h"

#if _NI_sparc_ == 1

#ifdef __cplusplus
extern "C" {
#endif

extern double   __infinity(void);

/* CVI defines errno as an enumeration instead of an int. The following
 * line ensures that declarations of "errno" in Sun header files will
 * not conflict with the CVI declaration in errno.h
 */
#define errno   _SUN_errno

/* Must define sparc to get fp_direction_type in sys/ieeefp.h */
#ifndef sparc
#define _cvi_defined_sparc
#define sparc
#endif

#ifdef __cplusplus
}
#endif

#endif /* _NI_sparc_ == 1 */

#ifdef _CVI_
#pragma DisableProtoChecking
#endif

#include _cvi_SYSINCLUDE(math.h)

#ifdef _CVI_
#pragma EnableProtoChecking
#endif

#ifdef __cplusplus
extern "C" {
#endif

#if _NI_sparc_ == 1

/* See comment above regarding errno */
#undef errno

#ifdef _cvi_defined_sparc
#undef _cvi_defined_sparc
#undef sparc
#endif

#endif /* _NI_sparc_ == 1 */

extern double acos(double);
extern double asin(double);
extern double atan(double);
extern double atan2(double, double);
extern double cos(double);
extern double sin(double);
extern double tan(double);
extern double cosh(double);
extern double sinh(double);
extern double tanh(double);
extern double exp(double);
extern double frexp(double, int *);
extern double ldexp(double, int);
extern double log(double);
extern double log10(double);
extern double modf(double, double *);
extern double pow(double, double);
extern double sqrt(double);
extern double ceil(double);
extern double fabs(double);
extern double floor(double);
extern double fmod(double, double);

#ifdef __cplusplus
}
#endif

#endif /* _CVI_MATH_H */
