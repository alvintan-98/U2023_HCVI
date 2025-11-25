/*
 *   This source file is the property of LTX Corporation.
 *             Copyright 1985, LTX Corporation
 *
 *  event_seq_lib.c --  contains the routines that perform the functions
 *                      which refer to the event sequencer with the exception of
 *                      code generation. 
 */
/*
 *  Revision History:
 *
 *  12-04-02    son     Alignment project: removed TCOS-related codes
 *  04-08-02    phud    Added CAST_OK to TM_ALLOT_MEM_T * pointer conversion.
 *  12-10-91    FLB     Changed to be ANSI compliant.
 *  12-09-91    FLB     Moved object pm_stop from here to event_seq_lib so that it can
 *                          be exported while continuing to be private to the PM driver.
 *  10-23-91    FLB     Changed s_time from LWORD to FLOAT since that is what is in
 *                          the START_ES_CMD's time field and that is what the
 *                          start_timer routine needs.
 *                      Altered routine pm_wait to use pm_es_abort when a timeout 
 *                          occurs in order to halt the timeline, and to only
 *                          perform the timeline stopping if !intp_err so that
 *                          the timeline will continue to run when ^Q is issued from
 *                          the debugger.
 *  10-14-91    FLB     Altered routines start_seq, pm_wait and pm_es_start such that 
 *                          start_seq no onger starts the timer, but pm_es_start
 *                          saves the timeout value and pm_wait controls the timer.
 *  01-22-91    AMM     Added statics 'init_tl[]' and 'init_tl_fp[]' for use as a
 *                          default timeline and a function packet to execute
 *                          the default timeline when 'pm_allot_mem' is called.
 *                      Addded use of local 'apptr_hold' in 'pm_allot_mem' to achieve
 *                          the function packet operation above.
 *                      Added use of external function 'pm_ld_seq' to 'pm_allot_mem'
 *                          to load the default timeline.
 *                      Added 'include/event_seq.h' since it is now needed.
 *  10-23-90    AMM     Changed pm_dis_rest to return LWORD instead of VOID since
 *                          VOID is an illegal return type in ANSI
 *  09-27-90    AMM     Added macro calls to conditionaly compile debug code for final configuration
 *                          Added tc_dbg_macros.h to include list
 *  09-21-90    FLB     Changed access to data_space to handle changes made for
 *                          stored states.
 *  06-07-90    FLB     Added 'ifdefTCOS' to routine pm_wait so that the simulator
 *                          would not hang waiting for the pm_stop interrupt which
 *                          will never occur.
 *  04-02-90    FLB     Changed global es_begin_addr from static to so that
 *                          it can be set in the init_seq_code routine where it is
 *                          actually established.
 *  03-28-90    FLB     Added routine pm_allot_mem which required the additional
 *                          include of global_opcodes.h.
 *  03-13-90    FLB     Changed routine pm_es_init from calling init_code to
 *                          merely resetting the load_addr since the new equivalent
 *                          to init_code may alter data which another head depends
 *                          upon.  Since the code generator now does bounds checking
 *                          while loading the event sequencer, resetting the next
 *                          load_addr should be the only thing which is needed.
 *  02-26-90    FLB     Changed from including <ltx_std.h> to "include/ltx_std.h"
 *                          per latest standards.
 *                      Added include for head_util.h, pm_status_page.h and pm_data.h 
 *                          since they are now needed.
 *                      Changed objects addr and s_time from to static
 *                          since they are only used here.
 *                      Changed object wait from global to a local in
 *                          routine pm_es_start and moved the 'wait' logic from
 *                          start_seq to there since there is no need to perform
 *                          this wait in a routine called from an interrupt handler.
 *                      Added static global es_begin_addr and changed addr to 
 *                          es_jump_addr to clarify the code and export the knowledge
 *                          of where to place the begining address when called from
 *                          the interrupt handler.
 *                      Changed all routines 
 *                          to use the new globals cur_pm_ptr and cur_pm_data_ptr 
 *                          rather than the globals image_ptr, reg_ptr, gate_stat, 
 *                          pm_data, pm_listen, start_addr, and load_addr 
 *                          which were deleted in support of multiple heads.
 *                      Added use of new definitions ALL_BDS, EVENT_BD and COUNTER_BD
 *                          where appropriate to clarify the code.
 *                      Changed addr validation in routine pm_es_start
 *                          from
 *                              if ((addr > ES_RAM_SIZE ) || (addr > load_addr))
 *                          to
 *                              if ((addr < shadow_ptr->start_addr) || (addr >= shadow_ptr->load_addr))
 *                          to ensure that the sequence for the other head is not
 *                          accessed.
 *                          Also addr is now assigned shadow_ptr->start_addr rather
 *                          then start_addr+2.
 */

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
#include "include/pm_macros.h"
#include "include/event_seq.h"
#include "include/status.h"
#include "include/pm_sts.h"
#include "include/global_opcodes.h"
#include "include/tc_sts.h"
#include "include/event_seq.h"

#include "include/event_seq_cd.ph"
#include "include/pm_global_data.ph"
#include "include/tc_setdbg.ph"
#include "include/event_seq_lib.ph"
#include "include/pm_drvr.ph"
#include "include/tc_pr.h"

#include "include/tmid.h"

#include "include/tc_main.ph"

#include "include/tc_timer_lib.ph"


/* 'es_begin_addr', 'es_jump_addr' and 's_time' are passed from pm_es_start() to 
 * seq_start() as globals (instead of passing them as parameters) because when 
 * restart is desired, seq_start() will be called from pm_int_svc(), when this data
 * is no longer available.
 */
 BOOL    restart_flag  = NO; /* indicates restart-clause in start pm-stmt */
static WORD    es_jump_addr  = 0;  /* addr where the sequence starts */
static FLOAT   s_time        = 0;  /* least maximum time for sequence to run */
 WORD    es_begin_addr = 0;  /* addr where the sequence start is placed */

static LWORD   init_tl[]     =     /* initial timeline                       */
                                {   /*----------------------------------------*/
                                       TL_1MS_WAIT            , /* wait 1ms   */
                                       EOR                      /* end of run */
                                };  /*----------------------------------------*/
                                                                                
static LWORD   init_tl_fp[]  =     /* function packet used to init timeline  */
                                {   /*----------------------------------------*/
                                       NO                     , /* addr of tl */
                                       NO                     , /* return id? */
                                       NO                       /* ans type   */
                                };  /*----------------------------------------*/

/* Set by interrupt routine when pacemaker is stopped.
 */
LWORD pm_stop     = NO ;
extern BOOL using_sim;

/*-h- LWORD pm_es_init()
 *
 *  This function resets the contents of the event sequencer to 
 *  its default state 
 */
LWORD pm_es_init ( VOID )
    {
    FAST PM_SHADOW_TYPE *shadow_ptr = cur_pm_data_ptr->shadow_ptr;

    shadow_ptr->load_addr = shadow_ptr->start_addr;
    
    return (STS_OK);
    }

/*-h- LWORD pm_allot_mem()
 *
 *  This function resets the timeline memory allotment for the current head.
 */
LWORD pm_allot_mem ( VOID )
    {
    FAST PM_DATA_SPACE_TYPE *pm_data_ptr = cur_pm_data_ptr;
    FAST PM_SHADOW_TYPE     *shadow_ptr  = cur_pm_data_ptr->shadow_ptr;
    FAST WORD                mem_req;
         TM_ALLOT_MEM_T     *ptr;
    FAST LWORD               status = STS_OK;
    FAST WORD                tot_mem;
    FAST WORD                amt_mem;   /* amount of memory (temp calc results) */
    FAST BYTE               *apptr_hold; 

    Announce_PM_OP("pm_allot_mem");

    /* I THINK the cast below is ok because TM_ALLOT_MEM_T is word aligned
       naturally and pm action is word aligned by design. */
    ptr    = (CAST_OK TM_ALLOT_MEM_T *)pm_apk_ptr;
    pm_apk_ptr += sizeof(TM_ALLOT_MEM_T);

        /* compute the total amount of timeline memory available */
    tot_mem = (pm_data_ptr->timeline_mem_end - pm_data_ptr->timeline_mem_start);

        /* compute the amount of memory being requested */
    mem_req = MEM_ALLOTMENT(tot_mem, ptr->mem_pct);
    
        /* remove the current allotment from the total allotted to all heads */
    amt_mem = (shadow_ptr->last_addr - shadow_ptr->start_addr);
    pm_data_ptr->timeline_mem_used -= amt_mem;

        /* compute the new total to be used by all heads */
    amt_mem = mem_req + pm_data_ptr->timeline_mem_used;
    
    DEBUG_CODE( if (DBG_PM_RESOURCES) )
        DEBUG_CODE( pr (P_LOG,"    : allocating (%d/%d)%% of %d yields %d requested making %d total in use.\n", ptr->mem_pct, (ALLOT_MEM_PCT_BASE/100), tot_mem, mem_req, amt_mem); )

        /* check that the total to be used does no exceed the total available */
    if (amt_mem > tot_mem)
        {
        status = PM_SEQ_OUT_OF_MEM;
        }
    else
        {
        status = STS_OK;
        pm_data_ptr->timeline_mem_used = amt_mem;

            /* initialize timeline boundary addresses */

        if (pm_data_ptr->cur_head == 1) /* HEAD 1? */
            {
            shadow_ptr->last_addr
                        = pm_data_ptr->timeline_mem_start + mem_req;
            }
        else if (pm_data_ptr->cur_head == 2) /* HEAD 2? */
            {
            shadow_ptr->start_addr
                        = pm_data_ptr->timeline_mem_end - mem_req;
            }
        else if (pm_data_ptr->cur_head == NO_HEAD) /* NO_HEAD? */
            {
            return (TC_NO_ACT_HEAD);
            }
        else    /* error: not setup for more than 2 heads yet!!! */
            {
            return (TC_BAD_HEAD_CT);
            }
        shadow_ptr->load_addr = shadow_ptr->start_addr;

    DEBUG_CODE( if (DBG_PM_TIMELINES) )
        DEBUG_CODE( pr (P_LOG,"    : Setting up default timeline.\n"); )
        apptr_hold = pm_apk_ptr;
        init_tl_fp[0] = (LWORD)init_tl;
        pm_apk_ptr = (BYTE *)init_tl_fp;
        pm_ld_seq();
        pm_apk_ptr = apptr_hold;
        }
    return (status);
    }

/*-h- LWORD pm_es_start ()
 * 
 *  This function will do the setup on the event sequencer 
 *  and start the event sequencer. Timeline id is in 
 *  reality the beginning address of this sequence.  If passed 
 *  in, it will be used otherwise it starts at the start_addr. 
 */
LWORD pm_es_start ( VOID )
    {
    FAST PM_SHADOW_TYPE *shadow_ptr = cur_pm_data_ptr->shadow_ptr;
    START_ES_CMD   ptr ;
    LWORD           status;

    memcpy(&ptr, pm_apk_ptr, sizeof(START_ES_CMD));
    
    Announce_PM_OP("pm_es_start");

    pm_apk_ptr += sizeof(START_ES_CMD); 

    restart_flag = ptr.restart;

    DEBUG_CODE( if (DBG_PM_TIMELINES) )
        {
        DEBUG_CODE( pr (P_LOG,"   : continue     = %s\n", (ptr.cont ? "Y" : "N")); )
        DEBUG_CODE( pr (P_LOG,"   : timeout      =  %9.1g\n", ptr.time); )
        DEBUG_CODE( pr (P_LOG,"   : restart_flag = 0x%08x\n", restart_flag); )
        DEBUG_CODE( pr (P_LOG,"   : start_id     = 0x%08lx\n", ptr.id); )
        DEBUG_CODE( pr (P_LOG,"   : start_addr   = 0x%08x\n", shadow_ptr->start_addr); )
        DEBUG_CODE( pr (P_LOG,"   : load_addr    = 0x%08x\n", shadow_ptr->load_addr); )
        }
     
    if (ptr.id)                  
       es_jump_addr = (WORD)(ptr.id);
    else
       es_jump_addr = shadow_ptr->start_addr;

        /* It has been recognized that the check below should no allow
         * id = load_addr but the version of the driver prior to muxing
         * did allow this.  The reason it must be allowed is that both
         * versions reset the load_addr when a RESET_PM occurs and a great
         * deal of Cadence programs use RESET PM liberally.  This was
         * discovered because the th_connect_ck tripped over the problem.
         */
    if ((es_jump_addr < shadow_ptr->start_addr ) || (es_jump_addr > shadow_ptr->load_addr))
       status = PM_SEQ_BAD_ID;
    else
        {
        if (ptr.time > 0) 
            {
            s_time = ptr.time;
            }
        else             
            {
            s_time = SYS_MAX_TIME;
            }
        status = seq_start ();
        if ((status == STS_OK) && (ptr.cont))
            status = pm_wait(); /* if started ok then honor the wait flag */
        }
    return (status);
    } 

/*-f- LWORD seq_start ()             
 * 
 *  This function will do the setup on the event sequencer 
 *  and start the event sequencer.
 */ 

LWORD seq_start ( VOID )
    {
    FAST PM_STRING         *pm         = cur_pm_ptr;
    FAST PM_IMAGE_STR   *pm_image   = &(cur_pm_data_ptr->shadow_ptr->cur_state.pm_image);
    FAST PM_SHADOW_TYPE *shadow_ptr = cur_pm_data_ptr->shadow_ptr;

/* give a stop pulse and disable event bus
 */    
    /* #ifdef SUN_TCOS */
    if( !using_sim )
        {
   load_pm_val( &pm->pulses, EVENT_SEQ_STOP );           
   load_pm_val( &pm->pulses, INT_CLEAR );
        }
    /* #else */
    else
        {
   pm->pulses = EVENT_SEQ_STOP;           
   pm->pulses = INT_CLEAR;
        }
    /* #endif */
                             
/* Doctor second jump so that it jumps to proper sequence start 
 * address
 */                            
    /* #ifdef SUN_TCOS */
    if( !using_sim )
        {
    load_pm_val( &pm->event_status[ALL_BDS], DISABLE_ALU ); 
    load_pm_val( &pm_image->event_status[ALL_BDS], DISABLE_ALU ); 

    load_pm_val( &pm->es_ctr, es_begin_addr + 1 );
    load_pm_val( &pm->es_ram.data, es_jump_addr );
        }
    /* #else */
    else
        {
    pm->event_status[ALL_BDS]
            =  pm_image->event_status[ALL_BDS]
                    = DISABLE_ALU; 

    pm->es_ctr       = es_begin_addr + 1;
    pm->es_ram.data  = es_jump_addr;
        }
    /* #endif */
    
/* load counter with address of timeline start routine.
 */
    /* #ifdef SUN_TCOS    */
    if( !using_sim )
        {
    load_pm_val( &pm->es_ctr, es_begin_addr );

    pm_image->event_status[ALL_BDS] |= RUN_ON;
    load_pm_val( &pm->event_status[ALL_BDS], pm_image->event_status[ALL_BDS] );
        }
    /* #else */
    else
        {
    pm->es_ctr = es_begin_addr;

    pm->event_status[ALL_BDS] = pm_image->event_status[ALL_BDS] |= RUN_ON;
        }
    /* #endif */

/* Single step 2910a
 */
    /* #ifdef SUN_TCOS */
    if( !using_sim )
        load_pm_val( &pm->ss_10a, 0 );
    /* #else */
    else
        pm->ss_10a  = 0;
    /* #endif */


/* Enable 2910a and event bus
 */
    if (shadow_ptr->listen_to_events)
        pm_image->event_status[ALL_BDS] |= EN_DECODER;
    /* #ifdef SUN_TCOS */
    if( !using_sim )
        {
    pm_image->event_status[ALL_BDS] |= (ENABLE_CTR | EN_EVENT_GEN);      
    load_pm_val(  &pm->event_status[ALL_BDS], pm_image->event_status[ALL_BDS] );
        }
    /* #else */
    else
        {
    pm->event_status[ALL_BDS] = pm_image->event_status[ALL_BDS] |= (ENABLE_CTR | EN_EVENT_GEN);
        }
    /* #endif */
/* clear stop indicator
 */
    pm_stop = NO;
                                    

/*   Clear interrupt mask 
 */
    /* #ifdef SUN_TCOS */
    if( !using_sim )
        {
    load_pm_val( &pm->tm_regs.int_mask, 0 );
        }

    /* #else */
    else
        pm->tm_regs.int_mask = 0;      
    /* #endif */


/*  Give start pulse
 */                  
    /* #ifdef SUN_TCOS */
    if( !using_sim )
        {
    load_pm_val( &pm->pulses, EVENT_SEQ_START );
        }
    /* #else */
    else
        pm->pulses = EVENT_SEQ_START;
    /* #endif */
    return (STS_OK);
    }                   

/*-h- LWORD pm_dis_rest()
 *
 * This routine disables the possibility of restart for the timelines.
 * The possibility of restart is set up by the "start pm ... with restart"
 * in the pm_es_start() routine.
 */
LWORD pm_dis_rest ( VOID )
    {
    restart_flag = NO ; 

    DEBUG_CODE( if (debug_pm) )
        DEBUG_CODE( pr (P_LOG,"PM_dis_restart: restart_flag 0x%08x\n", restart_flag); )

    return(STS_OK);
    }

/*-h- LWORD pm_wait()
 * 
 * This function is used to wait for the event sequencer 
 *  to finish its execution.
 */
LWORD pm_wait ( VOID )
    {
    FAST PM_STRING         *pm         = cur_pm_ptr;
    FAST PM_IMAGE_STR   *pm_image   = &(cur_pm_data_ptr->shadow_ptr->cur_state.pm_image);

    restart_flag = NO;   /* if we are waiting for the sequence to be finished,
                            it doesn't make sense to restart it */ 
#ifdef DEBUG_ON
    if (debug_pm)
        {
        pr (P_LOG," PM_wait: restart_flag 0x%04x\n",restart_flag);
        pr (P_LOG,"        : timeout    =  %9.1g sec.\n", s_time);
        }
#endif
    /* #if defined( SUN_TCOS ) */
    if( !using_sim )
        {
	/*  Start up system clock 
	*/
	start_timer (s_time);     
	while (!pm_stop)
	    {
	    if (evtc_is_resetting || tc_glb_err) 
		{
                if (evtc_is_resetting && hanging_tm < 0)
                    {
                    hanging_tm = TM_PACEMAKER;
                    pr (P_FILE, ">> User requested reset while waiting for tm %s to stop!\n", tmid_to_tmname(hanging_tm));
                    }
                break;
	        }		
		/* check to see if system timer interrupted */
	    if (time_up())       
		{
		stop_timer();
		pm_es_abort ();     /* force timeline to stop */
		return (PM_TIME_OUT);
		}
	    }
	stop_timer();
        }
    /* #endif */
        /* conditionally cleanup so that things work correctly in debugger */
    if (!evtc_is_resetting && !tc_glb_err)
        {
            /* Mask off interrupt capability */   
        /* #ifdef SUN_TCOS */
        if( !using_sim )
            {
	    load_pm_val( &pm->tm_regs.int_mask, 1 );

            /*  Change status */            
	    load_pm_val( &pm->event_status[ALL_BDS], DISABLE_ALU );  
	    pm_image->event_status[ALL_BDS] = DISABLE_ALU;
            }
        /* #else */
        else
            {
	    pm->tm_regs.int_mask = 1;

            /*  Change status */            
	    pm->event_status[ALL_BDS] = pm_image->event_status[ALL_BDS] = DISABLE_ALU;
            }
        /* #endif */
        }
    return (STS_OK);
    }  

/*-h- LWORD pm_es_abort()
 * 
 * This function is used to abort the event sequencer 
 *  before it finish its execution.
 */
LWORD pm_es_abort ( VOID )
    {
    FAST PM_STRING         *pm         = cur_pm_ptr;
    FAST PM_IMAGE_STR   *pm_image   = &(cur_pm_data_ptr->shadow_ptr->cur_state.pm_image);

/* pulse a stop after masking stop interrupt
 *  and then clear interrupt.
 */            
    /* #ifdef	SUN_TCOS */
    if( !using_sim )
        {
    load_pm_val( &pm->tm_regs.int_mask, 1 );
    load_pm_val( &pm->pulses, EVENT_SEQ_STOP ) ;
    load_pm_val( &pm->pulses, INT_CLEAR ) ;

/*  Change status
 */            
    load_pm_val( &pm->event_status[ALL_BDS], DISABLE_ALU );
    pm_image->event_status[ALL_BDS] = DISABLE_ALU;
        }

    /* #else */
    else
        {
    pm->tm_regs.int_mask = 1;
    pm->pulses           = EVENT_SEQ_STOP;
    pm->pulses           = INT_CLEAR;

/*  Change status
 */            
    pm->event_status[ALL_BDS] = pm_image->event_status[ALL_BDS] = DISABLE_ALU;
        }
    /* #endif */

    return (STS_OK);
    }  

