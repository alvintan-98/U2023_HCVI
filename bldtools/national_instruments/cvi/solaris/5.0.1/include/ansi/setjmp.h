/*============================================================================*/
/*                        L a b W i n d o w s / C V I                         */
/*----------------------------------------------------------------------------*/
/*    Copyright (c) National Instruments 1987-1996.  All Rights Reserved.     */
/*----------------------------------------------------------------------------*/
/*                                                                            */
/* Title:       setjmp.h                                                      */
/* Purpose:     Include file for ANSI Standard C support of non local control */
/*              transfers that bypass normal function call and return         */
/*              protocol.                                                     */
/*                                                                            */
/*============================================================================*/

#ifndef _CVI_SETJMP_H
#define _CVI_SETJMP_H

#ifdef _CVI_
#pragma EnableLibraryRuntimeChecking
#endif

#include "cvidef.h"
#include "cvirte.h"

#ifdef __cplusplus
extern "C" {
#endif

/* CVI jmp_buf is larger than Sun's */
#define _JBSIZE     40
typedef int jmp_buf[_JBSIZE];
extern int setjmp(jmp_buf);
extern void longjmp(jmp_buf, int);

#if __STDC__ == 0 || defined(_POSIX_C_SOURCE) || defined(_XOPEN_SOURCE)
#define _SIGJBSIZE  40
typedef int sigjmp_buf[_SIGJBSIZE];
extern int sigsetjmp(sigjmp_buf, int);
extern void siglongjmp(sigjmp_buf, int);
#endif

#ifdef _CVI_DEBUG_
extern void __longjmpFunctions(jmp_buf env);
extern void __setjmpFunctions(jmp_buf env);

#define setjmp(env) (((void) __setjmpFunctions(env)), setjmp(env))
#define longjmp(env, val)  (((void) __longjmpFunctions(env)), longjmp(env, val))

#if __STDC__ == 0 || defined(_POSIX_C_SOURCE) || defined(_XOPEN_SOURCE)
#define sigsetjmp(env, val)  (((void) __setjmpFunctions(env)), sigsetjmp(env, val))
#define siglongjmp(env, val)  (((void) __longjmpFunctions(env)), siglongjmp(env, val))
#endif

#else
#define setjmp(env) setjmp(env)

#endif /* ndef _CVI_DEBUG_ */

#ifdef __cplusplus
}
#endif

#endif /* ndef _CVI_SETJMP_H */
