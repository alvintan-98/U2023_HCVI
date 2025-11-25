/*************************************************************
 *
 *      This source file is the property of LTX Corporation
 *              Copyright 1991, LTX Corporation, Westwood, MA
 *
 *************************************************************/
 
/*
 *  reg_exp_util.h - function prototypes for file ../util/reg_exp_util.c
 */
 
/*
 *  Revision History:
 *  
 *  18-Mar-94   sherryl Changed status_$t and ASTAT to LCOUNT (which is long, which is
 *                          what the unix "errno" is defined to be.
 *                      Took out APOLLO_TEMP and include/base.h.
 *  01-Mar-94   JEC     "#ifdef APOLLO_TEMP" in order to build old subsystems.
#include <util/ltx_trans_path.h>
 *  17-Jan-94   judd    Deleted unnecessary #include's for 5.0.
 *                      Changed type of status parameter to compile_regexp
 *                      to ASTAT from status_$t.
 *  08-Sep-92   sherryl spr 3122 - Added include of base.h .
 *  09-12-91    FLB     Created to be ANSI compliant when ANSI is defined and
 *                          properly import functinos otherwise.
 */ 
 
#ifndef REG_EXP_UTIL_H
#define REG_EXP_UTIL_H

#ifdef _LTX_CXX
extern "C" {
#endif

#ifdef _LTX_PROTOTYPES

extern    BOOL rexp_match 
    (
    TEXT    *string,
    TEXT    *pattern,
    BOOL    from_start,
    BOOL    to_end 
    );
extern    BOOL rexp_match_c 
    (
    TEXT    *string,
    TEXT    *compiled,
    BOOL    from_start,
    BOOL    to_end 
    );
extern    TEXT *rexp_compile 
    (
    TEXT    *pattern,
    TEXT    *compiled,
    LCOUNT  len,
    LCOUNT  *status
    );
extern    char *compile_regexp 
    (
    FAST char      *ep,
    char           *instring,
    char           *endbuf,
    int             seof,
    LCOUNT         *status
    );
extern    BOOL step_regexp 
    (
    FAST char  *p1,
    FAST char  *p2,
    BOOL        anchor_start,
    FAST BOOL   anchor_end
    );
extern    BOOL advance_regexp
    (
    FAST char *lp,
    FAST char *ep,
    BOOL      anchor_end
    );

#else
        /* _LTX_PROTOTYPES not defined */

extern    BOOL rexp_match ();
extern    BOOL rexp_match_c ();
extern    TEXT *rexp_compile ();
extern    char *compile_regexp ();
extern    BOOL step_regexp ();
extern    BOOL advance_regexp ();

#endif
 
#ifdef _LTX_CXX
    }
#endif

#endif

