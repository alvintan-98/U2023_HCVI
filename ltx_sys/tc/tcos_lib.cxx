/*
 *      This source file is the property of LTX Corporation.
 *          Copyright 1986, LTX Corporation, Westwood, MA.
 */                 
/*
 *  tcos_lib.c   ---  Routines to handle TM commands.
 *                   (NOTE: Simulator versions can be found in sim_lib.c)
 *
 *  Revision History:
 *
 *  12-04-02    son     ALIGNMENT: removed TCOS-related codes
 *  07-22-02    ming    ALIGNMENT: Changed to use tc_msg.
 *  05-06-92    FLB     Changed routines tm_set_int_addr and tm_read_int_addr to know
 *                          that the tm points to VOLATILE hardware.
 *  02-27-92    FLB     Changed routine ld_n_go such that it now ensures that the
 *                          code_size is even.
 *                      Changed ld_n_go to pass the actual address at which the
 *                          code was loaded to the routine so that it would be able
 *                          to do proper relative addressing.
 *  11-21-91    FLB     Changed ld_n_go to assume relocatable code and place the
 *                          routine in the heap.
 *  11-08-91    FLB     Changed routines tm_set_addr, tm_set_int_addr and tm_read_int_addr
 *                          from to static since they are not needed elsewhere.
 *  04-17-90    FLB     New definition MAX_TM_WAIT was created so that this
 *                          number could be changed, and it use found, easily.
 *  10-30-89    JFS     Changed tm_send_reset to delay properly when resetting a tm.
 *                          Notice that optimizing compiler could cause problems.
 *  06-27-89    FLB     Created this module.
 */

#include <stdio.h>

#include "include/tc_pr.h"
#include <sys/types.h>

typedef VOID (*LD_N_GO_FCT_PTR) (VOID *);

#define MAX_TM_WAIT     0.125   /* seconds */

#define MC_CMD           ((WORD *)(lbif_regs[MULTICAST_BASE] + COMMAND_REG))
#define MC_DATA          ((WORD *)(lbif_regs[MULTICAST_BASE] + PROC_MEM_DATA))

extern BOOL using_sim;

typedef union
    {
    LWORD l ;
    WORD  w[2] ;
    } ADDR ;


#ifdef UNUSED_CADENCE
/*-h- VOID tm_reset (command)
 *
 *  DSP_HDR *command ;
 *
 *  TM_RST_TM Command.
 *  This routine resets a TM.
 */
VOID tm_reset (DSP_HDR *command )
    {
    HEAD_ID_TYPE   head_set = command->head;
    WORD            tmid ;
    STS             sts;

    if (head_set != 1)
        {
        tc_msg.reply_nodata_msg (TC_BAD_HEAD_NUM, command, TC_R_RST_TM);
        return ;
        }
/* Read in the tmid from the command and verify that it is valid.
 */
    tc_msg.read_data (&tmid, sizeof(WORD), sts) ;
    if (tmid > TM_MAX_DEVICE_CODE)
        {
        tc_msg.reply_nodata_msg (TC_BAD_TM_ID, command, TC_R_RST_TM);
        return ;
        }

 /* Reset the TMs on all specified heads then reply.
 */
#ifdef DEBUG_ON
    if (debug_msg)
        pr (P_LOG,"> Reset %s (tmid = %d).\n", tmid_to_tmname (tmid), tmid) ;
#endif
    if (using_sim) //simulator
        {
        FAST DEV_ENT    *tm = &(resources.restab[tmid]) ;
        if (tm->tc_based && tm->init)
            (*(tm->init))(tm) ;
        }
    else
        {
        tm_send_reset ( &(resources.restab[tmid]) ) ;
        }

    tc_msg.reply_nodata_msg (STS_OK, command, TC_R_RST_TM);
    }
   

/*-h- VOID set_tm_adr (head_set)
 *
 *  HEAD_SET_TYPE   head_set ;
 *
 *  TC_SET_TM_ADR Command.
 *  This routine gets pairs of [offset, value] from the command and
 *  sets the TM's local address at the specified offset from its base
 *  address to the specified value.  TC-based TMs are invalid.
 */
VOID set_tm_adr 
    (
    HEAD_ID_TYPE   head_set
    )
    {
    if (head_set != 1)
        {
        tc_msg.reply_nodata_cmd (TC_R_SET_TM_ADDR, TC_BAD_HEAD_NUM) ;
        return ;
        }
        
    WORD            tmid ;
    WORD            setval [2] ;
    DEV_ENT         *tm ;
    STS             sts;

/* Get the tmid and verify that it is valid.
 */
    tc_msg.read_data (&tmid, sizeof(WORD), sts) ;
    if (tmid > TM_MAX_DEVICE_CODE)
        {
        /*        s_reply_dsp (TC_R_SET_TM_ADDR, TC_BAD_TM_ID) ;
         */
        tc_msg.reply_nodata_cmd (TC_R_SET_TM_ADDR, TC_BAD_TM_ID) ;
        return ;
        }
#ifdef DEBUG_ON
    if (debug_drvr)
        pr (P_LOG,"> Set TM Address on %s (tmid = %d):\n", tmid_to_tmname (tmid), tmid) ;
#endif
    tm       = &(resources.restab[tmid]) ;

    /* Process each pair of [offset, value] found in the command.
     */

    while (tc_msg.read_data (setval, 2 * sizeof(WORD), sts))
        {
#ifdef DEBUG_ON
        if (debug_drvr)
            pr (P_LOG,"\toffset 0x%x to %d (0x%x)\n", setval[0], setval[1], setval[1]) ;
#endif
        }

    if (using_sim) //simulator does not really do anything at all
        {
        tc_msg.reply_nodata_cmd (TC_R_SET_TM_ADDR, STS_OK) ;
        return;
        }

    tc_msg.reply_nodata_cmd (TC_R_SET_TM_ADDR, STS_OK) ;
    }


/*-h- VOID ld_n_go ()
 *
 *  TC_LOAD_AND_GO Command.
 *  
 *  WAS:
 *  
 *  This routine takes code and puts it into TC memory at the specified
 *  location and executes it as a subroutine.  The command is passed to the
 *  routine as an argument.  It is assumed that the routine handles the reply
 *  to the dsp80.
 *  
 *  NOW:
 *  
 *  takes code and puts it in the TC heap.  Calls it with a VOID interface, then
 *  handles the reply after execution.
 */
VOID ld_n_go ( VOID )
    {
    STS sts;
    if (using_sim) //simulator code
        {
        printf ("> Cannot do load-and-go in the simulator!\n") ;
        tc_msg.gobble_data (sts) ;
        tc_msg.reply_nodata_cmd (TC_R_LOAD_AND_GO, STS_OK) ;
        return;        
        }

    //suntc code
    LWORD           code_size ;
    LWORD           st_addr ;
    LD_N_GO_FCT_PTR fct;

    // Passed all the error checks, so re-acquire the SHM semaphore before
    // continuing
    evx_breakpoint_exit();
    
/* Read the code size and the load address.  
 * We now ignore the load address since the code should be relocatible.
 */
    tc_msg.read_data (&code_size, sizeof(LWORD), sts) ;
    tc_msg.read_data (&st_addr, sizeof(LWORD), sts) ;

    fct = (LD_N_GO_FCT_PTR) tcalloc (((code_size & 1) ? (code_size + 1) : code_size), 1) ;

    if (fct == (LD_N_GO_FCT_PTR)NULL)
        {
        tc_msg.gobble_data (sts) ;
        tc_msg.reply_nodata_cmd (TC_R_LOAD_AND_GO, TC_OUT_OF_MEMORY) ;
        }
    else
        {
            /* Read the routine into the location and call it. */
        tc_msg.read_data ((VOID *)fct, code_size, sts) ;
        (*fct)((VOID *)fct) ;
        tc_msg.send_rpl_to_last_dsp_cmd (STS_OK) ;
        }
    }
#endif // UNUSED_CADENCE



