/*
 *      This source file is the property of LTX Corporation.
 *          Copyright 1984, LTX Corporation, Westwood, MA.
 */

/*
 *  tc_apk.c   ---   Routines to handle commands to send action packet and
 *                   receive data from TMs.  (TCOS and Simulator versions)
 *
 *  Revision History:
 *
 *  02-12-04    son     AlIGNMENT: removed TCOS-related codes  
 *  02-07-22    ming    ALIGNMENT: Changed to use tc_msg.
 *  99-04-23    aday    Cadence / Envision speedup project - sun based TC
 *  08-01-97    gjr     Created tc_send_apk and tc_get_data.
 *  09-23-91    FLB     Converted code to be ANSI compliant.
 *  09-24-90    AMM     Added macro calls to conditionaly compile debug code for final configuration
 *                          Added tc_dbg_macros.h to include list
 *  06-23-89    FLB     Added imports of head_count which are required to use macro
 *                          Is_Valid_Head_Set.
 *  06-16-89    JFS     Altered send_apk and rcv_data to stop complaining
 *                          in simulator if a TM is not found.
 *  06-13-89    FLB     Added head_set argument to both send_apk and get_data routines
 *                          since the tc_cmd_disp is passing this argument, it is the
 *                          best method for them to find the correct resource table
 *                          to get the required TM device from.
 *                      Removed the ifdef TCOS from routine send_apk since the TCOS
 *                          and simulator now both use the same apdisp interface.
 *                      Changed the call to the tm's apdisp from passing the tm's base
 *                          to passing a pointer to the tm's dev_ent as is now required.
 *  06-05-89    FLB     Moved the include of tm_types.h from after rrt.h to
 *                          before it since rrt.h now depende upon it.
 *                      Added the include of head_util.h since rrt.h also needs it.
 *  08-23-88    Sumi    Moved built-ins to tc_bifs/apfct.c and revised.
 *  08-01-88    Sumi    Changed IMPORT res_tab [] to *res_tab.
 */
#include <stdio.h>

#include "include/tc_sts.h"
#include "include/saps.h"
#include "include/tc_resources.ph"
#include "include/tc_setdbg.ph"
#include "include/tc_rdd.ph"
#include "include/tc_apk.ph"
#include "include/pr_libs.hxx"
#include "include/tc_util.h"

extern BOOL using_sim;

    
    

/*-h- LWORD tc_send_apk (WORD tmid, WORD *ap )
 *
 *   tmid      - Where to send the packet.
 *   ap        - The action packet to send
 *
 *  This routine sends an action packet to the TM specified in the
 *  command.  This function is meant to be called from within
 *  The TC.
 *
 *  The format of the required action packet is:
 *  WORD packet size (in WORDS including this WORD)
 *  WORD opcode1 (command number)
 *  .
 *  .
 *  .
 *  WORD TM_EOAP
 *
 *  It returns a status verifying the success or failure of the function.
 */
LWORD tc_send_apk (WORD tmid, WORD *ap )
    {
    FAST DEV_ENT    *tm_dev ;

    /* Verify that the tmid is valid  */
    if (tmid > TM_MAX_DEVICE_CODE)
        {
        return (TC_BAD_TM_ID)   ;
        }


    tm_dev = &(resources.restab[tmid]) ;

    if (debug_drvr) 
        {
        pr (P_LTX_ALL,"> tc_send_apk to %s.\n", tmid_to_tmname (tmid));
	if (debug_drvr & 0x02) 
        	show_ap (ap, "[apdisp]") ;
        }

    /* Verify that the TM is present. */
    if (!tm_dev->loaded)
        {
        return (TC_TM_NOT_PRESENT);
        }

    /* Send the action packet. */
    (*(tm_dev->apdisp))(ap, tm_dev) ;


    return (STS_OK);
    }


/*-h- LWORD tc_get_data (WORD tmid, 
 *                      LWORD max_size_bytes, LWORD *size, VOID *data, WORD swap_flag)
 *
 *    tmid           - where to get data from.
 *    max_size_bytes - The max number of bytes to get back
 *    size           - The number of bytes actually read back
 *    data           - The pre-allocated array to hold the results
 *    swap_flag      - byte swapping option
 *
 *  This routine calls tc_get_formatted_data with the
 *  RD_PACKED_ARRAY flag.
 */
LWORD tc_get_data ( WORD tmid, 
                           LWORD max_size_bytes, LWORD *size, VOID *data, WORD swap_flag )
    {
    return ( tc_get_formatted_data ( tmid, max_size_bytes, 
                                     size, data, RD_PACKED_ARRAY, NULL, swap_flag ) );
    }

/*-h- LWORD tc_get_formatted_data ( WORD tmid, LWORD max_size_bytes, LWORD *size, VOID *data, WORD flag, WORD swap_flag ) 
 * 
 *    tmid           - where to get data from.
 *    head_set ;     - set of heads the request is for.
 *    max_size_bytes - The max number of bytes to get back
 *    size           - The number of bytes actually read back
 *    data           - The pre-allocated array to hold the results
 *    flag           - How the data is to be read
 *    addl_args      - Additional arguments to be passed to the read routine.
 *    swap_flag      - byte swapping option
 *
 *  This routine reads array data from the specified tm.  It is meant
 *  to be called from within the TC.
 *  
 *  Note that if the request is made for more than one head, only the first
 *  head in the set will be queried.
 */
LWORD tc_get_formatted_data ( WORD tmid, LWORD max_size_bytes,
                                     LWORD *size, VOID *data, WORD flag, TM_READ_ADDL_ARGS *addl_args, WORD swap_flag )
    {
    DEV_ENT   *tm_dev ;
    LWORD           status;

    status = get_tmid_dev_ent ( tmid, &tm_dev );
    if ( STS_OK == status )
        {
        *size = read_data_new (tm_dev, (BYTE *)data, max_size_bytes, flag, addl_args, swap_flag) ;
        }
    
    return (status);
    }

