/*============================================================================*/
/*                        L a b W i n d o w s / C V I                         */
/*----------------------------------------------------------------------------*/
/*    Copyright (c) National Instruments 1987-1996.  All Rights Reserved.     */
/*----------------------------------------------------------------------------*/
/*                                                                            */
/* Title:       string.h                                                      */
/* Purpose:     Include file for ANSI Standard C Library support of functions */
/*              to manipulate strings and array of characters.                */
/*                                                                            */
/*============================================================================*/

#ifndef _CVI_STRING_H
#define _CVI_STRING_H

#ifdef _CVI_
#pragma EnableLibraryRuntimeChecking
#endif

#include "cvidef.h"
#include "cvirte.h"

#ifdef _CVI_
#pragma DisableProtoChecking
#endif

#include _cvi_SYSINCLUDE(string.h)

#ifdef _CVI_
#pragma EnableProtoChecking
#endif

#ifdef __cplusplus
extern "C" {
#endif

void * memchr(const void *, int, size_t);
int    memcmp(const void *, const void *, size_t);
void * memcpy(void *, const void *, size_t);
void * memmove(void *, const void *, size_t);
void * memset(void *, int, size_t);
char * strcat(char *, const char *);
char * strchr(const char *, int);
int    strcmp(const char *, const char *);
char * strcpy(char *, const char *);
size_t strcspn(const char *, const char *);
size_t strlen(const char *);
char * strncat(char *s1, const char *, size_t);
int    strncmp(const char *, const char *, size_t);
char * strncpy(char *, const char *, size_t);
char * strpbrk(const char *, const char *);
char * strrchr(const char *, int);
size_t strspn(const char *, const char *);
char * strstr(const char *, const char *);
char * strtok(char *, const char *);
int    strcoll(const char *, const char *);
size_t strxfrm(char *, const char *, size_t);
char * strerror(int);

#ifdef __cplusplus
}
#endif

#endif /* ndef _CVI_STRING_H */
