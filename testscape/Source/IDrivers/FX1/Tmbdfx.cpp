/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */


#include "Tmbdfx.h"
#include "../StepBusIo.h"
#include "mtplib/mtp_endian.hxx"
#include <byteswap.h>

#define BOARD_ID                    0x0000
#define INVENTORY_EEPROM            0x0001
#define TMBD_BD_BCNT_H              0x0004
#define TMBD_BD_BCNT_L              0x0005
#define BUS_INTERFACE_FPGA_REV      0x0008
#define BOARD_CONTROL_REGISTER	    0x000B
#define TMBD_LUT_POINTER            0x000C
#define TMBD_LUT_DATA               0x000D
#define VIRTUAL_SLOT_REGISTER       0x000E
#define BOARD_RESET_REGISTER	    0x000F 
#define SYNCBUS_ENABLE              0X0010
#define SYNCBUS_READ                0X0011
#define SYNCBUS_CLOCK_PIN_CARD_SELECT_1 0X0012
#define SYNCBUS_CLOCK_PIN_CARD_SELECT_2 0X0013
#define SYNCBUS_TRIG_PIN_CARD_SELECT_1  0X0014
#define SYNCBUS_TRIG_PIN_CARD_SELECT_2  0X0015
#define SYNCBUS_POLARITY            0X0016
#define SYNCBUS_DUT_SYNC            0X0017
#define SYNCBUS_TRIG_PULSE_MUX      0X0018
#define SYNCBUS_TRIGGER_ARM         0X0019
#define SYNCBUS_I_F_RESET           0X001A
#define FAC_BOARD_ID                0x0020
#define FAC_INVENTORY_EEPROM        0x0021
#define FAC_FPGA_REV                0x0028
#define FAC_LUT_POINTER             0x002C
#define FAC_LUT_DATA                0x002D
#define REFCLK_BOARD_ID             0x0030
#define REFCLK_INVENTORY_EEPROM     0x0031
#define REFCLK_FPGA_REV             0x0038
#define TMU_BOARD_ID                0x0040
#define TMU_INVENTORY_EEPROM        0x0041
#define TMU_FPGA_REV                0x0048
#define TMBD_CAPADDR_H              0x004B
#define TMBD_CAPADDR_L              0x004C
#define TMBD_CAPDATA                0x004D
#define TMU_VIRTUAL_SLOT_REGISTER   0x004E
#define TMBD_CAPMSTAT               0x004F

static STEPREG riderIds[3] =
{
    0x03F1,
    0x03F4,
    0x03F3
};

const int exTmbdfxVirtualPecMap[8]={3,4,2,5,1,6,0,7};
const int mx20cTmbdfxVirtualPecMap[8]={3,4,2,5,6,1,7,0};
const int (*tmbdfxVirtualPecMap)[8] = NULL;

STISTATUS StiTmbdfx::BoardReset  (UINT slot) // Do big boix PURST and board init
{
    // Before doing the reset, check the LookupTable to find whether they match either
    // EX or MX20C lookup. If so, do not do the PURST on TMBDFX. (SPR - 115659)
    int DoTmbdReset = 0; // by default do not do PURST on TMBD
    STEPREG ReadBackStatus;
    for (int i = 0 ; i < 8 ; i++) {
        WriteRegister (slot, TMBD_LUT_POINTER, i);
        ReadRegister  (slot, TMBD_LUT_DATA, &ReadBackStatus);
        if ((ReadBackStatus != exTmbdfxVirtualPecMap[i]) && (ReadBackStatus != mx20cTmbdfxVirtualPecMap[i])) {
            DoTmbdReset = 1;
            break; // out of for (int i = 0 ; ...) loop
        }
    }
    if(17 != slot)   //SPR 116477 FXTMU needs a PURST crates 1 2 and 3 so inventory can be done -KRG     
        DoTmbdReset = 1;  //the PURST removes the virtual slot addresses so the TMBD can talk to the rider card
    
    for (unsigned short line = SYNCBUS_LINE_1; line <= SYNCBUS_LINE_8; line++)
        SyncBusDisconnectDrive(slot, line);
    
    if (DoTmbdReset == 1) {
        WriteRegister (slot, BOARD_RESET_REGISTER, 0x4); // Requires 0.5 sec delay afterwards
    }
    return STISTATUS_OK; //Put all init code here?
}

STISTATUS StiTmbdfx::AllBoardReset()
{
    STISTATUS status = STISTATUS_ERROR;
    int i;
    for (i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
        if (IsThis(i))
        {
            BoardReset(i);
            status = STISTATUS_OK;
        }
    return status;
}

STISTATUS StiTmbdfx::BoardInit (UINT slot) 
{
	EnableHugeBox(slot);
	SetupLookupTables(slot);
	return STISTATUS_OK; //Put all init code here?
}

BOOL      StiTmbdfx::IsThis (UINT slot) {return (GetBoard(slot) != NULL);}


// Internal


STEPREG StiTmbdfx::ReadInterfaceFpgaRev (UINT slot) 
{
    STEPREG fpgaRev;
    ReadRegister (slot, BUS_INTERFACE_FPGA_REV, &fpgaRev);
    return fpgaRev;
}

STEPREG StiTmbdfx::ReadRiderFpgaRev (UINT slot, TMBD_RIDER rider)
{
    STEPREG fpgaRev;
    ReadRegister (slot, FAC_FPGA_REV + rider * 0x0010, &fpgaRev);
    return fpgaRev;
}

StiTmbdfxBoard* StiTmbdfx::GetBoard (UINT slot)
{
	return (StiTmbdfxBoard*)GetTestHeadBoard (slot, TH_SLOT_TMBDFX);
}


STISTATUS StiTmbdfx::ReadRiderEEPromHeader  (UINT slot, StiFlashHeader& eeprom, TMBD_RIDER rider)
{
    STEPREG address = 0x0021 + rider * 0x0010;
    return ReadEEPromHeader (slot, eeprom, address);
}

BOOL StiTmbdfx::InitRiderDtt (UINT slot, TMBD_RIDER rider)
{
    STEPREG address = 0x0021 + rider * 0x0010;
    return InitDtt (slot, 1, address);
}


BOOL StiTmbdfx::DetectFac   (UINT slot)
{
    return DetectRider (slot, TMBD_RIDER_FAC);
}




BOOL StiTmbdfx::DetectRider(UINT slot, TMBD_RIDER rider)
{
    STEPREG id;
    ReadRegister (slot, 0x0020 + rider * 0x0010, &id);
    return id == riderIds[rider];
}

BOOL StiTmbdfx::IsFacPresent (UINT slot)
{
    StiTmbdfxBoard* board = GetBoard(slot);
    if (board)
        return board->IsFacPresent();
    return FALSE;
}

BOOL StiTmbdfx::IsRefClkPresent (UINT slot)
{
    StiTmbdfxBoard* board = GetBoard(slot);
    if (board)
        return board->IsRefClkPresent();
    return FALSE;
}

BOOL StiTmbdfx::IsTmuPresent (UINT slot)
{
    StiTmbdfxBoard* board = GetBoard(slot);
    if (board)
        return board->IsTmuPresent();
    return FALSE;
}
   

STISTATUS StiTmbdfx::EnableHugeBox (UINT slot)
{
	StiTmbdfxBoard* board = GetBoard(slot);
	if (board)
	{
		switch (slot)
		{
		case 17:
			WriteRegister (slot, VIRTUAL_SLOT_REGISTER,   0x8000);
			board->SetHugeBoxEnabled(TRUE);
			WriteRegister (slot, BOARD_CONTROL_REGISTER, 0xE002); //enable FAC, REFCLK and TMU bus
			WriteRegister (slot, TMU_VIRTUAL_SLOT_REGISTER,   0x8000);
			return STISTATUS_OK; 

		case 49:
			WriteRegister (slot, VIRTUAL_SLOT_REGISTER,   0x8008);
			board->SetHugeBoxEnabled(TRUE);
			WriteRegister (slot, BOARD_CONTROL_REGISTER, 0x4002); //enable TMU bus
			WriteRegister (slot, TMU_VIRTUAL_SLOT_REGISTER,   0x8008);   
			return STISTATUS_OK; 

		case 81:
			WriteRegister (slot, VIRTUAL_SLOT_REGISTER,   0x8010);
			WriteRegister (slot, BOARD_CONTROL_REGISTER, 0x4002); //enable TMU bus 
			WriteRegister (slot, TMU_VIRTUAL_SLOT_REGISTER,   0x8010);   
			return STISTATUS_OK; 

		case 113:
			WriteRegister (slot, VIRTUAL_SLOT_REGISTER,   0x8018);
			board->SetHugeBoxEnabled(TRUE);
			WriteRegister (slot, BOARD_CONTROL_REGISTER, 0x4002); //enable TMU bus
			WriteRegister (slot, TMU_VIRTUAL_SLOT_REGISTER,   0x8018);   
			return STISTATUS_OK; 

		default:
			char buf [256];
			sprintf(buf,"TMBDFX slot incorrect: slot %d",slot);
			TraceDriver(buf);	
		}
	}
    return STISTATUS_ERROR;
}



STISTATUS StiTmbdfx::SetupLookupTables (UINT slot)
{
	//pt - It's a bit of a mess however Tmbd Init is run twice.
	// first time it is done very early to allow communication with REFCLK
	// At that time System Type is not determinted yet and the call to 
	// StiIDriver::GetSysType() will return SYS_UNKNOWN
	//
	//if (tmbdfxVirtualPecMap == NULL)
	//{
		if (StiIDriver::GetSysType()==SYS_MX20C)
			tmbdfxVirtualPecMap=&mx20cTmbdfxVirtualPecMap;
		else
			tmbdfxVirtualPecMap=&exTmbdfxVirtualPecMap;
	//}

	for (int i = 0 ; i < 8 ; i++) 
	{
		WriteRegister (slot, TMBD_LUT_POINTER, i);
		WriteRegister (slot, TMBD_LUT_DATA, (*tmbdfxVirtualPecMap)[i]);
		if (DetectFac(slot))
			for (int j = 0; j < 32; j++)
			{
				WriteRegister (slot, FAC_LUT_POINTER, j);
				WriteRegister (slot, FAC_LUT_DATA, (*tmbdfxVirtualPecMap)[j % 8] + (j / 8) * 8);	
			}
	}
	return STISTATUS_OK;
}

void StiTmbdfx::ReadTMUBurstLet (UINT slot, ULONG startAddress, ULONG numPoints, USHORT *buffer)
{   
    // Uses SB2 burst transfer
    STEPREG     regValue;
  
    // set-up data address
    regValue = (STEPREG)(startAddress >> 16) & 0xffff;
    regValue |= 0x0100;
    WriteRegister (slot, TMBD_CAPADDR_H, regValue);
    regValue = (STEPREG)(startAddress & 0xffff);
    WriteRegister (slot, TMBD_CAPADDR_L, regValue);
    
    // Burst length
    regValue = (STEPREG) ((numPoints - 1) >> 16);
    WriteRegister(slot, TMBD_BD_BCNT_H, regValue);
    regValue = (STEPREG) ((numPoints - 1) & 0xffff);
    WriteRegister(slot, TMBD_BD_BCNT_L, regValue);

    ReadBurst (slot, (TMBD_CAPDATA), numPoints, buffer);
}

// Same as above, but enable diag mode burst read:  no packing / unpacking of
// data.
void StiTmbdfx::ReadTMUBurstLetDiag (UINT slot, ULONG startAddress, ULONG
numPoints, USHORT *buffer)
{
    // Uses SB2 burst transfer
    STEPREG     regValue;

    // set-up data address
    regValue = (STEPREG)(startAddress >> 16) & 0xffff;
    regValue |= 0x0100;
    regValue |= 0xC000;    // SPR 124378:  enable TDC burst mode
    WriteRegister (slot, TMBD_CAPADDR_H, regValue);
    regValue = (STEPREG)(startAddress & 0xffff);
    WriteRegister (slot, TMBD_CAPADDR_L, regValue);
 
    // Burst length
    regValue = (STEPREG) ((numPoints - 1) >> 16);
    WriteRegister(slot, TMBD_BD_BCNT_H, regValue);
    regValue = (STEPREG) ((numPoints - 1) & 0xffff);
    WriteRegister(slot, TMBD_BD_BCNT_L, regValue);

    ReadBurst (slot, (TMBD_CAPDATA), numPoints, buffer);

    regValue  = 0x8000;    // SPR 124378:  disable TDC burst mode
    WriteRegister (slot, TMBD_CAPADDR_H, regValue);
}

void StiTmbdfx::ReadTMUBurstDataRaw (UINT slot, ULONG startAddress, ULONG numPoints, USHORT *buffer)
{
    int blockSize;
    int pointsLeft = numPoints;
    USHORT* block = buffer;
 
    while (pointsLeft)
    {
        blockSize = min (pointsLeft, (int)(MAX_BURST_SAMPLES/12) * 12);  
        // blockSize must be a multiple of 12!   (because things increment by 4*3)
        pointsLeft -= blockSize;
        ReadTMUBurstLet (slot, startAddress, blockSize, block);
        startAddress = startAddress + (blockSize/3) ;
        block += blockSize;
    }
}


// Same as above, but change the block size to account for unpacked data in
// diag mode.
void StiTmbdfx::ReadTMUBurstDataRawDiag (UINT slot, ULONG startAddress, ULONG numPoints, USHORT *buffer)
{
    int blockSize;
    int pointsLeft = numPoints;
    USHORT* block = buffer;
 
    while (pointsLeft)
    {
        blockSize = min (pointsLeft, (int)(MAX_BURST_SAMPLES));  
        pointsLeft -= blockSize;
        ReadTMUBurstLetDiag (slot, startAddress, blockSize, block);
        startAddress = startAddress + (blockSize/3) ;
        block += blockSize;
    }
}

STISTATUS StiTmbdfx::ReadTMUData (UINT slot, ULONG startAddress, ULONG numPoints, ULONG* samples)
{
    STISTATUS status = STISTATUS_ERROR;
    if (FxTMUGoodForBurst (slot) && startAddress == 0 )
    {
        ReadTMUBurstDataRaw (slot, startAddress, numPoints, (USHORT*) samples);
        SWAP_2_SHORTS_ARRAY (samples, numPoints);
        status = STISTATUS_OK;
    }
    return status;
}

// Same as above, but enable the TMU 'diag' mode, which does not pack/unpack
// the DRAM data.
STISTATUS StiTmbdfx::ReadTMUDiagData (UINT slot, ULONG startAddress, ULONG numPoints, ULONG* samples)
{
    STISTATUS status = STISTATUS_ERROR;
    if (FxTMUGoodForBurst (slot) && startAddress == 0 )
    {
        ReadTMUBurstDataRawDiag (slot, startAddress, numPoints, (USHORT*) samples);
        SWAP_2_SHORTS_ARRAY (samples, numPoints);
        status = STISTATUS_OK;
    }
    return status;
}

BOOL StiTmbdfx::FxTMUGoodForBurst (UINT slot)
{
    if (GetBusType() != STEPBUS_2)
        return FALSE;
    StiTmbdfxBoard* board = GetBoard(slot);
    if (board)
    {
        if (board->GetInterfaceFPGARev() < 129)
            return FALSE;
        if (!board->IsTmuPresent())
            return FALSE;            
          if (board->GetTmuFPGARev() < 102)
              return FALSE;
    }
    else
        return FALSE;
    return TRUE;
}

BOOL StiTmbdfx::FxTMUisTMBD3 (UINT slot)
{
    if (GetBusType() != STEPBUS_2)
        return FALSE;
    StiTmbdfxBoard* board = GetBoard(slot);
    if (board)
    {
        if (board->GetInterfaceFPGARev() < 129)
            return FALSE;
    }
    else
        return FALSE;
    return TRUE;
}

// 1. Setup the Rising/Falling edge
// 2. Setup the front end circuit of trigger (PULSE, EDGE, LATCH)
// 3. connect trigger and clock line to sync bus
STISTATUS StiTmbdfx::ConnTmbdToSyncBus(UINT slot, UINT pin, SYNCBUS_LINE line, MSD_SYNCBUS_SLOPE slope, MSD_SYNCBUS_FRONTEND frontend, MSD_SYNCBUS_SYSCLK sysclk, MSD_SYNCBUS_LINE trgclk)
{
    STEPREG ReadBackStatus;
    int PecFXNo = (pin / 16) % 8;   // PecFXNo(0..7)

    // Enable SyncBus Drive
    SyncBusDrive (slot,line);

    /*********************************************************************
     * Program SyncBus Trigger line                                      *
     *********************************************************************/ 
    if (trgclk == MSD_SYNCBUS_TRIGGER) {

	// Select the pin card to connect to trigger line
	if (line <= SYNCBUS_LINE_4) {
	    ReadRegister  (slot, SYNCBUS_TRIG_PIN_CARD_SELECT_1, &ReadBackStatus);
	    ReadBackStatus &= ~(0xF << (4 * line));   // Clear the 4-bit data field to be updated
	    WriteRegister (slot, SYNCBUS_TRIG_PIN_CARD_SELECT_1, (ReadBackStatus | (PecFXNo << (4 * line))));
	}
	else {
	    ReadRegister  (slot, SYNCBUS_TRIG_PIN_CARD_SELECT_2, &ReadBackStatus);
	    ReadBackStatus &= ~(0xF << (4 * (line - SYNCBUS_LINE_5)));   // Clear the 4-bit data field to be updated
	    WriteRegister (slot, SYNCBUS_TRIG_PIN_CARD_SELECT_2, (ReadBackStatus | (PecFXNo << (4 * (line - SYNCBUS_LINE_5)))));
	}

	// Program trigger rising/falling polarity
	if (slope == MSD_SYNCBUS_RISING) {
	    ReadRegister  (slot, SYNCBUS_POLARITY, &ReadBackStatus);
	    WriteRegister (slot, SYNCBUS_POLARITY, (ReadBackStatus & (~(0x1 << (line + 8)))));   // Keep the current & change the specified line to zero (pos)
	}
	else {
	    ReadRegister  (slot, SYNCBUS_POLARITY, &ReadBackStatus);
	    WriteRegister (slot, SYNCBUS_POLARITY, (ReadBackStatus | (0x1 << (line + 8))));      // Keep the current & change the specified line to one (neg)
	}

	// Program Trigger Pulse, Edge or Latch mode 
	// Pulse mode : SYNCBUS_DUT_SYNC = OFF && TRG_PULSE_MUX = OFF
	if (frontend == MSD_SYNCBUS_PULSE) {
	    ReadRegister  (slot, SYNCBUS_DUT_SYNC, &ReadBackStatus);
	    WriteRegister (slot, SYNCBUS_DUT_SYNC, (ReadBackStatus & (~(0x1 << line))));
	    ReadRegister  (slot, SYNCBUS_TRIG_PULSE_MUX, &ReadBackStatus);
	    WriteRegister (slot, SYNCBUS_TRIG_PULSE_MUX, (ReadBackStatus & (~(0x1 << line))));
	}
	// Edge mode : SYNCBUS_DUT_SYNC = ON && TRG_PULSE_MUX = OFF
	else if (frontend == MSD_SYNCBUS_EDGE) {
	    ReadRegister  (slot, SYNCBUS_DUT_SYNC, &ReadBackStatus);
	    WriteRegister (slot, SYNCBUS_DUT_SYNC, (ReadBackStatus | (0x1 << line)));
	    ReadRegister  (slot, SYNCBUS_TRIG_PULSE_MUX, &ReadBackStatus);
	    WriteRegister (slot, SYNCBUS_TRIG_PULSE_MUX, (ReadBackStatus & (~(0x1 << line))));
	}
	// Latch Mode : SYNCBUS_DUT_SYNC = ON && TRG_PULSE_MUX = ON
	else {
	    ReadRegister  (slot, SYNCBUS_DUT_SYNC, &ReadBackStatus);
	    WriteRegister (slot, SYNCBUS_DUT_SYNC, (ReadBackStatus | (0x1 << line)));
	    ReadRegister  (slot, SYNCBUS_TRIG_PULSE_MUX, &ReadBackStatus);
	    WriteRegister (slot, SYNCBUS_TRIG_PULSE_MUX, (ReadBackStatus | (0x1 << line)));
	}
	return STISTATUS_OK;
    }

    /*********************************************************************
     * Program SyncBus Clock line                                        *
     *********************************************************************/ 
    else {
        // SPR144158 Disable SYNCBUS_DUT_SYNC register writes that choose
        // between the 33MHz clock on Master SyncBus interface and the 
        // SyncBus Clock Path from PecFX. These are controlled exclusively
        // if trgclk == MSD_SYNCBUS_TRIGGER above.

	// Program SyncBus Clock Path from PecFX
	if (sysclk == MSD_SYNCBUS_NOCLK) {
	    // Select the pin card to connect to clock line
	    if (line <= SYNCBUS_LINE_4) {
		ReadRegister  (slot, SYNCBUS_CLOCK_PIN_CARD_SELECT_1, &ReadBackStatus);
		ReadBackStatus &= ~(0xF << (4 * line));   // Clear the 4-bit data field to be updated
		WriteRegister (slot, SYNCBUS_CLOCK_PIN_CARD_SELECT_1, (ReadBackStatus | (PecFXNo << (4 * line))));
	    }
	    else {
		ReadRegister  (slot, SYNCBUS_CLOCK_PIN_CARD_SELECT_2, &ReadBackStatus);
		ReadBackStatus &= ~(0xF << (4 * (line - SYNCBUS_LINE_5)));   // Clear the 4-bit data field to be updated
		WriteRegister (slot, SYNCBUS_CLOCK_PIN_CARD_SELECT_2, (ReadBackStatus | (PecFXNo << (4 * (line - SYNCBUS_LINE_5)))));
	    }

	    // Program sync clock rising/falling polarity
	    if (slope == MSD_SYNCBUS_RISING) {
		ReadRegister  (slot, SYNCBUS_POLARITY, &ReadBackStatus);
		WriteRegister (slot, SYNCBUS_POLARITY, (ReadBackStatus & (~(0x1 << line))));   // Keep the current & change the specified line to zero (pos)
	    }
	    else {
		ReadRegister  (slot, SYNCBUS_POLARITY, &ReadBackStatus);
		WriteRegister (slot, SYNCBUS_POLARITY, (ReadBackStatus | (0x1 << line)));      // Keep the current & change the specified line to one (neg)
	    }
	}
	return STISTATUS_OK;
    }
    return STISTATUS_ERROR;
}

STISTATUS StiTmbdfx::SyncBusDrive (UINT slot, unsigned short line) 
{
	STEPREG ReadBackStatus;
	SyncBusDisconnectAllDrivers (slot, line);
	ReadRegister (slot, SYNCBUS_ENABLE, &ReadBackStatus);
	WriteRegister(slot, SYNCBUS_ENABLE, (ReadBackStatus | (0x1 << line)));
	return STISTATUS_OK;
} 

STISTATUS StiTmbdfx::SyncBusReceive (UINT slot, unsigned short line) {return STISTATUS_ERROR;}
STISTATUS StiTmbdfx::SyncBusDisconnectDrive (UINT slot, unsigned short line) {return DisconnTmbdFromSyncBus(slot, 0, line);} 

STISTATUS StiTmbdfx::SyncBusDisconnectReceive (UINT slot, unsigned short line) 
{
    STEPREG ReadBackStatus;

	// Disconnect line from syncbus
	ReadRegister  (slot, SYNCBUS_ENABLE, &ReadBackStatus);
	WriteRegister (slot, SYNCBUS_ENABLE, ReadBackStatus & (~(0x100 << line)));

    return STISTATUS_OK;
}

// Disconnect tmbd from syncbus
STISTATUS StiTmbdfx::DisconnTmbdFromSyncBus(UINT slot, UINT pin, UINT line)
{
    STEPREG ReadBackStatus;

    // Disconnect line from syncbus
    ReadRegister  (slot, SYNCBUS_ENABLE, &ReadBackStatus);
    WriteRegister (slot, SYNCBUS_ENABLE, ReadBackStatus & (~(0x1 << line)));

    // SPR144158 Disabled register writes that are controlled by ConnTmbdToSyncBus
    // ReadRegister  (slot, SYNCBUS_POLARITY, &ReadBackStatus);
    // WriteRegister (slot, SYNCBUS_POLARITY, (ReadBackStatus & (~(0x1 << (line + 8)))));   // Keep the current & change the specified line to zero (pos)

    // Disconnect DUT_SYNC
    // ReadRegister  (slot, SYNCBUS_DUT_SYNC, &ReadBackStatus);
    // WriteRegister (slot, SYNCBUS_DUT_SYNC, (ReadBackStatus & ~(0x1 << line)));

    // ReadRegister  (slot, SYNCBUS_TRIG_PULSE_MUX, &ReadBackStatus);
    // WriteRegister (slot, SYNCBUS_TRIG_PULSE_MUX, (ReadBackStatus & (~(0x1 << line))));    

    WriteRegister (slot, SYNCBUS_TRIGGER_ARM , ~(0x1 << line));

    return STISTATUS_OK;
}

// Setup the latch circuit
STISTATUS StiTmbdfx::SetupSyncBusTrgLatch(UINT slot, UINT line)
{
    // Enable the trigger latch through cpu arm
    WriteRegister (slot, SYNCBUS_TRIGGER_ARM , (0x1 << line));

    return STISTATUS_OK;
}

