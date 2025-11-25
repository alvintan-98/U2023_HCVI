/*
 * pm_cg_states.c    -- PaceMaker Clock Generator driver stored states support
 *
 *
 *   This source file is the property of LTX Corporation.
 *             Copyright 1986, LTX Corporation
 */
/*
 *  Revision History:
 *  
 *  12-10-91    FLB     Changed to be ANSI compliant.
 *  09-21-90    FLB     Changed access to data_space to handle changes made for
 *                          stored states.
 *  04-19-90    FLB     Created module as part of muxed head project to allow the
 *                          restoring of the current state.
 */
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/head_util.h"
#include "include/tc_tm_ss.h"
#include "include/global_opcodes.h"
#include "include/pm_opcodes.h"
#include "include/pm_defs.h"      
#include "include/pm_status_page.h"
#include "include/pm_data.h"
#include "include/pm_macros.h"
#include "include/status.h"
#include "include/pm_sts.h"

#include "include/pm_clk_gen.ph"   
#include "include/pm_global_data.ph"
#include "include/tc_setdbg.ph"
#include "include/pm_cg_states.ph"



#define CG_REF_MSEL_MASK    (~INT_100MHZ_ON | MAIN_CLK_SEL_EXT | MAIN_CLK_SEL_MC)
#define CG_REF_OUT_MASK     (INT_100MHZ_DIS)
#define DDS_REF_MSEL_MASK   (PLL_CLK_DDS_EN | ~DDS_CLK_SEL_INT)
#define PLL_REF_MSEL_MASK   (~PLL_CLK_SEL_INT)
#define PLL_REF_OUT_MASK    (0xFF00 | PLL_PMCLK_EN)



/*-h- VOID move_cg_ref_state(from_state_ptr, to_state_ptr)
 *
 *      FAST PM_SSTATE_TYPE *from_state_ptr;
 *      FAST PM_SSTATE_TYPE *to_state_ptr;
 *  
 */
VOID move_cg_ref_state 
    (
    PM_SSTATE_TYPE *from_state_ptr,
    PM_SSTATE_TYPE *to_state_ptr
    )
    {
    to_state_ptr->pm_image.w_meas_sel    &= ~CG_REF_MSEL_MASK;
    to_state_ptr->pm_image.w_meas_sel 
                        |= from_state_ptr->pm_image.w_meas_sel    & CG_REF_MSEL_MASK;

    to_state_ptr->pm_image.w_ext_ref_out &= ~CG_REF_OUT_MASK;
    to_state_ptr->pm_image.w_ext_ref_out 
                        |= from_state_ptr->pm_image.w_ext_ref_out & CG_REF_OUT_MASK;
    }

/*-h- LWORD store_cg_ref_state(state_ptr)
 *
 *      PM_SSTATE_TYPE *state_ptr;
 *  
 */
LWORD store_cg_ref_state 
    (
    PM_SSTATE_TYPE *state_ptr
    )
    {
    move_cg_ref_state(&(cur_pm_data_ptr->shadow_ptr->cur_state), state_ptr);
    return (STS_OK);
    }

/*-h- LWORD load_cg_ref_state (state_ptr)
 * 
 *      PM_SSTATE_TYPE *state_ptr;
 *  
 */
LWORD load_cg_ref_state 
    (
    PM_SSTATE_TYPE *state_ptr
    )
    {
    FAST PM_STRING         *pm             = cur_pm_ptr;
    FAST PM_SSTATE_TYPE *cur_state_ptr  = &(cur_pm_data_ptr->shadow_ptr->cur_state);

    move_cg_ref_state(state_ptr, cur_state_ptr);
    
    pm->r3.w_meas_sel    = cur_state_ptr->pm_image.w_meas_sel;
    pm->r4.w_ext_ref_out = cur_state_ptr->pm_image.w_ext_ref_out;

    return (STS_OK);
    }
/************************************************************************************/

/*-h- VOID move_dds_ref_state(from_state_ptr, to_state_ptr)
 *
 *      FAST PM_SSTATE_TYPE *from_state_ptr;
 *      FAST PM_SSTATE_TYPE *to_state_ptr;
 *
 */
VOID move_dds_ref_state 
    (
    PM_SSTATE_TYPE *from_state_ptr,
    PM_SSTATE_TYPE *to_state_ptr
    )
    {
    to_state_ptr->pm_image.w_meas_sel    &= ~DDS_REF_MSEL_MASK;
    to_state_ptr->pm_image.w_meas_sel 
                        |= from_state_ptr->pm_image.w_meas_sel & DDS_REF_MSEL_MASK;
    }

/*-h- LWORD store_dds_ref_state(state_ptr)
 *
 *      PM_SSTATE_TYPE *state_ptr;
 *
 */
LWORD store_dds_ref_state 
    (
    PM_SSTATE_TYPE *state_ptr
    )
    {
    move_dds_ref_state(&(cur_pm_data_ptr->shadow_ptr->cur_state), state_ptr);
    return (STS_OK);
    }

/*-h- LWORD load_dds_ref_state (state_ptr)
 * 
 * 
 */
LWORD load_dds_ref_state 
    (
    PM_SSTATE_TYPE *state_ptr
    )
    {
    FAST PM_STRING         *pm             = cur_pm_ptr;
         PM_SSTATE_TYPE *cur_state_ptr  = &(cur_pm_data_ptr->shadow_ptr->cur_state);

    move_dds_ref_state(state_ptr, cur_state_ptr);
    
    pm->r3.w_meas_sel    = cur_state_ptr->pm_image.w_meas_sel;

    return (STS_OK);
    }
/************************************************************************************/

/*-h- VOID move_dds_state(from_dds_ptr, to_dds_ptr)
 *
 *      FAST DDS_VAL_TYPE   *from_dds_ptr;
 *      FAST DDS_VAL_TYPE   *to_dds_ptr;
 *
 */
VOID move_dds_state 
    (
    DDS_VAL_TYPE   *from_dds_ptr,
    DDS_VAL_TYPE   *to_dds_ptr
    )
    {
    FAST WORD   i;

    to_dds_ptr->started    = from_dds_ptr->started   ;
    to_dds_ptr->nco_mode   = from_dds_ptr->nco_mode  ;
    to_dds_ptr->range      = from_dds_ptr->range     ;
    to_dds_ptr->data_type  = from_dds_ptr->data_type ;
    to_dds_ptr->data_val   = from_dds_ptr->data_val  ;
    to_dds_ptr->times_over = from_dds_ptr->times_over;

    for (i = 0; i <= NCO_SIZE; i++)
        {
        to_dds_ptr->nco_data[i] = from_dds_ptr->nco_data[i];
        }
    }

/*-h- LWORD store_dds_state(dds, state_ptr)
 *
 *      WORD            dds;
 *      PM_SSTATE_TYPE *state_ptr;
 *
 */
LWORD store_dds_state 
    (
    WORD            dds,
    PM_SSTATE_TYPE *state_ptr
    )
    {
    switch (dds)
        {
        case PM_DDS1_DEV:
            move_dds_state(&(cur_pm_data_ptr->shadow_ptr->cur_state.pm_image.dds1), 
                                                        &(state_ptr->pm_image.dds1));
            break;
        case PM_DDS2_DEV:
            move_dds_state(&(cur_pm_data_ptr->shadow_ptr->cur_state.pm_image.dds2), 
                                                        &(state_ptr->pm_image.dds2));
            break;
        case PM_DDS_DEV:
            move_dds_state(&(cur_pm_data_ptr->shadow_ptr->cur_state.pm_image.dds1),
                                                        &(state_ptr->pm_image.dds1));
            move_dds_state(&(cur_pm_data_ptr->shadow_ptr->cur_state.pm_image.dds2), 
                                                        &(state_ptr->pm_image.dds2));
            break;
        default:
            return (PM_BAD_DDS_NO);
        }
    return (STS_OK);
    }

/*-h- LWORD load_dds_state (dds, state_ptr)
 * 
 *           WORD            dds;
 *      FAST PM_SSTATE_TYPE *state_ptr;
 *  
 */
LWORD load_dds_state 
    (
    WORD            dds,
    PM_SSTATE_TYPE *state_ptr
    )
    {
    FAST PM_STRING         *pm          = cur_pm_ptr;
    FAST PM_IMAGE_STR   *pm_image    = &(cur_pm_data_ptr->shadow_ptr->cur_state.pm_image);
    FAST DDS_VAL_TYPE   *dds_ptr;

    switch (dds)
        {
        case PM_DDS1_DEV:
            dds_ptr = &(state_ptr->pm_image.dds1);
            move_dds_state(dds_ptr, &(pm_image->dds1));
            set_dds_regs (dds, pm, dds_ptr);
            pm->ld_strb_nco = 0;
            if (dds_ptr->started)
                pm->start_dds1 = 0;
            break;

        case PM_DDS2_DEV:
            dds_ptr = &(state_ptr->pm_image.dds2);
            move_dds_state(dds_ptr, &(pm_image->dds2));
            set_dds_regs (dds, pm, dds_ptr);
            pm->ld_strb_nco = 0;
            if (dds_ptr->started)
                pm->start_dds2 = 0;
            break;

        case PM_DDS_DEV:
            dds_ptr = &(state_ptr->pm_image.dds1);
            move_dds_state(dds_ptr, &(pm_image->dds1));
            set_dds_regs (dds, pm, dds_ptr);

            dds_ptr = &(state_ptr->pm_image.dds2);
            move_dds_state(dds_ptr, &(pm_image->dds2));
            set_dds_regs (dds, pm, dds_ptr);

            pm->ld_strb_nco = 0;
            if (pm_image->dds1.started)
                pm->start_dds1 = 0;
            if (pm_image->dds2.started)
                pm->start_dds2 = 0;
            break;

        default:
            return (PM_BAD_DDS_NO);
        }
    return (STS_OK);
    }
/************************************************************************************/

/*-h- VOID move_pll_state(from_state_ptr, to_state_ptr)
 *
 *      FAST PM_SSTATE_TYPE *from_state_ptr;
 *      FAST PM_SSTATE_TYPE *to_state_ptr;
 *
 */
VOID move_pll_state 
    (
    PM_SSTATE_TYPE *from_state_ptr,
    PM_SSTATE_TYPE *to_state_ptr
    )
    {
    FAST WORD   i;

        /* move the reference connection state */

    to_state_ptr->pm_image.w_meas_sel    &= ~PLL_REF_MSEL_MASK;
    to_state_ptr->pm_image.w_meas_sel 
                        |= from_state_ptr->pm_image.w_meas_sel    & PLL_REF_MSEL_MASK;

    to_state_ptr->pm_image.w_ext_ref_out &= ~PLL_REF_OUT_MASK;
    to_state_ptr->pm_image.w_ext_ref_out 
                        |= from_state_ptr->pm_image.w_ext_ref_out & PLL_REF_OUT_MASK;

        /* move the frequency state */

    to_state_ptr->pm_image.pll.started = from_state_ptr->pm_image.pll.started;
    to_state_ptr->pm_image.pll.mul     = from_state_ptr->pm_image.pll.mul    ;
    to_state_ptr->pm_image.pll.div     = from_state_ptr->pm_image.pll.div    ;
    
    for (i = 0; i < 3; i++)
        {
        to_state_ptr->pm_image.pll.a_ctr_nib[i]   = from_state_ptr->pm_image.pll.a_ctr_nib[i]  ;
        to_state_ptr->pm_image.pll.n_ctr_nib[i]   = from_state_ptr->pm_image.pll.n_ctr_nib[i]  ;
        to_state_ptr->pm_image.pll.ref_ctr_nib[i] = from_state_ptr->pm_image.pll.ref_ctr_nib[i];
        }
    }


/*-h- LWORD store_pll_state(state_ptr)
 *
 *      PM_SSTATE_TYPE *state_ptr;
 *
 */
LWORD store_pll_state 
    (
    PM_SSTATE_TYPE *state_ptr
    )
    {
    move_pll_state(&(cur_pm_data_ptr->shadow_ptr->cur_state), state_ptr);
    return (STS_OK);
    }

/*-h- LWORD load_pll_state (state_ptr)
 * 
 *      FAST PM_SSTATE_TYPE *state_ptr;
 * 
 */
LWORD load_pll_state 
    (
    PM_SSTATE_TYPE *state_ptr
    )
    {
    FAST PM_STRING         *pm            = cur_pm_ptr;
    FAST PM_SSTATE_TYPE *cur_state_ptr = &(cur_pm_data_ptr->shadow_ptr->cur_state);
         LWORD           status        = STS_OK;

    move_pll_state(state_ptr, cur_state_ptr);

        /* load reference setup */
    pm->r3.w_meas_sel    = cur_state_ptr->pm_image.w_meas_sel;
    pm->r4.w_ext_ref_out = cur_state_ptr->pm_image.w_ext_ref_out;

        /* load ratio setup */
    set_pll_regs(pm, &(cur_state_ptr->pm_image.pll));

    if (cur_state_ptr->pm_image.pll.started)
        pm->start_pll = 0;

    return (status);
    }

