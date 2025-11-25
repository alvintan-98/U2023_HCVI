/*
**  dsp_rcv_hw.hxx
**
**  Copyright 6/2001   LTX Corp
**
**  Created by Bryon Daly
**
*/
#ifndef DSPRCVHW_HXX
#define DSPRCVHW_HXX

#if defined(TMS) && !defined(TMS_SIM)

// external ref to the function pointer declared in evBoardStuff.cxx
//extern void (*dspHugoProcessDMA)(UINT32 val);

// proto for the function we set dspHugoProcessDMA to point to
//extern void dspHugoProcessDMA(UINT32 val);

extern void dspHugoDownLoad(PtrCaptObj pCapt); // new capture download routine

#endif /*  defined(TMS) && !defined(TMS_SIM) */

extern boolean dsp_rcv_fault;    // Is there a fault to report
extern int dsp_rcv_fault_code;   // the fault code we wish to return to ev_exec
extern char fault_msg[256];      // string fault message

#endif /* DSPRCVHW_HXX */
