/*
**  dpro4_emu_hw.hxx
**
**  Copyright 7/2002   LTX Corp
**
**  Created by Bryon Daly
**
*/

#ifndef DPRO4EMUHW_HXX
#define DPRO4EMUHW_HXX

#if defined(TMS)

// tracks error status for errors that happen in interrupt handler code,
// so we can report it synchronously at a later point
typedef struct async_error_status
    {
    boolean error;
    char msg[256];
    WORD err_reply;
    WORD err_code;
    } ASYNC_ERROR_STATUS;


extern WORD dpro4AppendSetupCacheEntry(evRegCache &Cache, int SetupStrInst,
        ev_DPRO_CaptureMode SetupCapMode, ev_DPRO_CollectMode SetupColMode,
        WORD *pins, int numChans, int SetupWordSize, int setup_flags);

extern ASYNC_ERROR_STATUS async_error;

#if !defined(TMS_SIM)

extern void dpro4HugoDownLoad(WORD loc_chan);
boolean dpro4LoadCPM(ThreadPinGroupCapt *pThrdCaptures, evt_TMSActionPacket &rplyPkt); // program the CPM

#endif /* !defined(TMS_SIM) */

#endif /* defined(TMS) */

#endif /* DPRO4EMUHW_HXX */
