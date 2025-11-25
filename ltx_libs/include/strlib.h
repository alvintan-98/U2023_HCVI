/*  strlib.h
 */ 
/* 
 *          Copyright 1988 - 1991, LTX Corporation
 */
/*          
 *  Revision History:
 *
 *  99-08-26    yux     Added str_count().
 *  97-05-13    bobg    Added char_count().
 *  12-17-91    FLB     Moved MAX_CHSET, in_chset and add_chset from here to ch_sets.h
 *                          because they needed to be separated from strlib for use
 *                          by the TC.
 *  09-12-91    FLB     Converted to be ANSI compliant when ANSI is defined and
 *                          properly import functinos otherwise.
 *  02-03-88    Dale    original coding
 */
                                 
#ifndef STRLIB_H 
#define STRLIB_H 

#include "include/strlib_subs.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif


extern COUNT cpy_str  (TEXT *dst, COUNT len,
				  const char *srcn, ...);
extern TEXT *strmake(const char *str);

#ifdef  _LTX_CXX
    }
#endif

     
#endif /* strlib_h */

