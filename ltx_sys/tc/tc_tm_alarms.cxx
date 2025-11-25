/*
 *      This source file is the property of LTX Corporation.
 *          Copyright 1986, LTX Corporation, Westwood, MA.
 */
/*
 *  tc_tm_alarms.c  ---  TC interface routines to TM alarms.
 *
 *  Revision History:
 *
 *  99-04-23    aday    Cadence / Envision speedup project - sun based TC
 * 1999/03/19   rtp     Don't read alarms if more than 65535
 *  04/09/94    pk      SPR #5075 - modify read_sts_alarms(),  read_sts_chan_alarms()
 *                          to handle the fact that interrupts from multiple TMs can cause
 *                          invalid cctm numbers to be generated during a vectored read
 *                          due to a hardware problem with the EBUS high/low
 *                          cable port priority logic; NOTE THAT read_alarms() was not
 *                          modified; this was intentional so that its execution time
 *                          when there are no alarms present remains the same - see comments
 *                          in read_sts_alarms(), read_sts_alarms_chans()
 *  11/18/93    pk      SPR #2807 - add read_sts_chan_alarms()
 *   7/15/93    tga     Fixed up read_alarms() so that it does a slow alarm status read
 *                         only if the vector read result is true. If the vec read is true
 *                         but the status read is false, clear_alarms() is called.
 *  11/20/92    tga     Modified read_alarms() back to the pre 8/31/92 rev (spr #3500).
 *   8/31/92    tga     Modified read_alarms() back to original code (pre BOBH revs).
 *  08/05/92    pk      use FAST VOLATILE WORD *tmbase for polling TM status register
 *  12-11-91    FLB     Stubbed the routines for the Simulator.
 *  11-20-91    FLB     ANSIfied the code.
 *                      Moved objects alms, nc_alms and clr_alms to here from
 *                          ../tc_drivers/tc_drvr_alarms.c because they now logically
 *                          belong here.
 *  11-20-91    FLB     Created file by copying read_alarms and read_sts_alarms 
 *                          routines from ../tc_bifs/glbfct.c because these routines
 *                          are used as system functions also.
 *                          History below is from original file.
 *                      ***************************************************************
 *  01-25-91    BOBH    Added code in 'read_sts_alarms()' to zero out the return data array
 *                          so that old data won't be re-displayed after an alarm
 *                          has been cleared (fix for SPRs #627 and 632).
 *  01-25-91    BOBH    Modified 'read_alarms()' to do the same checks as 'read_sts_alarms()'
 *                          so that the two functions would return consistent
 *                          information (fix for SPR #564).
 *  09-18-90    AMM     Added macro calls to conditionaly compile debug code for final configuration
 *                          Added tc_dbg_macros.h to include list
 *  04-17-90    FLB     Changed routine read_sts_alarms to use tm_join rather than
 *                          join since it has been changed.
 *  11-27-89    FLB     Changed routine read_alarms to print a debug message when
 *                          debug_status is true.
 *  07-13-89    FLB     Changed routine read_sts_alarms to use new routine cctm_to_tmid
 *                          rather than "get_tmid (dev_ptr (cc_tm))"
 *  06-21-89    FLB     Changed the type of imported variable all from (WORD *) to
 *                          (MC_LIST_MEMBER *) so that it would be consistant with
 *                          how it is actually defined.  Changed the imports from
 *                          rrt.c to resources.c since the file has had its name changed
 *                          since this file was created.
 *  06-07-89    FLB     Added include of head_util.h
 *                          since it is now needed by rrt.h.
 *  08-01-88    Sumi    Changed IMPORT res_tab [] to *res_tab.
 */
#include <stdio.h>

#include "include/tc_pr.h"
#include <sys/types.h>

LWORD alms     = {0};  /* Clearable TC drvr alarm flags */
LWORD nc_alms  = {0};  /* Non-clearable TC drvr alarm flags */
LWORD clr_alms = {0};  /* Flags telling TC drvrs to clear alarms */

extern BOOL using_sim;


 
