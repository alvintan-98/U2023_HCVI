/*============================================================================*/
/*                        L a b W i n d o w s / C V I                         */
/*----------------------------------------------------------------------------*/
/*    Copyright (c) National Instruments 1987-1996.  All Rights Reserved.     */
/*----------------------------------------------------------------------------*/
/*                                                                            */
/* Title:       stdlib.h                                                      */
/* Purpose:     Include file for ANSI Standard C library of functions and     */
/*              macros of general purpose utility.                            */
/*                                                                            */
/*============================================================================*/

#ifndef _CVI_STDLIB_H
#define _CVI_STDLIB_H

#ifdef _CVI_
#pragma EnableLibraryRuntimeChecking
#endif

#include "cvidef.h"
#include "cvirte.h"

#if _NI_sparc_ == 1

/* The declarations of realloc(), malloc(), etc. in SunOS4 
 * <stdlib.h> are not ANSI compatible. 
 */
#define malloc  _SUN_malloc
#define calloc  _SUN_calloc
#define realloc _SUN_realloc
#define free    _SUN_free
#define abort   _SUN_abort 
#define exit    _SUN_exit  
#define bsearch _SUN_bsearch
#define qsort   _SUN_qsort
#define srand   _SUN_srand
#define wctomb  _SUN_wctomb

#endif /* _NI_sparc_ == 1 */

#ifdef _CVI_
#pragma DisableProtoChecking
#endif

#include _cvi_SYSINCLUDE(stdlib.h)

#ifdef _CVI_
#pragma EnableProtoChecking
#endif

#ifdef __cplusplus
extern "C" {
#endif

#if _NI_sparc_ == 1

#undef malloc
#undef calloc
#undef realloc
#undef free
#undef abort
#undef bsearch
#undef exit
#undef qsort
#undef srand
#undef wctomb

#undef mblen

/* system() in SunOS4 libc does not handle NULL argument.  The 
 * function _cvi_system() in libcfix works properly.
 */
#define system _cvi_system

/* strtol() in SunOS4 libc does not handle overflow conditions
 * according to the ANSI standard.  The function _cvi_strtol()
 * lin libcfix works properly.
 */
#define strtol _cvi_strtol

#if defined(_CVI_) && !defined(_CVI_DEBUG_)
/* realloc() in SunOS4 libc does not handle NULL argument.  The
 * function _cvi_realloc() in libcfix works properly.  CVI does
 * not use the libc version of realloc when debugging is enabled
 * in CVI.
 */
#define realloc _cvi_realloc
#endif

extern unsigned int _mb_cur_max;
#define MB_CUR_MAX    _mb_cur_max

#ifndef NULL
#define NULL            0
#endif

typedef struct {
         int    quot;
         int    rem;
        } div_t;

typedef struct {
         long   quot;
         long   rem;
        } ldiv_t;

#define EXIT_FAILURE    1
#define EXIT_SUCCESS    0
#define RAND_MAX        32767

#endif  /* _NI_sparc_ == 1 */

extern void     abort(void);
extern int      abs(int);
extern int      atexit(void (*)(void));
extern double   atof(const char *);
extern int      atoi(const char *);
extern long int atol(const char *);
extern void *   bsearch(const void *, const void *, size_t,
                        size_t, int (*)(const void *, const void *));
extern void *   calloc(size_t, size_t);
extern div_t    div(int, int);
extern void     exit(int status);
extern void     free(void *);
extern char *   getenv(const char *);
extern long int labs(long);
extern ldiv_t   ldiv(long, long);
extern void *   malloc(size_t);
extern void     qsort(void *, size_t, size_t,
                      int (*)(const void *, const void *));
extern int      rand(void);
extern void *   realloc(void *, size_t);
extern void     srand(unsigned int);
extern double   strtod(const char *, char **);
extern long int strtol(const char *, char **, int);
extern unsigned long int strtoul(const char *, char **, int );
extern int      system(const char *);

extern int      mblen(const char *, size_t);
extern int      mbtowc(wchar_t *, const char *, size_t);
extern int      wctomb(char *, wchar_t);
extern size_t   mbstowcs(wchar_t *, const char *, size_t);
extern size_t   wcstombs(char *, const wchar_t *, size_t);

#ifdef __cplusplus
}
#endif

#endif /* _CVI_STDLIB_H */
