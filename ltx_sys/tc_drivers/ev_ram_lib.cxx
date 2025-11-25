/*
 *   This source file is the property of LTX Corporation.
 *             Copyright 1984, LTX Corporation
 *
 *  Event_ram_lib contains the routines that perform the functions
 *                  which refer to pacemaker's event ram. 
 */
/*
 *  Revision History:
 *
 *  04-18-02    phu     Fixed a suspicious pointer cast in pm_evs_clr()
 *  12-10-91    FLB     Changed to be ANSI compliant.
 *  09-21-90    FLB     Changed access to data_space to handle changes made for
 *                          stored states.
 *  06-22-90    FLB     Added routine pm_gate_ev_clr so that a particular gating
 *                          event can be cleared when a start action packet is
 *                          processed.
 *  02-26-90    FLB     Changed from including <ltx_std.h> to "include/ltx_std.h"
 *                          per latest standards.
 *                      Added include for head_util.h, pm_status_page.h and pm_data.h 
 *                          since they are now needed.
 *                      Changed routines pm_ds_evt, pm_en_evt, pm_all_clr, pm_one_clr,
 *                          pm_int_tc, ev_star, and ev_stop 
 *                          to use the new global cur_pm_ptr and cur_pm_data_ptr rather 
 *                          than the globals image_ptr, reg_ptr, gate_stat and 
 *                          pm_listen which were deleted in support of multiple heads.
 *                      Added use of new definitions ALL_BDS, EVENT_BD and COUNTER_BD
 *                          where appropriate to clarify the code.
 *                      Changed routine pm_one_clr to static since it is only used here.
 */

#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/head_util.h"
#include "include/tc_gbl.h"
#include "include/tc_tm_ss.h"
#include "include/pm_defs.h"
#include "include/pm_status_page.h"
#include "include/pm_data.h"
#include "include/pm_opcodes.h"
#include "include/event_seq.h"
#include "include/status.h"
#include "include/pm_sts.h"
#include "include/align.hxx"
#include "include/pm_global_data.ph"
#include "include/ev_ram_lib.ph"


static LWORD pm_one_clr 
    (
    COUNT cnt,
    WORD *event
    );

/*-h- LWORD pm_ds_evt ()
 *
 * This function sets the variable which disables the pacemaker 
 * from decoding events.
 */
LWORD pm_ds_evt ( VOID )
    {
    cur_pm_data_ptr->shadow_ptr->listen_to_events = NO;

    return (STS_OK);
    }

/*-f- LWORD pm_en_evt ()
 *
 * This function sets the variable that enables the pacemaker 
 * to decode events.
 */
LWORD pm_en_evt ( VOID )
    {
    cur_pm_data_ptr->shadow_ptr->listen_to_events = YES;

    return (STS_OK);
    }

/*-h- LWORD pm_all_clr ()
 *   
 *  This function clears the contents of the event ram associated
 *  with and used by the pacemaker
 */
LWORD pm_all_clr ( VOID )
    {                                 
    FAST PM_SHADOW_TYPE *shadow_ptr = cur_pm_data_ptr->shadow_ptr;
    FAST PM_STRING         *pm         = cur_pm_ptr;
    FAST COUNT           cnt;                       


/* Diasble pacemaker from accessing event ram
 */
   pm->event_status[ALL_BDS] = shadow_ptr->cur_state.pm_image.event_status[ALL_BDS]
                            |= DS_RAM;

/* set counter to zero  and then fill ram with zeros 
 */
   for (pm->ed_ctr[ALL_BDS] = 0, cnt = ED_RAM_SIZE; cnt; cnt--)                               
       pm->ed_ram[ALL_BDS] = 0;
     
/* clear status information on event starting and stopping
 *  Note that this logic relies upon the fact that the gate_status is defined by
 *  8 words for start_evt and 8 words for stop_evt!
 */                              
    for (cnt = 8; cnt; cnt--)
	{
		shadow_ptr->cur_state.gate_status.start_evt[ cnt ] = 0;
		shadow_ptr->cur_state.gate_status.stop_evt[ cnt ] = 0;
	}
                           
   return (STS_OK);
   }

/*-h-LWORD pm_gate_ev_clr (gate_starts, gate_stops, cnt, events)
 *   
 *           WORD   gate_starts;- mask indicating gate start events to clear
 *           WORD   gate_stops; - mask indicating gate stop events to clear
 *      FAST COUNT  cnt;        - number of event locations to clear
 *      FAST WORD  *events;     - pointer to list of events to clear
 *   
 *  This function clears the indicated gating conditions from only 
 *  specific locations of the event rams associated with and used by the pacemaker.
 */
LWORD pm_gate_ev_clr 
    (
    WORD   gate_starts,
    WORD   gate_stops, 
    COUNT  cnt,      
    WORD  *events   
    )
    {                                 
    FAST PM_SHADOW_TYPE *shadow_ptr = cur_pm_data_ptr->shadow_ptr;
    FAST PM_STRING         *pm         = cur_pm_ptr;
    FAST WORD            g;
    FAST WORD            ev_ram;
    FAST WORD            ev_mask;

/* Setup mask to use on the event ram.
 */
    ev_mask = ~((gate_stops << 8) | gate_starts);

/* Diasble pacemaker from accessing event ram
 */
    pm->event_status[ALL_BDS] 
        = shadow_ptr->cur_state.pm_image.event_status[ALL_BDS]
            |= DS_RAM;

    for ( ; cnt; events++, cnt--)   
        {
        if (( !(*events)) || (*events > MAX_EVENT))
            return (PM_BAD_EVENT_NUM);

            /* Read event board ram  */                           
        pm->ed_ctr[EVENT_BD] = *events;  
        ev_ram               = pm->ed_ram[EVENT_BD];  

            /* Write event board     */
        pm->ed_ctr[EVENT_BD] = *events; 
        pm->ed_ram[EVENT_BD] = (ev_ram & ev_mask); 

            /* Read counter board ram*/
        pm->ed_ctr[COUNTER_BD] = *events;
        ev_ram                 = pm->ed_ram[COUNTER_BD];

            /* Write counter board   */
        pm->ed_ctr[COUNTER_BD] = *events;
        pm->ed_ram[COUNTER_BD] = (ev_ram & ev_mask);  

       /* clear status information on this event
        */                              
        for (g = 0; g < 8; g++)
            {
            if ((gate_starts & (1 << g)) != 0)
                {
                if (shadow_ptr->cur_state.gate_status.start_evt[g] == *events)
                    {
                    shadow_ptr->cur_state.gate_status.start_evt[g] = 0;
                    }
                }
            if ((gate_stops & (1 << g)) != 0)
                {
                if (shadow_ptr->cur_state.gate_status.stop_evt[g] == *events)
                    {
                    shadow_ptr->cur_state.gate_status.stop_evt[g] = 0;
                    }
                }
            }
        }
    return (STS_OK);
    }

/*-h-static LWORD pm_one_clr (cnt, event)
 *      COUNT cnt  ;   - number of locations to clear
 *      WORD *event;   - pointer to  events to clear
 *   
 *  This function clears only specific locations of the
 *  event rams associated with and used by the pacemaker.
 */
static LWORD pm_one_clr 
    (
    COUNT cnt,
    WORD *event
    )
    {                                 
    FAST PM_SHADOW_TYPE *shadow_ptr = cur_pm_data_ptr->shadow_ptr;
    FAST PM_STRING         *pm         = cur_pm_ptr;
    FAST WORD           *status; 
    FAST WORD            i;

/* Diasble pacemaker from accessing event ram
 */
    pm->event_status[ALL_BDS] = shadow_ptr->cur_state.pm_image.event_status[ALL_BDS]
                            |= DS_RAM;

    for ( ; cnt; event++, cnt--)   
        {
        if (( !(*event)) || (*event > MAX_EVENT))
            return (PM_BAD_EVENT_NUM);

        pm->ed_ctr[ALL_BDS] = *event;
        pm->ed_ram[ALL_BDS] = 0;
     
       /* clear status information on that event
        *  Note that this logic relies upon the fact that the gate_status is defined by
        *  8 words for start_evt and 8 words for stop_evt!
        */                              
        status = (WORD *)(&(shadow_ptr->cur_state.gate_status));
        for (i = 16; i; status++, i--)
            {
            if (*status == *event)
                *status = 0;
            }
        }
    return (STS_OK);
    }

/*-h- LWORD pm_evs_clr ()
 *   
 *  This function takes an action packet with a list of
 *  events to be cleared and turns it into information
 *  accepted by general clearing routine. 
 */
LWORD pm_evs_clr ( VOID )
    {                                 
    WORD *ptr;
    COUNT cnt;
             
    /* ptr    = (WORD *)(*(LWORD *)pm_apk_ptr); */
    if ((uintptr_t)pm_apk_ptr & (sizeof(uintptr_t) - 1))
        ptr = (WORD *)alignGetPtr(pm_apk_ptr);
    else
        ptr = (WORD *)(*(CAST_OK void* *)pm_apk_ptr);    
    cnt    = *ptr++;

/* update action packet pointer
 */
     pm_apk_ptr += sizeof(LWORD);

    return (pm_one_clr (cnt, ptr));
    }

/*-f- LWORD pm_ev_clr ()
 *   
 *  This function takes action packet data and turns it into 
 *  information accepted by general clearing routine. 
 */
LWORD pm_ev_clr ( VOID )
    {                                 

    FAST WORD *ptr;

    ptr    = (WORD *)pm_apk_ptr;            

/* update action packet pointer
 */
    pm_apk_ptr += sizeof(WORD);

    return ( pm_one_clr (1, ptr));
    }

/*-h- LWORD pm_int_tc ()
 *
 *   This function loads the appropriate event ram with 
 *   an 'interrupt the tc'  when this event is decoded.
 */
LWORD pm_int_tc ( VOID )
    {
    FAST PM_SHADOW_TYPE *shadow_ptr = cur_pm_data_ptr->shadow_ptr;
    FAST PM_STRING         *pm         = cur_pm_ptr;
    FAST WORD ev_num;
    FAST WORD ev_ram;                                           

    ev_num = *(WORD *)pm_apk_ptr;

/* update action packet pointer
 */
    pm_apk_ptr += sizeof(EVENT_CMD);

/* check for runtime error
 */
   if ((!ev_num) || (ev_num > MAX_EVENT))
       return (PM_BAD_EVENT_NUM);

/* Diasble pacemaker from accessing event ram
 */
   pm->event_status[ALL_BDS] = shadow_ptr->cur_state.pm_image.event_status[ALL_BDS]
                            |= DS_RAM;

/* Read contents of event ram
 */
    pm->ed_ctr[EVENT_BD]= ev_num; 
    ev_ram              = pm->ed_ram[EVENT_BD] & 0x3030;
                             
/* replace it with interrupt tc set
 */
    pm->ed_ctr[EVENT_BD] = ev_num; 
    pm->ed_ram[EVENT_BD] = INTERRUPT_TC | ev_ram;  

    return (STS_OK);
    }

/*-h- LWORD ev_star (gate_bit)
 *       WORD gate; -- Gate which is to be started
 *
 * This function does the set up necessary on the pace- 
 * maker to respond to a start on an event. 
 */
LWORD ev_star 
    (
    WORD gate_bit,  
    WORD number
    )
    {
    FAST PM_SHADOW_TYPE *shadow_ptr = cur_pm_data_ptr->shadow_ptr;
    FAST PM_STRING         *pm         = cur_pm_ptr;
    FAST PM_IMAGE_STR   *pm_image;
    FAST WORD           *status;
    FAST WORD            ev_ram;

    pm_image = &(shadow_ptr->cur_state.pm_image);       
 
/* Force stop gating to guarantee it has not been started  
 * then disable a start from clock lines and strobe a stop on
 * lines to be started as added protections
 */       
    pm_image->force.ss.stop |= gate_bit;
    pm->force.stop_start     = pm_image->force.stop_start
                            |= gate_bit;  
    pm->pm_clk.stop_start    = pm_image->pm_clk.stop_start
                            &= (~gate_bit);
    pm->comp.stop_start  = gate_bit << 8; 

/* Disable pacemaker from accessing ram so it can be setup
 */
   pm->event_status[ALL_BDS] = pm_image->event_status[ALL_BDS]
                            |= DS_RAM;

/* Read event board ram  */                           
    pm->ed_ctr[EVENT_BD] = number;  
    ev_ram               = pm->ed_ram[EVENT_BD];  

/* Write event board     */
    pm->ed_ctr[EVENT_BD] = number; 
    pm->ed_ram[EVENT_BD] = (ev_ram | gate_bit) & 0xB030; 
                            
/* Read counter board ram*/
    pm->ed_ctr[COUNTER_BD] = number;
    ev_ram                 = pm->ed_ram[COUNTER_BD];

/* Write counter board   */
    pm->ed_ctr[COUNTER_BD] = number;
    pm->ed_ram[COUNTER_BD] = (ev_ram | gate_bit) & 0xCFCF;  
                     
/*    Disable force stop placed on gates above   
 */                                     
    pm_image->force.ss.stop &= (~gate_bit);
    pm->force.stop_start     = pm_image->force.stop_start;

/* Update status information
 *  Note that this logic relies upon the fact that the gate_status is defined by
 *  8 words for start_evt and 8 words for stop_evt!
 */                              
    status = (WORD *)(&(shadow_ptr->cur_state.gate_status.start_evt[0]));
    for (; gate_bit; gate_bit >>= 1, status++)
        {
        if (gate_bit & BIT_SET)
            *status = number;
        }

    return (STS_OK);
    }

/*-h- LWORD ev_stop (gate_bit, number)
 *       WORD gate_bit; -- Gate to be stopped
 *
 * This function does the set up necessary on the pace- 
 * maker to respond to a stop on an event. 
 */
LWORD ev_stop 
    (
    WORD gate_bit,
    WORD number
    )
    {       
    FAST PM_SHADOW_TYPE *shadow_ptr = cur_pm_data_ptr->shadow_ptr;
    FAST PM_STRING         *pm         = cur_pm_ptr;
    FAST WORD           *status;
    FAST WORD            ev_ram;
    
    gate_bit <<= 8;

/* Disable pacemaker from accessing event ram
 */
   pm->event_status[ALL_BDS] = shadow_ptr->cur_state.pm_image.event_status[ALL_BDS]
                            |= DS_RAM;

/* Read event board ram  */                           
    pm->ed_ctr[EVENT_BD] = number;  
    ev_ram               = pm->ed_ram[EVENT_BD];  

/* Write event board     */
    pm->ed_ctr[EVENT_BD] = number; 

    if (ev_ram & INTERRUPT_TC)
         pm->ed_ram[EVENT_BD] = (ev_ram | gate_bit) & 0xB030; 
    else
         pm->ed_ram[EVENT_BD] = (ev_ram | gate_bit) & 0x3030; 
                            
/* Read counter board ram*/
    pm->ed_ctr[COUNTER_BD] = number;
    ev_ram                 = pm->ed_ram[COUNTER_BD];

/* Write counter board   */
    pm->ed_ctr[COUNTER_BD] = number;
    pm->ed_ram[COUNTER_BD] = (ev_ram | gate_bit) & 0xCFCF;  
                          
/* Update status information
 *  Note that this logic relies upon the fact that the gate_status is defined by
 *  8 words for start_evt and 8 words for stop_evt!
 */                              
    status = (WORD *)(&(shadow_ptr->cur_state.gate_status.stop_evt[0]));
    for (gate_bit >>= 8; gate_bit; gate_bit >>= 1, status++)
        {
        if (gate_bit & BIT_SET)
            *status = number;
        }                             
    return(STS_OK);
    }
