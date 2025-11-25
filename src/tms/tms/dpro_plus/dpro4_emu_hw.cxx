/*
**  dpro4_emu_hw.cxx
**
**  Copyright 7/2002   LTX Corp
**
**  Created by Bryon Daly
**
*/

#if defined(VXWORKS)
#include <vxLib.h>
//#include <taskLib.h>
#include "VxWorks/ppc603/target/mcp750.dpro/evBoardStuff.hxx"
#endif  /* defined(VXWORKS) */
#include <DPROInterrupt.h>
#include <stdio.h>
#include <string.h>
//#include <timers.h>
//#include <evAMCC.hxx>
//#include <evClk.hxx>
//#include <usrConfig.h>
//#include <loadLib.h>
//#include <stdlib.h>
//#include <string.h>
//#include <ctype.h>
//#include <time.h>
//#include <errno.h>
//#include <math.h>
//#include <sys/types.h>
#include <tms/DPRO_FunctionPackets.hxx>
#include <tms/TMSContext.hxx>
#include "DPROGlue.hxx"
//#include "DPRO_lite.hxx"
//#include "DPROPattern.hxx"

//#define CBANKSEL_BANKS 8

//#include <tms/dsp_supp_compiler.h>
//#include "dsp_rcv_capture.hxx"
//#include <tms/dpro_compiler.h>
//#include "dsp_rcv_hw.hxx"
//#include <stddef.h>
//#include <mtplib/evx_typedefs.hxx>
//#include <tms/TMSPacket.hxx>

//#include <tms/TMSContext.hxx>
//#include "DPROGlue.hxx"
//#include "DPRO_lite.hxx"
#include <tms/dsp_supp_compiler.h>
#include <tms/dpro_compiler.h>
#include "dsp_rcv_capture.hxx"
//#include "dsp_rcv_hw.hxx"
#include "dpro4_emu_setup.hxx"
#include "dpro4_emu_disp.hxx"
#include "dpro4_emu_hw.hxx"
#include "dpro4_emu_commands.hxx"
//#include "dsp_rcv_task.hxx"

#define PREP_SUCCESS 1  // success
//#define PREP_UNSUCC  0  // unsuccessful, but no error generated
#define PREP_ERR    -1  // failure return status generated


VOID DumpCPMData(unsigned long addr, int len);  // proto from DPROPattern.cxx

// The async_error struct tracks if we've generated any errors during
// the end capture event handling.  These errors are later sent synchronously
// to the extm dpro driver.  We do not want to send them now, because they could
// potentially disrupt other communication from the main dpro4 task here to the
// extm dpro, or they could arrive when the extm dpro is expecting something else,
// and be lost.
ASYNC_ERROR_STATUS async_error;

#if !defined(TMS_SIM)


/*-h- void dpro4HugoDownLoad(PtrCaptObj pCapt)
**
*/
void dpro4HugoDownLoad(WORD loc_chan)
    {
    UINT32 *srcptr,*endptr;  //*destptr, 
    WORD *destptrw;
    UINT32 amount_to_copy, remainder_to_copy;
    UINT32 capture_size;
    WORD capt_pos;
    CAPTURE_QUEUE *pCQ = &dpro4_emu_state[loc_chan].data_queue;
    BOOL wrap_capt;

    DBG_DPRO4_CAPT(printf("dpro4HugoDownLoad called\n"));

    // An asynchronous error has already occurred, but not yet been reported/cleared;
    // just bail out
    if (async_error.error)
        {
        printf("An async_error has already occurred and has not been reported/cleared.  \n"
               "Exiting dpro4HugoDownLoad()\n", loc_chan);
        return;
        }

    if ((loc_chan < 1) || (loc_chan > NUM_DPRO4_CHANS))
        {
        // set async error info for later (synchronous) error reporting to dpro extm
        async_error.error = true;
        sprintf(async_error.msg, "INTERNAL ERROR: invalid chan (%d) passed to dpro4HugoDownLoad! (dpro%d)\n",
                loc_chan, dpro_bank);
        printf("%s", async_error.msg);
        async_error.err_reply = DPRO4EMU_ERROR_STS;
        async_error.err_code = DPRO4EMU_ERR_INTERN_ERROR;
        return;
        }

    int Adrc = dpro4_emu_hw_info[loc_chan].address_cont;
    int datac = dpro4_emu_hw_info[loc_chan].data_cont;
    unsigned long *offset = dpro4_emu_hw_info[loc_chan].memory_address;

    DBG_DPRO4_CAPT(printf("Collecting data for dpro channel %d\n", loc_chan));
    //    printf("Collecting data for dpro channel %d\n", loc_chan);
    //printf("Adrc = %d   datac = %d\n", Adrc, datac);

    // Adrc coming in should be either DPRO_ADRC_A (A0) or DPRO_ADRC_B (B0)
    if ((Adrc >= 4) || (Adrc < 0))
        {
        // set async error info for later (synchronous) error reporting to dpro extm
        async_error.error = true;
        sprintf(async_error.msg, "INTERNAL ERROR: invalid address_cont (%d) in capture "
                "on loc_chan %d (dpro%d)\n",
                Adrc, loc_chan, dpro_bank);
        printf("%s", async_error.msg);
        async_error.err_reply = DPRO4EMU_ERROR_STS;
        async_error.err_code = DPRO4EMU_ERR_INTERN_ERROR;
        return;
        }

    if (!dpro4_emu_state[loc_chan].histogram)  // if not a histogram
        {
        UINT32 BusyStatus = *(evADRCADDR(Adrc, 0x104));
        UINT32 IsBusy = BusyStatus & (datac ? 0x040000 : 0x020000);

        //printf("IsBusy = 0x%x Adrc = %d (%x) datac = %d offset = 0x%x\n"
        //       "Busy Status = 0x%x other Busy Status = 0x%x\n", IsBusy, Adrc,
        //       evADRCADDR(Adrc, 0x104), datac, offset[(IsBusy ? 1 : 0)],
        //       BusyStatus, *(evADRCADDR(Adrc + 1, 0x104)));
        int adrc = Adrc + (IsBusy ? 1 : 0);
        srcptr = evMMEMADDR(adrc, datac, offset[(IsBusy ? 1 : 0)]);

        // capture size was being evaluated incorrectly here (see commented line below).
        // I believe IsBusy determines whether Adrc or Adrc+1 should be used, not c4/c8.
        // capture_size = (IsBusy ? *(evADRCADDR(Adrc,  0xc8)) : *(evADRCADDR(Adrc, 0xc4)));
        // I have determined the c4/c8 addresses correspond to low/high capture pin
        // ranges.  (ie: c4 is for loc_chan 1 (A Low, pins 0-63) and c8 is for
        // loc_chan 2 (A High, pins 64-127)), and similarly for loc_chans 3 & 4.

        capture_size = ((loc_chan % 2) ? *(evADRCADDR(adrc, 0xc4)): *(evADRCADDR(adrc,  0xc8)));
        //printf("*evADRCADDR(Adrc,  0xc8) = %ld    *evADRCADDR(Adrc, 0xc4) = %ld\n",
        //       *(evADRCADDR(Adrc,  0xc8)), *(evADRCADDR(Adrc, 0xc4)));
        }

    //printf("masked Adrc(%d)     c8: 0x%x   c4: 0x%x\n", Adrc,
    //       *(evADRCADDR(Adrc, 0xc8))&0x1FFFF, *(evADRCADDR(Adrc, 0xc4))&0x1FFFF);
    //printf("masked Adrc+1(%d)   c8: 0x%x   c4: 0x%x\n", Adrc+1,
    //       *(evADRCADDR(Adrc+1, 0xc8))&0x1FFFF, *(evADRCADDR(Adrc+1, 0xc4))&0x1FFFF);
    //printf("capture_size = 0x%x  (rem = 0x%x)\n", capture_size, capture_size>>17);
    capture_size &= 0x1FFFF; // upper bits sometimes have crap in them

    DBG_DPRO4_CAPT(printf("capture_size = %ld\n", capture_size));
    //printf("capture_size = %ld\n", capture_size);

    // There's a design flaw that if we capture exactly 128K points,
    // (ie: filling the memory completely, the counter wraps to 0,
    // which is indistinguishable from having captured 0 data.
    // the old driver code ignored this count and just grabbed
    // however much data the sample size specified, so users
    // often set 128K as their sample size and it worked, so we
    // must support this for back compatibility.
    if (capture_size == 0)
        capture_size = 0x20000;

    amount_to_copy = capture_size;
    //printf("amount_to_copy = %1d\n", amount_to_copy);

    // grab the capture queue's semaphore before accesing queue stuff
    DBG_DPRO4_SEM(printf("dpro4HugoDownLoad: taking capture queue semaphore\n"));
    semTake(pCQ->semMutex, WAIT_FOREVER);

    if (!push_capture(loc_chan, amount_to_copy, capt_pos))
        {
        // set async error info for later (synchronous) error reporting to dpro extm
        async_error.error = true;
        sprintf(async_error.msg, "ERROR: dpro4HugoDownLoad unable to add another capture to queue\n");
        printf("%s", async_error.msg);

        // don't forget to release the semaphore!
        DBG_DPRO4_SEM(printf("dpro4HugoDownLoad: releasing capture queue semaphore\n"));
        semGive(pCQ->semMutex);

        // No need to send error message from here - push capture takes care of that
        return;
        }

    destptrw = &pCQ->data[pCQ->capt_start[capt_pos]];
    DBG_DPRO4_CAPT(printf("capt_pos: %d   dest index: %ld   dest addr: 0x%lx\n", capt_pos,
                       pCQ->capt_start[capt_pos],
                       &pCQ->data[pCQ->capt_start[capt_pos]]));

    if (pCQ->capt_wrap_size[capt_pos] == 0)  // do we need to wrap data in queue?
        {
        wrap_capt = FALSE;
        remainder_to_copy = 0;
        }
    else
        {
        wrap_capt = TRUE;
        remainder_to_copy = amount_to_copy - pCQ->capt_wrap_size[capt_pos];
        amount_to_copy = pCQ->capt_wrap_size[capt_pos];
        DBG_DPRO4_CAPT(printf("need to wrap data in queue: wrap at index: %ld  remainder: %ld\n",
               amount_to_copy, remainder_to_copy));
        }

    // optimize a bit and set endptr instead of using a loop counter AND incrementing ptrs
    endptr = srcptr + amount_to_copy;

    DBG_DPRO4_CAPT(printf("Reading %d words from src 0x%08X to dst 0x%08X  (endptr 0x%08x)\n",
                     amount_to_copy, (UINT32)srcptr, (LWORD)destptrw, (UINT32)endptr));

    if ((srcptr != NULL) && (destptrw != NULL))
        {
        int ct=1;
        DBG_DPRO4_CAPT(printf("data:\n"));
        for(srcptr; srcptr < endptr;)
            {
            if (dpro4_debug_flag & DPRO4_DBG_CAPT)
                {
                if (ct <= 24)
                    {
                    printf("%08x ", *srcptr);
                    if (!(ct++ % 8))
                        printf("\n");
                    }
                }
            //*destptr++ = *srcptr++;
            *destptrw++ = (WORD)(*srcptr++ & 0xffff);
            }
        DBG_DPRO4_CAPT(printf("\n"));
        }
    else
        {
        // set async error info for later (synchronous) error reporting to dpro extm
        async_error.error = true;
        sprintf(async_error.msg, "INTERNAL ERROR: null source or destination pointer: "
                "0x%08x   0x%08x   (dpro%d, loc_chan %d)\n",
                srcptr, destptrw, dpro_bank, loc_chan);
        printf("%s", async_error.msg);

        // don't forget to release the semaphore!
        DBG_DPRO4_SEM(printf("dpro4HugoDownLoad: releasing capture queue semaphore\n"));
        semGive(pCQ->semMutex);

        // return error code to dpro driver
        async_error.err_reply = DPRO4EMU_ERROR_STS;
        async_error.err_code = DPRO4EMU_ERR_INTERN_ERROR;
        return;
        }

    if (wrap_capt)
        {
        //printf("wrapped capture: capturing remainder of data\n");

        destptrw = &pCQ->data[0];  // wrapped portion starts at data index 0

        // optimize a bit and set endptr instead of using a loop counter AND incrementing ptrs
        endptr = srcptr + remainder_to_copy;

        DBG_DPRO4_CAPT(printf("Reading %d words from src 0x%08X to dst 0x%08X  (endptr 0x%08x)\n",
                         remainder_to_copy, (UINT32)srcptr, (LWORD)destptrw, (UINT32)endptr));

        if ((srcptr != NULL) && (destptrw != NULL))
            {
            int ct=1;
            DBG_DPRO4_CAPT(printf("data:\n"));
            for(srcptr; srcptr < endptr;)
                {
                if (dpro4_debug_flag & DPRO4_DBG_CAPT)
                    {
                    if (ct <= 24)
                        {
                        printf("%08x ", *srcptr);
                        if (!(ct++ % 8))
                            printf("\n");
                        }
                    }
                *destptrw++ = (WORD)(*srcptr++ & 0xffff);  // 16 bit data only 
                }
            DBG_DPRO4_CAPT(printf("\n"));
            }
        else
            {
            // set async error info for later (synchronous) error reporting to dpro extm
            async_error.error = true;
            sprintf(async_error.msg, "INTERNAL ERROR: null source or destination pointer: "
                    "0x%08x   0x%08x   (dpro%d, loc_chan %d)\n",
                    srcptr, destptrw, dpro_bank, loc_chan);
            printf("%s", async_error.msg);

            // don't forget to release the semaphore!
            DBG_DPRO4_SEM(printf("dpro4HugoDownLoad: releasing capture queue semaphore\n"));
            semGive(pCQ->semMutex);

            // return error code to dpro driver
            async_error.err_reply = DPRO4EMU_ERROR_STS;
            async_error.err_code = DPRO4EMU_ERR_INTERN_ERROR;
            return;
            }
        }

    //push_capture(loc_chan, pBuf);
    if (dpro4_debug_flag & DPRO4_DBG_CAPT)
        {
        show_capture_queue(loc_chan);
        }

    // don't forget to release the semaphore!
    DBG_DPRO4_SEM(printf("dpro4HugoDownLoad: releasing capture queue semaphore\n"));
    semGive(pCQ->semMutex);
    }


/*-h- void dpro4HugoProcessDMA(UINT32 key)
**
*/
void dpro4HugoProcessDMA(UINT32 key)
    {
    DBG_DPRO4_CAPT(printf("dpro4HugoProcessDMA(0x%lx) called!!!\n", (key & 0x1FFFF)));

    // An asynchronous error has already occurred, but not yet been reported/cleared;
    // just bail out
    if (async_error.error)
        {
        printf("An async_error has already occurred and has not been reported/cleared.  \n"
               "Exiting dpro4HugoDownLoad()\n");
        return;
        }

    // check to make sure we're not running this accidentally
    if (!DPRO4EmuMode)
        {
        // set async error info for later (synchronous) error reporting to dpro extm
        async_error.error = true;
        sprintf(async_error.msg, "INTERNAL ERROR: dpro4HugoProcessDMA called while not in "
                "dpro4 compatibility mode   (dpro%d)\n", dpro_bank);
        printf("%s", async_error.msg);
        async_error.err_reply = DPRO4EMU_ERROR_STS;
        async_error.err_code = DPRO4EMU_ERR_3GL_MODE;
        return;
        }

    key &= 0x1FFFF;  // mask off undesired bits, since there may be crud in them

    for (WORD loc_chan = 1; loc_chan <= NUM_DPRO4_CHANS; loc_chan++)
        {
        if ((1 << (loc_chan-1)) & key)
            {
            if (dpro4_emu_state[loc_chan].active_chan == TRUE)
                {
                DBG_DPRO4_CAPT(printf("Performing capture download on local channel %d\n", loc_chan));
                dpro4HugoDownLoad(loc_chan);
                }
            else
                {
                DBG_DPRO4_CAPT(printf("Capture trigger on inactive local channel %d - ignoring\n", loc_chan));
                }
            }
        else
            {
            DBG_DPRO4_CAPT(printf("Key (%ld) does not match local channel %d\n", key, loc_chan));
            }
        }
    }


boolean dpro4LoadCPM(ThreadPinGroupCapt *pThrdCaptures, evt_TMSActionPacket &rplyPkt)
    {
    WORD chan, cpm_side = 0;
    boolean activity_found = FALSE;

    boolean cpm_a_active = FALSE, cpm_b_active = FALSE;
    boolean both_cpm_active = FALSE;
    PtrDproPG cpm_a_pg = (PtrDproPG)NULL, cpm_b_pg = (PtrDproPG)NULL;

    LWORD chan_bits, strobe_bits;
    INT key_value;
    char replyBuff[512];

    if (dpro4_debug_flag & DPRO4_DBG_CPM)
        {
        printf("\n*********************\n");
        printf("dpro4LoadCPM:\n");
        printf("\tSeqID: 0x%08x    ThrdID: 0x%08x\n", pThrdCaptures->seq_id,
               pThrdCaptures->thrd_id);
        }

    // BKD TODO: add stuff to track if we've already loaded CPM with the exact 
    //           same setup, and bail out if we have, to save time

    // clear out CPM quickly
    resetCPM(FAST_RESET);

    /*
    ** loop through all chans, verifying pingroup exists (non-null) on active channels,
    ** determiing if CPM A/B are active, and making sure that the chan 1/2 and 3/4
    ** pairs do not have conflicting pingroups
    */
    for (chan = 1; chan <= NUM_DPRO4_CHANS; chan++)
        {
        // only look at active channels
        if (dpro4_emu_state[chan].active_chan == TRUE)
            {
            // check if pg ptr is null
            if (dpro4_emu_state[chan].pingroup == (PtrDproPG)NULL)
                {
                // try one more time to find a matching pin group, since it may not have existed
                // yet at connect time
                dpro4_emu_state[chan].pingroup = findPinGroup(dpro4_emu_state[chan].numPins,
                                                           dpro4_emu_state[chan].pinlist);
                if (dpro4_emu_state[chan].pingroup == (PtrDproPG)NULL)
                    {
                    // we still haven't found a matching pin group - error and bail out
                    // The DSP_Rcv_run_seq_thread command that calls us comes down from ev_exec,
                    // so we should return the error to ev_exec, rather than to the dpro4 driver
                    sprintf(replyBuff, "DPRO4 compatibility mode error: no CPM/pingroup "
                            "info found for channel %d\n", chan);
                    printf("\t===> %s", replyBuff);
                    dump_pins(dpro4_emu_state[chan].numPins, dpro4_emu_state[chan].pinlist);
                    ReturnStatus(rplyPkt, DSP_Rcv_run_seq_thread, EV_DSP_RCV_NO_CPM_FOUND, replyBuff);
                    return FALSE;
                    }
                }
            activity_found = TRUE;
            if (chan <= 2)  // if we're looking at chans 1 or 2
                {
                if (!cpm_a_pg)  // if we haven't determined a pingroup for CPM A yet
                    {
                    cpm_a_active = TRUE;
                    cpm_a_pg = dpro4_emu_state[chan].pingroup;
                    }
                else if (cpm_a_pg != dpro4_emu_state[chan].pingroup)  // if the lower and upper chans
                    {                                              // have conflicting pgs
                    // The DSP_Rcv_run_seq_thread command that calls us comes down from ev_exec,
                    // so we should return the error to ev_exec, rather than to the dpro4 driver
                    sprintf(replyBuff, "DPRO4 compatibility mode error - CPM for channels 1 and "
                            "2 must belong to the\nsame multisite pin group for dpro_lite "
                            "hardware.  The pin lists for these\n"
                            "channels correspond to different pin groups: '%s' and '%s'\n",
                            dpro4_emu_state[1].pingroup->name, dpro4_emu_state[2].pingroup->name);
                    printf("\t===> %s", replyBuff);
                    ReturnStatus(rplyPkt, DSP_Rcv_run_seq_thread, EV_DSP_RCV_INV_SETUP_REQ,
                                 replyBuff);
                    return FALSE;
                    }
                }
            else  // we're looking at chans 3 or 4
                {
                if (!cpm_b_pg)  // if we haven't determined a pingroup for CPM B yet
                    {
                    cpm_b_active = TRUE;
                    cpm_b_pg = dpro4_emu_state[chan].pingroup;
                    }
                else if (cpm_b_pg != dpro4_emu_state[chan].pingroup)  // if the lower and upper chans
                    {                                              // have conflicting pgs
                    // The DSP_Rcv_run_seq_thread command that calls us comes down from ev_exec,
                    // so we should return the error to ev_exec, rather than to the dpro4 driver
                    sprintf(replyBuff, "DPRO4 compatibility mode error - CPM for channels 3 and "
                            "4 must belong to the\nsame multisite pin group for dpro_lite "
                            "hardware.  The pin lists for these\n"
                            "channels correspond to different pin groups: '%s' and '%s'\n",
                            dpro4_emu_state[3].pingroup->name, dpro4_emu_state[4].pingroup->name);
                    printf("\t===> %s", replyBuff);
                    ReturnStatus(rplyPkt, DSP_Rcv_run_seq_thread, EV_DSP_RCV_INV_SETUP_REQ,
                                 replyBuff);
                    return FALSE;
                    }
                }

            DBG_DPRO4_PREP(printf("Chan %d  (pingroup '%s') active\n", chan,
                               dpro4_emu_state[chan].pingroup->name));
            DBG_DPRO4_PREP(dump_pins(dpro4_emu_state[chan].numPins, dpro4_emu_state[chan].pinlist));
            }
        else
            {
            DBG_DPRO4_PREP(printf("Chan %d inactive\n", chan));
            }
        }

    if (!activity_found)
        {
        DBG_DPRO4_PREP(printf("no active channels, exiting\n"));
        return (TRUE);  // this isn't an error condition
        }

    //
    // go through CPM A's (and maybe B's) pingroup, adding all strobes and EL's
    //
    if (cpm_a_active)
        {
        // if CPM B is also active, check to see if they're using the same pg
        if (cpm_b_active && (cpm_a_pg == cpm_b_pg))
            {
            // if both CPM use the same pg, we can set them simultaneously
            both_cpm_active = TRUE;
            DBG_DPRO4_CPM(printf("CPM A & B active, both using pg '%s'\n", cpm_a_pg->name));
            }
        else
            {
            both_cpm_active = FALSE;
            DBG_DPRO4_CPM(printf("CPM A active, using pg '%s'\n", cpm_a_pg->name));
            }

        // set CPM end capture bits for CPM A and possibly CPM B
        chan_bits = StrobePPC | CompleteA | ((both_cpm_active) ? CompleteB : NoAction);

        // set cpm strobe bits individually for every dpro channel
        strobe_bits = (((dpro4_emu_state[1].active_chan) ? ShiftA0 : NoAction) |
                       ((dpro4_emu_state[2].active_chan) ? ShiftA1 : NoAction) |
                       // Note: set strobe bits on chans 3 & 4 only when we're programming
                       // both cpms at once!
                       (((dpro4_emu_state[3].active_chan) && (both_cpm_active)) ? ShiftB0 : NoAction) |
                       (((dpro4_emu_state[4].active_chan) && (both_cpm_active)) ? ShiftB1 : NoAction));

        // We can use the bits of this key value to tell which dpro channels to read data from
        key_value = (((dpro4_emu_state[1].active_chan) ? 0x01 : 0x0) |
                     ((dpro4_emu_state[2].active_chan) ? 0x02 : 0x0) |
                     (((both_cpm_active)&&(dpro4_emu_state[3].active_chan)) ? 0x04 : 0x0) |
                     (((both_cpm_active)&&(dpro4_emu_state[4].active_chan)) ? 0x08 : 0x0));

        DBG_DPRO4_CPM(printf("key_value: 0x%lx\n", key_value));
        DBG_DPRO4_CPM(printf("chan_bits: 0x%08lx\n", chan_bits));
        DBG_DPRO4_CPM(printf("strobe_bits: 0x%08lx\n", strobe_bits));

        /*
        ** add pin group's stobes to CPM
        */
        DBG_DPRO4_CPM(printf("****adding strobes on pin group '%s' on CPM A%s\n", cpm_a_pg->name,
               (both_cpm_active) ? " & B" : ""));
        PtrDspRcvLoc pStrb = cpm_a_pg->pStrbList;
        if (pStrb == (PtrDspRcvLoc)NULL)
            {
            DBG_DPRO4_CPM(printf("Empty strobe list for pg '%s'\n", cpm_a_pg->name));
            }
        while (pStrb != (PtrDspRcvLoc)NULL)
            {
            DBG_DPRO4_CPM(printf("strobe seq: 0x%08x   strobe thrd: 0x%08x   locType: %d\n",
                               pStrb->loc->sequenceId, pStrb->loc->threadId, pStrb->locType));
            // only add strobes for our sequence/thread
            if ((pStrb->loc->sequenceId == pThrdCaptures->seq_id) &&
                (pStrb->loc->threadId == pThrdCaptures->thrd_id))
                {
                LWORD cpmct = 0;
                DBG_DPRO4_CPM(printf("   ==>matching Strobe DspRcvLoc found:\n"));
                for (INT i=0; i < pStrb->loc->numLoc; i++)
                    { 
                    DBG_DPRO4_CPM(printf("      CPM addr: %#08x\n", pStrb->loc->physAddr[i]));

                    // add strobe address to our CPM
                    CPMLocs[cpmct] = pStrb->loc->physAddr[i];
                    CPMLocs_in_use[Total_CPMLocs_in_use++] = pStrb->loc->physAddr[i];
                    CPMData[cpmct] = NoChange;   // strobes don't use data field; leave data alone
                    CPMCtrl[cpmct++] = ev_DPRO_CPMControl(strobe_bits);
                    }
                // strobes don't use cpm data field - so don't worry about needing to
                // use MergePatternAndData
                MergePattern(CPMLocs, cpmct, CPMCtrl, CPMData);
                }
            else
                {
                DBG_DPRO4_CPM(printf("   ==>non matching DspRcvLoc found\n"));
                }
            pStrb = pStrb->pNextLoc;
            }
        
        /*
        ** add any matching EL's on the PG from matching seq/threads
        ** Note, we don't support bank switches in dpro4 emu mode
        */
        DBG_DPRO4_CPM(printf("****adding EL's on pin group '%s' on CPM A%s\n", cpm_a_pg->name,
               (both_cpm_active) ? " & B" : ""));
        PtrCaptMemEntry pCMList = cpm_a_pg->pCaptMemList;
        if (pCMList == (PtrCaptMemEntry)NULL)
            {
            DBG_DPRO4_CPM(printf("Empty capture list for pg '%s'\n", cpm_a_pg->name));
            }
        while (pCMList != (PtrCaptMemEntry)NULL)  // for all capture mem list entries
            {
            // in dpro4 mode, we don't actually care about capture names, but since
            // we're using the 3GL+ struct setup, we're stuck with them
            DBG_DPRO4_CPM(printf("  adding end locations for Capture: '%s'\n", pCMList->name));
            ///////////////////////////
            // loop though all End Locations 
            ///////////////////////////
            PtrDspRcvLoc pCMem =  pCMList->pEndCaptLocs;
            if (pCMem == (PtrDspRcvLoc)NULL)
                {
                DBG_DPRO4_CPM(printf("Empty EL pCMem list\n"));
                }
            while (pCMem != (PtrDspRcvLoc)NULL)  // for all end capture loc structs
                {
                // only add EL's for our sequence/thread
                if ((pCMem->loc->sequenceId == pThrdCaptures->seq_id) &&
                    (pCMem->loc->threadId == pThrdCaptures->thrd_id))
                    {
                    LWORD cpmct = 0;
                    DBG_DPRO4_CPM(printf("   ==>matching End Loc DspRcvLoc found:\n"));
                    for (INT i=0; i < pCMem->loc->numLoc; i++)
                        {
                        DBG_DPRO4_CPM(printf("      CPM addr: %#04x\n", pCMem->loc->physAddr[i]));

                        // add EL addresses to our CPM
                        CPMLocs[cpmct] = pCMem->loc->physAddr[i];
                        CPMLocs_in_use[Total_CPMLocs_in_use++] = pCMem->loc->physAddr[i];
                        CPMData[cpmct] = key_value;  // bits in key show which dpro chans have EL here
                        CPMCtrl[cpmct++] = ev_DPRO_CPMControl(chan_bits);
                        }
                    // unlike in with end locs in CPM B below, we don't need to use
                    // MergePatternAndData here because we program CPM A first so there is no danger
                    // of overwriting CPM B-specific keys.
                    MergePattern(CPMLocs, cpmct, CPMCtrl, CPMData);
                    }
                else
                    {
                    DBG_DPRO4_CPM(printf("   ==>non matching EL DspRcvLoc found\n"));
                    }
                pCMem = pCMem->pNextLoc;
                }  // end while (pCMem != (PtrDspRcvLoc)NULL)
            pCMList = pCMList->pNextCaptMem;
            }  // end  while (pCMList != (PtrCaptMemEntry)NULL)
        }  // end if (cpm_a_active)
    
    //
    // Now set up CPM B, unless we've already set it up along with CPM A
    //
    if (!both_cpm_active && cpm_b_active)
        {
        DBG_DPRO4_CPM(printf("CPM B active, using pg '%s'\n", cpm_b_pg->name));

        // set CPM end capture bits for CPM B (these will be merged with CPM A ctrl bits if nec.)
        chan_bits = StrobePPC | CompleteB;

        // set cpm strobe bits individually for every dpro channel
        strobe_bits = (((dpro4_emu_state[3].active_chan) ? ShiftB0 : NoAction) |
                       ((dpro4_emu_state[4].active_chan) ? ShiftB1 : NoAction));

        // We can use the bits of this key value to tell which dpro channels to read data from
        key_value = (((dpro4_emu_state[3].active_chan) ? 0x04 : 0x0) |
                     ((dpro4_emu_state[4].active_chan) ? 0x08 : 0x0));

        DBG_DPRO4_CPM(printf("key_value: 0x%lx\n", key_value));
        DBG_DPRO4_CPM(printf("chan_bits: 0x%08lx\n", chan_bits));
        DBG_DPRO4_CPM(printf("strobe_bits: 0x%08lx\n", strobe_bits));

        /*
        ** add pin group's stobes to CPM
        */
        DBG_DPRO4_CPM(printf("****adding strobes on pin group '%s' on CPM B\n", cpm_b_pg->name));
        PtrDspRcvLoc pStrb = cpm_b_pg->pStrbList;
        if (pStrb == (PtrDspRcvLoc)NULL)
            {
            DBG_DPRO4_CPM(printf("Empty strobe list for pg '%s'\n", cpm_b_pg->name));
            }
        while (pStrb != (PtrDspRcvLoc)NULL)
            {
            DBG_DPRO4_CPM(printf("strobe seq: 0x%08x   strobe thrd: 0x%08x   locType: %d\n",
                               pStrb->loc->sequenceId, pStrb->loc->threadId, pStrb->locType));
            // only add strobes for our sequence/thread
            if ((pStrb->loc->sequenceId == pThrdCaptures->seq_id) &&
                (pStrb->loc->threadId == pThrdCaptures->thrd_id))
                {
                LWORD cpmct = 0;
                DBG_DPRO4_CPM(printf("   ==>matching Strobe DspRcvLoc found:\n"));
                for (INT i=0; i < pStrb->loc->numLoc; i++)
                    { 
                    DBG_DPRO4_CPM(printf("      CPM addr: %#08x\n", pStrb->loc->physAddr[i]));

                    // add strobe address to our CPM
                    CPMLocs[cpmct] = pStrb->loc->physAddr[i];
                    CPMLocs_in_use[Total_CPMLocs_in_use++] = pStrb->loc->physAddr[i];
                    CPMData[cpmct] = NoChange;   // strobes don't use data field; leave data alone
                    CPMCtrl[cpmct++] = ev_DPRO_CPMControl(strobe_bits);
                    }
                // strobes don't use cpm data field - so don't worry about needing to
                // use MergePatternAndData
                MergePattern(CPMLocs, cpmct, CPMCtrl, CPMData);
                }
            else
                {
                DBG_DPRO4_CPM(printf("   ==>non matching DspRcvLoc found\n"));
                }
            pStrb = pStrb->pNextLoc;
            }
        
        /*
        ** add any matching EL's on the PG from matching seq/threads
        ** Note, we don't support bank switches in dpro4 emu mode
        */
        DBG_DPRO4_CPM(printf("****adding EL's on pin group '%s' on CPM B\n", cpm_b_pg->name));
        PtrCaptMemEntry pCMList = cpm_b_pg->pCaptMemList;
        if (pCMList == (PtrCaptMemEntry)NULL)
            {
            DBG_DPRO4_CPM(printf("Empty capture list for pg '%s'\n", cpm_b_pg->name));
            }
        while (pCMList != (PtrCaptMemEntry)NULL)  // for all capture mem list entries
            {
            // in dpro4 mode, we don't actually care about capture names, but since
            // we're using the 3GL+ struct setup, we're stuck with them
            DBG_DPRO4_CPM(printf("  adding end locations for Capture: '%s'\n", pCMList->name));
            ///////////////////////////
            // loop though all End Locations 
            ///////////////////////////
            PtrDspRcvLoc pCMem =  pCMList->pEndCaptLocs;
            if (pCMem == (PtrDspRcvLoc)NULL)
                {
                DBG_DPRO4_CPM(printf("Empty EL pCMem list\n"));
                }
            while (pCMem != (PtrDspRcvLoc)NULL)  // for all end capture loc structs
                {
                // only add EL's for our sequence/thread
                if ((pCMem->loc->sequenceId == pThrdCaptures->seq_id) &&
                    (pCMem->loc->threadId == pThrdCaptures->thrd_id))
                    {
                    LWORD cpmct = 0;
                    DBG_DPRO4_CPM(printf("   ==>matching End Loc DspRcvLoc found:\n"));
                    for (INT i=0; i < pCMem->loc->numLoc; i++)
                        {
                        DBG_DPRO4_CPM(printf("      CPM addr: %#04x\n", pCMem->loc->physAddr[i]));

                        // add EL addresses to our CPM
                        CPMLocs[cpmct] = pCMem->loc->physAddr[i];
                        CPMLocs_in_use[Total_CPMLocs_in_use++] = pCMem->loc->physAddr[i];
                        CPMData[cpmct] = key_value;  // bits in key show which dpro chans have EL here
                        CPMCtrl[cpmct++] = ev_DPRO_CPMControl(chan_bits);
                        }
                    // We need to use MergePatternAndData here because potentially it already has
                    // a key_value set in CPM A, and the regular MergePattern will cause that key
                    // to be overwritten by the CPM B key.  MergePatternAndData instead ORs the
                    // data here with the existing data
                    MergePatternAndData(CPMLocs, cpmct, CPMCtrl, CPMData);
                    }
                else
                    {
                    DBG_DPRO4_CPM(printf("   ==>non matching EL DspRcvLoc found\n"));
                    }
                pCMem = pCMem->pNextLoc;
                }  // end while (pCMem != (PtrDspRcvLoc)NULL)
            pCMList = pCMList->pNextCaptMem;
            }  // end  while (pCMList != (PtrCaptMemEntry)NULL)
        }  // end  if (!both_cpm_active && cpm_b_active)

    if (dpro4_debug_flag & DPRO4_DBG_CPM)
        {
        printf("Dumping CPM data\n");
        DumpCPMData(0, 100);
        }

    return (TRUE);
    }


#endif /* !defined(TMS_SIM) */


/*-h- word dpro4AppendSetupCacheEntry(evRegCache &Cache, int SetupStrInst,
**         ev_DPRO_CaptureMode SetupCapMode, ev_DPRO_CollectMode SetupColMode,
**         WORD *pins, int numChans,
**         int SetupWordSize, int setup_flags)
**
**  setup_flags is to allow a partial setting up of the hardware, either to do
**  just the mux stuff or the capture stuff separately.  I'm not sure if this
**  is necessary or workable, so ignore the flag for now and just do everything
*/
WORD dpro4AppendSetupCacheEntry(evRegCache &Cache, int SetupStrInst,
        ev_DPRO_CaptureMode SetupCapMode, ev_DPRO_CollectMode SetupColMode,
        WORD *pins, int numChans, int SetupWordSize, int setup_flags)
    {
    char replyBuff[256];

    DBG_DPRO4_SETUP(printf("dpro4AppendSetupCacheEntry() called (inst = %d)\n", SetupStrInst));
    //printf(" entry SetupStrInst = %d\n", SetupStrInst);
    // Rule for pingpong mode (Instances 0-15 program A0-A1/B0-B1 banks)
    if (SetupStrInst < 32)
        {
        int Inst = SetupStrInst + ( SetupStrInst < 8 ? 32 : 40 );
        WORD RetStatus;
        //printf("recursive Inst = %d\n", Inst);
        if ((RetStatus = dpro4AppendSetupCacheEntry(Cache, Inst, SetupCapMode, SetupColMode,
                                                  pins, numChans, SetupWordSize,
                                                  setup_flags)) == DPRO4EMU_ERR_OK)
            {
            // if 1st recursive call passes, do second recursive call 
            RetStatus = dpro4AppendSetupCacheEntry(Cache, Inst + 8, SetupCapMode, SetupColMode,
                pins, numChans, SetupWordSize, setup_flags);
            }

        // just return RetStatus we got from above
        return (RetStatus);
        }

    DBG_DPRO4_SETUP(printf("** SetupStrInst = 0x%04x (%dd)   SetupCapMode = 0x%x  SetupColMode = %#x\n"
                        "** pins[0] = %d   numChans = %d\n"
                        "** SetupWordSize = %#x   setup_flags = 0x%x\n",  SetupStrInst,
                        SetupStrInst, (int)SetupCapMode, (int)SetupColMode, pins[0], numChans,
                        SetupWordSize, setup_flags));
    LWORD Chans[16];
    for (int i = 0; i < numChans; i++)
        {
        Chans[i] = (LWORD)pins[i];
        //printf("Chans[%d] = %ld   pins[%d] = %d\n", i, Chans[i], i, pins[i]);
        }

    //printf("pins[1] = %d   numChans = %d\n", pins[1], numChans);
    // Add cache entries for the setup
    switch (SetupCapMode)
        {
        case DPRO_Serial:
            {
            DBG_DPRO4_SETUP(printf("    serial capture\n"));
            if (SetupWordSize < 2 || SetupWordSize > 16)
                {
                sprintf(replyBuff, "ERROR: serial mode only supports 2-16 bits.\n");
                printf("%s", replyBuff);
                return (DPRO4EMU_ERR_INV_WORD_SIZE);
                }
         
            int iter2;
            int bank = ( SetupStrInst - 32 ) / 4;

            //printf("SetupStrInst = 0x%lx   bank = %d\n", (int)SetupStrInst, bank);
            //printf("DXPT.Instances() = %d\n", DXPT.Instances());

            // Set the bank
            Cache.Append( CBANKSEL, 0, bank );

            Cache.Append( DMODESEL2, 0,
                DMODESEL2_MODESEL_Set( DMODESEL2_MODESEL_SER_DSP ) |// Set Serial DSP Mode
                DMODESEL2_NSITES_Set( DMODESEL2_NSITES_FOUR ) );

            Cache.Append( DCAPWIDTH, 0,
                DCAPWIDTH_WIDTH_Set( DCAPWIDTH_WIDTH_SER1B ) );  // Set the capture width accordingly

            // Fill out the crosspoint
            for (iter2=0; iter2<DXPT.Instances()/4; iter2++)
                {
                Cache.Append(DXPT, (SetupStrInst & 0x3) * 4 + iter2,// Set the Xpoints based on pins
                             (Chans[0]) & 0x3F );  // Bring this channel into the right range
                //printf("Append(DXPT, ((%d & 0x3) * 4 + %d) = %d, (%d & 0x3F) = %d)\n",
                //       (int)SetupStrInst, iter2, ((SetupStrInst & 0x3) * 4 + iter2),
                //       pins[0], (pins[0] & 0x3F));
                }

            // Fill out the data controller
            Cache.Append( APACNT, 0,
                APACNT_PACNT_Set( SetupWordSize-1 ) |               // Set the Pack Counter to 0
                APACNT_PACNTMSK_Set( APACNT_PACNTMSK_SER1 ) |       // Set the mask to serial
                APACNT_PACNTUPDN_Set( !SetupColMode ) );            // Set it to increase

            Cache.Append( ARACNT, 0,
                ARACNT_ADDR_Set( 0 ) |                              // Set the beginning address to 0
                ARACNT_DEPTH_Set( ARACNT_DEPTH_PING_PONG ) );       // Set the depth expansion to
                                                                    //   start with block 0
            Cache.Append( ARACNTMSK, 0,
                ARACNTMSK_ADDR_Set( 0x0FFFF ) );                    // Wrap at 64k

            break;
            }

        case DPRO_Parallel:
            {
            DBG_DPRO4_SETUP(printf("    parallel capture\n"));
            if ((SetupStrInst & 0x3) >= 1)
                {
                sprintf(replyBuff, "ERROR: instance out of range for bit size\n");
                printf("%s", replyBuff);
                return (DPRO4EMU_ERR_INTERN_ERROR);
                }

            int iter2, iter3;
            int bank = ( SetupStrInst - 32 ) / 4;
            //DBG_DPRO4_SETUP(printf("SetupStrInst = 0x%lx   bank = %d\n", (int)SetupStrInst, bank));
            //DBG_DPRO4_SETUP(printf("DXPT.Instances() = %d\n", DXPT.Instances()));

            // Set the bank
            Cache.Append( CBANKSEL, 0, bank );
            Cache.Append( DMODESEL2, 0,
                DMODESEL2_MODESEL_Set( DMODESEL2_MODESEL_PARA_DSP ) |// Set Parallel DSP Mode
                DMODESEL2_NSITES_Set( DMODESEL2_NSITES_ONE ) );     // Set it to use one site
            Cache.Append( DCAPWIDTH, 0,
                DCAPWIDTH_WIDTH_Set( DCAPWIDTH_WIDTH_PAR ) );  // Set the capture width accordingly

            if( SetupColMode == DPRO_LSB_First )
                {
                //printf("mode = DPRO_LSB_First   numChans = %d\n", numChans);
                // Fill out the crosspoint
                for (iter2=0, iter3=numChans-1; iter2<DXPT.Instances();
                    iter2++, iter3--)
                    {
                    // Set the data controller
                    if( iter3 >= 0 )
                        {
                        Cache.Append( DXPT, iter2, // Set the crosspoints based on pins
                            (Chans[iter3]) & 0x3F );   // Bring this channel into the right range
                        //printf("Append(DXPT, %d, ((Chans[%d]=%d) & 0x3f) = %d)\n", iter2,
                        //       iter3, Chans[iter3], (Chans[iter3] & 0x3F));
                        }
                    else
                        {
                        Cache.Append( DXPT, iter2, DXPT_XPT_DISABLE );  // Force to disabled
                        //printf("Append(DXPT, %d, DXPT_XPT_DISABLE = %d)\n", iter2, DXPT_XPT_DISABLE);
                        }
                    }
                }
            else
                {
                //printf("mode = DPRO_MSB_First   numChans = %d\n", numChans);
                // Fill out the crosspoint
                for (iter2=0; iter2<DXPT.Instances(); iter2++)
                    {
                    // Set the data controller
                    if (iter2 < numChans)
                        {
                        Cache.Append( DXPT, iter2, // Set the crosspoints based on pins
                            (Chans[iter2]) & 0x3F ); // Bring this channel into the right range
                        //printf("Append(DXPT, %d, ((Chans[%d]=%d) & 0x3f) = %d)\n",
                        //       iter2, iter2, Chans[iter2], (Chans[iter2] & 0x3F));
                        }
                    else
                        {
                        Cache.Append( DXPT, iter2, DXPT_XPT_DISABLE );  // Force to disabled
                        //printf("Append(DXPT, %d, DXPT_XPT_DISABLE = %d)\n", iter2, DXPT_XPT_DISABLE);
                        }
                    }
                }

            // Fill out the data controller
            Cache.Append( APACNT, 0,
                APACNT_PACNT_Set( 0 ) |                             // Set the Pack Counter to 0
                APACNT_PACNTMSK_Set( APACNT_PACNTMSK_PAR ) |        // Set the mask to parallel
                APACNT_PACNTUPDN_Set( 0 ) );                        // Set it to increase
            Cache.Append( ARACNT, 0,
                ARACNT_ADDR_Set( 0 ) |                              // Set the beginning address to 0
                ARACNT_DEPTH_Set( ARACNT_DEPTH_PING_PONG ) );       // Set the depth expansion to
                                                                    //    start with block 0
            Cache.Append( ARACNTMSK, 0,
                ARACNTMSK_ADDR_Set( 0x3FFFF ) );                    // Wrap at 256k

            break;
            }

        default:
            sprintf(replyBuff, "ERROR: Unknown setup mode\n");
            printf("%s", replyBuff);
            return (DPRO4EMU_ERR_INTERN_ERROR);
        }

    return (DPRO4EMU_ERR_OK);
    }


