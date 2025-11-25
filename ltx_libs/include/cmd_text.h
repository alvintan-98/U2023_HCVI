/*************************************************************
 *
 *      This source file is the property of LTX Corporation
 *              Copyright 1991, LTX Corporation, Westwood, MA
 *
 *************************************************************/
 
/*
 *  cmd_text.h - function prototypes for file ../util/cmd_text.blt.c
 */
 
/*
 *  Revision History:
 *  
 *  09-12-91    FLB     Created to be ANSI compliant when ANSI is defined and
 *                          properly import functions otherwise.
 */

#ifndef CMD_TEXT_H 
#define CMD_TEXT_H 

#include "ltx_std.h"

#ifdef _LTX_CXX
extern "C" {
#endif


#ifdef _LTX_PROTOTYPES

extern    const char *dsp_cmd_text
    (
    WORD cmd
    );
extern    WORD dsp_cmd_val
    (
    TEXT *str
    );

#else
        /* _LTX_PROTOTYPES not defined */

extern    const char *dsp_cmd_text();
extern    WORD dsp_cmd_val ();

#endif
 
#ifdef _LTX_CXX
    }
#endif

#endif


