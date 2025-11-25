/*
 * pm_states.c    -- PaceMaker driver stored states support
 *
 *
 *   This source file is the property of LTX Corporation.
 *             Copyright 1986, LTX Corporation
 */
/*
 *  Revision History:
 *
 *  04-16-98    cheil   Changed load_clk_state and move_clk_state to load/store
 *                      PM Combo clock source info.
 *  12-10-91    FLB     Changed to be ANSI compliant.
 *  10-01-90    FLB     Corrected routine ev_node to return the pointer per design.
 *  09-24-90    FLB     Added routines store_gate_state, and load_gate_state as 
 *                          part of implementing stored states.
 *  09-21-90    FLB     Changed access to data_space to handle changes made for
 *                          stored states.
 *  06-08-90    FLB     Altered routine move_clk_state and load_clk_state to handle 
 *                          new fields tp_clk_starts and preload_pipes.
 *  03-19-90    FLB     Created module as part of muxed head project to allow the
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
#include "include/event_seq.h"
#include "include/status.h"
#include "include/pm_sts.h"
#include "include/tm_types.h"
#include "include/rrt.h"
#include "include/tc_util.h"

#include "include/pm_bidir.ph"
#include "include/pm_global_data.ph"  
#include "include/pm_ops.ph"
#include "include/tc_setdbg.ph"
#include "include/pm_states.ph"


/*
 * The following structure and definitiona are private to the routine which loads
 * the gating events.  It is used to reduce the amount of memory needed to handle
 * the event ram alterations while minimizing the amount of access needed to
 * modify the event ram.
 * A binary tree is kept to indicate which bits need to be removed from the ram
 * and which bits need to be added.  The tree is created on the stack and linked
 * together using array indeces rather than pointers to save space.  Index 0 is
 * used for a NULL pointer, and the root is found at index 1.
 */

typedef struct event_node
    {
    WORD    ev_num;
    WORD    rem_mask;
    WORD    add_mask;
    WORD    bef_node;
    WORD    aft_node;
    } EVENT_NODE;

#define START_EVT_BIT(c)    ( 1 << (c) )
#define STOP_EVT_BIT(c)     ((1 << (c)) << 8)


static EVENT_NODE *ev_node 
    (
    WORD        event,
    EVENT_NODE  ev_tree[],
    WORD       *last_node
    );

/*-h- LWORD load_clk_state(lines, shadow_ptr)
 * 
 * 
 */
LWORD load_clk_state
    (
    WORD            lines,
    PM_SSTATE_TYPE *state_ptr
    )
    {
    FAST PM_STRING         *pm          = cur_pm_ptr;
    FAST PM_IMAGE_STR   *pm_image    = &(cur_pm_data_ptr->shadow_ptr->cur_state.pm_image);
    FAST PM_IMAGE_STR   *st_image    = &(state_ptr->pm_image);
/*         PM_SHADOW_TYPE *shadow_ptr  = cur_pm_data_ptr->shadow_ptr;*/
         LWORD           status      = STS_OK;
    FAST LWORD           mask;
    FAST LWORD           clk;
         WORD            hg_mask;    /* high order gate mask */
         WORD            lg_mask;    /* low  order gate mask */
    
    lines &= PM_ALL_LINES_MASK; /* in case the compiler sends too many bits */

/* Disable output on counters while setting up gates
 */
    pm_image->disable.dis.gate   &= (~lines);
    pm_image->disable.dis.output |= lines;
    pm->disable.dis_output        = pm_image->disable.dis_output; 

/* Force stop gating to guarantee it has not been started
 */       
    pm_image->force.ss.stop  |= lines;
    pm_image->force.ss.start |= lines;
    pm->force.stop_start      = pm_image->force.stop_start;

/*   Strobe a stop on gate
 *      (added protection)
 */
    pm->comp.stop_start = lines << 8;

/* Disable loading of the counters being addressed.
 */
    pm_image->enable_load   &= (~(lines << 8));
    pm_image->enable_load   &= ~lines;
    pm->enable_load          = pm_image->enable_load;

/* Gates on clocks being addressed are now stopped.
 * Reset the connections on these clocks
 */
     
/*     Setup polarity 
 */
        /* create mask */
    mask = ((lines & PM_BIDIR_LINES_MASK) << 8) | lines;

        /* clear bits in current image */
    pm_image->polarity &= (WORD)~mask;

        /* set current image per state image */
    pm_image->polarity |= (WORD)(mask & st_image->polarity);

        /* load state into hardware */
    pm->polarity = pm_image->polarity;  

/* Set up dividers
 *        First determine connection mask
 */
    for (mask = 0, clk = 7; ((COUNT) clk) >= 0; clk--)
        {
            /* shift open space for this clock */
        mask = (mask << 4);
        if (lines & (1 << clk))
            {
                /* Indicate bits for this clock are significant */
                /*      (Each clock line mux uses 4 bits)       */

            mask |= 0x0F;
 
        /* place phase delay value into register to use as first delay
         */
            pm->divide[clk]       
                = pm_image->phase[clk]
                    = st_image->phase[clk];
            }
        } 
        /* clear bits to be affected */
    pm_image->clock_bus.all &= ~mask;
    pm_image->combo_src.all &= ~mask;

        /* setup new bit pattern */
    pm_image->clock_bus.all |= (st_image->clock_bus.all & mask);
    pm_image->combo_src.all |= (st_image->combo_src.all & mask);

        /* Write out clock bus info formatted above */
    pm->clock_bus.hw_sel.bidir  = pm_image->clock_bus.sw_sel.bidir ;
    pm->clock_bus.hw_sel.unidir = pm_image->clock_bus.sw_sel.unidir;
    pm->combo_src.hw_sel.bidir  = pm_image->combo_src.sw_sel.bidir ;
    pm->combo_src.hw_sel.unidir = pm_image->combo_src.sw_sel.unidir;

        /* Clock phase delay values into counters */                           
    pm->enable_load          = pm_image->enable_load | lines;
    pm->pulses               = lines;
    pm->enable_load          = pm_image->enable_load;

    /* Now that initial delay values have been loaded through the
     * divide register out to the counters we can load divide
     * value out to divide register.
     */
    for (clk = 0, mask = lines; mask; mask >>= 1, clk++)                  
        {
        if (mask & BIT_SET)
            {
            pm_image->divide[clk] = st_image->divide[clk];
            pm->divide[clk]       = pm_image->divide[clk] - 1;
            }
        }

/* Clocks are now setup again.
 *  Reset the gate muxes.
 */

        /* Set up gate select mask */
    for (mask = 0, clk = 7; ((COUNT) clk) >= 0; clk--)
        {
            /* shift open space for this clock */
        mask = (mask << 3);
        if (lines & (1 << clk))
            {
                /* Indicate bits for this clock are significant */
                /*      (Each clock line mux uses 3 bits)       */

            mask |= 0x07;
            }
        }
        /* cut the mask in two, one for each set of 12 bits */
    lg_mask = (WORD)(mask & 0x0FFF);
    hg_mask = (WORD)((mask >> 12) & 0x0FFF);

        /* Setup the current image correctly */
        /*      (each word uses 12 bits)     */
    pm_image->gate_sel  &= ~lg_mask;
    pm_image->gate_sel  |= st_image->gate_sel & lg_mask;

    pm_image->gate_sel1 &= ~hg_mask;
    pm_image->gate_sel1 |= st_image->gate_sel1 & hg_mask;

        /* load new gate select images */
    pm->gate_sel    = pm_image->gate_sel;
    pm->gate_sel1   = pm_image->gate_sel1;

/* Gate muxes are now setup again.
 *  Reset the gating logic.
 */
        /* gate select masks are same as those for the start and stop selects */
        /*  clear the current image, then put in the masked state's image     */

    pm_image->clk_start_sel  &= ~lg_mask;
    pm_image->clk_start_sel  |= (st_image->clk_start_sel  & lg_mask);
    pm_image->clk_start_sel1 &= ~hg_mask;
    pm_image->clk_start_sel1 |= (st_image->clk_start_sel1 & hg_mask);

    pm_image->clk_stop_sel   &= ~lg_mask;
    pm_image->clk_stop_sel   |= (st_image->clk_stop_sel  & lg_mask);
    pm_image->clk_stop_sel1  &= ~hg_mask;
    pm_image->clk_stop_sel1  |= (st_image->clk_stop_sel1 & hg_mask);

    pm_image->pm_clk.ss.start &= ~lines;
    pm_image->pm_clk.ss.start |= (st_image->pm_clk.ss.start & lines);
    pm_image->pm_clk.ss.stop  &= ~lines;
    pm_image->pm_clk.ss.stop  |= (st_image->pm_clk.ss.stop  & lines);

    /* If gate is to be started/stopped by another clock then information
     * for the mux is fully contained in the clk_st?_sel fields and the 
     * enabling for the mux is contained in the pm_clk.ss field.
     * If the gate is to be started/stopped by event, then the pm_clk.ss
     * field will contain the appropriate bit pattern for this, and the
     * event ram will already have the appropriate thing stored in the page
     * reserved for this head, so only the correct ram page need be selected
     * to complete this situation when muxing.
     * If the gate should be started/stopped by the TC then this information
     * is also contained in the fact that the fields indicate event control
     * but no control information is stored in the event ram.  So all that
     * is needed is to restore these fields and the correct ram page.
     * During a stored state load, the load_gate... routines below can be
     * used to ensure full event ram maintenance.
     * Starting the clocks by the TC must be redone by Cadence to ensure the
     * proper phase relationships are preserved.
     */
        /* Now load this information into the hardware */

    pm->clk_start_sel     = pm_image->clk_start_sel;
    pm->clk_start_sel1    = pm_image->clk_start_sel1;
    pm->clk_stop_sel      = pm_image->clk_stop_sel;
    pm->clk_stop_sel1     = pm_image->clk_stop_sel1;
    pm->pm_clk.stop_start = pm_image->pm_clk.stop_start;

/* restore directions of BI-DIR lines!
 */
    status = load_bidir_state (lines, state_ptr);

/* State of clocks now restored, allow them to function again
 */
        /* Undo the load disable placed on lines at start of routine */
    pm_image->enable_load    |= (st_image->enable_load & (lines << 8));
    pm_image->enable_load    |= (st_image->enable_load &  lines);
    pm->enable_load           = pm_image->enable_load;

        /* Disable force stop placed on lines at start of routine */
    pm_image->force.ss.stop  &= ~lines;
    pm_image->force.ss.start &= ~lines;
    pm_image->force.ss.stop  |= (st_image->force.ss.stop  & lines);
    pm_image->force.ss.start |= (st_image->force.ss.start & lines);
    pm->force.stop_start      = pm_image->force.stop_start;
                                          
        /* Reenable the gate disabled at start of routine */       
    pm_image->disable.dis.output &= ~lines;
    pm_image->disable.dis.gate   |= (st_image->disable.dis.gate   & lines);
    pm_image->disable.dis.output |= (st_image->disable.dis.output & lines);
    pm->disable.dis_output        = pm_image->disable.dis_output;
    
        /* preload pipelines which should be preloaded */
    pm_image->preload_pipes &= ~lines;
    preload_gate_pipeline (st_image->preload_pipes & lines);

        /* mark affected lines as not started by the test progam */
    pm_image->tp_clk_starts &= ~lines;

    return (status);
    }

/*-h- LWORD move_clk_state(lines, from_state_ptr, to_state_ptr)
 *
 *      FAST WORD            lines;
 *      FAST PM_SSTATE_TYPE *from_state_ptr;
 *      FAST PM_SSTATE_TYPE *to_state_ptr;
 *
 */
LWORD move_clk_state 
    (
    WORD            lines,
    PM_SSTATE_TYPE *from_state_ptr,
    PM_SSTATE_TYPE *to_state_ptr
    )
    {
    FAST WORD            clk;
    FAST LWORD           lmask      = 0;
    FAST WORD            sel1_mask  = 0;
    FAST WORD            sel_mask   = 0;

    lines &= PM_ALL_LINES_MASK; /* in case the compiler sends too many bits */
    
        /* first copy the counter values while creating bit masks */
    for (clk = 0; clk < PM_MAX_LINES; clk++)
        {
        if (lines & (1 << clk))
            {
            to_state_ptr->pm_image.divide[clk] = from_state_ptr->pm_image.divide[clk];
            to_state_ptr->pm_image.phase[clk]  = from_state_ptr->pm_image.phase[clk];

            lmask   |= (0x0F << (clk * 4));
            if (clk < 4)
                {
                sel1_mask |= (0x07 << (clk * 3));
                    /* move bidir line's state data into shadow area */
                cpw (sizeof(BIDIR_CLK_DATA_TYPE)
                        , &(from_state_ptr->bidir_clk_data[clk])
                        , &(to_state_ptr->bidir_clk_data[clk])
                    ) ;
                }
            else
                {
                sel_mask  |= (0x07 << ((clk - 4) * 3));
                }
            }
        }
    to_state_ptr->pm_image.clock_bus.all  &= ~lmask;
    to_state_ptr->pm_image.clock_bus.all  |= from_state_ptr->pm_image.clock_bus.all & lmask;    
    to_state_ptr->pm_image.combo_src.all  &= ~lmask;
    to_state_ptr->pm_image.combo_src.all  |= from_state_ptr->pm_image.combo_src.all & lmask;    

    to_state_ptr->pm_image.tp_clk_starts  &= ~lines;
    to_state_ptr->pm_image.tp_clk_starts
                |= from_state_ptr->pm_image.tp_clk_starts & lines;     

    to_state_ptr->pm_image.preload_pipes  &= ~lines;
    to_state_ptr->pm_image.preload_pipes
                |= from_state_ptr->pm_image.preload_pipes & lines;     

        /* now convert lmask into twin bit masks (one per byte) */
    lmask = lines | (lines << 8);

    to_state_ptr->pm_image.disable.dis_output &= (WORD) ~lmask;
    to_state_ptr->pm_image.disable.dis_output 
                |= from_state_ptr->pm_image.disable.dis_output & ((WORD) lmask);

    to_state_ptr->pm_image.gate_sel       &= ~sel_mask;
    to_state_ptr->pm_image.gate_sel       
                |= from_state_ptr->pm_image.gate_sel & sel_mask;     

    to_state_ptr->pm_image.gate_sel1      &= ~sel1_mask;
    to_state_ptr->pm_image.gate_sel1      
                |= from_state_ptr->pm_image.gate_sel1 & sel1_mask;

    to_state_ptr->pm_image.clk_start_sel  &= ~sel_mask;
    to_state_ptr->pm_image.clk_start_sel  
                |= from_state_ptr->pm_image.clk_start_sel & sel_mask;

    to_state_ptr->pm_image.clk_start_sel1 &= ~sel1_mask;
    to_state_ptr->pm_image.clk_start_sel1 
                |= from_state_ptr->pm_image.clk_start_sel1 & sel1_mask;

    to_state_ptr->pm_image.clk_stop_sel   &= ~sel_mask;
    to_state_ptr->pm_image.clk_stop_sel   
                |= from_state_ptr->pm_image.clk_stop_sel & sel_mask;

    to_state_ptr->pm_image.clk_stop_sel1  &= ~sel1_mask;
    to_state_ptr->pm_image.clk_stop_sel1  
                |= from_state_ptr->pm_image.clk_stop_sel1 & sel1_mask;

    to_state_ptr->pm_image.force.stop_start &= (WORD) ~lmask;
    to_state_ptr->pm_image.force.stop_start 
                |= from_state_ptr->pm_image.force.stop_start & ((WORD) lmask);

    to_state_ptr->pm_image.enable_load    &= (WORD) ~lmask;
    to_state_ptr->pm_image.enable_load    
                |= from_state_ptr->pm_image.enable_load & ((WORD) lmask);

    to_state_ptr->pm_image.polarity       &= (WORD) ~lmask;
    to_state_ptr->pm_image.polarity       
                |= from_state_ptr->pm_image.polarity & ((WORD) lmask);

    to_state_ptr->pm_image.pm_clk.stop_start &= (WORD) ~lmask;
    to_state_ptr->pm_image.pm_clk.stop_start
                |= from_state_ptr->pm_image.pm_clk.stop_start & ((WORD) lmask);

    return (STS_OK);
    }


/*-h- LWORD store_clk_state(lines, state_ptr)
 *
 *      WORD            lines;
 *      PM_SSTATE_TYPE *state_ptr;
 *
 */
LWORD store_clk_state 
    (
    WORD            lines,
    PM_SSTATE_TYPE *state_ptr
    )
    {
    move_clk_state(lines, &(cur_pm_data_ptr->shadow_ptr->cur_state), state_ptr);
    return (STS_OK);
    }

/*-p-
 *  The following routines are used to modify the event ram for restoring the
 *  gating events needed for a particular state.  The gates themselves are setup
 *  when the 'clk_state' is restored, the following deal only with the event ram.
 */
/*-f- LWORD store_gate_state(lines, state_ptr)
 *
 *      WORD            lines;
 *      PM_SSTATE_TYPE *state_ptr;
 *
 *  This routine is used to store the gate event state information.
 */
LWORD store_gate_state 
    (
    WORD            lines,
    PM_SSTATE_TYPE *state_ptr
    )
    {
    FAST PM_SSTATE_TYPE *cur_state_ptr = &(cur_pm_data_ptr->shadow_ptr->cur_state);
    FAST WORD            clk;

    lines &= PM_ALL_LINES_MASK; /* in case the compiler sends too many bits */
    
        /* first copy the counter values while creating bit masks */
    for (clk = 0; clk < PM_MAX_LINES; clk++)
        {
        if (lines & (1 << clk))
            {
            state_ptr->gate_status.start_evt[clk] 
                                        = cur_state_ptr->gate_status.start_evt[clk];
            state_ptr->gate_status.stop_evt [clk] 
                                        = cur_state_ptr->gate_status.stop_evt [clk];
            }
        }
    return (STS_OK);
    }



/*-h- static EVENT_NODE *ev_node (event, ev_tree, last_node)
 *
 *      WORD        event;    
 *      EVENT_NODE  ev_tree[];
 *      WORD       *last_node;
 *
 * This routine is used to load the gate event state.  It is not needed when muxing
 * because the event ram is paged such that it is automatically restored when the
 * correct page is restored.
 */
static EVENT_NODE *ev_node 
    (
    WORD        event,
    EVENT_NODE  ev_tree[],
    WORD       *last_node
    )
    {
    FAST WORD   cur_node  = 1;
    FAST WORD   prev_node = 0;
         BOOL   done      = NO;
    
    while (!done)
        {
        if (ev_tree[cur_node].ev_num < event)
            {
            if (ev_tree[cur_node].ev_num == 0)
                {
                done = YES;
                }
            else
                {
                prev_node = cur_node;
                cur_node  = ev_tree[cur_node].aft_node;
                }
            }
        else if (ev_tree[cur_node].ev_num > event)
            {
            prev_node = cur_node;
            cur_node  = ev_tree[cur_node].bef_node;
            }
        else    /* (ev_num == event) */
            {
            done = YES;
            }
        }
    if (ev_tree[cur_node].ev_num == 0)
        {                           /* add new node to tree */
        cur_node = ++(*last_node);
        ev_tree[cur_node].ev_num   = event;
        ev_tree[cur_node].rem_mask = 0xffff;
        ev_tree[cur_node].add_mask = 0;
        ev_tree[cur_node].bef_node = 0;
        ev_tree[cur_node].aft_node = 0;
        
        if (prev_node != 0)
            {
            if (ev_tree[prev_node].ev_num < event)
                {
                ev_tree[prev_node].aft_node = cur_node;
                }
            else
                {
                ev_tree[prev_node].bef_node = cur_node;
                }
            }
        }
    return (&(ev_tree[cur_node]));
    }

/*-h- LWORD load_gate_state(lines, shadow_ptr)
 * 
 * 
 */
LWORD load_gate_state
    (
    WORD            lines,
    PM_SSTATE_TYPE *state_ptr
    )
    {
    FAST PM_STRING         *pm            = cur_pm_ptr;
    FAST PM_SSTATE_TYPE *cur_state_ptr = &(cur_pm_data_ptr->shadow_ptr->cur_state);
    FAST EVENT_NODE     *evt_node;
         EVENT_NODE      ev_tree[(4 * PM_MAX_LINES) + 1];
         WORD            last_node;
    FAST WORD            ev_num;
    FAST WORD            ev_ram;
         LWORD           status        = STS_OK;
    FAST WORD            clk;
    FAST WORD            node;
    
    lines &= PM_ALL_LINES_MASK; /* in case the compiler sends too many bits */

        /* initialize the event tree */
    ev_tree[0].ev_num   = ev_tree[1].ev_num   = 0;
    ev_tree[0].bef_node = ev_tree[1].bef_node = 0;
    ev_tree[0].aft_node = ev_tree[1].aft_node = 0;
    last_node = 0;

    for (clk = 0; clk < PM_MAX_LINES; clk++)
        {
        if (lines & (1 << clk))
            {
            if (cur_state_ptr->gate_status.start_evt[clk] != 0)
                {
                evt_node = ev_node (cur_state_ptr->gate_status.start_evt[clk]
                                                            , ev_tree, &last_node);
                evt_node->rem_mask &= ~START_EVT_BIT(clk);
                cur_state_ptr->gate_status.start_evt[clk] = 0;
                }
            if (cur_state_ptr->gate_status.stop_evt[clk] != 0)
                {
                evt_node = ev_node (cur_state_ptr->gate_status.stop_evt[clk]
                                                            , ev_tree, &last_node);
                evt_node->rem_mask &= ~STOP_EVT_BIT(clk);
                cur_state_ptr->gate_status.stop_evt[clk] = 0;
                }
            if (state_ptr->gate_status.start_evt[clk] != 0)
                {
                evt_node = ev_node (state_ptr->gate_status.start_evt[clk]
                                                            , ev_tree, &last_node);
                evt_node->add_mask |= START_EVT_BIT(clk);
                cur_state_ptr->gate_status.start_evt[clk] 
                            = state_ptr->gate_status.start_evt[clk];
                }
            if (state_ptr->gate_status.stop_evt[clk] != 0)
                {
                evt_node = ev_node (state_ptr->gate_status.stop_evt[clk]
                                                            , ev_tree, &last_node);
                evt_node->add_mask |= STOP_EVT_BIT(clk);
                cur_state_ptr->gate_status.stop_evt[clk] 
                            = state_ptr->gate_status.stop_evt[clk];
                }
            }
        }
/* Disable pacemaker from accessing event ram
 */
    pm->event_status[ALL_BDS] 
        = cur_state_ptr->pm_image.event_status[ALL_BDS]
            | DS_RAM;

    for (node = 1; node <= last_node; node++)
        {
        ev_num = ev_tree[node].ev_num;

            /* Read event board ram  */                           
        pm->ed_ctr[EVENT_BD] = ev_num;  
        ev_ram               = pm->ed_ram[EVENT_BD];  

            /* Write event board     */
        pm->ed_ctr[EVENT_BD] = ev_num; 
        pm->ed_ram[EVENT_BD] = ((ev_ram & ev_tree[node].rem_mask) | ev_tree[node].add_mask);

            /* Read counter board ram */
        pm->ed_ctr[COUNTER_BD] = ev_num;
        ev_ram                 = pm->ed_ram[COUNTER_BD];

            /* Write counter board   */
        pm->ed_ctr[COUNTER_BD] = ev_num;
        pm->ed_ram[COUNTER_BD] = ((ev_ram & ev_tree[node].rem_mask) | ev_tree[node].add_mask);
        }
/* Allow pacemaker to access event ram if it was
 */
    pm->event_status[ALL_BDS] 
        = cur_state_ptr->pm_image.event_status[ALL_BDS];

    return (status);
    }

