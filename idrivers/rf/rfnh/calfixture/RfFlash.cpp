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

#include "TestExecApi.h"
#include "RfFlash.h"


// Set up the DUT board state machine for sucessive read/writes
static void SetFlashAddress( unsigned int address )
{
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


// Read one byte from flash by setting up address, then reading the byte.
static void ReadByteFromFlashAddress( unsigned int address, unsigned char *byte )
{
	// set the address for this write 
	SetFlashAddress( address );

	STEPREG word;
	// first bus write cycle
	sba->ReadDutBusRegister( 0, 8, &word );
	*byte = (unsigned char)word;
}

// Read one byte from flash using the address incrementing state machine.
static void ReadSubsequentByte( unsigned char *byte )
{
	STEPREG word;
	sba->ReadDutBusRegister( 0, 8, &word, FALSE );
	*byte = (unsigned char)word;
}

#define SDP_ADDR_1 0x00005555
#define SDP_ADDR_2 0x00002AAA
#define SDP_DATA_1 0xAA
#define SDP_DATA_2 0x55
#define SDP_DATA_3 0xA0
#define MAX_COUNT  0xFFF


// Read a page of data from a Dut Site flash chip.
void ReadDutFlashPage( unsigned int chip, unsigned int page, unsigned char *pageData )
{
	// define the starting address inside flash memory space
	ReadByteFromFlashAddress( (chip << 17) + page * iFlashPageSize, pageData++ );

	for( unsigned int i = 1;  i < iFlashPageSize;  i++ )
		ReadSubsequentByte( pageData++ );
}
