/****************************************************************************
 *
 *  This source file is the property of LTX Corporation.
 *
 *      (C) copyright 1985, 1988 LTX Corporation, Westwood MA
 *                    All Rights Reserved.
 *
 ****************************************************************************                     
 */


#include "include/c_lib_structs.h"


C_LIB * libraries[MAX_C_LIBS]={NULL};
unsigned int next_lib_idx=0;

C_FUNCTION * functions[MAX_C_FUNCTIONS]={NULL};
unsigned int next_function_idx=0;

