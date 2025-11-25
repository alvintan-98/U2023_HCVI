/*============================================================================*/
/*                        L a b W i n d o w s / C V I                         */
/*----------------------------------------------------------------------------*/
/*    Copyright (c) National Instruments 1987-1996.  All Rights Reserved.     */
/*----------------------------------------------------------------------------*/
/*                                                                            */
/* Title:       time.h                                                        */
/* Purpose:     Include file for ANSI Standard C Library support of functions */
/*              to access the system clock, perform timing operations, and    */
/*              specify time domain constants.                                */
/*                                                                            */
/*============================================================================*/

#ifndef _CVI_TIME_H
#define _CVI_TIME_H

#ifdef _CVI_
#pragma EnableLibraryRuntimeChecking
#endif

#include "cvidef.h"
#include "cvirte.h"

#ifdef _CVI_
#pragma DisableProtoChecking
#endif

#include _cvi_SYSINCLUDE(time.h)

#ifdef _CVI_
#pragma EnableProtoChecking
#endif

#ifdef __cplusplus
extern "C" {
#endif

#if _NI_sparc_ == 1
#define CLOCKS_PER_SEC          1000000
#endif

extern char * asctime(const struct tm *);
extern char * ctime(const time_t *);
extern double difftime(time_t, time_t);
extern struct tm * gmtime(const time_t *);
extern struct tm * localtime(const time_t *);
extern time_t mktime(struct tm *);
extern size_t strftime(char *, size_t, const char *, const struct tm *);
extern time_t time(time_t *);
extern clock_t clock(void);

#ifdef __cplusplus
}
#endif

#endif /* _CVI_TIME_H */
