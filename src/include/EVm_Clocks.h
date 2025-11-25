//
// Copyright (C) LTX Corporation, Westwood, MA 2004
//               ALL RIGHTS RESERVED
//
// Author: Todor Petrov
// Module: EVm_Clocks.h
// Created: November 19, 2004
// Description: Support for master clock and T0 and C0 clocks.
//
// History:
//    11-19-2004  tkp   Initial version
//

#ifndef EVM_CLOCKS_H
#define EVM_CLOCKS_H

#include <EVm_Include.h>

// The next functions are intended to be the official clocks API for use in
// Testscape and from the Cadence Digital Driver:
MSD_FX1_ETIC_API(int EVm_InitClocks ());
MSD_FX1_ETIC_API(MSD_STATUS EVm_UpdateTiming ());

MSD_FX1_ETIC_API(MSD_STATUS EVm_SetMasterClockReference (const MSD_MCLK_REF reference));

MSD_FX1_ETIC_API(MSD_STATUS EVm_SetMasterClock (const MSD_MCLK mclk, const double frequency, const MSD_MCLK_SRC source));

MSD_FX1_ETIC_API(MSD_STATUS EVm_EnableMasterClock (const MSD_MCLK mclk));

// The next function is shared with the timing set ETICs:
MSD_ETIC_API MSD_STATUS evm_tsetname2num (const char *tsetName, 
                                          int& first_tset, int& last_tset);

MSD_FX1_ETIC_API(MSD_STATUS EVm_SwitchToMSD());

//added functions to control rider card bus through huge box
MSD_FX1_ETIC_API(MSD_STATUS EVm_DisableRefclkRiderBus (int slot));
MSD_FX1_ETIC_API(MSD_STATUS EVm_EnableRefclkRiderBus (int slot));

#endif
