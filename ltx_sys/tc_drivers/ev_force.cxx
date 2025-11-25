/*
 *  ev_force.c -- supports the force_event action packet.
 *
 *
 *   This source file is the property of LTX Corporation.
 *             Copyright 1984, LTX Corporation
 *
 *
 *  Revision History:
 *  
 *  12-10-91    FLB     Changed to be ANSI compliant.
 *  09-21-90    FLB     Changed access to data_space to handle changes made for
 *                          stored states.
 *  06-26-90    FLB     Changed mask used in force_ev from 0xFF10 to 0xFF80 so that
 *                          all 127 events are legal rather than having odd multiples
 *                          of 16 events being illegal.
 *  02-26-90    FLB     Changed from including <ltx_std.h> to "include/ltx_std.h"
 *                          per latest standards.
 *                      Added include for head_util.h, pm_status_page.h and pm_data.h 
 *                          since they are now needed.
 *                      Changed routine force_ev from public to static since it is
 *                          only used by the action packet routine pm_gen_evt.
 *                      Changed routine force_ev to use the new globals cur_pm_ptr and
 *                          cur_pm_data_ptr rather than the globals image_ptr, reg_ptr and pm_listen
 *                          which were deleted to allow support of multiple heads.
 *                      Added use of new definitions ALL_BDS, EVENT_BD and COUNTER_BD
 *                          where appropriate to clarify the code.
 */
#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/head_util.h"
#include "include/tc_tm_ss.h"
#include "include/pm_defs.h"
#include "include/pm_status_page.h"
#include "include/pm_data.h"
#include "include/event_seq.h"
#include "include/status.h"
#include "include/pm_sts.h"  
#include "include/tc_gbl.h"

#include "include/pm_global_data.ph"
#include "include/ev_force.ph"

static LWORD force_ev 
    (
    FAST WORD event 
    );

/*-h- static LWORD force_ev (event)
 *       WORD event; - event number to be forced onto bus
 *
 * This routine forces an event number on the event bus.
 */
static LWORD force_ev 
    (
    FAST WORD event 
    )
    {
    FAST PM_SHADOW_TYPE *shadow_ptr = cur_pm_data_ptr->shadow_ptr;
    FAST PM_STRING         *pm         = cur_pm_ptr;

    if ((!event) || (event & 0xFF80))
        return (PM_BAD_EVENT_NUM);
    else
        event <<= 8;

/* Disable bus and write event number on bus
 */
    pm->event_status[ALL_BDS] = DISABLE_ALU;
    pm->evi.event_inst  = event;

    if (shadow_ptr->listen_to_events)                                            
        { 
        pm->event_status[ALL_BDS]   = DISABLE_ALU | DS_RAM;   
        pm->event_status[EVENT_BD]  = DISABLE_ALU | DS_RAM 
                                                  | FORCE_3 | MS1_MODE | READ_RAM; 
        pm->event_status[EVENT_BD]  = DISABLE_ALU | FORCE_3 | MS1_MODE | READ_RAM;
        pm->event_status[EVENT_BD]  = DISABLE_ALU | FORCE_3 | MS1_MODE | READ_RAM 
                                        | EN_DECODER | EN_EVENT_GEN;
        pm->event_status[COUNTER_BD]= 0;
        pm->event_status[COUNTER_BD]= EN_DECODER; 
        }
    else
        {
        pm->event_status[ALL_BDS] = DISABLE_ALU | FORCE_3 | MS1_MODE | EN_EVENT_GEN | DS_RAM;
        }

/* pulse a start
 */                  
    pm->pulses  = EVENT_SEQ_START;
                                        
/* Clear event sequencer start and stop interrupts
 *  if no interrupt was generated purposely by this event for the TC
 */
    if (!(pm->r_status  &  EVENT_INT))
        pm->pulses = INT_CLEAR;
     
/*  Disable bus and remove force and clear status
 */
    pm->event_status[ALL_BDS] = DISABLE_ALU;   
    pm->event_status[ALL_BDS] = shadow_ptr->cur_state.pm_image.event_status[ALL_BDS]; 
                   
    return (STS_OK);
    }

/*-f-LWORD pm_gen_evt()
 *
 *  This routne is ltx21 compiler entry for forcing events
 */
LWORD pm_gen_evt ( VOID )
    {
    FAST WORD event;
   
    event = *(WORD *)pm_apk_ptr;
    pm_apk_ptr += sizeof(WORD);   

    if ((!event) ||  (event >= MAX_EVENT))
        return (PM_BAD_EVENT_NUM);    
    else
        return (force_ev(event));
    }

