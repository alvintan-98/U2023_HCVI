/* *****************************************************************************
    Copyright (C) LTX 1990.  All rights reserved.

    File: ev_pt_reset.cxx

    Created:  Mark Deome,  Date 11-26-90

    Purpose: RTTS routine for ev_PT_reset.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	01-25-94  vas  Changed function calls GetMaxWCM() and GetMaxTSSM() to GetMaxMem1() and GetMaxMem2()
	03-14-00  vas  Revised for MUX head split memory (SPR LTXun09930)
	12-19-02  vas  Delete obsolete hardware config (SPR LTXun23525)

   ***************************************************************************** */
#include <stdlib.h>
#include <string.h>
#include "rtts_stubs.h"
#include "reg_exceptions.h"

#define DPM_ILDA_NUM_VECS	64
int ev_DPM_ILDA_Pid = 0;
int ev_first_pid = -1; 


extern int32 ev_DPMPatLoadAddr;		// defined in $ms/hw_primitives/tpa_primitives/hwp.cxx
extern int32 ev_DPMPatLoadInc;		// defined in $ms/hw_primitives/tpa_primitives/hwp.cxx

/* ***************************************************************************** */
/* RTTS */
/* ***************************************************************************** */
void 
ev_PT_reset ()
{
    GlobalAllocator::SetMaxPatternSize (EVr_CPM, ev_conf.GetMaxCPM());
    GlobalAllocator::SetMaxPatternSize (EVr_DPM, ev_conf.GetMaxDPM());
    GlobalAllocator::MakeMultiSegmentAllocator();
    /* allocate start from DPM vector into pid 0 */
    // Needs to reserve CPM memory for storing of finite atomic CPM patterns used by
    // etics EVe_Capacitance.cxx, EVe_TdrMeas.cxx. These patterns are allocated at
    // EVr_RESTART_NUM_VECS in CPM memory.
    ev_first_pid = ev_PT_alloc_internal (EVr_PT_INVALID_VSEGID, EVr_CPM, RESERVED_CPM_SIZE, FALSE, 1, EVr_LOAD_NONE, EVP_ExecuteNormal);

    EV_ASSERT1 ((ev_first_pid == 0), "Expected pid 0 for CPM restart vector - got %d", ev_first_pid);


    // Needs to reserve DPM memory for storing of sequence table entries for finite atomic CPM patterns
    // These entries would be created/overwritten by using psuedo register SQCPM at location EVr_SQCPM_RESERVED_ADDR
    ev_DPM_ILDA_Pid = ev_PT_alloc_internal (EVr_PT_INVALID_VSEGID, EVr_DPM, DPM_ILDA_NUM_VECS, FALSE, 1, EVr_LOAD_NONE, EVP_ExecuteNormal);
    ev_DPMPatLoadInc  = -1;
    ev_DPMPatLoadAddr = -1;
    RTTS_TRACE0 (EV_PT_RESET, "ev_PT_reset complete");
}
