/*
 *      This source file is the property of LTX Corporation.
 *          Copyright 1985, LTX Corporation, Westwood, MA
 */

/*
 *  tc_vct_rd.c  ---  Vector read and multicast routines which communicate
 *                    with TMs.
 *
 *  Revision History:
 *  
 *  11-20-91    FLB     Changed routine mc_select to accept a (MC_LIST_MEMBER *)
 *                          rather than a (WORD *) for its tmlist argument.
 *  10-30-91    FLB     Converted code to be ANSI compliant.
 *  09-25-90    AMM     Added macro calls to conditionaly compile debug code for final configuration
 *                          Added tc_dbg_macros.h to include list
 *  06-06-89    FLB     Added includes of files head_util.h and cctm_conv.h
 *                          since they are now needed.
 *                      Changed from use of MAX_CRATE to use of MAX_CRATE_NUM since
 *                          it has been changed to ensure compatibility with TCIF.
 *  10-24-88    Dean    Changed CRATE_DATA to CRATE_DATA_TC per tc_crate_data.h
 *  08-01-88    Sumi    Changed IMPORTS res_tab[] to *res_tab
 */
#include <stdio.h>


#include "include/tc_pr.h"
#include <sys/types.h>

#define COUNT_HW 2000000 /* 2000000 = ~30 sec in HW TC */
#define COUNT_SUN 11500000 /* 11500000 = ~30 sec in SunTC */

/* Global IMPORTS
    IMPORT (tc_crate_data)  CRATE_DATA_TC   tc_crate_data[MAX_CRATE_NUM];
    IMPORT (tc_resources)   DEV_ENT         *res_tab;
    IMPORT (tc_setdbg)      BOOL            debug_status ;
    IMPORT (tc_setdbg)      BOOL            debug_tm_nmi;
    IMPORT (tc_util)        VOID            bomb();
    IMPORT (tc_vct_rd)      BOOL            debug_vr;
*/

