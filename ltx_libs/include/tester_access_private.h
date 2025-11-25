/*
 * tester_access_private.h - private include file for use at LTX ONLY, defining 
 * routines for internal use only.
 *
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 *
 *  96-07-24    sherryl Created.
 */

#ifndef TESTER_ACCESS_static_H
#define TESTER_ACCESS_static_H  

#include "include/ltx_std.h"
#include "include/tkn.h"

#ifdef  _LTX_CXX
    extern "C" {
#endif

/* delimiter types for parsing with the TKN package */
enum _DELIM_TYPE
    {
    COMMA = TKN_MAX_TYP + 1, 
    RANGE, 
    LEFT_SET,
    RIGHT_SET, 
    LEFT_LIST, 
    RIGHT_LIST
    };
typedef enum _DELIM_TYPE DELIM_TYPE;
#ifdef  _LTX_CXX
    }
#endif

#endif
