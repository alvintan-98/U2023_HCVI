/*
**  dpro4_emu_disp.cxx
**
**  Copyright 7/2002  LTX Corp
**
**  Created by Bryon Daly
**
*/

#include <stdio.h>
#include <stdlib.h>
#if defined(TMS) && !defined(TMS_SIM)
#include <types.h>
#include <sockLib.h>
#include <inetLib.h>
#include <socket.h>
#include "VxWorks/ppc603/target/mcp750.dpro/evClk.hxx"
#else  /* TMS_SIM */
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#endif
#include <include/ltx_std.h>
#include "dpro4_emu_setup.hxx"
#include "dpro4_emu_disp.hxx"
#include "dpro4_emu_hw.hxx"
#include "dpro4_emu_commands.hxx"
#include "dsp_rcv_capture.hxx"
#include "dpro/dpro_defs.h"

void dpro4_emu_init(void);
void dpro4_emu_init_chan(void);
void dpro4_emu_connect(void);
void dpro4_emu_disconnect(void);
void dpro4_emu_set(void);
void dpro4_emu_setup_hw_wr(void);
void dpro4_emu_read(void);
void dpro4_emu_wait(void);
void dpro4_emu_read_data_size(void);
void dpro4_emu_read_capt_count(void);
void dpro4_emu_read_set_status(void);
void dpro4_emu_read_conn_pins(void);
void dpro4_emu_xfer(void);
const char *dpro4_emu_command_name(WORD cmd);
boolean valid_chan(WORD channel);
boolean is_local_chan(WORD channel);
boolean ok_channel(const WORD channel, const char*caller);
LWORD peek_capture_size(const WORD loc_chan);

void test_flush(void);  // BKD debug!!!

DPRO4_EMU_CHAN_STATE dpro4_emu_state[NUM_DPRO4_CHANS+1];  // loc_chans 1..4, ignore 0

boolean need_connect_retry = FALSE;  // do we need to retry to do any connections at pattern exec time?


void dpro4_emu_dispatch(WORD cmd)
    {
    WORD resp_cmd = 0;
    WORD err_reply = 0;
    WORD err_code = 0;

    DBG_DPRO4_DISP(printf("\n===================================================\n"));
    DBG_DPRO4_DISP(printf("dpro4_emu_dispatch: Processing command '%s' (0x%04x)\n",
                       dpro4_emu_command_name(cmd), cmd));
    DBG_DPRO4_DISP(printf("===================================================\n"));

    // first, we need to check if we have any async errors to report
    if (async_error.error)
        {
        // clear out any remaining data the extm dpro may have sent us
        flush_dpro4_data();

        printf("**** An asynchronous error has occurred:\n%s\n", async_error.msg);
        printf("Reporting error status (reply: %d, code: %d) to extm dpro driver\n",
               async_error.err_reply, async_error.err_code);
        send_error(async_error.err_reply, async_error.err_code);

        // error reported, now clear async error struct 
        async_error.error = FALSE;
        async_error.msg[0] = '\0';
        async_error.err_reply = DPRO4EMU_READY;
        async_error.err_code = DPRO4EMU_ERR_OK;

        // bail out of processing this command
        return;
        }

    switch (cmd)
        {
        case DPRO4EMU_ON:  // allows dpro driver to explicitly disable dpro4 emulation mode
            DPRO4EmuMode = TRUE;
            DBG_DPRO4_DISP(printf("DPRO4 DPRO Emulation mode set to %s\n", DPRO4MODESTR()));
            break;

        case DPRO4EMU_OFF:  // allows dpro driver to explicitly enable dpro4 emulation mode
            // this isn't currently used and is here for orthogonality with DPRO4EMU_ON.
            // The dsp_rcv init and dpro4_emu_init functions also set DPRO4EmuMode = FALSE
            DPRO4EmuMode = FALSE;
            DBG_DPRO4_DISP(printf("DPRO4 DPRO Emulation mode set to %s\n", DPRO4MODESTR()));
            break;

        case DPRO4EMU_INIT:
            DPRO4EmuMode = TRUE;  // initialize dpro syntax sets emu mode
            DBG_DPRO4_DISP(printf("DPRO4 DPRO Emulation mode set to %s\n", DPRO4MODESTR()));

            dpro4_emu_init();
            break;

        case DPRO4EMU_INIT_CHAN:
            DPRO4EmuMode = TRUE;  // initialize dpro syntax sets emu mode
            DBG_DPRO4_DISP(printf("DPRO4 DPRO Emulation mode set to %s\n", DPRO4MODESTR()));

            dpro4_emu_init_chan();
            break;

        case DPRO4EMU_CONNECT:
            if (!DPRO4EmuMode)
                {
                printf("dpro4_emu_dispatch: Error with command %s - DPRO4 Emulation "
                       "mode not enabled\n", dpro4_emu_command_name(cmd));
                // send error sts reply message and error code 
                send_error(DPRO4EMU_ERROR_STS, DPRO4EMU_ERR_3GL_MODE);
                break;
                }

            dpro4_emu_connect();
            break;

        case DPRO4EMU_DISCONNECT:
            if (!DPRO4EmuMode)
                {
                printf("dpro4_emu_dispatch: Error with command %s - DPRO4 Emulation "
                       "mode not enabled\n", dpro4_emu_command_name(cmd));
                // send error sts reply message and error code 
                send_error(DPRO4EMU_ERROR_STS, DPRO4EMU_ERR_3GL_MODE);
                break;
                }

            dpro4_emu_disconnect();
            break;

        case DPRO4EMU_SET:
            if (!DPRO4EmuMode)
                {
                printf("dpro4_emu_dispatch: Error with command %s - DPRO4 Emulation "
                       "mode not enabled\n", dpro4_emu_command_name(cmd));
                // send error sts reply message and error code 
                send_error(DPRO4EMU_ERROR_STS, DPRO4EMU_ERR_3GL_MODE);
                break;
                }

            dpro4_emu_set();
            break;

        case DPRO4EMU_SETUP_HW:
            if (!DPRO4EmuMode)
                {
                printf("dpro4_emu_dispatch: Error with command %s - DPRO4 Emulation "
                       "mode not enabled\n", dpro4_emu_command_name(cmd));
                // send error sts reply message and error code 
                send_error(DPRO4EMU_ERROR_STS, DPRO4EMU_ERR_3GL_MODE);
                break;
                }

            dpro4_emu_setup_hw_wr();
            break;


        case DPRO4EMU_DATA_SZ_Q:
            // don't check for DPRO4EmuMode here, since this query might be used for status display,
            // and we don't want to cause a fault here if the user just happens to bring
            // up the dpro status display before activating emu mode.

            dpro4_emu_read_data_size();
            break;
                
        case DPRO4EMU_READ:
            if (!DPRO4EmuMode)
                {
                printf("dpro4_emu_dispatch: Error with command %s - DPRO4 Emulation "
                       "mode not enabled\n", dpro4_emu_command_name(cmd));
                // send error sts reply message and error code 
                send_error(DPRO4EMU_ERROR_STS, DPRO4EMU_ERR_3GL_MODE);
                break;
                }

            dpro4_emu_read();
            break;

        case DPRO4EMU_WAIT:
            if (!DPRO4EmuMode)
                {
                printf("dpro4_emu_dispatch: Error with command %s - DPRO4 Emulation "
                       "mode not enabled\n", dpro4_emu_command_name(cmd));
                // send error sts reply message and error code 
                send_error(DPRO4EMU_ERROR_STS, DPRO4EMU_ERR_3GL_MODE);
                break;
                }

            dpro4_emu_wait();
            break;

        case DPRO4EMU_CAPT_COUNT_Q:
            // don't check for DPRO4EmuMode here, since this query is for status display,
            // and we don't want to cause a fault here if the user just happens to bring
            // up the dpro status display before activating emu mode.

            dpro4_emu_read_capt_count();
            break;

        case DPRO4EMU_SET_STS_Q:
            // don't check for DPRO4EmuMode here, since this query is for status display,
            // and we don't want to cause a fault here if the user just happens to bring
            // up the dpro status display before activating emu mode.

            //dpro4_emu_read_set_status();
            break;

        case DPRO4EMU_CONN_PIN_Q:
            // don't check for DPRO4EmuMode here, since this query is for status display,
            // and we don't want to cause a fault here if the user just happens to bring
            // up the dpro status display before activating emu mode.

            //dpro4_emu_read_conn_pins();
            break;

        case DPRO4EMU_WAIT_DONE:
        case DPRO4EMU_WAIT_TIMEOUT:
        case DPRO4EMU_DATA_RETURN:
        case DPRO4EMU_ERROR_STS:
        case DPRO4EMU_READY:
            // all of these commands are essentially replies to the DPRO4 driver and are not
            // valid or applicable to us here to dispatch on
            printf("dpro4_emu_dispatch: Error - Inapplicable command to DPRO4 Emulator\n");
            // send error sts reply message and error code 
            send_error(DPRO4EMU_ERROR_STS, DPRO4EMU_ERR_BAD_CMD);
            break;

        case DPRO4EMU_AREYOUDONE:
            // The dpro4 driver is querying if we're done processing previous commands.
            // Since we're here in the dispatch loop, Yes we are done, so send reply
            resp_cmd = DPRO4EMU_READY;
            write_dpro4_data((char *)&resp_cmd, sizeof(WORD));
            break;

        case DPRO4EMU_XFER:
            // this was used for early data transfer benchmarking
            //DPRO4EmuMode = TRUE;
            //dpro4_emu_xfer();

            //test_flush();
            break;

        default:
            printf("dpro4_emu_dispatch: Error - unknown command to DPRO4 Emulator\n");
            // send error sts reply message and error code 
            send_error(DPRO4EMU_ERROR_STS, DPRO4EMU_ERR_BAD_CMD);
            break;
        }
    }




/*-h- dpro4_emu_init(void)
**
**  Initializes all state information on this board
**
**  Command format:
**
**  WORD        DPRO4EMU_INIT          // cmd
*/
void dpro4_emu_init(void)
    {
    DBG_DPRO4_DISP(printf("dpro4_emu_init: initializing dpro4 emulator state\n"));
    init_dpro4_state();
    }



/*-h- dpro4_emu_init_chan(void)
**
**  Initializes a single capture channel to a list of digital pins.
**
**  This routine does not actually set up the hardware, only the data structs.
**  All hardware is set up when we get the DPRO4EMU_SETUP_HW command.
**
**  Command format:
**
**  WORD        DPRO4EMU_INIT_CHAN     // cmd
**  WORD        init chan number     // note only 1 channel per command
*/
void dpro4_emu_init_chan(void)
    {
    int sts;
    WORD init_chan, loc_chan;

    DBG_DPRO4_DISP(printf("dpro4_emu_init_chan: initializing dpro4 emulator chan state\n"));

    sts = read_dpro4_data((char *)&init_chan, sizeof(WORD));  // get dpro chan
    if (sts) return;

    if (!ok_channel(init_chan, "dpro4_emu_init_chan"))
        return;

    loc_chan = chan2local_chan(init_chan);
    DBG_DPRO4_DISP(printf("initializing channel %d (local %d)", init_chan, loc_chan));

    // BKD TODO - unify this routine with init stuff done in init_dpro4_state()

    // clear old pinlist if there is one
    if (dpro4_emu_state[loc_chan].pinlist != (WORD *)NULL)
        {
        DBG_DPRO4_DISP(printf("freeing old pinlist on chan %d\n", loc_chan));
        free(dpro4_emu_state[loc_chan].pinlist);
        }   

    dpro4_emu_state[loc_chan].pinlist = (WORD *)NULL;       // null out pinlist pointer
    dpro4_emu_state[loc_chan].pingroup = (PtrDproPG)NULL;   // clear out pingroup pointer
    dpro4_emu_state[loc_chan].numPins = 0;
    dpro4_emu_state[loc_chan].active_chan = FALSE;          // we are disconnected
    dpro4_emu_state[loc_chan].wordSize = 8;                 // 8 bit default serial capture size
    dpro4_emu_state[loc_chan].histogram = FALSE;            // histogram defaults to off
    dpro4_emu_state[loc_chan].retry_connect = FALSE;        // not connected at all
    dpro4_emu_state[loc_chan].captmode = DPRO_Parallel;     // default parallel capture
    dpro4_emu_state[loc_chan].orientation = DPRO_LSB_First; // default LSB first

    init_capture_queue(&dpro4_emu_state[loc_chan].data_queue);

    // we don't bother with dpro4_emu_setup_hw() here, because the dpro4 may send more
    // than one DPRO4EMU_INIT_CHAN, and it ends them with a DPRO4EMU_SETUP_HW command
    }



/*-h- dpro4_emu_connect(void)
**
**  Connects a single capture channel
**
**  This routine does not actually set up the hardware, only the data structs.
**  All hardware is set up when we get the DPRO4EMU_SETUP_HW command.
**
**  Command format:
**
**  WORD        DPRO4EMU_CONNECT       // cmd
**  WORD        capture chan number  // note only 1 channel per command
**  WORD        num dig pins         // number of pins in pin list to connect to
**  WORD []     ...pins...           // word array of pins
**
**  Note:
**  The dpro4 capture channels are directly associated with specific hardware,
**  unlike how it's done in 3GL+.  This means that the user MUST specify
**  the correct digital pins that fit in the pin range allowed by that channel,
**  and further, the 1/2 and 3/4 channels share their CPM, so chans 1 & 2 can
**  only be used together as multisite on a pingroup, and similarly for chans
**  3 & 4.  Here's the situation:
**
**  DPRO    Dig Pin           Capture           Chan             Address           Data
**  CHAN     Range     CPM     Chan             Set               Cont             Cont
**    1      0-63       A    DPRO_CHAN_A    DPRO_SET_A_LOW     DPRO_ADRC_A    DPRO_DATAC_LOW
**    2      64-127     A    DPRO_CHAN_A    DPRO_SET_A_HIGH    DPRO_ADRC_A    DPRO_DATAC_HIGH
**    3      0-63       B    DPRO_CHAN_B    DPRO_SET_B_LOW     DPRO_ADRC_B    DPRO_DATAC_LOW
**    4      64-127     B    DPRO_CHAN_B    DPRO_SET_B_HIGH    DPRO_ADRC_B    DPRO_DATAC_HIGH
**
**  The capture chan and Chan set columns here correspond to the definitions used
**  by the high-level 3GL+ allocation method, and the Address Cont and Data
**  Cont definitions correspond to those used for setting up the hardware
*/
void dpro4_emu_connect(void)
    {
    int sts;
    WORD capt_chan, loc_chan, num_pins, listsize;
    WORD *pinlist;
    WORD reply_cmd = DPRO4EMU_CONNECT_R;

    sts = read_dpro4_data((char *)&capt_chan, sizeof(WORD));  // get dpro chan
    if (sts) return;

    sts = read_dpro4_data((char *)&num_pins, sizeof(WORD));   // get number dig pins
    if (sts) return;

    listsize = num_pins * sizeof(WORD);

    if (!ok_channel(capt_chan, "dpro4_emu_connect"))
        return;

    if ((num_pins < 1) || (num_pins > MAX_DIG_CONN_PER_DPRO_CHAN))
        {
        printf("dpro4_emu_connect: Error - invalid pin count: %d\n", num_pins);

        // flush rest of incoming data for this command
        flush_dpro4_data();

        send_error(DPRO4EMU_ERROR_STS, DPRO4EMU_ERR_INVALID_PINS);
        return;
        }

    loc_chan = chan2local_chan(capt_chan);

    DBG_DPRO4_DISP(printf("dpro4_emu_connect: capt chan - %d  (loc_chan - %d)  "
                       "num_pins - %d\n", capt_chan, loc_chan, num_pins));

    pinlist = (WORD *)malloc(listsize);
    if (!pinlist)
        {
        printf("dpro4_emu_connect: Error allocating memory for pinlist\n");

        // flush rest of incoming data for this command
        flush_dpro4_data();

        // send error status to dpro driver
        send_error(DPRO4EMU_ERROR_STS, DPRO4EMU_ERR_MEM_FAIL);
        return;
        }

    sts = read_dpro4_data((char *)pinlist, listsize);  // read in pin list
    if (sts) return;

    DBG_DPRO4_DISP(dump_pins(num_pins, pinlist));

    // clear old pinlist if there is one
    if (dpro4_emu_state[loc_chan].pinlist != (WORD *)NULL)
        {
        DBG_DPRO4_DISP(printf("freeing old pinlist on chan %d\n", loc_chan));
        free(dpro4_emu_state[loc_chan].pinlist);
        }   

    dpro4_emu_state[loc_chan].numPins = num_pins;
    dpro4_emu_state[loc_chan].pinlist = pinlist;  // add new pinlist to state structure

    dpro4_emu_state[loc_chan].pingroup = findPinGroup(num_pins, pinlist);

    // make sure we found a valid pingroup
    // spr 87778 - sometimes patterns/pg's aren't downloaded to dpro until pattern is
    // executed; this is a app-selectable feature.  We don't want to fault here when
    // we don't find the pg just because it hasn't been downloaded to us yet.  So, like in
    // 3GL+ mode, we remember the info and continue on, then retry at pattern exec time,
    // and only fault if the info still isn't found at that point.
    if (dpro4_emu_state[loc_chan].pingroup ==  (PtrDproPG)NULL)
        {
        need_connect_retry = TRUE;  // flag shows we need to retry connect at pattern exec time
        dpro4_emu_state[loc_chan].retry_connect = TRUE;  // mark this chan as needing reconnect
        }
    else
        {
        // found the pg, clear the retry_connect on this channel, but don't clear the global
        // need_connect_retry flag since other chans might still need it.
        dpro4_emu_state[loc_chan].retry_connect = FALSE;  // mark this chan as not needing reconnect
        }

    // See if parallel or serial capt.  A 1-bit serial must actually be done as a
    // 1-bit parallel capture.
    if (num_pins > 1)
        {
        dpro4_emu_state[loc_chan].captmode = DPRO_Parallel;

        // All parallel captures use MSB first orientation
        // the setup routine's "LSB" is actually MSB for our parallel capture pin order
        dpro4_emu_state[loc_chan].orientation = DPRO_LSB_First;
        }
    else if ((num_pins == 1) && (dpro4_emu_state[loc_chan].wordSize == 1))
        {
        dpro4_emu_state[loc_chan].captmode = DPRO_Parallel;
        // don't monkey with orientation for 1-bit wide capture case
        }
    else
        {
        dpro4_emu_state[loc_chan].captmode = DPRO_Serial;
        // don't change orientation here in serial case, since we don't want to
        // override what may already have been set
        }
            
    dpro4_emu_state[loc_chan].active_chan = TRUE;  // this dpro chan is connected

    // send ack to dpro driver
    write_dpro4_data((char *)&reply_cmd, sizeof(WORD));
    }


boolean dpro4_emu_retry_connect(evt_TMSActionPacket &rplyPkt)
    {
    int sts;
    WORD loc_chan;
    char replyBuff[512];

    if (!need_connect_retry)  // if we don't need to retry connecting
        {
        return (TRUE);  // nothing to do, just return without error
        }

    // clear the global retry flag - call to dpro4_emu_setup_hw below won't do anything if it is set
    need_connect_retry = FALSE;

    // loop through all local chans 1..4
    for (loc_chan = 1; loc_chan <= NUM_DPRO4_CHANS; loc_chan++)
        {
        // if a channel is marked for retry, its pin group was not found at connect time
        // try to look up its pin group now
        if (dpro4_emu_state[loc_chan].retry_connect)
            {
            dpro4_emu_state[loc_chan].retry_connect = FALSE;  // we're retrying now, clear flag 

            WORD num_pins = dpro4_emu_state[loc_chan].numPins;
            WORD *pinlist = dpro4_emu_state[loc_chan].pinlist;  // add new pinlist to state structure

            DBG_DPRO4_DISP(printf("dpro4_emu_retry_connect: loc_chan - %d  "
                                  "num_pins - %d\n", loc_chan, num_pins));
            DBG_DPRO4_DISP(dump_pins(num_pins, pinlist));

            dpro4_emu_state[loc_chan].pingroup = findPinGroup(num_pins, pinlist);
            // make sure we found a valid pingroup
            // spr 87778 - sometimes patterns/pg's aren't downloaded to dpro until pattern is
            // executed; this is a app-selectable feature.  We don't want to fault here when
            // we don't find the pg just because it hasn't been downloaded to us yet.  So, like in
            // 3GL+ mode, we remember the info and continue on, then retry at pattern exec time,
            // and only fault if the info still isn't found at that point.
            // So at this point, we're in the retry at pattern exec time, so we will fault if pg
            // not found.
            if (dpro4_emu_state[loc_chan].pingroup == (PtrDproPG)NULL)
                {
                printf("dpro4_emu_retry_connect: Error - pingroup not found\n");

                // reset other pin list related data
                DBG_DPRO4_DISP(printf("freeing pinlist\n"));
                dpro4_emu_state[loc_chan].numPins = 0;
                free(dpro4_emu_state[loc_chan].pinlist);
                dpro4_emu_state[loc_chan].pinlist = (WORD *)NULL;

                // clear out retry flag on *all* chans so we don't get this same fault
                // multiple times from different channels on subsequent runs
                for (WORD loop_chan = 1; loop_chan <= NUM_DPRO4_CHANS; loop_chan++)
                    {
                    dpro4_emu_state[loop_chan].retry_connect = FALSE; 
                    }

                // send error status to ev_exec
                sprintf(replyBuff, "DPRO4 compatibility mode error: no matching pingroup "
                        "information found for connection on channel %d\n", loc_chan);
                printf("\t===> %s", replyBuff);
                dump_pins(dpro4_emu_state[loc_chan].numPins, dpro4_emu_state[loc_chan].pinlist);
                ReturnStatus(rplyPkt, DSP_Rcv_run_seq_thread, EV_DSP_RCV_BAD_PGID, replyBuff);

                return (FALSE);  // FALSE indicates an error has occurred
                }
            }
        }

    // channel pg's found, now set up hardware.
    sts = dpro4_emu_setup_hw(DPRO4_SETUP_ALL);
    if (sts)
        {
        printf("dpro4_emu_retry_connect: Error - dpro4_emu_setup_hw returned error sts %d\n", sts);

        // send error status to ev_exec
        sprintf(replyBuff, "DPRO4 compatibility mode error: dpro hardware setup failed.  (sts = %d)\n", sts);
        printf("\t===> %s", replyBuff);
        dump_pins(dpro4_emu_state[loc_chan].numPins, dpro4_emu_state[loc_chan].pinlist);
        ReturnStatus(rplyPkt, DSP_Rcv_run_seq_thread, EV_DSP_RCV_INTERNAL_ERR, replyBuff);

        return (FALSE);  // FALSE indicates an error has occurred
        }

    return (TRUE);
    }



/*-h- dpro4_emu_disconnect(void)
**
**  Disconnects a single capture channel (removing its pinlist)
**
**  This routine does not actually change the hardware, only the data structs.
**  All hardware is changed when we get the DPRO4EMU_SETUP_HW command.
**
**  Command format:
**
**  WORD        DPRO4EMU_DISCONNECT    // cmd
**  WORD        capture chan number  // note only 1 channel per command
*/
void dpro4_emu_disconnect(void)
    {
    int sts;
    WORD capt_chan, loc_chan;
    WORD reply_cmd = DPRO4EMU_DISCONNECT_R;

    sts = read_dpro4_data((char *)&capt_chan, sizeof(WORD));
    if (sts) return;

    if (!ok_channel(capt_chan, "dpro4_emu_disconnect"))
        return;

    loc_chan = chan2local_chan(capt_chan);

    DBG_DPRO4_DISP(printf("dpro4_emu_disconnect: capt chan - %d  (loc_chan - %d)\n",
                       capt_chan, loc_chan));

    // free old pinlist if there is one
    if (dpro4_emu_state[loc_chan].pinlist != (WORD *)NULL)
        {
        DBG_DPRO4_DISP(printf("freeing old pinlist on chan %d\n", loc_chan));
        free(dpro4_emu_state[loc_chan].pinlist);
        }

    // zero out pin information and other chan status stuff
    dpro4_emu_state[loc_chan].numPins = 0;
    dpro4_emu_state[loc_chan].pinlist = (WORD *)NULL;
    dpro4_emu_state[loc_chan].retry_connect = FALSE;  // not connected at all

    dpro4_emu_state[loc_chan].pingroup = (PtrDproPG)NULL;

    dpro4_emu_state[loc_chan].active_chan = FALSE;  // set the dirty bit for this chan

    // send ack to dpro driver
    write_dpro4_data((char *)&reply_cmd, sizeof(WORD));
    }



/*-h- void dpro4_emu_set(void)
**
**  Sets capture/histogram mode, word size, and orientation for a single channel
**
**  This routine does not actually change the hardware, only the data structs.
**  All hardware is changed when we get the DPRO4EMU_SETUP_HW command.
**
**  Command format:
** 
**  WORD        DPRO4EMU_SET           // cmd
**  WORD        capture chan number  // note only 1 channel per command
**  WORD        mode                 // either capture or histo mode
**  WORD        word_size            // 2-16 or NO_CHANGE
**  WORD        orientation          // LSB, MSB or NO_CHANGE
*/
void dpro4_emu_set(void)
    {
    int sts;
    WORD err_reply = DPRO4EMU_ERROR_STS;
    WORD err_code = DPRO4EMU_ERR_OK;
    WORD capt_chan, loc_chan, capt_mode, word_size, orientation;
    BOOL gen_error = FALSE;
    WORD reply_cmd = DPRO4EMU_SET_R;

    sts = read_dpro4_data((char *)&capt_chan, sizeof(WORD));
    if (sts) return;

    sts = read_dpro4_data((char *)&capt_mode, sizeof(WORD));
    if (sts) return;

    sts = read_dpro4_data((char *)&word_size, sizeof(WORD));
    if (sts) return;

    sts = read_dpro4_data((char *)&orientation, sizeof(WORD));
    if (sts) return;

    if (!ok_channel(capt_chan, "dpro4_emu_set"))
        return;

    loc_chan = chan2local_chan(capt_chan);

    DBG_DPRO4_DISP(printf("dpro4_emu_set: capt chan - %d  (loc_chan - %d)\n",
                       capt_chan, loc_chan));

    if (capt_mode > DPRO4_MODE_HISTO)
        {
        printf("dpro4_emu_set: Error - invalid capture mode: %d\n", capt_mode);

        err_code = DPRO4EMU_ERR_INV_CAPT_MODE;
        gen_error = TRUE;
        }
    else if (capt_mode == DPRO4_MODE_HISTO)
        {
        printf("dpro4_emu_set: Error - histogramming not supported in dpro4 emulator\n");

        err_code = DPRO4EMU_ERR_LITE_NO_HISTO;
        gen_error = TRUE;
        }
    //else if (((word_size) < 0) || (word_size > 16))  // 0 is OK for word size (means no change)
    else if (word_size > 16)   // 0 is OK for word size (means no change) (can't check for < 0 - unsigned var)
        {
        printf("dpro4_emu_set: Error - invalid word size: %d\n", word_size);

        err_code = DPRO4EMU_ERR_INV_WORD_SIZE;
        gen_error = TRUE;
        }
    else if (orientation > DPRO4_ORI_LSB_First)
        {
        printf("dpro4_emu_set: Error - invalid orientation: %d\n", orientation);

        err_code = DPRO4EMU_ERR_INV_ORIENT;
        gen_error = TRUE;
        }

    if (gen_error)
        {
        // flush rest of incoming data for this command
        flush_dpro4_data();
        send_error(err_reply, err_code);
        return;
        }

    DBG_DPRO4_DISP(printf("dpro4_emu_set: capt_mode  '%s'  word_size - %d  orient - %d\n",
                       ((capt_mode) ? "HISTO" : "CAPTURE"), word_size, orientation));

    dpro4_emu_state[loc_chan].histogram = capt_mode;

    if (word_size != DPRO4_WS_NO_CHANGE)
        {
        dpro4_emu_state[loc_chan].wordSize = word_size;

        // A 1-bit serial capt must actually be done as a 1-bit parallel capture, so we
        // need to adjust serial/parallel status based on word size if they have a 1-pin capture
        // connection.
        if (dpro4_emu_state[loc_chan].numPins == 1)
            {
            if (dpro4_emu_state[loc_chan].wordSize == 1)
                {
                dpro4_emu_state[loc_chan].captmode = DPRO_Parallel;
                }
            else
                {
                dpro4_emu_state[loc_chan].captmode = DPRO_Serial;
                }
            }
        }

    if (orientation != DPRO4_ORI_NO_CHANGE)
        {
        dpro4_emu_state[loc_chan].orientation =
            (orientation == DPRO4_ORI_LSB_First) ? DPRO_LSB_First : DPRO_MSB_First;
        }

    // don't set active_chan here, since we may not actually be connected

    // send ack to dpro driver
    write_dpro4_data((char *)&reply_cmd, sizeof(WORD));
    }



/*-h- void dpro4_emu_setup_hw_wr(void)
**
**  This routine tells us to actually set up the hardware on all dpro chans
**  from our current settings.  Typically, the dpro4 driver will send a series of
**  set or connect commands to us (which chnages the software state but not the hw),
**  followed by a single DPRO4EMU_SETUP_HW, which will actually setup the hardware.
**
**  Command format:
**
**  WORD        DPRO4EMU_SETUP_HW      // cmd
**  WORD        hw_setup_flag        // should we set up mux, capt mode stuff, or all?
*/
void dpro4_emu_setup_hw_wr(void)
    {
    int sts;
    WORD hw_setup_flag;

    sts = read_dpro4_data((char *)&hw_setup_flag, sizeof(WORD));   // get flag
    if (sts) return;

    // call the routine to actually do the setup
    sts = dpro4_emu_setup_hw(hw_setup_flag);
    if (sts)
        {
        printf("Error in dpro4_emu_setup_hw_wr(): status from dpro4_emu_setup_hw: %d\n", sts);

        flush_dpro4_data();

        // return error code to dpro driver
        send_error(DPRO4EMU_ERROR_STS, sts);
        return;
        }
    }



/*-h- void dpro4_emu_setup_hw(void)
**
**  This routine sets up the hardware on all dpro chans
**  from our current settings.
**
*/
int dpro4_emu_setup_hw(WORD hw_setup_flag)
    {
    evRegCache dpro4SetupCache;
    WORD RetStatus = DPRO4EMU_ERR_OK;

    // We don't do setup if need_connect_retry is set because we know that we are
    // going to have to redo this entire setup at a later time (pattern exec time), so
    // there is no point in doing it now as well.
    if (need_connect_retry == FALSE)
        {
        // loop through seting up all local chans 1..4
        for (WORD chan = 1; chan <= NUM_DPRO4_CHANS; chan++)
            {
            // only setup the connected chans
            if (dpro4_emu_state[chan].active_chan == TRUE)
                {
                DBG_DPRO4_DISP(printf("dpro4_emu_setup_hw: setting up channel %d\n", chan));
                RetStatus = dpro4AppendSetupCacheEntry(dpro4SetupCache, dpro4_emu_hw_info[chan].instance,
                                                       dpro4_emu_state[chan].captmode,
                                                       dpro4_emu_state[chan].orientation,
                                                       dpro4_emu_state[chan].pinlist,
                                                       dpro4_emu_state[chan].numPins,
                                                       dpro4_emu_state[chan].wordSize, hw_setup_flag);

                if (RetStatus != DPRO4EMU_ERR_OK)
                    {
                    printf("Error (dpro4_emu_setup_hw): dpro4AppendSetupCacheEntry returned error %d\n",
                           RetStatus);
                    break;  // bail out if error
                    }
                }
            }

        if (RetStatus == DPRO4EMU_ERR_OK)
            {
            DBG_DPRO4_DISP(printf("executing dpro4SetupCache\n"));
            dpro4SetupCache.Execute();
            DBG_DPRO4_DISP(printf("dpro4_emu_setup_hw: setup complete\n"));
            }
        }

    return (RetStatus);
    }


// same as struct defined on dpro driver side, but without cmd field
typedef struct read_req_struct
    {
    WORD chan;     // channel to read from
    WORD dtype;    // data type to return
    WORD pad;      // pad to correct alignment
    LWORD maxlen;  // max len in elements
    } READ_REQ_LITE;


typedef struct read_reply_struct
    {
    WORD repcmd;  // reply command
    WORD chan;    // channel read from (not really necessary, but we need to pad here anyway)
    LWORD len;    // data len in elements
    } READ_REPLY;

/*-h- void dpro4_emu_read(void)
**
**  This routine pops a data capture off the queue of the specified (single)
**  channel and writes the data to the dpro4 driver.  If no data is available
**  on the channel, it does not wait and returns a data size of 0.
**
**  Command format:
** 
**  WORD        DPRO4EMU_READ          // cmd
**  WORD        capture chan number  // note only 1 channel per command
**  WORD        data type            // requesting word or lword data?
**  LWORD       max data els         // max num of data elements to send back
**
**  Response format:
**  WORD        DPRO4EMU_DATA_RETURN   // reply cmd
**  LWORD       num data els         // number of data els being returned
**  (L)WORD []  data                 // WORD or LWORD array of data
*/
void dpro4_emu_read(void)
    {
    int sts;
    WORD capt_chan, loc_chan, data_type;
    LWORD max_els, num_els, wrap_els, remainder_els;
    WORD capt_pos;
    WORD resp_cmd = DPRO4EMU_DATA_RETURN;
    WORD *pData;
    CAPTURE_QUEUE *pCQ;
    READ_REQ_LITE datareq;
    READ_REPLY datareply;

    // read in datareq struct
    // need to do this piece by piece, because maxlen gets padded out.
    sts = read_dpro4_data((char *)&datareq.chan, sizeof(WORD));
    if (sts) return;
    sts = read_dpro4_data((char *)&datareq.dtype, sizeof(WORD));
    if (sts) return;
    sts = read_dpro4_data((char *)&datareq.pad, sizeof(WORD));
    if (sts) return;
    sts = read_dpro4_data((char *)&datareq.maxlen, sizeof(LWORD));
    if (sts) return;

    capt_chan = datareq.chan;
    data_type = datareq.dtype;
    max_els = datareq.maxlen;

    if (!ok_channel(capt_chan, "dpro4_emu_read"))
        return;

    loc_chan = chan2local_chan(capt_chan);

    DBG_DPRO4_DISP(printf("dpro4_emu_read: capt chan - %d  (loc_chan - %d)\n",
                       capt_chan, loc_chan));
    DBG_DPRO4_DISP(printf("    data_type - %d   max_els - %ld\n", data_type, max_els));

    datareply.repcmd = resp_cmd;
    datareply.chan = capt_chan;

    pCQ = &dpro4_emu_state[loc_chan].data_queue;

#if defined(TMS) && !defined(TMS_SIM)
    // grab the capture queue's semaphore before accessing queue
    DBG_DPRO4_SEM(printf("dpro4_emu_read: taking capture queue semaphore\n"));
    semTake(pCQ->semMutex, WAIT_FOREVER);
#endif // defined(TMS) && !defined(TMS_SIM)

    if (pCQ->end_ct < 1)
        {
#if defined(TMS) && !defined(TMS_SIM)
        // don't forget to release the semaphore!
        DBG_DPRO4_SEM(printf("dpro4_emu_read: releasing capture queue semaphore\n"));
        semGive(pCQ->semMutex);
#endif // defined(TMS) && !defined(TMS_SIM)

        // send return size of 0
        num_els = 0;
        datareply.len = num_els;

        write_dpro4_data((char *)&datareply, sizeof(datareply));

        DBG_DPRO4_DISP(printf("No data available for read on chan %d\n", capt_chan));
        return;
        }

    if (pop_capture(loc_chan, capt_pos))  // if we have a valid capture on queue, pop it
        {
        num_els = pCQ->capt_size[capt_pos];  // full number of data els.
        wrap_els = pCQ->capt_wrap_size[capt_pos];  // how many elements before we need to wrap buf
        pData =  &pCQ->data[pCQ->capt_start[capt_pos]];

        DBG_DPRO4_DISP(printf("capt_pos: %d   data index: %ld   data addr: 0x%lx\n", capt_pos, pCQ->capt_start[capt_pos],
               &pCQ->data[pCQ->capt_start[capt_pos]]));
        }   
    else  // else odd fail/error case since the queue length check above should have caught this
        {
        // we should never get here
        num_els = 0;  // return no data
        wrap_els = 0;
        pData = NULL;

        printf("dpro4_emu_read: odd fail/error case: initializing queue!\n");

        init_capture_queue(&dpro4_emu_state[loc_chan].data_queue);  // reset queue to hopefully fix it
        }

    DBG_DPRO4_DISP(printf("num_els: %ld   wrap_els: %ld\n", num_els, wrap_els));
    DBG_DPRO4_DISP(printf("pData: 0x%lx\n", pData));
    
    if ((max_els != DPRO4_READ_ALL_DATA) && (num_els > max_els))  // if more data than was requested
        {
        // only return the requested amount
        num_els = max_els;
        DBG_DPRO4_DISP(printf("num_els > max_els, returning max_els (%ld)\n", max_els));
        }

    datareply.len = num_els;
    // send the reply command along with num els
    write_dpro4_data((char *)&datareply, sizeof(datareply));

    if ((wrap_els == 0) || (num_els <= wrap_els))  // 2nd cond can happen if max_els < num_els above
        {
        remainder_els = 0;   // no remainder, no wrap
        wrap_els = num_els;  // we use wrap els below as amt to read on 1st pass
        }
    else
        {
        remainder_els = num_els - wrap_els;   // how many elements to read after wrapping in buffer
        }

    // We've discovered this LWORD padding method on the dpro_lite side is *painfully* slow,
    // so on dpro4 side, we always will request word data and pad it there.  I'm leaving this
    // in place though, in case we have other need of it in the future.
    if (data_type == DPRO4_READ_INTO_LARR)  // Write our data padded out to LWORDs
        {
        DBG_DPRO4_DISP(printf("writing %ld LWORDS\n", num_els));

        WORD msb_zero = 0;

        // we only capture words, so fill upper word of lwords with zero
        LWORD i;
        if (pData != NULL)
            {
            for (i = 0; i < wrap_els; i++)
                {
                write_dpro4_data((char *)&msb_zero, sizeof(WORD));
                write_dpro4_data((char *)&pData[i], sizeof(WORD));
                }
            }

        if ((dpro4_debug_flag & DPRO4_DBG_DISP) && (pData != NULL))
            {
            for (i = 0; ((i < 50) && (i < wrap_els)); i++)
                {
                printf("0x%08lx  ", (LWORD)pData[i]);
                }
            printf("\n");
            }

        // we need to wrap around and read rest of data from front of buf
        if ((pData != NULL) && (remainder_els > 0)) 
            {
            pData = &pCQ->data[0];  // start at data index 0
            for (i = 0; i < remainder_els; i++)
                {
                write_dpro4_data((char *)&msb_zero, sizeof(WORD));
                write_dpro4_data((char *)&pData[i], sizeof(WORD));
                }
            }
        }
    else
        {
        DBG_DPRO4_DISP(printf("writing %ld WORDS\n", num_els));

        if ((pData != NULL) && (wrap_els > 0))
            {
            write_dpro4_data((char *)pData, (wrap_els * sizeof(WORD)));
            }

        if ((dpro4_debug_flag & DPRO4_DBG_DISP) && (pData != NULL))
            {
            for (LWORD i = 0; ((i < 50) && (i < wrap_els)); i++)
                {
                printf("0x%04x  ", pData[i]);
                }
            printf("\n");
            }

        // we need to wrap around and read rest of data from front of buf
        if  ((pData != NULL) && (remainder_els > 0)) 
            {
            pData = &pCQ->data[0];  // start at data index 0
            write_dpro4_data((char *)pData, (remainder_els * sizeof(WORD)));
            }
        }

#if defined(TMS) && !defined(TMS_SIM)
    // release the semaphore
    DBG_DPRO4_SEM(printf("dpro4_emu_read: releasing capture queue semaphore\n"));
    semGive(pCQ->semMutex);
#endif // defined(TMS) && !defined(TMS_SIM)
    }




/*-h- void dpro4_emu_read(void)
**
**  This routine pops a data capture off the queue of the specified (single)
**  channel and writes the data to the dpro4 driver.  If no data is available
**  on the channel, it does not wait and returns a data size of 0.
**
**  Command format:
** 
**  WORD        DPRO4EMU_READ          // cmd
**  WORD        capture chan number  // note only 1 channel per command
**  WORD        data type            // requesting word or lword data?
**  LWORD       max data els         // max num of data elements to send back
**
**  Response format:
**  WORD        DPRO4EMU_DATA_RETURN   // reply cmd
**  LWORD       num data els         // number of data els being returned
**  (L)WORD []  data                 // WORD or LWORD array of data
* /
void dpro4_emu_read(void)
    {
    int sts;
    WORD capt_chan, loc_chan, data_type;
    LWORD max_els, num_els, wrap_els, remainder_els;
    WORD capt_pos;
    WORD resp_cmd = DPRO4EMU_DATA_RETURN;
    WORD *pData;
    CAPTURE_QUEUE *pCQ;

    sts = read_dpro4_data((char *)&capt_chan, sizeof(WORD));
    if (sts) return;

    sts = read_dpro4_data((char *)&data_type, sizeof(WORD));
    if (sts) return;

    sts = read_dpro4_data((char *)&max_els, sizeof(LWORD));
    if (sts) return;

    if (!valid_chan(capt_chan))
        {
        printf("dpro4_emu_read: Error - invalid channel: %d\n", capt_chan);

        flush_dpro4_data();

        WORD err_reply = DPRO4EMU_ERROR_STS;
        WORD err_code = DPRO4EMU_ERR_INVALID_CHAN;
        write_dpro4_data((char *)&err_reply, sizeof(WORD));
        write_dpro4_data((char *)&err_code, sizeof(WORD));
        return;
        }

    if (!is_local_chan(capt_chan))
        {
        printf("dpro4_emu_read: Error - channel not local: %d\n", capt_chan);

        flush_dpro4_data();

        WORD err_reply = DPRO4EMU_ERROR_STS;
        WORD err_code = DPRO4EMU_ERR_CHAN_NOT_LOC;
        write_dpro4_data((char *)&err_reply, sizeof(WORD));
        write_dpro4_data((char *)&err_code, sizeof(WORD));
        return;
        }

    loc_chan = chan2local_chan(capt_chan);

    DBG_DPRO4_DISP(printf("dpro4_emu_read: capt chan - %d  (loc_chan - %d)\n",
                       capt_chan, loc_chan));
    DBG_DPRO4_DISP(printf("    data_type - %d   max_els - %ld\n", data_type, max_els));

    pCQ = &dpro4_emu_state[loc_chan].data_queue;

#if defined(TMS) && !defined(TMS_SIM)

    // grab the capture queue's semaphore before accessing queue
    DBG_DPRO4_SEM(printf("dpro4_emu_read: taking capture queue semaphore\n"));
    semTake(pCQ->semMutex, WAIT_FOREVER);

#endif // defined(TMS) && !defined(TMS_SIM)

    if (pCQ->end_ct < 1)
        {
#if defined(TMS) && !defined(TMS_SIM)

        // don't forget to release the semaphore!
        DBG_DPRO4_SEM(printf("dpro4_emu_read: releasing capture queue semaphore\n"));
        semGive(pCQ->semMutex);

#endif // defined(TMS) && !defined(TMS_SIM)

        // send return size of 0
        num_els = 0;
        write_dpro4_data((char *)&resp_cmd, sizeof(WORD));
        write_dpro4_data((char *)&num_els, sizeof(LWORD));
        DBG_DPRO4_DISP(printf("No data available for read on chan %d\n", capt_chan));
        return;
        }

    if (pop_capture(loc_chan, capt_pos))  // if we have a valid capture on queue, pop it
        {
        num_els = pCQ->capt_size[capt_pos];  // full number of data els.
        wrap_els = pCQ->capt_wrap_size[capt_pos];  // how many elements before we need to wrap buf
        pData =  &pCQ->data[pCQ->capt_start[capt_pos]];

        DBG_DPRO4_DISP(printf("capt_pos: %d   data index: %ld   data addr: 0x%lx\n", capt_pos, pCQ->capt_start[capt_pos],
               &pCQ->data[pCQ->capt_start[capt_pos]]));
        }   
    else  // else odd fail/error case since the queue length check above should have caught this
        {
        // we should never get here
        num_els = 0;  // return no data
        wrap_els = 0;
        pData = NULL;

        printf("dpro4_emu_read: odd fail/error case: initializing queue!\n");

        init_capture_queue(&dpro4_emu_state[loc_chan].data_queue);  // reset queue to hopefully fix it
        }

    DBG_DPRO4_DISP(printf("num_els: %ld   wrap_els: %ld\n", num_els, wrap_els));
    DBG_DPRO4_DISP(printf("pData: 0x%lx\n", pData));
    
    if ((max_els != DPRO4_READ_ALL_DATA) && (num_els > max_els))  // if more data than was requested
        {
        // only return the requested amount
        num_els = max_els;
        DBG_DPRO4_DISP(printf("num_els > max_els, returning max_els (%ld)\n", max_els));
        }

    // write the reply cmd and number of data elements we're sending
    write_dpro4_data((char *)&resp_cmd, sizeof(WORD));

    write_dpro4_data((char *)&num_els, sizeof(LWORD));

    if ((wrap_els == 0) || (num_els <= wrap_els))  // 2nd cond can happen if max_els < num_els above
        {
        remainder_els = 0;   // no remainder, no wrap
        wrap_els = num_els;  // we use wrap els below as amt to read on 1st pass
        }
    else
        {
        remainder_els = num_els - wrap_els;   // how many elements to read after wrapping in buffer
        }

    // We've discovered this LWORD padding method on the dpro_lite side is *painfully* slow,
    // so on dpro4 side, we always will request word data and pad it there.  I'm leaving this
    // in place though, in case we have other need of it in the future.
    if (data_type == DPRO4_READ_INTO_LARR)  // Write our data padded out to LWORDs
        {
        DBG_DPRO4_DISP(printf("writing %ld LWORDS\n", num_els));

        WORD msb_zero = 0;

        // we only capture words, so fill upper word of lwords with zero
        LWORD i;
        if (pData != NULL)
            {
            for (i = 0; i < wrap_els; i++)
                {
                write_dpro4_data((char *)&msb_zero, sizeof(WORD));
                write_dpro4_data((char *)&pData[i], sizeof(WORD));
                }
            }

        if ((dpro4_debug_flag & DPRO4_DBG_DISP) && (pData != NULL))
            {
            for (i = 0; ((i < 50) && (i < wrap_els)); i++)
                {
                printf("0x%08lx  ", (LWORD)pData[i]);
                }
            printf("\n");
            }

        // we need to wrap around and read rest of data from front of buf
        if ((pData != NULL) && (remainder_els > 0)) 
            {
            pData = &pCQ->data[0];  // start at data index 0
            for (i = 0; i < remainder_els; i++)
                {
                write_dpro4_data((char *)&msb_zero, sizeof(WORD));
                write_dpro4_data((char *)&pData[i], sizeof(WORD));
                }
            }
        }
    else
        {
        DBG_DPRO4_DISP(printf("writing %ld WORDS\n", num_els));

        if ((pData != NULL) && (wrap_els > 0))
            {
            write_dpro4_data((char *)pData, (wrap_els * sizeof(WORD)));
            }

        if ((dpro4_debug_flag & DPRO4_DBG_DISP) && (pData != NULL))
            {
            for (LWORD i = 0; ((i < 50) && (i < wrap_els)); i++)
                {
                printf("0x%04x  ", pData[i]);
                }
            printf("\n");
            }

        // we need to wrap around and read rest of data from front of buf
        if  ((pData != NULL) && (remainder_els > 0)) 
            {
            pData = &pCQ->data[0];  // start at data index 0
            write_dpro4_data((char *)pData, (remainder_els * sizeof(WORD)));
            }
        }

#if defined(TMS) && !defined(TMS_SIM)

    // release the semaphore
    DBG_DPRO4_SEM(printf("dpro4_emu_read: releasing capture queue semaphore\n"));
    semGive(pCQ->semMutex);

#endif // defined(TMS) && !defined(TMS_SIM)
    }
*/


/*-h- void dpro4_emu_wait(void)
**
** This routine waits for capture data to be ready on the specified list of channels.
** It waits forever or until the specified timeout expires.
** 
**  Command format:
**
**  WORD        DPRO4EMU_WAIT          // cmd
**  WORD        num dpro chans       // number of dpro chans on list
**  WORD []     capture chan list    // WORD array of chans
**  WORD        wait type flag       // Either wait forever or specified timeout period
**  FLOAT       timeout              // timeout in secs (if flag == DPRO4_WAIT_PERIOD)
*/
void dpro4_emu_wait(void)
    {
    int sts;
    WORD num_chans, listsize, wait_flag, i;
    WORD *chanlist;
    boolean wait_chan[NUM_DPRO4_CHANS+1];  // true if we're to wait on this chan
    boolean keep_waiting = FALSE;
    float timeout;
    double start_time = 0.0, wait_time = 0.0;
    WORD result_cmd;

    // mark them all as FALSE
    for (i = 0; i <= NUM_DPRO4_CHANS; i++)
        {
        wait_chan[i] = FALSE;
        }

    sts = read_dpro4_data((char *)&num_chans, sizeof(WORD));   // get number dpro chans
    if (sts) return;

    listsize = num_chans * sizeof(WORD);

    if ((num_chans < 1) || (num_chans > MAX_DPRO_CHAN))  // each chan should only be listed once
        {
        printf("dpro4_emu_wait: Error: invalid channel count: %d\n", num_chans);

        // flush rest of incoming data for this command
        flush_dpro4_data();

        send_error(DPRO4EMU_ERROR_STS, DPRO4EMU_ERR_INVALID_CHAN);
        return;
        }

    DBG_DPRO4_DISP(printf("dpro4_emu_wait: num_chans - %d\n", num_chans));

    chanlist = (WORD *)malloc(listsize);
    if (!chanlist)
        {
        printf("dpro4_emu_wait: Error allocating memory for chanlist\n");

        // flush rest of incoming data for this command
        flush_dpro4_data();

        // send error status to dpro driver
        send_error(DPRO4EMU_ERROR_STS, DPRO4EMU_ERR_MEM_FAIL);
        return;
        }

    sts = read_dpro4_data((char *)chanlist, listsize);  // read in pin list
    if (sts) return;

    // go through chan list, marking which chans of ours are selected
    for (i = 0; i < num_chans; i++)
        {
        // chanlist has channels for all banks, so we can validate the channel
        // but we don't enforce them being local (we ignore the non-local ones)
        if (!valid_chan(chanlist[i]))
            {
            printf("dpro4_emu_read: Error - invalid channel: %d\n", chanlist[i]);

            // flush rest of incoming data for this command
            flush_dpro4_data();

            send_error(DPRO4EMU_ERROR_STS, DPRO4EMU_ERR_INVALID_CHAN);
            return;
            }

        WORD local_chan = chanlist[i] - (NUM_DPRO4_CHANS * dpro_bank);
        if ((local_chan > 0) && (local_chan <= NUM_DPRO4_CHANS))
            {
            DBG_DPRO4_DISP(printf("chan[%d] - %d   local chan - %d  (wait)\n",
                               i, chanlist[i], local_chan));
            wait_chan[local_chan] = TRUE;
            keep_waiting = TRUE;  // we have at least one local channel to wait on
            }
        else
            {
            DBG_DPRO4_DISP(printf("chan[%d] - %d   local chan - %d  (ignore)\n",
                               i, chanlist[i], local_chan));
            }
        }

    sts = read_dpro4_data((char *)&wait_flag, sizeof(WORD));   // get wait type flag
    if (sts) return;

    if (wait_flag == DPRO4_WAIT_PERIOD)
        {
        sts = read_dpro4_data((char *)&timeout, sizeof(FLOAT));   // get timeout value
        if (sts) return;
        }

    DBG_DPRO4_DISP(printf("wait_flag - %s\n", ((wait_flag == DPRO4_WAIT_FOREVER) ?
                                            "DPRO4_WAIT_FOREVER" : "DPRO4_WAIT_PERIOD")));
    if (wait_flag == DPRO4_WAIT_PERIOD)
        {
        DBG_DPRO4_DISP(printf("  timeout %f\n", timeout));
        }

    boolean timed_out = FALSE;

#if defined(TMS) && !defined(TMS_SIM)

    // only do wait on real hardware
    start_time = evGetClk();
    while (keep_waiting)
        {
        keep_waiting = FALSE;  // we only keep waiting if there's still an active chan

        // loop through all NUM_DPRO4_CHANS chans to check for those we're waiting on
        for (WORD chan = 1; chan <= NUM_DPRO4_CHANS; chan++)
            {
            if (wait_chan[chan])  // if we're (still) waiting on this channel
                {
                CAPTURE_QUEUE *pCQ = &dpro4_emu_state[chan].data_queue;

#if defined(TMS) && !defined(TMS_SIM)

                // We need to grab the capture queue's semaphore before accessing queue
                // even just to check for data on it.
                DBG_DPRO4_SEM(printf("dpro4_emu_wait: taking capture queue semaphore\n"));
                semTake(pCQ->semMutex, WAIT_FOREVER);

#endif // defined(TMS) && !defined(TMS_SIM)
                
                if (pCQ->end_ct > 0) // if there's data avail
                    {
                    // mark this chan as ready
                    wait_chan[chan] = FALSE;
                    DBG_DPRO4_DISP(printf("chan %d data ready\n", chan));
                    }
                else
                    {
                    // no data yet, keep waiting
                    keep_waiting = TRUE;
                    //DBG_DPRO4_DISP(printf("chan %d not ready\n", chan));
                    }

#if defined(TMS) && !defined(TMS_SIM)

                // quickly release the semaphore, because we don't want to block
                // the data download code from accessing the sem so it can write the
                // data we're waiting for!
                DBG_DPRO4_SEM(printf("dpro4_emu_wait: releasing capture queue semaphore\n"));
                semGive(pCQ->semMutex);

#endif // defined(TMS) && !defined(TMS_SIM)
                } // if (wait_chan[chan])
            }  // for (chan = 1 to NUM_DPRO4_CHANS)

        if (!keep_waiting)  // if we've gotten everything, skip timeout check
            break;

        wait_time = evGetClk() - start_time;
        if (wait_time >= timeout)
            {
            DBG_DPRO4_DISP(printf("timeout!  wait_time - %f sec\n", wait_time));
            timed_out = TRUE;
            keep_waiting = FALSE;
            }
        else
            {
            //DBG_DPRO4_DISP(printf("waiting...(%f sec)\n", wait_time));
            }
        }  // while (keep_waiting)

#endif  /* #if defined(TMS) && !defined(TMS_SIM) */

    if (timed_out)  // if we timed out, set appropriate result
        {
        result_cmd = DPRO4EMU_WAIT_TIMEOUT;
        }
    else
        {
        DBG_DPRO4_DISP(printf("dpro4_emu_wait: all waited-on chans ready\n"));
        result_cmd = DPRO4EMU_WAIT_DONE;
        }

    // send reply with wait result status
    write_dpro4_data((char *)&result_cmd, sizeof(WORD));
    }


// returns size of first capture avail to be read back
void dpro4_emu_read_data_size(void)
    {
    int sts;
    WORD chan, loc_chan;
    LWORD data_sz = 0;
    WORD resp_cmd = DPRO4EMU_DATA_SZ_R;

    sts = read_dpro4_data((char *)&chan, sizeof(WORD));
    if (sts) return;

    if (!ok_channel(chan, "dpro4_emu_read_data_size"))
        return;

    loc_chan = chan2local_chan(chan);

    data_sz = peek_capture_size(loc_chan);

    DBG_DPRO4_DISP(printf("dpro4_emu_read_data_size: chan: %d  (loc_chan: %d) ==> data_sz = %ld\n",
                          chan, loc_chan, data_sz));

    // send reply command and data size
    write_dpro4_data((char *)&resp_cmd, sizeof(WORD));
    write_dpro4_data((char *)&data_sz, sizeof(LWORD));    
    }


// returns capture queue count to dpro extm driver
void dpro4_emu_read_capt_count(void)
    {
    int sts;
    WORD chan, loc_chan;
    WORD resp_cmd = DPRO4EMU_CAPT_COUNT_R;
    CAPTURE_QUEUE *pCQ;

    sts = read_dpro4_data((char *)&chan, sizeof(WORD));
    if (sts) return;

    if (!ok_channel(chan, "dpro4_emu_read_capt_count"))
        return;

    loc_chan = chan2local_chan(chan);

    pCQ = &dpro4_emu_state[loc_chan].data_queue;

    DBG_DPRO4_DISP(printf("dpro4_emu_read_capt_count: chan: %d  (loc_chan: %d) ==> capture count = %d\n",
                       chan, loc_chan, pCQ->end_ct));

    // send reply command and capture queue count
    write_dpro4_data((char *)&resp_cmd, sizeof(WORD));
    write_dpro4_data((char *)&(pCQ->end_ct), sizeof(WORD));    
    }

/*
void dpro4_emu_read_set_status(void)
    {
    int sts;
    WORD chan, loc_chan;
    WORD resp_cmd = DPRO4EMU_CAPT_COUNT_R;

    sts = read_dpro4_data((char *)&chan, sizeof(WORD));
    if (sts) return;

    if (!valid_chan(chan))
        {
        printf("dpro4_emu_read_set_status: Error - invalid channel: %d\n", chan);

        flush_dpro4_data();

        WORD err_reply = DPRO4EMU_ERROR_STS;
        WORD err_code = DPRO4EMU_ERR_INVALID_CHAN;
        write_dpro4_data((char *)&err_reply, sizeof(WORD));
        write_dpro4_data((char *)&err_code, sizeof(WORD));
        return;
        }

    if (!is_local_chan(chan))
        {
        printf("dpro4_emu_read_set_status: Error - channel not local: %d\n", chan);

        flush_dpro4_data();

        WORD err_reply = DPRO4EMU_ERROR_STS;
        WORD err_code = DPRO4EMU_ERR_CHAN_NOT_LOC;
        write_dpro4_data((char *)&err_reply, sizeof(WORD));
        write_dpro4_data((char *)&err_code, sizeof(WORD));
        return;
        }

    loc_chan = chan2local_chan(chan);

    DBG_DPRO4_DISP(printf("dpro4_emu_read_set_status: chan: %d  (loc_chan: %d) ==> \n",
                       chan, loc_chan));
    DBG_DPRO4_DISP(printf("    mode = %s   word size = %d   orientation = %s\n",
                          ((dpro4_emu_state[loc_chan].histogram) ? "Histogram" : "Capture"),
                          (dpro4_emu_state[loc_chan].wordSize),
                          ((dpro4_emu_state[loc_chan].orientation == DPRO4_ORI_LSB_First) ?
                          "LSB_first": "MSB_first")));

    // send reply command and set status
    write_dpro4_data((char *)&resp_cmd, sizeof(WORD));
    WORD capt_mode = (dpro4_emu_state[loc_chan].histogram) ? DPRO4_MODE_HISTO :
        DPRO4_MODE_CAPTURE;
    write_dpro4_data((char *)&capt_mode, sizeof(WORD));
    write_dpro4_data((char *)&dpro4_emu_state[loc_chan].wordSize, sizeof(WORD));
    WORD dpro4_ori = (dpro4_emu_state[loc_chan].orientation == DPRO4_ORI_LSB_First)
        ? DPRO4_ORI_LSB_First : DPRO4_ORI_MSB_First;
    write_dpro4_data((char *)&dpro4_emu_state[loc_chan].wordSize, sizeof(WORD));
    }


void dpro4_emu_read_conn_pins(void)
    {
    int sts;
    WORD chan, loc_chan;
    WORD resp_cmd = DPRO4EMU_CAPT_COUNT_R;

    sts = read_dpro4_data((char *)&chan, sizeof(WORD));
    if (sts) return;

    if (!valid_chan(chan))
        {
        printf("dpro4_emu_read_conn_pins: Error - invalid channel: %d\n", chan);

        flush_dpro4_data();

        WORD err_reply = DPRO4EMU_ERROR_STS;
        WORD err_code = DPRO4EMU_ERR_INVALID_CHAN;
        write_dpro4_data((char *)&err_reply, sizeof(WORD));
        write_dpro4_data((char *)&err_code, sizeof(WORD));
        return;
        }

    if (!is_local_chan(chan))
        {
        printf("dpro4_emu_read_conn_pins: Error - channel not local: %d\n", chan);

        flush_dpro4_data();

        WORD err_reply = DPRO4EMU_ERROR_STS;
        WORD err_code = DPRO4EMU_ERR_CHAN_NOT_LOC;
        write_dpro4_data((char *)&err_reply, sizeof(WORD));
        write_dpro4_data((char *)&err_code, sizeof(WORD));
        return;
        }

    loc_chan = chan2local_chan(chan);

    DBG_DPRO4_DISP(printf("dpro4_emu_read_conn_pins: chan: %d  (loc_chan: %d) ==> \n",
                       chan, loc_chan));
    DBG_DPRO4_DISP(printf("    mode = %s   word size = %d   orientation = %s\n",
                          ((dpro4_emu_state[loc_chan].histogram) ? "Histogram" : "Capture"),
                          (dpro4_emu_state[loc_chan].wordSize),
                          ((dpro4_emu_state[loc_chan].orientation == DPRO4_ORI_LSB_First) ?
                          "LSB_first": "MSB_first")));

    WORD num_pins = dpro4_emu_state[loc_chan].numPins;
    WORD *pinlist = dpro4_emu_state[loc_chan].pinlist;

    DBG_DPRO4_DISP(printf("dpro4_emu_read_conn_pins: chan: %d  (loc_chan: %d) ==> \n",
                       chan, loc_chan));
    if (pinlist != (WORD *)NULL)
        {
        DBG_DPRO4_DISP(dump_pins(num_pins, pinlist));
        }
    else
        {
        DBG_DPRO4_DISP(printf("NULL pin list\n"));
        }

    // send reply command and pin information
    write_dpro4_data((char *)&resp_cmd, sizeof(WORD));
    // send number of pins
    write_dpro4_data((char *)&num_pins, sizeof(WORD));
    // send pin list if > 0 pins
    if ((pinlist != (WORD *)NULL) && (num_pins > 0))
        {
        write_dpro4_data((char *)&dpro4_emu_state[loc_chan].pinlist, (num_pins*sizeof(WORD)));
        }

    PtrDproPG pg = dpro4_emu_state[loc_chan].pingroup; // pointer to pingroup structure

    if ((pg != (PtrDproPG)NULL) && (pg->name != (char *)NULL))
        {
        // send length of pg name
        WORD namelen = strlen(pg->name);
        write_dpro4_data((char *)&namelen, sizeof(WORD));
        // send pg name
        write_dpro4_data((char *)&pg->name, namelen + 1);  // send \0 also
        }
    else
        {
        // send 0 length for pg name
        WORD zerolen = 0;
        write_dpro4_data((char *)&zerolen, sizeof(WORD));
        }
    }
*/

void dpro4_emu_xfer(void)
    {
    /*
    ** unsigned long data_size;
    ** double start_time, end_time;
    ** 
    ** read_dpro4_data((char *)&data_size, sizeof(unsigned long));   // get amt data to send
    ** //printf("dpro4_emu_xfer: data_size - %ld\n", data_size);
    ** 
    ** //start_time = evGetClk();
    ** 
    ** write_dpro4_data((char *)dummy_data, data_size*sizeof(unsigned short));
    ** 
    ** //end_time = evGetClk();
    ** //printf("  Send transfer time for %ld points: %f\n", data_size, end_time-start_time);
    */
    }


const char *dpro4_emu_command_name(WORD cmd)
    {
    switch (cmd)
        {
        case DPRO4EMU_ON:
            return "DPRO4EMU_ON";
        case DPRO4EMU_OFF:
            return "DPRO4EMU_OFF";
        case DPRO4EMU_INIT:
            return "DPRO4EMU_INIT";
        case DPRO4EMU_INIT_CHAN:
            return "DPRO4EMU_INIT_CHAN";
        case DPRO4EMU_CONNECT:
            return "DPRO4EMU_CONNECT";
        case DPRO4EMU_CONNECT_R:
            return "DPRO4EMU_CONNECT_R";
        case DPRO4EMU_DISCONNECT:
            return "DPRO4EMU_DISCONNECT";
        case DPRO4EMU_DISCONNECT_R:
            return "DPRO4EMU_DISCONNECT_R";
        case DPRO4EMU_SET:
            return "DPRO4EMU_SET";
        case DPRO4EMU_SET_R:
            return "DPRO4EMU_SET_R";
        case DPRO4EMU_SETUP_HW:
            return "DPRO4EMU_SETUP_HW";
        case DPRO4EMU_READ:
            return "DPRO4EMU_READ";
        case DPRO4EMU_DATA_RETURN:
            return "DPRO4EMU_DATA_RETURN";
        case DPRO4EMU_WAIT:
            return "DPRO4EMU_WAIT";
        case DPRO4EMU_WAIT_DONE:
            return "DPRO4EMU_WAIT_DONE";
        case DPRO4EMU_WAIT_TIMEOUT:
            return "DPRO4EMU_WAIT_TIMEOUT";
        case DPRO4EMU_ERROR_STS:
            return "DPRO4EMU_ERROR_STS";
        case DPRO4EMU_XFER:
            return "DPRO4EMU_XFER";
        case DPRO4EMU_AREYOUDONE:
            return "DPRO4EMU_AREYOUDONE";
        case DPRO4EMU_READY:
            return "DPRO4EMU_READY";
        case DPRO4EMU_CAPT_COUNT_Q:
            return "DPRO4EMU_CAPT_COUNT_Q";
        case DPRO4EMU_CAPT_COUNT_R:
            return "DPRO4EMU_CAPT_COUNT_R";
        case DPRO4EMU_SET_STS_Q:
            return "DPRO4EMU_SET_STS_Q";
        case DPRO4EMU_SET_STS_R:
            return "DPRO4EMU_SET_STS_R";
        case DPRO4EMU_CONN_PIN_Q:
            return "DPRO4EMU_CONN_PIN_Q";
        case DPRO4EMU_CONN_PIN_R:
            return "DPRO4EMU_CONN_PIN_R";
        case DPRO4EMU_DATA_SZ_Q:
            return "DPRO4EMU_DATA_SZ_Q";
        case DPRO4EMU_DATA_SZ_R:
            return "DPRO4EMU_DATA_SZ_R";
        default:
            return "unknown command";
        }
    }


// is the channel in the valid dpro range?
boolean valid_chan(WORD channel)
    {
    if ((channel < 1) || (channel > MAX_DPRO_CHAN))
        {
        return (FALSE);
        }
    else
        {
        return (TRUE);
        }
    }


// determines if the given channel is on this dpro_lite bank
boolean is_local_chan(WORD channel)
    {
    if (!valid_chan(channel))
        {
        return (FALSE);
        }

    int local_chan = channel - (NUM_DPRO4_CHANS * dpro_bank); // bank ranges from 0-7

    if ((local_chan > 0) && (local_chan <= NUM_DPRO4_CHANS))
        {
        return (TRUE);
        }
    else
        {
        return (FALSE);
        }
    }


// tests for valid_chan and is_local_chan, sends error if either fails 
boolean ok_channel(const WORD channel, const char*caller)
    {
    if (!valid_chan(channel))
        {
        printf("%s: Error - invalid channel: %d\n", caller, channel);

        // flush rest of incoming data for this command
        flush_dpro4_data();

        send_error(DPRO4EMU_ERROR_STS, DPRO4EMU_ERR_INVALID_CHAN);
        return (FALSE);
        }

    if (!is_local_chan(channel))
        {
        printf("%s: Error - channel not local: %d\n", caller, channel);

        // flush rest of incoming data for this command
        flush_dpro4_data();

        send_error(DPRO4EMU_ERROR_STS, DPRO4EMU_ERR_CHAN_NOT_LOC);
        return (FALSE);
        }

    return (TRUE);
    }


/*-h- WORD chan2local_chan(WORD channel)
**
**  Convert an actual channel number (ranging from 1-32) to
**  its corresponding local channel number (1-4) on this board
*/
WORD chan2local_chan(WORD channel)
    {
    if (!valid_chan(channel))  // if bogus channel return chan 1
        {
        printf("chan2local_chan: Warning - bogus channel! (returning "
               "channel 1 instead):\n    channel: %d\n", channel);
        return (1);
        }

    int local_chan = channel - (NUM_DPRO4_CHANS * dpro_bank); // bank ranges from 0-7

    if ((local_chan > 0) && (local_chan <= NUM_DPRO4_CHANS))
        {
        DBG_DPRO4_DISP(printf("chan2local_chan: %d to %d\n", channel, local_chan));
        return (WORD)local_chan;
        }
    else  // out of range, possibly what we were given was already a local chan...
        {
        printf("chan2local_chan: Warning - invalid local_chan:\n");
        printf("    channel: %d -  offset: %d = local_chan: %d\n", channel,
               (NUM_DPRO4_CHANS * dpro_bank), local_chan);
        if ((channel > 0) && (channel <= NUM_DPRO4_CHANS))  // channel is in local_chan range
            {
            return (channel);
            }
        else  // else just return (1)
            {
            return (1);
            }
        }
    }



/*-h- PtrDproPG findPinGroup(WORD num_pins, WORD *pinlist)
**
**  Looks through list of pingroups, seraching their pinlists to find a match
**  with our pinlist so we know which pingroup our pinlist belongs to.
*/
PtrDproPG findPinGroup(WORD num_pins, WORD *pinlist)
    {
    PtrDproTH pDproTH = GetCurrDproTHPtr();
    PtrDproPG pTmp;
    boolean match_found;

    DBG_DPRO4_DISP(printf("findPinGroup() called\n"));

    if ((!pinlist) || (num_pins == 0))
        {
        printf("findPinGroup: Error - NULL/empty pinlist\n");

        flush_dpro4_data();

        send_error(DPRO4EMU_ERROR_STS, DPRO4EMU_ERR_INVALID_PINS);
        return (PtrDproPG)NULL;
        }

    DBG_DPRO4_DISP(dump_pins(num_pins, pinlist));

    if (pDproTH == NULL)
        return (PtrDproPG)NULL;

    // loop through all pin groups
    for (pTmp = pDproTH->pPinGroups; pTmp != NULL; pTmp = pTmp->pNext )
        {
        // search for our pin list on all sites of this pingroup
        for (int site = 0; site < pTmp->numSites; site++)
            {
            match_found = TRUE;

            // pglist points to the start of the pins for this site
            LWORD *pglist = pTmp->pPinList + (site * pTmp->numPins);

            for (int i = 0; i < pTmp->numPins; i++)
                {
                if ((LWORD)(pinlist[i]) != pglist[i])
                    {
                    match_found = FALSE;  // bail out of this site, continue on to next site
                    break;
                    }
                }
            if (match_found)  // we've found out match, so bail out
                {
                DBG_DPRO4_DISP(printf("findPinGroup: pin list match found on pingroup '%s' site %d\n",
                                   pTmp->name, site));
                break;
                }
            }
        if (match_found)  // we've found out match, so bail out
            break;
        }

    if (match_found)
        {
        pCurrDPG = pTmp;
        return pCurrDPG;
        }
    else
        {
        DBG_DPRO4_DISP(printf("findPinGroup:pin list match not found\n"));
        return (PtrDproPG)NULL;                             //  not found
        }
    }



void dump_pins(WORD num_pins, WORD *pinlist)
    {
    if (!pinlist)
        {
        printf("dump_pins: Error - NULL pinlist\n");

        flush_dpro4_data();

        send_error(DPRO4EMU_ERROR_STS, DPRO4EMU_ERR_INVALID_PINS);
        return;
        }

    if (num_pins == 0)
        {
        printf("digital pins: <empty list>\n");
        return;
        }

    printf("digital pins:\n");
    for (WORD i = 0; i < num_pins; i++)
        {
        printf("%d  ", pinlist[i]);
        }
    printf("\n");
    }



void show_capture_queue(WORD loc_chan)
    {
    CAPTURE_QUEUE *pCQ = &dpro4_emu_state[loc_chan].data_queue;
    LWORD sum = 0;

    printf("Capture queue for channel %d    queue length: %d\n", loc_chan, pCQ->end_ct);

    if (pCQ->end_ct == 0)
        {
        printf("  queue is empty\n");
        return;
        }

    printf("  total_size: %ld   idx_head: %d   idx_tail: %d\n", pCQ->total_size,
           pCQ->idx_head, pCQ->idx_tail);

    for (int ct = 1, i = pCQ->idx_head; ct <= pCQ->end_ct; ct++, i++)
        {
        if (i > (MAX_CAPTS - 1))
            i = 0;

        printf("  %d.  idx: %d   start: %ld   end: %ld   size: %ld   wrap_size: %ld\n",
               ct, i, pCQ->capt_start[i], pCQ->capt_end[i], pCQ->capt_size[i],
               pCQ->capt_wrap_size[i]);

        sum += pCQ->capt_size[i];  // sum up sizes of all captures
        }

    if (sum != pCQ->total_size)  // make sure sizes match
        {
        printf("show_capture_queue: Warning: sum of captures mismatches (%ld) total data size (%ld)!!!\n",
               sum, pCQ->total_size);
        }
    }



void init_capture_queue(CAPTURE_QUEUE *pCQ)
    {
    boolean reinit = FALSE;

#if defined(TMS) && !defined(TMS_SIM)
    // create a sempahore to protect our data, if we already haven't
    if (pCQ->semMutex == 0)
        {
        pCQ->semMutex = semBCreate(SEM_Q_PRIORITY, SEM_FULL);
        //DBG_DPRO4_DISP(printf("init_capture_queue: mutex allocated (id = 0x%08lx)\n", pCQ->semMutex));
        printf("init_capture_queue: mutex allocated (id = 0x%08lx)\n", pCQ->semMutex);
        }
    else  // we already have allocated a semaphore
        {
        reinit = TRUE;

        // we want to to delete the semaphore and reallocate it, which will allow
        // initialize to unblock any deadlocked tasks pending on the sem,
        // if we somehow got into a deadlock state.  But we should first init all
        // the rest of the queue data first, so that any unblocked task won't start
        // using the old queue info while we're in the middle of resetting it.
        // The other possibility here would have been to do a semTake to do the
        // reset exclusively, but that way wouldn't have the benefit of allowing
        // initialize to revive a deadlocked task.
        }
#endif    

    pCQ->end_ct = 0;
    pCQ->idx_head = 0;
    pCQ->idx_tail = 0;
    pCQ->total_size = 0;

    for (int i = 0; i < MAX_CAPTS; i++)
        {
        pCQ->capt_start[i] = 0;
        pCQ->capt_end[i] = 0;
        pCQ->capt_size[i] = 0;
        pCQ->capt_wrap_size[i] = 0;
        }

    // We have issues with memory fragmentation, so it seems less wise to
    // do this unnecessary free/alloc here for no special reason
    //// free old data buffer if present
    //if (pCQ->data)
    //    free(pCQ->data);

    // alloc a new data buffer, but only if we already haven't
    if (pCQ->data == (WORD *)NULL)
        {
        pCQ->data = (WORD *)malloc(MAX_Q_DATA*sizeof(WORD));
        if (pCQ->data == (WORD *)NULL)
            {
            printf("init_capture_queue: Error allocating memory for capture queue\n");

            flush_dpro4_data();

            // send error status to dpro driver
            send_error(DPRO4EMU_ERROR_STS, DPRO4EMU_ERR_MEM_FAIL);
            return;
            }
        }

    if (reinit)
        {
#if defined(TMS) && !defined(TMS_SIM)

        SEM_ID oldSem = pCQ->semMutex;  // preserve old sem for deletion

        // allocate a new semaphore
        pCQ->semMutex = semBCreate(SEM_Q_PRIORITY, SEM_FULL);

        // delete the old one, awaken any tasks pending the old sem
        semDelete(oldSem);

#endif // defined(TMS) && !defined(TMS_SIM)
        }
    }


// This routine is called indirectly via the interrupt handler, so
// we need to use the async_error struct to handle any errors, rather
// than send them directly from here.
// The push/pop routines do not fully encapsulate all of the capture
// queue structure: their callers do some direct access of some fields,
// so we must put the semaphore take/give there, rather than in here.
boolean push_capture(WORD loc_chan, LWORD n_elems, WORD &capt_idx)
    {
    CAPTURE_QUEUE *pCQ = &dpro4_emu_state[loc_chan].data_queue;
    LWORD new_start;

    DBG_DPRO4_DISP(printf("push_capture called: loc_chan %d  n_elems: %ld  cur q size: %ld\n", loc_chan,
                       n_elems, pCQ->end_ct));

    // An asynchronous error has already occurred, but not yet been reported/cleared;
    // just bail out
    if (async_error.error)
        {
        printf("An async_error has already occurred and has not been reported/cleared.\n"
               "Exiting push_capture()\n", loc_chan);
        return (FALSE);
        }

    if (pCQ->end_ct >= MAX_CAPTS)
        {
        // set async error info for later (synchronous) error reporting to dpro extm
        async_error.error = TRUE;
        sprintf(async_error.msg, "ERROR (push_capture): cannot push, capture queue capture count "
                "(%d) would exceed limit (%d)\n", pCQ->end_ct, MAX_CAPTS);
        printf("%s", async_error.msg);
        async_error.err_reply = DPRO4EMU_ERROR_STS;
        async_error.err_code = DPRO4EMU_ERR_CAPT_OVFL;
        return (FALSE);
        }

    if (pCQ->total_size + n_elems >= MAX_Q_DATA)
        {
        // set async error info for later (synchronous) error reporting to dpro extm
        async_error.error = TRUE;
        sprintf(async_error.msg, "ERROR (push_capture): cannot push, capture queue total data size "
                "(%d) would exceed limit (%d)\n", pCQ->total_size + n_elems, MAX_Q_DATA);
        printf("%s", async_error.msg);
        async_error.err_reply = DPRO4EMU_ERROR_STS;
        async_error.err_code = DPRO4EMU_ERR_DATA_OVFL;
        return (FALSE);
        }

    if (pCQ->end_ct == 0)
        {
        new_start = 0;
        pCQ->idx_head = 0;  // might as well reset head index if we're empty queue
        pCQ->idx_tail = 0;  // might as well reset tail index if we're empty queue
        }
    else
        {
        // we start at next elem after end of last capture
        new_start = pCQ->capt_end[pCQ->idx_tail] + 1;

        if (new_start > (MAX_Q_DATA-1))  // wrap start val if necessary
            {
            new_start = 0;
            }

        pCQ->idx_tail++;  // we add ourselves to tail 
        if (pCQ->idx_tail > (MAX_CAPTS-1))  // if new capture tail is after end of list, 
            {                               // wrap to beginning
            pCQ->idx_tail = 0;
            }
        }

    pCQ->end_ct++;
    pCQ->total_size += n_elems;  // track total amount of data used
    capt_idx = pCQ->idx_tail;  // new capture is placed at tail index
    pCQ->capt_start[capt_idx] = new_start;  // set start index val
    pCQ->capt_size[capt_idx] = n_elems;  // set size of this capture

    // calculate data end point, wrapping if necessary
    pCQ->capt_end[capt_idx] = pCQ->capt_start[capt_idx] + n_elems;
    if (pCQ->capt_end[capt_idx] > (MAX_Q_DATA-1))  // wrap end val if necessary
        {
        pCQ->capt_end[capt_idx] -= MAX_Q_DATA;
        pCQ->capt_wrap_size[capt_idx] = MAX_Q_DATA - pCQ->capt_start[capt_idx] - 1;
        }
    else
        {
        pCQ->capt_wrap_size[capt_idx] = 0;  // use size = 0 if no wrap necessary
        }

    DBG_DPRO4_DISP(show_capture_queue(loc_chan));

    return (TRUE);
    }
    


// The push/pop routines do not fully encapsulate all of the capture
// queue structure: their callers do some direct access of some fields,
// so we must put the semaphore take/give there, rather than in here.
boolean pop_capture(WORD loc_chan, WORD &capt_idx)
    {
    CAPTURE_QUEUE *pCQ = &dpro4_emu_state[loc_chan].data_queue;

    DBG_DPRO4_DISP(printf("pop_capture called: loc_chan %d  cur q size: %d\n", loc_chan,
                       pCQ->end_ct));

    if (pCQ->end_ct == 0)
        {
        return (FALSE);
        }

    pCQ->end_ct--;
    capt_idx = pCQ->idx_head;  // "pop" head off queue

    if (pCQ->idx_head  != pCQ->idx_tail) // don't let head incr past tail -
        pCQ->idx_head++;                 // if head != tail, increment head index

    if (pCQ->idx_head > (MAX_CAPTS-1))  // if new capture head is after end of list, 
        {                               // wrap to beginning
        pCQ->idx_head = 0;
        }

    pCQ->total_size -= pCQ->capt_size[capt_idx];


    DBG_DPRO4_DISP(show_capture_queue(loc_chan));

    return (TRUE);
    }


LWORD peek_capture_size(const WORD loc_chan)
    {
    CAPTURE_QUEUE *pCQ = &dpro4_emu_state[loc_chan].data_queue;

    DBG_DPRO4_DISP(printf("peek_capture_size called: loc_chan %d  cur q size: %d\n", loc_chan,
                       pCQ->end_ct));

#if defined(TMS) && !defined(TMS_SIM)
    // grab the capture queue's semaphore before accessing queue
    DBG_DPRO4_SEM(printf("peek_capture_size: taking capture queue semaphore\n"));
    semTake(pCQ->semMutex, WAIT_FOREVER);
#endif // defined(TMS) && !defined(TMS_SIM)

    if (pCQ->end_ct == 0)
        {
        return 0;  // no captures on queue
        }

    LWORD num_els = pCQ->capt_size[pCQ->idx_head];

#if defined(TMS) && !defined(TMS_SIM)
    // release the semaphore
    DBG_DPRO4_SEM(printf("peek_capture_size: releasing capture queue semaphore\n"));
    semGive(pCQ->semMutex);
#endif // defined(TMS) && !defined(TMS_SIM)

    return (num_els);  // return num of data els
    }


