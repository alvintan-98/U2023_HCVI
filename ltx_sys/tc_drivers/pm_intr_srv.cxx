/*
 *   This source file is the property of LTX Corporation.
 *             Copyright 1986, LTX Corporation
 *
 *  pm_intr_srv.c --    contains the interrupt service routine called when the
 *                      TC determines that it was interrupted by the pacemaker.
 *                      It clears the interrupt on the pacemaker board and sets the 
 *                      status to indicate what caused the interrupt.
 *                      
 *                      If restart is required, seq_start () is called.
 */
/*
 *  Revision History:
 *
 *  04-19-02    phu     Added CAST_OK to several pointer conversions.
 *  09-11-92    tga     Added global PM pointer assignments at start of pm_int_svc. The
 *                           following h files had to be included for this: tc_tm_ss.h,
 *                           pm_status_page.h, pm_data.h, pm_global_data.ph. Without the
 *                           "cur_pm..." assignments, the restart did not work (spr 2461).
 *  12-09-91    FLB     Made code ANSI compliant.
 *                      Moved object pm_stop from here to event_seq_lib so that it can
 *                          be exported while continuing to be private to the PM driver.
 *  09-27-90    AMM     Added macro calls to conditionaly compile debug code for final configuration
 *                          Added tc_dbg_macros.h to include list
 *  09-21-90    FLB     Deleted unnecessary includes of pm_status_page.h and
 *                          pm_data.h since dependency alterations causes problems.
 *  08-16-90    FLB     Moved object 'LWORD pm_stop     = NO ;' to here from
 *                          tc/tc_interrupts.c since the interrupt service routine 
 *                          has been moved from there.
 *  03-09-90    FLB     Changed from including <ltx_std.h> to "include/ltx_std.h"
 *                          per latest standards.
 *                      Changed from using debug_drvr to using debug_pm.
 *                      Added include for head_util.h, pm_macros.h, pm_data.h,
 *                          pm_status_page.h, tm_types.h, rrt.h
 *                          since they are now needed.
 *                      Added use of new macros If_DBG_PM_INTERRUPT where appropriate.
 *                      Altered interface to accept a DEV_ENT and interrupt 'level'
 *                          and return an LWORD since this is now required of all TC
 *                          based interrupt service routines.
 */

#include  <stdio.h>
#include "include/ltx_std.h"
#include "include/tc_dbg_macros.h"
#include "include/head_util.h"
#include "include/pm_defs.h"
#include "include/status.h"
#include "include/pm_sts.h"
#include "include/pm_macros.h" 
#include "include/tm_types.h"
#include "include/rrt.h"
#include "include/tc_tm_ss.h"
#include "include/pm_status_page.h"
#include "include/pm_data.h"

#include "include/event_seq_lib.ph" 
#include "include/tc_runtimes.ph"
#include "include/pm_intr_srv.ph"
#include "include/pm_global_data.ph" 
#include "include/tc_pr.h"


#define Btxt(b) (b ? "Y" : "N")

/*-h- LWORD pm_int_svc (dev, level)
 *
 *      DEV_ENT    *dev ;
 *      WORD        level ;
 *
 *  This routine services all interrupts from the PaceMaker.
 */
LWORD pm_int_svc 
    (
    DEV_ENT    *dev,
    WORD        level
    )
    { 
    FAST PM_STRING    *pm = (CAST_OK PM_STRING *)dev->base.bptr;
         WORD       int_status;
         LWORD      status;


/* Set the global PM pointers.
 */
    cur_pm_ptr      = (CAST_OK PM_STRING *)dev->base.bptr;
    cur_pm_data_ptr = (CAST_OK PM_DATA_SPACE_TYPE *)dev->data_space;
    cur_pm_dev_ptr  = dev;

/* Take a copy of the status before clearing interupt (and consequently
 * the status word.
 */
    int_status = pm->r_status;  

#ifdef  DEBUG_ON

    If_DBG_PM_INTERRUPT
        {
        pr (P_LOG,"\nPM INTERRUPT SERVICE ROUTINE: level %d, status 0x%04x\n", 
                                                    level, int_status);
        }

#endif

/*  Clear interrupt
 */
    pm->pulses = INT_CLEAR; 

    /* This functionality has been transfered from tc/tc_interrupts.c, 
     * which used to call pm_int_svc () and made the decisions depending on
     * the returned from pm_int_svc () value.  Now the decisions are made 
     * in this routine.
     */

    if (int_status & STOP_INT)   /* end of timeline */
        { 

#ifdef  DEBUG_ON

        If_DBG_PM_INTERRUPT
            {
#if 0
            pr (P_LOG,"PM INTERRUPT SERVICE ROUTINE: restart is %s, intp_sts 0x%08x\n",
                                                        Btxt(restart_flag), (INT)intp_err);
#else
            pr (P_LOG,"PM INTERRUPT SERVICE ROUTINE: restart is %s, intp_sts 0x%08x\n",
                                                        Btxt(restart_flag),  0 /* intp_err has gone undefined */);
#endif
            }

#endif

        status = STS_OK;
        if (restart_flag/* && !intp_err*/)  
                            /* restart is required & no error has occurred */
            seq_start ();
        else                /* no restart or there was an error */
            pm_stop = YES;
        }
    else    /* error: status not caused by End-Of-Timeline */
        {
        if (int_status & EVENT_INT)
            status = PM_EVENT_INT;
        else 
            status = PM_BAD_INT; 
        gen_fault (status, NO);
        }
    return (status);
    }

