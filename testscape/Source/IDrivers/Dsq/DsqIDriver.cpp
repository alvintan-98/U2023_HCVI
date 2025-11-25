/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */


#include "../IDriversRes.h"
#include "../StepBusIo.h"
#include "DsqIDriver.h"
#include "../DynamicDigital/Include/DsqBrd.h"

#include "TraceMessage.h"

//-----------------------------------------------------------------------------
// Dsq primative level function.
// Each function maps to one instrument actions. such as setting a voltage.
//-----------------------------------------------------------------------------

static void TraceDriver (const char * messageText)
{
#ifdef WIN32
    TraceIDriver(messageText, TH_SLOT_DSQ);
#else
	StiTraceForEnvision ( messageText, STITRACE_DRIVER_DDP, STITRACE_STATUS_ERROR );
#endif
}

StiDsqBoard* DsqGetTestHeadBoard (UINT slot)
{
    return (StiDsqBoard*) GetTestHeadBoard (slot, TH_SLOT_DSQ);
}
	
static int ValidDsqSlot (UINT slot)
{
    if (! DsqGetTestHeadBoard (slot))
    {
        char message[512];
        sprintf (message, LoadIDriverString (IDS_DRIVER_TRACE21), slot, "DSQ");
        TraceDriver (message);
        slot = INVALIDSLOT;
    }

    return slot;
}

static int ValidDsqPin (int pin)
{
    if (pin >= DD_PINS_PER_BOARD)
    {
        char message[512];
        sprintf (message, LoadIDriverString (IDS_DSQDRIVER_TRACE5), pin);
        TraceDriver (message);
        return INVALIDPIN;
    }
    return pin;     // Low level check;
}



void ShadowTMUMode(UINT slot, DDP_TMU_MODE mode, DDP_TMU_PRESCALER prescaler)
{
	slot = ValidDsqSlot(slot);
    if (slot != INVALIDSLOT) {
        StiDsqBoard* board = DsqGetTestHeadBoard(slot);
        if (board)
            board->ShadowTMUMode(mode, prescaler);
	}

}


void ShadowTMURange (UINT slot, DDP_TMU_RANGES range)
{
	slot = ValidDsqSlot(slot);
    if (slot != INVALIDSLOT) {
        StiDsqBoard* board = DsqGetTestHeadBoard(slot);
        if (board)
            board->ShadowTMURange (range);
	}
}


void ShadowTMUFreqCount (UINT slot, const double count)
{
	slot = ValidDsqSlot(slot);
    if (slot != INVALIDSLOT) {
        StiDsqBoard* board = DsqGetTestHeadBoard(slot);
        if (board)
            board->ShadowTMUFreqCount (count);
	}
}


void ShadowTMUMUXSelect (UINT slot, unsigned short select)
{
	slot = ValidDsqSlot(slot);
    if (slot != INVALIDSLOT) {
        StiDsqBoard* board = DsqGetTestHeadBoard(slot);
        if (board)
            board->ShadowTMUMUXSelect (select);
	}
}

void ShadowTMUHOLDOFF (UINT slot, unsigned short set_def, double value)
{
	slot = ValidDsqSlot(slot);
    if (slot != INVALIDSLOT) {
        StiDsqBoard* board = DsqGetTestHeadBoard(slot);
        if (board)
            board->ShadowTMUHOLDOFF (set_def, value);
	}
}


void ShadowTMUError(UINT slot, DDP_TMU_ERROR errorCode)
{
	slot = ValidDsqSlot(slot);
    if (slot != INVALIDSLOT) {
        StiDsqBoard* board = DsqGetTestHeadBoard(slot);
        if (board)
            board->ShadowTMUError(errorCode);
	}

}


BOOL DsqDetectTmu (UINT slot)
{
//------------------------------------------------------------------------------
// Play register games to detect wheather the TMU rider board exists.
//------------------------------------------------------------------------------
    BOOL found = TRUE;
    STEPREG reg;
    WriteRegister (slot, DSQ_OFFSET_TMU_BRD_CNTL, 0x0000);
    ReadRegister(slot, DSQ_OFFSET_TMU_BRD_CNTL, &reg);
    if (reg != 0x0010)
        found = FALSE;
    WriteRegister (slot, DSQ_OFFSET_TMU_BRD_CNTL, 0xFFFF);
    ReadRegister(slot, DSQ_OFFSET_TMU_BRD_CNTL, &reg);
    if (reg != 0x003E)
        found = FALSE;
    return found;
}

void ShadowC0(UINT slot, int pin, UINT val)
{
	slot = ValidDsqSlot(slot);
	pin = ValidDsqPin(pin);
    if (slot != INVALIDSLOT) {
        StiDsqBoard* board = DsqGetTestHeadBoard(slot);
        if (board)
            board->ShadowC0(pin, val);
	}
}

void GetShadowC0(UINT slot, int pin, UINT * val)
{
	slot = ValidDsqSlot(slot);
	pin = ValidDsqPin(pin);
    if (slot != INVALIDSLOT) {
        StiDsqBoard* board = DsqGetTestHeadBoard(slot);
        if (board)
            board->GetShadowC0(pin, val);
	}
}

void ShadowT0(UINT slot, int pin, UINT val)
{
	slot = ValidDsqSlot(slot);
	pin = ValidDsqPin(pin);
    if (slot != INVALIDSLOT) {
        StiDsqBoard* board = DsqGetTestHeadBoard(slot);
        if (board)
            board->ShadowT0(pin, val);
	}
}

void GetShadowT0(UINT slot, int pin, UINT * val)
{
	slot = ValidDsqSlot(slot);
	pin = ValidDsqPin(pin);
    if (slot != INVALIDSLOT) {
        StiDsqBoard* board = DsqGetTestHeadBoard(slot);
        if (board)
            board->GetShadowT0(pin, val);
	}
}


void ShadowMasterClock (UINT slot, int src, double freq)
{
	slot = ValidDsqSlot(slot);
    if (slot != INVALIDSLOT) 
    {
		StiDsqBoard* testHeadBoard = DsqGetTestHeadBoard(slot);
        if (testHeadBoard)
            testHeadBoard->ShadowMasterClock(src, freq);
    }
}

void GetShadowMasterClock (UINT slot, int* src, double* freq)
{
	slot = ValidDsqSlot(slot);
    if (slot != INVALIDSLOT) 
    {
		StiDsqBoard* testHeadBoard = DsqGetTestHeadBoard(slot);
        if (testHeadBoard)
            testHeadBoard->GetShadowMasterClock(src, freq);
    }
}

void ShadowA0Clock (UINT slot, UINT divider)
{
	slot = ValidDsqSlot(slot);
    if (slot != INVALIDSLOT) 
    {
		StiDsqBoard* testHeadBoard = DsqGetTestHeadBoard(slot);
        if (testHeadBoard)
            testHeadBoard->ShadowA0Clock(divider);
    }
}


void ShadowA1Clock (UINT slot, UINT divider)
{
	slot = ValidDsqSlot(slot);
    if (slot != INVALIDSLOT) 
    {
		StiDsqBoard* testHeadBoard = DsqGetTestHeadBoard(slot);
        if (testHeadBoard)
            testHeadBoard->ShadowA1Clock(divider);
    }
}


void GetShadowHRamSetup  (UINT slot, DDP_HRAM_STORAGE_MODE *storageMode, DDP_HRAM_DATA_MODE *dataMode, DDP_HRAM_STORE_TYPE *storeType)
{
	slot = ValidDsqSlot(slot);
    if (slot != INVALIDSLOT) 
    {
		StiDsqBoard* testHeadBoard = DsqGetTestHeadBoard(slot);
        if (testHeadBoard)
            testHeadBoard->GetShadowHRamSetup(storageMode, dataMode, storeType);
    }
}


BOOL DsqSyncShadow (UINT slot)
{
	slot = ValidDsqSlot(slot);
    if (slot != INVALIDSLOT) 
    {
        STEPREG controlRegister1;
        STEPREG controlRegister2;
        STEPREG statusRegister;
        STEPREG reg;
        STEPREG jsri, readCode;

        ReadRegister(slot, DSQ_OFFSET_CONTROL_1, &controlRegister1);
        ReadRegister(slot, DSQ_OFFSET_CONTROL_2, &controlRegister2);
        ReadRegister(slot, DSQ_OFFSET_STATUS,    &statusRegister);

        BOOL breakTrapEnabled = (controlRegister1 & DSQ_CONTROL_1_BRKEN) >> 4;
        DDP_FIRST_FAIL_MODE firstFailMode = (DDP_FIRST_FAIL_MODE)((controlRegister2 & (DSQ_CONTROL_2_KA_FAIL | DSQ_CONTROL_2_HALT_FAIL)) >> 4);

        ReadRegister(slot, DSQ_OFFSET_DUT_PATTERN, &reg);
        UINT serialDUTMatchPattern = reg;
        ReadRegister(slot, DSQ_OFFSET_DUT_MASK, &reg);
        UINT serialDUTMatchMask  = reg;

        BOOL pendingBreak = (statusRegister & DSQ_STATUS_BRKDET) >> 5;
        BOOL pspOverFlow  = (statusRegister & DSQ_STATUS_PSPOVF) >> 6;
        BOOL pspUnderFlow = (statusRegister & DSQ_STATUS_PSPUNF) >> 7;
        BOOL lspOverFlow  = (statusRegister & DSQ_STATUS_LSPOVF) >> 8;
        BOOL lspUnderFlow = (statusRegister & DSQ_STATUS_LSPUNF) >> 9;
        BOOL pspNotEmpty  = (statusRegister & DSQ_STATUS_PSPNE)  >> 10;
        BOOL lspNotEmpty  = (statusRegister & DSQ_STATUS_LSPNE)  >> 11;
        BOOL s1           = (statusRegister & DSQ_STATUS_S1FLAG) >> 12;
        BOOL s2           = (statusRegister & DSQ_STATUS_S2FLAG) >> 13;
        BOOL c1           = (statusRegister & DSQ_STATUS_C1CNDX) >> 14;
        BOOL c2           = (statusRegister & DSQ_STATUS_C2CNDX) >> 15;

        BOOL kaEnabled = controlRegister1 & DSQ_CONTROL_1_KA_EN;
        ReadRegister(slot, DSQ_OFFSET_KA_TSET, &reg);
        int  kaTSet = reg;

        BOOL isTriggered = (controlRegister1 & DSQ_CONTROL_1_HRAM_NE)  >> 7;
        int  count       = 0;
        BOOL rollOver    = (statusRegister   & DSQ_STATUS_HCNTRO)    >>  4;

        DDP_BURST_MODE burstMode;
        if (statusRegister & DSQ_STATUS_RUN_MODE)
            burstMode = DDP_BURST_BURSTING;
        if (statusRegister & DSQ_STATUS_KA_MODE)
            burstMode = DDP_BURST_KA;
        if (statusRegister & DSQ_STATUS_IDLE_MODE)
            burstMode = DDP_BURST_IDLE;
        BOOL anyFail     = (statusRegister & DSQ_STATUS_ANYFAIL)   >>  3;
        ReadRegister(slot, DSQ_OFFSET_FAIL_COUNT_HI, &reg);
        int  failCount   = reg << 16;
        ReadRegister(slot, DSQ_OFFSET_FAIL_COUNT_LO, &reg);
        failCount += reg;
        ReadRegister(slot, DSQ_OFFSET_CYCLE_COUNT_HI, &reg);
        int  cycleCount  = reg << 16;
        ReadRegister(slot, DSQ_OFFSET_CYCLE_COUNT_LO, &reg);
        cycleCount += reg;
        ReadRegister(slot, DSQ_OFFSET_READ_CODE,      &readCode);
        ReadRegister(slot, DSQ_OFFSET_JSRI_JMPI_ADDR, &jsri);

		StiDsqBoard* testHeadBoard = DsqGetTestHeadBoard(slot);
        if (testHeadBoard)
        {
            testHeadBoard->ShadowHRamStatus (count, rollOver, isTriggered);
            testHeadBoard->ShadowKA     (kaTSet, kaEnabled);
            testHeadBoard->ShadowRunTime(burstMode, anyFail, failCount, cycleCount);
            testHeadBoard->ShadowSFlags (s1, s2);
            testHeadBoard->ShadowCFlags (c1, c2);
            testHeadBoard->ShadowFlags  (firstFailMode, breakTrapEnabled, serialDUTMatchPattern, serialDUTMatchMask, pendingBreak);
            testHeadBoard->ShadowReadCode (readCode);
            testHeadBoard->ShadowJsri   (jsri); 
            testHeadBoard->ShadowStack  (pspOverFlow, pspUnderFlow, lspOverFlow, lspUnderFlow, pspNotEmpty, lspNotEmpty);
        }
        return TRUE;
    }
    return FALSE;
}
