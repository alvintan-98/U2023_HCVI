/*******************************************************
 **                                                   **
 ** OBSOLETE. MODEV/OCS/TC_MENU. -- ALIGNMENT project **
 **                                                   **
 *******************************************************/

/*************************************************************
 *
 *      This source file is the property of LTX Corporation
 *              Copyright 1991, LTX Corporation, Westwood, MA
 *
 *************************************************************/
 
/*
 *  ocs_text.h - function prototypes for file ../util/ocs_text.c
 */
 
/*
 *  Revision History:
 *  
 *  09-12-91    FLB     Created to be ANSI compliant when ANSI is defined and
 *                          properly import functinos otherwise.
 */

#ifndef OCS_TEXT_H
#define OCS_TEXT_H

#ifdef _LTX_CXX
extern "C" {
#endif

#ifdef _LTX_PROTOTYPES

extern    TEXT *run_start_text 
    (
    LCOUNT   typ
    );
extern    TEXT *run_done_text 
    (
    LWORD status
    );

#else
        /* _LTX_PROTOTYPES not defined */

extern    TEXT *run_start_text ();
extern    TEXT *run_done_text ();

#endif
 
#ifdef _LTX_CXX
    }
#endif

#endif

