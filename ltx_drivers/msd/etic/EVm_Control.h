//
// Copyright (C) LTX Corporation, Westwood, MA 2004
//               ALL RIGHTS RESERVED
//
// Author: Andy Day
// Module: EVm_Control.h
// Created: Aug 13, 2004
// Description:
//
// History:
//    08-13-2004  aday   Initial version
//

#ifndef EVM_CONTROL_H
#define EVM_CONTROL_H

#include "EVm_Include.h"

#include "Pgid.hxx"

//  disconnect all relays in the tester for all PECs
MSD_FX1_ETIC_API(MSD_STATUS EVm_DisconnectRelays( void ));

//  set pin relays to either open or close state
MSD_FX1_ETIC_API(MSD_STATUS EVm_SetPinRelay( const EV_Pgid& pgid, FX1_RELAY ctype, boolean close, int index ));

//  set pin drivers
MSD_FX1_ETIC_API(MSD_STATUS EVm_SetPinState( const EV_Pgid& pgid, MSD_PIN_STATE state, boolean static_mode = FALSE ));


//  read pin high or low comparators
MSD_FX1_ETIC_API(MSD_STATUS EVm_ReadPinComparators( const EV_Pgid& pgid, boolean highComp, ev_multi_int32 *bool_results ));


MSD_FX1_ETIC_API(MSD_STATUS EVm_PPMUSetVMeasureI (const EV_Pgid& pins, 
		const FX1_PPMU_I_RANGE range, const float voltage));

MSD_FX1_ETIC_API(MSD_STATUS SetPPMUMeasureType (int p1, int p2, int p3));

#endif

