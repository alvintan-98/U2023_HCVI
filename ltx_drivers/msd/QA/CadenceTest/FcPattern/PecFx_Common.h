//********************************************************************************
// FILENAME: PecFx_Common.h
//********************************************************************************
// Copyright (c) 2004 LTX Corporation.
// All Rights Reserved
//
// VERSION 1.6
//
// Revision History :
// 3-18-2005 Added TRACE_ON define and TraceMessagePecFx function define (Bojan)
// 3-21-2005 Added SetDacOffsetGain function define (Bojan)
//
//********************************************************************************

#include "../../Source/IDrivers/FX1/EVm_Iterator.h"  // for iterating without passing in slot

extern EV_Pgid allSelectedPins;
extern UINT g_ccvStatus;

#define PEC_FX_BOARD_ID    0x03F0
#define FAC_FX_BOARD_ID    0X03F1
#define TMBD_FX_BOARD_ID   0x03F2

#define REFCLK_FX_BOARD_ID    0X03F4
#define VERBOSE_MODE     "verboseMode"
#define MAX_ERRORS "maxErrors"
#define MAX_ADDRESS "maxAddress"
#define TRACE_ON "traceOn"

extern "C" TESTAPP_API bool Sliding1TestBigReg (unsigned short bigAddress, unsigned short mask16);
extern "C" TESTAPP_API bool Sliding1TestHugeReg (reg_names regName, const EV_Pgid& channel, int32 mask32);
void TraceMessagePecFx (const char* buff);
void SetDacOffsetGain(int32 offset, int32 gain);

