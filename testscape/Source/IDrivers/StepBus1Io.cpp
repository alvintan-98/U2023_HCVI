/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
//-----------------------------------------------------------------------------
// Low level I/O for StepBus1 only.
//-----------------------------------------------------------------------------

#include "StepBusIo.h"
#include "StepDll.h"

#define SBA_PART_NUMBER     0x0079
#define SBB_PART_NUMBER     0x007A
#define SBA_ID_REG          0x0200
#define SBB_ID_REG          0x0000

#define REGISTER_ADDRESS_SPACE  0x00010000

BOOL StiStepBus1::InitializeIO ()
{
    INIT_BADDR (0);
    return TRUE;
}

BOOL StiStepBus1::OemTesterPresent()
{
    STEPREG sbaId = 0;
    STEPREG sbbId = 0;
    ReadRegister (SBA_ID_REG, &sbaId);
    ReadRegister (SBB_ID_REG, &sbbId);
    return (sbaId == SBA_PART_NUMBER && sbbId == SBB_PART_NUMBER);
}

ULONG StiStepBus1::WriteRegister (UINT offset, STEPREG data)
{
    if (offset < REGISTER_ADDRESS_SPACE)
        return boxWrite(0x0F, 0, offset, data);
    return FALSE;
}

ULONG StiStepBus1::ReadRegister (UINT offset, STEPREG *data, BOOL doPreRead)
{
    if (offset >= REGISTER_ADDRESS_SPACE)
    {
        *data = 0;
        return FALSE;
    }
    if (doPreRead)
        boxRead(0x0F, 0, offset, data);
    return boxRead(0x0F, 0, offset, data);
}

void StiStepBus1::ClearPipeLine(UINT offset)
{
    if (offset < REGISTER_ADDRESS_SPACE)
    {
        STEPREG dummyData;
        boxRead(0x0F, 0, offset, &dummyData);
    }
}

ULONG StiStepBus1::WriteBlock (UINT offset, UINT count, STEPREG *data, UINT inc)
{
    return boxWrite_block (0x0F, 0, offset, count, data, inc);
}

ULONG StiStepBus1::ReadBlock (UINT offset, UINT count, STEPREG *data)
{
    return boxRead_block (0x0F, 0, offset, count, data);
}

ULONG StiStepBus1::ReadBurst (UINT offset, UINT count, STEPREG *data)
{   // Simulation
    return boxRead_block (0x0F, 0, offset, count, data);
}

ULONG StiStepBus1::ReadBoxFlashHeader (UINT box,  StiFlashHeader& flash)
{
    return Flash_Page_Read(box, 0, (STEPREG*) &flash);
}

BOOL StiStepBus1::FlashIdPresent (UINT box)
{
    STEPREG flashID [2];
    flashIDRead(box, flashID);
    return (flashID[0] == 0xBFBF && (flashID[1] == 0x0707 || flashID[1] == 0x0808));
}

void StiStepBus1::StiWait (unsigned int uSec)
{
    ::StiWait (uSec);
}

void StiStepBus1::WaitWithBoxWrite (UINT uSec)
{
    UINT j;
    for (j = 0 ; j < uSec ; j ++)
        WriteRegister(0, 0);
}

void StiStepBus1::WaitWithSlotWrite (UINT uSec, UINT slot)
{
    UINT j;
    for (j = 0 ; j < uSec ; j ++) {
        WriteRegister((slot << 9) + 0, 0);
	}
}

ULONG StiStepBus1::SequencerRegisterWrite (UINT offset, UINT data)
{
    ULONG lData = data;
    REG_0_WRITE(0, offset, 1, &lData);
    return 0;
}

ULONG StiStepBus1::SequencerRegisterRead (UINT offset, UINT *data)
{
    REG_0_READ(0, offset, 1, (ULONG*) data);
    return 0;
}

ULONG StiStepBus1::WaitForSequencer (int timeout)
{
    return StiWaitForSequencer(timeout);
}

CX_BUS_TYPE StiStepBus1::GetStepBusType(void)
{
    return STEPBUS_1;
}
