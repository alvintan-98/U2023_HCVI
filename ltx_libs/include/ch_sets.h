/*  ch_sets.h
 */ 
/* 
 *          Copyright 1988 - 1991, LTX Corporation
 */
/*          
 *  Revision History:
 *  
 *  12-17-91    FLB     Created file because routines were moved from strlib.
 */
                                 
#ifndef CH_SETS_H 
#define CH_SETS_H 

#include "ltx_std.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif


#define MAX_CHSET   32

#ifdef _LTX_PROTOTYPES

extern    BOOL in_chset 
    (
    FAST TEXT c,
    FAST const char *set
    );
extern    BOOL add_chset 
    (
    TEXT    c,
    TEXT    *chset 
    );

#else
        /* _LTX_PROTOTYPES not defined */

extern    BOOL in_chset ();
extern    BOOL add_chset ();

#endif

#ifdef  _LTX_CXX
    }
#endif

     
#endif /* CH_SETS_H */

