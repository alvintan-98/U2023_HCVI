//
// Copyright (C) LTX 2004
//               ALL RIGHTS RESERVED
//
// Author: Jack Shafirovich
// Module: EVm_RegSend.cpp
// Created: Sep 26, 2004
// Description:
//
// History:
//    09-26-04  jshafiro  Initial version

#ifndef EVM_REGSEND_H
#define EVM_REGSEND_H

#include "EVm_Include.h"
#include "Pgid.hxx"

MSD_FX1_ETIC_API(MSD_STATUS EVm_RegSendDefineParallel (const EV_Pgid pgid, const char * wavename, const unsigned int vectors));
MSD_FX1_ETIC_API(MSD_STATUS EVm_RegSendDefineSerial (const EV_Pgid pgid, const char * wavename, const unsigned int vectors,const unsigned short width,const boolean msb));
MSD_FX1_ETIC_API(MSD_STATUS EVm_RegSendClear (const char * wavename));
MSD_FX1_ETIC_API(MSD_STATUS EVm_RegSendClearAll ());

MSD_FX1_ETIC_API(MSD_STATUS EVm_RegSendLoad   ( const char * wavename, const unsigned int offset, const unsigned int length, const ev_multi_int32 *, const bool = false, const boolean = FALSE ));
MSD_FX1_ETIC_API(MSD_STATUS EVm_RegSendEnable ( const char * wavename, const unsigned int offset, const unsigned int length, const unsigned short trigger));

void EVm_SetRegSendBoardCacheDirty ();
void EVm_SetRegSendWaveCacheDirty ();

#endif // EVM_REGSEND_H
