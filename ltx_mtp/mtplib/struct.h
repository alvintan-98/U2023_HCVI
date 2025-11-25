/*******************************************************************************
 *             Copyright 2002, LTX Corporation, Westwood, MA
 *
 * Author: Bob Gray
 * File:   struct.h
 * Description:
 *   This file contains declarations needed to handle Cadence structs.
 *   This file is used both by enVision and Cadence code, and must survive 
 *   compiling in C.
 *******************************************************************************/

#ifndef STRUCT_H
#define STRUCT_H

enum StructNum {
    STRUCT_NO_NUM = 0,
    STRUCT_FUNC_TEST,         /* boolean_test */
    STRUCT_PARAM_TEST_FLOAT,  /* float_test   */
    STRUCT_PARAM_TEST_INT     /* integer_test */
};

#endif
