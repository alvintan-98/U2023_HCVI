/*
** mclk_ops.c    -- Master Clock driver operations    
**
**   This source file is the property of LTX Corporation.
**             Copyright 1998, LTX Corporation
**
**
**  Revision History:
**
**  02-12-04     son       Alignment project: removed TCOS-related codes
**  02-04-19     phud      Fixed SET_SRC_AP pointer casts.
**  02-04-04     phud      Added CAST_OK to several pointer conversions.
**  00-12-06     ll        SPR LTXun14338 - The driver wasn't releasing all TC memory when stored
**                         state size was set to 0.
**  00-02-17     cheil     Removed change for the floating-point
**                         rounding problem. Now the TC is set to
**                         round towards neareast number.
**  99-11-12     cheil     Not restoring dp master clock state if we
**                         received a load system state request
**                         (LTXun07616).
**  99-06-15     cheil     Need to disable src2 clock before setting
**                         dividers that are multiple of 3 or 5. Also need
**                         to reinitialize src2 divider everytime
**                         frequency/period changes (even
**                         if divider value doesn't change)
**                         (LTXun04439).
**  99-05-19	 aday	   Cadence / Envision speedup project
**  99-02-26     cheil     dp_options was not stored/loaded when   
**                         processing stored states. That was causing
**                         problems if there was a DP on the system 
**                         (LTXun02702).
**  98-09-10     cheil     Fixed problem with floating-point rounding
**                         errors when converting period into frequency
**  98-08-12     cheil     Fixed problem where processing of "period"
**                         was corrupting action packet.
**  98-05-04     cheil     Created.
**
*/


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "include/ltx_std.h"
#include "include/status.h"
#include "include/global_opcodes.h"
#include "include/mclk_ops.ph"
#include "include/mclk_defs.h"
#include "include/mclk_structs.h"
#include "include/mclk_globals.ph"
#include "include/mclk_drvr.ph"
#include "include/mclk_sts.h"
#include "include/tc_sts.h"
#include "include/tc_mm.h"
#include "include/tc_tm_ss.ph"
#include "include/tc_resources.ph"
#include "include/dp_fcttab.h"
#include "include/dp_ap_const.h"
#include "include/tc_init.ph"
#include "include/sms_dist_ops.h"
#include "include/tc_main.ph"

static LWORD mclk_validate_set_source(SET_SRC_AP *set_src);
static VOID mclk_send_dp_msg(SET_SRC_AP *set_src);
static VOID mclk_send_sms_msg();
extern BOOL using_sim; //global flag


/*-h-   LWORD mclk_reset(WORD *ap, DEV_ENT *dev)
 *                                                                     
 *      WORD *ap      - MCLK_RESET action packet                       
 *      DEV_ENT *dev  - device associated with action packet           
 *
 *      This routine handles a reset action packet.
 *
 *      Action packet : [  MCLK_RESET   ]                              
 *                      [    Source     ] (word)                       
 */

LWORD mclk_reset(WORD *ap, DEV_ENT *dev)
    {

    WORD        sources_to_reset;
    SET_SRC_AP  default_setup;
    LWORD       status;

    /* #if ! defined( SUN_TCOS ) */
    if ( using_sim && mclk_sqa_mode_enabled)
        fprintf(mclk_reg_log, "-- reset request received\n");
    /* #endif */
    
    /* Obtain the sources that need to be reset from the action packet */
    sources_to_reset = *ap;

    /* Assume everything will be ok */
    status = STS_OK;

    /* Reset the hardware to its initial state */
    mclk_registers->reset = 1;
    /* #if ! defined( SUN_TCOS ) */
    if ( using_sim )
        mclk_dump_reg(&mclk_registers->reset,
                  sizeof(mclk_registers->reset));
    /* #endif */

    /* Build a SET_SRC action packet, filled with default values */
    default_setup.freq_period    = MCLK_DEFAULT_FREQ;
    default_setup.times_over     = MCLK_DEFAULT_TIMES_OVER;
    default_setup.pm_divider     = MCLK_DEFAULT_PM_DIV;
    default_setup.aws_divider    = MCLK_DEFAULT_AWS_DIV;
    default_setup.source_divider = MCLK_DEFAULT_SRC2_DIV;
    default_setup.dp_options     = NO;

    /* If source1 is to be reset... */
    if (sources_to_reset & MCLK_SRC1)
        {
        /* Fill in the details for source1 */
        default_setup.source  = MCLK_SRC1;
        default_setup.options = (MCLK_FREQ | MCLK_PM_DIV |
                                 MCLK_FORCE_CHANGE);
        /* and execute the set_source, just like if we've */
        /* received an set_src action packet with the     */
        /* default values                                 */
        status = mclk_set_source((WORD *) &default_setup, dev);
        }

    /* If necessary also reset source2 */
    if (sources_to_reset & MCLK_SRC2 && status == STS_OK)
        {
        /* Fill in details for source2 */
        default_setup.source  = MCLK_SRC2;
        default_setup.options = (MCLK_FREQ    | MCLK_PM_DIV |
                                 MCLK_AWS_DIV | MCLK_SRC2_DIV |
                                 MCLK_FORCE_CHANGE);
        /* Set source2 to the default values */
        status = mclk_set_source((WORD *) &default_setup, dev);
        }

    /* All done! */
    return (status);
    }

/*-h-   LWORD mclk_set_source(WORD *ap, DEV_ENT *dev)
 *                                                                     
 *      WORD *ap      - MCLK_SET_SRC action packet                       
 *      DEV_ENT *dev  - device associated with action packet           
 *
 *      This routine handles a set source action packet.
 *
 *      Action packet : [ MCLK_SET_SRC       ]                         
 *                      [ Options | Source   ] (word)                  
 *                      [ Frequency / Period ] (double)                
 *                      [ Times / Over       ] (lword)                 
 *                      [ pm divider         ] (word)                  
 *                      [ aws divider        ] (word)                  
 *                      [ source2 divider    ] (word)                  
 *                                                                     
 *                      Options : bit 0 -> 0 - period specified        
 *                                         1 - frequency specified     
 *                                         2 - pm divider specified    
 *                                         3 - aws divider pecified    
 *                                         4 - src2 divider specified  
 *
 */
 
LWORD mclk_set_source(WORD* ap, DEV_ENT *dev)
    {

    SET_SRC_AP     *set_src;
    SRC_DATA_SPACE *mclk_src;
    DOUBLE         actual_frequency;
    LWORD          status;
    BYTE           source;
    PTS_FREQ       bcd_frequency;
    WORD           pm_clk_pulse_width;
    WORD           pm_clk_divider;

    /* obtain the source number from the action packet */
    set_src = (SET_SRC_AP *) ap;  /* notes: SET_SRC_AP is misaligned */ 
    
    /* #if ! defined( SUN_TCOS ) */
    if ( using_sim && mclk_sqa_mode_enabled)
        {
        fprintf(mclk_reg_log, "-- set source request received\n");
        fprintf(mclk_reg_log, "--   options     : %x\n", set_src->options);
        fprintf(mclk_reg_log, "--   source      : %d\n", set_src->source);
        fprintf(mclk_reg_log, "--   freq/period : %g\n", set_src->freq_period);
        fprintf(mclk_reg_log, "--   times/over  : %ld\n",set_src->times_over);
        fprintf(mclk_reg_log, "--   pm divider  : %d\n", set_src->pm_divider);
        fprintf(mclk_reg_log, "--   aws divider : %d\n", set_src->aws_divider);
        fprintf(mclk_reg_log, "--   src divider : %d\n", set_src->source_divider);
        fprintf(mclk_reg_log, "--   dp options  : %x\n", set_src->dp_options);
        }            
    /* #endif */

    /* Validate the values specified in the action packet */
    status = mclk_validate_set_source(set_src);

    if (status != STS_OK)
        return(status);
     
    /* If we got here is because all values specified in the action */
    /* packet are valid. So let's configure the clock source now.   */
    for (source = MCLK_SRC1; source <= MCLK_SRC2; source = source << 1)
        {
        if (set_src->source & source)
            {
            /* set the source data space pointer based */
            /* on the specified source                 */
            switch (source)                
                {
                case MCLK_SRC1:            
                    mclk_src = mclk_data_space->src1;
                    break;

                case MCLK_SRC2:
                    mclk_src = mclk_data_space->src2;
                    break;
  
                default:            
                    return(MCLK_BAD_SRC);
                    break;
            }


            /* if frequency is specified in the action packet... */
            if (set_src->options & MCLK_FREQ || set_src->options & MCLK_PERIOD)
                {
                /* compute the actual frequency to be set at the PTS */
                if (set_src->options & MCLK_FREQ)
                    {
                    actual_frequency = set_src->freq_period * set_src->times_over;
                    }
                else
                    {
                    actual_frequency = (1./set_src->freq_period) * set_src->times_over;
                    }
                
                /* if the frequency is different from what we have there now */
                /* then we need to set the new value                         */
                if (actual_frequency != mclk_src->actual_frequency ||
                    set_src->options & MCLK_FORCE_CHANGE)
                    {
                    if (set_src->options & MCLK_FREQ)
                        {
                        mclk_src->user_frequency = set_src->freq_period;
                        }
                    else
                        {
                        mclk_src->user_frequency = 1./set_src->freq_period;
                        }
                    
                    mclk_src->actual_frequency = actual_frequency;
                    
                    mclk_convert_into_bcd(mclk_src->actual_frequency, &bcd_frequency);
                    
                    if (source == MCLK_SRC1)
                        {
                        mclk_registers->pts1_freq.mHz = bcd_frequency.mHz;
                        mclk_registers->pts1_freq.Hz  = bcd_frequency.Hz;
                        mclk_registers->pts1_freq.KHz = bcd_frequency.KHz;
                        mclk_registers->pts1_freq.MHz = bcd_frequency.MHz;
                        mclk_registers->pts1_freq.GHz = bcd_frequency.GHz;
                        /* #if ! defined( SUN_TCOS ) */
                        if( using_sim )
                            mclk_dump_reg(&mclk_registers->pts1_freq,
                                      sizeof(mclk_registers->pts1_freq));
                        /* #endif */
                        mclk_registers->pts1_latch_enable = 1;
                        /* #if ! defined( SUN_TCOS ) */
                        if( using_sim )
                            mclk_dump_reg(&mclk_registers->pts1_latch_enable,
                                      sizeof(mclk_registers->pts1_latch_enable));
                        /* #endif */
                        mclk_registers->pts1_latch_enable = 0;
                        /* #if ! defined( SUN_TCOS ) */
                        if( using_sim )
                            mclk_dump_reg(&mclk_registers->pts1_latch_enable,
                                      sizeof(mclk_registers->pts1_latch_enable));
                        /* #endif */
                        }
                    else if (source == MCLK_SRC2)
                        {
                        mclk_registers->pts2_freq.mHz = bcd_frequency.mHz;
                        mclk_registers->pts2_freq.Hz  = bcd_frequency.Hz;
                        mclk_registers->pts2_freq.KHz = bcd_frequency.KHz;
                        mclk_registers->pts2_freq.MHz = bcd_frequency.MHz;
                        mclk_registers->pts2_freq.GHz = bcd_frequency.GHz;
                        /* #if ! defined( SUN_TCOS ) */
                        if( using_sim )
                            mclk_dump_reg(&mclk_registers->pts2_freq,
                                      sizeof(mclk_registers->pts2_freq));
                        /* #endif */
                        mclk_registers->pts2_latch_enable = 1;
                        /* #if ! defined( SUN_TCOS ) */
                        if( using_sim )
                            mclk_dump_reg(&mclk_registers->pts2_latch_enable,
                                      sizeof(mclk_registers->pts2_latch_enable));
                        /* #endif */
                        mclk_registers->pts2_latch_enable = 0;
                        /* #if ! defined( SUN_TCOS ) */
                        if( using_sim )
                            mclk_dump_reg(&mclk_registers->pts2_latch_enable,
                                      sizeof(mclk_registers->pts2_latch_enable));                        
                        /* #endif */
                    mclk_registers->src2_scaler_enable = 1;
                    /* #if ! defined( SUN_TCOS ) */
                    if( using_sim )
                        mclk_dump_reg(&mclk_registers->src2_scaler_enable,
                                  sizeof(mclk_registers->src2_scaler_enable));
                    /* #endif */
                    mclk_registers->src2_divider_init = 1;
                    /* #if ! defined( SUN_TCOS ) */
                    if( using_sim )
                        mclk_dump_reg(&mclk_registers->src2_divider_init,
                                  sizeof(mclk_registers->src2_divider_init));
                    /* #endif */
                    mclk_registers->src2_scaler_enable = 0;
                    /* #if ! defined( SUN_TCOS ) */
                    if( using_sim )
                        mclk_dump_reg(&mclk_registers->src2_scaler_enable,
                                  sizeof(mclk_registers->src2_scaler_enable));
                    /* #endif */
                        }
                    }
                }

            /* if pm divider was specified ... */
            if (set_src->options & MCLK_PM_DIV)
                {
                /* Is it different than before ? */
                if (set_src->pm_divider != mclk_src->pm_divider ||
                    set_src->options & MCLK_FORCE_CHANGE)
                    {
                    mclk_src->pm_divider = set_src->pm_divider;

                    if (source == MCLK_SRC1)
                        {
                        pm_clk_pulse_width = (-mclk_src->pm_divider/2) & 0x00ff;
                        pm_clk_divider = (pm_clk_pulse_width <<8) | ((-mclk_src->pm_divider) & 0x00ff);
                        mclk_registers->pm_clk1 = pm_clk_divider;
                        /* #if ! defined( SUN_TCOS ) */
                        if( using_sim )
                            mclk_dump_reg(&mclk_registers->pm_clk1,
                                      sizeof(mclk_registers->pm_clk1));
                        /* #endif */
                        mclk_registers->pm_clk1_div_init    = 1;
                        /* #if ! defined( SUN_TCOS ) */
                        if( using_sim )
                            mclk_dump_reg(&mclk_registers->pm_clk1_div_init,
                                      sizeof(mclk_registers->pm_clk1_div_init));
                        /* #endif */
                        }
                    else if (source == MCLK_SRC2)
                        {
                        pm_clk_pulse_width = (-mclk_src->pm_divider/2) & 0x00ff;
                        pm_clk_divider = (pm_clk_pulse_width <<8) | ((-mclk_src->pm_divider) & 0x00ff);
                        mclk_registers->pm_clk2 = pm_clk_divider;
                        /* #if ! defined( SUN_TCOS ) */
                        if( using_sim )
                            mclk_dump_reg(&mclk_registers->pm_clk2,
                                      sizeof(mclk_registers->pm_clk2));
                        /* #endif */
                        mclk_registers->pm_clk2_div_init    = 1;
                        /* #if ! defined( SUN_TCOS ) */
                        if( using_sim )
                            mclk_dump_reg(&mclk_registers->pm_clk2_div_init,
                                      sizeof(mclk_registers->pm_clk2_div_init));
                        /* #endif */
                        }
                        
                    }
                }

            /* if aws divider was specified */
            if (set_src->options & MCLK_AWS_DIV)
                {
                /* Only change if new value is different from previous */
                if (set_src->aws_divider != mclk_src->aws_divider ||
                    set_src->options & MCLK_FORCE_CHANGE)
                    {                    
                    mclk_src->aws_divider = set_src->aws_divider;
                    switch (mclk_src->aws_divider)
                        {
                        case 1:
                            mclk_registers->aws_divider = AWS_DIVIDED_BY_1;
                            break;
                        case 2:
                            mclk_registers->aws_divider = AWS_DIVIDED_BY_2;
                            break;
                        case 4:
                            mclk_registers->aws_divider = AWS_DIVIDED_BY_4;
                            break;
                        case 8:
                            mclk_registers->aws_divider = AWS_DIVIDED_BY_8;
                            break;
                        case 16:
                            mclk_registers->aws_divider = AWS_DIVIDED_BY_16;
                            break;
                        case 32:
                            mclk_registers->aws_divider = AWS_DIVIDED_BY_32;
                            break;
                        }
                    /* #if ! defined( SUN_TCOS ) */
                    if( using_sim )
                        mclk_dump_reg(&mclk_registers->aws_divider,
                                  sizeof(mclk_registers->aws_divider));
                    /* #endif */
                    }
                }

            if (set_src->options & MCLK_SRC2_DIV)
                {
                /* Any difference here ? */
                if (set_src->source_divider != mclk_src->source_divider ||
                    set_src->options & MCLK_FORCE_CHANGE)
                    {                                    
                    mclk_registers->src2_scaler_enable = 1;
                    /* #if ! defined( SUN_TCOS ) */
                    if( using_sim )
                        mclk_dump_reg(&mclk_registers->src2_scaler_enable,
                                  sizeof(mclk_registers->src2_scaler_enable));
                    /* #endif */
                    mclk_src->source_divider = set_src->source_divider;
                    switch (mclk_src->source_divider)
                        {
                        case 1:
                            mclk_registers->src2_divider = SRC2_DIVIDED_BY_1;
                            break;
                        case 2:
                            mclk_registers->src2_divider = SRC2_DIVIDED_BY_2;
                            break;
                        case 3:
                            mclk_registers->src2_divider = SRC2_DIVIDED_BY_3;
                            break;
                        case 4:
                            mclk_registers->src2_divider = SRC2_DIVIDED_BY_4;
                            break;
                        case 5:
                            mclk_registers->src2_divider = SRC2_DIVIDED_BY_5;
                            break;
                        case 6:
                            mclk_registers->src2_divider = SRC2_DIVIDED_BY_6;
                            break;
                        case 8:
                            mclk_registers->src2_divider = SRC2_DIVIDED_BY_8;
                            break;
                        case 10:
                            mclk_registers->src2_divider = SRC2_DIVIDED_BY_10;
                            break;
                        case 12:
                            mclk_registers->src2_divider = SRC2_DIVIDED_BY_12;
                            break;
                        case 16:
                            mclk_registers->src2_divider = SRC2_DIVIDED_BY_16;
                            break;
                        case 20:
                            mclk_registers->src2_divider = SRC2_DIVIDED_BY_20;
                            break;
                        }

                    /* #if ! defined( SUN_TCOS ) */
                    if( using_sim )
                        mclk_dump_reg(&mclk_registers->src2_divider,
                                  sizeof(mclk_registers->src2_divider));
                    /* #endif */
                    mclk_registers->src2_divider_init = 1;

                    /* #if ! defined( SUN_TCOS ) */
                    if( using_sim )
                        mclk_dump_reg(&mclk_registers->src2_divider_init,
                                  sizeof(mclk_registers->src2_divider_init));
                    /* #endif */
                    mclk_registers->src2_scaler_enable = 0;
                    /* #if ! defined( SUN_TCOS ) */
                    if( using_sim )
                        mclk_dump_reg(&mclk_registers->src2_scaler_enable,
                                  sizeof(mclk_registers->src2_scaler_enable));
                    /* #endif */
                    }
                }

            if (!mclk_sys_state) 
                {
                if (set_src->dp_options)
                    mclk_src->dp_options = set_src->dp_options;
                
		mclk_send_dp_msg(set_src);
                }
            
            }        
        }

    /* Send information about new settings to the SMS */
    mclk_send_sms_msg();

    return (STS_OK);
    }



/*-h-   LWORD mclk_state_size(WORD *ap, DEV_ENT *dev)
 *                                                                     
 *      WORD *ap      - MCLK_STATE_SZ action packet                       
 *      DEV_ENT *dev  - device associated with action packet           
 *
 *      This routine handles a set state size action packet.
 *
 *      Action packet : [ MCLK_STATE_SZ ]                              
 *                      [ size          ] (word)                       
 *                                                                     
 *
 */
LWORD mclk_state_size(WORD *ap, DEV_ENT *dev)
    {

    MCLK_STATE   initial_state;
    WORD         state_size;
    LWORD        status;
    HEAD_ID_TYPE cur_head;

    /* #if ! defined( SUN_TCOS ) */
    if (using_sim && mclk_sqa_mode_enabled)
        fprintf(mclk_reg_log, "-- set state size request received\n");
    /* #endif */

    /* Obtain current head number */
    cur_head = mclk_data_space->cur_head;

    /* Obtain size of store states table from the action packet */
    state_size = *ap;

    /* Assume everything will be ok */
    status = STS_OK;

    /* Check if requested number of states is within the valid limit */
    if (state_size > MCLK_MAX_STATES)
        {
        /* Way too much */
        status = MCLK_BAD_STATE_SIZE;
        }
    else
        {
        /* Check if we had allocated the state table before */
        if (mclk_data_space->state_table)
            {
            /* Yes, we've been here before...             */
            /* So release the memory previously allocated */
            /* for the state table                        */
            tcfree(mclk_data_space->state_table);
            mclk_data_space->state_table = NULL;
            }

	if( state_size > 0 )
	    {
	    /* Try to allocate memory for the stored state table */
	    mclk_data_space->state_table =
		allot_tc_tm_ss_tbl(sizeof(MCLK_STATE), state_size);


	    /* Check if the memory request was successful */
	    if (mclk_data_space->state_table)
		{
		/* Yep! Plenty of memory. Now initialize all the states */
		/* with default values                                  */
		initial_state.src1_user_frequency   = MCLK_DEFAULT_FREQ;
		initial_state.src1_actual_frequency = MCLK_DEFAULT_FREQ;
		initial_state.src2_user_frequency   = MCLK_DEFAULT_FREQ;
		initial_state.src2_actual_frequency = MCLK_DEFAULT_FREQ;
		initial_state.src1_pm_divider       = MCLK_DEFAULT_PM_DIV;
		initial_state.src2_pm_divider       = MCLK_DEFAULT_PM_DIV;
		initial_state.aws_divider           = MCLK_DEFAULT_AWS_DIV;
		initial_state.src2_divider          = MCLK_DEFAULT_SRC2_DIV;
		initial_state.src1_dp_options       = NO;
		initial_state.src2_dp_options       = NO;
		init_tc_tm_ss_table(mclk_data_space->state_table, 
		                    &initial_state);
		}
	    else
		{
		/* Sorry. Not enough memory. Have a nice day. */
		status = TC_OUT_OF_MEMORY;
		}                
	    }
        }
    
    /* Finito */
    return (status);
    }

/*-h-   LWORD mclk_read_source(WORD *ap, DEV_ENT *dev)
 *                                                                     
 *      WORD *ap      - MCLK_READ_SRC action packet                       
 *      DEV_ENT *dev  - device associated with action packet           
 *
 *      This routine handles a read source action packet.
 *      It will also handle a TM_ALLOT_SS action packet.
 *
 *      Action packet : [ MCLK_READ_SRC      ]                         
 *                      [ Options | Source   ] (word)                  
 *                                                                     
 *                      Options : bit 0 - frequency requested          
 *                                    1 - period requested             
 *                                    2 - pm divider requested         
 *                                    3 - aws divider requested        
 *                                    4 - source2 requested            
 */

LWORD mclk_read_source(WORD *ap, DEV_ENT *dev)
    {

    READ_SRC_AP         *read_src;
    SRC_DATA_SPACE      *mclk_src;
    MCLK_READBACK_UNION *readback;

    /* #if ! defined( SUN_TCOS ) */
    if (using_sim && mclk_sqa_mode_enabled)
        fprintf(mclk_reg_log, "-- read source request received\n");
    /* #endif */

    /* Obtain source to be read from the action packet */
    read_src = (CAST_OK READ_SRC_AP *) ap;

    /* Obtain the appropriate data space for the selected source */
    switch (read_src->source)
        {
        case  MCLK_SRC1:            
            mclk_src = mclk_data_space->src1;
            break;

        case MCLK_SRC2:
            mclk_src = mclk_data_space->src2;
            break;

        default:            
           return(MCLK_BAD_SRC);
           break;
        }

    /* Obtain the address where to put the requested info */
    readback = &mclk_data_space->readback_data.data;

    /* Obtain the desired info and put it on the readback address */
    switch (read_src->options)
        {
        case MCLK_FREQ:
            mclk_data_space->readback_data.size = sizeof(DOUBLE);
            readback->frequency = mclk_src->actual_frequency;
            break;

        case MCLK_PERIOD:
            mclk_data_space->readback_data.size = sizeof(DOUBLE);
            readback->period = 1.0/mclk_src->actual_frequency;
            break;

        case MCLK_PM_DIV:
            mclk_data_space->readback_data.size = sizeof(WORD);
            readback->pm_divider = mclk_src->pm_divider;
            break;
            
        case MCLK_AWS_DIV:
            mclk_data_space->readback_data.size = sizeof(WORD);
            readback->aws_divider = mclk_src->aws_divider;
            break;

        case MCLK_SRC2_DIV:
            mclk_data_space->readback_data.size = sizeof(WORD);
            readback->source_divider = mclk_src->source_divider;
            break;

        default:
            return(MCLK_BAD_READ);
        }

    return(STS_OK);
    }

/*-h-   LWORD mclk_load_state(WORD *ap, DEV_ENT *dev)
 *                                                                     
 *      WORD *ap      - MCLK_LD_STATE action packet                       
 *      DEV_ENT *dev  - device associated with action packet           
 *
 *      This routine handles a MCLK_LD_STATE  action packet.
 *      It also handles a TM_RESTORE_STATE action packet.
 *
 *      Action packet : [ MCLK_LD_STATE ]              
 *                      [ state_number  ] (word)       
 *                      [ source        ] (word)       
 *
 */
LWORD mclk_load_state(WORD *ap, DEV_ENT *dev)
    {
    WORD        state_number;
    WORD        sources_to_load;
    MCLK_STATE  *state;
    LWORD       status;
    HEAD_ID_TYPE cur_head;
    SET_SRC_AP   load_state;

    /* #if ! defined( SUN_TCOS ) */
    if (using_sim && mclk_sqa_mode_enabled)
        fprintf(mclk_reg_log, "-- load state request received\n");
    /* #endif */

    status = STS_OK;

    /* Obtain current head number */
    cur_head = mclk_data_space->cur_head;
    
    /* Obtain the number of the state to be restored */
    state_number = *ap;
    ap++;

    /* Obtain the address of the desired state */
    state = (CAST_OK MCLK_STATE *) tc_tm_state(mclk_data_space->state_table,
                                       state_number, TM_MCLK);

    /* If we were able to get the state address */
    if (state)
        {
        /* Find out which sources are to be restored */
        sources_to_load = *ap;

        if (!sources_to_load)
            {
            /* If no sources are specified, that means that all sources */
            /* should be restored                                       */
            sources_to_load = MCLK_ALL_SRCS;
            }

        /* if source1 state is to be restored */
        if (sources_to_load & MCLK_SRC1)
            {
            /* Build a SET_SRC action packet, filled with the */
            /* stored state values                            */
            load_state.source      = MCLK_SRC1;
            load_state.options     = (MCLK_FREQ | MCLK_PM_DIV);
            load_state.freq_period = state->src1_user_frequency;
            if (state->src1_user_frequency != 0.0)
                {
                load_state.times_over = (LWORD) (state->src1_actual_frequency /
                                                 state->src1_user_frequency);
                }
            else
                load_state.times_over = 1;
            load_state.pm_divider     = state->src1_pm_divider;
            load_state.dp_options     = state->src1_dp_options;

            /* and execute the set_source, just like if we've */
            /* received an set_src action packet with the     */
            /* stored states values                           */
            status = mclk_set_source((WORD *) &load_state, dev);
            }

        /* if source2 state is to be restored */
        if (sources_to_load & MCLK_SRC2)
            {
            /* Build a SET_SRC action packet, filled with the */
            /* stored state values                            */
            load_state.source      = MCLK_SRC2;
            load_state.options     = (MCLK_FREQ | MCLK_PM_DIV |
                                      MCLK_AWS_DIV | MCLK_SRC2_DIV);
            load_state.freq_period = state->src2_user_frequency;
            if (state->src2_user_frequency != 0.0)
                {
                load_state.times_over = (LWORD) (state->src2_actual_frequency /
                                                 state->src2_user_frequency);
                }
            else
                {
                load_state.times_over  = 1;
                }            
            load_state.pm_divider     = state->src2_pm_divider;
            load_state.aws_divider    = state->aws_divider;
            load_state.source_divider = state->src2_divider;
            load_state.dp_options     = state->src2_dp_options;

            /* and execute the set_source, just like if we've */
            /* received an set_src action packet with the     */
            /* stored states values                           */
            status = mclk_set_source((WORD *) &load_state, dev);
            }
        }
    else
        /* bad state was requested */
        status = tc_glb_err; 
            
    return (status);
    }

/*-h-   LWORD mclk_store_state(WORD *ap, DEV_ENT *dev)
 *                                                                     
 *      WORD *ap      - MCLK_ST_STATE action packet                       
 *      DEV_ENT *dev  - device associated with action packet           
 *
 *      This routine handles a MCLK_ST_STATE  action packet.
 *      It also handles a TM_STORE_STATE action packet.
 *
 *      Action packet : [ MCLK_ST_STATE ]              
 *                      [ state_number  ] (word)       
 *                      [ source        ] (word)       
 *
 */
LWORD mclk_store_state(WORD *ap, DEV_ENT *dev)
    {
    WORD        state_number;
    WORD        sources_to_store;
    MCLK_STATE  *state;
    LWORD       status;
    HEAD_ID_TYPE cur_head;

    /* #if ! defined( SUN_TCOS ) */
    if (using_sim && mclk_sqa_mode_enabled)
        fprintf(mclk_reg_log, "-- store state request received\n");
    /* #endif */

    /* Obtain current head number */
    cur_head = mclk_data_space->cur_head;

    /* Assume everything will be ok */
    status = STS_OK;

    /* Obtain state number from action packet */
    state_number = *ap;
    ap++;
	
    /* If Stored states for mclk have not been allocated, but we are attempting to store a 
       system state, we now set MCLK states to MCLK_MAX_STATES size per SPR LTXun25474*/

    if (mclk_data_space->state_table == NULL)	 
        {  	   
        WORD    state_size = MCLK_MAX_STATES ;
        status = mclk_state_size(&state_size,  dev);
        }
 	   	
    /* Obtain pointer to desired state in the state table */
    state = (CAST_OK MCLK_STATE *) tc_tm_state(mclk_data_space->state_table,
                                       state_number, TM_MCLK);

    /* If we asked for a valid state... */
    if (state)
        {
        /* Find out which sources will be stored */
        sources_to_store = *ap;

        if (!sources_to_store)
            {
            /* If no sources were specified, that means that the state */
            /* of all sources should be stored                         */
            sources_to_store = MCLK_ALL_SRCS;
            }

        /* if source1 state is to be stored... */
        if (sources_to_store & MCLK_SRC1)
            {
            state->src1_user_frequency =
               mclk_data_space->src1->user_frequency;
            state->src1_actual_frequency =
               mclk_data_space->src1->actual_frequency;
            state->src1_pm_divider =
               mclk_data_space->src1->pm_divider;
            state->src1_dp_options =
               mclk_data_space->src1->dp_options;
            }

        /* if source2 state is to be stored... */
        if (sources_to_store & MCLK_SRC2)
            {
            state->src2_user_frequency =
               mclk_data_space->src2->user_frequency;
            state->src2_actual_frequency =
               mclk_data_space->src2->actual_frequency;
            state->src2_pm_divider =
               mclk_data_space->src2->pm_divider;
            state->aws_divider =
               mclk_data_space->src2->aws_divider;
            state->src2_divider =
               mclk_data_space->src2->source_divider;
            state->src2_dp_options =
               mclk_data_space->src2->dp_options;
            }
        }
    else
        status = tc_glb_err; 
            
    return (status);
    }

/*-h-   LWORD mclk_status(WORD *ap, DEV_ENT *dev)
 *                                                                     
 *      WORD *ap      - MCLK_STATUS action packet                       
 *      DEV_ENT *dev  - device associated with action packet           
 *
 *      This routine deals with status page requests.
 *
 */
LWORD mclk_status(WORD *ap, DEV_ENT *dev)
    {
    MCLK_STATE *status;
    
    mclk_data_space->readback_data.size = sizeof(MCLK_STATE);

    status = &mclk_data_space->readback_data.data.status;

    status->src1_user_frequency   =  mclk_data_space->src1->user_frequency;
    status->src1_actual_frequency =  mclk_data_space->src1->actual_frequency;
    status->src1_pm_divider       =  mclk_data_space->src1->pm_divider;
    status->src2_user_frequency   =  mclk_data_space->src2->user_frequency;
    status->src2_actual_frequency =  mclk_data_space->src2->actual_frequency;
    status->src2_pm_divider       =  mclk_data_space->src2->pm_divider;
    status->aws_divider           =  mclk_data_space->src2->aws_divider;
    status->src2_divider          =  mclk_data_space->src2->source_divider;

    return(STS_OK);
    }

LWORD mclk_set_head(WORD *ap, DEV_ENT *dev)
    {

    HEAD_ID_TYPE cur_head;
    HEAD_ID_TYPE new_head;

    SET_SRC_AP new_state;

    LWORD status;


    status = STS_OK;
    
    new_head = *((CAST_OK HEAD_ID_TYPE *) ap);

    /* #if ! defined( SUN_TCOS ) */
    if (using_sim && mclk_sqa_mode_enabled)
        fprintf(mclk_reg_log, "-- set head request received for head %d\n",
                               new_head);
    /* #endif */

    if (new_head == 1) //has to be 1
        {
        cur_head = mclk_data_space->cur_head;

        if (cur_head == new_head) //head has to match
            {
            mclk_data_space->previous_state.src1_user_frequency   =
                mclk_data_space->src1->user_frequency;
        
            mclk_data_space->previous_state.src1_actual_frequency =
                mclk_data_space->src1->actual_frequency;
        
            mclk_data_space->previous_state.src1_pm_divider       =
                mclk_data_space->src1->pm_divider;

            mclk_data_space->previous_state.src1_dp_options       =
                mclk_data_space->src1->dp_options;
        
            mclk_data_space->previous_state.src2_user_frequency   =
                mclk_data_space->src2->user_frequency;
        
            mclk_data_space->previous_state.src2_actual_frequency =
                mclk_data_space->src2->actual_frequency;
        
            mclk_data_space->previous_state.src2_pm_divider       =
                mclk_data_space->src2->pm_divider;
        
            mclk_data_space->previous_state.aws_divider           =
                mclk_data_space->src2->aws_divider;
        
            mclk_data_space->previous_state.src2_divider          =
                mclk_data_space->src2->source_divider;

            mclk_data_space->previous_state.src2_dp_options       =
                mclk_data_space->src2->dp_options;
            }
        
        mclk_data_space->cur_head = new_head;

        /* Fill in the details for source1 */
        new_state.source  = MCLK_SRC1;
        new_state.options = (MCLK_FREQ | MCLK_PM_DIV);
        new_state.freq_period    =
            mclk_data_space->previous_state.src1_user_frequency;
        if (mclk_data_space->previous_state.src1_user_frequency != 0.0)
            {
            new_state.times_over     = (LWORD)
                (mclk_data_space->previous_state.src1_actual_frequency /
                 mclk_data_space->previous_state.src1_user_frequency);
            }
        else
            new_state.times_over = 1;
        new_state.pm_divider     =
            mclk_data_space->previous_state.src1_pm_divider;
        new_state.dp_options     =
            mclk_data_space->previous_state.src1_dp_options;
            
        /* and execute the set_source, just like if we've */
        /* received an set_src action packet with the     */
        /* previous head state                            */
	status = mclk_set_source((WORD *) &new_state, dev);

        /* Fill in details for source2 */
        new_state.source  = MCLK_SRC2;
        new_state.options = (MCLK_FREQ    | MCLK_PM_DIV |
                             MCLK_AWS_DIV | MCLK_SRC2_DIV);
        new_state.freq_period    =
            mclk_data_space->previous_state.src2_user_frequency;
        if (mclk_data_space->previous_state.src2_user_frequency != 0.0)
            {
            new_state.times_over     = (LWORD)
                (mclk_data_space->previous_state.src2_actual_frequency /
                 mclk_data_space->previous_state.src2_user_frequency);
            }
        else
            new_state.times_over = 1;
            
        new_state.pm_divider     =
            mclk_data_space->previous_state.src2_pm_divider;
        new_state.aws_divider    =
            mclk_data_space->previous_state.aws_divider;
        new_state.source_divider =
            mclk_data_space->previous_state.src2_divider;
        new_state.dp_options     =
            mclk_data_space->previous_state.src2_dp_options;
            
        /* Set source2 to the previous head state */
	status = mclk_set_source((WORD *) &new_state, dev);         
        }
     
     return(status);
    }

/*-h-   LWORD mclk_sqa_mode(WORD *ap, DEV_ENT *dev)
 *                                                                     
 *      WORD *ap      - MCLK_SQA_MODE action packet                       
 *      DEV_ENT *dev  - device associated with action packet           
 *
 *      This routine deals with status page requests.
 *
 */
LWORD mclk_sqa_mode(WORD *ap, DEV_ENT *dev)
    {
    
    /* #if ! defined( SUN_TCOS ) */
    
    TEXT log_file_name[MAX_PNAME];
    if( !using_sim )
        return(STS_OK);

    mclk_sqa_mode_enabled  = *((WORD *) ap);

    if (mclk_sqa_mode_enabled)
        {
        if (!mclk_reg_log)
            {
            sprintf(log_file_name, "%s%s", tester_dir, "/log/mclk_registers.log");
            mclk_reg_log = fopen(log_file_name, "w");
            if (mclk_reg_log)
                {
                fprintf(mclk_reg_log, "-- mclk driver sqa mode enabled\n");
                fflush(mclk_reg_log);
                }
            else
                mclk_sqa_mode_enabled = FALSE;
            }
        }
    else
        {
        if (mclk_reg_log)
            {
            fprintf(mclk_reg_log, "-- mclk driver sqa mode disabled\n");
            fflush(mclk_reg_log);
            fclose(mclk_reg_log);
            mclk_reg_log = NULL;
            }
        }
    /* #endif */
    
    return(STS_OK);
    
    }

/*-h-   LWORD mclk_set_register(WORD *ap, DEV_ENT *dev)
 *                                                                     
 *      WORD *ap      - MCLK_SET_REGISTER action packet
 *      DEV_ENT *dev  - device associated with action packet           
 *
 *      This routine sets the value of a hardware register
 *
 */
LWORD mclk_set_register(WORD *ap, DEV_ENT *dev)
    {

    WORD register_number;
    WORD value;

    register_number =  *ap++;
    value = *ap;

    if (register_number > (sizeof(MCLK_REGISTERS)/sizeof(WORD)))
        return(MCLK_BAD_REGISTER);
        
    *((WORD *) mclk_registers + register_number) = value;    

    /* #if ! defined( SUN_TCOS ) */
    if (using_sim && mclk_sqa_mode_enabled)
        fprintf(mclk_reg_log, "-- Register %d set to %x\n", register_number, value);
    /* #endif */


    return(STS_OK);
    }

/*-h-   LWORD mclk_read_register(WORD *ap, DEV_ENT *dev)
 *                                                                     
 *      WORD *ap      - MCLK_READ_REGISTER action packet
 *      DEV_ENT *dev  - device associated with action packet           
 *
 *      This routine reads the value of a hardware register
 *
 */
LWORD mclk_read_register(WORD *ap, DEV_ENT *dev)
    {

    WORD register_number;
    MCLK_READBACK_UNION *readback;

    register_number = *ap;
     
    if (register_number > (sizeof(MCLK_REGISTERS)/sizeof(WORD)))
        return(MCLK_BAD_REGISTER);

    mclk_data_space->readback_data.size = sizeof(WORD);
    readback = &mclk_data_space->readback_data.data;
    readback->register_value = *((WORD *)mclk_registers + register_number);

    /* #if ! defined( SUN_TCOS ) */
    if (using_sim && mclk_sqa_mode_enabled)
        fprintf(mclk_reg_log, "-- Read register %d (value : %x)\n",
                register_number,
                *((WORD *)mclk_registers + register_number));
    /* #endif */

    return(STS_OK);

    }                
    
/*-h-   LWORD mclk_validate_set_source(SET_SRC_AP *set_src)
 *                                                                     
 *      SET_SRC_AP *set_src - pointer to the set source action packet     
 *
 *      This routine validates all fields in the set source action packet
 *
 */
static LWORD mclk_validate_set_source(SET_SRC_AP *set_src)
    {

    DOUBLE         actual_frequency;
    DOUBLE         actual_period;

    /* First validate all options that were specified */

    /* Do we want to check if frequency/period is within the allowable range? */
    if (!(set_src->options & MCLK_NO_LIMIT_TEST))
        {
        if (set_src->options & MCLK_FREQ)
             {
             /* compute the actual frequency to be set at the PTS */
             actual_frequency = set_src->freq_period * set_src->times_over;

             /* Check if the actual frequency is within the allowable range */
             if ((actual_frequency < MCLK_MIN_FREQ ||
                  actual_frequency > MCLK_MAX_FREQ) &&
                 actual_frequency != 0.0)
                 {
                 /* No, no, no... only within range. Fault! */
                 return(MCLK_FREQ_OUT_OF_RANGE);
                 }
             }
        else if (set_src->options & MCLK_PERIOD)
            {
            actual_period = set_src->freq_period / set_src->times_over;

            /* Check if the actual frequency is within the allowable range */
            if (actual_period > 1./MCLK_MIN_FREQ ||
                actual_period < 1./MCLK_MAX_FREQ)
                {
                /* No, no, no... only within range. Fault! */
                return(MCLK_FREQ_OUT_OF_RANGE);
                }
            }
        }

    if (set_src->options & MCLK_PM_DIV)
        {
        /* Check if PM divider is within valid range */
        if (set_src->pm_divider < MCLK_MIN_PM_DIV ||
            set_src->pm_divider > MCLK_MAX_PM_DIV)
            {
            return(MCLK_INVALID_PM_DIV);
            }
        }

    /* if the aws divider was specified */
    if (set_src->options & MCLK_AWS_DIV)
        {
        /* Check if the specified AWS divider value is valid */
        switch (set_src->aws_divider)
            {
            /* Is there a better way of doing that? */
            case 1:
            case 2:
            case 4:
            case 8:
            case 16:
            case 32:
                break;
                
            default:
                return(MCLK_INVALID_AWS_DIV);
            }
        }

    /* if the source2 divider was specified */
    if (set_src->options & MCLK_SRC2_DIV)
        {
        /* Check if the source2 divider value is valid */
        switch (set_src->source_divider)
            {
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 8:
            case 10:
            case 12:
            case 16:
            case 20:
                break;

            default:
                return(MCLK_INVALID_SRC2_DIV);
            }
        }

    return(STS_OK);
    }


/*-h-   VOID mclk_send_dp_msg(SET_SRC_AP *set_src)
 *                                                                     
 *      SET_SRC_AP *set_src - pointer to the set source action packet     
 *
 *      This routine sends a DP_MCLK_SET_AWS_DIV or DP_SET_CLK_FREQ
 *      action packet to the dp driver.
 *
 */
static VOID mclk_send_dp_msg(SET_SRC_AP *set_src)
    {
    DEV_ENT           *dp_dev;
    DP_SET_MCLK_AP     dp_set_ap;
    DP_SET_AWS_DIV_AP  dp_aws_ap;

    dp_dev = &(resources.restab[TM_DPC]);

    if (dp_dev->loaded)
        {
        if (set_src->options & MCLK_AWS_DIV)
            {
            dp_aws_ap.size        = sizeof(DP_SET_AWS_DIV_AP)/sizeof(WORD);
            dp_aws_ap.opcode      = DP_MCLK_SET_AWS_DIV;
            dp_aws_ap.aws_divider = set_src->aws_divider;
            dp_aws_ap.end         = TM_EOAP;
            
            (*(dp_dev->apdisp))( (WORD *) &dp_aws_ap, dp_dev);
            }
        
        if ( (set_src->options & MCLK_FREQ || set_src->options & MCLK_PERIOD) &&
              set_src->freq_period != 0.0)
            {
            if ( (set_src->dp_options & (DP_CLK_EXTERNAL_SRC2 | DP_CLK_HS_SOURCE2 |
                                            DP_CLK_VMS320_SCALER ) ) ||
                 (set_src->options & MCLK_SRC2_DIV) )
                {
                dp_set_ap.size = sizeof(DP_SET_MCLK_AP)/sizeof(WORD);
                dp_set_ap.set_clk.dp_divider = set_src->source_divider;
                }
            else
                {
                dp_set_ap.size = (sizeof(DP_SET_MCLK_AP)-sizeof(WORD))/sizeof(WORD);
                dp_set_ap.set_clk.dp_divider = TM_EOAP;
                }

            dp_set_ap.opcode = DP_SET_CLK_FREQ;

            dp_set_ap.set_clk.src_list = set_src->dp_options;

            switch (set_src->source)
                {
                case MCLK_SRC1:
                    dp_set_ap.set_clk.src_list |= DP_CLK_SOURCE1;
                    break;
                case MCLK_SRC2:
                    dp_set_ap.set_clk.src_list |= DP_CLK_SOURCE2;
                    break;
                case (MCLK_SRC1 | MCLK_SRC2):
                    dp_set_ap.set_clk.src_list |= DP_CLK_BOTH_SOURCES;
                    break;
                }
    
            if (set_src->options & MCLK_FREQ)
                dp_set_ap.set_clk.rate_option = DP_CLK_FREQ_OPTION;
            else if (set_src->options & MCLK_PERIOD)
                dp_set_ap.set_clk.rate_option = DP_CLK_PERIOD_OPTION;


            dp_set_ap.set_clk.rate  = set_src->freq_period;
    
            dp_set_ap.set_clk.scale = set_src->times_over;

            dp_set_ap.end = TM_EOAP;

            (*(dp_dev->apdisp))( (WORD *) &dp_set_ap, dp_dev);
            }
        }
    }


/*-h-   VOID mclk_send_sms_msg()
 *                                                                     
 *      This routine sends a SMS_DIST_CLK_INFO 
 *      action packet to the sms distribution  driver.
 *
 */
static VOID mclk_send_sms_msg()
    {
    DEV_ENT           *sms_dev;
    SMS_CLOCK_INFO_AP  sms_clk_info;

    sms_dev = &(resources.restab[TM_SMS_DIST]);

    if (sms_dev->loaded)
        {
        sms_clk_info.size      = sizeof(SMS_CLOCK_INFO_AP)/sizeof(WORD);
        sms_clk_info.opcode    = SMS_DIST_CLK_INFO;
        sms_clk_info.src1_freq = mclk_data_space->src1->actual_frequency;
        sms_clk_info.src2_freq = mclk_data_space->src2->actual_frequency;
        sms_clk_info.pm_div1   = mclk_data_space->src1->pm_divider;
        sms_clk_info.pm_div2   = mclk_data_space->src2->pm_divider;
        sms_clk_info.aws_div   = mclk_data_space->src2->aws_divider;
        sms_clk_info.src2_div  = mclk_data_space->src2->source_divider;
        sms_clk_info.end       = TM_EOAP;
        
        (*(sms_dev->apdisp))( (WORD *) &sms_clk_info, sms_dev);
        }
     }
