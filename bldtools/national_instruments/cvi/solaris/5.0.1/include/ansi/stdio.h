/*============================================================================*/
/*                        L a b W i n d o w s / C V I                         */
/*----------------------------------------------------------------------------*/
/*    Copyright (c) National Instruments 1987-1996.  All Rights Reserved.     */
/*----------------------------------------------------------------------------*/
/*                                                                            */
/* Title:       stdio.h                                                       */
/* Purpose:     Include file for ANSI Standard C support of I/O operations on */
/*              files and streams.                                            */
/*                                                                            */
/*============================================================================*/

#ifndef _CVI_STDIO_H
#define _CVI_STDIO_H

#include "cvidef.h"
#include "cvirte.h"

#ifdef _CVI_
#pragma EnableLibraryRuntimeChecking
#endif

#if _NI_sparc_ == 1

#include <sys/stdtypes.h>   /* for size_t */

/* The declaration of sprintf() in SunOS4 <stdio.h> is not
 * ANSI compatible.  It returns a "char *", whereas the ANSI
 * standard specifies a return type of "int".  The sprintf()
 * function provided with CVI works properly.  To avoid
 * declaring sprintf() incorrectly, we temporarily #define
 * sprintf to a different name.
 */
#define sprintf __SUN_sprintf   /* not ANSI */

/* fflush() in SunOS4 libc is not ANSI compatible.  It fails when
 * passed a NULL argument.  The function _cvi_fflush() in
 * libcfix works properly.
 */
#define fflush      _cvi_fflush 

/* fopen() and freopen() in SunOS4 libc are not ANSI compatible.  They do
 * not support the binary mode string argument ("b") and the append mode
 * ("a") does not work according to the ANSI specification.  The functions
 * _cvi_fopen() and _cvi_freopen() in libcfix work properly.
 */
#define fopen       _cvi_fopen  
#define freopen     _cvi_freopen

#endif /* _NI_sparc_ == 1 */

#ifdef _CVI_
#pragma DisableProtoChecking
#endif

#include _cvi_SYSINCLUDE(stdio.h)

#ifdef _CVI_
#pragma EnableProtoChecking
#endif

#ifdef __cplusplus
extern "C" {
#endif

#ifdef _CVI_DEBUG_
/* Disable masking macros when debugging in CVI */
#undef getc
#undef putc
#undef getchar
#undef putchar
#undef feof
#undef ferror
#undef clearerr
#endif /* def _CVI_DEBUG_ */

#if _NI_sparc_ == 1

#undef sprintf /* see comment above */

typedef long    fpos_t;

#ifndef SEEK_SET
#define SEEK_SET        0     /* Set file pointer to "offset" */
#define SEEK_CUR        1     /* Set file pointer to current plus "offset" */
#define SEEK_END        2     /* Set file pointer to EOF plus "offset" */
#endif

#define _NFILE      20
#define FOPEN_MAX       _NFILE
#define FILENAME_MAX    1024   
#define TMP_MAX         17576   /* 26 * 26 * 26 */

extern int      _filbuf(FILE *);
extern int      _flsbuf(int, FILE *);

#endif /* _NI_sparc_ == 1 */

extern int    remove(const char *);
extern int    rename(const char *, const char *);
extern FILE * tmpfile(void);
extern char * tmpnam(char *);
extern int    fclose(FILE *);
extern int    fflush(FILE *);
extern FILE * fdopen(int, const char *);
extern FILE * fopen(const char *, const char *);
extern FILE * freopen(const char *, const char *, FILE *);
extern void   setbuf(FILE *, char *);
extern int    setvbuf(FILE *, char *, int, size_t);
extern int    fgetc(FILE *);
extern char * fgets(char *, int, FILE *);
extern int    fputc(int, FILE *);
extern int    fputs(const char *, FILE *);
extern int   (getc)(FILE *);
extern int   (getchar)(void);
extern char * gets(char *);
extern int   (putc)(int, FILE *);
extern int   (putchar)(int);
extern int    puts(const char *);
extern int    ungetc(int, FILE *);
extern size_t fread(void *, size_t, size_t, FILE *);
extern size_t fwrite(const void *, size_t, size_t, FILE *);
extern int    fgetpos(FILE *, fpos_t *);
extern int    fseek(FILE *, long, int);
extern int    fsetpos(FILE *, const fpos_t *);
extern long   ftell(FILE *);
extern void   rewind(FILE *);
extern void  (clearerr)(FILE *);
extern int   (feof)(FILE *);
extern int   (ferror)(FILE *);
extern void   perror(const char *);

extern int  fscanf(FILE *, const char *, ...);
extern int  scanf(const char *, ...);
extern int  sscanf(const char *, const char *, ...);
extern int  fprintf(FILE *, const char *, ...);
extern int  vfprintf(FILE *, const char *, void * );
extern int  printf(const char *, ...);
extern int  vprintf(const char *, void * );
extern int  sprintf(char *, const char *, ...);
extern int  vsprintf(char *, const char *, void * );

/* The following are only available with LabWindows/CVI */
extern int  vfscanf(FILE *, const char *, char *);
extern int  vscanf(const char *, char * );
extern int  vsscanf(const char *, const char *, char * );

#ifdef __cplusplus
}
#endif

#endif /* _CVI_STDIO_H */
