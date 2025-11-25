/*************************************************************
 *
 *      This source file is the property of LTX Corporation
 *              Copyright 1990, LTX Corporation, Westwood, MA
 *
 *************************************************************/
 
/*
 *  status_text.h - function prototypes for file ../util/status_text.blt.c
 */
 
/*
 *  Revision History:
 *  
 *  07-jul-93   sherryl changed return type of dsp_status_val() from WORD to LWORD
 *  09-12-91    FLB     Converted to be ANSI compliant when ANSI is defined and
 *                          properly import functions otherwise.
 */

#ifndef STATUS_TEXT_H 
#define STATUS_TEXT_H 

#include "include/ltx_std.h"

#ifdef _LTX_CXX
extern "C" {
#endif


#ifdef _LTX_PROTOTYPES

extern    const char *dsp_status_text
    (
    LWORD status
    );
extern    LWORD dsp_status_val
    (
    TEXT *str
    );

#else
        /* _LTX_PROTOTYPES not defined */

extern    TEXT *dsp_status_text ();
extern    LWORD dsp_status_val ();

#endif
 
#ifdef _LTX_CXX
    }
#endif

#endif


