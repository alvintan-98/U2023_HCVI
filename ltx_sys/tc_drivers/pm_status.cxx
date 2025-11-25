/*
 *   This source file is the property of LTX Corporation.
 *             Copyright 1985, LTX Corporation
 */
/*
 *  Revision History:
 *
 *  99-10-06    dlr     Added VXTRIG status display support. 
 *	99-05-19	aday	Cadence / Envision speedup project
 *  98-06-25    cheil   Added PM Combo support.
 *  06-07-15    rjn     SPR#8974: Added Clock_Gate_Act_Emul to get"running"
 *                           status in emulator from em_clk_sts.
 *  12-10-91    FLB     Changed to be ANSI compliant.
 *  09-27-90    AMM     Added macro calls to conditionaly compile debug code for final configuration
 *                          Added tc_dbg_macros.h to include list
 *  09-21-90    FLB     Changed access to data_space to handle changes made for
 *                          stored states.
 *                      Changed routine line_status to also store the PM line which
 *                          the DUT is listening to.
 *  06-28-90    FLB     Changed routine clock_status to support new definition 
 *                          STAT_PM_ALLOT_NO_HW.
 *  05-08-90    FLB     Made changes needed to support new status pages for event,
 *                          lines, and clocks.
 *                          This included including "include/pm_sts.h" so that the new
 *                          pm_status routine can complain about being sent an
 *                          unsupported TID.
 *  05-03-90    FLB     Made changes needed to use 'clock_bus' field as a CLK_BUS_TYPE
 *                          rather than an LWORD since the LWORD access method does
 *                          not work in the 68030 TC.
 *  04-02-90    FLB     Changed the config field for the event status from returning
 *                          the value of the config field, which has been deleted, to
 *                          returning the available_resources which is more descriptive.
 *                          The status page is currently ignoring this field so it can
 *                          be changed without causing problems.
 *  03-09-90    FLB     Added includes of head_util.h, pm_data.h and pm_macros.h 
 *                          since they are now needed.
 *                      Added use of new macro Announce_PM_OP to all top level opcode 
 *                          processing routines.
 *                      Deleted static globals
 *                          evt_stat_blk, *evt_stat_ptr, clk_stat_blk, *clk_stat_ptr,
 *                          g_status and *gate_stat   
 *                          since this information must now be contained in the
 *                          readback_data field of the PM_DATA_SPACE.
 *                      Changed all routines
 *                          to use the new globals cur_pm_ptr and cur_pm_data_ptr 
 *                          rather than the globals image_ptr, reg_ptr, gate_stat, 
 *                          pm_data, pm_listen, start_addr, load_addr, id
 *                          evt_stat_blk, *evt_stat_ptr, clk_stat_blk, *clk_stat_ptr,
 *                          g_status and *gate_stat   
 *                          which were deleted in support of multiple heads.
 *                      Changed interface to routine set_fr_per_stat to accept a
 *                          pointer to a DDS_VAL_TYPE since the data it needs is now
 *                          stored in one of these rather than in individual 
 *                          globals.
 *  01-23-90    FLB     Reworked the indentation of routine pm_status because I
 *                          was unable to determine which 'if' and 'else' were
 *                          paired since there were too many nested ones at the
 *                          same indentation.  Standard used is that which already
 *                          existed in the file.
 *  01-22-90    FLB     Changed all objects from to static, moved the
 *                          routine pm_status from first to last and changed all
 *                          other routines to static in order to properly
 *                          document their scope of usage.
 *                      Changed from including <ltx_std.h> to "include/ltx_std.h".
 *  ??-??-??    ???     Original code.
 */

#include <util/ltx_trans_path.h>
#include  <stdio.h>
#include "include/ltx_std.h"
#include "include/tc_dbg_macros.h"
#include "include/head_util.h"
#include "include/tc_tm_ss.h"
#include "include/pm_defs.h"
#include "include/pm_opcodes.h"
#include "include/pm_status_page.h"      
#include "include/pm_data.h"
#include "include/pm_macros.h"
#include "include/status.h"
#include "include/pm_sts.h"
#include "include/dut_mux.h"

#include "include/pm_global_data.ph"
#include "include/tc_setdbg.ph"
#include "include/pm_status.ph"
#include "include/tc_pr.h"
/*
** For unifying TC simulator and tester libraries
*/
extern BOOL using_sim;


static VOID set_fr_per_stat 
    (
    PM_DDS_STRUCT      *pdds,
    DDS_VAL_TYPE       *dds_val
    );
static LWORD event_status ( VOID );
static LWORD clock_status ( VOID );
static LWORD line_status ( VOID );
static LWORD clk_gen_status ( VOID );


/*-h- static VOID set_fr_per_stat (pdds, dds_val)
 *
 *      FAST PM_DDS_STRUCT      *pdds;
 *      FAST DDS_VAL_TYPE       *dds_val;
 *
 */
static VOID set_fr_per_stat 
    (
    PM_DDS_STRUCT      *pdds,
    DDS_VAL_TYPE       *dds_val
    )
    {
    switch (dds_val->data_type)
        {
        case DDS_FREQ:
            { 
            pdds->freq = (FLOAT) dds_val->data_val;
            if (pdds->freq == 0.0)
                pdds->period = 0.0;
            else
                pdds->period = (FLOAT)(1/dds_val->data_val);
            break;
            }
        case DDS_FREQ_TIMES:
            {  
            pdds->freq = (FLOAT)(dds_val->data_val * dds_val->times_over); 
            if (pdds->freq == 0.0)
                pdds->period = 0.0;
            else
                pdds->period = (FLOAT)(1/pdds->freq); 
            break;
            }
        case DDS_PERIOD:
            {  
            pdds->period = (FLOAT)(dds_val->data_val);
            if (pdds->period == 0.0) 
                pdds->freq = 0.0; 
            else
                pdds->freq = (FLOAT)(1/dds_val->data_val);
            break;
            }
        case DDS_PERIOD_OVER:
            { 
            pdds->period = (FLOAT)(dds_val->data_val / dds_val->times_over); 
            if (pdds->period == 0.0)
                pdds->freq = 0.0;
            else
                pdds->freq = (FLOAT)(1/pdds->period);
            break;
            } 
        }
    DEBUG_CODE( If_DBG_PM(PM_DBG_STATUS) )
        {
        DEBUG_CODE( pr (P_LOG,"val %10.10g, type %2d, t/o %2d, ph %1d, freq %8.8f, per %8.8f\n", dds_val->data_val, dds_val->data_type, dds_val->times_over, pdds->phase, pdds->freq, pdds->period); )
        }
    }

/*-h- static LWORD event_status();
 *
 *  This routine puts together the event status of the pacemaker
 *  in a format exceptable to the status page routine.
 */
static LWORD event_status ( VOID )
    {
    FAST PM_STRING             *pm          = cur_pm_ptr;
    FAST PM_IMAGE_STR       *pm_image    = &(cur_pm_data_ptr->shadow_ptr->cur_state.pm_image);
    FAST PM_EVENT_STAT      *evt_status; 
    FAST WORD                temp;                   
    /* FAST WORD                i;                  Not Used (ANSI Task Force) */
    /* FAST LWORD               ltemp;              Not Used (ANSI Task Force) */
    /*      WORD                start_pmline[8];    Not Used (ANSI Task Force) */
    /*      WORD                stop_pmline[8];     Not Used (ANSI Task Force) */
         GATE_STAT          *gate_stat   = &(cur_pm_data_ptr->shadow_ptr->cur_state.gate_status);

    evt_status    = &(cur_pm_data_ptr->readback_ptr->data.pm_event);
    cur_pm_data_ptr->readback_ptr->size = sizeof(PM_EVENT_STAT);
    
/* get event sequencer status information
 */   
    temp = pm->r_status;   
    evt_status->ev_seq_status 
            = ((temp & RUNNING) ? STAT_PM_EVT_SEQ_RUNNING : STAT_PM_EVT_SEQ_STOPPED);

    if (temp & EVENT_INT)
        evt_status->intr_status = STAT_PM_INTR_EVENT;
    else if (temp & STOP_INT)
        evt_status->intr_status = STAT_PM_INTR_STOP;
    else
        evt_status->intr_status = STAT_PM_INTR_NONE;  

    evt_status->tot_mem   = (cur_pm_data_ptr->timeline_mem_end 
                                - cur_pm_data_ptr->timeline_mem_start) + 1;
    evt_status->allot_mem = (cur_pm_data_ptr->shadow_ptr->last_addr 
                                - cur_pm_data_ptr->shadow_ptr->start_addr) + 1;
    evt_status->used_mem  = (cur_pm_data_ptr->shadow_ptr->load_addr 
                                - cur_pm_data_ptr->shadow_ptr->start_addr) + 1;
    
    return (STS_OK);
    }

#define In_Set(e,s)             (((s) & (1 << (e))) != 0)
#define Clock_Gate_Act_Stat(c)  ((pm->r_cal[0] & (1 << c)) ? STAT_PM_ACT_RUNNING : STAT_PM_ACT_STOPPED)
/* #if ! defined( SUN_TCOS ) */
#define Clock_Gate_Act_Emul(c)  ((em_clk_sts.running[i]) ? STAT_PM_ACT_RUNNING : STAT_PM_ACT_STOPPED)
/* #endif */

/*-h- static LWORD clock_status();
 *
 *  This routine puts together the clock status of the pacemaker
 *  in a format exceptable to the status page routine.
 */
static LWORD clock_status ( VOID )
    {
    FAST PM_STRING             *pm          = cur_pm_ptr;
    FAST PM_IMAGE_STR       *pm_image    = &(cur_pm_data_ptr->shadow_ptr->cur_state.pm_image);
    FAST PM_CLOCK_STAT      *clk_status; 
    FAST WORD                temp;                   
    FAST WORD                i; 
    FAST LWORD               ltemp;
    FAST LWORD               combo_src;
    FAST WORD                src;
         WORD                start_pmline[8];
         WORD                stop_pmline[8];  
         GATE_STAT          *gate_stat   = &(cur_pm_data_ptr->shadow_ptr->cur_state.gate_status);

    clk_status    = &(cur_pm_data_ptr->readback_ptr->data.pm_clocks);
    cur_pm_data_ptr->readback_ptr->size = sizeof(PM_CLOCK_STAT);
    
/* initialize clock numbers and allotment statuses
 */
    if ((cur_pm_data_ptr->hardware & PM_COUNTER_BOARD) ||
        (cur_pm_data_ptr->hardware & PM_COMBO_BOARD))
        clk_status->clk_cnt = PM_MAX_LINES;
    else
        clk_status->clk_cnt = PM_EVENT_LINES;
    
                /* get allotted clocks */
    temp = (WORD)(cur_pm_data_ptr->shadow_ptr->allotted_resources.sw_s.clocks.s.counters);
                /* get clocks available for sharing */
    ltemp = (LWORD)(
                (cur_pm_data_ptr->available_resources.sw_s.clocks.s.counters)
                & ~(cur_pm_data_ptr->unshared_shadow_data.
                                            unshared_resources.sw_s.clocks.s.counters)
                    );
    for (i = 0; i < 8; i++)
        {
        clk_status->clk_dat[i].clk_num = i + 1;
        if (In_Set(i, temp))
            {                   /* allotted */
            if (In_Set(i, (WORD)(cur_pm_data_ptr->shadow_ptr->unshared_resources.sw_s.clocks.s.counters)))
                {
                clk_status->clk_dat[i].allot_sts = STAT_PM_ALLOT_UNSHARED;
                }
            else
                {
                clk_status->clk_dat[i].allot_sts = STAT_PM_ALLOT_SHARED;
                }
            }
        else if (In_Set(i, ltemp))
            {                   /* not allotted but sharable */
            clk_status->clk_dat[i].allot_sts = STAT_PM_ALLOT_AVAIL;
            }
        else if (In_Set(i, (cur_pm_data_ptr->available_resources.sw_s.clocks.s.counters)))
            {                   /* not allotted and not sharable */
            clk_status->clk_dat[i].allot_sts = STAT_PM_ALLOT_UNAVAIL;
            }
        else
            {                   /* no hardware available */
            clk_status->clk_dat[i].allot_sts = STAT_PM_ALLOT_NO_HW;
            }
        }
/* Determine which clock is clocking each channel and on which edge
 */
    ltemp = pm_image->clock_bus.all;
    combo_src = pm_image->combo_src.all;
    temp  = pm_image->polarity;
    for ( i = 0; i < 8 ; i++,ltemp >>= 4, combo_src >>= 4, temp >>= 1)
        {
        if (combo_src & CLK_MUX_MASK)
            {
            src = (combo_src & CLK_MUX_MASK) << 4;
            switch (src)
                {
                case SRC1_CONN:
                    clk_status->clk_dat[i].source = STATUS_SRC1;
                    break;
                case SRC2_CONN:
                    clk_status->clk_dat[i].source = STATUS_SRC2;
                    break;
                case DUT_CONN:
                    clk_status->clk_dat[i].source = STATUS_DUT;
                    break;
                case INT_REF_CONN:
                    clk_status->clk_dat[i].source = STATUS_INT_REF;
                    break;
                case DBL_REF_CONN:
                    clk_status->clk_dat[i].source = STATUS_DBL_REF;
                    break;
                default:
                    clk_status->clk_dat[i].source = STATUS_UNKNOWN;
                    break;                    
                }
            }
        else
            clk_status->clk_dat[i].source = (WORD)(ltemp & CLK_MUX_MASK);
            
        clk_status->clk_dat[i].edge   =  temp & BIT_SET;
        }

/* Determine output state of clock lines.
 */
        /* For bidirectional lines */

    temp   = pm_image->enable_load >> 8;        /* A# */
    ltemp  = pm_image->disable.dis_output;      /* ENABLE_OUT#* */
    for (i = 0 ; i < 4; i++, temp >>= 1, ltemp >>= 1)
        {
        if (ltemp & BIT_SET)                            /* (ENABLE_OUT#* = 1)? */
            {
            clk_status->clk_dat[i].act_stat = STAT_PM_ACT_HIZ;
            }
        else if (pm_image->polarity & (1 << (8 + i)))   /* (FORCE#_LOW_E = 1)? */
            {
            if (temp & BIT_SET)                     /* (A# = 1)? */
                {
                clk_status->clk_dat[i].act_stat = STAT_PM_ACT_HI;
                }
            else
                {
                /* #if defined( SUN_TCOS ) */
                if( !using_sim )
                    clk_status->clk_dat[i].act_stat = Clock_Gate_Act_Stat(i);
                /* #else */
                else
                    clk_status->clk_dat[i].act_stat = Clock_Gate_Act_Emul(i);
                /* #endif */
                }
            }
        else                                            /* (FORCE#_LOW_E = 0) */
            {
            if (temp & BIT_SET)                     /* (A# = 1)? */
                {
                clk_status->clk_dat[i].act_stat = STAT_PM_ACT_UNDEF;
                }
            else
                {
                clk_status->clk_dat[i].act_stat = STAT_PM_ACT_LO;
                }
            }
        }
        /* For unidirectional lines */

    for (i = 4; i < 8; i++, ltemp >>= 1, temp >>= 1)
        {
        if (ltemp & BIT_SET)                            /* (ENABLE_OUT#* = 1)? */
            {
            if (temp & BIT_SET)                     /* (A# = 1)? */
                {
                clk_status->clk_dat[i].act_stat = STAT_PM_ACT_UNDEF;
                }
            else
                {
                clk_status->clk_dat[i].act_stat = STAT_PM_ACT_LO;
                }
            }
        else                                            /* (ENABLE_OUT#* = 0) */
            {
            if (temp & BIT_SET)                     /* (A# = 1)? */
                {
                clk_status->clk_dat[i].act_stat = STAT_PM_ACT_HI;
                }
            else
                {
                /* #if defined( SUN_TCOS ) */
                if( !using_sim )
                    clk_status->clk_dat[i].act_stat = Clock_Gate_Act_Stat(i);
                /* #else */
                else
                    clk_status->clk_dat[i].act_stat = Clock_Gate_Act_Emul(i);
                /* #endif */
                }
            }
        }

/* Determine which gate will gate each channel along with
 *  phase, original divide value and counter reading
 */
    for (temp = pm_image->gate_sel, i = 0; i < 8; i++, temp >>=3)
        {         
        if (i == 4)
            temp = pm_image->gate_sel1;  
        clk_status->clk_dat[i].gated_by  = ((temp + i) & GATE_MASK) + 1;
        clk_status->clk_dat[i].delay_val = pm_image->phase[i];

        if (pm_image->divide[i])
            clk_status->clk_dat[i].divide_val = pm_image->divide[i];
        else
            clk_status->clk_dat[i].divide_val = 1;

        clk_status->clk_dat[i].count_val = (~(pm->r_counter[i])) + 1;
        }

/* find out if gate start will be by clock line and report which one
 */  
    ltemp = (LWORD)pm_image->clk_start_sel;
    temp  = pm_image->pm_clk.ss.start;

    for (i = 0; i < 8; i++, temp >>= 1, ltemp >>= 3)
        {
        if (i == 4)
            ltemp = (LWORD)pm_image->clk_start_sel1;
        if (temp & BIT_SET)
            start_pmline[i] = (WORD)(ltemp & GATE_MASK) + 1;
        else
            start_pmline[i] = 0;
        }                
/* find out if gate stop will be by clock line and report which one
 */  

    ltemp = (LWORD)pm_image->clk_stop_sel;
    temp  = pm_image->pm_clk.ss.stop;

    for (i = 0; i < 8; i++, temp >>= 1, ltemp >>= 3)
        {
        if (i == 4)
            ltemp = (LWORD)pm_image->clk_stop_sel1;
        if (temp & BIT_SET)
            stop_pmline[i] = (WORD)(ltemp & GATE_MASK) + 1;
        else
            stop_pmline[i] = 0;
        }
/*  NOTE:
 * Starting/stopping by event had already been update in start/stop
 * by event routines.
 */       
/* do translation from gates to line
 */                                 
    for (i = 0; i < 8; i++)
        {
        temp = clk_status->clk_dat[i].gated_by - 1;                  
        if (start_pmline[temp])
            {
            clk_status->clk_dat[i].start.desc  = PM_CLK;
            clk_status->clk_dat[i].start.value = start_pmline[temp];
            }
        else if (gate_stat->start_evt[temp])
            {
            clk_status->clk_dat[i].start.desc  = PM_EVENT;
            clk_status->clk_dat[i].start.value = gate_stat->start_evt[temp];
            }
        else
            {
            clk_status->clk_dat[i].start.desc  = 0;
            clk_status->clk_dat[i].start.value = 0;         
            }           

        if (stop_pmline[temp])
            {
            clk_status->clk_dat[i].stop.desc   = PM_CLK;
            clk_status->clk_dat[i].stop.value  = stop_pmline[temp];
            }
        else if (gate_stat->stop_evt[temp])
            {
            clk_status->clk_dat[i].stop.desc   = PM_EVENT;
            clk_status->clk_dat[i].stop.value  = gate_stat->stop_evt[temp];
            }
        else
            {
            clk_status->clk_dat[i].stop.desc   = 0;
            clk_status->clk_dat[i].stop.value  = 0;         
            }
        }

    return (STS_OK);
    }

/*-h- static LWORD line_status();
 *
 *  This routine puts together the status of the pacemaker bidirectional lines
 *  in a format exceptable to the status page routine.
 */
static LWORD line_status ( VOID )
    {
    FAST PM_SHADOW_TYPE     *shadow_ptr  = (cur_pm_data_ptr->shadow_ptr);
    FAST PM_LINE_STAT       *line_status; 
    FAST WORD                temp;                   
    FAST WORD                i; 
    FAST WORD                d; 
    FAST LWORD               ltemp;

    line_status    = &(cur_pm_data_ptr->readback_ptr->data.pm_lines);
    cur_pm_data_ptr->readback_ptr->size = sizeof(PM_LINE_STAT);
    
/* initialize clock numbers and allotment statuses
 */

    if ((cur_pm_data_ptr->hardware & PM_COUNTER_BOARD) ||
        (cur_pm_data_ptr->hardware & PM_COMBO_BOARD))
       line_status->line_cnt = PM_MAX_BIDIR_LINES;
    else
        {
        /* #if defined( SUN_TCOS ) */
        if( !using_sim )
            line_status->line_cnt = 0;
        /* #else */
        else
            line_status->line_cnt = PM_MAX_BIDIR_LINES; /*Add pm bidir lines to status display for simulator*/
        /* #endif */
        }
	 
    if (PDM_SENSE_ENABLED(shadow_ptr->cur_state.dut_mux_shadow & ~VXTRIG_TO_PM_MASK))
        {
        line_status->dut_conn = PDM_SENSED_LINE(shadow_ptr->cur_state.dut_mux_shadow & ~VXTRIG_TO_PM_MASK);
        }
    else
        {
        line_status->dut_conn = 0;
        }
		
/*vxtrig stuff*/

   d = ((shadow_ptr->cur_state.dut_mux_shadow & VXTRIG_TO_PM_MASK)>>10);/*Determine vxtrig pm line */
   
	if (d==4)/*Get vxtrig line # out of shadow*/
		d=3;
	else if (d==8)
		d=4;
 
    if (d !=0)
        {
        line_status->vxtrig_conn = d;
        }
    else
        {
        line_status->vxtrig_conn = 0;
        }
/* End vxtrig stuff*/


                /* get allotted lines */
    temp = (WORD)(shadow_ptr->allotted_resources.sw_s.clocks.s.lines);
                /* get lines available for sharing */
    ltemp = (LWORD)(
                (cur_pm_data_ptr->available_resources.sw_s.clocks.s.lines)
                & ~(cur_pm_data_ptr->unshared_shadow_data.
                                            unshared_resources.sw_s.clocks.s.lines)
                    );
    for (i = 0; i < 4; i++)
        {
        line_status->line_dat[i].line_num = i + 1;
        if (In_Set(i, temp))
            {                   /* allotted */
            if (In_Set(i, (WORD)(shadow_ptr->unshared_resources.sw_s.clocks.s.counters)))
                {
                line_status->line_dat[i].allot_sts = STAT_PM_ALLOT_UNSHARED;
                }
            else
                {
                line_status->line_dat[i].allot_sts = STAT_PM_ALLOT_SHARED;
                }
            }
        else if (In_Set(i, ltemp))
            {                   /* not allotted but sharable */
            line_status->line_dat[i].allot_sts = STAT_PM_ALLOT_AVAIL;
            }
        else
            {                   /* not allotted and not sharable */
            line_status->line_dat[i].allot_sts = STAT_PM_ALLOT_UNAVAIL;
            }
        for (d = 0; d < MAX_BIDIR_CONNECTIONS; d++)
            {
            line_status->line_dat[i].driver[d].tmid       
                            = shadow_ptr->cur_state.bidir_clk_data[i].conns[d].driving_tm.sw_tm.id;      
            line_status->line_dat[i].driver[d].tm_sys     
                            = shadow_ptr->cur_state.bidir_clk_data[i].conns[d].tm_sys;    
            line_status->line_dat[i].driver[d].tm_sys_src 
                            = shadow_ptr->cur_state.bidir_clk_data[i].conns[d].tm_sys_src;
            }
        }

    return (STS_OK);
    }

	
/*-h- static LWORD clk_gen_status();
 *
 *  This routine puts together the clock generator status of the pacemaker
 *  in a format exceptable to the status page routine.
 */
static LWORD clk_gen_status ( VOID )
    {
    FAST PM_STRING             *pm          = cur_pm_ptr;
    FAST PM_IMAGE_STR       *pm_image    = &(cur_pm_data_ptr->shadow_ptr->cur_state.pm_image);
    FAST PM_CLK_GEN_STAT    *clk_status;
    /* FAST WORD                temp;   Not Used (ANSI Task Force) */                 
    /* FAST WORD                i;      Not Used (ANSI Task Force) */
    /* FAST LWORD               ltemp;  Not Used (ANSI Task Force) */

    clk_status    = &(cur_pm_data_ptr->readback_ptr->data.clk_gen);
    cur_pm_data_ptr->readback_ptr->size = sizeof(PM_CLK_GEN_STAT);


    if ((cur_pm_data_ptr->hardware & PM_CLK_GEN_BOARD))
        {
        clk_status->hw_present = TRUE;    
        clk_status->gen_ref      = (pm_image->w_meas_sel & (~MAIN_CLK_SEL_INT)) >> 8;
        clk_status->ext_ref_out  = (pm_image->w_ext_ref_out & PM_AC_REF_OUT_EN) >> 3;
        clk_status->mc_ref_out   = (pm_image->w_ext_ref_out & PM_MC_REF_OUT_EN) >> 2;
        clk_status->dds1.ref     
                = clk_status->dds2.ref 
                             = (pm_image->w_meas_sel & (~DDS_CLK_SEL_INT)) >> 6;
        clk_status->dds1.started = (pm->r5.r_cntrs_status & 0x0040) >> 6;  
        clk_status->dds2.started = (pm->r5.r_cntrs_status & 0x0020) >> 5;
        clk_status->dds1.phase   = (pm_image->dds1.nco_mode & NCO_COS_ON) >> 1;
        clk_status->dds2.phase   = (pm_image->dds2.nco_mode & NCO_COS_ON) >> 1; 

        DEBUG_CODE( If_DBG_PM(PM_DBG_STATUS) )
            {
            DEBUG_CODE( pr (P_LOG,"PM_status: DDS1 > "); )
            }
        set_fr_per_stat (&(clk_status->dds1), &(pm_image->dds1));
        DEBUG_CODE( If_DBG_PM(PM_DBG_STATUS) )
            {
            DEBUG_CODE( pr (P_LOG,"PM_status: DDS2 > "); )
            }
        set_fr_per_stat (&(clk_status->dds2), &(pm_image->dds2));

        if ((pm_image->w_meas_sel & PLL_CLK_SEL_PMLINE) == 0 ) 
            clk_status->pll.ref = STAT_PM_PLL_REF_CLK_GEN;
        else
            clk_status->pll.ref = ((pm_image->w_meas_sel & STAT_PM_PLL_PMCLKLINE) >> 10) + 1;

        clk_status->pll.started = (pm->r5.r_cntrs_status & 0x0080) >> 7; 
        clk_status->pll.mul     = pm_image->pll.mul;
        clk_status->pll.div     = pm_image->pll.div;

        if ((pm_image->w_meas_sel & STAT_PM_MEAS_SEL) <  STAT_PM_MEAS_SEL)
            clk_status->meas_source = (pm_image->w_meas_sel & STAT_PM_MEAS_SEL) >> 3;
        else
            clk_status->meas_source = (pm_image->w_meas_sel & (~MEAS_PMCLKS)) +7;

        clk_status->meas_cycles = cur_pm_data_ptr->shadow_ptr->clk_gen_meas.fgate;
        clk_status->meas_count  = cur_pm_data_ptr->shadow_ptr->clk_gen_meas.meas_count;
        clk_status->meas_freq   = cur_pm_data_ptr->shadow_ptr->clk_gen_meas.meas_freq;
        }
    else
        clk_status->hw_present = FALSE;
    

    return (STS_OK);
    }

/*-h- LWORD pm_status();
 *
 *  This routine puts together the status of the pacemaker
 *  in a format exceptable to the status page routine.
 */
LWORD pm_status ( VOID )
    {
    FAST PM_STATUS_CMD      *ptr;
    FAST LWORD               status = STS_OK;

    Announce_PM_OP("pm_status");

    ptr         = (CAST_OK PM_STATUS_CMD *)pm_apk_ptr;  
    pm_apk_ptr += sizeof( PM_STATUS_CMD );   

    switch (ptr->table_id) 
        {
        case TID_PM_EVENT_STAT:
            status = event_status();
            break;

        case TID_PM_CLOCK_STAT:
            status = clock_status();
            break;

        case TID_PM_LINE_STAT:
            status = line_status();
            break;

        case TID_PM_CLK_GEN_STAT:
            status = clk_gen_status();
            break;
			
        default:
            status = PM_BAD_APK;
            cur_pm_data_ptr->readback_ptr->size = 0;
            break;
        }
    return (status);
    } 

