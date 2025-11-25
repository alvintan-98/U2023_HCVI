#ifdef UNUSED_CADENCE
/*
**      This source file is the property of LTX Corporation.
**          Copyright 1985-1994, LTX Corporation, Westwood, MA.
**
**
**  tc_sts.c  --  TM status routines.
**
** Revision History:
**  
**  07-22-02    ming    ALIGNMENT: Changed to use tc_msg.
**  06-24-94    bkd     Changed initialization of tm_list[4] from {0, 0, 0, 0} to
**                          {{0,0},{0,0},{0,0},{0,0}} to stop GNU compiler warnings. 
**                          (This is the correct way to initialize this union, anyway).
**  12/15/93    pk      SPR #2807 - include tc_tm_alarms.h
**  11/18/93    pk      SPR #2807 - support new alarms and channel set status
**                          message type
**  12-19-91    FLB     Changed routine send_tm_sts to use match_sts in place of 
**                          intp_err to eliminate warning caused by passing address of
**                          volitile intp_err.
**  10-21-91    FLB     Converted code to be ANSI compliant.
**  09-25-90    AMM     Added macro calls to conditionaly compile debug code for final configuration
**                          Added tc_dbg_macros.h to include list
**  09-18-89    FLB     Modified both send_tm_sts and send_alarm_sts to use the
**                          head_set argument being passed to them by the command
**                          dispatcher to ensure that the TM known which head the
**                          request is for.  This involved the use of the match_head_set
**                          tm_set_head routines as well as the addition of private
**                          object 'tm_list'.
**  06-21-89    FLB     Changed routine send_tm_sts to pass the (DEV_ENT *)
**                          rather than tm->base to the apdisp routine.
**  06-06-89    FLB     Added includes of head_util.h and tm_types.h since they are
**                          now needed by rrt.h.
**  08-01-88    Sumi    Changed IMPORT res_tab [] to *res_tab.
*/

#include <stdio.h>

#include "include/ltx_std.h"
#include "include/tc_main.ph"
#include "include/head_util.h"
#include "include/tm_types.h"
#include "include/intp.h"
#include "include/rrt.h"
#include "include/saps.h"
#include "include/status.h"
#include "include/tc_sts.h"
#include "include/cmds.h"
#include "include/tc_cmds.h"

#include "include/tc_sts.ph"
#include "include/tc_mm.h"
#include "include/tc_setdbg.ph"
#include "include/tc_resources.ph"
#include "include/tm_setup.ph"
#include "include/tc_rdd.ph"
#include "include/tmid.h"
#include "include/tc_tm_alarms.ph"
#include "include/dump_rtns.h"
#include "include/tc_util.h"
#include "include/tc_tm_alarms.h"
#include "include/tc_pr.h"

static MC_LIST_MEMBER  tm_list[4] = {{0,0},{0,0},{0,0},{0,0}};
#define TM_LIST_INDEX 1


/*-h- VOID send_tm_sts (head_set)
**
**
**  TC_INQ_TM_STS command from the dsp80.
**  Sends an action packet to the tm requesting status and then
**  gets status data from the tm.  Returns the status to the dsp80.
*/
VOID send_tm_sts()
    {
    TC_STS_REQ_T        status_cmd;
    WORD               *ap = (WORD *)NULL;
    FAST DEV_ENT       *tm;
    BYTE               *status = (BYTE *)NULL;
    LWORD               status_len;
    LWORD               match_sts = 0;
    STS                 sts;
    
    /* Read in the command and the action packet.
     */
    tc_msg.read_data (&status_cmd, sizeof(TC_STS_REQ_T), sts);

    ap = (WORD *)tcalloc (((status_cmd.apsize+1)&~1), 1);
    if (ap == NULL)
        {
        match_sts = tc_glb_err = TC_OUT_OF_MEMORY;
        tc_msg.gobble_data(sts);
        /*        s_data_dsp(TC_R_INQ_TM_STS, match_sts, &match_sts, sizeof (LWORD));
         */
        tc_msg.reply_nodata_cmd (TC_R_INQ_TM_STS, match_sts, NO);
        tc_msg.write_data (&match_sts, sizeof (LWORD), sts);
        tc_msg.close_write (sts);

        return;
        }

    /*    read_buf(ap, status_cmd.apsize);  // get AP data to send to TM from the dsp_msg
     */
    tc_msg.read_data (ap, status_cmd.apsize, sts);  /* get AP data to send to TM from the dsp_msg */

#ifdef DEBUG_ON
    if (debug_status)
        {
        pr (P_LOG,"Get status from %s (tmid = %d).\n", tmid_to_tmname (status_cmd.dev_id), status_cmd.dev_id);
        pr (P_LOG,"\tstatus size :  %ld \n", status_cmd.size);
        pr (P_LOG,"\tstatus type :  %s \n", rd_txt (status_cmd.flags));
        pr (P_LOG,"\tap address  :  0x%08lx \n", (LWORD)ap);
        }
#endif

    /* Get the TM's device entry from the TC resource table
     */
    tm = &(resources.restab[status_cmd.dev_id]);

    /* If TM not present, abort.
     */
    if (!tm->loaded)
        {
        tc_msg.gobble_data(sts);
        /* match_sts = intp_err; */ /* to eliminate warning caused by passing &intp_err */
        match_sts = TC_TM_NOT_READY; /* possible STS_OK before */
        tc_msg.reply_nodata_cmd (TC_R_INQ_TM_STS, match_sts, NO);
        tc_msg.write_data (&match_sts, sizeof (LWORD), sts);
        tc_msg.close_write (sts);

        tcfree(ap);
        return;
        }
        
    /* Sent the action packet to the TM using its "apdisp" routine.
     */
    (*tm->apdisp)(ap, tm);

    if (tc_glb_err == STS_OK)
        {
        /*
        ** Allocate area for the data then read in the status from the tm.
        */
        status = (BYTE *)tcalloc(((status_cmd.size+1)&~1), 1);
        if (status == NULL)
            {
            match_sts = tc_glb_err = TC_OUT_OF_MEMORY;
            tc_msg.gobble_data(sts);
            tc_msg.reply_nodata_cmd (TC_R_INQ_TM_STS, match_sts, NO);
            tc_msg.write_data (&match_sts, sizeof(LWORD), sts);
            tc_msg.close_write (sts);
            
            tcfree(ap);
            return;
            }

        /* read tm status display info from TM */
        status_len = read_data(tm, status, status_cmd.size, status_cmd.flags);
        if(status_len > status_cmd.size)
	    {
	    /* If read_data finds status coming back is bigger than status_cmd.size,
             * it does not copy the buffer from the TM, but still sends back the
             * size so we can notify the editor of the size needed.
             */
            tc_msg.gobble_data(sts);
            tc_msg.reply_nodata_cmd (TC_R_INQ_TM_STS, TC_HTML_STATUS_TOO_BIG, NO);
            tc_msg.write_data (&status_len, sizeof (LWORD), sts);
            tc_msg.close_write (sts);
            tcfree(ap);
            tcfree(status);
            return;
	    }
            
             
#ifdef DEBUG_ON
        if (debug_status)
            {
            pr (P_LOG,"\n\tstatus returned (hex): \n");
            dump_bytes(status, status_cmd.size, 500);  /* let's not be ridiculous with big buffers */
            }
#endif
        }
    else  /* apdisp above failed */
        {
        /* don't need to send reply in this fail case because it will be sent below */
#ifdef DEBUG_ON
        if (debug_status)
            {
            pr (P_LOG,"apdisp to tm returned error: 0x%lx\n", tc_glb_err);
            }
#endif
        tc_msg.gobble_data(sts);  /* not sure we need this here, but prob can't hurt */
        }

    tc_msg.reply_nodata_cmd (TC_R_INQ_TM_STS, DSP_OK, NO);
    match_sts = tc_glb_err; /* to eliminate warning caused by passing &intp_err */
    tc_msg.write_data (&match_sts, sizeof(LWORD), sts);

    /*
     * LTXun16902 - phu:  When status_len == 0, the data on cycle counter is screwed up.
     * I am not sure how important is status_len.  To be on a safe side, status_len can
     * be replaced with status.cmd.size as status_cmd.size >= status_len. For now, i just replace
     * status_len whenever it equals 0.
     */
    if (tc_glb_err == STS_OK)
    {
        /* send sd data from tm if we had no errors */
        if (status_cmd.flags == RD_HTML_STATUS) /* HTML status length is variable */
        {
            tc_msg.write_data (&status_len, sizeof(LWORD), sts);
            tc_msg.write_data (status, status_len, sts);
        }
        else
            tc_msg.write_data (status, status_cmd.size, sts);   /* LTXun16902 */       
    }
    
    tc_msg.close_write(sts);

    /*
    ** Free allocated areas.
    */
    if (ap != (WORD *)NULL)
        tcfree(ap);
    if (status != (BYTE *)NULL)
        tcfree(status);

    }


/*-h- VOID send_alarm_sts (head_set)
**
**
**  Send_alarm_sts replies with the current status of alarms. 
**  If a long status is requested, all the alarming status'
**  are returned.  If a short status is requested, only a boolean 
**  indicating the presence or absence of alarms is returned. 
*/
VOID send_alarm_sts()
    { 
    TC_ALARM_STS_T          cmd;
    TC_SHORT_ALARM_STS_T    short_sts; 
    TC_LONG_ALARM_STS_H     long_sts;
    LWORD                   alarms[100];
    INT                     num_alarms, i;
    TC_ALARM_CHAN_STS       chan_alarms[100], *pchan;
    STS                     sts;

    tc_msg.read_data(&cmd, sizeof (TC_ALARM_STS_T), sts); 
     
    tc_msg.reply_nodata_cmd (TC_R_INQ_ALARM_STS, DSP_OK, NO);
 
    /*read alarms and write reply*/
    if (cmd.long_sts == TC_LONG_ALARM_STATUS) 
        { 
#ifdef DEBUG_ON
        if (debug_status)
            pr (P_LOG,"> Read Alarms:  Long status.\n");
#endif
        clear_word((WORD *) &alarms[0], (sizeof(alarms)/sizeof(WORD)));
        num_alarms = 0;
        long_sts.num_alarms = num_alarms; 
        tc_msg.write_data (&long_sts, sizeof (long_sts), sts);
        tc_msg.write_data (alarms, num_alarms * sizeof (LWORD), sts); 
        }                                          
    else if (cmd.long_sts == TC_LONG_ALARM_CHAN_STATUS) 
        {
#ifdef DEBUG_ON
        if (debug_status)
            pr (P_LOG,"> Read Alarms, CHANNELS:  Long status.\n");
#endif
        clear_word((WORD *) &chan_alarms[0], (sizeof(chan_alarms)/sizeof(WORD)));
        for (i = 0, pchan = &chan_alarms[0]; i < 100; ++i, ++pchan)
            {
            pchan->len = 10;
            }
        num_alarms = 0;
        long_sts.num_alarms = num_alarms; 
        tc_msg.write_data (&long_sts, sizeof (long_sts), sts);
        tc_msg.write_data (chan_alarms, num_alarms * sizeof (TC_ALARM_CHAN_STS), sts); 
        }
    else if (cmd.long_sts == TC_SHORT_ALARM_STATUS)
        {
#ifdef DEBUG_ON
        if (debug_status)
            pr (P_LOG,"> Read Alarms:  Short status.\n");
#endif
        short_sts.alarms = read_alarms();
        tc_msg.write_data(&short_sts, sizeof (short_sts), sts); 
        } 
    tc_msg.close_write(sts);

    }


/*-h- VOID send_extm_switches (head_set)
**
**
**  TC_SEND_EXTM_SW command from the dsp80.
**  Sends an action packet to the tm containing status switches.
*/
VOID send_extm_switches()
    {
    TC_SEND_SWITCHES_T        switches_cmd;
    WORD                     *ap = (WORD *)NULL;
    FAST DEV_ENT             *tm;
    BYTE                     *switches = (BYTE *)NULL;
    LWORD                     match_sts;
    WORD                      switches_len;
    WORD                     *ap_ptr;
    STS                       sts;
    
    /* Read in the command and the action packet.
     */
    tc_msg.read_data (&switches_cmd, sizeof(TC_SEND_SWITCHES_T), sts);
    switches_len = strlen(switches_cmd.switches) + 1;
    
    ap = (WORD *)tcalloc ( ((switches_len + 1 + 6)+2)& ~1, 1);/*Even num bytes*/

    /* Make sure that the bytes are aligned first before giving up */
    if(ap == NULL)
      ap = (WORD *)tcalloc (switches_len + 2 + 6, 1);

    if (ap == NULL)
        {
        match_sts = tc_glb_err = TC_OUT_OF_MEMORY;
        tc_msg.gobble_data(sts);
        tc_msg.reply_nodata_cmd (TC_R_SEND_EXTM_SW, match_sts, NO);
        tc_msg.write_data (&match_sts, sizeof (LWORD), sts);
        tc_msg.close_write (sts);
        
        return;
        }

    ap_ptr = ap;
    
    /* length in words of action packet including itself */
    *ap_ptr++ = switches_len/2 + 4; 

    /* save spot for opcode */
    *ap_ptr++ = switches_cmd.opcode;
      
    memcpy (ap_ptr, switches_cmd.switches, switches_len);

    ap_ptr+= ((switches_len/2) + (switches_len % 2));
    
    /* end of action packet */    
    *ap_ptr++ = 1;

    tm = &(resources.restab[switches_cmd.dev_id]);

    /* Sent the action packet to the TM using its "apdisp" routine.
     */
    (*tm->apdisp)(ap, tm);

    /*
    ** Set up the reply to the dsp80.  Return the switches (intp_err)
    ** and the switches data if no error conditions found.
    */
    tc_msg.reply_nodata_cmd (TC_R_SEND_EXTM_SW, DSP_OK, NO);
    match_sts = tc_glb_err; /* to eliminate warning caused by passing &intp_err */
    tc_msg.write_data (&match_sts, sizeof(LWORD), sts);
    
    tc_msg.close_write(sts);

    /*
    ** Free allocated areas.
    */
    if (ap != (WORD *)NULL)
        tcfree(ap);
    if (switches != (BYTE *)NULL)
        tcfree(switches);
    }
#endif // UNUSED_CADENCE

