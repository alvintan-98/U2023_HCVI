/* 
 *  panic.h  --  prototypes for panic.c
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  04-Nov-91   judd	ANSI Task Force
 */ 
 
#ifndef PANIC_H 
#define PANIC_H 
 
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES

VOID panic(const char *s, ...);

#else 

VOID panic ();

#endif

#ifdef  _LTX_CXX
    }
#endif

#endif /* PANIC_H */
