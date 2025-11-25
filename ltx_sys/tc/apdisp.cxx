/*
 *      This source file is the property of LTX Corporation.
 *          Copyright 1984, LTX Corporation, Westwood, MA.
 *
 *  apdisp.c   ---   Action packet and cookie dispatch routines for the TCOS.
 *
 *  Revision History:
 *
 *  12-04-02    son     Alignment project: Removed TCOS-related stuffs
 *  99-04-23    aday    Cadence / Envision speedup project - sun based TC
 *  95-10-16    bnk     SPR 6835 Send reinitialize cookie regardless of SW faults
 *                      in global_ckdisp.
 *  95-08-08    RTP     SPR 7186 Test for fault before sending action packet
 *  03-02-95    bkd     Changed TM_STATUS macro calls to TM_STATUS_WAIT to stop
 *                          polling in simulator.
 *  04-09-93    JHP     Added some cookies to cookie_txt()
 *  03-19-93    JHP     changed ckdisp() to print out the name of the cookie 
 *                      if it is a dp cookie.  Would have added others if had 
 *                      known what they were
 *  08/04/92    pk      FAST WORD *tm -> FAST VOLATILE WORD *tm
 *  10-18-91    FLB     Converted code to be ANSI compliant.
 *  10-04-91    FLB     Used conditional to cancel the merge because it broke the
 *                          tester and there wasn't time to fix it.
 *  09-30-91    FLB     Merged code from sim_apdisp.c into this file such that this
 *                          file now serves both simulator and tcos.
 *                      Removed include of tc_dbg_macros.h since it serves no useful
 *                          purpose.
 *                      Added include of tc_tm_comm.h which helps isolate the TCOS
 *                          and simulator needs at the TM interface.
 *  01-15-91    FLB     Deleted code obsoleted 06-21-89 by FLB.
 *                      Altered debug output in routines map_disp, mckdisp,
 *                          global_apdisp and global_ckdisp to print the
 *                          value of 'vr_get_tm (NO)' when they are aborted.
 *  09-25-90    AMM     Added macro calls to conditionaly compile debug code for final configuration
 *                          Added tc_dbg_macros.h to include list
 *  06-21-89    FLB     Changed routines global_apdisp and global_ckdisp
 *                          to use the new structure for multicast tm lists.
 *                          This involved duplicating code from the mapdisp and mckdisp
 *                          routines in-line since the interface to those routines
 *                          has been changed to match the apdisp and ckdisp routines.
 *                      Obsoleted routines tctm_mckdisp and tctm_mapdisp since the
 *                          new structure of multicast lists makes them unnecessary.
 *  06-06-89    FLB     Added includes of head_util.h and tm_types.h since they
 *                          are now needed by rrt.h.
 *                      Changed second argument to routines apdisp, ckdisp
 *                          from tm base pointer to tm dev_ent pointer so that
 *                          there would no longer be a difference between the
 *                          tc-based dispatchers and the non-tc-based dispatchers.
 *                      Changed second argument to routines mapdisp, mckdisp
 *                          from tm list pointer to tm dev_ent pointer so that
 *                          there would no longer be a difference between the
 *                          tc-based dispatchers and the non-tc-based dispatchers.
 *                      Changed second argument to routines tctm_ckdisp
 *                          from tmid to tm dev_ent pointer so that
 *                          there would no longer be a difference between the
 *                          tc-based dispatchers and the non-tc-based dispatchers.
 *                      Note that routines tctm_mckdisp, tctm_mapdisp, global_apdisp
 *                          and global_ckdisp still take a tm_list since they are
 *                          used differently than the others.
 *  08-01-88    Sumi    Changed IMPORT res_tab [] to *res_tab.
 *  07-28-88    Sumi    Added global_apdisp () and global_ckdisp ()
 *  07-21-88    Sumi    Added special dispatch routines for TC-based TMs:
 *                          tctm_ckdisp, tctm_mckdisp, tctm_mapdisp.
 */
#include <stdio.h>

#include "include/global_opcodes.h"
#include "include/cbus_if.h"
#include "include/tm_reg_defs.h"
#include "include/tc_tm_comm.h"
#include "include/pr_libs.hxx"

#include "include/tm_dma.ph"

#include "include/tc_sts.h"


#include "include/tmid.h"
#include "include/tc_util.h"
#include "include/apdisp.ph"
#include "include/tc_runtimes.ph"
#include "include/tc_setdbg.ph"
 
#include "include/dp_ckytab.h" 
#include "include/tc_businit.ph"


#include "tc/tm_support.hxx"
#include "mtplib/bswap.h"
#include <sys/types.h>
#include "mtplib/HWBusSemaphore.h"
#include <errno.h>
#include <semaphore.h>
#include <sys/ipc.h>
#include <unistd.h>
#include <sys/shm.h>
#include <string.h>
#include <sys/time.h>
#include <pthread.h>
#include <signal.h>

extern BOOL using_sim;

/*-h- VOID apdisp (ap, tm_dev)
 *
 *      WORD    *ap ;          - action packet pointer
 *      DEV_ENT *tm_dev ;      - TM device pointer
 *
 *  Action packet dispatch routine for single non-TC-based TMs.
 *  Sends action packet via DMA.
 */
VOID apdisp 
    (
    WORD         *ap,
    FAST DEV_ENT *tm_dev
    )
    {
    FAST VOLATILE WORD   *tm = tm_dev->base.bptr ;
    LWORD l_len;
    
    HWBusSemaphore sem;
    WORD   tm_sts;

    if (debug_drvr)
        {
        printf ("> apdisp to %s (%d) base = 0x%08tx.\n", 
                tmid_to_tmname (tm_dev->tmid), tm_dev->tmid, (uintptr_t)tm_dev->base.bptr) ;
        if (debug_drvr & 0x02)
            show_ap (ap, "[apdisp]") ; // quick fix. Will be under UNUSED_CADENCE macro
        }

    /* Wait for the TM to be ready for the action pacekt (AP_RDY).  The  command/status
     * register is at the TM's base address.  (Software abort will set "tc_glb_err".)
     */

    if (!using_sim) //tester
        {
        while (!(*tm & AP_RDY_BIT))
            {
            if (evtc_is_resetting || tc_glb_err)
                {
                if (evtc_is_resetting && hanging_tm < 0)
                    {
                    hanging_tm = tm_dev->tmid; //record what tm may be hung
                    pr (P_FILE, ">> User requested reset while waiting for tm %s AP_RDY!\n", tmid_to_tmname(hanging_tm));
                    }
                if (debug_drvr) 
                    {
                    printf ("> Aborted in 'apdisp' waiting for AP_RDY.\n"); 
                    printf ("\tTM base:     0x%tx\n", (uintptr_t)tm_dev->base.bptr);
                    printf ("\tStatus : 0x%x\n", *tm);
                    }
                return ;
                }
            }

        /* Check for evtc being reset, and don't start a tm action if its true */
        
        if (evtc_is_resetting || tc_glb_err)
            {
            if (debug_drvr) 
                {
                printf ("> Aborted in 'apdisp' because of reset in progress, tm was ap_rdy.\n"); 
                printf ("\tTM base:     0x%tx\n", (uintptr_t)tm_dev->base.bptr);
                printf ("\tStatus : 0x%x\n", *tm);
                }
            return ;
            }

        /* Send the action packet via dma.  The first word of the action packet is its
         * length in words.  Handshake when done.
         */     

        /* special case for the TM_LOAD_PINMAP, APK can be greater than 64k */
    
        if ( !(*(ap+1) == TM_LOAD_PINMAP) )
            tm_dma ((tm + (ACTION_PKT_DATA / sizeof(WORD))), ap, *ap) ;
	else
            {
            /* Step past fake size and opcode to get the len */
            memcpy(&l_len, ap + 2, sizeof(l_len)); /* Endianess neutral code */
	    if( need_swap2( TM_SMS ) ) {
		AP_ISWAPL( l_len );
	    }
            tm_dma ((tm + (ACTION_PKT_DATA / sizeof(WORD))), ap, l_len) ;    
	    }

        *tm = AP_SENT ;
   

        if (debug_drvr)
            pr (P_LOG, ">apdisp AP_SENT to tm %d (base 0x%tx).\n", tm_dev->tmid, (uintptr_t)tm_dev->base.bptr);

        }
    else
        {
        while ( !((tm_sts = TM_STATUS_WAIT(tm_dev)) & (AP_RDY_BIT | TM_BAD_BIT)) )
            {
            if (evtc_is_resetting || tc_glb_err)
                {
                if (evtc_is_resetting && hanging_tm < 0)
                    {
                    hanging_tm = tm_dev->tmid; //record what tm may be hung		
                    pr (P_FILE, ">> User requested reset while waiting for tm %s AP_RDY!\n", tmid_to_tmname(hanging_tm));
                    }
                if (debug_drvr)
                    printf (">>Aborted in 'apdisp' awaiting AP_RDY_BIT, tmsts = 0x%04x\n", tm_sts) ;
                return ;
                }
            }
        /* TM_BAD_BIT need not be checked for here since the following code
         * must be prepared for the TM crashing between the AP_RDY_BIT being
         * discovered dispatch completion.
         */
        if (debug_drvr)
            printf ("> apdisp to TM %d; status 0x%04x...\n", tm_dev->tmid, tm_sts) ;

        /* Check for tc_glb_err before sending the action packet.
         * The while loop will not execute if AP_RDY_BIT or TM_BAD_BIT are set.
         * If tc_glb_err == 0 then send the action packet via dma.
         * The first word of the action packet is its length in words.
         * Handshake when done.
         */
        if (!evtc_is_resetting)
            {
            TM_SEND_DATA(tm_dev, ACTION_PKT_DATA, ap, (LCOUNT)(*ap)) ;
            TM_SEND_CMD(tm_dev, AP_SENT) ;
            if (debug_drvr)
                printf (">...apdisp AP_SENT to tm %d.\n", tm_dev->tmid) ;
            }
        }
    }


/*-h- VOID mapdisp (ap, tm_dev)
 *
 *      WORD    *ap ;           - action packet pointer
 *      DEV_ENT *tm_dev ;       - TM device pointer
 *
 *  Action packet dispatch routine for multiple TMs.
 */
VOID mapdisp 
    (
    WORD    *ap,
    DEV_ENT *tm_dev
    )
    {
    MC_LIST_MEMBER *tm_list = tm_dev->base.mlst ;

    HWBusSemaphore sem;

    if (debug_drvr)
        {
        printf ("> mapdisp to tm_list 0x%txl.\n", (uintptr_t)tm_list) ;
        if (debug_drvr & 0x02)
            show_ap (ap, "[mapdisp]") ;
        }

    if (using_sim) //simulator code
        {
        if (!evtc_is_resetting && !tc_glb_err)
            global_apdisp(ap, tm_list);
        return;
        }
    

    //tester code
    /* Wait for all tm's in the list to be ready for the action packet (AP_RDY).
     * The tm's are selected to vector to handshake for ap_rdy.  (Software abort 
     * will set `tc_glb_err`.)
     */

#ifdef M64BIT_UNUSED_CODE
    while (0)
        {
        if (evtc_is_resetting || tc_glb_err)
            {
            if (evtc_is_resetting && hanging_tm < 0)
                {
                hanging_tm = tm_dev->tmid; //record what tm may be hung		
                pr (P_FILE, ">> User requested reset while waiting for tm %s AP_RDY!\n", tmid_to_tmname(hanging_tm));
                }
            if (debug_drvr) 
                pr (P_LOG, "> Aborted in 'mapdisp' waiting for AP_RDY (0x%x).\n", 0) ; 
            return ;
            }
        }
#endif // M64BIT_UNUSED_CODE

    /* Check again to make sure we're not in a reset, with the tm's ready */
    if (evtc_is_resetting || tc_glb_err)
        {
        if (debug_drvr) 
            pr (P_LOG, "> Aborted in 'mapdisp' due to reset in progress, tm was AP_RDY (0x%x).\n", 0) ; 
        return ;
        }
    
/* Send the action packet.  The first word of the action packet is its length in
 * words.  Handshake when done.
 */
    tm_dma ((WORD *)(uintptr_t)(lbif_regs[MULTICAST_BASE] + ACTION_PKT_DATA), ap, *ap) ; // quick fix. Will be under UNUSED_CADENCE macro
    *(WORD *)(uintptr_t)(lbif_regs[MULTICAST_BASE] + COMMAND_REG) = AP_SENT ;

    }


/*-h- VOID ckdisp (cookie, tm_dev)
 *
 *      WORD     cookie ;          - cookie to send
 *      DEV_ENT *tm_dev ;          - TM device pointer
 *
 *  Transmit cookie routine.
 */
VOID ckdisp 
    (
    WORD       cookie,
    DEV_ENT   *tm_dev
    )
    {
    FAST VOLATILE WORD *tm = tm_dev->base.bptr ;
    
    HWBusSemaphore sem;

    WORD    tm_sts;

    if (debug_drvr | debug_pload_test)
        {
        debug_pf ("ckdisp: cookie = %s, to %s (%d) base = 0x%08x.\n",
                cookie_txt (cookie), tmid_to_tmname (tm_dev->tmid),  
                tm_dev->tmid, tm_dev->base.bptr) ;
        }

    /* Wait for the tm to be ready for the cookie  (COOK_RDY).  The command/status
 * register is at the tm's base address.  (Software abort will set `tc_glb_err`.)
 */
    while (using_sim ? (!((tm_sts = TM_STATUS_WAIT(tm_dev)) & (COOK_RDY_BIT | TM_BAD_BIT))) : (!(*tm & COOK_RDY_BIT)))
        {
        if (evtc_is_resetting || tc_glb_err)
            {
            if (evtc_is_resetting && hanging_tm < 0)
                {
                hanging_tm = tm_dev->tmid; //record what tm may be hung		
                pr (P_FILE, ">> User requested reset while waiting for tm %s COOKIE_RDY!\n", tmid_to_tmname(hanging_tm));
                }
            if (debug_drvr) 
                {
                printf ("> Aborted in 'ckdisp' waiting for COOK_RDY.\n") ; 
                printf ("\tTM base:     0x%tx\n", (uintptr_t)tm_dev->base.bptr) ; 
                printf ("\tStatus : 0x%x\n", *tm) ; 
                }
            return ;
            }
        }

    /* Check for reset being in progress and abort if it is */
    if (evtc_is_resetting || tc_glb_err)
            {
            if (debug_drvr) 
                {
                printf ("> Aborted in 'ckdisp' due to reset in progress, tm was COOK_RDY.\n") ; 
                printf ("\tTM base:     0x%tx\n", (uintptr_t)tm_dev->base.bptr) ; 
                printf ("\tStatus : 0x%x\n", *tm) ; 
                }
            return ;
            }

    if (using_sim) //simulator
        {
        if (!evtc_is_resetting && !tc_glb_err)
            TM_SEND_CMD(tm_dev, (COOKIE_MODE | (cookie & CODE_MASK)) );
        }
    else //tester
        {
        *tm = COOKIE_MODE | (cookie & CODE_MASK) ;
        }
    }


/*-h- VOID mckdisp (cookie, tm_dev)
 *
 *      WORD     cookie ;   - cookie to send
 *      DEV_ENT *tm_dev ;   - TM device pointer
 *
 *  Transmits cookie to multiple tm.
 */
VOID mckdisp 
    (
    WORD     cookie,
    DEV_ENT *tm_dev
    )
    {
    MC_LIST_MEMBER *tm_list = tm_dev->base.mlst ;
    
    HWBusSemaphore sem;

    if (debug_drvr | debug_pload_test)
        {
        debug_pf ("mckdisp: cookie = %s, tm_list = 0x%08tx.\n",
                cookie_txt (cookie), (uintptr_t)tm_list ) ;
        }

    //simulator code
    if (using_sim)
        {
        if (!evtc_is_resetting && !tc_glb_err)
            global_ckdisp (cookie, tm_list, NO);
        return;
        }

    //tester code
/* Wait for all tm's in the list to be ready for the cookie (COOK_RDY).  (Software
 * abort will set `tc_glb_err`.)
 */

#ifdef M64BIT_UNUSED_CODE
    while (0) 
        {
        if (evtc_is_resetting || tc_glb_err)
            {
            if (evtc_is_resetting && hanging_tm < 0)
                {
                hanging_tm = tm_dev->tmid; //record what tm may be hung		
                pr (P_FILE, ">> User requested reset while waiting for tm %s COOKIE_RDY!\n", tmid_to_tmname(hanging_tm));
                }
            if (debug_drvr) 
                pr (P_LOG, "> Aborted in 'mckdisp' waiting for COOK_RDY (0x%x).\n", 0) ; 
            return ;
            }
        }
#endif // M64BIT_UNUSED_CODE

    /* Check for reset being in progress and abort if it is */
    if (evtc_is_resetting || tc_glb_err)
            {
            if (debug_drvr) 
                pr (P_LOG, "> Aborted in 'mckdisp' due to reset in progress, tm was COOK_RDY.\n") ; 
            return ;
            }

    /* Send the cookie.
     */
    *(WORD *)(uintptr_t)(lbif_regs[MULTICAST_BASE] + COMMAND_REG) = COOKIE_MODE | (cookie & CODE_MASK) ; // quick fix. Will be under UNUSED_CADENCE macro

    }


/*-h- VOID tctm_ckdisp (cookie, tm_dev)
 *
 *      WORD     cookie ;       - Cookie to send
 *      DEV_ENT *tm_dev ;
 *
 *  this routine sends a cookie to a TC-based TM by inserting the cookie
 *  into an action packet.  The action packet is sent with the global
 *  'execute cookie' opcode.
 */
VOID tctm_ckdisp 
    (
    WORD     cookie,
    DEV_ENT *tm_dev
    )
    {
    static WORD ap[4] = {4, TM_EXEC_COOKIE, 0, TM_EOAP} ;
    if (debug_drvr | debug_pload_test)
        {
        debug_pf ("tctm_ckdisp: cookie = %s, to %s (%d).\n",
                cookie_txt (cookie), tmid_to_tmname (tm_dev->tmid),  
                tm_dev->tmid) ;
        }

    HWBusSemaphore sem;

    ap[2] = cookie ;

    /* no Bi-Endian swap since it is for TC-based TMs */
    (*(tm_dev->apdisp))(ap, tm_dev) ;

    }


/*-h- VOID global_apdisp (ap, tm_list)
 *
 *      WORD           *ap ;        - action packet to send
 *      MC_LIST_MEMBER *tm_list ;   - Multicast TM list
 *
 *  This routine sends the specified action packet to the TMs in the list.
 *  The TM list must be a hardware multicast list, null-terminated (WORD),
 *  followed by a list of TC-based TM DEV_ENTs, also null-terminated.
 */
VOID global_apdisp 
    (
    WORD            *ap,
    MC_LIST_MEMBER  *tm_list
    )
    {
    HWBusSemaphore sem;

    if (debug_drvr)
        {
        printf ("> global_apdisp to tm_list 0x%txl.\n", (uintptr_t)tm_list) ;
        if (debug_drvr & 0x02)
            show_ap (ap, "[global_apdisp]") ;
        }
    if (tm_list->tc_tm != NULL) /* There are external TMs in the list */
        {
        if (using_sim)
            {
            /* simulator */
            printf (">>global_apdisp: Hardware TMs found in MC_LIST, not allowed in SIM.\n");
            gen_fault(TC_BAD_MC_LIST, NO);
            return;
            }
        else //hardware
            {
            /* Wait for all tm's in the list to be ready for the action packet (AP_RDY).
             * The tm's are selected to vector to handshake for ap_rdy.  (Software abort 
             * will set `tc_glb_err`.)
             */

#ifdef M64BIT_UNUSED_CODE
            while (0)
                {
                if (evtc_is_resetting || tc_glb_err)
                    {
                    if (evtc_is_resetting && hanging_tm < 0)
                        {
                        hanging_tm = tm_list->tc_tm->tmid; //record what tm may be hung		
                        pr (P_FILE, ">> User requested reset while waiting for tm %s AP_RDY!\n", tmid_to_tmname(hanging_tm));
                        }
                    if (debug_drvr) 
                        printf ("> Aborted in 'global_apdisp' waiting for AP_RDY (0x%x).\n", 0) ; 
                    return ;
                    }
                }
#endif // M64BIT_UNUSED_CODE

            /* Check for a reset in progress, even though tms are ready */
            if (evtc_is_resetting || tc_glb_err)
                {
                if (debug_drvr) 
                    printf ("> Aborted in 'global_apdisp' due to reset in progress, tm was AP_RDY (0x%x).\n", 0) ; 
                return ;
                }
            
            /* Send the action packet.  The first word of the action packet is its length in
             * words.  Handshake when done.
             */
            tm_dma ((WORD *)(uintptr_t)(lbif_regs[MULTICAST_BASE] + ACTION_PKT_DATA), ap, *ap) ; // quick fix. Will be under UNUSED_CADENCE macro
            *(WORD *)(uintptr_t)(lbif_regs[MULTICAST_BASE] + COMMAND_REG) = AP_SENT ;
            }
        }

/* Now find the start of the TC-based TM list
 */
    while (tm_list->tc_tm != NULL)
        tm_list++ ;
/* Index past the NULL terminator
 */
    tm_list++ ;

/* Now send the ap to all TMs in this section of the list.
 */
    while (tm_list->tc_tm != NULL)
        {
        ( *((tm_list->tc_tm)->apdisp) )(ap, tm_list->tc_tm) ;
        tm_list++ ;
        }

    }


/*-h- LWORD global_ckdisp (cookie, tm_list, wait)
 *
 *      WORD            cookie ;    - cookie to send
 *      MC_LIST_MEMBER  *tm_list ;  - multicast TM list
 *      BOOL            wait ;      - whether to wait until processed
 *
 *  This routine sends a cookie to the TMs in the list.  The TM list must
 *  be a null-terminated hardware multicast list followed by a list of
 *  TC-based TM DEV_ENTs, also null-terminated.  If the wait option is specified,
 *  it will wait until all the TMs assert the COOK_RDY_BIT after receiving
 *  the cookie.
 *  While (wait for TMs' COOKY_RDY)
 *      If (interpreter error found) Then
 *          If (the cookie is the reinitialize cookie) Then
 *             save the fault
 *             clear tc_glb_err so that the reinitialize cookie can be processed
 *          Else
 *             return
 *          Endif
 *      Endif
 *  Endwhile
 *  Send the cookie to all external TMs
 *  Send the cookie to all TC-based TMs
 *  If (wait option is TRUE and no faults) Then
 *     wait for COOK_RDY_BIT from all TMs
 *  Endif
 *  If (any previous faults) Then
 *     restore fault to tc_glb_err
 *  Endif
 *
 */
VOID global_ckdisp 
    (
    WORD            cookie,
    MC_LIST_MEMBER  *tm_list,
    BOOL            wait
    )
    {

    LWORD           temp_tc_glb_err = STS_OK;  /* Temporary storage for tc_glb_err */
    
    HWBusSemaphore sem;

    if (debug_drvr | debug_pload_test)
        {
        debug_pf ("global_ckdisp: cookie = %s, tm_list = 0x%08tx.\n",
                cookie_txt (cookie),(uintptr_t)tm_list ) ;
        }

    if (tm_list->tc_tm != NULL) /* There are external TMs in the list */
        {

        if (using_sim)
            {
            /* simulator */
            printf (">>global_ckdisp: Hardware TMs found in MC_LIST, not allowed in SIM.\n");
            gen_fault(TC_BAD_MC_LIST, NO);
            return;
            }
        else
            {
            /* Wait for all tm's in the list to be ready for the cookie (COOK_RDY).  (Software
             * abort will set `tc_glb_err`.)
             */
#ifdef M64BIT_UNUSED_CODE
            while (0) 
                {
                if (evtc_is_resetting || tc_glb_err)
                    {
                    if (evtc_is_resetting && hanging_tm < 0)
                        {
                        hanging_tm = tm_list->tc_tm->tmid; //record what tm may be hung
                        pr (P_FILE, ">> User requested reset while waiting for tm %s COOKIE_RDY!\n", tmid_to_tmname(hanging_tm));
                        }
                    if (cookie == CK_REINITIALIZE)
                        {
                        /* Temporarily clear out tc_glb_err and execute the reinitialize cookie */
                        /* regardless of any faults.  tc_glb_err will be restored later so that */
                        /* any faults will be correctly reported.                             */
                    
                        temp_tc_glb_err = tc_glb_err;
                        tc_glb_err = STS_OK;  
                        if (debug_drvr) printf ("Sending reinitialize cookie in spite of fault\n") ; 
                        }
                    else
                        {
                        /* If not the reinitialize cookie, abort cookie processing */
                        if (debug_drvr) 
                            printf ("> Aborted in 'global_ckdisp' waiting for COOK_RDY (0x%x).\n", 0) ; 
                        return ;
                        }
                    }
                }
#endif // M64BIT_UNUSED_CODE

            /* process reset even if tm's are ck_rdy */
            
            if (evtc_is_resetting || tc_glb_err)
                {
                if (cookie == CK_REINITIALIZE)
                    {
                    /* Temporarily clear out tc_glb_err and execute the reinitialize cookie */
                    /* regardless of any faults.  tc_glb_err will be restored later so that */
                    /* any faults will be correctly reported.                             */
                    
                    temp_tc_glb_err = tc_glb_err;
                    tc_glb_err = STS_OK;  
                    if (debug_drvr) printf ("Sending reinitialize cookie in spite of fault or reset\n") ; 
                    }
                else
                    {
                    /* If not the reinitialize cookie, abort cookie processing */
                    if (debug_drvr) 
                        printf ("> Aborted in 'global_ckdisp' due to reset in progress or fault, tm was COOK_RDY (0x%x).\n", 0) ; 
                    return ;
                    }
                }
            
            /* Send the cookie.
             */
            *(WORD *)(uintptr_t)(lbif_regs[MULTICAST_BASE] + COMMAND_REG) = COOKIE_MODE | (cookie & CODE_MASK) ; // quick fix. Will be under UNUSED_CADENCE macro
            }
        }
    
/* Now find the start of the TC-based TM list
 */
    while (tm_list->tc_tm != NULL)
        tm_list++ ;
/* Index past the NULL terminator
 */
    tm_list++ ;

/* Now send the cookie to all TMs in this section of the list.
 */
    while (tm_list->tc_tm != NULL)
        {
        if (using_sim)
            {
            /* Repeat this cookie check since the simulator does not execute the  */
            /* previous check as it is excluded by the preprocessor.              */

            if ( (cookie == CK_REINITIALIZE) && (tc_glb_err != STS_OK) )
                {
                /* Temporarily clear out tc_glb_err and execute the reinitialize cookie */
                /* regardless of any faults.  tc_glb_err will be restored later so that */
                /* any faults will be correctly reported.                             */

                temp_tc_glb_err = tc_glb_err;
                tc_glb_err = STS_OK;
                }
            } 

        if ((tm_list->tc_tm)->ckdisp != (DEV_CKDISP_FCT_PTR)NULL)
            ( *((tm_list->tc_tm)->ckdisp) )(cookie, tm_list->tc_tm) ;
        else
            tctm_ckdisp (cookie, tm_list->tc_tm) ;
        tm_list++ ;
        }

/* Now wait for the external TMs to complete their cookie processing
 */
    if (wait && !evtc_is_resetting && !tc_glb_err)
        {
        if (using_sim)
            {
            if (debug_drvr)
                printf (">global_ckdisp: skipping requested wait.\n");
            }
        else
            {
#ifdef M64BIT_UNUSED_CODE
            while (0)
		{
		if (evtc_is_resetting || tc_glb_err)
		    {
                    if (evtc_is_resetting && hanging_tm < 0)
                        {
                        hanging_tm = tm_list->tc_tm->tmid;
                        pr (P_FILE, ">> User requested reset while waiting for tm %s COOKIE_RDY!\n", tmid_to_tmname(hanging_tm));
                        }
                    break;
		    }
		}  
#endif // M64BIT_UNUSED_CODE
	    }
        }
/* Now restore any previous faults so that they will be reported to the user */
    if (temp_tc_glb_err != STS_OK)
        {
        tc_glb_err = temp_tc_glb_err;
        }

    }

/*-h-   TEXT *cookie_txt (INT val)  
 * 
 *      INT         val         - cookie 
 *  
 *      Returns a textual description of the specified cookie 
 */

const char *cookie_txt (INT val)
{
    static TEXT  msg[10];

    switch (val)
        {
        case DP_IMG_HDR:           return ("IMG_HDR");
        case DP_PAT_HDR:           return ("PAT_HDR");
        case DP_WCM_A_LD:          return ("WCM_A_LD");
        case DP_WCM_B_LD:          return ("WCM_B_LD");
        case DP_TEACH_LD:          return ("TEACH_LD");
        case DP_CPM_UCODE_LD:      return ("CPM_UCODE_LD");
        case DP_CPM_A_LD:          return ("CPM_A_LD");
        case DP_CPM_B_LD:          return ("CPM_B_LD");
        case DP_DPM_UCODE_LD:      return ("DPM_UCODE_LD");
        case DP_SPGS_UCODE_LD:     return ("SPGS_UCODE_LD");
        case DP_SPGR_UCODE_LD:     return ("SPGR_UCODE_LD");
        case DP_SPGS_OBLK_LD:      return ("SPGS_OBLK_LD");
        case DP_SPGR_OBLK_LD:      return ("SPGR_OBLK_LD");
        case DP_VMS20_UCODE_LD:    return ("VMS20_UCODE_LD");
        case DP_VMS20_OBLK_LD:     return ("VMS20_OBLK_LD");
        case DP_VMS20_INPUT_LD:    return ("VMS20_INPUT_LD");
        case DP_VMS8_UCODE_LD:     return ("VMS8_UCODE_LD");
        case DP_VMS8_OBLK_LD:      return ("VMS8_OBLK_LD");
        case DP_VMS8_INPUT_LD:     return ("VMS8_INPUT_LD");
        case DP_VMS8_MEASURE_LD:   return ("VMS8_MEASURE_LD");
        case DP_DPM_A_LD:          return ("DPM_A_LD");
        case DP_DPM_B_LD:          return ("DPM_B_LD");
        case DP_LOAD_END:          return ("LOAD_END");
        case DP_ABORT_PAT_LOAD:    return ("ABORT_PAT_LOAD");
        case DP_DSP56000_LD:       return ("DSP56000_LD");
        case DP_FAST_SEQ_LD:       return ("FAST_SEQ_LD");
        case DP_SMART_SEQ_LD:      return ("SMART_SEQ_LD");
        case DP_SMART_TBL_LD:      return ("SMART_TBL_LD");
        case DP_VMS_CAL_LOAD:      return ("VMS_CAL_LOAD");
        case DP_REQUEST_MEMORY:    return ("REQUEST_MEMORY");
        case DP_ALLOC_WCM:         return ("ALLOC_WCM"); 
        case DP_FREE_WCM:          return ("FREE_WCM");
        default:
            sprintf (msg, "%d", val);
            return (msg);
        }
}

