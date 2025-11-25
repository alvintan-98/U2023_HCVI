/*************************************************************
 *
 *      This source file is the property of LTX Corporation
 *              Copyright 1991, LTX Corporation, Westwood, MA
 *
 *************************************************************/
 
/*
 *  dump_rtns.h - function prototypes for file ../util/dump_rtns.c
 */
 
#ifndef DUMP_RTNS_H
#define DUMP_RTNS_H
#include "ltx_std.h"

#ifdef _LTX_CXX
extern "C" {
#endif

extern VOID dump_ap (WORD *ap);
extern VOID dump_array (WORD *array, LWORD len);
extern VOID dump_bytes (BYTE  *data, LCOUNT len, LCOUNT maxlen);
extern VOID dump_list (WORD *list);
extern VOID dump_set (WORD *set, WORD size);
extern VOID dump_stack_trace (TEXT *fname);
extern VOID dump_string (TEXT *str);
 
#ifdef _LTX_CXX
    }
#endif

#endif

