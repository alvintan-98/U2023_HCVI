/*************************************************************
 *
 *      This source file is the property of LTX Corporation
 *              Copyright 1991, LTX Corporation, Westwood, MA
 *
 *************************************************************/
 
/*
 *  status_msg.h - function prototypes for file ../util/status_msg.blt.c
 */
 
/*
 *  Revision History:
 *  
 *  09-12-91    FLB     Created to be ANSI compliant when ANSI is defined and
 *                          properly import functions otherwise.
 */

#ifndef STATUS_MSG_H 
#define STATUS_MSG_H 


#ifdef _LTX_CXX
extern "C" {
#endif


#ifdef _LTX_PROTOTYPES

extern    const char *dsp_status_msg
    (
    LWORD status
    );

#else
        /* _LTX_PROTOTYPES not defined */

extern    const char *dsp_status_msg ();

#endif
 
#ifdef _LTX_CXX
    }
#endif

#endif


