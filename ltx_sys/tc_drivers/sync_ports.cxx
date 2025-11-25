/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1987, LTX Corporation.
 */

/*
 *  sync_ports.c -- Sync panel port driver.
 *
 *  Revision History:
 *
 *  02-12-04    son     Alignment project: removed TCOS-related codes
 *  02-04-22    phud    Added CAST_OK to pointer conversions to SYNC_* types.
 *  00-12-06    ll      SPR LTXun14338 - The driver wasn't releasing all TC memory when stored
 *                      state size was set to 0.
 *  99-05-19	aday	Cadence / Envision speedup project
 *  98-04-27    cheil   Restoring current state when ACTIVE_HEAD message is
 *                      received. This is necessary to support PM Combo.
 *  94-07-27    RTP     SPR 5421 pass tm_id to tc_tm_state
 *  11/23/92    pk      fix SPR #3451 - syn port trigger doesn't work
 *  12-10-91    FLB     Changed routine sync_software_trig to use new struct defining
 *                          the shape of the action packet.
 *  12-05-91    HCM     ANSI Conversion
 *  01-16-91    AMM     Changed sync_disconnect to set the selected sync port to a
 *                          low state instead of a software trigger 1.
 *  10-08-90    FLB     Added all support for stored states.
 *                      Changed from using 'debug_drvr' to using 'debug_sync_ports'
 *                          to help isolate driver debugging.
 *                      Moved comments on how to control the hardware into sync_ports.h
 *                          where the macros and masks are defined so that they can
 *                          be more clearly understood.
 *  09-28-90    AMM     Added macro calls to conditionaly compile debug code for final configuration
 *                          Added tc_dbg_macros.h to include list
 *  09-13-90    FLB     Changed from using MAX_TRIG to using MAX_SYNC_TRIGS because
 *                          the name was changed whgen it was moved from sync_ports.h
 *                          th sync_ops.h so that it is available to the compiler.
 *  06-07-89    FLB     Added includes of files head_util.h and tm_types.h
 *                          since they are now both needed by rrt.h.
 *                      Altered include of ltx_std.h from <ltx_std.h> so that it
 *                          meets the new standard to allow proper configuration control.
 *  05-03-89    FLB     Added comment explaining scope and use of object sync_ap.
 *                      Deleted objects sync_shadow and trig_shadow since they must 
 *                          now reside in the data_space of the device entry for 
 *                          each Sync Pannel.
 *                      Deleted hardware register address definitions, sync_reg and 
 *                          sunc_trig, since they must be determined at runtime based 
 *                          upon the base address rather than being determined at 
 *                          compile time.
 *                      Added the include of rrt.h and added the dev argument to all
 *                          FUNCTION ROUTINES.  Many changes were needed in all of
 *                          these routines to support the changes, described above, to 
 *                          the objects previously exported here.
 *                      Added the include of tc_sts.h so that the init routine can
 *                          properly set the device's fault code field. 
 *
 */


#include  <stdio.h>

#include "include/ltx_std.h"
#include "include/tc_dbg_macros.h"
#include "include/head_util.h"
#include "include/tm_types.h"
#include "include/tc_tm_ss.h"
#include "include/status.h"
#include "include/tc_sts.h"
#include "include/sync_sts.h"
#include "include/rrt.h"
#include "include/global_opcodes.h"
#include "include/sync_ops.h"
#include "include/sync_ports.h"

#include "include/apdisp.ph" 
#include "include/tc_mm.h"    
#include "include/tc_runtimes.ph"
#include "include/tc_setdbg.ph" 
#include "include/tc_timer_lib.ph"
#include "include/tc_tm_ss.ph" 
#include "include/sync_ports.ph"
#include "include/align.hxx"
#include "include/tc_pr.h"
/*
** For unifying TC simulator and tester libraries
*/
extern BOOL using_sim;

typedef VOID (* SYNC_FPTR)(DEV_ENT *) ;

/* static FUNCTIONS */

static WORD sync_setup
    (
    WORD  sig_id,
    COUNT port,
    WORD  data
    );

static LWORD move_sync_state
    (
    FAST SYNC_REG_STRUCT    *from_state,
    FAST SYNC_REG_STRUCT    *to_state
    );

static VOID sync_allot_ss 
    (
    DEV_ENT  *dev
    ); 

static VOID sync_store_state 
    (
    DEV_ENT  *dev
    );

static VOID sync_restore_state 
    (
    DEV_ENT  *dev
    );

static VOID sync_clk_connect
    (
    DEV_ENT  *dev
    );

static VOID sync_evt_connect
    (
    DEV_ENT  *dev
    );

static VOID sync_tr_connect 
    (
    DEV_ENT  *dev
    ); 

static VOID sync_disconnect
    (
    DEV_ENT  *dev
    );

static VOID sync_software_trig
    (
    DEV_ENT  *dev
    );


	VOID sync_ports 
    (
    FAST WORD *ap,
    DEV_ENT   *dev
    );


/***********************************************************************************
 *
 *  Globals
 *
 ***********************************************************************************
 */

/* Global action packet pointer.
 *                      Used only by routines called from sync_ports routine and is 
 *                      valid only during the scope of that call.
 */
static WORD *sync_ap    = {0} ;

/************************************************************************************
 *
 *  Function Dispatch Table
 *
 ************************************************************************************
 */

static SYNC_FPTR sync_func []
    = {
        (SYNC_FPTR)NULL,
        sync_clk_connect,       /* 1 (64) SYNC_CLK_CONNECT */
        sync_evt_connect,       /* 2 (65) SYNC_EVT_CONNECT */
        sync_tr_connect,        /* 3 (66) SYNC_TRIG_CONNECT */
        sync_disconnect,        /* 4 (67) SYNC_CLEAR */
        sync_software_trig      /* 5 (68) SYNC_TRIGGER */
      } ;

/************************************************************************************
 *
 *  Library Routines
 *
 ************************************************************************************
 */


/*-h- static WORD sync_setup
 *      (
 *      WORD  sig_id,
 *      COUNT port,
 *      WORD  data
 *      )
 */

static WORD sync_setup
    (
    WORD  sig_id,
    COUNT port,
    WORD  data
    )
/*
 *  This routine replaces the port's bits in the data word with the lower
 *  bits of the signal id.  The position of the port's bits in the
 *  data word is specified by the port number.
 *
 *  The signal id is first masked to ensure the right number of bits.  The
 *  port's bits are then masked from the data word and the signal id is or'ed
 *  into the data word after it has been shifted into position.
 *  The new data word is returned.
 */
{
    sig_id &= SETUP_MASK ;  /* ensure that there are not too many bits set */

    switch (port)
    {
        case 1:     return ((data & ~MASK1) | (sig_id << SHIFT1)) ;
        case 2:     return ((data & ~MASK2) | (sig_id << SHIFT2)) ;
        case 3:     return ((data & ~MASK3) | (sig_id << SHIFT3)) ;
        default:    gen_fault (SYNC_BAD_PORT, NO) ;
    }
	return FALSE;
}

/*-h- static LWORD move_sync_state
 *      (
 *      FAST SYNC_REG_STRUCT    *from_state,  state to get data from
 *      FAST SYNC_REG_STRUCT    *to_state     state to move data to
 *      )
 */

static LWORD move_sync_state
    (
    FAST SYNC_REG_STRUCT    *from_state,
    FAST SYNC_REG_STRUCT    *to_state
    )
/*
 *  This function parses a stored state action packet for the portion of the driver
 *  state to move, and then moves it.
 *  Returns appropriate status.
 */
{

    FAST LWORD      status = STS_OK ;
         WORD       set_size ;
         WORD       p_set ;
         WORD       p_mask ;

    if ((from_state == NULL) || (to_state == NULL))
    {
        status = tc_glb_err ;
    }
    else
    {
        set_size = *sync_ap++ ;
        if (set_size > MAX_SYNC_PORTS)
        {
            status = SYNC_BAD_PORT ;
        }
        else
        {
            if (set_size == 0)
            {                   /* use entire state */
                p_set  = SFT_TRG_PORT_MASK(1) | SFT_TRG_PORT_MASK(2) | SFT_TRG_PORT_MASK(3) ;
                p_mask = MASK1 | MASK2 | MASK3 ;
            }
            else
            {
                p_set  = *sync_ap++ ;
                p_mask = 0 ;
                if ((p_set & SFT_TRG_PORT_MASK(1)) != 0)
                {
                    p_mask |= MASK1 ;
                }
                if ((p_set & SFT_TRG_PORT_MASK(2)) != 0)
                {
                    p_mask |= MASK2 ;
                }
                if ((p_set & SFT_TRG_PORT_MASK(3)) != 0)
                {
                    p_mask |= MASK3 ;
                }
            }
            to_state->connect &= ~p_mask ;
            to_state->trigger &= ~p_set ;
            to_state->connect |= (from_state->connect & p_mask) ;
            to_state->trigger |= (from_state->trigger & p_set) ;
        }
    }
    return (status) ;
}

/*************************************************************************************
 *
 *  Function Routines
 *
 *************************************************************************************
 */

/*-h- static VOID sync_allot_ss
 *      (
 *      DEV_ENT  *dev   device to be used for execution
 *      )
 */

static VOID sync_allot_ss 
    (
    DEV_ENT  *dev
    )
/*
 *  TM_STORE_STATE opcode.
 *  This function creates and initializes the data space for stored states.
 *  The action packet format is a follows:
 *                                          opcode
 *                                 sync_ap->state_count ;number of states to allot
 */
{

    WORD                state_count ;
    SYNC_REG_STRUCT     init_state ;
    SYNC_DATA_SPACE    *sync_data_ptr = (CAST_OK SYNC_DATA_SPACE *)(dev->data_space) ;
    TC_TM_SS_T         *ss_table_ptr ;

    state_count = *sync_ap++ ;

    if (state_count > MAX_SYNC_STATES)
    {
        dev->flt_code = SYNC_BAD_USE_STATES ;
    }
    else
    {
        if (sync_data_ptr->ss_table_ptr != NULL)
        {
            tcfree(sync_data_ptr->ss_table_ptr) ;
            sync_data_ptr->ss_table_ptr = NULL ;
        }

	ss_table_ptr = NULL;
	if ( state_count > 0 )
	    {	    
	    ss_table_ptr = allot_tc_tm_ss_tbl(sizeof(SYNC_REG_STRUCT), state_count) ;
	    }

        DEBUG_CODE( if (debug_sync_ports) )
        {
            DEBUG_CODE( pr (P_LOG,"> Sync: allotted %d states at 0x%08lx\n", state_count, (LWORD)ss_table_ptr) ; )
        }
    
	if ( state_count > 0 )
	    {
	    if (ss_table_ptr == NULL)
		{                               /* error occurred allocating table */
		dev->flt_code = TC_OUT_OF_MEMORY ;
		}
	    else
		{
		init_state.connect = SYNC_PORTS_CLEAR ;
		init_state.trigger = SYNC_TRIG_CLEAR ;
		sync_data_ptr->ss_table_ptr = ss_table_ptr ;

		init_tc_tm_ss_table (ss_table_ptr, &init_state) ;
		}
	    }
    }
    if (dev->flt_code != STS_OK)
    {
        gen_fault (dev->flt_code, NO) ;
    }
    DEBUG_CODE( if (debug_sync_ports) )
    {
        DEBUG_CODE( pr (P_LOG,"> sync_allot_ss returning with code 0x%08lx\n", dev->flt_code) ; )
    }
}

/*-h- static VOID sync_store_state
 *      (
 *      DEV_ENT  *dev   device to be used for execution
 *      )
 */

static VOID sync_store_state 
    (
    DEV_ENT  *dev
    )
/*
 *  TM_STORE_STATE opcode.
 *  This function stores the set of sync ports into the indicated state.
 *  The action packet format is a follows:
 *  
 *                  opcode
 *         sync_ap->state_num       ; state to store into
 *                  set_size        ; 0 means all ports
 *                  set_of_ports    ;
 */
{

    FAST SYNC_DATA_SPACE    *data_ptr = (CAST_OK SYNC_DATA_SPACE *)(dev->data_space) ;
    FAST SYNC_REG_STRUCT    *state ;
         WORD                state_num ;


    state_num = *sync_ap++ ;
	
    /* If Stored states for SYNC have not been allocated, but we are attempting to store a 
       system state, we now set SYNC states to MAX_SYNC_STATES size per SPR LTXun25474*/
	
    if (data_ptr->ss_table_ptr == NULL)
        {
        WORD        state_size = MAX_SYNC_STATES;
        FAST WORD   *sync_ap_temp;
        
        sync_ap_temp = sync_ap;
        sync_ap = &state_size;
        sync_allot_ss(dev);
        sync_ap = sync_ap_temp;
        }

    state     = (CAST_OK SYNC_REG_STRUCT *)tc_tm_state (data_ptr->ss_table_ptr, state_num, TM_SYNC_PANEL ) ;

    dev->flt_code = move_sync_state (&(data_ptr->cur_state), state) ;
}

/*-h- static VOID sync_restore_state
 *      (
 *      DEV_ENT  *dev   device to be used for execution
 *      )
 */

static VOID sync_restore_state 
    (
    DEV_ENT  *dev
    )
/*
 *  TM_RESTORE_STATE opcode.
 *  This function restores the set of sync ports into the indicated state.
 *  The action packet format is a follows:
 *  
 *                  opcode
 *         sync_ap->state_num       ; state to restore from
 *                  set_size        ; 0 means all ports
 *                  set_of_ports    ;
 */
{
    FAST SYNC_DATA_SPACE    *data_ptr = (CAST_OK SYNC_DATA_SPACE *)(dev->data_space) ;
    FAST SYNC_REG_STRUCT    *hdwr_ptr = ((CAST_OK SYNC_REG_STRUCT *)(dev->base.bptr)) ;
    FAST SYNC_REG_STRUCT    *state ;
         WORD                state_num ;

    state_num = *sync_ap++ ;
    state     = (CAST_OK SYNC_REG_STRUCT *)tc_tm_state (data_ptr->ss_table_ptr, state_num, TM_SYNC_PANEL  ) ;

    if ((dev->flt_code = move_sync_state (state, &(data_ptr->cur_state))) == STS_OK)
    {
        hdwr_ptr->connect = data_ptr->cur_state.connect ;
        hdwr_ptr->trigger = data_ptr->cur_state.trigger ;
    }
}
 
/*-h- static VOID sync_clk_connect
 *      (
 *      DEV_ENT  *dev   device to be used for execution
 *      )
 */
static VOID sync_clk_connect
    (
    DEV_ENT  *dev
    )
/*
 *  Connect specified pacemaker clock line to the specified 
 *  sync port.
 */
{
    FAST SYNC_REG_STRUCT *shadow = &(((CAST_OK SYNC_DATA_SPACE *)(dev->data_space))->cur_state) ;
    FAST SYNC_REG_STRUCT *sync   =   ((CAST_OK SYNC_REG_STRUCT *)(dev->base.bptr)) ;
    FAST SYNC_CONNECT_T  *ap ;

    ap       = (CAST_OK SYNC_CONNECT_T *)sync_ap ;
    sync_ap += sizeof(SYNC_CONNECT_T) / sizeof(WORD) ;

    if (!ap->num || (ap->num > MAX_PM_CLK))
    {
        gen_fault (SYNC_BAD_PM_CLK, NO) ;
        return ;
    }

    shadow->connect = sync_setup (PM_CLK_SIG_ID(ap->num), ap->port, shadow->connect) ;
    sync->connect   = shadow->connect ;

    DEBUG_CODE( if (debug_sync_ports) )
    {
        DEBUG_CODE( pr (P_LOG," > Connect pm clk line %d to sync port %d.\n", ap->num, ap->port) ; )
        DEBUG_CODE( pr (P_LOG,"   ... register = 0x%04x \n", shadow->connect) ; )
    }
}

/*-h- static VOID sync_evt_connect
 *      (
 *      DEV_ENT  *dev   device to be used for execution
 *      )
 */

static VOID sync_evt_connect
    (
    DEV_ENT  *dev
    )
/*
 *  Connect specified pacemaker event line to the specified
 *  sync port.
 */
{
    FAST SYNC_REG_STRUCT *shadow = &(((CAST_OK SYNC_DATA_SPACE *)(dev->data_space))->cur_state) ;
    FAST SYNC_REG_STRUCT *sync   =   ((CAST_OK SYNC_REG_STRUCT *)(dev->base.bptr)) ;
    FAST SYNC_CONNECT_T  *ap ;

    ap       = (CAST_OK SYNC_CONNECT_T *)sync_ap ;
    sync_ap += sizeof(SYNC_CONNECT_T) / sizeof(WORD) ;

    if (!ap->num || (ap->num > MAX_PM_EVT))
    {
        gen_fault (SYNC_BAD_PM_EVT, NO) ;
        return ;
    }

    shadow->connect = sync_setup (PM_EVT_SIG_ID(ap->num), ap->port, shadow->connect) ;
    sync->connect   = shadow->connect ;

    DEBUG_CODE( if (debug_sync_ports) )
    {
        DEBUG_CODE( pr (P_LOG," > Connect pm evt line %d to sync port %d.\n", ap->num, ap->port) ; )
        DEBUG_CODE( pr (P_LOG,"   ... register = 0x%04x \n", shadow->connect) ; )
    }
}

/*-h- static VOID sync_tr_connect
 *      (
 *      DEV_ENT  *dev   device to be used for execution
 *      )
 */
static VOID sync_tr_connect 
    (
    DEV_ENT  *dev
    )
/*
 *  Connect the specified software trigger line to the specified
 *  sync port.
 */
{
    FAST SYNC_REG_STRUCT *shadow = &(((CAST_OK SYNC_DATA_SPACE *)(dev->data_space))->cur_state) ;
    FAST SYNC_REG_STRUCT *sync   =   ((CAST_OK SYNC_REG_STRUCT *)(dev->base.bptr)) ;
    FAST SYNC_CONNECT_T  *ap ;

    ap       = (CAST_OK SYNC_CONNECT_T *)sync_ap ;
    sync_ap += sizeof(SYNC_CONNECT_T) / sizeof(WORD) ;

    if (!ap->num || (ap->num > MAX_SYNC_TRIGS))
    {
        gen_fault (SYNC_BAD_TRIG, NO) ;
        return ;
    }

    shadow->connect = sync_setup (SFT_TRG_SIG_ID(ap->num), ap->port, shadow->connect) ;
    sync->connect   = shadow->connect ;

    DEBUG_CODE( if (debug_sync_ports) )
    {
        DEBUG_CODE( pr (P_LOG," > Connect software trig line %d to sync port %d.\n", ap->num, ap->port) ; )
        DEBUG_CODE( pr (P_LOG,"   ... register = 0x%04x \n", shadow->connect) ; )
    }
}

/*-h- static VOID sync_disconnect
 *      (
 *      DEV_ENT  *dev   device to be used for execution
 *      )
 */
static VOID sync_disconnect
    (
    DEV_ENT  *dev
    )
/*
 *  Disconnect any connections for the specified sync port.
 */
{

    FAST SYNC_REG_STRUCT *shadow = &(((CAST_OK SYNC_DATA_SPACE *)(dev->data_space))->cur_state) ;
    FAST SYNC_REG_STRUCT *sync   =   ((CAST_OK SYNC_REG_STRUCT *)(dev->base.bptr)) ;
    LWORD                port ;

    port = alignGetLong( sync_ap );
    sync_ap += sizeof(LWORD) / sizeof(WORD) ;

    switch (port)
    {
        case 1:
            shadow->connect &= ~MASK1 ;
            shadow->connect |= (LO_SIG_ID << SHIFT1) ;
            break ;
        case 2:
            shadow->connect &= ~MASK2 ;
            shadow->connect |= (LO_SIG_ID << SHIFT2) ;
            break ;
        case 3:
            shadow->connect &= ~MASK3 ;
            shadow->connect |= (LO_SIG_ID << SHIFT3) ;
            break ;
        default:
            gen_fault (SYNC_BAD_PORT, NO) ;
            return ;
    }

    sync->connect = shadow->connect ;

    DEBUG_CODE( if (debug_sync_ports) )
    {
        DEBUG_CODE( pr (P_LOG," > Disconnect sync port %ld \n", port) ; )
        DEBUG_CODE( pr (P_LOG,"   ... register = %04x \n", shadow->connect) ; )
    }
}

/*-h- static VOID sync_software_trig
 *      (
 *      DEV_ENT  *dev   device to be used for execution
 *      )
 */

static VOID sync_software_trig
    (
    DEV_ENT  *dev
    )
/*
 *  Trigger on, off or pulse the specified trigger line.
 *  Does not check to see that the trigger line is connected
 *  to the sync port.
 */
{
    FAST SYNC_REG_STRUCT *shadow = &(((CAST_OK SYNC_DATA_SPACE *)(dev->data_space))->cur_state) ;
    FAST SYNC_REG_STRUCT *sync   =   ((CAST_OK SYNC_REG_STRUCT *)(dev->base.bptr)) ;
    FAST WORD             trig ;
    FAST SYNC_TRIG_T     *cmd_pkt;

    cmd_pkt  = (CAST_OK SYNC_TRIG_T *)sync_ap ;
    sync_ap += sizeof(SYNC_TRIG_T) / sizeof(WORD) ;

    if (!cmd_pkt->trig || (cmd_pkt->trig > MAX_SYNC_TRIGS))
    {
        gen_fault (SYNC_BAD_TRIG, NO) ;
        return ;
    }

#ifdef DEBUG_ON
    if (debug_sync_ports)
    {
        if (cmd_pkt->trig_type == TRIG_ON)
            pr (P_LOG," > Trigger %d ON.\n", cmd_pkt->trig) ;
        else if (cmd_pkt->trig_type == TRIG_OFF)
            pr (P_LOG," > Trigger %d OFF.\n", cmd_pkt->trig) ;
        else
            pr (P_LOG," > Pulse Trigger %d.\n", cmd_pkt->trig) ;
    }
#endif

    trig = SFT_TRG_PORT_MASK(cmd_pkt->trig) ;

    switch (cmd_pkt->trig_type)
        {
        case TRIG_ON:
            shadow->trigger |= trig ;
            sync->trigger    = shadow->trigger ;
            break ;

        case TRIG_OFF:
            shadow->trigger &= ~trig ;
            sync->trigger    = shadow->trigger ;
            break ;

        case TRIG_PULSE:
            sync->trigger   = shadow->trigger | trig ;

            tc_wait (PULSE_WIDTH) ;

            shadow->trigger &= ~trig ;
            sync->trigger    = shadow->trigger ;
            break ;
        default:
                /* Who knows ??? */
            break ;
        }
}




/************************************************************************************
 *
 *  Driver Entry Points
 *
 ************************************************************************************
 */

/*-h- VOID sync_init
 *      (
 *      DEV_ENT     *dev    device to be used for execution
 *      )
 */

VOID sync_init
    (
    DEV_ENT     *dev
    )
/*
 *  Initialization routine called from the TC at powerup.
 */
{

    FAST SYNC_DATA_SPACE    *data_ptr ;
    FAST SYNC_REG_STRUCT    *hdwr_ptr = ((CAST_OK SYNC_REG_STRUCT *)(dev->base.bptr)) ;
         BOOL                data_space_is_new = NO ;

    DEBUG_CODE( if (debug_sync_ports) )
        DEBUG_CODE( pr (P_LOG,"Sync:  Initialization (0x%04x)\n", 1  /*dev->head_set*/) ; )

/*  Allocate the device's data space
 */
    if (! dev->data_space) /* if not already allocated */
    {
        dev->data_space   = (BYTE *)tcalloc (sizeof(SYNC_DATA_SPACE), 1) ;
        data_space_is_new = YES ;
    }

    if (! dev->data_space)
        {
        dev->flt_code = TC_OUT_OF_MEMORY ;
        if( !using_sim )
            return;
        }
    if( using_sim )
        {
        /* #if ! defined( SUN_TCOS ) */
        if ( dev->data_space && data_space_is_new) /* first time through */
            {                           /* simulator must allocate mem for hardware registers */
            dev->base.bptr = (WORD *) tcalloc (sizeof(SYNC_REG_STRUCT), 1);
            DEBUG_CODE( if (debug_sync_ports) )
            DEBUG_CODE( pr (P_LOG,"> Sync_init: sim base struct allocated at 0x%lx\n", (LWORD)dev->base.bptr); )
            hdwr_ptr = ((CAST_OK SYNC_REG_STRUCT *)(dev->base.bptr)) ;
            }
        if (dev->base.bptr == NULL)
            {
            dev->flt_code = TC_OUT_OF_MEMORY ;
            return;
            }
        }
        /* #endif */
        {
            data_ptr = (CAST_OK SYNC_DATA_SPACE *)(dev->data_space) ;

/* Clear stored state table
 */
            if ((!data_space_is_new) && (data_ptr->ss_table_ptr != NULL))
                {
                tcfree (data_ptr->ss_table_ptr) ; /* free old ss table */
                }
            data_ptr->ss_table_ptr = NULL ;

/* Reset the shadow registers.
 */                                     
            data_ptr->cur_state.connect = SYNC_PORTS_CLEAR ;
            data_ptr->cur_state.trigger = SYNC_TRIG_CLEAR ;

/* Reset the hardware.
 */                                     
            hdwr_ptr->connect = SYNC_PORTS_CLEAR ;
            hdwr_ptr->trigger = SYNC_TRIG_CLEAR ;

/* Initialize the remainder of the device entry
 */
            dev->ckdisp    = tctm_ckdisp ;
            dev->apdisp    = sync_ports ;
            /* dev->get_data  =    NOT USED */
            /* dev->rd_alarms =    NOT USED */

            dev->flt_code  = STS_OK ;
        }
}



/*-h- VOID sync_ports
 *      (
 *      FAST WORD *ap,
 *      DEV_ENT   *dev  device to be used for execution
 *      )
 */

VOID sync_ports
    (
    FAST WORD *ap,
    DEV_ENT  *dev
    )
/*
 *  Sync Ports function dispatcher.  Receives all action packets.
 */
{

         WORD   len ;
    FAST WORD   opcode ;
         COUNT  n ;
         BYTE  *ptr ;
    FAST WORD   cky ;
    FAST SYNC_DATA_SPACE    *data_ptr = (CAST_OK SYNC_DATA_SPACE *)(dev->data_space) ;
    FAST SYNC_REG_STRUCT    *hdwr_ptr = ((CAST_OK SYNC_REG_STRUCT *)(dev->base.bptr)) ;

    len     = *ap++ ;
    opcode  = *ap++ ;
    sync_ap = ap ;

    dev->flt_code = STS_OK ; /* clear any old faults */

    if (opcode <= TM_MAX_GLOBAL_OP)
    {
        switch (opcode)
        {
            case TM_EXEC_COOKIE:
                cky = *sync_ap++ ;
                
                switch (cky)
                {
                    case CK_REINITIALIZE:
                        sync_init (dev) ;
                        break ;
    
                    default:
                        DEBUG_CODE( if (debug_sync_ports) )
                            DEBUG_CODE( pr (P_LOG,"> SYNC: cookie = %d not supported.\n", cky) ; )
                        break ;
                }
                break ;
    
            case TM_SET_DEBUG_FLAG:
            
                debug_sync_ports = *sync_ap++ ;
                print_debug_switch ("debug_sync_ports", debug_sync_ports) ;
                break ;
    
            case TM_ALLOT_SS:
            
                sync_allot_ss(dev) ;
                break ;
    
            case TM_STORE_STATE:
                sync_store_state (dev) ;
                break ;
            
            case TM_RESTORE_STATE:
                sync_restore_state (dev) ;
                break ;
        
            case TM_ASSIGN_HEAD:
                data_ptr->assigned_heads = *sync_ap++ ;
                DEBUG_CODE( if (debug_sync_ports) )
                    DEBUG_CODE( pr (P_LOG,"SYNC PANEL: heads assigned as 0x%04x\n", data_ptr->assigned_heads) ; )
                break ;

            case TM_SET_ACTIVE_HEAD:
                data_ptr->cur_head = *sync_ap++ ;
                /* Restore current state to hardware */
                hdwr_ptr->connect = data_ptr->cur_state.connect ;
                hdwr_ptr->trigger = data_ptr->cur_state.trigger ;                
                DEBUG_CODE( if (debug_sync_ports) )
                    DEBUG_CODE( pr (P_LOG,"SYNC PANEL: cur_head is 0x%04x\n", data_ptr->cur_head) ; )
                break ;
            default:
                DEBUG_CODE( pr (P_LOG,"SYNC PANEL: ignoring global opcode 0x%04x\n", opcode) ; )
                break ;
        }
        if (dev->flt_code != STS_OK)
        {
            gen_fault (dev->flt_code, NO) ;
        }
    }
    else if (opcode > MAX_SYNC_OP)
    {
        gen_fault (SYNC_BAD_OPCODE, NO) ;
    }
    else
    {
        DEBUG_CODE( if (debug_sync_ports) )
        {
            DEBUG_CODE( pr (P_LOG,"SYNC PANEL: Action packet received.\n") ; )
            DEBUG_CODE( pr (P_LOG,"   length :  %d \n", len) ; )
            DEBUG_CODE( pr (P_LOG,"   opcode :  %d (%s) \n", opcode, sync_text (opcode)) ; )
            DEBUG_CODE( pr (P_LOG,"   data   :  ") ; )
            DEBUG_CODE( for (n = (len - 2)*sizeof(WORD), ptr = (BYTE *)ap ; n ; n--) )
                DEBUG_CODE( pr (P_LOG,"%02x ", *ptr++) ; )
            DEBUG_CODE( pr (P_LOG,"\n") ; )
        }
        (*sync_func [opcode - TM_MAX_GLOBAL_OP])(dev) ;
    }
}
