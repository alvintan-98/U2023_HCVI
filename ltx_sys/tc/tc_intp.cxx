/*
 *  This source file is the property of LTX Corporation.
 *             Copyright 1984-1994, LTX Corporation
 *
 *  tc_intp.c  --  TC Interpreter routines. c
 *  
 * Revision History: 
 *
 *  10-17-02    son     ALIGNMENT PROJECT: rewrote using stack clases and removed
 *                      TCOS-related codes
 *  07-22-02    ming    Changed to use tc_msg. -- ALIGNMENT project
 *  04-30-02    ming    Fixed MC_LIST_MEMBER cast. -- ALIGNMENT project
 *  03-25-02    phud    Added CAST_HOLD to LWORD* pointer conversions.
 *  03-08-02    phud    Fixed suspicious pointer casts for FRAME
 *  00-08-24    yux     Removed 'intp_err = 0;' from intp(); added 'intp_err =
 *                       0;' in handle_intp_exit() if trap is TRP_BREAKPOINT
 *  00-05-08    cheil   Added check for socket adapter power before a program starts
 *  00-01-19    jhj     LTXun07690: Upgraded to handle reset.
 *  00-01-10    jhj     LTXun07690: Added new EV_EXEC sockets.
 *  99-11-16    jhj     LTXun07690: Moved some massaging of the data from the
 *                        TCIF to here.  This means the majority of messages
 *                        passing between EV_EXEC and the TC can simply pass
 *                        through the TCIF with no massaging or state changes,
 *                        which will eventually allow them to bypass the TCIF
 *                        when the direct connection between EV_EXEC and the TC
 *                        is in place.
 *  99-04-23    aday    Cadence / Envision speedup project - sun based TC
 *  96-04-26    bnk     Added PIF support to set_tip and clr_tip routines.
 *  96-02-19    bnk     SPR 5207: Added call to tc_resynch_all_tm in intp() to prevent 
 *                      TM/TC hang in the event the TC faults without completing the 
 *                      TM handshake; added include for tm_data.ph. 
 *  95-10-16    bnk     Added call to global_ckdisp in intp if the end of on_stop
 *  02-16-95    bkd     Changed name of release_handler() to disable_handler(),
 *                          which is a better name for what it does in both hw and sim.
 *  07/10/93    jhp     changed setup_cmd() to not try and setup the program for
 *                      running if the specifed procedure is 0.
 *  09/17/92    pk      move act_vti_version to tc_intp_globals.c
 *  09/10/92    pk      declare LWORD act_vti_version and alter setup_tp() to track the
 *                          vti_version of the current tp in act_vti_version for ^Q support
 *  02-06-92    FLB     Altered section of intp which handles ON_HALT and ON_FAULT to
 *                          clear intp_err before recursing so that the dispatch
 *                          routine will not abort.
 *  11-20-91    FLB     Modified routine local_di to use the argument passed to it
 *                          rather than context.cur_fp which seems to be what all
 *                          are passing to it.
 *  10-14-91    FLB     Altered routine setup_cmd such that if there is an active head
 *                          when either on_start or on_load are setup, the head is
 *                          first deactivated in order to ensure that the proper initial
 *                          state is reached before these routines begin execution.
 *                          This eliminates bugs associated with running sequencers
 *                          which normally are never left running when these routines
 *                          are entered.
 *  05-21-91    FLB     Added check_heap to routine setup_tp so that a head-stack
 *                          collision would be detected upon program completion.
 *  04-18-91    AMM     Added calls to set_tip() and clr_tip() which were in
 *                          dispatch() to intp().
 *  04-18-91    AMM     Changed setup_tp() to set the last_su_pcd field of the
 *                          context to achieve the above.
 *  04-17-91    AMM     Removed "intp_err  = STS_OK ;" from intp() since it is 
 *                          done in dispatch().
 *  03-26-91    AMM     Added function cond_clr_brkpts to clear breakpoints
 *                          if they were set by the go_until command.
 *  08-23-89    FLB     Changed setup_cmd to set the head if it is not set prior
 *                          to calling setup_tp.
 *  08-22-89    FLB     Changed routine run to set the current head if there is
 *                          no active head.
 *                      Changed routines run, resume, and go_until to conditionally 
 *                          clear the head.
 *  03-09-89    FLB     Added routines set_tip and clr_tip so that the dispatcher
 *                          can accomplish these functions at the appropriate time.
 *  11-14-88    JTM     Removed dependancy on context.pc by passing in pcb and 
 *                          context.cur_fp by passing in cur_fp to routine local_di.
 */

#include <stdio.h>
#include <string.h>
#include <assert.h>
#include <sys/time.h>

#include "unistd.h"
#include "stdlib.h"
#include "pthread.h"
#include "include/tc_resources.ph"
#include "mtplib/mtp_server.hxx"

#include  "tc/tm_support.hxx"
#include  "mtplib/bswap.h"
#include <sys/types.h>

//#define MTP_TESTING  // Uncomment for debugging printf's 
//#define DEBUG_ACTIVE_SITES  // Uncomment for debugging active sites
//#define SHM_DEBUG

#ifdef UNUSED_CADENCE
//this stores the mtp_call results on stack
const char* cadence_proc_rtos = NULL;
#endif // UNUSED_CADENCE


BOOL VOLATILE SA_POWER_HAS_BEEN_CYCLED = {FALSE} ;          /* SA_POWER Monitor from PPS */




#include "include/tm_reg_defs.h"
#include "include/tc_tm_comm.h"
#include "include/cbus_if.h"
//add this function to check if the given TM is good or hang. Return true if it's OK, otherwise return false.
boolean check_hanging_tm (WORD tmid)
    {
    WORD tm_sts = 0;
    WORD tm_sts_temp = 0;

    //limit check
    if (tmid > TM_MAX_DEVICE_CODE)
        return TRUE; 
    
    DEV_ENT *tm = &(resources.restab[tmid]);
    DEV_ENT *tm_p = tm; //tm pointer

    if (!tm || !tm->here || !tm->loaded) //make sure it's loaded
        return TRUE;

    //for multiple tms, we don't check the entire tms, we check each tm (e.g. instead of tm ap, we check ap1, ap2 etc)
    if (tm->multiple)
        {
        tm_p = tm->next; //get the first one
        }
    
    //printf("\nCheck TM: %s\n", tmid_to_tmname(tm_p->tmid));

    if (using_sim)
        tm_sts = TM_STATUS(tm_p);
    else
    {   
        tm_sts_temp = *(WORD *)((BYTE *) tm_p->base.bptr + STATUS_HS);
        tm_sts = need_swap(tmid) ? SWAPS(tm_sts_temp) : tm_sts_temp;
    }

    //printf("  Status: 0x%4X\n", tm_sts);

    if (tm->tc_based) //tc based tm - differen tm may have different bits (sms_dist, aws, mclk)
        {
        return TRUE; //don't check tc based tm //don't know how to yet
        }
    else //processor based tm
        {
        if (!(tm_sts & TM_RDY_BIT))
            return FALSE;
        else if (!tm->multiple) //single tm just return OK, otherwise falls through
            return TRUE;
        }

    //for multiple tms, if we get here, continue check until we have a hit
    tm_p = tm_p->next;
    while (tm_p)
        {
        //printf("\nCheck TM: %s\n", tmid_to_tmname(tm_p->tmid));

        if (using_sim)
            tm_sts = TM_STATUS(tm_p);
        else
        {
            tm_sts_temp = *(WORD *)((BYTE *) tm_p->base.bptr + STATUS_HS);
            tm_sts = need_swap(tmid) ? SWAPS(tm_sts_temp) : tm_sts_temp;
        }

        //printf("  Status: 0x%4X\n", tm_sts);
        
        if (!(tm_sts & TM_RDY_BIT))
            return FALSE;

        tm_p = tm_p->next;
        }

    return TRUE; //all tms are fine    
    }
