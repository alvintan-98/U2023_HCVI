/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1987, LTX Corporation.
 */

/*
 *  pm_dut_mux.c -- pacemaker to dut mux driver routines.
 *  
 *  Revision History:
 *
 *  02-12-04    son     Alignment project: removed TCOS-related codes
 *  01-03-01    dlr     SPR LTXun13582, fixed pm_dut_con_to_mux
 *  99-10-06    dlr     Added vxtrig support.
 *	99-05-19	aday	Cadence / Envision speedup project
 *  98-09-10    cheil   When connecting DUT to PM line via the PM Combo, it
 *                      is necessary to explicitly enable the line to
 *                      maintain backward compatibility with existing user
 *                      applications.
 *  12-10-91    FLB     Changed to be ANSI compliant.
 *  09-18-90    AMM     Added macro calls to conditionaly compile debug code for final configuration
 *                          Added tc_dbg_macros.h to include list
 *  09-19-90    FLB     Created file by copying file mux_to_dut.c in order to merge
 *                          these two drivers into one.
 *  
 */
#include <util/ltx_trans_path.h>
#include  <stdio.h>
#include "include/ltx_std.h"
#include "include/tc_dbg_macros.h"
#include "include/head_util.h"
#include "include/tm_types.h"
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
#include "include/rrt.h"
#include "include/busses.h"
#include "include/cctm_conv.h"
#include "include/pwrup_types.h"
#include "include/rrt_conv.h"
#include "include/dut_mux.h"
#include "include/pm_bidir.ph"
#include "include/pm_global_data.ph"
#include "include/tc_setdbg.ph"
#include "include/pm_dut_mux.ph"
#include "include/tc_ph_lib.ph"
#include "include/tc_pr.h"

#include "include/align.hxx"



/*************************************************************************************
 *
 *  Function Routines
 *
 *************************************************************************************
 */


/*-h- LWORD pm_mux_con_to_dut ()
 *
 *  Select the specified pacemaker clock line to drive pm_to_dut signal.  
 *  Pacemaker clock lines are numbered 1 to 8.
 *  Returns status.
 */
LWORD pm_mux_con_to_dut ( VOID )
    {
    FAST PM_SHADOW_TYPE *pm_shadow = cur_pm_data_ptr->shadow_ptr ;
    FAST WORD            clk ;
    FAST LWORD           status ;
      
    status      = alignGetLong( pm_apk_ptr );

    pm_apk_ptr += sizeof(LWORD) ;

    if (!status || (status > PM_MAX_LINES))
        {
        status = PM_BAD_LINE_NUM ;
        }
    else if (pm_shadow->dut_mux_base == NULL)
        {
        status = PM_NO_DUT_MUX ;
        }
    else
        {
        clk = (WORD)status;
        status = STS_OK;

        pm_shadow->cur_state.dut_mux_shadow
            = (pm_shadow->cur_state.dut_mux_shadow & (VXTRIG_TO_PM_MASK | PDM_IN_MASK)) 
                                        | ((clk - 1) << 4) | PDM_OUT_ENABLE ;

        /* #if defined( SUN_TCOS ) */
        if( !using_sim )
            *(pm_shadow->dut_mux_base) = pm_shadow->cur_state.dut_mux_shadow ;
        /* #endif */
        DEBUG_CODE( if (DBG_PM_DUT_MUX) )
            {
            DEBUG_CODE( pr (P_LOG," > pm_mux_con_to_dut: clk %d, new shadow is 0x%04x\n", clk, pm_shadow->cur_state.dut_mux_shadow) ; )
            }
        }
    return (status) ;
    }

/*-h- LWORD pm_mux_dis_fm_dut ()
 *
 *  Disconnect any pacemaker clock line driving the pm_to_dut signal.
 */
LWORD pm_mux_dis_fm_dut ( VOID )
    {
    FAST PM_SHADOW_TYPE *pm_shadow = cur_pm_data_ptr->shadow_ptr ;
    FAST LWORD           status    = STS_OK ;

     if (pm_shadow->dut_mux_base == NULL)
        {
        status = PM_NO_DUT_MUX ;
        }
    else
        {
        pm_shadow->cur_state.dut_mux_shadow &= (VXTRIG_TO_PM_MASK | PDM_IN_MASK);

        /* #if defined( SUN_TCOS ) */
        if( !using_sim )
            *(pm_shadow->dut_mux_base) = pm_shadow->cur_state.dut_mux_shadow ;
        /* #endif */
        DEBUG_CODE( if (DBG_PM_DUT_MUX) )
            {
            DEBUG_CODE( pr (P_LOG," > pm_mux_dis_fm_dut: new shadow is 0x%04x\n", pm_shadow->cur_state.dut_mux_shadow) ; )
            }
        }
    return (status) ;
    }


/*-h- LWORD pm_dut_con_to_mux ()
 *
 *  Select specified pacemaker clock line to be driven by the pm_from_dut signal.  
 *  Pacemaker clock lines are numbered 1 to 4; only the bidirectional lines are allowed.
 */
LWORD pm_dut_con_to_mux ( VOID )
    {
    FAST PM_SHADOW_TYPE *pm_shadow = cur_pm_data_ptr->shadow_ptr ;
    FAST PM_STRING         *pm          = cur_pm_ptr;
    FAST PM_IMAGE_STR   *pm_image  = &(cur_pm_data_ptr->shadow_ptr->cur_state.pm_image);
    FAST WORD            clk ;
    FAST LWORD           status ;
    WORD                 line;

    status      = alignGetLong( pm_apk_ptr );

    pm_apk_ptr += sizeof(LWORD) ;

    if (!status || (status > PM_MAX_BIDIR_LINES))
        {
        status = PM_BAD_LINE_NUM ;
        }
    else if (pm_shadow->dut_mux_base == NULL)
        {
        status = PM_NO_DUT_MUX ;
        }
    else
        {
        clk = (WORD)status;
        status = STS_OK;

        pm_shadow->cur_state.dut_mux_shadow 
            = (pm_shadow->cur_state.dut_mux_shadow & (VXTRIG_TO_PM_MASK | PDM_OUT_MASK)) | (1 << (clk-1)) ;

        /* #if defined( SUN_TCOS ) */
        if( !using_sim )
            *(pm_shadow->dut_mux_base) = pm_shadow->cur_state.dut_mux_shadow ;
        /* #endif */
        DEBUG_CODE( if (DBG_PM_DUT_MUX) )
            {
            DEBUG_CODE( pr (P_LOG," > pm_dut_con_to_mux: clk %d, new shadow is 0x%04x\n", clk, pm_shadow->cur_state.dut_mux_shadow) ; )
            }
        line = 1 << (clk - 1);
        clk = PDM_DRIVEN_LINE_SET(pm_shadow->cur_state.dut_mux_shadow) ;
        status = connect_dut (clk, TM_Base_To_CCTM(pm_shadow->dut_mux_base)) ;

        /* #if defined( SUN_TCOS ) */ /*If tester, check if PH Control is present */
        
        if ( (!using_sim && tc_ph_control_flag == PH_CONTROL_NO) || using_sim )
            {
            /* #endif */
        /* Have to enable the lines explicitly here if using PM Combo W/out PH Control */
        if (status == STS_OK &&
            (cur_pm_data_ptr->hardware & PM_COMBO_BOARD))
            {
            pm_image->disable.dis_output &= (~line);
            pm->disable.dis_output = pm_image->disable.dis.output;           
            status = enable_pm_bidir(line);
            }
        /* #if  defined( SUN_TCOS ) */   /*End PH Control Check */
            }
        /* #endif */


        }
    return (status) ;
    }


/*-h- LWORD pm_dut_dis_fm_mux ()
 *
 *  Disconnect any pacemaker clock driven by the pm_from_dut signal.
 */
LWORD pm_dut_dis_fm_mux ( VOID )
    {
    FAST PM_SHADOW_TYPE *pm_shadow = cur_pm_data_ptr->shadow_ptr ;
    FAST WORD            clk ;
    FAST LWORD           status    = STS_OK ;

    if (pm_shadow->dut_mux_base == NULL)
        {
        status = PM_NO_DUT_MUX ;
        }
    else
        {
        clk = PDM_DRIVEN_LINE_SET(pm_shadow->cur_state.dut_mux_shadow) ;

        pm_shadow->cur_state.dut_mux_shadow &= (PDM_OUT_MASK | VXTRIG_TO_PM_MASK);
		
        /* #if  defined( SUN_TCOS ) */
        if( !using_sim )
            *(pm_shadow->dut_mux_base) = pm_shadow->cur_state.dut_mux_shadow ;
        /* #endif */
        DEBUG_CODE( if (DBG_PM_DUT_MUX) )
            {
            DEBUG_CODE( pr (P_LOG," > pm_dut_dis_fm_mux: new shadow is 0x%04x\n", pm_shadow->cur_state.dut_mux_shadow) ; )
            }
        status = disconnect_dut (clk, TM_Base_To_CCTM(pm_shadow->dut_mux_base)) ;
        }
    return (status) ;
    }


/*-h- LWORD pm_vxtrig_con_to_clk ()
 *
 *  Select specified pacemaker clock line to be driven by the pm_from_vxtrig signal.  
 *  Pacemaker clock lines are numbered 1 to 4; only the bidirectional lines are allowed.
 */
LWORD pm_vxtrig_con_to_clk ( VOID )
    {
    FAST PM_SHADOW_TYPE *pm_shadow = cur_pm_data_ptr->shadow_ptr;
    FAST PM_STRING         *pm          = cur_pm_ptr;
    FAST PM_IMAGE_STR   *pm_image  = &(cur_pm_data_ptr->shadow_ptr->cur_state.pm_image);
    FAST WORD            clk;
    FAST LWORD           status;
    WORD                 line;

    status      = alignGetLong( pm_apk_ptr );

    pm_apk_ptr += sizeof(LWORD);

    if (!status || (status > PM_MAX_BIDIR_LINES))
        status = PM_BAD_LINE_NUM;
    else if (pm_shadow->dut_mux_base == NULL)
        status = PM_NO_DUT_MUX;
    else
        {
        clk    = (WORD)status;
        status = STS_OK;

/* Took out PDM_OUT_ENABLE so PM_TO_DUT status display is correct.
  
        pm_shadow->cur_state.dut_mux_shadow 
            = (pm_shadow->cur_state.dut_mux_shadow & (~VXTRIG_TO_PM_MASK))
            | (1 << (clk+9)) | PDM_OUT_ENABLE;*/
	
		pm_shadow->cur_state.dut_mux_shadow 
            = (pm_shadow->cur_state.dut_mux_shadow & (~VXTRIG_TO_PM_MASK)) | (1 << (clk+9));


                /* #if defined( SUN_TCOS ) */
        if( !using_sim )
            *(pm_shadow->dut_mux_base) = pm_shadow->cur_state.dut_mux_shadow;
        /* #endif */
           
        DEBUG_CODE( if (DBG_PM_DUT_MUX) )
            {
            DEBUG_CODE( pr (P_LOG," > pm_dut_con_to_mux: clk %d, new shadow is 0x%04x\n", clk, pm_shadow->cur_state.dut_mux_shadow); )
            }
        line   = 1 << (clk + 9);
        clk    = PDM_DRIVEN_LINE_SET(pm_shadow->cur_state.dut_mux_shadow);
		
		
        status = connect_dut (clk, TM_Base_To_CCTM(pm_shadow->dut_mux_base));

        /* #if defined( SUN_TCOS ) */ /*If tester, check if PH Control is present */
        if ( (!using_sim && tc_ph_control_flag == PH_CONTROL_NO) || using_sim )
            {
            /* #endif */

        /* Have to enable the lines explicitly here if using PM Combo */
        if (status == STS_OK && (cur_pm_data_ptr->hardware & PM_COMBO_BOARD))
            {
            pm_image->disable.dis_output &= (~line);
            pm->disable.dis_output        = pm_image->disable.dis.output;           
            status                        = enable_pm_bidir(line);
            }

        /* #if defined( SUN_TCOS ) */ /*End PH Control Check */
            }
        /* #endif */


        }
    return (status);
    }


/*-h- LWORD pm_vxtrig_dis_fm_clk ()
 *
 *  Disconnect any pacemaker clock driven by the pm_from_vxtrig signal.
 */
LWORD pm_vxtrig_dis_fm_clk ( VOID )
    {
    FAST PM_SHADOW_TYPE *pm_shadow = cur_pm_data_ptr->shadow_ptr;
    FAST WORD            clk;
    FAST LWORD           status    = STS_OK;

    if (pm_shadow->dut_mux_base == NULL)
        status = PM_NO_DUT_MUX;
    else
        {
        clk = PDM_DRIVEN_LINE_SET(pm_shadow->cur_state.dut_mux_shadow);

        pm_shadow->cur_state.dut_mux_shadow &= (~VXTRIG_TO_PM_MASK);
 
        /* #if  defined( SUN_TCOS ) */
        if( !using_sim )
            *(pm_shadow->dut_mux_base) = pm_shadow->cur_state.dut_mux_shadow;
        /* #endif */

        DEBUG_CODE( if (DBG_PM_DUT_MUX) )
            {
            DEBUG_CODE( pr (P_LOG," > pm_dut_dis_fm_mux: new shadow is 0x%04x\n", pm_shadow->cur_state.dut_mux_shadow); )
            }
        status = disconnect_dut (clk, TM_Base_To_CCTM(pm_shadow->dut_mux_base));
        }
    return (status);
    }

