/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// =========================================================================
// DSP api level for StepTech OEM system.
// 
// This modules essential function is to lookup and translate PinMap
// entries into a multisite list of slot/pin combinations.
//
// PinMaps are specified by name (CString&), index (int), and class (StiPinMap&).
// A straight pass through call is also provided.
// ========================================================================= 

#include "Dsp.h"
#include "DspIDriver.h"



STISTATUS StiDsp::BoardInit (UINT slot)
{
    return DspBoardInit(slot);
}

STISTATUS StiDsp::FPGARev (UINT slot, UINT FPGA, char* name, int* rev)
{
    STISTATUS status = STISTATUS_ERROR;
    *name = '\0';
    *rev = -1;
    STEPREG reg;
    if (FPGA == 0)
        status = StiIDriver::FPGARev(slot, FPGA, name, rev);
    else if (FPGA == 1)
    {
        strcpy (name, "Channel 1");
        ReadRegister (slot, 0x0100, &reg);
        *rev = reg;
        status = STISTATUS_OK;
    }
    else if (FPGA == 2)
    {
        strcpy (name, "Channel 2");
        ReadRegister (slot, 0x0180, &reg);
        *rev = reg;
        status = STISTATUS_OK;
    }
    return status;
}

BOOL      StiDsp::IsDsp (UINT slot)
{
    if (slot < OEM_TOTAL_SLOTS)
        if (DspGetTestHeadBoard(slot))
            return TRUE; 
    return FALSE;
}

BOOL StiDsp::IsThis (UINT slot)
{
    return IsDsp(slot);
}

