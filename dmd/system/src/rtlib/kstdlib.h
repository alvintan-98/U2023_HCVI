/* Copyright (c) 1996,1997  Credence Memory Systems -*- C -*-
 *
 * kstdlib.h -- Kalos standard library functions for i960 
 *
 */

#ifndef _KSTDLIB_H
#define _KSTDLIB_H

#include <ktypes.h>
#include <assert.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 * System-wide operations
 */
STATUS rt_boot(int tester_mapped);
void rt_shutdown(void);


/*
 * Console output
 */

#ifdef __GNUC__
int rt_printf(const char*, ...) __attribute__ ((format (printf, 1, 2)));
int rt_print_error(const char*, ...) __attribute__ ((format (printf, 1, 2)));
#else
int rt_printf(const char*, ...);
void rt_print_error(const char *, ...);
#endif

/*
 * Conditional Console output -- Emsg.
 *
 * If _NOEMSG_ is defined the compiler will not generate an Emsg() function call.
 * An optimizing compiler should generate no code whatsoever.
 *
 * This Emsg is for I960 only. The NT emsg is in <elc/Emsg.h> 
 */

#ifdef Kalos_i960  

/* Emsg mask access */
extern UINT emsgMask;
UINT EmsgGetMask();
UINT EmsgSetMask(UINT nMask);
UINT EmsgSetMaskBits(UINT nMask);
UINT EmsgClearMaskBits(UINT nMask);

/* Emsg function */
#ifndef _NOEMSG_
int Emsg(UINT msgType, const char* fmt, ...) __attribute__ ((format (printf,2,3)));
#else
void __nofunc_100();
#define Emsg   1 ? (void)0 : __nofunc_100
#endif

/*
 * Emsg severities (max of 8)
 */
#define EMSG_ANYSEVERITY (0x000000FF)
#define EMSG_WARNING     (0x00000001)
#define EMSG_ERROR       (0x00000002)
#define EMSG_INFO        (0x00000004)
#define EMSG_TRACE       (0x00000008)

/*
 * Emsg facilities (max of 24)
 */
#define EMSG_ANYFACILITY (0xFFFFFF00)
#define EMSG_RT          (0x00000100)
#define EMSG_NET         (0x00000200)
#define EMSG_TPE         (0x00000400)
#define EMSG_CALDIAG     (0x00000800)
#define EMSG_TOOLS       (0x00001000)

#endif


void k_perror(char *, char *, int);
#define PERROR(msg) { k_perror(msg, __FILE__, __LINE__); }

/* time functions  */
void rt_sleep(int); /* in seconds */
void rt_delay(int); /* in milliseconds */

/* Suppress warnings about unused local or file-scope variables */
/* See GNU/Toolkit User Guide V2.6 page 28 (-Wunused) for more info */
/* Useful for embedding text strings in object files */
#ifndef __GNUG__
#define USE_VAR(v) static void*const use_##v=(&use_##v,&v,0)
#else
#define USE_VAR(v) static void*const use_##v=&v;
#endif

/* dll entry */
#define DLL_LOAD   0x1
#define DLL_UNLOAD 0x2
#define DLL_IGNORE 0x3
int dllmain(void* p1, void* p2, char** brand);

#ifdef __cplusplus
}
#endif

#endif /* _KSTDLIB_H */
/* DO NOT ADD ANYTHING BELOW THIS LINE */
