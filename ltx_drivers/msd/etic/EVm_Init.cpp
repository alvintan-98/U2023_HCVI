//
// Copyright (C) LTX Corporation, Westwood, MA 2005
//               ALL RIGHTS RESERVED
//
// Author: Todor Petrov
// Module: EVm_Init.cpp
// Created: July 1, 2005
// Description: Initialization routines for the MSD drivers.
//
// History:
//    7-1-2005  tkp   Initial version
//

#include <EVm_RegSend.h>
#include <EVm_Capture.h>
#include <EVm_Context.hxx>
#include <etic/EVe_SerdesSequencer.hxx>


int EVm_InitOnUnload()
// This routine is called at program unload before executing the on-unload flow.
{
    EVm_Context* pcontext = evm_GetContext();
    if (pcontext)
        pcontext->Clear();

    EVm_RegSendClearAll();
    EVm_CaptureClearAll();
    EVm_HistogramClearAll();
    serdes_sequencer_init(true, true); // clear serdes sequences and waveforms
    
    return 0;
}
