/*************************************************************
 *
 *      This source file is the property of LTX Corporation
 *              Copyright 1994, LTX Corporation, Westwood, MA
 *
 *************************************************************/
 
/*
 *  nic_subs.h - function prototypes for file ../util/nic_subs.c
 */
 
/*
 *  Revision History:
 *  
 *  07-Mar-94   JEC     Created.
 *
 */

#ifndef NIC_SUBS_H 
#define NIC_SUBS_H 

#include "include/ltx_std.h"

#ifdef _LTX_CXX
extern "C" {
#endif

#include <stdio.h>
#include <include/dsp_msg.h>

extern    TEXT *dsp_hdr_text 
    (
    DSP_HDR *hdr
    );
extern    VOID format_dsp_hdr 
    (
    DSP_HDR        *dsp_hdr,
    WORD            src,
    WORD            dest, 
    WORD            cmd, 
    WORD            head,
    LWORD           status
    );
extern    BOOL is_command 
    (
    WORD cmd
    );
extern    BOOL reply_needed 
    (
    COUNT cmd
    );


#ifdef _LTX_CXX
    }
#endif

#endif

