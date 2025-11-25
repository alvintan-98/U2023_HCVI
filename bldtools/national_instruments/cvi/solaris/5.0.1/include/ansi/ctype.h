/*============================================================================*/
/*                        L a b W i n d o w s / C V I                         */
/*----------------------------------------------------------------------------*/
/*    Copyright (c) National Instruments 1987-1996.  All Rights Reserved.     */
/*----------------------------------------------------------------------------*/
/*                                                                            */
/* Title:       ctype.h                                                       */
/* Purpose:     Include file for ANSI Standard C function declarations and    */
/*              macros useful for classifying and mapping codes from the      */
/*              target character set.                                         */
/*                                                                            */
/*============================================================================*/

#ifndef _CVI_CTYPE_H
#define _CVI_CTYPE_H

#ifdef _CVI_
#pragma EnableLibraryRuntimeChecking
#endif

#include "cvidef.h"
#include "cvirte.h"

#ifdef _CVI_
#pragma DisableProtoChecking
#endif

#include _cvi_SYSINCLUDE(ctype.h)

#ifdef _CVI_
#pragma EnableProtoChecking
#endif

#ifdef _CVI_DEBUG_
/* Disable masking macros when debugging in CVI */
#undef isalnum
#undef isalpha
#undef iscntrl
#undef isdigit
#undef isgraph
#undef islower
#undef isprint
#undef ispunct
#undef isspace
#undef isupper
#undef isxdigit
#undef tolower
#undef toupper
#endif /* def _CVI_DEBUG_ */

#ifdef __cplusplus
extern "C" {
#endif

extern int (isalnum)(int);
extern int (isalpha)(int);
extern int (iscntrl)(int);
extern int (isdigit)(int);
extern int (isgraph)(int);
extern int (islower)(int);
extern int (isprint)(int);
extern int (ispunct)(int);
extern int (isspace)(int);
extern int (isupper)(int);
extern int (isxdigit)(int);
extern int (tolower)(int);
extern int (toupper)(int);

#ifdef __cplusplus
}
#endif

#endif /* ndef _CVI_CTYPE_H */
