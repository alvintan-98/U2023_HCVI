/****************************************************************************
 *
 *  This source file is the property of LTX Corporation.
 *
 *      (C) copyright 1985, 1988 LTX Corporation, Westwood MA
 *                    All Rights Reserved.
 *
 ****************************************************************************                     
 */
#ifndef C_LIB_STRUCTS_H
#define C_LIB_STRUCTS_H

#include "c_library.h"

#define MAX_C_LIBS 100
#define MAX_C_FUNCTIONS 1000


typedef struct c_lib C_LIB;
struct c_lib
{
    void *       dlopen_handle;
    TEXT         lib_name[MAX_STR_LEN+1];
};

typedef struct c_function C_FUNCTION;
struct c_function
{
    int (*function)(LTX_CADENCE_C_STRUCT *);
    unsigned int  library_handle;
    TEXT         func_name[MAX_STR_LEN+1];
    unsigned int func_name_len;
    unsigned int hash;
};


extern C_LIB * libraries[MAX_C_LIBS];
extern unsigned int next_lib_idx;

extern C_FUNCTION * functions[MAX_C_FUNCTIONS];
extern unsigned int next_function_idx;

   
#endif

