/*
 *   This source file is the property of LTX Corporation.
 *             Copyright 1989, LTX Corporation
 */

/*
 *  Revision History:
 *  
 *	99-05-19	aday	Cadence / Envision speedup project
 *  96-10-18    rtp     SPR 6122 Do Not fault but return 0.0 if the "measure pm" times out
 *                               Do Not fault if "wait for pm counter" times out
 *  96-09-10    rtp     SPR 7273 Add a way to enable the pm internal clock while
 *                      using the external reference
 *  02-07-92    FLB     Changed routine await_ctr_done to use the new tc_polled_wait
 *                          routine rather than tc_polling_wait.
 *  02-05-92    FLB     Changed routine await_ctr_done to use actual timeout requested
 *                          rather than a constant 1280 milli-seconds.
 *  12-10-91    FLB     Changed to be ANSI compliant.
 *  09-27-90    AMM     Added macro calls to conditionaly compile debug code for final configuration
 *                          Added tc_dbg_macros.h to include list
 *  09-21-90    FLB     Changed access to data_space to handle changes made for
 *                          stored states.
 *  06-27-90    FLB     Change routine cg_eeprom_checksum_ok to assume eeprom has 128
 *                          bytes rather than 64.  Checksum stored in last 2 bytes.
 *  06-05-90    FLB     Changed routines cg_eeprom_checksum_ok and load_clk_gen_cal_data
 *                          to mask their eeprom reads to 8 bits since the eeprom is
 *                          8 bits and the high order byte is returned high.
 *  05-03-90    FLB     Changed routine await_ctr_done to simply return in the simulator
 *                          since the meas_done bit will never become set.
 *  04-16-90    FLB     Changed routine await_ctr_done to use the new tc_polling_wait
 *                          rather than a hard coded timeout loop.
 *  04-10-90    FLB     Added use of shadow_ptr->allotted_resources to prevent the
 *                          use of resources not allotted to the current head.
 *  03-13-90    FLB     Added new routine load_clk_gen_cal_data and its support 
 *                          routines so that this could automatically be done when 
 *                          the board is initialized.
 *  03-05-90    FLB     Changed from including <ltx_std.h> to "include/ltx_std.h"
 *                          per latest standards.
 *                      Changed from using debug_drvr to using debug_pm.
 *                      Added include for head_util.h, pm_macros.h and pm_data.h
 *                          since they are now needed.
 *                      Changed all routines
 *                          to use the new globals cur_pm_ptr and cur_pm_data_ptr
 *                          rather than the globals image_ptr, reg_ptr, gate_stat,
 *                          pm_data, pm_listen, start_addr, load_addr and id
 *                          which were deleted in support of multiple heads.
 *                          Also to use new DDS_VAL_TYPE fields in PM_IMAGE_STR rather
 *                          than individual fields which kept unnecessary data and
 *                          failed to keep some needed data as well as globals
 *                          which have also been incorporated into this structure.
 *                      Deleted global variables dds1_started, dds2_started, range,
 *                          byte[7], first_dds_no, data1, data_type1, times_over1, 
 *                          second_dds, data2, data_type2 and times_over2 since
 *                          their equivalents are now kept in the new DDS_VAL_TYPE
 *                          fields in the PM_IMAGE_STR.
 *                      Deleted global variable fgate since it is now contained in the
 *                          shadow field for clk_gen_meas.
 *                      Added use of new definitions ALL_BDS, EVENT_BD and COUNTER_BD
 *                          where appropriate to clarify the code.
 *                      Added use of new macros Announce_PM_OP and If_DBG_PM where
 *                          appropriate.
 *                      Changed routines set_val and set_regs to static and changed
 *                          their names to set_dds_val and set_dds_regs respectively
 *                          since they are only used here, and they must now use
 *                          data in a shadow structure their interfaces have changed.
 *                      Created new routine set_dds_phase to handle phase setting
 *                          of the DDS shadow image before the reegisters are set.
 *                      Added new routines init_dds_val and init_pll_val to help 
 *                          improve the code in pm_init.
 *                      Added definitions for PM_F_MEAS_STARTED and PM_F_MEAS_STOPPED
 *                          so that the pm_meas code would be more understandable.
 *                      Changed routines wait_count and read_count from comments to
 *                          fully functional routines within conditional UNIMPLEMENTED
 *                          so that they may contain the full set of documenting
 *                          comments.
 *                      Created new static routines await_ctr_done and read_ctr_meas
 *                          so that the pm_meas and the UNIMPLEMENTED routines 
 *                          wait_count and read_count will all share the same logic 
 *                          to accomplish these tasks.
 *  02-14-90    blk     At if debug_drvr tests to print statements
 *
 */

#include <util/ltx_trans_path.h>
#include  <stdio.h>
#include "include/ltx_std.h"
#include "include/tc_dbg_macros.h"
#include "include/head_util.h"
#include "include/tc_gbl.h"
#include "include/tc_tm_ss.h"
#include "include/pm_defs.h"
#include "include/pm_status_page.h"
#include "include/pm_data.h"
#include "include/pm_opcodes.h"
#include "include/global_opcodes.h"
#include "include/status.h"
#include "include/pm_sts.h"
#include "include/pm_macros.h"

#include "include/pm_global_data.ph"
#include "include/tc_delay.ph"
#include "include/tc_setdbg.ph"
#include "include/pm_clk_gen.ph"
#include "include/tc_pr.h"

/* The next two definitions are masks 
 * for use on r5.r_cntrs_status while making measurements
 */
#define PM_F_MEAS_STARTED   0x0007
#define PM_F_MEAS_STOPPED   0x0008
extern BOOL using_sim; //global flag




static LWORD set_dds_val 
    (
    DDS_VAL_TYPE   *dds
    );
static VOID set_dds_phase 
    (
    DDS_VAL_TYPE   *dds,
    WORD            phase
    );
static LWORD await_ctr_done 
    (
    FLOAT   timeout     /* maximum number of seconds to wait */
    );
static LWORD read_ctr_meas 
    (
    WORD    result_type     /* type of result desired */
    );
static VOID move_cg_eeprom_to_ram 
    (
    PM_STRING         *pm
    );
static BOOL cg_eeprom_checksum_ok
    (
    PM_STRING *pm
    );


/*-h- VOID init_dds_val (dds)
 *      FAST DDS_VAL_TYPE   *dds;
 *
 *   This function initializes the nco data for a given dds.
 */
VOID init_dds_val 
    (
    DDS_VAL_TYPE   *dds
    )
    {
    WORD    i;

    dds->started    = NO;
    dds->nco_mode   = NCO_TWS_COMP_OFF;
    dds->range      = 1;
    dds->data_type  = 0;
    dds->data_val   = 0.0;
    dds->times_over = 0;

    for (i=0; i<=NCO_SIZE; i++) /* array is sized [NCO_SIZE+1] */
        dds->nco_data[i] = 0;
    }

/*-h- VOID init_pll_val (pll)
 *      FAST PLL_VAL_TYPE   *pll;
 *
 *   This function initializes the data for a given pll.
 */
VOID init_pll_val 
    (
    PLL_VAL_TYPE   *pll
    )
    {
    WORD    i;

    pll->started = NO;
    pll->mul     = 0;
    pll->div     = 0;

    for (i=0; i<3; i++) 
        {
        pll->n_ctr_nib[i]   = 0;
        pll->a_ctr_nib[i]   = 0;
        pll->ref_ctr_nib[i] = 0;
        }
    }

/*-h- static LWORD set_dds_val (dds)
 *      FAST DDS_VAL_TYPE   *dds;
 *
 *   This function sets up the nco data for a given dds.
 */
static LWORD set_dds_val 
    (
    DDS_VAL_TYPE   *dds
    )
    {
    DOUBLE  freq;
    DOUBLE  scratch[7];
    INT     i;

    switch (dds->data_type)
        {
        case DDS_FREQ :
            freq = dds->data_val;
            break;
        case DDS_FREQ_TIMES :
            freq = dds->data_val * dds->times_over;
            break;
        case DDS_PERIOD :
            freq = 1/dds->data_val;
            break;
        case DDS_PERIOD_OVER :
            freq = dds->times_over/dds->data_val;
            break;

        default :
            return (PM_BAD_APK);
        }

/*   Check for runtime error  
 */
   if ((freq <= DDS_FREQ_LOW) || (freq >= DDS_FREQ_HIGH))
        return (PM_BAD_DDS_FREQ_RANGE);

    /*check for frequency range*/

    if (freq <= 10.05e6)
        dds->range = 1;
    if ((freq > 10.05e6) && (freq <= 14e6))
        dds->range = 2;
    if (freq > 14e6)
        dds->range = 4;

/* calculate the 48-bit NCO register and split into 6 bytes
 */
    if (dds->range > 1)
        freq /= 2;

    scratch[6] = freq / 50.0e6;
    dds->nco_data[6] = 0;

    for (i=5; i>=0; i--)
        {
        scratch[i]       = (scratch[i+1] - (DOUBLE)dds->nco_data[i+1]) * 256;
        dds->nco_data[i] = (WORD)scratch[i];
        }
    If_DBG_PM(PM_DBG_CLK_GEN)
        {
        DEBUG_CODE( pr (P_LOG,"    set_dds_val:\n"); )
        DEBUG_CODE( for (i=0; i<=5; i++) )
            DEBUG_CODE( pr (P_LOG,"                %1d %6.2f %8d\n", i, scratch[i], dds->nco_data[i]); )
        }
    return (STS_OK);
    }

/*-h- static VOID set_dds_phase (dds, phase)
 *      FAST DDS_VAL_TYPE   *dds;
 *           WORD            phase;
 *
 *   This function sets up the nco mode data for a given dds and phase
 */
static VOID set_dds_phase 
    (
    DDS_VAL_TYPE   *dds,
    WORD            phase
    )
    {
    if (phase == PM_COS_OUT)
        dds->nco_mode |=  NCO_COS_ON;
    else
        dds->nco_mode &= ~NCO_COS_ON;
    }

/*-h- VOID set_dds_regs (n, p, dds)
 *           WORD           n;    * identifier of dds to set      *
 *      FAST PM_STRING        *p;    * pointer to pm hardware to set *
 *      FAST DDS_VAL_TYPE  *dds;  * pointer to shadow info to use *
 *
 *   This function sets up the registers for a given dds.
 */
VOID set_dds_regs 
    (
    WORD           n,
    PM_STRING        *p,
    DDS_VAL_TYPE  *dds
    )
    {
    WORD    i;

    if (n == PM_DDS1_DEV)
        {
        p->clear_dds1   = 0;
        p->w_nco1_mode  = dds->nco_mode | NCO_CHIP_SEL_ON;
        p->w_dds1_range = dds->range;

        for (i = 0; i <= 5; i++)
            p->w_byte_nco1 = (i<<8) | dds->nco_data[i];

        p->w_nco1_mode  = dds->nco_mode & ~NCO_CHIP_SEL_ON;
        }
    else
        {
        p->clear_dds2   = 0;
        p->w_nco2_mode  = dds->nco_mode | NCO_CHIP_SEL_ON;
        p->w_dds2_range = dds->range;

        for (i = 0; i <= 5; i++)
            p->w_byte_nco2 = (i<<8) | dds->nco_data[i];

        p->w_nco2_mode  = dds->nco_mode & ~NCO_CHIP_SEL_ON;
        }
    }

/*-h- VOID set_pll_regs (pm, pll)
 *
 *      FAST PM_STRING        *pm;   * pointer to pm hardware to set *
 *      FAST PLL_VAL_TYPE  *pll;  * pointer to shadow info to use *
 *
 *   This function sets up the registers for the pll.
 */
VOID set_pll_regs 
    (
    PM_STRING        *pm,
    PLL_VAL_TYPE  *pll
    )
    {
    pm->w_pll_ref_div = 0x20 | pll->n_ctr_nib[0];
    pm->w_pll_ref_div = 0x30 | pll->n_ctr_nib[1];
    pm->w_pll_ref_div = 0x40 | pll->n_ctr_nib[2];

    pm->w_pll_ref_div =        pll->a_ctr_nib[0];
    pm->w_pll_ref_div = 0x10 | pll->a_ctr_nib[1];

    pm->w_pll_ref_div = 0x50 | pll->ref_ctr_nib[0];
    pm->w_pll_ref_div = 0x60 | pll->ref_ctr_nib[1];
    pm->w_pll_ref_div = 0x70 | pll->ref_ctr_nib[2];
    }
/*-h- static LWORD await_ctr_done (timeout)
 *
 *      FLOAT   timeout;    * maximum number of seconds to wait *
 *
 *   This function waits for the counter on the clock gen board to complete a 
 *   measurement which was started previously.
 */
static LWORD await_ctr_done 
    (
    FLOAT   timeout     /* maximum number of seconds to wait */
    )
    {
    FAST PM_STRING    *pm      = cur_pm_ptr;
    FAST LWORD      tout    = (LWORD)((timeout * 1000.0) + 0.5); /* milli-seconds */

    if (tout == 0)
        tout = 1; /* ensure a minimum delay */

#ifdef DEBUG_ON
    if (DBG_PM_CLK_GEN)
        pr (P_LOG,"  PM: waiting %e secs (%ld mS) for measurement completion.\n", 
                                                                        timeout, tout);
#endif
    /* #if defined( SUN_TCOS ) */
    if( !using_sim )
        {
        if (!tc_polled_wait (&(pm->r5.r_cntrs_status)
                                    , PM_F_MEAS_STOPPED
                                    , PM_F_MEAS_STOPPED
                                    , timeout
                         )
            )
            return (PM_CL_GEN_TIMEOUT);
        }
    /* #endif */
        return (STS_OK);
    }
/*-h- static LWORD read_ctr_meas (result_type)
 *
 *      WORD    result_type;    * type of result desired *
 *
 *   This function reads the counter on the clock gen board 
 *   assuming it has completed a measurement which was started previously.
 */
static LWORD read_ctr_meas 
    (
    WORD    result_type     /* type of result desired */
    )
    {
    FAST PM_STRING                 *pm         = cur_pm_ptr;
    FAST PM_IMAGE_STR           *pm_image   = &(cur_pm_data_ptr->shadow_ptr->cur_state.pm_image);
    FAST PM_READBACK_DATA_TYPE  *answer_ptr =  (cur_pm_data_ptr->readback_ptr);
    FAST CLK_GEN_MEAS_STORE     *meas_ptr   = &(cur_pm_data_ptr->shadow_ptr->clk_gen_meas);
         LWORD                   fc_temp;

    pm->r2.w_cntrs_mode = pm_image->w_cntrs_mode = SEL_MSW_FCNTR;
    fc_temp = (LWORD)pm->r3.r_msw_fcntr;
    fc_temp <<= 16;
    pm->r2.w_cntrs_mode = pm_image->w_cntrs_mode = SEL_LSW_FCNTR;
    fc_temp += pm->r4.r_lsw_fcntr;

    DEBUG_CODE( if (DBG_PM_CLK_GEN) )
        DEBUG_CODE( pr (P_LOG,"  PM: Reading measurement type %d; cnt = %ld.\n", result_type, fc_temp); )

    switch (result_type)
        {
        case PM_COUNT_INTO :
            answer_ptr->size     = sizeof(LWORD);
            meas_ptr->meas_count = answer_ptr->data.count = fc_temp;
            if (fc_temp == 0)
                meas_ptr->meas_freq = 0.0;
            else
                meas_ptr->meas_freq = (DOUBLE)((meas_ptr->fgate+1) * 10e6 /(fc_temp+1));
            break;

        case PM_FREQ_INTO :
            answer_ptr->size = sizeof(DOUBLE);
            if (fc_temp == 0)
                meas_ptr->meas_freq = answer_ptr->data.freq = 0.0;
            else
                meas_ptr->meas_freq = answer_ptr->data.freq = (DOUBLE)((meas_ptr->fgate+1) * 10e6 /(fc_temp+1));
            meas_ptr->meas_count = fc_temp;
            break;

        default:
            return (PM_CLK_GEN_BAD_TYPE);
        }

    DEBUG_CODE( if (DBG_PM_CLK_GEN) )
        {
        DEBUG_CODE( pr (P_LOG,"    : result is %ld, %e\n", meas_ptr->meas_count, meas_ptr->meas_freq); )
        }
    return (STS_OK);
    }
/**********************************************************************************/

/*-h- LWORD pm_cl_g_ref ()
 *
 * This function does the necessary setup on the board to connect either internal
 * or external or master clock generator.
 */
LWORD pm_cl_g_ref ( VOID )
    {
    FAST PM_STRING             *pm         = cur_pm_ptr;
    FAST PM_IMAGE_STR       *pm_image   = &(cur_pm_data_ptr->shadow_ptr->cur_state.pm_image);
    FAST PM_CL_G_REF_CMD    *ptr;

    Announce_PM_OP("pm_cl_g_ref");

    ptr         = (CAST_OK PM_CL_G_REF_CMD *)pm_apk_ptr;
    pm_apk_ptr += sizeof( PM_CL_G_REF_CMD );

    if (!(PM_CG_REF_RES_BIT 
            & cur_pm_data_ptr->shadow_ptr->allotted_resources.sw_s.clk_gen.s.cg_resources)
       )
        return (PM_NON_ALLOT_RES);  /* clock gen reference has not been allotted */

    switch (ptr->clock_ref)
        {
        case PM_INTERNAL :
            pm_image->w_meas_sel &= MAIN_CLK_SEL_INT;
            pm->r3.w_meas_sel     = pm_image->w_meas_sel    &= INT_100MHZ_ON;
            pm->r4.w_ext_ref_out  = pm_image->w_ext_ref_out &= ~INT_100MHZ_DIS;
            break ;

        case PM_EXTERNAL :
            pm_image->w_meas_sel &= MAIN_CLK_SEL_INT;
            pm->r3.w_meas_sel     = pm_image->w_meas_sel    |= MAIN_CLK_SEL_EXT;
            pm->r4.w_ext_ref_out  = pm_image->w_ext_ref_out |= INT_100MHZ_DIS;
            break ;

        case  PM_MASTER_CLOCK :
            pm_image->w_meas_sel &= MAIN_CLK_SEL_INT;
            pm->r3.w_meas_sel     = pm_image->w_meas_sel    |= MAIN_CLK_SEL_MC;
            pm->r4.w_ext_ref_out  = pm_image->w_ext_ref_out |= INT_100MHZ_DIS;
            break ;

        case PM_EXTERNAL_EN_INTERNAL :    /*  SPECIAL CASE FOR CALIBRATION, LEAVE INTERNAL CLK ENABLED */
                                    pm_image->w_meas_sel    &= MAIN_CLK_SEL_INT;
            pm->r3.w_meas_sel     = pm_image->w_meas_sel    |= MAIN_CLK_SEL_EXT;

            pm->r4.w_ext_ref_out  = pm_image->w_ext_ref_out &= ~INT_100MHZ_DIS;
            break ;

        default:
            return (PM_CL_G_ILL_REF);
        }
     If_DBG_PM(PM_DBG_CLK_GEN)
        {
        DEBUG_CODE( pr (P_LOG,"PM_cl_g_ref: W_MEAS_SEL    = 0x%04x\n", pm_image->w_meas_sel); )
        DEBUG_CODE( pr (P_LOG,"           : W_EXT_REF_OUT = 0x%04x\n", pm_image->w_ext_ref_out); )
        }
     return (STS_OK);
     }
/*-h- LWORD pm_dds_ref ()
 *
 *   This function connects either gen reference or pll to dds
 */
LWORD pm_dds_ref ( VOID )
    {
    FAST PM_STRING             *pm         = cur_pm_ptr;
    FAST PM_IMAGE_STR       *pm_image   = &(cur_pm_data_ptr->shadow_ptr->cur_state.pm_image);
    FAST PM_DDS_REF_CMD     *ptr;

    Announce_PM_OP("pm_dds_ref");

    ptr         = (CAST_OK PM_DDS_REF_CMD *)pm_apk_ptr;
    pm_apk_ptr += sizeof( PM_DDS_REF_CMD );

    if (!(PM_DDS_REF_RES_BIT 
            & cur_pm_data_ptr->shadow_ptr->allotted_resources.sw_s.clk_gen.s.cg_resources)
       )
        return (PM_NON_ALLOT_RES);  /* DDS reference has not been allotted */

    if ( ptr->dds_ref == PM_DDS_CL_G_REF )
        {
        pm_image->w_meas_sel &= ~PLL_CLK_DDS_EN;
        pm->r3.w_meas_sel     = pm_image->w_meas_sel &= DDS_CLK_SEL_INT;
        }
    else if ( ptr->dds_ref == PM_DDS_PLL_REF)
        {
        pm_image->w_meas_sel |= PLL_CLK_DDS_EN;
        pm->r3.w_meas_sel     = pm_image->w_meas_sel |= DDS_CLK_SEL_PLL;
        }
    else
        {
        return (PM_DDS_ILL_REF);
        }
    If_DBG_PM(PM_DBG_CLK_GEN)
        { //without this parenthsis, for the non-debug build, the return (STS_OK) will belong to If_DBG_PM code
        //and if this is not true, a garbage will return - bad status - yux 07/10/2003
        DEBUG_CODE( pr (P_LOG, "PM_dds_ref: W_MEAS_SEL = 0x%04x\n", pm_image->w_meas_sel) ; )
        }

     return (STS_OK);
     }
/*-h- LWORD pm_pll_ref ()
 *
 *   This function connects either gen reference or pm clock line to pll
 */
LWORD pm_pll_ref ( VOID )
    {
    FAST PM_STRING             *pm         = cur_pm_ptr;
    FAST PM_IMAGE_STR       *pm_image   = &(cur_pm_data_ptr->shadow_ptr->cur_state.pm_image);
    FAST PM_PLL_REF_CMD     *ptr;

    Announce_PM_OP("pm_pll_ref");

    ptr         = (CAST_OK PM_PLL_REF_CMD *)pm_apk_ptr;
    pm_apk_ptr += sizeof( PM_PLL_REF_CMD );

    if (!(PM_PLL_RES_BIT 
            & cur_pm_data_ptr->shadow_ptr->allotted_resources.sw_s.clk_gen.s.cg_resources)
       )
        return (PM_NON_ALLOT_RES);  /* PLL has not been allotted */

    switch ( ptr->pll_ref )
        {
        case PM_PLL_CL_G_REF :
            pm->r3.w_meas_sel    = pm_image->w_meas_sel    &= PLL_CLK_SEL_INT;
            pm->r4.w_ext_ref_out = pm_image->w_ext_ref_out &= PLL_PMCLK_DIS;
            break;

        case PM_PLL_CLK_LINE :
                /*  Check for runtime error  */
            if ((ptr->line_no < MIN_LINE_NO) || (ptr->line_no > MAX_LINE_NO))
                {
                return (PM_PLL_BAD_LINE_NO);
                }
            else
                {
                pm_image->w_meas_sel    &= PLL_CLK_SEL_INT;
                pm_image->w_meas_sel    |= PLL_CLK_SEL_PMLINE;
                pm->r3.w_meas_sel
                    = pm_image->w_meas_sel
                                        |= (PLL_PMCLKLINE_SEL * ((ptr->line_no)-1));
                pm_image->w_ext_ref_out &= PMCLKLINE_DIS;
                pm_image->w_ext_ref_out |= PLL_PMCLK_EN;
                pm->r4.w_ext_ref_out
                    = pm_image->w_ext_ref_out
                                        |= (PMCLKLINE_EN << ((ptr->line_no)-1));
                }
            break;

        default:
            return (PM_PLL_ILL_REF);
        }
     If_DBG_PM(PM_DBG_CLK_GEN)
        {
        DEBUG_CODE( pr (P_LOG,"PM_pll_ref: W_MEAS_SEL    = 0x%04x\n", pm_image->w_meas_sel); )
        DEBUG_CODE( pr (P_LOG,"          : W_EXT_REF_OUT = 0x%04x\n", pm_image->w_ext_ref_out); )
        }
    return (STS_OK);
    }

/*-h- LWORD pm_set_freq ()
 *
 *   This function sets up either dds1 frequency or dds2 frequency or both
 *   Note that the resource requirements are checked before any hardware addressing.
 */
LWORD pm_set_freq ( VOID )
    {
    FAST PM_STRING             *pm         = cur_pm_ptr;
    FAST PM_IMAGE_STR       *pm_image   = &(cur_pm_data_ptr->shadow_ptr->cur_state.pm_image);
    PM_SET_DDS_CMD     ptr;
    FAST DDS_VAL_TYPE       *dds;
    FAST BYTE                req_res;
         LWORD               status;

    Announce_PM_OP("pm_set_freq");

    /* ptr         = ( PM_SET_DDS_CMD *)pm_apk_ptr; */
    memcpy(&ptr, pm_apk_ptr, sizeof( PM_SET_DDS_CMD ));
    pm_apk_ptr += sizeof( PM_SET_DDS_CMD );

#ifdef  DEBUG_ON

    If_DBG_PM(PM_DBG_CLK_GEN)
        {
        pr (P_LOG,"    pm_set_freq PM_SET_DDS_CMD data:\n");
        pr (P_LOG,"        %1d %10.10f %1d %2d %1d \n",
                                ptr.first_dds_no, ptr.data1, ptr.data_type1,
                                            ptr.times_over1, ptr.phase1
                );
        pr (P_LOG,"        %1d %10.10f %1d %2d %1d \n",
                                ptr.second_dds, ptr.data2, ptr.data_type2,
                                            ptr.times_over2, ptr.phase2
                );
        }
#endif

    if (ptr.first_dds_no == PM_DDS1_DEV)
        {
        dds = &pm_image->dds1;
        req_res = PM_DDS1_RES_BIT;
        }
    else if (ptr.first_dds_no == PM_DDS2_DEV)
        {
        dds = &pm_image->dds2;
        req_res = PM_DDS2_RES_BIT;
        }
    else
        {
        return ( PM_BAD_DDS_NO);
        }
    switch (ptr.second_dds)
        {
        case PM_DDS1_DEV:
            req_res |= PM_DDS1_RES_BIT;
            break;

        case PM_DDS2_DEV:
            req_res |= PM_DDS2_RES_BIT;
            break;

        case 0:                 /* there is no second one */
            break;

        default:
            return ( PM_BAD_DDS_NO);
        }
    if (!(req_res
            & cur_pm_data_ptr->shadow_ptr->allotted_resources.sw_s.clk_gen.s.cg_resources)
       )
        return (PM_NON_ALLOT_RES);  /* the required DDS(s) have not been allotted */

    dds->data_val   = ptr.data1;
    dds->data_type  = ptr.data_type1;
    dds->times_over = ptr.times_over1;
        
    status = set_dds_val (dds);
    if (status != STS_OK)
        return (status);

    set_dds_phase(dds, ptr.phase1);

    set_dds_regs (ptr.first_dds_no, pm, dds);

    switch (ptr.second_dds)
        {
        case PM_DDS1_DEV:
            dds = &pm_image->dds1;
            break;

        case PM_DDS2_DEV:
            dds = &pm_image->dds2;
            break;

        case 0:                 /* there is no second one, start first if needed */
            pm->ld_strb_nco = 0;
            if (dds->started)
                {
                if (ptr.first_dds_no == PM_DDS1_DEV)
                    {
                    pm->start_dds1 = 0;
                    }
                else /* must be dds2 */
                    {
                    pm->start_dds2 = 0;
                    }
                }
            return(STS_OK);

        default:
            return ( PM_BAD_DDS_NO);
        }

    dds->data_val   = ptr.data2;
    dds->data_type  = ptr.data_type2;
    dds->times_over = ptr.times_over2;
        
    status = set_dds_val (dds);
    if (status != STS_OK)
        return (status);

    set_dds_phase(dds, ptr.phase2);

    set_dds_regs (ptr.second_dds, pm, dds);

    pm->ld_strb_nco = 0;

        /* Note that loading new dds data causes the dds to stop so that any which 
         * were running before being loaded must now be reloaded.  This assumes that 
         * the two entries found were one for each dds rather than some other funny 
         * combination not caught by the checks.
         */
    if (pm_image->dds1.started)
        pm->start_dds1 = 0;

    if (pm_image->dds2.started)
        pm->start_dds2 = 0;

    return (STS_OK);
    }

/*-h- LWORD pm_pll_rat ()
 *
 *   This function sets up pll frequency to ratio specified by mul/div
 */
LWORD pm_pll_rat ( VOID )
    {
    FAST PM_STRING             *pm     = cur_pm_ptr;
    FAST PLL_VAL_TYPE       *pll    = &(cur_pm_data_ptr->shadow_ptr->cur_state.pm_image.pll);
    FAST PM_PLL_RATIO_CMD   *ptr;

    WORD    n_counter;
    WORD    a_counter;

    Announce_PM_OP("pm_pll_rat");

    ptr         = (CAST_OK PM_PLL_RATIO_CMD *)pm_apk_ptr;
    pm_apk_ptr += sizeof( PM_PLL_RATIO_CMD );

    If_DBG_PM(PM_DBG_CLK_GEN)
        {
        DEBUG_CODE( pr (P_LOG,"PM_pll_rat: mul = %d, div = %d\n", ptr->mul, ptr->div); )
        }

/*   Check for runtime errors
 */
    if (!(PM_PLL_RES_BIT 
            & cur_pm_data_ptr->shadow_ptr->allotted_resources.sw_s.clk_gen.s.cg_resources)
       )
        return (PM_NON_ALLOT_RES);  /* PLL has not been allotted */

    if ( (ptr->mul < MUL_MIN) || (ptr->mul > MUL_MAX) || (ptr->div < DIV_MIN) || (ptr->div > DIV_MAX) )
        return ( PM_BAD_PLL_RATIO );

    pll->mul = ptr->mul;
    pll->div = ptr->div;

    n_counter = (WORD) (ptr->mul/15);
    a_counter = ptr->mul - n_counter * 15 ;
    if (a_counter < 3)
        {
        n_counter --;
        a_counter += 15;
        }

    pll->n_ctr_nib[0] = (n_counter & 0x000F);
    pll->n_ctr_nib[1] = (n_counter & 0x00F0) >> 4;
    pll->n_ctr_nib[2] = (n_counter & 0x0F00) >> 8;

    pll->a_ctr_nib[0] = (a_counter & 0x000F);
    pll->a_ctr_nib[1] = (a_counter & 0x00F0) >> 4;

    pll->ref_ctr_nib[0] = (ptr->div & 0x000F);
    pll->ref_ctr_nib[1] = (ptr->div & 0x00F0) >> 4;
    pll->ref_ctr_nib[2] = (ptr->div & 0x0F00) >> 8;

    set_pll_regs(pm, pll);

#ifdef  DEBUG_ON

    If_DBG_PM(PM_DBG_CLK_GEN)
        {
        pr (P_LOG,"          : n_counter = %04d, a_counter = %04d\n", 
                                                        n_counter, a_counter );
        pr (P_LOG,"          : n_ctr_nib   = 0x%04x, 0x%04x, 0x%04x\n",
                    pll->n_ctr_nib[0], pll->n_ctr_nib[1], pll->n_ctr_nib[2]);
        pr (P_LOG,"          : a_ctr_nib   = 0x%04x, 0x%04x\n",
                                        pll->a_ctr_nib[0], pll->a_ctr_nib[0]);
        pr (P_LOG,"          : ref_ctr_nib = 0x%04x, 0x%04x, 0x%04x\n",
                    pll->ref_ctr_nib[0], pll->ref_ctr_nib[1], pll->ref_ctr_nib[2]);
        }
#endif

    return (STS_OK);
    }

/*-h- LWORD pm_start_g ()
 *
 *   This function starts either pll or dds1 or dds2 or both dds's.
 */
LWORD pm_start_g ( VOID )
    {
    FAST PM_STRING             *pm         = cur_pm_ptr;
    FAST PM_IMAGE_STR       *pm_image   = &(cur_pm_data_ptr->shadow_ptr->cur_state.pm_image);
    FAST PM_PLL_START_STOP_CMD  *ptr;

    Announce_PM_OP("pm_start_g");

    ptr         = (CAST_OK PM_PLL_START_STOP_CMD *)pm_apk_ptr;
    pm_apk_ptr += sizeof( PM_PLL_START_STOP_CMD );

    switch (ptr->clock_type)
        {
        case  PM_PLL_DEV :
            if (!(PM_PLL_RES_BIT 
                    & cur_pm_data_ptr->shadow_ptr->allotted_resources.sw_s.clk_gen.s.cg_resources)
               )
                return (PM_NON_ALLOT_RES);  /* PLL has not been allotted */

            pm->start_pll          = 0;
            pm_image->pll.started  = YES;
            break;

        case  PM_DDS1_DEV :
            if (!(PM_DDS1_RES_BIT 
                    & cur_pm_data_ptr->shadow_ptr->allotted_resources.sw_s.clk_gen.s.cg_resources)
               )
                return (PM_NON_ALLOT_RES);  /* DDS1 has not been allotted */

            pm->start_dds1         = 0;
            pm_image->dds1.started = YES;
            break;

        case  PM_DDS2_DEV :
            if (!(PM_DDS2_RES_BIT 
                    & cur_pm_data_ptr->shadow_ptr->allotted_resources.sw_s.clk_gen.s.cg_resources)
               )
                return (PM_NON_ALLOT_RES);  /* DDS2 has not been allotted */

            pm->start_dds2         = 0;
            pm_image->dds2.started = YES;
            break;

        case  PM_DDS_DEV :
            if (!((PM_DDS1_RES_BIT | PM_DDS2_RES_BIT)
                    & cur_pm_data_ptr->shadow_ptr->allotted_resources.sw_s.clk_gen.s.cg_resources)
               )
                return (PM_NON_ALLOT_RES);  /* both DDSes have not been allotted */

            pm->start_dds1         = 0;
            pm->start_dds2         = 0;
            pm_image->dds1.started = YES;
            pm_image->dds2.started = YES;
            break;

        default:
            return (PM_BAD_START_STOP_DEV);
        }
    return (STS_OK);
    }

/*-h- LWORD pm_stop_g ()
 *
 *   This function stops either pll or dds1 or dds2 or both dds's.
 */
LWORD pm_stop_g ( VOID )
    {
    FAST PM_STRING             *pm         = cur_pm_ptr;
    FAST PM_IMAGE_STR       *pm_image   = &(cur_pm_data_ptr->shadow_ptr->cur_state.pm_image);
    FAST PM_PLL_START_STOP_CMD      *ptr;

    Announce_PM_OP("pm_stop_g");

    ptr         = (CAST_OK PM_PLL_START_STOP_CMD *)pm_apk_ptr;
    pm_apk_ptr += sizeof( PM_PLL_START_STOP_CMD );

    switch (ptr->clock_type)   
        {
        case  PM_PLL_DEV :
            if (!(PM_PLL_RES_BIT 
                    & cur_pm_data_ptr->shadow_ptr->allotted_resources.sw_s.clk_gen.s.cg_resources)
               )
                return (PM_NON_ALLOT_RES);  /* PLL has not been allotted */

            pm->stop_pll           = 0;
            pm_image->pll.started  = NO;
            break;

        case  PM_DDS1_DEV :
            if (!(PM_DDS1_RES_BIT 
                    & cur_pm_data_ptr->shadow_ptr->allotted_resources.sw_s.clk_gen.s.cg_resources)
               )
                return (PM_NON_ALLOT_RES);  /* DDS1 has not been allotted */

            pm->stop_dds1          = 0;
            pm_image->dds1.started = NO;
            break;

        case  PM_DDS2_DEV :
            if (!(PM_DDS2_RES_BIT 
                    & cur_pm_data_ptr->shadow_ptr->allotted_resources.sw_s.clk_gen.s.cg_resources)
               )
                return (PM_NON_ALLOT_RES);  /* DDS2 has not been allotted */

            pm->stop_dds2          = 0;
            pm_image->dds2.started = NO;
            break;

        case  PM_DDS_DEV :
            if (!((PM_DDS1_RES_BIT | PM_DDS2_RES_BIT)
                    & cur_pm_data_ptr->shadow_ptr->allotted_resources.sw_s.clk_gen.s.cg_resources)
               )
                return (PM_NON_ALLOT_RES);  /* both DDSes have not been allotted */

            pm->stop_dds1          = 0;
            pm->stop_dds2          = 0;
            pm_image->dds1.started = NO;
            pm_image->dds2.started = NO;
            break;

        default:
            return (PM_BAD_START_STOP_DEV);
        }
    return (STS_OK);
    }

/*-h- LWORD pm_en_out ()
 *
 *   This function enables output of either 20 mhz or master clock 
 *   or external source.
 */
LWORD pm_en_out ( VOID )
    {
    FAST PM_STRING             *pm         = cur_pm_ptr;
    FAST PM_IMAGE_STR       *pm_image   = &(cur_pm_data_ptr->shadow_ptr->cur_state.pm_image);
    FAST PM_PLL_EN_DIS_CMD  *ptr;

    Announce_PM_OP("pm_en_out");

    ptr         = (CAST_OK PM_PLL_EN_DIS_CMD *)pm_apk_ptr;
    pm_apk_ptr += sizeof( PM_PLL_EN_DIS_CMD );

    switch (ptr->clock_type)
        {
        case PM_MASTER_CLOCK :
            pm->r4.w_ext_ref_out = pm_image->w_ext_ref_out |= PM_MC_REF_OUT_EN;
            break;

        case PM_EXTERNAL :
            pm->r4.w_ext_ref_out = pm_image->w_ext_ref_out |= PM_AC_REF_OUT_EN;
            break;

        default:
            return (PM_BAD_EN_DIS_DEV);
        }
    If_DBG_PM(PM_DBG_CLK_GEN)
        {
        DEBUG_CODE( pr (P_LOG,"PM_en_out: W_MEAS_SEL    = 0x%04x\n", pm_image->w_meas_sel); )
        DEBUG_CODE( pr (P_LOG,"         : W_EXT_REF_OUT = 0x%04x\n", pm_image->w_ext_ref_out); )
        }
    return (STS_OK);
    }

/*-h- LWORD pm_dis_out ()
 *
 *   This function disables output of either 20 mhz or master clock 
 *   or external source.
 */
LWORD pm_dis_out ( VOID )
    {
    FAST PM_STRING             *pm         = cur_pm_ptr;
    FAST PM_IMAGE_STR       *pm_image   = &(cur_pm_data_ptr->shadow_ptr->cur_state.pm_image);
    FAST PM_PLL_EN_DIS_CMD  *ptr;

    Announce_PM_OP("pm_dis_out");

    ptr         = (CAST_OK PM_PLL_EN_DIS_CMD *)pm_apk_ptr;
    pm_apk_ptr += sizeof( PM_PLL_EN_DIS_CMD );

    switch (ptr->clock_type)
        {
        case PM_MASTER_CLOCK :
            pm->r4.w_ext_ref_out = pm_image->w_ext_ref_out &= ~PM_MC_REF_OUT_EN;
            break;

        case PM_EXTERNAL :
            pm->r4.w_ext_ref_out = pm_image->w_ext_ref_out &= ~PM_AC_REF_OUT_EN;
            break;

        default:
            return (PM_BAD_EN_DIS_DEV);
        }
    If_DBG_PM(PM_DBG_CLK_GEN)
        {
        DEBUG_CODE( pr (P_LOG,"PM_dis_out: W_EXT_REF_OUT = 0x%04x\n", pm_image->w_ext_ref_out); )
        }

    return (STS_OK);
    }

/*-h- EXTERNAL LWORD pm_meas ()
 *
 *   This function measures how many 10mhz pulses can be placed inside specified
 *   number of cycles for particular source (or frequency of this source).
 */
LWORD pm_meas ( VOID )
    {
    FAST PM_STRING                 *pm         = cur_pm_ptr;
    FAST PM_IMAGE_STR           *pm_image   = &(cur_pm_data_ptr->shadow_ptr->cur_state.pm_image);
    FAST CLK_GEN_MEAS_STORE     *meas_ptr   = &(cur_pm_data_ptr->shadow_ptr->clk_gen_meas);
    PM_PLL_MEAS_CMD        ptr;
    FAST PM_READBACK_DATA_TYPE  *answer_ptr =  (cur_pm_data_ptr->readback_ptr);
         WORD                    fgate_msw_data;
         WORD                    fgate_lsw_data;
         LWORD                   status = STS_OK;

    Announce_PM_OP("pm_meas");

    /*ptr         = ( PM_PLL_MEAS_CMD *)pm_apk_ptr;*/
    /*memcpy(&ptr, pm_apk_ptr, sizeof(PM_PLL_MEAS_CMD));*/
    /*pm_apk_ptr += sizeof( PM_PLL_MEAS_CMD );*/
    memcpy(&ptr.clock_type, pm_apk_ptr, sizeof(WORD));
    pm_apk_ptr += sizeof(WORD);
    memcpy(&ptr.line_no, pm_apk_ptr, sizeof(WORD));
    pm_apk_ptr += sizeof(WORD);
    memcpy(&ptr.fgate, pm_apk_ptr, sizeof(LWORD));
    pm_apk_ptr += sizeof(LWORD);
    memcpy(&ptr.result_type, pm_apk_ptr, sizeof(WORD));
    pm_apk_ptr += sizeof(WORD);
    memcpy(&ptr.timeout, pm_apk_ptr, sizeof(FLOAT));
    pm_apk_ptr += sizeof(FLOAT);

/***********************************************/
/* set MUX to select the signal to be measured */
/***********************************************/

    switch (ptr.clock_type)
        {
        case PM_INTERNAL :
            pm_image->w_ext_ref_out &= PMCLK_MEAS_DIS;
            pm->r4.w_ext_ref_out     = pm_image->w_ext_ref_out  |= MEAS_CLKS_EN;
            pm->r3.w_meas_sel        = pm_image->w_meas_sel     &= MEAS_INT_REF;
            break;

        case PM_EXTERNAL :
            pm_image->w_ext_ref_out &= PMCLK_MEAS_DIS;
            pm->r4.w_ext_ref_out     = pm_image->w_ext_ref_out  |= MEAS_CLKS_EN;
            pm_image->w_meas_sel    &= MEAS_INT_REF;
            pm->r3.w_meas_sel        = pm_image->w_meas_sel     |= MEAS_AC_REF;
            break;

        case PM_MASTER_CLOCK :
            pm_image->w_ext_ref_out &= PMCLK_MEAS_DIS;
            pm->r4.w_ext_ref_out     = pm_image->w_ext_ref_out  |= MEAS_CLKS_EN;
            pm_image->w_meas_sel    &= MEAS_INT_REF;
            pm->r3.w_meas_sel        = pm_image->w_meas_sel     |= MEAS_MC_REF;
            break;

        case PM_PLL_DEV :
            pm_image->w_ext_ref_out &= PMCLK_MEAS_DIS;
            pm->r4.w_ext_ref_out     = pm_image->w_ext_ref_out  |= MEAS_CLKS_EN;
            pm_image->w_meas_sel    &= MEAS_INT_REF;
            pm->r3.w_meas_sel        = pm_image->w_meas_sel     |= MEAS_PLL_SIG;
            break;

        case PM_DDS1_DEV :
            pm_image->w_ext_ref_out &= PMCLK_MEAS_DIS;
            pm->r4.w_ext_ref_out     = pm_image->w_ext_ref_out  |= MEAS_CLKS_EN;
            pm_image->w_meas_sel    &= MEAS_INT_REF;
            pm->r3.w_meas_sel        = pm_image->w_meas_sel     |= MEAS_DDS1_SIG;
            break;

        case PM_DDS2_DEV :
            pm_image->w_ext_ref_out &= PMCLK_MEAS_DIS;
            pm->r4.w_ext_ref_out     = pm_image->w_ext_ref_out  |= MEAS_CLKS_EN;
            pm_image->w_meas_sel    &= MEAS_INT_REF;
            pm->r3.w_meas_sel        = pm_image->w_meas_sel     |= MEAS_DDS2_SIG;
            break;

        case PM_PLL_REF_DEV :
            pm_image->w_ext_ref_out &= PMCLK_MEAS_DIS;
            pm_image->w_ext_ref_out |= MEAS_CLKS_EN;
            pm->r4.w_ext_ref_out     = pm_image->w_ext_ref_out  &= ~PM_20MHZ_OUT_DIS;
            pm_image->w_meas_sel    &= MEAS_INT_REF;
            pm->r3.w_meas_sel        = pm_image->w_meas_sel     |= MEAS_PM_PLL_REF;
            break;

        case PM_LINE_DEV :

        /*   Check for runtime error
         */
            if ((ptr.line_no < MIN_LINE_NO) || (ptr.line_no > MAX_LINE_NO))
                return (PM_PLL_BAD_LINE_NO);

            pm_image->w_ext_ref_out &= PMCLK_MEAS_DIS;
            pm->r4.w_ext_ref_out     = pm_image->w_ext_ref_out  |= PMCLK_MEAS_EN;
            pm_image->w_meas_sel    &= MEAS_PMCLKS;
            pm->r3.w_meas_sel        = pm_image->w_meas_sel     |= (0x0038 | (ptr.line_no-1));
            break;

        default:
            return (PM_BAD_MEAS_DEV);
        }
    If_DBG_PM(PM_DBG_CLK_GEN)
        {
        DEBUG_CODE( pr (P_LOG,"PM_meas: W_MEAS_SEL       = 0x%04x\n", pm_image->w_meas_sel); )
        DEBUG_CODE( pr (P_LOG,"       : W_EXT_REF_OUT    = 0x%04x\n", pm_image->w_ext_ref_out); )
        }

/* Set up the number of cycles(gate) 
 */
    meas_ptr->fgate = ptr.fgate;
    if (ptr.fgate < 65536)
        {
        fgate_msw_data = 0;
        fgate_lsw_data = (WORD)ptr.fgate;
        }
    else 
        {
        fgate_msw_data = (WORD)((ptr.fgate & 0xFFFF0000) >> 16);
        fgate_lsw_data = (WORD) (ptr.fgate & 0xFFFF);
        }

    pm->clear_cntrs         = pm_image->clear_cntrs      = 0;
    pm->r2.w_cntrs_mode     = pm_image->w_cntrs_mode     = SEL_LSW_FGATE | W_LSW_FGATE;
    pm->r1.cpu_clk_ld_cntrs = fgate_lsw_data;
    pm->r2.w_cntrs_mode     = pm_image->w_cntrs_mode     = SEL_MSW_FGATE | W_MSW_FGATE;
    pm->r1.cpu_clk_ld_cntrs = fgate_msw_data;

    If_DBG_PM(PM_DBG_CLK_GEN)
        {
        DEBUG_CODE( pr (P_LOG,"       : fgate (msw lsw) = 0x%04x 0x%04x\n", fgate_msw_data, fgate_lsw_data) ; )
        }

/************************/
/* make the measurement */
/************************/

/* Check for runtime error      (FLB: can be done in 'switch' below'!!!)
 */
    if ((ptr.result_type < PM_COUNT_INTO) || (ptr.result_type > PM_FREQ_INTO))
        return (PM_CLK_GEN_BAD_TYPE);

    pm->r2.w_cntrs_mode = pm_image->w_cntrs_mode = 0;
    pm->r2.w_cntrs_mode = pm_image->w_cntrs_mode = START_CNTRS_MEAS;

    if (ptr.result_type != PM_MEAS_NOWAIT)
        {
        if (ptr.timeout > 0.0)
            {
            status = await_ctr_done(ptr.timeout);
            }
        if (status == STS_OK)
            {
            status = read_ctr_meas (ptr.result_type);
            }
        else    /*  read_ctr_meas timed out, return zero, if there were an "into <bool>"
                                                             then if this does not return STS_OK set <bool> = true
                                                                  else set <bool> = false */
            {
            status = STS_OK;
            switch (ptr.result_type)
                {
                case PM_COUNT_INTO :
                    answer_ptr->size     = sizeof(LWORD);
                    meas_ptr->meas_count = answer_ptr->data.count = 0;
                    meas_ptr->meas_freq  = 0.0;
                    break;

                case PM_FREQ_INTO :
                    answer_ptr->size     = sizeof(DOUBLE);
                    meas_ptr->meas_freq  = answer_ptr->data.freq = 0.0;
                    meas_ptr->meas_count = 0;
                    break;

                default:
                    return (PM_CLK_GEN_BAD_TYPE);
                }
            }
        }
    return (status);
    }


/*-h- EXTERNAL LWORD wait_count ()
 *
 *   This function waits for the counter on the clock gen board to complete a 
 *   measurement which was started previously.
 */
LWORD wait_count ( VOID )
    {
    PM_PLL_WAIT_CMD    ptr;

    Announce_PM_OP("wait_count");

    /* ptr         = ( PM_PLL_WAIT_CMD *)pm_apk_ptr; */
    memcpy(&ptr, pm_apk_ptr, sizeof( PM_PLL_WAIT_CMD ));
    pm_apk_ptr += sizeof( PM_PLL_WAIT_CMD );

    await_ctr_done(ptr.timeout);  /*  if there were an "into <bool>"
                                       then if this does not return STS_OK set <bool> = true
                                            else set <bool> = false */
    return (STS_OK);
    }

/*-h- EXTERNAL LWORD read_count ()
 *
 *   This function reads the counter on the clock gen board 
 *   assuming it has completed a measurement which was started previously.
 */
LWORD read_count ( VOID )
    {
    FAST PM_PLL_READ_CMD        *ptr;

    Announce_PM_OP("read_count");

    ptr         = (CAST_OK PM_PLL_READ_CMD *)pm_apk_ptr;
    pm_apk_ptr += sizeof( PM_PLL_READ_CMD );

    return (read_ctr_meas (ptr->result_type));
    }

/**********************************************************************************/

#define CLK_GEN_NOV_EE_EN   0x80    /* Non volital eeprom enable  */
#define CLK_GEN_NOV_EE_DIS  0x00    /* Non volital eeprom disable */

/*-h- static VOID move_cg_eeprom_to_ram (pm)
 *
 *      FAST PM_STRING         *pm;
 * 
 */
static VOID move_cg_eeprom_to_ram 
    (
    PM_STRING         *pm
    )
    {
    FAST WORD   junk;

    pm->w_ee_adr_trim = CLK_GEN_NOV_EE_EN;
    junk = pm->ee_prom_trim;            /* just to strobe the read line */
    tc_ms_delay(1);                     /* delay 1 ms to allow burst read to complete */
    pm->w_ee_adr_trim = CLK_GEN_NOV_EE_DIS;
    }

/*-h- static BOOL cg_eeprom_checksum_ok(pm)
 *  
 *      FAST PM_STRING *pm;
 *  
 *  This routine calculates the checksum for the volital portion of the
 *  clock generator's eeprom and compares the result to the checksum stored
 *  there returning true if they match.
 *  
 *  The eeprom is 8 bits wide on the 16 bit TM bus with the high order 8 bits
 *  tied high.  Since the Cadence routine which computes and stores the checksum
 *  includes these bits in the sum, they are included here which makes the loop
 *  faster than masking each read.  The reads for the actual checksum must be 
 *  masked to ensure that the proper checksum results.
 */ 
static BOOL cg_eeprom_checksum_ok
    (
    PM_STRING *pm
    )
    {
    FAST WORD   i;
    FAST WORD   ccs;
    FAST WORD   acs;

        /* calculate checksum for the eeprom */
    for (ccs = 0, i = 0; i < 126; i++)
        {
        pm->w_ee_adr_trim = i;
        ccs += pm->ee_prom_trim;
        }
    ccs &= 0xFFFF;  /* delete high order bits Whitesmith's leaves there */

        /* get the actual checksum from the eeprom */
    pm->w_ee_adr_trim = 127;
    acs = pm->ee_prom_trim & 0xFF;
    pm->w_ee_adr_trim = 126;
    acs = (acs << 8) + (pm->ee_prom_trim & 0xFF);
    
    DEBUG_CODE( if (debug_pm) )
        {
        DEBUG_CODE( pr (P_LOG,"  PM: cg_checksum_ok; ccs = 0x%08x, acs = 0x%08x\n", ccs, acs); )
        }
    return (acs == ccs);    /* return TRUE iff they are equal */
    }

/*-h- VOID load_clk_gen_cal_data (pm)
 *  
 *      FAST PM_STRING         *pm;
 * 
 * This routine loads the clock generator's eeprom data from non-volital into
 * volital storage and checks the checksum.  If the checksum matches, the trim
 * data in the eeprom is used otherwise a default value is used.  The trim
 * value is then written into the hardware trim control register.
 */ 
VOID load_clk_gen_cal_data 
    (
    PM_STRING         *pm
    )
    {
    FAST WORD   dac_trim_val = 600; /* default value */
    
    move_cg_eeprom_to_ram(pm);
    if (cg_eeprom_checksum_ok(pm))
        {
        pm->w_ee_adr_trim = 1;              /* Point to MS-Byte of trim value */
        dac_trim_val = (pm->ee_prom_trim & 0xFF);

        pm->w_ee_adr_trim = 0;              /* Point to LS-Byte of trim value */
        dac_trim_val = (dac_trim_val << 8) + (pm->ee_prom_trim & 0xFF);
        }
    pm->xtal_trim_dac = dac_trim_val;

    DEBUG_CODE( if (debug_pm) )
        DEBUG_CODE( pr (P_LOG,"  PM: load_clk_gen_cal_data,   xtal_trim_dac = %d\n", dac_trim_val); )
    }

