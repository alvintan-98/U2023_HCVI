/*
 * pm_muxing.c    -- PaceMaker driver muxing code
 *
 *
 *   This source file is the property of LTX Corporation.
 *             Copyright 1986-1998, LTX Corporation
 */
/*
 *  Revision History:
 *
 *  02-04-08    phud    Added CAST_OK to HEAD_ID_TYPE pointer conversion.
 *  00-11-30    dlr     Modified pm_activate_hd() for SPR LTXun14506
 *	99-05-19	aday	Cadence / Envision speedup project
 *  98-05-23    cheil   Added test head selection for PM Combo.
 *  12-13-95    BNK     SPR 7901:  Added code to clear any PM connection to/from the dut 
 *                      when deactivating the current head in pm_deactivate_hd, added 
 *                      code to restore any previous PM connections to/from the dut when 
 *                      activating the current head in reload_pm_state, removed commented 
 *                      out code from pm_activate_hd.
 *  12-10-91    FLB     Changed to be ANSI compliant.
 *  10-14-91    FLB     Altered routine pm_deactivate_hd such that it now calls
 *                          pm_es_abort to ensure that the sequencer is not left
 *                          running during NOHEAD activity.
 *  09-27-90    AMM     Added macro calls to conditionaly compile debug code for final configuration
 *                          Added tc_dbg_macros.h to include list
 *  09-21-90    FLB     Changed access to data_space to handle changes made for
 *                          stored states.
 *  07-05-90    FLB     Altered routine pm_stop_shared_signals such that it now clears
 *                          the shared BiDir lines of all drivers to prevent contention
 *                          on lines between heads.
 *  06-20-90    FLB     Altered routine reload_pm_state to start clocks only if there
 *                          are clocks which need to be started.
 *  06-08-90    FLB     Altered routine reload_pm_state to start clocks which had been
 *                          started by the test program using new field tp_clk_starts.
 *  03-16-90    FLB     Created file and routines to help with head muxing.
 */  
#include <util/ltx_trans_path.h>
#include  <stdio.h>
#include "include/ltx_std.h"
#include "include/tc_dbg_macros.h"
#include "include/head_util.h"
#include "include/tc_tm_ss.h"
#include "include/pm_defs.h"      
#include "include/pm_status_page.h"
#include "include/pm_data.h"
#include "include/pm_macros.h"
#include "include/dut_mux.h"

#include "include/global_opcodes.h"
#include "include/pm_opcodes.h"
#include "include/status.h"
#include "include/tm_types.h"
#include "include/rrt.h"
#include "include/tc_util.h"

#include "include/event_seq_lib.ph"
#include "include/pm_cg_states.ph"
#include "include/pm_global_data.ph"
#include "include/pm_ops.ph"
#include "include/pm_states.ph" 
#include "include/tc_crate_data.ph"
#include "include/pwrup_types.h"
#include "include/ltx_std.h"
#include "include/head_util.h"
#include "include/cctm_conv.h"
#include "include/tc_setdbg.ph"
#include "include/pm_muxing.ph"
#include "include/tc_pr.h"


static LWORD worst_status 
    (
    LWORD  sts1,
    LWORD  sts2
    );
static LWORD reload_pm_state ( VOID );
static LWORD preserve_cur_state_info ( VOID );
static LWORD pm_stop_shared_signals ( VOID );
static LWORD pm_activate_hd ( VOID );
static LWORD pm_deactivate_hd ( VOID );
/*
** For unifying TC simulator and tester libraries
*/
extern BOOL using_sim;


/* 
 * States of shared and unshared resources are maintained when muxing as follows:
 *
 *      1.  When a head is DEACTIVATED the state of the unshared resources for that
 *          head are copied into the unshared_shadow_data area for use by the other
 *          head(s) in the system.  This ensures that the other head(s) will be able
 *          to update their shadows to include this information in order to prevent
 *          accidental alterations from occurring.
 *          
 *      2.  When a head is ACTIVATED, the state of the unshared resources for the
 *          other head(s) are copied from the unshared_shadow_data area into the
 *          shadow area for the current head.  Then the state of the allotted shared
 *          resources is restored.
 */

/*-h- static LWORD worst_status (sts1, sts2)
 *
 *      FAST LWORD  sts1;
 *      FAST LWORD  sts2;
 *
 * returns the more severe status of the two passed in.  
 * This routine is meant to help witht he updating of status so that the final outcome
 * is the worst one returned.  
 * The sts1 value is always considered worst than sts2.
 */
static LWORD worst_status 
    (
    LWORD  sts1,
    LWORD  sts2
    )
    {
    FAST LWORD  status;

    if (sts1 == STS_OK)
        status = sts2;
    else
        status = sts1;

    return (status);
    }
/*-h- static LWORD reload_pm_state ()
 *
 * This routine reloads all hardware states.  It is used to handle the problems
 * caused by the fact that the 'load state' routine must modify the current
 * state in ways that destroy the information which it should be loading when the
 * state being loaded is the current state pointer.
 */
static LWORD reload_pm_state ( VOID )
    {
    FAST PM_STRING             *pm          = cur_pm_ptr;
    FAST PM_IMAGE_STR       *pm_image    = &(cur_pm_data_ptr->shadow_ptr->cur_state.pm_image);
    FAST PM_DATA_SPACE_TYPE *pm_data_ptr = cur_pm_data_ptr;
    FAST PM_SHADOW_TYPE     *shadow_ptr  = cur_pm_data_ptr->shadow_ptr;
    FAST LWORD               status;
         PM_SSTATE_TYPE      temp_state;
         PM_ALLOT_UNION      unshared_resources;
         PM_ALLOT_UNION      applicable_resources;
         WORD                res_clocks;

/* make a copy of the unshared resources to make the code easier to read.
 */
    unshared_resources.all = pm_data_ptr->unshared_shadow_data.unshared_resources.all;

/* Move unshared states not belonging to this head into this head's current image.
 */
    move_clk_state  (
        (unshared_resources.sw_s.clocks.s.lines 
                            & ~(shadow_ptr->unshared_resources.sw_s.clocks.s.lines))
        , &(pm_data_ptr->unshared_shadow_data.cur_state)
        , &(shadow_ptr->cur_state)
                    );
/* Move clk gen states
 *      Note that the reference connection information is in 2 fields for all ref's.
 *      These two fields also contain the control bits for the ref out's etc.
 */
    if (
        ((shadow_ptr->unshared_resources.sw_s.clk_gen.s.cg_resources & PM_CG_REF_RES_BIT) == 0)
        && (shadow_ptr->cg_ref_conn.conn_status == NO_CONN_ALLOT)
        && ( ((unshared_resources.sw_s.clk_gen.s.cg_resources & PM_CG_REF_RES_BIT) != 0)
            || (pm_data_ptr->unshared_shadow_data.cg_ref_conn.conn_status == UNSHARED_CONN_ALLOT)
          )
       )
        /* (not unshared and no connection allotted on this head) and unshared elsewhere */
        {
        move_cg_ref_state(&(pm_data_ptr->unshared_shadow_data.cur_state), &(shadow_ptr->cur_state));
        }
    if (
        ((shadow_ptr->unshared_resources.sw_s.clk_gen.s.cg_resources & PM_DDS_REF_RES_BIT) == 0)
        && (shadow_ptr->dds_ref_conn.conn_status == NO_CONN_ALLOT)
        && ( ((unshared_resources.sw_s.clk_gen.s.cg_resources & PM_DDS_REF_RES_BIT) != 0)
            || (pm_data_ptr->unshared_shadow_data.dds_ref_conn.conn_status == UNSHARED_CONN_ALLOT)
          )
       )
        /* (not unshared and no connection allotted on this head) and unshared elsewhere */
        {
        move_dds_ref_state(&(pm_data_ptr->unshared_shadow_data.cur_state), &(shadow_ptr->cur_state));
        }
        /* Only care to move unshared clock gen resources not unshared by this head */
    applicable_resources.all
        = unshared_resources.all & ~(shadow_ptr->unshared_resources.all);

    if (applicable_resources.sw_s.clk_gen.s.cg_resources & PM_PLL_RES_BIT)
        {
        move_pll_state(&(pm_data_ptr->unshared_shadow_data.cur_state), &(shadow_ptr->cur_state));
        }
    if (applicable_resources.sw_s.clk_gen.s.cg_resources & PM_DDS1_RES_BIT)
        {
        move_dds_state(&(pm_data_ptr->unshared_shadow_data.cur_state.pm_image.dds1)
                        , &(shadow_ptr->cur_state.pm_image.dds1));
        }
    if (applicable_resources.sw_s.clk_gen.s.cg_resources & PM_DDS2_RES_BIT)
        {
        move_dds_state(&(pm_data_ptr->unshared_shadow_data.cur_state.pm_image.dds2)
                        , &(shadow_ptr->cur_state.pm_image.dds2));
        }

/* Copy state into temp state so that it can be changed during state loading.
 */
    cpw (sizeof(PM_SSTATE_TYPE), &(shadow_ptr->cur_state), &temp_state);

/* Switch to the proper page of event ram.
 */
    pm->page[ALL_BDS] = pm_image->ev_ram_page;

/* Restore state of clock generator reference connections.
 */
    pm->r3.w_meas_sel    = pm_image->w_meas_sel;
    pm->r4.w_ext_ref_out = pm_image->w_ext_ref_out;

/* Update state of only the shared resources allotted to this head.
 */
    applicable_resources.all
        = shadow_ptr->allotted_resources.all & (~unshared_resources.all);

        /* clock lines */
    status = load_clk_state (applicable_resources.sw_s.clocks.s.lines, &temp_state);

        /* start clocks started from test program */
    res_clocks = temp_state.pm_image.tp_clk_starts 
                        & (WORD)applicable_resources.sw_s.clocks.s.counters;
    if (res_clocks != 0)
        {
        DEBUG_CODE( if (debug_pm) )
            {
            DEBUG_CODE( pr (P_LOG,"   : restarting clocks 0x%04x\n", res_clocks); )
            }
        cmp_star(res_clocks);
        }
    DEBUG_CODE( else if (debug_pm) )
        {
        DEBUG_CODE( pr (P_LOG,"   : There are no clocks to be restarted.\n"); )
        }

/* Clock generator resources only need reloading if head has been changed,
 * otherwise they only need restarting in which case it doesn't matter which
 * head actually owns them since starting will not cause any glitches.
 */
    if (pm_data_ptr->cur_head == pm_data_ptr->prev_head)
        {
        if (pm_image->pll.started)
            pm->start_pll = 0;
        if (pm_image->dds1.started)
            pm->start_dds1 = 0;
        if (pm_image->dds2.started)
            pm->start_dds2 = 0;
        }
    else    /* loading is required which will also start them */
        {
            /* PLL */
        if ((applicable_resources.sw_s.clk_gen.s.cg_resources & PM_PLL_RES_BIT) != 0)
            {
            status = worst_status (status, load_pll_state (&temp_state));
            }
            /* DDS's */
        switch (applicable_resources.sw_s.clk_gen.s.cg_resources 
                                                & (PM_DDS1_RES_BIT | PM_DDS2_RES_BIT))
            {
            case PM_DDS1_RES_BIT:
                status 
                    = worst_status (status, load_dds_state (PM_DDS1_DEV, &temp_state));
                break;

            case PM_DDS2_RES_BIT:
                status 
                    = worst_status (status, load_dds_state (PM_DDS2_DEV, &temp_state));
                break;

            case (PM_DDS1_RES_BIT | PM_DDS2_RES_BIT):
                status 
                    = worst_status (status, load_dds_state (PM_DDS_DEV, &temp_state));
                break;

            default:
                /* no DDS resources need loading */
                break;
            }
        }

    /* #if defined( SUN_TCOS ) */
    if( !using_sim )
        {

    DEBUG_CODE( if (debug_pm) )
        {
        DEBUG_CODE( pr (P_LOG," re-establishing any pm connection to or from the dut...\n" ); )
        DEBUG_CODE( pr (P_LOG," ...   *(0x%08lx) = 0x%04x\n", (LWORD)(shadow_ptr->dut_mux_base), (shadow_ptr->cur_state.dut_mux_shadow) ); )
        }

    /* re-establish any pm connection to or from the dut ( testhead ) */

    if (shadow_ptr->dut_mux_base != NULL)
        {
        *(shadow_ptr->dut_mux_base) = shadow_ptr->cur_state.dut_mux_shadow ;
        }
    /* #endif */
        }


/* PM_IMAGE field >>>   STARTSTOP       comp;    unused ????? */


/* unrestored data fields!!!

    PM_IMAGE_STR        pm_image ;
    {
    WORD            event_status[6];
    WORD            calibration;

    WORD            w_ee_adr_trim;
    WORD            xtal_trim_dac;
    WORD            clear_cntrs;
    WORD            w_cntrs_mode;
    WORD            w_empty5;
    WORD            w_empty6;
    WORD            w_empty_e;
    } PM_IMAGE_STR;
!!!!!
*/
/*    GATE_STAT           gate_status ; should be merged into PM_IMAGE to make status
 *                                      of clock gates more understandable.
 *   CURRENTLY                          Routine load_clk_state cannot handle this!!!
 */
/*    CLK_GEN_MEAS_STORE  clk_gen_meas ; Assume ok for now!!!
 */
    
    return (status);
    }
/*-h- static LWORD  preserve_cur_state_info()
 *
 *
 * This routine preserves all state information not already stored in shadow
 * areas.  It is used only when a head is about to be deactivated.  Its primary
 * purpose is to update the state information for the resources being used by the
 * current head which are not shared.
 */
static LWORD preserve_cur_state_info ( VOID )
    {
    FAST PM_ALLOT_UNION  unshared_resources;
    FAST PM_SSTATE_TYPE *us_state_ptr = &(cur_pm_data_ptr->unshared_shadow_data.cur_state);
    
    unshared_resources.all = cur_pm_data_ptr->shadow_ptr->unshared_resources.all;

    store_clk_state ((unshared_resources.sw_s.clocks.s.lines), us_state_ptr);

    if ((unshared_resources.sw_s.clk_gen.s.cg_resources & PM_CG_REF_RES_BIT) != 0)
        {
        store_cg_ref_state (us_state_ptr);
        }
    if ((unshared_resources.sw_s.clk_gen.s.cg_resources & PM_DDS_REF_RES_BIT) != 0)
        {
        store_dds_ref_state (us_state_ptr);
        }
    if ((unshared_resources.sw_s.clk_gen.s.cg_resources & PM_DDS1_RES_BIT) != 0)
        {
        if ((unshared_resources.sw_s.clk_gen.s.cg_resources & PM_DDS2_RES_BIT) != 0)
            {
            store_dds_state (PM_DDS_DEV, us_state_ptr);
            }
        else
            {
            store_dds_state (PM_DDS1_DEV, us_state_ptr);
            }
        }
    else if ((unshared_resources.sw_s.clk_gen.s.cg_resources & PM_DDS2_RES_BIT) != 0)
        {
        store_dds_state (PM_DDS2_DEV, us_state_ptr);
        }
        
    if ((unshared_resources.sw_s.clk_gen.s.cg_resources & PM_PLL_RES_BIT) != 0)
        {
        store_pll_state (us_state_ptr);
        }

    return (STS_OK);
    }

/*-h- static LWORD pm_stop_shared_signals()
 *
 * This routine ensures that all shared clocks are stopped.
 * Since this routine modifies the current state of the system, it should be the last
 * thing done when deactivating a head.
 */
static LWORD pm_stop_shared_signals ( VOID )
    {
    FAST PM_STRING             *pm             = cur_pm_ptr;
    FAST PM_SHADOW_TYPE     *shadow_ptr     = cur_pm_data_ptr->shadow_ptr;
    FAST DIS_OUT             gate_shadow;
    FAST PM_ALLOT_UNION      shared_resources;
    FAST WORD                clk;
         LWORD               status = STS_OK;
    
    shared_resources.all 
        = (shadow_ptr->allotted_resources.all 
                            & ~(shadow_ptr->unshared_resources.all));

    gate_shadow.dis_output = shadow_ptr->cur_state.pm_image.disable.dis_output;

/* disable gates on shared lines
 */
    gate_shadow.dis.gate &= ~(shared_resources.sw_s.clocks.s.lines);

/* Send out word to disable mux  
 */                             
    pm->disable.dis_output = gate_shadow.dis_output;
/* stop shared clock generator resources
 */
    if ((shared_resources.sw_s.clk_gen.s.cg_resources & PM_PLL_RES_BIT) != 0)
        {
        pm->stop_pll = 0;
        }
    if ((shared_resources.sw_s.clk_gen.s.cg_resources & PM_DDS1_RES_BIT) != 0)
        {
        pm->stop_dds1 = 0;
        }
    if ((shared_resources.sw_s.clk_gen.s.cg_resources & PM_DDS2_RES_BIT) != 0)
        {
        pm->stop_dds2 = 0;
        }
/*  Stop any shared BiDirectional signals!!!!
 */
    shared_resources.all = shared_resources.sw_s.clocks.s.lines & PM_BIDIR_LINES_MASK;
    for (clk = 0; (clk < PM_MAX_BIDIR_LINES) && (status == STS_OK); clk++)
        {
        if ((shared_resources.all & (1 << clk)) != 0)
            {
            status = clear_pm_bidir(clk + 1);
            }
        }
    return (status);
    }

/*-h- static LWORD pm_activate_hd ()
 *
 */
static LWORD pm_activate_hd ( VOID )
    {
    FAST PM_STRING             *pm          = cur_pm_ptr;
    FAST PM_IMAGE_STR       *pm_image;
    FAST PM_DATA_SPACE_TYPE *pm_data_ptr = cur_pm_data_ptr;
    FAST LWORD               status;
    
    pm_data_ptr->shadow_ptr   = &(pm_data_ptr->shadow_data[(pm_data_ptr->cur_head)-1]);
    pm_data_ptr->readback_ptr = &(pm_data_ptr->readback_data[(pm_data_ptr->cur_head)-1]);
    pm_image                  = &(cur_pm_data_ptr->shadow_ptr->cur_state.pm_image);

    /* Select proper test head if using PM Combo */

    if (pm_data_ptr->hardware & PM_COMBO_BOARD) /*Force head_select always, for SPR LTXun14506*/
        {
        pm_image->head_select = pm_data_ptr->cur_head - 1;
        pm->head_select = pm_image->head_select;
        }
    
    /* reload current state information */
    status = reload_pm_state();
 
    return (status);
    }

/*-h- static LWORD pm_deactivate_hd ()
 *
 */
static LWORD pm_deactivate_hd ( VOID )
    {
    FAST PM_DATA_SPACE_TYPE *pm_data_ptr = cur_pm_data_ptr;
    FAST LWORD               status;
    FAST LWORD               sts;
    
    
        /* save current state information */
    status = preserve_cur_state_info();

    /* #if defined( SUN_TCOS ) */
    if( !using_sim )
        {

    DEBUG_CODE( if (debug_pm) )
        {
        DEBUG_CODE( pr (P_LOG," clearing any pm connection to or from the dut...\n" ); )
        DEBUG_CODE( pr (P_LOG," ...   *(0x%08lx) = 0x%04x\n", (LWORD)(pm_data_ptr->shadow_ptr->dut_mux_base), (PDM_ALL_CLEAR) ); )
        }

        /* clear out any pm connection to or from the dut ( testhead ) */

        if (pm_data_ptr->shadow_ptr->dut_mux_base != NULL)
            {
            *(pm_data_ptr->shadow_ptr->dut_mux_base) = PDM_ALL_CLEAR ;
            }
        /* #endif */
        }

        
        /* stop signals to prevent glitches when other head TMs start listening */
    sts = pm_stop_shared_signals();
    if ((status == STS_OK) && (sts != STS_OK))
        {
        status = sts;
        }

        /* ensure that the event sequencer is stopped */
    sts = pm_es_abort();
    if ((status == STS_OK) && (sts != STS_OK))
        {
        status = sts;
        }

        /* remember last active head */
    pm_data_ptr->prev_head    = pm_data_ptr->cur_head;
    
        /* clear 'per head' pointers */
    pm_data_ptr->shadow_ptr   = NULL;
    pm_data_ptr->readback_ptr = NULL;

    return (status);
    }

/*-h- LWORD pm_set_hd ()
 *
 * This routine is meant to process the set_active_head action packet.
 */
LWORD pm_set_hd ( VOID )
    {
    FAST PM_DATA_SPACE_TYPE *pm_data_ptr = cur_pm_data_ptr;
    FAST HEAD_ID_TYPE        hd;
    FAST LWORD               status      = STS_OK;
    
    Announce_PM_OP("pm_set_hd");

    /* Action packet is currently word aligned. */
    hd     = *((CAST_OK HEAD_ID_TYPE *)pm_apk_ptr);
    pm_apk_ptr += sizeof(HEAD_ID_TYPE);

    if (pm_data_ptr->cur_head != NO_HEAD)
        {
        status = pm_deactivate_hd ();
        }
    if (status == STS_OK)
        {
        pm_data_ptr->cur_head = hd;

        if (pm_data_ptr->cur_head != NO_HEAD)
            {
            status = pm_activate_hd ();
            }
        }
    return (status);
    }

