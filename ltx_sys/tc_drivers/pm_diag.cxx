/*
 * pm_diag.c    -- PaceMaker driver opcodes
 *
 *
 *   This source file is the property of LTX Corporation.
 *             Copyright 1986, LTX Corporation
 */
/*
 *  Revision History:
 *  
 *  12-10-91    FLB     Changed to be ANSI compliant.
 *  09-21-90    FLB     Added include/tc_tm_ss.h since it is now needed by pm_data.h
 *  03-01-90    FLB     Added conditional compilation based upon IMPLEMENT_DIAGS so
 *                          that the diagnostics need not be implemented if the
 *                          cadence version of the checker is completed in time.
 *  01-31-90    FLB     Originated file by moving routine pm_diag
 *                          from pm_drvr.c.  There was no revision history in pm_drvr.c
 *                          so that none needed to be copied here to go along with the move.
 *                      Added use of new macro Announce_PM_OP to all top level opcode 
 *                          processing routines.
 *                      Changed from using debug_msg to using the new flag debug_pm
 *                          where appropriate.
 *                      Changed from using Whitesmith's routine putfmt to using
 *                          standard routine printf to facilitate changing to new
 *                          compiler in the future.
 */
#include <util/ltx_trans_path.h>
#include <stdio.h>
#include "include/ltx_std.h"
#include "include/head_util.h"
#include "include/tc_tm_ss.h"
#include "include/pm_defs.h"
#include "include/pm_status_page.h"      
#include "include/pm_data.h"
#include "include/pm_macros.h"
#include "include/status.h"
#include "include/pm_sts.h"

#include "include/pm_global_data.ph"
#include "include/tc_setdbg.ph"
#include "include/pm_diag.ph"


/*-h- LWORD pm_diag()
 *
 * This routine runs the level 2 diagnostics on the pacemaker boards.
 * Since the pacemaker tests its vector capability the vectors set
 * up by the TC are saved and then restored after diagnostics are run.
 */
LWORD pm_diag ( VOID )
    {
    LWORD   *status; 
#ifdef IMPLEMENT_DIAGS
    LWORD    error;
#endif

    Announce_PM_OP("pm_diag *** level 2 diagnostics ***");

/*  set up status values  for returning to user
 */                                              
    cur_pm_data_ptr->readback_ptr->size = sizeof (LWORD);
    status = &(cur_pm_data_ptr->readback_ptr->data.count);

#ifdef IMPLEMENT_DIAGS

/* Run diagnostics , if all is okay then reinitialize the board
 * If it isn't okay don't touch so registers can be inspected by
 * test personnel for further information into problem.
 */
    if( error = lvl2_diag(cur_pm_data_ptr->config))
       status[0] = PM_STS + error;
    else         
       {
       status[0] = STS_OK;
       pm_init();
       }
#else
    status[0] = PM_BAD_OPCODE;
#endif
    return(STS_OK);
    }

