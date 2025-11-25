/*
** pm_ss_ops.c    -- PaceMaker driver stored state code.
**
**   This source file is the property of LTX Corporation.
**             Copyright 1986-1994, LTX Corporation
**
** Revision History:
**
**  00-12-06    ll      SPR LTXun14338 - The driver wasn't releasing all TC memory when stored
**                      state size was set to 0.
**  99-05-19	aday	Cadence / Envision speedup project
**  99-02-26    cheil   Removed check for alloted hardware in get_ss_mask.
**  98-04-16    cheil   Fixed bug that didn't load state PM to/from DUT in
**                      the simulator if "load pm state" was used without
**                      qualifiers.
**  96-08-07    rtp     SPR#8519 Test for state active and do not restore
**                          an inactive i.e. unstored state
**  07-27-94    RTP     SPR 5421 pass tm_id to tc_tm_state
**  06-28-94    bkd     Removed annoying nested comment from get_ss_mask().
**  12-10-91    FLB     Changed to be ANSI compliant.
**  02-21-91    FLB     Changed masks for Clock Generator state resources such that they
**                          match those used for resource allocations.
**                      Added code in routine get_ss_mask to protect against using 
**                          resources which were not allocated.
**  01-15-91    FLB     Changed routine pm_store_state such that
**                              cpw (sizeof(PM_SSTATE_TYPE), state, &(shadow_ptr->cur_state)) ;
**                          is now
**                              cpw (sizeof(PM_SSTATE_TYPE), &(shadow_ptr->cur_state), state) ;
**                          because the arguments were backwards.
**  09-27-90    AMM     Added macro calls to conditionaly compile debug code for final configuration
**                          Added tc_dbg_macros.h to include list
**  09-21-90    FLB     Created file and routines to implement stored states.
*/

#include  <stdio.h>

#include "include/ltx_std.h"
#include "include/tc_dbg_macros.h"
#include "include/head_util.h"
#include "include/tc_tm_ss.h"
#include "include/pm_defs.h"      
#include "include/pm_status_page.h"
#include "include/pm_data.h"
#include "include/pm_macros.h"
#include "include/global_opcodes.h"
#include "include/pm_opcodes.h"
#include "include/status.h"
#include "include/tc_sts.h"
#include "include/pm_sts.h"
#include "include/dut_mux.h"
#include "include/tm_types.h"
#include "include/rrt.h"
#include "include/tc_util.h"
#include "include/pm_bidir.ph"
#include "include/pm_cg_states.ph"
#include "include/pm_global_data.ph" 
#include "include/pm_states.ph"
#include "include/tc_mm.h"
#include "include/tc_setdbg.ph"
#include "include/tc_tm_ss.ph"
#include "include/pm_ss_ops.ph"
#include "include/tc_pr.h"
#include "include/tc_main.ph"

/*
** The following definitions are private to the routines below.
** They are used for encoding/decoding data in the ss action packets.
*/
#define PM_SS_LINES_MASK    PM_ALL_LINES_MASK

#define PM_SS_CG_SHIFT      8

#define PM_SS_PLL_MASK      (PM_PLL_RES_BIT << PM_SS_CG_SHIFT)
#define PM_SS_DDS1_MASK     (PM_DDS1_RES_BIT << PM_SS_CG_SHIFT)
#define PM_SS_DDS2_MASK     (PM_DDS2_RES_BIT << PM_SS_CG_SHIFT)
#define PM_SS_CG_REF_MASK   (PM_CG_REF_RES_BIT << PM_SS_CG_SHIFT)

#define PM_SS_FM_DUT_MASK   0x1000
#define PM_SS_TO_DUT_MASK   0x2000

#define PM_SS_DDS_MASK      (PM_SS_DDS1_MASK   | PM_SS_DDS2_MASK)
#define PM_SS_CG_MASK       (PM_SS_CG_REF_MASK | PM_SS_DDS_MASK | PM_SS_PLL_MASK)
#define PM_SS_DUT_MASK      (PM_SS_TO_DUT_MASK | PM_SS_FM_DUT_MASK)
#define ENTIRE_PM_STATE     (PM_SS_LINES_MASK  | PM_SS_CG_MASK  | PM_SS_DUT_MASK)
/*
** For unifying TC simulator and tester libraries
*/
extern BOOL using_sim;

/*
static LWORD worst_status 
    (
    LWORD  sts1,
    LWORD  sts2
    );
 */
static WORD get_ss_mask ( VOID );

                                                  
/* WARNING: THE ENTIRE FOLLOWING ROUTINE HAS BEEN COMMENTED OUT BY SOMEONE */
/*-h- static LWORD worst_status (sts1, sts2)
 *
 *      FAST LWORD  sts1;
 *      FAST LWORD  sts2;
 *
 * returns the more severe status of the two passed in.  
 * This routine is meant to help witht he updating of status so that the final outcome
 * the the worst one returned after evaluating the various resource sets.  The
 * expected statuses in order from good to bad are:
 * 
 *      STS_OK, PM_RES_IN_USE, PM_REQ_RES_MISSING, PM_BAD_APK
 * 
 *      All other statuses are considered worst that these.
static LWORD worst_status (LWORD sts1, LWORD sts2)
    {
    FAST LWORD  status;

    switch (sts1)
        {
        case STS_OK:
            status = sts2;
            break;
        case PM_REQ_RES_IN_USE:
            if (sts2 != STS_OK)
                status = sts2;
            else
                status = sts1;
            break;
        case PM_REQ_RES_MISSING:
            switch (sts2)
                {
                case STS_OK:
                case PM_REQ_RES_IN_USE:
                    status = sts1;
                    break;
                default:
                    status = sts2;
                    break;
                }
            break;
        default:
            status = sts1;
            break;
        }
    return (status);
    }
*/
                                        

/*-h- LWORD pm_allot_ss ()
**
** This function takes the next word in the action packet as the number of states
** to allot.
*/
LWORD pm_allot_ss (VOID)
    {
    FAST PM_SHADOW_TYPE    *shadow_ptr = cur_pm_data_ptr->shadow_ptr ;
    FAST WORD               state_count ;
    FAST LWORD              status     = STS_OK ;
    FAST TC_TM_SS_T        *ss_table ;

    Announce_PM_OP("pm_allot_ss");

    state_count  = (*((WORD *)pm_apk_ptr));
    pm_apk_ptr  += sizeof(WORD);  

    if (state_count > PM_MAX_STATES)
        {
        status = PM_BAD_USE_STATES ;
        }
    else
        {
        if (shadow_ptr->ss_table_ptr != NULL)
            {
            tcfree(shadow_ptr->ss_table_ptr) ;
            shadow_ptr->ss_table_ptr = NULL ;
            }

	ss_table = NULL;
	if ( state_count > 0 )
	    {
	    ss_table = allot_tc_tm_ss_tbl(sizeof(PM_SSTATE_TYPE), state_count) ;
	    }

        DEBUG_CODE( if (DBG_PM_RESOURCES) )
            {
            DEBUG_CODE( pr (P_LOG,"      allotted %d states at 0x%08lx\n", state_count, (LWORD)ss_table); )
            }
    
	if( state_count > 0 )
	    {
	    if (ss_table == NULL)
		{                               /* error occurred allocating table */
		status = TC_OUT_OF_MEMORY ;
		}
	    else
		{
		shadow_ptr->ss_table_ptr = ss_table ;
		init_tc_tm_ss_table (ss_table, &(cur_pm_data_ptr->initial_state)) ;
		}
	    }
        }
    DEBUG_CODE( if (DBG_PM_RESOURCES) )
        {
        DEBUG_CODE( pr (P_LOG,"  pm_allot_ss returning status 0x%08lx\n", status) ; )
        }

    return (status);
    }       


/*-h- static WORD get_ss_mask ()
**
** This function gets the stored state mask from the action packet and returns the
** bit-mapped set of hardware which the stored state action is to operate upon.
** None is returned if there is a problem, the fault is placed in the DEV_ENT's
** flt_code field.
*/
static WORD get_ss_mask (VOID)
    {
    FAST PM_SHADOW_TYPE  *shadow_ptr = cur_pm_data_ptr->shadow_ptr ;
    FAST WORD             dev_flag ;
    FAST WORD             ss_mask = 0;
         WORD             temp ;


    /* get first hardware device flag */
    dev_flag = *((WORD *)pm_apk_ptr) ;
    pm_apk_ptr += sizeof(WORD) ;

    if (dev_flag == PM_ALL_HW_DEV)
        {               /* empty list means entire state */
        ss_mask = ENTIRE_PM_STATE;
        }
    else
        {
        while (dev_flag != 0) /* not at end of list */
            {
            switch (dev_flag)
                {
                case PM_PLL_DEV:
                    ss_mask |= PM_SS_PLL_MASK ;
                    break ;
                case PM_DDS1_DEV:
                    ss_mask |= PM_SS_DDS1_MASK ;
                    break ;
                case PM_DDS2_DEV:
                    ss_mask |= PM_SS_DDS2_MASK ;
                    break ;
                case PM_DDS_DEV:
                    ss_mask |= PM_SS_DDS_MASK ;
                    break ;
                case PM_LINE_DEV:
                    temp   = *((WORD *)pm_apk_ptr) ; /* get size of line set */
                    pm_apk_ptr += sizeof(WORD) ;
                    
                    if ((temp < 1) || (temp > PM_MAX_LINES))
                        {
                        cur_pm_dev_ptr->flt_code = PM_BAD_LINE_NUM ;
                        return (0) ;
                        }
                    else
                        {
                        temp   = *((WORD *)pm_apk_ptr) ; /* get set of lines */
                        pm_apk_ptr += sizeof(WORD) ;
                                                    /* set mask removing any garbage */
                        ss_mask |= (temp & PM_SS_LINES_MASK) ;
                        }
                    break ;
                case PM_REF_DEV:
                    ss_mask |= PM_SS_CG_REF_MASK ;
                    break ;
                case PM_DUT_DEV:
                    ss_mask |= PM_SS_DUT_MASK ;
                    break ;
                case PM_TO_DUT_DEV:
                    ss_mask |= PM_SS_TO_DUT_MASK ;
                    break ;
                case PM_FROM_DUT_DEV:
                    ss_mask |= PM_SS_FM_DUT_MASK ;
                    break ;
                default:
                    cur_pm_dev_ptr->flt_code = PM_BAD_APK ;
                    return (0) ;
                }
                    /* get next hardware device flag */
            dev_flag = *((WORD *)pm_apk_ptr) ;
            pm_apk_ptr += sizeof(WORD) ;
            }
        }
    return (ss_mask) ;
    }                     


/*-h- LWORD pm_store_state ()
**
** This function takes the next word in the action packet as the state number to store
** and gets the state from the table, then passes the states to be moved to the generic
** routines for moving states.
*/
LWORD pm_store_state (VOID)
    {
    FAST PM_SHADOW_TYPE  *shadow_ptr = cur_pm_data_ptr->shadow_ptr ;
    FAST PM_SSTATE_TYPE  *state ;
    FAST WORD             state_num ;
    FAST LWORD            status = STS_OK ;
         WORD             state_mask ;
         WORD             line_set ;

    Announce_PM_OP("pm_store_state") ;

    state_num  = (*((WORD *)pm_apk_ptr)) ;
    pm_apk_ptr += sizeof(WORD);


    /* If Stored states for PM have not been allocated, but we are attempting to store a 
       system state, we now set PM states to PM_MAX_STATES size per SPR LTXun25474*/

    if (shadow_ptr->ss_table_ptr == NULL)	 
        {  		 
        WORD        state_size = PM_MAX_STATES;
        FAST BYTE   *pm_apk_ptr_temp; 
	   
        pm_apk_ptr_temp = pm_apk_ptr;
        pm_apk_ptr = (BYTE*) &state_size;
        pm_allot_ss ();
        pm_apk_ptr = pm_apk_ptr_temp;
        }


    state = (CAST_OK PM_SSTATE_TYPE *) tc_tm_state (shadow_ptr->ss_table_ptr, state_num, TM_PACEMAKER) ;
    if (state == NULL)
        {
        status = tc_glb_err ;
        }
    else if ((state_mask = get_ss_mask()) == 0)
        {
        status = cur_pm_dev_ptr->flt_code ;
        }
    else
        {
        state->active = YES;
        if (state_mask == ENTIRE_PM_STATE)
            {
            cpw (sizeof(PM_SSTATE_TYPE), &(shadow_ptr->cur_state), state) ;
            }
        else    /* move the portions of the state according to the mask values */
            {
            if ((state_mask & PM_SS_DUT_MASK) == PM_SS_DUT_MASK)
                {
                state->dut_mux_shadow = shadow_ptr->cur_state.dut_mux_shadow ;
                }
            else if ((state_mask & PM_SS_DUT_MASK) == PM_SS_TO_DUT_MASK)
                {
                state->dut_mux_shadow &= ~PDM_IN_MASK ;
                state->dut_mux_shadow |= (shadow_ptr->cur_state.dut_mux_shadow & ~PDM_IN_MASK) ;
                }
            else if ((state_mask & PM_SS_DUT_MASK) == PM_SS_FM_DUT_MASK)
                {
                state->dut_mux_shadow &= ~PDM_OUT_MASK ;
                state->dut_mux_shadow |= (shadow_ptr->cur_state.dut_mux_shadow & ~PDM_OUT_MASK) ;
                }

            line_set = (state_mask & PM_SS_LINES_MASK) ;
            if (line_set != 0)
                {
                store_clk_state  (line_set, state) ;
                store_gate_state (line_set, state) ;
                store_bidir_state(line_set, state) ;
                }
            if (((state_mask & PM_SS_TO_DUT_MASK) != 0)
                    && ((line_set & PDM_DRIVEN_LINE_SET(state->dut_mux_shadow)) == 0)
               )
                {                       /* dut driven line bidir info not stored above */
                store_bidir_state (PDM_DRIVEN_LINE_SET(state->dut_mux_shadow), state) ;
                }

            if ((state_mask & PM_SS_CG_REF_MASK) != 0)
                {
                store_cg_ref_state(state) ;
                }
            if ((state_mask & PM_SS_DDS_MASK) != 0)
                {
                store_dds_ref_state(state) ;
                
                if ((state_mask & PM_SS_DDS_MASK) == PM_SS_DDS_MASK)
                    {
                    store_dds_state(PM_DDS_DEV, state) ;
                    }
                else if ((state_mask & PM_SS_DDS_MASK) == PM_SS_DDS1_MASK)
                    {
                    store_dds_state(PM_DDS1_DEV, state) ;
                    }
                else if ((state_mask & PM_SS_DDS_MASK) == PM_SS_DDS2_MASK)
                    {
                    store_dds_state(PM_DDS2_DEV, state) ;
                    }
                }
            if ((state_mask & PM_SS_PLL_MASK) != 0)
                {
                store_pll_state(state) ;
                }
            }
        }
    return (status) ;
    }
                             

/*-h- LWORD pm_restore_state ()
**
** This function takes the next word in the action packet as the state number to 
** restore and gets the state from the table, then passes the states to be restored 
** to the generic routines for loading states.
** Restore order is: DUT, REF's, LINES (bidir, gate_events, clocks), DDSs, PLL.
*/
LWORD pm_restore_state (VOID)
    {
    FAST PM_STRING          *pm         = cur_pm_ptr;
    FAST PM_SHADOW_TYPE  *shadow_ptr = cur_pm_data_ptr->shadow_ptr ;
    FAST PM_SSTATE_TYPE  *state ;
    FAST WORD             state_num ;
    FAST LWORD            status     = STS_OK ;
         WORD             state_mask ;
         WORD             line_set ;
         WORD             dut_line ;

    Announce_PM_OP("pm_restore_state") ;

    state_num  = (*((WORD *)pm_apk_ptr)) ;
    pm_apk_ptr += sizeof(WORD);

    state = (CAST_OK PM_SSTATE_TYPE *) tc_tm_state (shadow_ptr->ss_table_ptr, state_num, TM_PACEMAKER) ;

    if ( state == NULL )
        status = tc_glb_err ;
    else if ( state->active == NO )
        status = PM_INACTIVE_STATE ;
    else if ((state_mask = get_ss_mask()) == 0)
        {
        status = cur_pm_dev_ptr->flt_code ;
        }
    else    /* restore the portions of the state according to the mask values */
        {
                    /* DUT */
        if ((state_mask & PM_SS_DUT_MASK) == PM_SS_DUT_MASK)
            {
            dut_line = PDM_DRIVEN_LINE_SET(state->dut_mux_shadow) ;
            shadow_ptr->cur_state.dut_mux_shadow = state->dut_mux_shadow ;
            /* #if defined( SUN_TCOS ) */
            if( !using_sim )
                *(shadow_ptr->dut_mux_base)= shadow_ptr->cur_state.dut_mux_shadow; 
            /* #endif */
            }
        else if ((state_mask & PM_SS_DUT_MASK) == PM_SS_TO_DUT_MASK)
            {
            dut_line = PDM_DRIVEN_LINE_SET(state->dut_mux_shadow) ;
            shadow_ptr->cur_state.dut_mux_shadow &= ~PDM_IN_MASK ;
            shadow_ptr->cur_state.dut_mux_shadow |= (state->dut_mux_shadow & ~PDM_IN_MASK) ;
            /* #if defined( SUN_TCOS ) */
            if( !using_sim )
                *(shadow_ptr->dut_mux_base) = shadow_ptr->cur_state.dut_mux_shadow ;
            /* #endif */
            }
        else if ((state_mask & PM_SS_DUT_MASK) == PM_SS_FM_DUT_MASK)
            {
            dut_line = 0 ;
            shadow_ptr->cur_state.dut_mux_shadow &= ~PDM_OUT_MASK ;
            shadow_ptr->cur_state.dut_mux_shadow |= (state->dut_mux_shadow & ~PDM_OUT_MASK) ;
            /* #if defined( SUN_TCOS ) */
            if( !using_sim )
                *(shadow_ptr->dut_mux_base) = shadow_ptr->cur_state.dut_mux_shadow ;
            /* #endif */
            }
        else
            {
            dut_line = 0 ;
            }
                    /* REF's */
        if ((state_mask & PM_SS_CG_REF_MASK) != 0)
            {
            load_cg_ref_state(state) ;
            }
        if ((state_mask & PM_SS_DDS_MASK) != 0)
            {
            load_dds_ref_state(state) ;
            }
                    /* LINES (bidir) */
        line_set = (state_mask & PM_SS_LINES_MASK) ;
        if ((line_set | dut_line) != 0)
            {
            load_bidir_state((line_set | dut_line), state) ;
            }
                    /* LINES (gate_events, clocks) */
        if (line_set != 0)
            {
            load_gate_state (line_set, state) ;
            load_clk_state  (line_set, state) ;
            }
                    /* DDSs */
        if ((state_mask & PM_SS_DDS_MASK) == PM_SS_DDS_MASK)
            {
            load_dds_state(PM_DDS_DEV, state) ;
            }
        else if ((state_mask & PM_SS_DDS_MASK) == PM_SS_DDS1_MASK)
            {
            load_dds_state(PM_DDS1_DEV, state) ;
            }
        else if ((state_mask & PM_SS_DDS_MASK) == PM_SS_DDS2_MASK)
            {
            load_dds_state(PM_DDS2_DEV, state) ;
            }
                    /* PLL */
        if ((state_mask & PM_SS_PLL_MASK) != 0)
            {
            load_pll_state(state) ;
            }
        }
    return (status) ;
    }

