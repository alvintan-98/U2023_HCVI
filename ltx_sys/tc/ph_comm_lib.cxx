/*
 *      This source file is the property of LTX Corporation.
 *          Copyright 1985, LTX Corporation, Westwood, MA.
 */
/*
 *  ph_comm_lib.c   --  PH Control routines.
 *
 *  Revision History:
 *
 *  09-28-95    ctuck   Changed the routine ph_get_data. The call tc_dma (dst, src,
 *                          len /sizeof(WORD) ) was truncating the string if len
 *                          was odd.  However, ph_get_data would still return len
 *                          causing junk to appear in place of the missing char
 *                          at the end of the string.  Changed to (len + 1)/2 to
 *                          get the correct or more number of bytes.
 *  08/04/92    pk      FAST WORD *ph -> FAST VOLATILE WORD *ph in ph_get_data()
 *  11-21-91    FLB     Changed routine ph_get_data to accept LCOUNT rather than COUNT
 *                          for its len argument.
 *  10-28-91    FLB     Converted code to be ANSI compliant.
 *                      Altered routine th_bus_reset to explicitly define the type of
 *                          argument 'head' rather than not.
 *  09-25-90    AMM     Added macro calls to conditionaly compile debug code for final configuration
 *                          Added tc_dbg_macros.h to include list
 *  04-17-90    FLB     Changed definition and use of PH_TIMEOUT from a loop count to
 *                          a number of milliseconds since it is not a
 *                          constant but varies with processor.  Original definition
 *                          was 200000 which was about 256 mSec.  A quarter of a 
 *                          second will be considered long enough.
 *                      Changed from using join to tm_join since the name of the routine
 *                          was changed because the interface now takes a number of
 *                          milliseconds rather than a number of loops before
 *                          timeout.
 *  10-20-89    FLB     Changed routine th_bus_reset to convert ph->base to an LWORD
 *                          before adding the offset so that pointer math would be
 *                          disabled.
 *  08-30-89    FLB     Added routine ph_ready_check so that it would be possible to
 *                          ensure that the PH_CONTROL is ready when necessary.
 *                          This required the addition of includes for
 *                          status.h, tc_sts.h and tc_vct_rd.h
 *  06-06-89    FLB     Deleted routine ph_check since it is no longer needed by
 *                          the tc_drivers which were using it.
 *                      Changed routine th_bus_reset to accept a head number as an
 *                          argument rather than assuming that the current head has
 *                          been set.  Also changed it call of ph_cmd to pass the
 *                          dev_ent for the ph.
 *                      Changed routines ph_cmd, ph_data_cmd, ph_send_ap, ph_get_data
 *                          to accept an additional argument, the dev_ent for the ph.
 *                      Moved the include of tm_types.h from after cbus.if to before
 *                          rrt.h since it is needed by rrt.h.
 *                      Added the include of head_util.h since it is needed by rrt.h.
 *  08-01-88    Sumi    Changed IMPORT res_tab [] to *res_tab.
 *  06-22-88    Sumi    Deleted "include/tc_dma.h"
 */
#include <stdio.h>

#include "include/ph_ops.h"
#include "include/global_opcodes.h"
#include "include/tc_dbg_macros.h"
#include "include/tc_main.ph"
#include "include/ph_comm_lib.ph"
#include "include/tc_resources.ph"
#include "include/tc_setdbg.ph"
#include "include/tc_mm.h"
#include "include/tc_ph_lib.ph"

#ifdef DEBUG_PH
#include "include/tc_delay.ph"
#endif


#define PH_TIMEOUT  250     /* mSec */
             
/*-h- VOID th_bus_reset ()
 *
 *  Reset the test head bus.
 *  The reset address is the PH control base address plus 0x100
 *  plus ( 0xb << 1 ).  After writing to this address, the PH
 *  control must also write to its th bus reset address.
 */
VOID th_bus_reset 
    (
    )
    {
    if (using_sim) //simulator
        {
        if (debug_msg)
            printf ("STUB *** th_bus_reset: \n");
        return;
        }
    
    if (tc_ph_control_flag == PH_CONTROL_YES)
        {
	DEV_ENT     *ph = &(resources.restab[TM_PH_CONTROL]) ;

	*(WORD *)(((BYTE *)ph->base.bptr) + 0x116) = 0 ;

	ph_cmd (TH_BUS_RESET, ph) ;       
	}
    return ;
    }


/*-h- BOOL ph_cmd ( cmd, ph_dev )
 *
 *          WORD cmd ;
 *
 * Forms and send action packet containing single command with no data
 * to the PH Control.  Returns NO if the PH Control did not respond.
 */
BOOL ph_cmd 
    (
    WORD        cmd,
    DEV_ENT    *ph_dev
    )
    {
    if (using_sim)
        return TRUE;
    
    static WORD packet[3] = {3, 0, TM_EOAP} ;

    if (tc_ph_control_flag == PH_CONTROL_YES)
        {
	packet[1] = cmd ;
	return ( ph_send_ap (packet, ph_dev) ) ;
	}
    else
        {
        tc_ph_cmd ( cmd, 0, 0);
        return ( YES );
	}
    }


/*-h- BOOL ph_data_cmd (cmd, data, len, ph_dev)
 *
 *          WORD   cmd ;        - command to send
 *          WORD  *data ;       - pointer to data
 *          COUNT  len ;        - data length in words
 *
 * Forms and sends action packet containing command and associated data
 * to the PH Control.  Returns NO if the PH Control did not respond.
 */
BOOL ph_data_cmd 
    (
    WORD        cmd,
    FAST WORD  *data,
    FAST COUNT  len,
    DEV_ENT    *ph_dev
    )
    {
    if (using_sim)
        return TRUE;
    
    FAST WORD *ap ;
    FAST WORD *ptr ;
    BOOL       status = YES ;
    COUNT      n ;

    if (tc_ph_control_flag == PH_CONTROL_YES)
        {
	/* Allocate action packet area.
	 */
	  ap = ptr 
	    = (WORD *)tcalloc (2 * (len + 3), 1) ;
	  if ( ap != NULL )
	  {
   
		  /* Initialize the action packet with the length, opcode, data and
		   * end-of-packet.
		   */
		  *ptr++ = len + 3 ;
		  *ptr++ = cmd ;

		  for (n = len ; n ; n--)
			*ptr++ = *data++ ;

		  *ptr = TM_EOAP ;
	   
		  /* Send the action packet and free the action packet area.
		   */
		  status = ph_send_ap (ap, ph_dev) ;
		  tcfree (ap) ;	  
	  }
	  else
	  {
		status = NO;   /* really it is TC_OUT_OF_MEMORY */
	}
	}
    else
        tc_ph_cmd ( cmd, data, len);
    
    return (status) ;
    }
    

/*-h- BOOL ph_send_ap (ap, ph_dev)
 *
 *          WORD *ap ;   - action packet to send
 *          DEV_ENT *ph_dev ;   - PH's DEV_ENT
 *
 *  Sends already formed action packet to the PH Control.  Returns
 *  NO if the PH Control did not respond.
 */
BOOL ph_send_ap 
    (
    FAST WORD  *ap,
    DEV_ENT    *ph_dev
    )
    {
#ifdef DEBUG_PH
    FAST WORD   *ph ;
#endif
    DEBUG_CODE( FAST LCOUNT  n ;)

/* Print out the action packet.  (debug)
 */
    DEBUG_CODE( if (debug_ph_ocs) )
        {
        DEBUG_CODE(pr (P_LOG,"> ph_send_ap to ph at %p: \n", ph_dev->base.bptr) ; )
        DEBUG_CODE(pr (P_LOG,"\tlength :  %d \n", ap[0]) ; )
        DEBUG_CODE(pr (P_LOG,"\topcode :  %d \n", ap[1]) ; )
        DEBUG_CODE(pr (P_LOG,"\tap (hex) :  ") ; )

        DEBUG_CODE( for (n = 0 ; n < ap[0] ; n++) )
            {
            DEBUG_CODE( if (!(n % 10)) )
                DEBUG_CODE(pr (P_LOG,"\n\t\t") ; )
            DEBUG_CODE(pr (P_LOG,"%04x ", ap[n]) ; )
            }
        DEBUG_CODE(pr (P_LOG,"\n") ; )
        }

/* Check that the PH Control driver is loaded and get the PH Control
 * base address.
 */
    if (!ph_dev->loaded)
        {
        DEBUG_CODE( if (debug_ph_ocs) )
            DEBUG_CODE(pr (P_LOG,"\tPH Control not loaded, cannot send action packet.\n") ; )
        return ( NO ) ;
        }
#ifdef DEBUG_PH
    ph = ph_dev->base.bptr ;
         
/* Wait for the PH Control to assert AP_RDY_BIT.
 */
    if (!tc_polling_wait(ph, AP_RDY_BIT, AP_RDY_BIT, PH_TIMEOUT))
        {
        DEBUG_CODE( if (debug_ph_ocs) )
            DEBUG_CODE(pr (P_LOG,"\tPH Control timed out in [ph_send_ap].\n") ; )
        return (NO) ;
        }
/*  Now send the action packet.
 */
    tm_dma ((ph + (ACTION_PKT_DATA / sizeof(WORD))), ap, ap[0]) ;
    *ph = (NORMAL_MODE | AP_SENT) ;

    DEBUG_CODE( if (debug_ph_ocs) )
        DEBUG_CODE(pr (P_LOG,"\t... done.\n") ; )
    return (YES) ;
#else
    (*(ph_dev->apdisp))(ap, ph_dev) ;
    return (YES) ;
#endif
    }  

