
/*
 * pm_ops.c    -- PaceMaker driver opcodes
 *
 *
 *   This source file is the property of LTX Corporation.
 *             Copyright 1986-1994, LTX Corporation
 *
 *  Revision History:
 *
 *  02-12-04    son     Alignment project: removed TCOS-related codes
 *  00-11-30    dlr     Modified pm_reset() for SPR LTXun14506
 *  99-06-14    jlogan  Added pm_sqa_mode () for use by sqa . Opens or closes a lofile
 *                         based on action packet.
 *  99-02-15    cheil   Modified pm_reset to reset all eight pm lines regardless of
 *                      PM configuration (i.e., even when only PM event is present)
 *  98-08-19    cheil   Removed test in connect_lines that checked for clk lines
 *                      not present
 *  98-08-10    cheil   Added routines pm_set_register and pm_read_register.
 *  98-03-25    cheil   Adding routine pm_hw_configto handle TM_CONFIGURATION
 *                      action packet. Modified connect_lines to support new options
 *                      for PM Combo board.
 *  96-07-15    rjn     SPR#8974: Added code in several spots to capture states
 *                          of lines and gates to allow determining running
 *                          status in simulator
 *  06-28-94    bkd     Removed annoying nested comment from pm_reset().
 *  12-10-91    HCM     Moved pm_x_cookie & pm_reset from pm_drvr.c and mad them .
 *  12-10-91    FLB     Changed to be ANSI compliant.
 *  12-09-91    FLB     Moved routine pm_set_debug to here from pm_drvr.c because it is
 *                          an opcode processing routine private to the PM driver which
 *                          must be exported to the dispatch table.
 *  10-02-90    FLB     Added debug output to preload_gate_pipeline.
 *                      Added include of tc_dbg_macros.h so that the DEBUG switch would
 *                          be properly defined.
 *  09-21-90    FLB     Changed access to data_space to handle changes made for
 *                          stored states.
 *                      Moved pm_allot_ss to pm_ss_ops.c where is belongs.
 *  08-31-90    FLB     Added routine pm_allot_ss to gobble state count from action
 *                          packet to prevent it from confusing the dispatcher.
 *  06-22-90    FLB     Altered routine set_gate_start_stop to clear all events which
 *                          are currently setup to start/stop the indicated lines.
 *  06-08-90    FLB     Altered routines set_gate_start_stop, cmp_star, stop_clocks,
 *                          gate_setup, preload_gate_pipeline and connect_lines to 
 *                          handle new fields tp_clk_starts and preload_pipes.
 *                      Changed routine preload_gate_pipeline from static to 
 *                          so that it can be called from load_clk_state.
 *                      Changed routine cmp_star from static to 
 *                          so that it can be called from reload_pm_state.
 *  05-07-90    FLB     Changed routine disable_bidirs to check against 'allotted lines'
 *                          rather than clocks since the user does not wants the clocks.
 *                      Changed routines enable_bidirs and disable_bidirs to return the
 *                          status returned by enable_pm_bidir and disable_pm_bidir
 *                          so that the status page, crate controllers and line states
 *                          would be maintained correctly.
 *  05-03-90    FLB     Made changes needed to use 'clock_bus' field as a CLK_BUS_TYPE
 *                          rather than an LWORD since the LWORD access method does
 *                          not work in the 68030 TC.
 *  04-18-90    FLB     Added routines pm_clk_read and pm_iclk_read to support new
 *                          opcodes.
 *  04-02-90    FLB     Changed from using the 'config' field to depending upon
 *                          the resources sets and/or the macro CTR_BD_Resources_Avail.
 *  03-19-90    FLB     Changed routine connect_lines to check clock line numbers
 *                          using '>  PMLINE_6' or '>  PMLINE_8' rather than
 *                          using '>= PMLINE_7' or '>= PLL_CONN' so that it would be
 *                          using the same constants as those used by routine
 *                          set_gate_start_stop.  This will allow unification of the
 *                          checking logic when the driver initialization becomes smart
 *                          enough to setup this 'max' value.
 *  03-06-90    FLB     Moved routines pm_i_set, pm_i_disable, pm_i_enable,
 *                          pm_i_connect, pm_il_start, pm_ig_start and pm_iclk_stop
 *                          from pm_i_drvr to here since they share a great deal of
 *                          common code, they can now share it through static routines.
 *                      Created static routine set_lines to contain the logic
 *                          common to routines pm_set and pm_i_set 
 *                          and changed them to use it.
 *                      Created static routine disable_bidirs to contain the logic
 *                          common to routines pm_disable and pm_i_disable
 *                          and changed them to use it.
 *                      Created static routine enable_bidirs to contain the logic
 *                          common to routines pm_enable and pm_i_enable
 *                          and changed them to use it.
 *                      Created static routine connect_lines to contain the logic
 *                          common to routines pm_connect and pm_i_connect
 *                          and changed them to use it.
 *                      Created static routines set_gate_start_stop and 
 *                          preload_gate_pipeline to contain the logic
 *                          common to routines pm_l_start, pm_il_start, pm_g_start and 
 *                          pm_ig_start and changed them to use them.
 *                      Created static routine line_gating_ok to contain the logic
 *                          common to routines pm_l_start and pm_il_start which is
 *                          not common to set_gate_start_stop and 
 *                          preload_gate_pipeline and changed them to use it.
 *                      Created static routine stop_clk to contain the logic
 *                          common to routines pm_clk_stop and pm_iclk_stop
 *                          and changed them to use it.
 *  03-01-90    FLB     Changed all routines
 *                          to use the new globals cur_pm_ptr and cur_pm_data_ptr 
 *                          rather than the globals image_ptr, reg_ptr, gate_stat, 
 *                          pm_data, pm_listen, start_addr, load_addr and id
 *                          which were deleted in support of multiple heads.
 *                      Added use of new definitions ALL_BDS, EVENT_BD and COUNTER_BD
 *                          where appropriate to clarify the code.
 *  01-31-90    FLB     Originated file by moving routines pm_nop, pm_illop, 
 *                          gate_setup, clk_star, clk_stop, cmp_star,
 *                          pm_set, pm_disable, pm_enable, pm_connect, 
 *                          pm_l_start, pm_g_start and pm_clk_stop
 *                          from pm_drvr.c.  There was no revision history in pm_drvr.c
 *                          so that none needed to be copied here to go along with the move.
 *                      Changed routines gate_setup, clk_star, clk_stop and cmp_star
 *                          from to static since they are support routines
 *                          for the opcode processors.
 *                      Added use of new macro Announce_PM_OP to all top level opcode 
 *                          processing routines.
 *                      Added use of new macro Announce_PM_Cookie to the pm_x_cookie
 *                          routine.
 *                      Changed from using debug_msg to using the new flag debug_pm
 *                          where appropriate.
 *                      Changed from using Whitesmith's routine putfmt to using
 *                          standard routine printf to facilitate changing to new
 *                          compiler in the future.
 */

#include <util/ltx_trans_path.h>
#include  <stdio.h>
#include "include/ltx_std.h"
#include "include/head_util.h"
#include "include/tc_gbl.h"
#include "include/tc_tm_ss.h"
#include "include/tc_dbg_macros.h"
#include "include/pm_defs.h"      
#include "include/pm_opcodes.h"
#include "include/global_opcodes.h"
#include "include/status.h"
#include "include/pm_sts.h"
#include "include/pm_status_page.h"
#include "include/pm_data.h"
#include "include/pm_macros.h"
#include "include/tm_types.h"
#include "include/rrt.h"
#include "include/dut_mux.h"
#include "include/ev_ram_lib.ph"
#include "include/pm_bidir.ph"  
#include "include/pm_clk_gen.ph"
#include "include/pm_drvr.ph"
#include "include/pm_global_data.ph"
#include "include/tc_crate_data.ph"
#include "include/pwrup_types.h"
#include "include/ltx_std.h"
#include "include/head_util.h"
#include "include/cctm_conv.h"
#include "include/tc_setdbg.ph"
#include "include/pm_ops.ph"
#include "include/tc_pr.h"

#define ALL_BITS                (~0)
#define PM_REGISTER_LOGFILE "/tmp/pm_registers.dat"

static LWORD gate_setup(WORD gate, WORD lines);
static LWORD clk_star(WORD gate_bit, WORD pm_line);
static LWORD clk_stop(WORD gate_bit, WORD pm_line);
static LWORD set_lines(WORD lines, WORD state);
static LWORD disable_bidirs(WORD lines);
static LWORD enable_bidirs(WORD lines);
static LWORD connect_lines(WORD lines, WORD from, WORD frm_nbr, WORD edge, WORD delay_val, WORD div_val);
static BOOL line_gating_ok(WORD lines);
static LWORD set_gate_start_stop(WORD lines, WORD start_from, WORD start_num, WORD stop_from, WORD stop_num);
static LWORD stop_clocks(WORD lines);
static WORD clock_contents(WORD clk_id);
/*
** For unifying TC simulator and tester libraries
*/
extern BOOL using_sim;


/*-h- LWORD pm_nop()
 * 
 * This module is called for functions not implemeneted in the pacemaker
 * but are part of the global functions
 */                                    
LWORD pm_nop (VOID)
    {
    static WORD eop = {1};
    
    Announce_PM_OP("--- pm_nop ---");

/* Adjust AP pointer to point to end of packet opcode
 */
    pm_apk_ptr = (BYTE *)&eop; 

    return (STS_OK);
    }
                     

/*-h- LWORD pm_illop()
 * 
 * This module is called for functions not implemeneted in the pacemaker
 * but are part of the pacemaker functions
 */                                    
LWORD pm_illop (VOID)
    {
    Announce_PM_OP("<<< pm_illop >>>");
    return (PM_BAD_OPCODE);
    }                  


/********************************** Support routines *********************************/


/*-h- static LWORD gate_setup (gate, lines)
 *       WORD gate;  -- gate to be setup; 
 *       WORD lines; -- lines to be gated;
 *
 * This function sets up the gating mechanism  
 */
static LWORD gate_setup(WORD gate, WORD lines)
    {
    FAST PM_STRING        *pm          = cur_pm_ptr;
    FAST PM_IMAGE_STR  *pm_image    = &(cur_pm_data_ptr->shadow_ptr->cur_state.pm_image);
    FAST WORD          *gate_select;
    FAST WORD           counter_no;  
    FAST WORD           start_bit;
    FAST WORD           temp; 
         WORD           gate_no;
         WORD           gate_bit;
   
    gate--;
    gate_bit = 1 << gate;
   
/*   Check for runtime error (assumes lines have already been checked)
 */
    if (!(gate_bit & (cur_pm_data_ptr->shadow_ptr->allotted_resources.sw_s.clocks.s.counters)) )
       return (PM_BAD_GATE_NUM);

/* Clear indicators of how clocks were started and pipes were loaded.
 */
    pm_image->tp_clk_starts &= (~lines);
    pm_image->preload_pipes &= (~lines);

/* Disable output on counters while setting up gates
 */
    pm_image->disable.dis.gate &= (~lines);
    pm->disable.dis_output      
        = pm_image->disable.dis_output 
                               |= lines; 
    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->disable, sizeof(pm->disable),"disable");
    /* #endif */
    
/* Force stop gating to guarantee it has not been started
 */       
    pm_image->force.ss.stop |= gate_bit;
    pm->force.stop_start     
        = pm_image->force.stop_start
                            |= gate_bit; 



    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->force, sizeof(pm->force),"force");
    /* #endif */


    
/*   Strobe a stop on gate to be triggered
 *      (added protection)
 */
    pm->comp.stop_start = gate_bit << 8;



    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->comp, sizeof(pm->comp),"comp");
    /* #endif */

/*    Disable force stop placed on gates above
 */  
    pm_image->force.ss.stop &= (~gate_bit);
    pm->force.stop_start     = pm_image->force.stop_start;



    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->force, sizeof(pm->force),"force");
    /* #endif */

/*  Set up gate select word
 */
    gate_select = &pm_image->gate_sel;  
    for (counter_no = 0, start_bit = 0, temp = lines;
         temp; temp >>= 1, start_bit += 3, counter_no++)
        {                                                 
        if (counter_no == 4)
            {
            start_bit = 0;
            gate_select++;
            }
        if (temp & BIT_SET)                         
            {                
            *gate_select &= (~(GATE_MASK << start_bit));
             gate_no      = (gate - counter_no) & GATE_MASK;
            *gate_select |= (gate_no << start_bit); 
            }
        }                
    pm->gate_sel    = pm_image->gate_sel;



    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->gate_sel, sizeof(pm->gate_sel),"gate_sel");
    /* #endif */

    pm->gate_sel1   = pm_image->gate_sel1;



    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->gate_sel1, sizeof(pm->gate_sel1),"gate_sel1");
    /* #endif  */

    /*  Reenable pm output line(s) and the counter(s) 
 */       
    pm_image->disable.dis.gate |= lines;
    pm->enable_load             
        = pm_image->enable_load
                               &= (~(lines << 8));




    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->enable_load, sizeof(pm->enable_load),"enable_load");
    /* #endif  */


    pm->disable.dis_output      
        = pm_image->disable.dis_output
                               &= (~lines); 



    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->disable, sizeof(pm->disable),"disable");
    /* #endif */

    
    return(STS_OK);
    }                                         


/*-h- static LWORD clk_star (gate_bit, pm_line)
 *       WORD gate_bit;    -- Gate that is to be triggered 
 *       WORD pm_line;     -- Line to do the triggering 
 *
 * This function does what is necessary on the pacemaker to 
 * have a start trigger from one of the pm line. 
 */
static LWORD clk_star(WORD gate_bit, WORD pm_line)
    {
    FAST PM_STRING        *pm          = cur_pm_ptr;
    FAST PM_IMAGE_STR  *pm_image    = &(cur_pm_data_ptr->shadow_ptr->cur_state.pm_image);

    FAST WORD *clk_start_sel;
    FAST WORD temp;
    FAST WORD start_bit;
    WORD gate;

    pm_line--;

/* Force stop gating to guarantee it has not been started
 */       
    pm_image->force.ss.stop |= gate_bit;
    pm->force.stop_start     
        = pm_image->force.stop_start
                            |= gate_bit; 



    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->force, sizeof(pm->force),"force");
    /* #endif */

/* Enable a start from the clock lines 
*/
    pm_image->pm_clk.ss.start |= gate_bit;
    pm->pm_clk.stop_start      = pm_image->pm_clk.stop_start;



    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->pm_clk, sizeof(pm->pm_clk),"pm_clk");
    /* #endif */

    
/*     Set up trigger start on gate from pm clock line
 *     clearing any previous value first.
 */        
    clk_start_sel = &pm_image->clk_start_sel;                         
    for (temp = gate_bit, gate = 0, start_bit = 0;
          temp; temp >>= 1, gate++, start_bit += 3)
        {
        if (gate == 4)
           {
           start_bit = 0;
           clk_start_sel++;
           }
        if (temp & BIT_SET) 
            {
            *clk_start_sel &= (~(7 << start_bit));
            *clk_start_sel |= (pm_line << start_bit); 
            }
        }
     pm->clk_start_sel  = pm_image->clk_start_sel;



     /* #if ! defined( SUN_TCOS ) */
     if( using_sim )
         pm_dump_reg(&pm->clk_start_sel, sizeof(pm->clk_start_sel),"clk_start_sel");
     /* #endif */

     pm->clk_start_sel1 = pm_image->clk_start_sel1;



     /* #if ! defined( SUN_TCOS ) */
     if( using_sim )
         pm_dump_reg(&pm->clk_start_sel1, sizeof(pm->clk_start_sel1),"clk_start_sel1");
     /* #endif */

    /*   Strobe a stop on gate to be triggered
 *      (added protection)
 */
    pm->comp.stop_start = gate_bit << 8;



    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->comp, sizeof(pm->comp),"comp");
    /* #endif */

    /*    Disable force stop placed on gates above
 */  
    pm_image->force.ss.stop &= (~gate_bit);
    pm->force.stop_start     = pm_image->force.stop_start;



    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->force, sizeof(pm->force),"force");
    /* #endif */

    return (STS_OK);
    }                                             


/*-h- static LWORD clk_stop (gate_bit, pm_line)
 *       WORD gate;    --  Gate that is to be triggered
 *       WORD pm_line; --  Line to do the triggering
 *
 * This function sets up any pacemaker line in the AP to be 
 * stopped when triggered from one of the clock lines.
 */
static LWORD clk_stop(WORD gate_bit, WORD pm_line)
    {
    FAST PM_STRING        *pm          = cur_pm_ptr;
    FAST PM_IMAGE_STR  *pm_image    = &(cur_pm_data_ptr->shadow_ptr->cur_state.pm_image);

    FAST WORD           start_bit;    
         WORD           gate;
    FAST WORD           temp;
    FAST WORD          *clk_stop_sel;

    pm_line--;

/*  Set up trigger stop on gate from pm clock line
 *  clearing  any previous value first.
 */      
    clk_stop_sel = &pm_image->clk_stop_sel;                         
    for (temp = gate_bit, gate = 0, start_bit = 0; 
         temp; temp >>= 1, gate++, start_bit +=3)
        {
        if (gate == 4)
           {
           start_bit = 0;
           clk_stop_sel++;
           }
        if (temp & BIT_SET) 
            {
            *clk_stop_sel &= (~(7 << start_bit));
            *clk_stop_sel |= (pm_line << start_bit); 
            }
        }
     pm->clk_stop_sel  = pm_image->clk_stop_sel;



     /* #if ! defined( SUN_TCOS ) */
     if( using_sim )
         pm_dump_reg(&pm->clk_stop_sel, sizeof(pm->clk_stop_sel),"clk_stop_sel");
     /* #endif */

     pm->clk_stop_sel1 = pm_image->clk_stop_sel1;



     /* #if ! defined( SUN_TCOS ) */
     if( using_sim )
         pm_dump_reg(&pm->clk_stop_sel1, sizeof(pm->clk_stop_sel1),"clk_stop_sel1");
     /* #endif */

/* Enable a stop from the clock lines     
 */
    pm_image->pm_clk.ss.stop  |= gate_bit;
    pm->pm_clk.stop_start      = pm_image->pm_clk.stop_start;



    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->pm_clk, sizeof(pm->pm_clk),"pm_clk");
    /* #endif */

    return (STS_OK);
    }                                             


/*-h- LWORD cmp_star (gate)
 *       WORD gate; -- Gate which is to be triggered
 *
 * This function does what is necessary on the pacemaker to 
 * respond to a start trigger from the computer for all lines 
 * that are to be triggered.
 *
 */
LWORD cmp_star(WORD gate_bit)
    {
    FAST PM_STRING        *pm          = cur_pm_ptr;
    FAST PM_IMAGE_STR  *pm_image    = &(cur_pm_data_ptr->shadow_ptr->cur_state.pm_image);

/* Set the indicators of how clocks were started.
 */
    pm_image->tp_clk_starts |= gate_bit;

/* Formulate, in register image, correct words to send to the 
 * pacemakers for gate to be triggered before sending them.
 */      
/* Force stop gating to guarantee it has not been started
 */       
    pm_image->force.ss.stop |= gate_bit;
    pm->force.stop_start     
        = pm_image->force.stop_start
                            |= gate_bit;



    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->force, sizeof(pm->force),"force");
    /* #endif */

/* Disable a start from the clock lines (added protection)
 */                                 
    pm->pm_clk.stop_start     
        = pm_image->pm_clk.stop_start
                             &= (~gate_bit); 



    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->pm_clk, sizeof(pm->pm_clk),"pm_clk");
    /* #endif */

/*   Strobe a stop on all lines to be triggered
 *      (another added protection)
 */
    pm->comp.stop_start  = gate_bit << 8;



    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->comp, sizeof(pm->comp),"comp");
    /* #endif */

/*    Disable force stop placed on gates above
 */  
    pm_image->force.ss.stop &= (~gate_bit);
    pm->force.stop_start     = pm_image->force.stop_start;



    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->force, sizeof(pm->force),"force");
    /* #endif */

/*    Trigger start 
 */   
    pm->comp.stop_start  = gate_bit;



    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->comp, sizeof(pm->comp),"comp");
    /* #endif */

    return (STS_OK);
    }
                                   

/*-h- static LWORD set_lines ()
 *
 * This function does the necessary setup on the pacemaker to 
 * set lines to either a logic high or low.
 */
static LWORD set_lines(WORD lines, WORD state)
    {
    FAST PM_STRING        *pm          = cur_pm_ptr;
    FAST PM_IMAGE_STR  *pm_image    = &(cur_pm_data_ptr->shadow_ptr->cur_state.pm_image);
    FAST WORD           unilines;                                    
    FAST WORD           bidirs;    
    /* #if ! defined( SUN_TCOS ) */
    INT i;
    /* #endif */
/*   Check for runtime error
 */
    if (!lines) 
        return (PM_BAD_LINE_NUM);  

    if ((state != PM_LOW) && (state != PM_HIGH))
        return (PM_BAD_ARG);

    unilines =  lines & PM_UNI_LINES_MASK;
    bidirs   = (lines & PM_BIDIR_LINES_MASK) << 8;
 
    if (unilines) 
        {
        if (state == PM_LOW) 
            {                                  
            pm->enable_load        
                = pm_image->enable_load         /* A# = 0 */
                                &= ~(unilines << 8);
	    


            /* #if ! defined( SUN_TCOS ) */
            if( using_sim )
                pm_dump_reg(&pm->enable_load, sizeof(pm->enable_load),"enable_load");
            /* #endif */

           pm->disable.dis_output              /* ENABLE_OUT_#* = 1 */
                = pm_image->disable.dis_output 
                                |= unilines;


           /* #if ! defined( SUN_TCOS ) */
           if( using_sim )
               pm_dump_reg(&pm->disable, sizeof(pm->disable),"disable");
           /* #endif */

            }
        else if (state == PM_HIGH)
            {                     
            pm->enable_load        
                = pm_image->enable_load         /* A# = 1 */
                                |= (unilines << 8);

	    	    


            /* #if ! defined( SUN_TCOS ) */
            if( using_sim )
                pm_dump_reg(&pm->enable_load, sizeof(pm->enable_load),"enable_load");
            /* #endif */

    pm->disable.dis_output 
                = pm_image->disable.dis_output  /* ENABLE_OUT_#* = 0 */
                                &= ~unilines;
	    	    


    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->disable, sizeof(pm->disable),"disable");
    /* #endif */

            }                                  
         }
    if (bidirs)
        {
        if (state == PM_LOW) 
            {                                  
            pm->polarity           
                = pm_image->polarity            /* FORCE#_LOW_E = 0 */
                                &= ~bidirs;


            /* #if ! defined( SUN_TCOS ) */
            if( using_sim )
                pm_dump_reg(&pm->polarity, sizeof(pm->polarity),"polarity");
            /* #endif */

    pm->enable_load        
                = pm_image->enable_load         /* A# = 0 */
                                &= ~bidirs;



    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->enable_load, sizeof(pm->enable_load),"enable_load");
    /* #endif */

            }
        else if (state == PM_HIGH)
            {                     
            pm->enable_load        
                = pm_image->enable_load         /* A# = 1 */
                                |= bidirs;


            /* #if ! defined( SUN_TCOS ) */
            if( using_sim )
                pm_dump_reg(&pm->enable_load, sizeof(pm->enable_load),"enable_load");
            /* #endif */

            pm->polarity           
                = pm_image->polarity            /* FORCE#_LOW_E = 1 */
                                |= bidirs;


            /* #if ! defined( SUN_TCOS ) */
            if( using_sim )
                pm_dump_reg(&pm->polarity, sizeof(pm->polarity),"polarity");
            /* #endif */

            }     
        }
    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        {
    for(i = 0; i < 8; i++)
        {
        if( 1 << i & lines)
            {
            if(!state)
                {
                em_clk_sts.lo[i] = 1;
                em_clk_sts.hi[i] = 0;
                }
            else
                {
                em_clk_sts.hi[i] = 1;
                em_clk_sts.lo[i] = 0;
                }
            }
        }
    pm_em_chk_running();
        }

    
    /* #endif */
    return (STS_OK);
    }
                                              

/*-h- static LWORD disable_bidirs(lines)
 * 
 *      WORD    lines;
 * 
 *  This function disables the output of bidirectional lines.
 *  Allotted lines are checked against rather than clocks since if the hardware is
 *  missing, it is disabled by definition.  The disable function indicates that the
 *  user does not want the hardware.
 *
 */
static LWORD disable_bidirs(WORD lines)
    {
    FAST PM_STRING        *pm          = cur_pm_ptr;
    FAST PM_IMAGE_STR  *pm_image    = &(cur_pm_data_ptr->shadow_ptr->cur_state.pm_image);

/*   Check for runtime error
 */
    if ((!lines) || (lines & ~PM_BIDIR_LINES_MASK)) 
        return (PM_BAD_LINE_NUM);

    pm->disable.dis_output 
        = pm_image->disable.dis_output 
                            |= lines;
    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->disable, sizeof(pm->disable),"disable");
    /* #endif */
    
    return (disable_pm_bidir(lines));
    }

/*-h- static LWORD enable_bidirs (lines)
 * 
 *      WORD lines;
 * 
 *  This function enables the output of bidirectional lines
 *
 */
static LWORD enable_bidirs(WORD lines)
    {
    FAST PM_STRING        *pm          = cur_pm_ptr;
    FAST PM_IMAGE_STR  *pm_image    = &(cur_pm_data_ptr->shadow_ptr->cur_state.pm_image);
    
/*   Check for runtime error
 */
    if ((!lines) || (lines & ~PM_BIDIR_LINES_MASK)) 
        return (PM_BAD_LINE_NUM);

    pm->disable.dis_output 
        = pm_image->disable.dis_output 
                            &= (~lines);

    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->disable, sizeof(pm->disable),"disable");
    /* #endif */

    
    return (enable_pm_bidir(lines));
    }                                 


/*-h- static LWORD connect_lines (lines, from, frm_nbr, edge, delay_val, div_val)
 *
 *      FAST WORD   lines;
 *           WORD   from;
 *           WORD   frm_nbr;
 *           WORD   edge;
 *           WORD   delay_val;
 *           WORD   div_val;
 *
 * This function does the necessary setup on the pacemaker to 
 * accomplish an internal connection.
 *
 */
static LWORD connect_lines(WORD lines, WORD from, WORD frm_nbr, WORD edge, WORD delay_val, WORD div_val)
    {
    FAST PM_STRING        *pm          = cur_pm_ptr;
    FAST PM_IMAGE_STR  *pm_image    = &(cur_pm_data_ptr->shadow_ptr->cur_state.pm_image);
    FAST WORD           con_to;
    FAST WORD           temp;
         WORD           start_bit;                
         WORD           clock; 

/*  Check for runtime error
 */
     if (from > DBL_REF_CONN)
        return (PM_BAD_CLK_MUX);

     if ((from > EXT_CLK) && (!(cur_pm_data_ptr->hardware & PM_COMBO_BOARD)))
         return (PM_COMBO_ONLY);

     if ((from == DUT_CONN) && (!(cur_pm_data_ptr->hardware & PM_DIRECT_DUT)))
         return (PM_DIRECT_DUT_ONLY);

     if ((from == DUT_CONN) && (lines & ~PM_BIDIR_LINES_MASK))
         return (PM_BAD_LINE_NUM);
     
     if ((from == EXT_CLK) && (lines & ~PM_EVT_LINES_MASK))
        return (PM_BAD_LINE_NUM);
 
     if (from == PM_CLK)
        {
        if (!frm_nbr)
            return (PM_BAD_CLK_MUX);
        else  
            clock = frm_nbr;  
        }
     else 
        clock = from;

#ifdef  DEBUG_ON

     If_DBG_PM(PM_DBG_LINES)
        {
        pr (P_LOG,"PM(connect): lines 0x%04x to 0x%04x, edge 0x%0x, delay %d, div %d\n",
                                lines, clock, edge, delay_val, div_val);
        }
#endif

/* Clear indicators of how clocks were started and pipes were loaded.
 */
    pm_image->tp_clk_starts &= (~lines);
    pm_image->preload_pipes &= (~lines);

/*   Disable(bit set) pm output line(s) to guarentee outside line  
 *   is not toggled during connection setup, and the counter(s) are 
 *   disabled(bit set) to ensure that counter will not be started 
 *   during setup. Data words are entered into register image 
 *   and then actual pacemaker registers.
 */                       
    pm_image->disable.dis.gate  &= (~lines);
    pm->disable.dis_output      
        = pm_image->disable.dis_output 
                                |= lines;

    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->disable, sizeof(pm->disable),"disable");
    /* #endif */

    /*     Setup polarity 
 */       
    pm_image->polarity |= ((lines & PM_BIDIR_LINES_MASK) << 8);
    if (edge == PM_FALLING)
        pm_image->polarity |= lines;
    else     
        pm_image->polarity &= ~lines; 

    pm->polarity = pm_image->polarity;

    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->polarity, sizeof(pm->polarity),"polarity");
    /* #endif */

/*       Set up dividers
 *        First determine line numbers
 */
    if (!div_val)
        div_val = 1;   

    for (con_to = 0, temp = lines; temp; temp >>= 1, con_to++)
        {
        if (temp & BIT_SET)
            {
            start_bit                = con_to << 2;
            /* Check if the clock source is common to both PM Event */
            /* and PM Combo                                         */ 
            if (clock <= EXT_CLK)
                {
                /*  Clear multiplex bits on clock bus for line and
                 *  then set correctly. 
                 *   (Each clock line mux is 4 bits)
                 */                        
                pm_image->clock_bus.all &= (~(CLK_MUX_MASK << start_bit));
                pm_image->clock_bus.all |= (clock << start_bit);
                pm_image->combo_src.all &= (~(CLK_MUX_MASK << start_bit));
                }
            else
                {
                /* The selected clock source is available only */
                /* on the PM Combo */
                pm_image->combo_src.all &= ~(CLK_MUX_MASK << start_bit);
                pm_image->combo_src.all |= (clock >> 4) << start_bit;
                }
 
        /* place delay value into register to use as first delay
         */
            pm->divide[con_to]       = delay_val;

            /* #if ! defined( SUN_TCOS ) */
            if( using_sim )
                pm_dump_reg(&pm->divide[con_to], sizeof(pm->divide),"divide");
            /* #endif */

        /* save information for status page 
         */
            pm_image->phase[con_to]  = delay_val; 
            pm_image->divide[con_to] = div_val;
            }
        } 
/*   Write out clock bus info formatted above
 */
    
     pm->clock_bus.hw_sel.bidir  = pm_image->clock_bus.sw_sel.bidir ;

     /* #if ! defined( SUN_TCOS ) */
     if( using_sim )
         pm_dump_reg(&pm->clock_bus, sizeof(pm->clock_bus),"clock_bus");
     /* #endif */
     
     pm->clock_bus.hw_sel.unidir = pm_image->clock_bus.sw_sel.unidir;
 
     /* #if ! defined( SUN_TCOS ) */
     if( using_sim )
         pm_dump_reg(&pm->clock_bus, sizeof(pm->clock_bus),"clock_bus");
     /* #endif */

    if (cur_pm_data_ptr->hardware & PM_COMBO_BOARD)
        {
        pm->combo_src.hw_sel.bidir  = pm_image->combo_src.sw_sel.bidir;

        /* #if ! defined( SUN_TCOS ) */
        if( using_sim )
            pm_dump_reg(&pm->combo_src, sizeof(pm->combo_src),"combo_src");
        /* #endif */

    pm->combo_src.hw_sel.unidir = pm_image->combo_src.sw_sel.unidir;
    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->combo_src, sizeof(pm->combo_src),"combo_src");
    /* #endif */
    
        }

/*   Clock value into counters
 */                           
    pm_image->enable_load   &= (~(lines << 8));
    pm->enable_load 
        = pm_image->enable_load
                            |= lines;

    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->enable_load, sizeof(pm->enable_load),"enable_load");
    /* #endif */

    pm->pulses               = lines;

    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->pulses, sizeof(pm->pulses),"pulses");
    /* #endif */
    
    pm->enable_load 
        = pm_image->enable_load
                            &= ~lines;
    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->enable_load, sizeof(pm->enable_load),"enable_load");
    /* #endif */
    
/* Now that initial delay values have been loaded through the
 * divide register out to the counters we can load divide
 * value out to divide register.
 */
    for (con_to = 0, temp = lines; temp; temp >>= 1, con_to++)                  
        {
        if (temp & BIT_SET)
	  {
	    pm->divide[con_to] = div_val - 1;
            /* #if ! defined( SUN_TCOS ) */
            if( using_sim )
                pm_dump_reg(&pm->divide[con_to] , sizeof(pm->divide[con_to]),"divide");
            /* #endif */
	  }
        }
/*  Reenable pm output line(s)  
 */       
    pm->disable.dis_output
        = pm_image->disable.dis_output
                            &= (~lines);
    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->disable , sizeof(pm->disable),"disable");
    /* #endif */
    return (STS_OK);
    }


/*-h- static BOOL line_gating_ok (lines)
 *
 *      FAST WORD   lines;
 *
 * This function determines if it is ok to change the line gating
 * and ensures that the gates are in a stopped state.
 */
static BOOL line_gating_ok(WORD lines)
    {                
    FAST PM_STRING        *pm          = cur_pm_ptr;
    FAST PM_IMAGE_STR  *pm_image    = &(cur_pm_data_ptr->shadow_ptr->cur_state.pm_image);
    FAST WORD           temp;
    FAST WORD           i;
                                      
 /* check gating requirement
  */
    for (temp = pm_image->gate_sel, i = 0; i < 8; i++,temp >>=3)
        {         
        if (i == 4)
            temp = pm_image->gate_sel1;  

        if (temp & GATE_MASK)
            return (NO);
        }   
/* Disable output on counters while setting up gates
 */
    pm_image->disable.dis.gate &= (~lines);
    pm->disable.dis_output      = pm_image->disable.dis_output;

    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->disable , sizeof(pm->disable),"disable");
    /* #endif */

/* Force stop gating to guarantee it has not been started
 */       
    pm_image->force.ss.stop |= lines;
    pm->force.stop_start     
        = pm_image->force.stop_start
                            |= lines;

    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->force , sizeof(pm->force),"force");
    /* #endif */
    
/*   Strobe a stop on gate to be triggered
 *      (added protection)
 */
    pm->comp.stop_start = lines << 8;

    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->comp , sizeof(pm->comp),"comp");
    /* #endif */
    
/*    Disable force stop placed on gates above
 */  
    pm_image->force.ss.stop &= (~lines);
    pm->force.stop_start     = pm_image->force.stop_start;

    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->force , sizeof(pm->force),"force");
    /* #endif */

    /*  Reenable  the counter(s) 
 */       
    pm_image->disable.dis.gate |= lines;
    pm->disable.dis_output      = pm_image->disable.dis_output;

    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->disable , sizeof(pm->disable),"disable");
    /* #endif */
    return (YES);
    }
                                      

/*-h- static LWORD set_gate_start_stop (lines, start_from, start_num, stop_from, stop_num)
 *
 *      WORD    lines;
 *      WORD    start_from;
 *      WORD    start_num;
 *      WORD    stop_from;
 *      WORD    stop_num;
 *
 * This function establishes gating for lines to be triggered 
 * sets up the mechanism for the start and option stop triggers.
 */
static LWORD set_gate_start_stop(WORD lines, WORD start_from, WORD start_num, WORD stop_from, WORD stop_num)
    {                
    FAST PM_STRING        *pm          = cur_pm_ptr;
    FAST PM_IMAGE_STR  *pm_image    = &(cur_pm_data_ptr->shadow_ptr->cur_state.pm_image);
    FAST WORD           g;
    FAST WORD           ecnt;
         WORD           evt_list[16];
         GATE_STAT     *gate_status = &(cur_pm_data_ptr->shadow_ptr->cur_state.gate_status);

/* Clear indicators of how clocks were started and pipes were loaded.
 */
    pm_image->tp_clk_starts &= (~lines);
    pm_image->preload_pipes &= (~lines);

/* Clear any current start and stop events on these lines.
 */
    for (ecnt = 0, g = 0; g < 8; g++)
        {
        if ((lines & (1 << g)) != 0)
            {
            if (gate_status->start_evt[g] != 0)
                {
                evt_list[ecnt] = gate_status->start_evt[g];
                ecnt++;
                }
            if (gate_status->stop_evt[g] != 0)
                {
                evt_list[ecnt] = gate_status->stop_evt[g];
                ecnt++;
                }
            }
        }
    if (ecnt > 0)
        {
        pm_gate_ev_clr(lines, lines, ecnt, evt_list);
        }
/* Setup new stop gating
 */
    if (stop_from == PM_CLK)
        {
        if (!stop_num)
            return (PM_BAD_LINE_NUM);
        else
            clk_stop (lines, stop_num);
        }
    else if (stop_from == PM_EVENT)
        {
        if ((!stop_num) || (stop_num > MAX_EVENT))
            return (PM_BAD_EVENT_NUM);
        else
            ev_stop (lines, stop_num);
        }
    else if (stop_from == PM_NO_STOP)
        ;
    else
        return (PM_BAD_ARG);

/* Setup new start gating
 */
  
    if (start_from == PM_CLK)       
        {     
        if (!start_num) 
            return (PM_BAD_LINE_NUM);
        else
            clk_star (lines, start_num);
        }
    else if (start_from == PM_EVENT)          
        {
        if ((!start_num) || (start_num > MAX_EVENT))
            return (PM_BAD_EVENT_NUM);
        else
            ev_star (lines, start_num);
        }
    else if (start_from == PM_COMPUTER)
        cmp_star (lines);
    else 
        return (PM_BAD_ARG);

    return (STS_OK);
    }


/*-h- VOID preload_gate_pipeline (lines)
 *
 *      WORD    lines;
 *
 * This function preloads the gating pipeline on the indicated
 * lines in order to eliminate the loss of the first pulse this
 * pipeline causes.
 */
VOID preload_gate_pipeline(WORD lines)
    {
    FAST PM_STRING        *pm          = cur_pm_ptr;
    FAST PM_IMAGE_STR  *pm_image    = &(cur_pm_data_ptr->shadow_ptr->cur_state.pm_image);

#ifdef  DEBUG_ON
    if (DBG_PM_CLOCKS)
        pr (P_LOG,"  PM: pipe preload for lines 0x%04x\n", lines);
#endif

/* Set indicators of how pipes were loaded.
 */
    pm_image->preload_pipes |= lines;

    pm_image->force.ss.stop &= (~lines);
    pm->force.stop_start     
        = pm_image->force.stop_start
                            &= (~lines);

    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->force , sizeof(pm->force),"force");
    /* #endif */
    
    pm->force.stop_start     
        = pm_image->force.stop_start
                            |= lines;

    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->force , sizeof(pm->force),"force");
    /* #endif */
    }  


/*-h- static LWORD stop_clocks (lines)
 *
 *      FAST WORD   lines;
 *
 * This function disables the mux on pm lines
 */
static LWORD stop_clocks(WORD lines)
    {
    FAST PM_STRING        *pm          = cur_pm_ptr;
    FAST PM_IMAGE_STR  *pm_image    = &(cur_pm_data_ptr->shadow_ptr->cur_state.pm_image);
    /* #if ! defined( SUN_TCOS ) */
    INT i;
    /* #endif */
#ifdef  DEBUG_ON
    if (DBG_PM_CLOCKS)
        pr (P_LOG,"  PM: stopping lines 0x%04x\n", lines);
#endif

/*  Check for runtime error
 */
    if (!lines) 
        return (PM_BAD_LINE_NUM);

/* Clear indicators of how clocks were started.
 */
    pm_image->tp_clk_starts &= (~lines);

/* Send out word to disable mux  
 */                             
    pm_image->disable.dis.gate &= (~lines);
    pm->disable.dis_output      =  pm_image->disable.dis_output;
    
    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        {
        pm_dump_reg(&pm->disable , sizeof(pm->disable),"disable");
    /* #endif */
    
        /* #if ! defined( SUN_TCOS ) */
    for(i = 0; i < 8; i++)
        {
        if(1 << i & lines)
            {        
            em_clk_sts.running[i] = 0;
            if(em_clk_sts.en_by_gate[i] == EBG_ON)
                em_clk_sts.en_by_gate[i] = EBG_OFF;
            }
        }
    pm_em_chk_running();
    /* #endif */
        }
    return (STS_OK);
    }       


/*-h- static WORD clock_contents (clk_id)
 *
 *      FAST WORD   clk_id;
 *
 * This function reads the contents of the counter of the indicated clock.
 */
static WORD clock_contents(WORD clk_id)
    {
    FAST PM_STRING        *pm          = cur_pm_ptr;

#ifdef  DEBUG_ON
    if (DBG_PM_CLOCKS)
        pr (P_LOG,"  PM: reading clock %d\n", clk_id+1);
#endif

    return (1 + ~(pm->r_counter[clk_id]));
    }       


/*******************************End of support routines *********************************/

/*-h- LWORD pm_hw_config ()
 *
 * This function receives PM hardware configuration information and
 * prepares the driver to operate in that configuration.
 */

LWORD pm_hw_config (VOID)
    {
    WORD pm_hardware;

    pm_hardware = *((WORD *)pm_apk_ptr) ;
    pm_apk_ptr += sizeof(WORD) ;

    
    if (pm_hardware & PM_COMBO_BOARD)
        {
        cur_pm_data_ptr->available_resources.sw_s.clocks.s.counters = PM_ALL_LINES_MASK; 
        cur_pm_data_ptr->available_resources.sw_s.clocks.s.lines    = PM_ALL_LINES_MASK;
        }
    else if (pm_hardware & PM_EVENT_BOARD)        
        {
        cur_pm_data_ptr->available_resources.sw_s.clocks.s.counters = PM_EVT_LINES_MASK; 
        cur_pm_data_ptr->available_resources.sw_s.clocks.s.lines    = PM_EVT_LINES_MASK;

        if (pm_hardware & PM_COUNTER_BOARD)
            {
            cur_pm_data_ptr->available_resources.sw_s.clocks.s.counters |= PM_CTR_LINES_MASK; 
            cur_pm_data_ptr->available_resources.sw_s.clocks.s.lines    |= PM_CTR_LINES_MASK;
            }        
        }
    else
        {
        cur_pm_data_ptr->available_resources.sw_s.clocks.s.counters = 0; 
        cur_pm_data_ptr->available_resources.sw_s.clocks.s.lines    = 0;
        }

    if (pm_hardware & PM_CLK_GEN_BOARD)
        cur_pm_data_ptr->available_resources.sw_s.clk_gen.all = PM_ALL_CG_RES_BITS;
    else
        cur_pm_data_ptr->available_resources.sw_s.clk_gen.all = 0;

    cur_pm_data_ptr->hardware = pm_hardware;

    return (STS_OK) ;
    }

/*-h- LWORD pm_set ()
 *
 * This function does the necessary setup on the pacemaker to 
 * set a line either to a logic high or low.
 */
LWORD pm_set (VOID)
    {
    FAST SET_CMD       *ptr;


    Announce_PM_OP("pm_set");

    
    ptr         = (CAST_OK SET_CMD *)pm_apk_ptr;  
    pm_apk_ptr += sizeof(SET_CMD);  

    return (set_lines(ptr->lines, ptr->state));
    }
                     

/*-h- LWORD pm_i_set ()
 *
 * This function does the necessary setup on the pacemaker to 
 * set a line either to a logic high or low.
 *
 * AP data is word of line number followed by logical state it is to 
 * be set.
 */
LWORD pm_i_set(VOID)
    {
    FAST WORD           lines; 
    FAST WORD           state; 

    Announce_PM_OP("pm_i_set");

    /* convert line number to set notation */
    lines       = 1 << ((*((WORD *)pm_apk_ptr)) - 1);
    pm_apk_ptr += sizeof(WORD);  
    
    /* get state to drive line */
    state       = (*((WORD *)pm_apk_ptr));
    pm_apk_ptr += sizeof(WORD);  

    return (set_lines(lines, state));
    }
                     

/*-h- LWORD pm_disable()
 * 
 *  This function disables the output of bidirectional lines
 *
 */
LWORD pm_disable(VOID)
    {
    FAST GEN_CMD       *ptr;

    Announce_PM_OP("pm_disable");

    ptr         = (CAST_OK GEN_CMD *)pm_apk_ptr;  
    pm_apk_ptr += sizeof(GEN_CMD);  

    return(disable_bidirs(ptr->lines));
    }
                       

/*-h- LWORD pm_i_disable()
 * 
 *  This function disables the output of bidirectional lines
 *
 */
LWORD pm_i_disable (VOID)
    {
    FAST WORD           lines; 

    Announce_PM_OP("pm_i_disable");

    /* get line number to disable and convert to set notaion
 */
    lines       = 1 << ((*((WORD *)pm_apk_ptr)) - 1);
    pm_apk_ptr += sizeof(WORD);  

    return(disable_bidirs(lines));
    }
                           

/*-h- LWORD pm_enable ()
 * 
 *  This function enables the output of bidirectional lines
 *
 */
LWORD pm_enable (VOID)
    {
    FAST GEN_CMD       *ptr;

    Announce_PM_OP("pm_enable");

    ptr         = (CAST_OK GEN_CMD *)pm_apk_ptr;  
    pm_apk_ptr += sizeof(GEN_CMD);  

    return (enable_bidirs(ptr->lines));
    }
                        

/*-h- LWORD pm_i_enable ()
 * 
 *  This function enables the output of bidirectional lines
 *
 */
LWORD pm_i_enable (VOID)
    {
    FAST WORD           lines; 

    Announce_PM_OP("pm_i_disable");


    /* get line number to disable and convert to set notaion */
    lines       = 1 << ((*((WORD *)pm_apk_ptr)) - 1);
    pm_apk_ptr += sizeof(WORD);  

    return(enable_bidirs(lines));
    }
                          

/*-h- LWORD pm_connect ()
 *
 * This function does the necessary setup on the pacemaker to 
 * accomplish an internal connection.
 *
 */
LWORD pm_connect (VOID)
    {
    FAST CON_CMD       *ptr;
    FAST LWORD          status;
    /* #if ! defined( SUN_TCOS ) */
    INT i;
    /* #endif */
    Announce_PM_OP("pm_connect");

    /* CON_CMD is 2-byte aligned */
    ptr         = (CAST_OK CON_CMD *)pm_apk_ptr;  
    pm_apk_ptr += sizeof(CON_CMD);  

    status = connect_lines
                (ptr->to_line, ptr->from_line, ptr->line_no, ptr->edge, 
                                                        ptr->init_val, ptr->div_val);
    if (status != STS_OK)
        return (status);

/* Set up gating if gate by option was used
 */    
    if (ptr->gate)
        {
        /* #if ! defined( SUN_TCOS ) */
        if( using_sim )
            {
        em_gate_sts.running[ptr->gate -1] = 0; /* make sure gate is off so */
                                               /* we don't start line until*/
                                               /* gate has been started */
        for(i = 0; i < 8; i++)
            {
            if(1 << i & ptr->to_line && em_clk_sts.en_by_gate[i] == EBG_OFF)
                {
                em_clk_sts.en_by_gate[i] = EBG_ON;
                em_clk_sts.gate_num[i]   = ptr->gate; 
                }
            }
        pm_em_chk_running();
        /* #endif */
            }
        return (gate_setup(ptr->gate, ptr->to_line));
        }
    else
        return (STS_OK);
    }
                         

/*-h- LWORD pm_i_conn ()
 *
 * This function does the necessary setup on the pacemaker to 
 * accomplish an internal connection.
 *
 */
LWORD pm_i_conn (VOID)
    {
    FAST CON_I_CMD     *ptr;
    FAST LWORD          status;
    FAST WORD           lines;

    Announce_PM_OP("pm_i_connect");

    /* CON_I_CMD is 2-byte aligned */
    ptr         = (CAST_OK CON_I_CMD *)pm_apk_ptr;  
    pm_apk_ptr += sizeof(CON_I_CMD);  

    lines  = 1 << (ptr->to_line - 1);

    status = connect_lines
                (lines, ptr->from_line, ptr->line_no, ptr->edge, 
                                                        ptr->init_val, ptr->div_val);
    if (status != STS_OK)
        return (status);

/* Set up gating if gate by option was used
 */    
    if (ptr->gate)
        {
        /* #if ! defined( SUN_TCOS ) */
        if( using_sim )
            {
        em_gate_sts.running[ptr->gate -1] = 0; /* make sure gate is off so */
                                               /* we don't start line until*/
                                               /* gate has been started */
        if(em_clk_sts.en_by_gate[ptr->to_line - 1] == EBG_OFF)
            {        
            em_clk_sts.en_by_gate[ptr->to_line -1] = EBG_ON;
            em_clk_sts.gate_num[ptr->to_line -1]   = ptr->gate;
            pm_em_chk_running();
            }
        /* #endif */
            }
        return (gate_setup(ptr->gate, lines));
        }
    else
        return (STS_OK);   
    }
                        

/*-h- LWORD pm_l_start ()
 *
 * This function establishes gating for default lines to be triggered 
 * setups the mechanism for the start and option stop triggers  
 */
LWORD pm_l_start (VOID)
    {                
    FAST START_CMD     *ptr;
    FAST WORD           line_bit;
         LWORD          status;
         /* #if ! defined( SUN_TCOS ) */
     INT i;
     /* #endif */
    Announce_PM_OP("pm_l_start");

    ptr         = (CAST_OK START_CMD *)pm_apk_ptr;  
    pm_apk_ptr += sizeof(START_CMD);  

    line_bit = ptr->lines;

/*   Check for runtime error
 */
    if (!line_bit)
         return (PM_BAD_LINE_NUM);  
  
 /* check gating requirement and stop gates
  */
    if (!line_gating_ok(line_bit))
        return (PM_GATING_BAD);

    status = set_gate_start_stop 
                    (line_bit, ptr->start_from, ptr->start_number, 
                                ptr->stop_from, ptr->stop_number);
    if (status != STS_OK)
        return (status);

    /* #if ! defined( SUN_TCOS ) */
    /* If we are starting or stopping the line from another line, */
    /* start/stop_from will be a 1. If from an event, will */
    /* be a 2. If starting immediately, or never stopping, will be */
    /* a zero. We do not suport events in device tool, so we ignore */
    /* them in the emulator. */

    if( using_sim )
        {
    for(i = 0; i < 8; i++)
        {
        if( 1 << i & line_bit)  /* If this line has been specified */
            {
            if(!ptr->start_from)
                em_clk_sts.running[i] = 1; 
            else if(ptr->start_from == 1) 
                em_clk_sts.start_line[i] = ptr->start_number; 

            if(ptr->stop_from ==1)    
                em_clk_sts.stop_line[i] = ptr->stop_number; 
            }
        }
    pm_em_chk_running();  /* update all line/gate status */
    /* #endif */
        }
    if (ptr->pipeline == PM_NON_PIPELINE)
        {
        preload_gate_pipeline (line_bit);
        }
    return (STS_OK);
    }  
                         

/*-h- LWORD pm_il_start ()
 *
 * This function establishes gating for default line. 
 * Sets up the mechanism for the start and option stop triggers.
 */
LWORD pm_il_start (VOID)
    {                
    FAST START_I_CMD   *ptr;
    FAST WORD           line_bit;
         LWORD          status;
                                      
    Announce_PM_OP("pm_il_start");

    ptr         = (CAST_OK START_I_CMD *)pm_apk_ptr;  
    pm_apk_ptr += sizeof(START_I_CMD);  

    line_bit = 1 << (ptr->line - 1);

/*   Check for runtime error
 */
    if (!line_bit)
        return (PM_BAD_LINE_NUM);  
  
 /* check gating requirement and stop gates
  */
    if (!line_gating_ok(line_bit))
        return (PM_GATING_BAD);

    status = set_gate_start_stop 
                    (line_bit, ptr->start_from, ptr->start_number, 
                                ptr->stop_from, ptr->stop_number);
    if (status != STS_OK)
        return (status);

    /* #if ! defined( SUN_TCOS ) */
    /* If we are starting or stopping the line from another line, */
    /* start/stop_line will be a 1. If from an event, will */
    /* be a 2. If starting immediately, or never stopping, will be */
    /* a zero. We do not suport events in device tool, so we ignore */
    /* them in the emulator. */

    if( using_sim )
        {
    if(!ptr->start_from)
        em_clk_sts.running[ptr->line -1] = 1; 
    else if(ptr->start_from == 1)                      
        em_clk_sts.start_line[ptr->line -1] = ptr->start_number; 

    if(ptr->stop_from ==1)
        em_clk_sts.stop_line[ptr->line -1] = ptr->stop_number;

    pm_em_chk_running();  /* update all line/gate status */
    /* #endif */
        }

    if (ptr->pipeline == PM_NON_PIPELINE)
        {
        preload_gate_pipeline (line_bit);
        }
    return (STS_OK);
    }  
                          

/*-h- LWORD pm_g_start ()
 *
 * This function establishes gating for lines to be triggered and
 * sets up the mechanism for the start and option stop triggers.
 */
LWORD pm_g_start (VOID)
    {                
    FAST START_CMD      *ptr;
    FAST WORD           gate_bit;
         LWORD          status;
         /* #if ! defined( SUN_TCOS ) */
     INT i;
     /* #endif */
    Announce_PM_OP("pm_g_start");

    ptr         = (CAST_OK START_CMD *)pm_apk_ptr;  
    pm_apk_ptr += sizeof(START_CMD);  

    gate_bit = ptr->lines;

/*   Check for runtime error
 */
    if (!(gate_bit) || (gate_bit & ~cur_pm_data_ptr->shadow_ptr->allotted_resources.sw_s.clocks.s.counters)) 
        return (PM_BAD_GATE_NUM); 

    status = set_gate_start_stop 
                    (gate_bit, ptr->start_from, ptr->start_number, 
                                ptr->stop_from, ptr->stop_number);
    if (status != STS_OK)
        return (status);

    /* #if ! defined( SUN_TCOS ) */
    /* If we are starting or stopping the gate from a line, */
    /* start/stop_line will be a 1. If from an event, will */
    /* be a 2. If starting immediately, or never stopping, will be */
    /* a zero. We do not suport events in device tool, so we ignore */
    /* them in the emulator. */

    if( using_sim )
        {
    for(i = 0; i < 8; i++)
        {
        if( 1 << i & gate_bit)  /* If this line has been specified */
            {
            if(!ptr->start_from)
                em_gate_sts.running[i] = 1; 
            else if(ptr->start_from == 1) 
                em_gate_sts.start_line[i] = ptr->start_number; 

            if(ptr->stop_from ==1)    
                em_gate_sts.stop_line[i] = ptr->stop_number; 
            }
        }
    pm_em_chk_running();  /* update all line/gate status */
    /* #endif */
        }
    if (ptr->pipeline == PM_NON_PIPELINE)
        {
        preload_gate_pipeline (gate_bit);
        }
    return (STS_OK);
    }  
                         

/*-h- LWORD pm_ig_start ()
 *
 * This function establishes gating for lines to be triggered and
 * sets up the mechanism for the start and option stop triggers.
 */
LWORD pm_ig_start (VOID)
    {                
    FAST START_I_CMD   *ptr;
    FAST WORD           gate_bit;
         LWORD          status;
                                      
    Announce_PM_OP("pm_ig_start");

    ptr         = (CAST_OK START_I_CMD *)pm_apk_ptr;  
    pm_apk_ptr += sizeof(START_I_CMD);  

    gate_bit =  1 << (ptr->line - 1);

/*   Check for runtime error
 */
    if (!(gate_bit) || (gate_bit & ~cur_pm_data_ptr->shadow_ptr->allotted_resources.sw_s.clocks.s.counters)) 
        return (PM_BAD_GATE_NUM); 

    status = set_gate_start_stop 
                    (gate_bit, ptr->start_from, ptr->start_number, 
                                ptr->stop_from, ptr->stop_number);
    if (status != STS_OK)
        return (status);

    /* #if ! defined( SUN_TCOS ) */
    /* If we are starting or stopping the gate from a line, */
    /* start/stop_line will be a 1. If from an event, will */
    /* be a 2. If starting immediately, or never stopping, will be */
    /* a zero. We do not suport events in device tool, so we ignore */
    /* them in the emulator. */

    if( using_sim )
        {
    if(!ptr->start_from)
        em_gate_sts.running[ptr->line -1] = 1; 
    else if(ptr->start_from == 1)                      
        em_gate_sts.start_line[ptr->line -1] = ptr->start_number; 

    if(ptr->stop_from ==1)
        em_gate_sts.stop_line[ptr->line -1] = ptr->stop_number;

    pm_em_chk_running();  /* update all line/gate status */
    /* #endif */
        }
    if (ptr->pipeline == PM_NON_PIPELINE)
        {
        preload_gate_pipeline (gate_bit);
        }
    return (STS_OK);
    }  
                          

/*-h- LWORD pm_clk_stop ()
 *
 * This function disables the mux on pm lines
 */
LWORD pm_clk_stop (VOID)
    {
    FAST GEN_CMD       *ptr; 

    Announce_PM_OP("pm_clk_stop");

    ptr         = (CAST_OK GEN_CMD *)pm_apk_ptr;  
    pm_apk_ptr += sizeof(GEN_CMD);  

    return (stop_clocks(ptr->lines));
    }       
                          

/*-h- LWORD pm_iclk_stop ()
 *
 * This function disables the mux on a pm line
 */
LWORD pm_iclk_stop (VOID)
    {
    FAST WORD   lines;

    Announce_PM_OP("pm_iclk_stop");

    lines       = 1 << ((*((WORD *)pm_apk_ptr)) - 1);
    pm_apk_ptr += sizeof(WORD);  

    return (stop_clocks(lines));
    }       
                           

/*-h- LWORD pm_clk_read ()
 *
 * This function reads the contents of the counters of the indicated clocks.
 */
LWORD pm_clk_read (VOID)
    {
    FAST WORD                    i;
    FAST PM_READBACK_DATA_TYPE  *answer_ptr =  (cur_pm_data_ptr->readback_ptr);
    FAST WORD                    clocks;
         WORD                    clk;
         GEN_CMD                *ptr; 

    Announce_PM_OP("pm_clk_read");


    ptr         = (CAST_OK GEN_CMD *)pm_apk_ptr;  
    pm_apk_ptr += sizeof(GEN_CMD);  

    clocks   = ptr->lines;

    for (clk = 0, i = 0; clk < 8; clk++)
        {
        if (clocks & (1 << clk))
            answer_ptr->data.clock_val[i++] = clock_contents(clk);
        }
    answer_ptr->size = i * sizeof(WORD);

    return (STS_OK);
    }       
                          

/*-h- LWORD pm_iclk_read ()
 *
 * This function reads the contents of the counter of the indicated clock.
 */
LWORD pm_iclk_read (VOID)
    {
    FAST WORD                    clock;
    FAST PM_READBACK_DATA_TYPE  *answer_ptr =  (cur_pm_data_ptr->readback_ptr);

    Announce_PM_OP("pm_iclk_read");

    clock       = ((*((WORD *)pm_apk_ptr)) - 1);
    pm_apk_ptr += sizeof(WORD);  

    answer_ptr->size              = sizeof(WORD);

    answer_ptr->data.clock_val[0] = clock_contents(clock);

    return (STS_OK);
    }       
                           

/*-h- LWORD pm_set_debug ()
 * 
 * Initializes the dut mux driver shadow and hardware.
 */
LWORD pm_set_debug (VOID)
    {
    debug_pm    = *((WORD *)pm_apk_ptr) ;
    pm_apk_ptr += sizeof(WORD) ;
    print_debug_switch ("debug_pm", debug_pm) ;
    
    return (STS_OK) ;
    }
                           

/*-h- LWORD pm_x_cookie ()
 *
 * This routine gives the pacemaker capability to execute cookies
 * by having as its data,  cookie opcode.
 *
 *  Revision History:
 *
 *  12-10-91    HCM     Moved pm_x_cookie from pm_drvr.c and made changed
 *                       static to (ANSI Task Force)
 *
 */ 
 LWORD pm_x_cookie (VOID)
    {
    FAST WORD opcode;

    opcode = *(WORD *)pm_apk_ptr;
    pm_apk_ptr  += sizeof (WORD);

    Announce_PM_Cookie(opcode);

    switch(opcode)
        {
        case CK_REINITIALIZE:
            pm_init();
            break;
        case CK_EV_RAM_CLEAR:
            pm_all_clr();
            break;
        case CK_EV_ENABLE:
            pm_en_evt();
            break;
        case CK_EV_DISABLE: 
            pm_ds_evt();
            break;
        default: 
            pm_nop();
            break;
        }
    return(STS_OK);
    }
                           

/*-h- LWORD pm_reset ()
 *
 * This function resets the hardware and software registers of the pacemaker.
 * It assumes that the global pointers have been set properly by the action packet
 * dispatch routine prior to being called.
 *
 *  Revision History:
 *
 *  12-10-91    HCM     Moved pm_reset from pm_drvr.c and made changed
 *                       static to (ANSI Task Force)
 *
 */
LWORD pm_reset (VOID)
    {
    FAST PM_STRING             *pm          = cur_pm_ptr;
    FAST PM_SHADOW_TYPE     *shadow_ptr  = cur_pm_data_ptr->shadow_ptr;
    FAST PM_IMAGE_STR       *pm_image    = &(cur_pm_data_ptr->shadow_ptr->cur_state.pm_image);
    FAST PM_ALLOT_UNION      allotted_resources;
    FAST WORD                mask;
    FAST WORD                clk;
         LWORD               status = STS_OK;
         WORD                i;

         /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_em_reset();  /* Reset all simulator running stuff */
    /* #endif */
         
    DEBUG_CODE( if (debug_pm) )
        DEBUG_CODE( pr (P_LOG,"> PM: entering pm_reset hd %d ...\n", cur_pm_data_ptr->cur_head); )


      if (shadow_ptr->dut_mux_base != NULL)   /* reset dut mux */
        {
        /* #if defined( SUN_TCOS ) */
        if( !using_sim )
            *(shadow_ptr->dut_mux_base)          = PDM_ALL_CLEAR ;
        /* #endif */
        shadow_ptr->cur_state.dut_mux_shadow = PDM_ALL_CLEAR ;
        }

    allotted_resources.all = cur_pm_data_ptr->shadow_ptr->allotted_resources.all;

        /* ensure the hardware will be updated during init() */
    cur_pm_data_ptr->prev_head = NO_HEAD;

    
        /* Reset readback data area */ 
    cur_pm_data_ptr->readback_ptr->size = 0;
   

        /* Reset timeline load address */
    shadow_ptr->load_addr = shadow_ptr->start_addr;

        /* Clear event decoder status */
    shadow_ptr->listen_to_events = NO;

        /* Create dual byte clock bit mask which includes all lines & counters */
        /* This assumes that allotting a counter automatically allots its line */
        /* This assumption is also made at various times below.                */
    mask = PM_ALL_LINES_MASK;
    mask |= (mask << 8);


        /* force stop and disable start on allotted gates */
    pm->force.stop_start 
        = pm_image->force.stop_start 
             |= mask; 

    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->force, sizeof(pm->force),"force");
    /* #endif */

    /* Now clear the enable shadows for the allotted counters */
    pm_image->enable_load       &= ~mask;
    pm_image->comp.stop_start   &= ~mask;
    pm_image->pm_clk.stop_start &= ~mask;
    pm_image->tp_clk_starts     &= ~(mask & PM_ALL_LINES_MASK);
    pm_image->preload_pipes     &= ~(mask & PM_ALL_LINES_MASK);

        /* For all clocks and lines allotted to this head:
         *  Reset dividers to 1 and phase delays to zero,
         *  Reset bidirectional driver registers,
         *  While in the loops, the clock_bus image can be cleared, allong with the
         *  clk_start_sel, clk_stop_sel, and gate_sel images.
         */
    for (clk = 0; clk < 8; clk++)
        {
        shadow_ptr->cur_state.gate_status.start_evt[clk] 
            = shadow_ptr->cur_state.gate_status.stop_evt[clk]
               = 0;
        pm_image->divide[clk] = 1;
        pm->divide[clk]
                = pm_image->phase[clk]
                = 0x0000;

        /* #if ! defined( SUN_TCOS ) */
        if( using_sim )
            pm_dump_reg(&pm->divide[clk], sizeof(pm->divide[clk]),"divide");
        /* #endif */
	
        pm_image->clock_bus.all &= ~(CLK_MUX_MASK << (4 * clk));    /* 4 bits per clock */
        pm_image->combo_src.all &= ~(CLK_MUX_MASK << (4 * clk));

        if (clk < 4)
            {
            mask = ~(0x07 << (3 * clk));          /* sel's are 3 bits per clock */

            pm_image->gate_sel      &= mask;
            pm_image->clk_start_sel &= mask;
            pm_image->clk_stop_sel  &= mask;

            /* clear the bidir force low bit for this clock */
            pm_image->polarity      &= ~(1 << (8 + clk));

            /* clear all driving connections on this clock line */
            clear_pm_bidir(clk + 1); /* routines uses 1..4 */

            for (i = 0; i < MAX_BIDIR_CONNECTIONS; i++)
                {
                init_bidir_conn (&shadow_ptr->cur_state.bidir_clk_data[clk].conns[i]);
                }
            if (cur_pm_data_ptr->available_resources.sw_s.clocks.s.counters 
                & (1 << clk))
                {                               /* counter exists so     */
                enable_pm_bidir((1 << clk));    /* enable PM as a driver */
                }
            }
        else
            {
            mask = ~(0x07 << (3 * (clk - 4)));    /* sel's are 3 bits per clock */
            
            pm_image->gate_sel1      &= mask;
            pm_image->clk_start_sel1 &= mask;
            pm_image->clk_stop_sel1  &= mask;
            }
        }
    
        /* recreate the clock mask */
    mask  = PM_ALL_LINES_MASK;
    
        /* Now load dividers into all the allotted counters,
         * remember that the enable_load image has already been cleared. 
         */
    pm->enable_load = pm_image->enable_load | mask;
    pm->pulses      = mask;


    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        {
        pm_dump_reg(&pm->enable_load, sizeof(pm->enable_load),"enable_load");
        pm_dump_reg(&pm->pulses,sizeof(pm->pulses),"pulses");
        }
    /* #endif */

    pm->enable_load = pm_image->enable_load;

    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->enable_load,sizeof(pm->enable_load),"enable_load");
    /* #endif */
    
        /* disable triggers & enable outputs */
    pm_image->disable.dis.gate   &= ~mask;
    pm_image->disable.dis.output &= ~mask;
    pm->disable.dis_output        = pm_image->disable.dis_output;

    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->disable, sizeof(pm->disable),"disable");
    /* #endif */

    /* Reset inputs to come from 20 MHz */
    pm->clock_bus.hw_sel.bidir  = pm_image->clock_bus.sw_sel.bidir ;

    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->clock_bus, sizeof(pm->clock_bus),"clock_bus");
    /* #endif */
    
    pm->clock_bus.hw_sel.unidir = pm_image->clock_bus.sw_sel.unidir;

    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->clock_bus, sizeof(pm->clock_bus),"clock_bus");
    /* #endif */
    
    if (cur_pm_data_ptr->hardware & PM_COMBO_BOARD)
        {
        pm->combo_src.hw_sel.bidir  = pm_image->combo_src.sw_sel.bidir;
        /* #if ! defined( SUN_TCOS ) */
        if( using_sim )
            pm_dump_reg(&pm->combo_src, sizeof(pm->combo_src),"combo_src");
        /* #endif */
	
        pm->combo_src.hw_sel.unidir = pm_image->combo_src.sw_sel.unidir;
        /* #if ! defined( SUN_TCOS ) */
        if( using_sim )
            pm_dump_reg(&pm->combo_src, sizeof(pm->combo_src),"combo_src");
        /* #endif */
        }

        /* Reset clock polarities */
    pm_image->polarity &= ~mask;
    pm->polarity        = pm_image->polarity;

    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->polarity, sizeof(pm->polarity),"polarity");
    /* #endif */

    /* Reset gating info */
    pm->gate_sel          = pm_image->gate_sel;
    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->gate_sel, sizeof(pm->gate_sel),"gate_sel");
    /* #endif */
    
    pm->gate_sel1         = pm_image->gate_sel1;
    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->gate_sel1, sizeof(pm->gate_sel1),"gate_sel1");
    /* #endif */
    
    pm->clk_start_sel     = pm_image->clk_start_sel;
    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->clk_start_sel, sizeof(pm->clk_start_sel),"clk_start_sel");
    /* #endif */
    
    pm->clk_start_sel1    = pm_image->clk_start_sel1;
    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->clk_start_sel1, sizeof(pm->clk_start_sel1),"clk_start_sel1");
    /* #endif */
    
    pm->clk_stop_sel      = pm_image->clk_stop_sel;
    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->clk_stop_sel, sizeof(pm->clk_stop_sel),"clk_stop_sel");
    /* #endif */
    
    pm->clk_stop_sel1     = pm_image->clk_stop_sel1;
    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->clk_stop_sel1, sizeof(pm->clk_stop_sel1),"clk_stop_sel1");
    /* #endif */
    

    pm->comp.stop_start   = pm_image->comp.stop_start;
    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->comp, sizeof(pm->comp),"comp");
    /* #endif */
    
    pm->pm_clk.stop_start = pm_image->pm_clk.stop_start;
    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->pm_clk, sizeof(pm->pm_clk),"pm_clk");
    /* #endif */
    
        /* Don't know what these are good for !?! */
    pm_image->w_empty5  = 0;
    pm_image->w_empty6  = 0;
    pm_image->w_empty_e = 0;

    /* Reset PM Combo specific registers */
    if (cur_pm_data_ptr->hardware & PM_COMBO_BOARD)
        {
        pm_image->enable_osc   = 0;
        pm_image->test_ref_sel = 0;
        pm_image->enable_dbl   = 1;
        pm_image->ev_seq_log   = 0;
        pm->enable_osc   = 0;
        pm_image->head_select =  cur_pm_data_ptr->cur_head - 1; /* For SPR LTXun14506 */  
        pm->head_select = pm_image->head_select;

        /* #if ! defined( SUN_TCOS ) */
        if( using_sim )
            pm_dump_reg(&pm->enable_osc, sizeof(pm->enable_osc),"enable_osc");
        /* #endif */
        pm->test_ref_sel = 0;
        /* #if ! defined( SUN_TCOS ) */
        if( using_sim )
            pm_dump_reg(&pm->test_ref_sel, sizeof(pm->test_ref_sel),"test_ref_sel");
        /* #endif */
        pm->enable_dbl   = 1;
        /* #if ! defined( SUN_TCOS ) */
        if( using_sim )
            pm_dump_reg(&pm->enable_dbl, sizeof(pm->enable_dbl),"enable_dbl");
        /* #endif */
        pm->ev_seq_log   = 0;
        /* #if ! defined( SUN_TCOS ) */
        if( using_sim )
            pm_dump_reg(&pm->ev_seq_log, sizeof(pm->ev_seq_log),"ev_seq_log");
        /* #endif */
        }
         
    /***********************/
    /* Reset clock gen hdw */
    /***********************/

    /* measure section is always shared */
    pm->clear_cntrs 
        = pm_image->clear_cntrs
            = 0;
    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->clear_cntrs, sizeof(pm->clear_cntrs),"clear_cntrs");
    /* #endif */
    
    pm->r2.w_cntrs_mode
        = pm_image->w_cntrs_mode
            = 0;
    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->r2.w_cntrs_mode, sizeof(pm->r2.w_cntrs_mode),"r2.w_cntrs_mode");
    /* #endif */
    
    shadow_ptr->clk_gen_meas.meas_source = 0;
    shadow_ptr->clk_gen_meas.meas_cycles = 0;
    shadow_ptr->clk_gen_meas.meas_count  = 0;
    shadow_ptr->clk_gen_meas.fgate       = 0;
    shadow_ptr->clk_gen_meas.meas_freq   = 0.0;

        /* Reset allotted clk_gen resources */

/****************************************************************************/
/*!!!!! first 2 are owned by all including clk_gen_ref                      */
/* so that this section is partially resetting the entire CLK_GEN board.    */
/* The DDS1, DDS2 and PLL hardware is not being reset at all!!!!!           */
/****************************************************************************/

    pm->r3.w_meas_sel
        = pm_image->w_meas_sel
            = 0;

    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->r3.w_meas_sel, sizeof(pm->r3.w_meas_sel),"r3.w_meas_sel");
    /* #endif */

    pm->r4.w_ext_ref_out
        = pm_image->w_ext_ref_out
            = 0;
    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        pm_dump_reg(&pm->r4.w_ext_ref_out, sizeof(pm->r4.w_ext_ref_out),"r4.w_ext_ref_out");
    /* #endif */
    
    if (allotted_resources.sw_s.clk_gen.s.cg_resources & PM_DDS1_RES_BIT)
        {
        init_dds_val (&pm_image->dds1);
        }
    if (allotted_resources.sw_s.clk_gen.s.cg_resources & PM_DDS2_RES_BIT)
        {
        init_dds_val (&pm_image->dds2);
        }
    if (allotted_resources.sw_s.clk_gen.s.cg_resources & PM_PLL_RES_BIT)
        {
        init_pll_val (&pm_image->pll);
        }

        /**********************************/
        /* Reset the event status shadows */
    for (clk = 0; clk < 6; clk++)
        {
        pm_image->event_status[clk] = 0;
        }

        /* Clear event ram */
    status = pm_all_clr(); /* does shadow_ptr->gate_status */

    cur_pm_dev_ptr->flt_code = status;

    DEBUG_CODE( if (debug_pm) )
        DEBUG_CODE( pr (P_LOG,"> PM: ...exiting pm_reset (0x%08lx)\n", cur_pm_dev_ptr->flt_code); )

    return (cur_pm_dev_ptr->flt_code);
    }                

/*-h- LWORD pm_set_register ()
 *
 * This function sets a pm register to the value specified in the action
 * packet.                   )
 *
 */
LWORD pm_set_register(VOID)
    {

    WORD *pm_registers;
    WORD register_number;
    WORD value;
    
    register_number = *((WORD *) pm_apk_ptr);
    pm_apk_ptr     += sizeof(WORD);
    value           = *((WORD *) pm_apk_ptr);
    pm_apk_ptr     += sizeof(WORD);

    if (register_number > (sizeof(PM_STRING)-sizeof(TM_STR))/sizeof(WORD))
        return(PM_BAD_REGISTER);

    pm_registers = (WORD *) cur_pm_ptr + sizeof(TM_STR)/sizeof(WORD);
        
    /* #if defined( SUN_TCOS ) */
    if( !using_sim )
        *(((WORD *) pm_registers + register_number)) = value;    
    /* #endif */

#ifdef DEBUG_ON
    if (debug_pm)
        pr (P_LOG,"> PM:  Register %d (offset %x) set to %x\n",register_number,
                (BYTE *) pm_registers + register_number - (BYTE *) cur_pm_ptr,
                value);
#endif

    return(STS_OK);

    }

/*-h- LWORD pm_read_register ()
 *
 * This function reads the contents of a PM register.
 */
LWORD pm_read_register (VOID)
    {
    FAST PM_READBACK_DATA_TYPE  *answer_ptr =  (cur_pm_data_ptr->readback_ptr);
    WORD *pm_registers;
    WORD register_number;

    register_number = *((WORD *)pm_apk_ptr);  
    pm_apk_ptr += sizeof(WORD);

    if (register_number > (sizeof(PM_STRING)-sizeof(TM_STR))/sizeof(WORD))
        return(PM_BAD_REGISTER);

    pm_registers = (WORD *) cur_pm_ptr + sizeof(TM_STR)/sizeof(WORD);
    
    /* #if defined( SUN_TCOS ) */
    if( !using_sim )
        answer_ptr->data.register_value = *((WORD *) pm_registers + register_number);    
    /* #else */
    else
        answer_ptr->data.register_value = register_number;    
    /* #endif */

#ifdef DEBUG_ON
    if (debug_pm)
        pr (P_LOG,"> PM:  Read PM register %d (offset %x)\n",register_number,
                (BYTE *) pm_registers + register_number - (BYTE *) cur_pm_ptr);
#endif    

    answer_ptr->size = sizeof(WORD);

    return (STS_OK);
    }       


/*-h- LWORD pm_sqa_mode(VOID)
 *
 *    This function, when called ( set internal_ltx_use_only pm_sqa mode on/off )
 *    gives the Pacemaker the ability to record register activity in a logfile
 *    which is used to create a record of register activity.
 */

LWORD pm_sqa_mode(VOID) {

/* #if ! defined( SUN_TCOS ) */
  
  TEXT pm_log_file[MAX_PNAME];

  if( !using_sim )
      return (STS_OK);
  /* so, doing some sqa work? */
  pm_sqa_mode_enabled =  *((WORD *)pm_apk_ptr);  


  /* ok , if you would like a log of register activity, we can do that. */
  if (pm_sqa_mode_enabled)
    {
       if (!pm_reg_log)
	 {
	   sprintf(pm_log_file,"%s", PM_REGISTER_LOGFILE);
	   pm_reg_log = fopen( pm_log_file, "w");  

	   if (pm_reg_log)
	     {
	       fprintf(pm_reg_log, "-- pm driver sqa mode enabled\n");
	       fflush(pm_reg_log);
	     }
	   else
	     pm_sqa_mode_enabled = FALSE;

#ifdef DEBUG_ON
    if (debug_pm)
      pr (P_LOG,"Warning! Could not open register log file, sorry.\n");
#endif
	 }
    }
  else
    {
      if(pm_reg_log)
	{

#ifdef DEBUG_ON
    if (debug_pm)
	  pr (P_LOG,"Umm..., sqa mode was already disabled you silly goose!\n");
#endif

	  fprintf(pm_reg_log,"--pm driver sqa mode disabled\n");
	  fflush(pm_reg_log);
	  fclose(pm_reg_log);
	  pm_reg_log = NULL;
	  pm_sqa_mode_enabled = FALSE;  
	}
    }


  /* #endif */
      return(STS_OK);
}









