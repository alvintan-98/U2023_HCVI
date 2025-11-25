/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//------------------------------------------------------------------------------
// Read/Write a generic flash page.
// Read does not check validity of data, and cannot "fail".
// Page writes are verified by reading the page back and comparing.
// Users of RF Dut Site Flash pages should create their own verification scheme (i.e. checksum).
//------------------------------------------------------------------------------

#include "stdafx.h"
#include "TestExecApi.h"
#include "StepDll.h"
#include "RfFlash.h"

static void SetFlashAddress(unsigned int address)
{
//------------------------------------------------------------------------------
// Set up the DUT board state machine for sucessive read/writes
//------------------------------------------------------------------------------
	unsigned short aReg0, aReg1, aReg2;

	// lsword [7:0] 
	aReg0 =  address & 0x00ff;
	// middle word [15:8]
	aReg1 = (address>>8) & 0x00ff;
	// ms word [19:16]
	aReg2 = (address>>16) & 0x000f;

	// Set a value on the address bus
	// Lower 8 Address Bits Loaded into DUT Reg 0
	sba->WriteDutBusRegister(0, aReg0);

	// Middle 8 Address Bits Loaded into DUT Reg 1
	sba->WriteDutBusRegister(1, aReg1);

	// Upper 4 Address Bits Loaded into DUT Reg 2
	sba->WriteDutBusRegister(2, aReg2);
	
	// latch the address to the device(s?)
	sba->WriteDutBusRegister(3, 0x00);

}

static void WriteByteToFlashAddress(unsigned int address, unsigned char byte)
{
//------------------------------------------------------------------------------
// Write one byte to flash by setting up address, then writing the byte.
//------------------------------------------------------------------------------
	// set the address for this write 
	SetFlashAddress(address);

	// first bus write cycle
	sba->WriteDutBusRegister(8,(unsigned short) byte);

}

static void WriteSubsequentByte(unsigned char byte)
{
//------------------------------------------------------------------------------
// Write one byte to flash using the address incrementing state machine.
//------------------------------------------------------------------------------
	sba->WriteDutBusRegister(8,(STEPREG) byte);
}

static void ReadByteFromFlashAddress(unsigned int address, unsigned char* byte)
{
//------------------------------------------------------------------------------
// Read one byte to flash by setting up address, then reading the byte.
//------------------------------------------------------------------------------
	// set the address for this write 
	SetFlashAddress(address);

    STEPREG word;
	// first bus write cycle
	sba->ReadDutBusRegister(8, &word);
    *byte = (unsigned char) word;
}

static void ReadSubsequentByte(unsigned char* byte)
{
//------------------------------------------------------------------------------
// Read one byte to flash using the address incrementing state machine.
//------------------------------------------------------------------------------
    STEPREG word;
	sba->ReadDutBusRegister(8, &word, FALSE);
    *byte = (unsigned char) word;
}

#define SDP_ADDR_1 0x00005555
#define SDP_ADDR_2 0x00002AAA
#define SDP_DATA_1 0xAA
#define SDP_DATA_2 0x55
#define SDP_DATA_3 0xA0
#define MAX_COUNT  0xFFF
static STISTATUS WriteDutFlashPageInternal (UINT chip, UINT page, unsigned char* pageData)
{
//------------------------------------------------------------------------------
// Write a page of data from a Dut Site flash chip.
//------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_OK;
    int i;
	unsigned char* tmpPtr = pageData;

    // set the data and address for Software Data Protect Enable sequence
    WriteByteToFlashAddress(chip << 17 | SDP_ADDR_1, SDP_DATA_1);
    WriteByteToFlashAddress(chip << 17 | SDP_ADDR_2, SDP_DATA_2);
    WriteByteToFlashAddress(chip << 17 | SDP_ADDR_1, SDP_DATA_3);
    WriteByteToFlashAddress((chip << 17) + (page * PAGESIZE + 0), *tmpPtr++);
    for(i = 1 ; i < PAGESIZE ; i++)
		WriteSubsequentByte(*tmpPtr++);
    WaitmSec (10);  // Wait for write cycle to complete.
    return status;
}


#define WRITE_RETRYS 4
extern STISTATUS WriteDutFlashPage (UINT chip, UINT page, unsigned char* pageData)
{
//------------------------------------------------------------------------------
// Write a page of data from a Dut Site flash chip, verify the write and rewrite
// when necessary.  The Flash chip write can fail because NT might interrupt the
// write cycle.
//------------------------------------------------------------------------------
    unsigned char testPageData[128];
    STISTATUS status = STISTATUS_ERROR;
    char msg [128];
    
    for (int i = 0 ; i < WRITE_RETRYS && status == STISTATUS_ERROR; i++)
    {
        WriteDutFlashPageInternal(chip, page, pageData);
        ReadDutFlashPage (chip, page, testPageData);
        if (memcmp(pageData, testPageData, PAGESIZE))
        {
            sprintf(msg, "Flash write failure on flash chip %d, page, %d, try %d.", chip + 1, page + 1, i + 1);
            if (i < WRITE_RETRYS - 1)
                strcat(msg, "  Retrying page write.");
            TraceMessage(msg);
        }
        else
            status = STISTATUS_OK;
    }

    return status;
}

extern STISTATUS ReadDutFlashPage (UINT chip, UINT page, unsigned char* pageData)
{
//------------------------------------------------------------------------------
// Read a page of data from a Dut Site flash chip.
//------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_OK;
    int i;
	unsigned char* tmpPtr = pageData;

    // define the starting address inside flash memory space
    ReadByteFromFlashAddress((chip << 17) + (page * PAGESIZE + 0), tmpPtr++);
    for(i = 1 ; i < PAGESIZE ; i++) 
        ReadSubsequentByte(tmpPtr++);
    return status;
}

