/* rfp_init.c
 *
 * 
 *          Copyright 1991, LTX Corporation
 *
 *
 *  RFP_INIT.C -- 
 *  This file contains the routines 
 *
 *  Revision History:
 *
 *      98-11-30        rjn     Cloned from rf3g_init.c & Added rfp_reset
*
 */

#ifdef VXWORKS
#include "taskLib.h"
#include "sysLib.h"
#endif	/* VXWORKS */

#include "rfp_std_lib_includes.h"

#include "string.h"
#include "include/ltx_std.h"
#include "include/head_util.h"
#include "include/tm_head_util.h"
#include "include/tm_util.h"
#include "include/tm_rom.h"
#include "include/tm_addr.h"
#include "include/tm_macros.h"
#include "include/tm_status_page.h" 
#include "include/tm_alarm.h"
#include "include/status.h"
#include "include/rfp_sts.blt.h"
#include "include/tm_data_xfer.h"
#include "include/global_opcodes.h"
#include "include/rfp.h"
#include "include/rfp_fcttab.h" 
#include "include/pwrup_types.h"    /* pick up TCIF board type definitions */

/* this file's prototype header */
#include "rfp_tm_object.hxx"
#include "include/rfp_main.ph"
#include "include/rfp_init.ph"
#include "include/rfp_mux.ph"


/* other (external to the driver) prototype headers */
#include "include/tm_alarm_lib.ph"
#include "include/tm_global_lib.ph"
#include "include/tm_malloc_lib.ph"
#include "include/tm_tbox_lib.ph"
#include "include/tm_dsp_lib.ph"

#ifdef DEBUG
#include "include/tm_dbx_lib.ph"
#endif
extern  RFP_GPIB_MANAGER * gpib;
/* RJN Need to clean up following functions once we know what we are doing.
* In the mean time, leave rf3g stuff in so everything compiles and we
* can load a driver and maybe do something with it.
*
*       rfpGpibInit
*       rfp_tbox_init
*       rfp_hdwre_init
*       rfp_init_hdwre_state
*       tm_config
*/

/* external (to the driver) prototype headers */

/* PRIVATE function prototype declarations */

/*-h-   EXPORT WORD rfp_boot_init(void)
 ******************************************************************************
 *
 *      Do Driver Load time initialization of RFP driver, hardware
 *
 *  Context: Called once by main()
 *
 *
 *.............................................................................
 */                                                                                       
EXPORT VOID rfp_boot_init(void)
    {                   
    DBX_BEGIN("rfp_boot_init");
    
    /* initialize the toolbox */
    rfp_tbox_init();
    
    /* Used to call rfp_hdwre_init which initialized the register structure
     * pointers in rf3g. It also had code to init the interrupt stuff, but it was
     * ifdef'ed out. Reg init is taken care of in the RFP by the init function in
     * each object that is called from main. To avoid confussion, I removed the
     * function and called init_timer from here which was the only thing
     * rfp_hdwre_init was doing. rjn
     */
    
     init_timer();   /* initialize timer */

    DBX_END();
    }

/*-h-   EXPORT WORD rfp_init_alarms_faults ()
 ******************************************************************************
 *
 *     Description:  Reinitialize the alarm and fault tables of the RFP driver.
 *
 *     Purpose:      This routine will reinitialize the permanent and transient
 *                   alarm tables as well as the fault table for the pvi driver.
 *                   All hardware alarms will likewise be cleared.
 *                   This routine can be called by the pvi driver directly or by
 *                   the pvi dispatcher.
 *
 ******************************************************************************
 */
EXPORT WORD rfp_init_alarms_faults(void)
    {
    DBX_BEGIN("rfp_init_alarms_faults");

    if (cur_active_head != NO_HEAD)
        {
        ini_fault_table((LWORD) RFP_MAX_FAULT );
        ini_alarms((LWORD) RFP_MAX_P_ALARM, (LWORD) RFP_MAX_T_ALARM );
        init_alarm_hw();
        }

    DBX_END();
    return(CONT_AP);
    }

/*-h-   EXPORT WORD rfp_reinit ()
 ******************************************************************************
 *
 *     Do reinitialize cookie reinitialization of the RFP driver,
 *          hardware
 *
 *  This routine is the global "init_routine()" variable routine.
 *
 *.............................................................................
 */                                                                                       
EXPORT WORD rfp_reinit(void)
    {
    DBX_BEGIN("rfp_reinit");

    if (cur_active_head != NO_HEAD)
        {                             
        rfp_init_alarms_faults(); /* reset all alarm and fault tables */
        tm_st_init();   /* reset stored states */
        tm_dyn_init();  /* reset dynamic memory */

        rfp_init_hdwre_state(YES);
        }

   	ap_loc = ap_ptr.w = ap_anchor;

    DBX_END();
    return(CONT_AP);
    }              


/*-h-   EXPORT VOID rfp_tbox_init ()
 ******************************************************************************
 *
 *      ?????
 *
 *.............................................................................
 */                                                                                       
EXPORT VOID rfp_tbox_init(void)
    {
    DBX_BEGIN( "rfp_tbox_init" );

    glb_opcode_init();

    /*  stack_space = MS_MAX_STACK_SPACE;  */
    /* Initialize the allocation pointer */
    tm_init_malloc();

    /* Allocate fault table & initialize with global & RFP specific faults */
    make_fault_table ( (LWORD) RFP_MAX_FAULT ); 

    /* Allocate perm alarm table & init with global & RFP perm alarms */
    all_alarm_table ( (LWORD) RFP_MAX_P_ALARM, (LWORD) RFP_MAX_T_ALARM );

    // RJN Just plug in numbers to compile
    tot_no_states = 4000;
    tm_st_alloc ( 2 );    

    /*- initialize action packet storage (tm_ap_alloc()) */
    tm_ap_alloc( RFP_MAX_IO_BYTES );
    DEBUG_NF( pr( "Apk i/o space allocated, %ld bytes\n", RFP_MAX_IO_BYTES) );

    tm_dyn_alloc();
    /*  Initialize action packet pointers */
    DEBUG_NF( pr( "Apk space allocated, ap_anchor = 0x%h\n",ap_anchor ) );
    ap_loc = ap_ptr.w = ap_anchor;

    DBX_END();
    }



/*-h- EXPORT VOID rfp_init_hdwre_state(BOOL full_reset)
 ******************************************************************************
 *  Initialize the RFp hardware to the default power up state:
 *
 *.............................................................................
 */
EXPORT VOID rfp_init_hdwre_state(BOOL full_reset)
    {    
        
    DBX_BEGIN("rfp_init_hdwre_state");
       
    if(rfp_tm->init_board(full_reset) !=NO_HEAD)
        {
	/* Reset Gpib Channel Controller Chips
	 *	NOTE: we shouldn't have to do this unless full_reset == YES, but there appears to be
	 *		a bug in the GPIB driver which requires these calls all the time 
	 */
          /* Additional note RJN: this is done in tmGpibInit, which
           * is called from init_hw in the gpib_class which is called from
           * rfp_tm->init_hw.
          */

        if (full_reset)
            rfp_tm->init_hw();
        }
    DBX_END();          

    }


/*-h-  EXPORT APK_RET_TYPE tm_config () .........................................:
 *                                                                             :
 *  This function packet allows each TM to validate the configuration which    :
 *  the TC has created based on user_pwr_up, and user_config files. This       :
 *  routine is a toolbox stub, to handle this opcode for TM's that don't       :
 *  implement a configuration validation routine....                           :
 *                                                                             :
 *  We must exit this function packet with an ABORT_AP because the ap_ptr is   :
 *  modified in the driver's validation routine.                               :
 *                                                                             :
 *              [ TM_CONFIGURATION      ]   
 *    AP_PTR->  [ # of words to follow  ]
 *              [ Head # (1)            ]
 *              [ Head # (2)            ]
 *                                                                             :
 *.............................................................................:
 */
EXPORT APK_RET_TYPE tm_config(void)
    {  
    HEAD_ID_TYPE head;
    APK_RET_TYPE ret_val    = CONT_AP;
    HEAD_ID_TYPE save_active_head;
    WORD num_hds, i;

    DBX_BEGIN( "tm_config (RFP version)" );

    num_hds = AP_WORD();
    
    DEBUG_(pr("head count is 0x%hs\n", num_hds));

    save_active_head = cur_active_head;
    for (i = 0; i < num_hds; i++)
        {
        head = AP_WORD();   /* read in the head number */
        DEBUG_(pr("head is 0x%hs\n", head));
        if (Is_Head_A(head))
            {           
            DEBUG_(pr("Scanning Head A Configuration\n"));
            }
        else if (Is_Head_B(head))
            {
            DEBUG_(pr("Scanning Head B Configuration\n"));
            }
        else
            {
            DEBUG_(pr("Detected invalid head number of 0x%04hs\n", head));
            return(ABORT_AP);
            }
        cur_active_head = head;
        rfp_set_ptrs(); /* needed to set alarm variable addresses */
                                 
        rfp_init_hdwre_state(YES);
        }
    cur_active_head = save_active_head;
    rfp_set_ptrs(); /* needed to set alarm variable addresses */

    DBX_END();
    return(ret_val);
    }



