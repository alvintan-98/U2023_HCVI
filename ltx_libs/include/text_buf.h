/*
 *      This source file is the property of LTX Corporation
 *              Copyright 1991, LTX Corporation, Westwood, MA
 */
/*
 *  text_buf.h - function prototypes for file ../util/text_buf.c
 */
/*
 *  Revision History:
 *  
 *  12-09-91    FLB     Moved tbuf_fmt_put to new file tbuf_fmt_put.h because a new
 *                          source was made for it.
 *  09-12-91    FLB     Converted to be ANSI compliant when ANSI is defined and
 *                          properly import functinos otherwise.
 *  02-11-91   EYM :   Created 
 *
 */ 

#ifndef TEXT_BUF_H
#define TEXT_BUF_H

#include "include/ltx_std.h"

#ifdef  _LTX_CXX
    extern "C" {
#endif

#ifdef _LTX_PROTOTYPES

extern    VOID tbuf_init ( void );
extern    VOID tbuf_put 
    (
    BYTE    *data,
    LCOUNT  size
    );
extern    TEXT *tbuf_text ( void );

#else
        /* _LTX_PROTOTYPES not defined */

extern    VOID tbuf_init ();
extern    VOID tbuf_put ();
extern    TEXT *tbuf_text ();

#endif

#ifdef  _LTX_CXX
    }
#endif
     
#endif

