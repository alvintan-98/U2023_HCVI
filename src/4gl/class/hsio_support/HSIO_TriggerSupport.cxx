//
// Copyright (C) LTX-Credence Corporation 2010
//               ALL RIGHTS RESERVED
//
// Author:
//
// Module: TriggerSupport.cxx
//
// Created: May, 2010
//
// Function: This file contains support functions for trigger handling for the serdes (HSIO) instrument.
//
// History:
//    5/13/10   NMR  Initial version
//
//

#ifndef EV_SERDES_CADENCE_API_H
#endif

#ifndef EV_HSIOSUPPORT_HXX
#endif

#ifndef EVO_SYNCREFERENCE_HXX
#endif

#ifndef EVHSIOITERATOR_HXX
#include "stdio.h"
#include "bitset"
#include "vector"
#include "utl_PinML.h"
#endif

#ifndef TESTPROG_HXX
#endif

#ifndef RTTS_STUBS_H
#endif

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

extern void SerdesTraceError(const char *filename, int line_num, const char *fmt, ...);

// defined in /vobs/testscape/Source/IDrivers/Hsio/Hsio.cpp
extern void WriteHsioBigRegister (int slot, int offset, int data);
extern void HsioSyncBusConnection (int slot, int channel, bool connect, bool master, int tx_or_rx, int hsio_sd_index, unsigned short line);
#define SYNCBUS_ENABLE                0x000C
#define SYNCBYS_RECEIVE_CONFIG 	      0x0011


// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
