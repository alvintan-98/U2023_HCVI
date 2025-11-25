/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
// ============================================================================
// The serial EEProm classes are used to read and write data to serial EEProms
// using the OEM system StepBus.  The class are instanciated with the addressing
// and data bits.  Read and write functions work after instanciation.
// ============================================================================ 

//include "stdafx.h"
// Disable compiler warning message C4244 - 
//   conversion from unsigned short to unsigned char, possible loss of data
#ifdef WIN32
#pragma warning( disable : 4244 )
#include <windows.h>
#endif

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include "StepDll.h"
#include "EEProm.h"

// *************************************************************************

unsigned char SerialEEProm::ClockDataIn(char lower_data_out)
{
	unsigned short ret_val;

	if(lower_data_out)		// Must we lower the data out pin ?
	{
		if(m_dataOutInverted)
			*m_originalDataValue |= m_dataOutBit;
		else
			*m_originalDataValue &= ~m_dataOutBit;
	}
    boxWrite(0x0F, 0, m_dataWriteAddress, *m_originalDataValue);
	boxWrite(0x0F, 0, m_dataWriteAddress,*m_originalDataValue);

	boxWrite(0x0F, 0, m_clockAddress,(*m_originalClockValue &= ~m_clockBit));
	WaitMicroSeconds (5);
	boxWrite(0x0F, 0, m_clockAddress,(*m_originalClockValue |=  m_clockBit));
	WaitMicroSeconds (5);
	ReadEEPromRegister(m_dataReadAddress, &ret_val);
	boxWrite(0x0F, 0, m_clockAddress,(*m_originalClockValue &= ~m_clockBit));
	WaitMicroSeconds (5);

	if(ret_val & m_dataInBit)
		return(1);

	return(0);
}

// *************************************************************************

void SerialEEProm::ClockDataOut(unsigned char bit)
{
	if((bit && !m_dataOutInverted) || (!bit && m_dataOutInverted))
		*m_originalDataValue |=  m_dataOutBit;
	else
		*m_originalDataValue &= ~m_dataOutBit;
	boxWrite(0x0F, 0, m_dataWriteAddress,*m_originalDataValue);

	boxWrite(0x0F, 0, m_clockAddress,(*m_originalClockValue &= ~m_clockBit));
	WaitMicroSeconds (5);
	boxWrite(0x0F, 0, m_clockAddress,(*m_originalClockValue |=  m_clockBit));
	WaitMicroSeconds (5);
	boxWrite(0x0F, 0, m_clockAddress,(*m_originalClockValue &= ~m_clockBit));
	WaitMicroSeconds (5);
}

void SerialEEProm::WaitMicroSeconds (UINT microSeconds)
{   // Each step bus write takes approximately 1 microsecond.
    for (UINT i = 0 ; i < microSeconds ; i ++)
        boxWrite(0x0F, 0, 0, 0);
}

ULONG SerialEEProm::ReadEEPromRegister (UINT offset, unsigned short* data)
{
                   boxRead(0x0F, 0, offset, data);
    ULONG status = boxRead(0x0F, 0, offset, data);
    return status;
}

// *************************************************************************

SerialEEProm_9346::SerialEEProm_9346(unsigned short addr,unsigned short *org_value,
					   unsigned short data_in,unsigned short data_out,
					   unsigned short clock,unsigned short word,
					   unsigned short write_prot,unsigned short chip_sel)
{
	m_dataWriteAddress  = m_dataReadAddress = m_clockAddress = addr;
	m_originalDataValue = m_originalClockValue = org_value;
	m_dataInBit     	= data_in;
	m_dataOutBit		= data_out;
	m_clockBit			= clock;
	m_wordBit			= word;
	m_writeProtectBit	= write_prot;
	m_chipSelectBit		= chip_sel;
	m_dataOutInverted 	= FALSE;

	m_sixteenBits 		= FALSE;
	m_writeEnabled 		= FALSE;
}

// *************************************************************************

SerialEEProm_9346::~SerialEEProm_9346()
{
	boxWrite(0x0F, 0, m_clockAddress,(*m_originalClockValue &= ~m_clockBit));
}

// *************************************************************************

void SerialEEProm_9346::OutputOpcode(unsigned short op,unsigned short addr)
{
	if((op == WRITE_9346) ||	// Must enable writing
	   ((op == WRITE_OPCODE_9346) && ((addr == ERAL_16) || (addr == ERAL_8) ||
									  (addr == WRAL_16) || (addr == WRAL_16))))
	{
		unsigned short addr = WEN_8;

		if(m_sixteenBits)
			addr = WEN_16;

		OutputOpcode(WRITE_OPCODE_9346,addr);

		DeselectDevice();
		m_writeEnabled = TRUE;
	}

	SetupForTransfer();

	ClockDataOut(1);						// Start Bit
	ClockDataOut((op & 2) >> 1);			// Op-Code MSB
	ClockDataOut(op & 1);					// Op-Code LSB

	OutputAddress(addr);
}

// *************************************************************************

void SerialEEProm_9346::OutputAddress(unsigned short addr)
{
	while(m_addressBits)
		ClockDataOut((addr >> (m_addressBits-- - 1)) & 1);
}

// *************************************************************************

void SerialEEProm_9346::SetupForTransfer(void)
{
	if(m_sixteenBits)                        // Select Word Length
	{
		m_addressBits = 6;					// Six address bits, sixteen data
		m_dataBits = 16;
		*m_originalDataValue |= m_wordBit;
	}
	else
	{
		m_addressBits = 7;					// Seven address bits, eight data
		m_dataBits = 8;
		*m_originalDataValue &= ~m_wordBit;
	}
	boxWrite(0x0F, 0, m_dataWriteAddress,*m_originalDataValue);

	*m_originalDataValue |= m_chipSelectBit;	// Set Chip Select Bit
	boxWrite(0x0F, 0, m_dataWriteAddress,*m_originalDataValue);
}

// *************************************************************************

void SerialEEProm_9346::DeselectDevice(void)
{
	if(m_writeEnabled)
	{
		SetupForTransfer();

		OutputOpcode(WRITE_OPCODE_9346,0);
		m_writeEnabled = FALSE;
	}

	*m_originalDataValue &= ~m_chipSelectBit;	// Reset Chip Select Bit
	boxWrite(0x0F, 0, m_dataWriteAddress,*m_originalDataValue);
}

// *************************************************************************

short SerialEEProm_9346::WaitForProgramDone(void)
{
	short count = 0,ret_val = TRUE;

	*m_originalDataValue &= ~m_chipSelectBit;	// Reset Chip Select Bit
	boxWrite(0x0F, 0, m_dataWriteAddress,*m_originalDataValue);
//	Sleep(1);	// Wait 1 mS
	*m_originalDataValue |= m_chipSelectBit;	// Set Chip Select Bit
	boxWrite(0x0F, 0, m_dataWriteAddress,*m_originalDataValue);

	while(!ClockDataIn())
	{
		if(++count == 15)					// Max 15mS write cycle
		{
			ret_val = FALSE;
			break;
		}
//		Sleep(1);	// Wait 1 mS
	}
	return(ret_val);
}

// *************************************************************************

short SerialEEProm_9346::EraseAll(unsigned short val)
{
	short ret_val = TRUE;

	if(val == 0xFFFF)
	{
		unsigned short addr = ERAL_8;

		if(m_sixteenBits)
			addr = ERAL_16;

		OutputOpcode(WRITE_OPCODE_9346,addr);

		ret_val = WaitForProgramDone();

		DeselectDevice();
	}
	else
	{
		short i;
		if(m_sixteenBits)
		{
			for(i=0;i<64;i++)
				if(!WriteSingle(i,val))
				{
					ret_val = FALSE;
					break;
				}
		}
		else
		{
			for(i=0;i<128;i++)
				if(!WriteSingle(i,val))
				{
					ret_val = FALSE;
					break;
				}
		}
	}
	return(ret_val);
}

// *************************************************************************

short SerialEEProm_9346::WriteSingle(unsigned short addr,unsigned short val)
{
	short ret_val;

	OutputOpcode(WRITE_9346,addr);

	while(m_dataBits--)
		ClockDataOut((val >> m_dataBits) & 1);

	ret_val = WaitForProgramDone();

	DeselectDevice();

	return(ret_val);
}

// *************************************************************************

short SerialEEProm_9346::WriteBlock(unsigned short addr,unsigned short len,void *ptr)
{
	short ret_val = TRUE;
	unsigned short ent = 0;

	if(m_sixteenBits)
	{
		unsigned short *arr = (unsigned short *)ptr;

		while(len--)
			if(!WriteSingle(addr++,arr[ent++]))
			{
				ret_val = FALSE;
				break;
			}
	}
	else
	{
		unsigned char *arr = (unsigned char *)ptr;

		while(len--)
			if(!WriteSingle(addr++,arr[ent++]))
			{
				ret_val = FALSE;
				break;
			}
	}
	return(ret_val);
}

// *************************************************************************

unsigned short SerialEEProm_9346::ReadSingle(unsigned short addr)
{
	unsigned short result = 0;

	m_readFailed = FALSE;

	OutputOpcode(READ_9346,addr);

	if(m_dataOutInverted)
		*m_originalDataValue |= m_dataOutBit;	// Data out bit goes low
	else
		*m_originalDataValue &= ~m_dataOutBit;	// Data out bit goes low
	boxWrite(0x0F, 0, m_dataWriteAddress,*m_originalDataValue);

	while(m_dataBits--)
		result = (result << 1) | ClockDataIn();

	DeselectDevice();

	return(result);
}

// *************************************************************************

void SerialEEProm_9346::ReadBlock(unsigned short addr,unsigned short len,void *ptr)
{
	unsigned short ent = 0;

	m_readFailed = FALSE;

	if(m_sixteenBits)
	{
		unsigned short *arr = (unsigned short *)ptr;

		while(len--)
			arr[ent++] = ReadSingle(addr++);
	}
	else
	{
		unsigned char *arr = (unsigned char *)ptr;

		while(len--)
			arr[ent++] = ReadSingle(addr++);
	}
}

// *************************************************************************

SerialEEProm_2416::SerialEEProm_2416 (unsigned short clock_addr,unsigned short org_value,
						unsigned short data_in,unsigned short data_out,
						unsigned short clock,unsigned short write_prot,
						unsigned short data_write_addr,
						unsigned short data_read_addr,
						unsigned short data_org_value,char invert_data)
{
	m_clockAddress		= clock_addr;
	m_originalClock     = org_value;
	m_originalClockValue = &m_originalClock;
	m_originalDataValue = &m_originalClock;

	m_dataOutInverted = invert_data;

	if(data_write_addr)
	{
		m_dataWriteAddress	= data_write_addr;
		m_originalData      = data_org_value;
    	m_originalDataValue = &m_originalData;
	}
	else
	{
		m_dataWriteAddress	= clock_addr;
		m_originalData      = org_value;
	}

	if(data_read_addr)
		m_dataReadAddress	= data_read_addr;
	else
		m_dataReadAddress	= m_dataWriteAddress;

	m_dataInBit     	= data_in;
	m_dataOutBit		= data_out;
	m_clockBit			= clock;
	m_writeProtectBit	= write_prot;

	m_sixteenBits 		= FALSE;

	m_pageNumber		= 0;

	*m_originalClockValue |= m_writeProtectBit;	// Write Protect Off
	StopData();
}

// *************************************************************************

SerialEEProm_2416::~SerialEEProm_2416()
{
}

// *************************************************************************

short SerialEEProm_2416::InitiateAccess(char read)
{
	short i;

	if(*m_originalClockValue & m_clockBit)	// If Clock Set
	{
			// Clear clock
		boxWrite(0x0F, 0, m_clockAddress,(*m_originalClockValue &= ~m_clockBit));
	}
		// Set Data bit
	if(m_dataOutInverted)
		boxWrite(0x0F, 0, m_dataWriteAddress,(*m_originalDataValue &= ~m_dataOutBit));
	else
		boxWrite(0x0F, 0, m_dataWriteAddress,(*m_originalDataValue |= m_dataOutBit));

	WaitMicroSeconds (5);
		// Set clock
	boxWrite(0x0F, 0, m_clockAddress,(*m_originalClockValue |= m_clockBit));
	WaitMicroSeconds (5);
		// Send start bit
	if(m_dataOutInverted)
		boxWrite(0x0F, 0, m_dataWriteAddress,(*m_originalDataValue |= m_dataOutBit));
	else
		boxWrite(0x0F, 0, m_dataWriteAddress,(*m_originalDataValue &= ~m_dataOutBit));
	WaitMicroSeconds (5);
		// Clear clock
	boxWrite(0x0F, 0, m_clockAddress,(*m_originalClockValue &= ~m_clockBit));

	ClockDataOut(1);                      // Slave address
	ClockDataOut(0);
	ClockDataOut(1);
	ClockDataOut(0);

	for(i=2;i>=0;i--)						// Page Address
		ClockDataOut((m_pageNumber >> i) & 1);

	ClockDataOut(read & 1);

		// Let Go Of Data Line
	if(m_dataOutInverted)
		boxWrite(0x0F, 0, m_dataWriteAddress,(*m_originalDataValue &= ~m_dataOutBit));
	else
		boxWrite(0x0F, 0, m_dataWriteAddress,(*m_originalDataValue |= m_dataOutBit));
		// Check for Ack
	return(!ClockDataIn(FALSE));
}

// *************************************************************************

short SerialEEProm_2416::SendData(unsigned char val)	// Send Eight Bit Value
{
	short i;

	for(i=0x80;i!=0;i>>=1)      			// Output Eight Bits
	{
		if(val & i)
			ClockDataOut(1);
		else
			ClockDataOut(0);
	}

		// Let Go Of Data Line
	if(m_dataOutInverted)
		boxWrite(0x0F, 0, m_dataWriteAddress,(*m_originalDataValue &= ~m_dataOutBit));
	else
		boxWrite(0x0F, 0, m_dataWriteAddress,(*m_originalDataValue |= m_dataOutBit));

	return(!ClockDataIn(FALSE));				// Check for Ack
}

// *************************************************************************

// Send Eight Bit Value
short SerialEEProm_2416::GetData(unsigned char& val,char do_ack)
{
	short i;

	val = 0;

		// Let Go Of Data Line
	if(m_dataOutInverted)
		boxWrite(0x0F, 0, m_dataWriteAddress,(*m_originalDataValue &= ~m_dataOutBit));
	else
		boxWrite(0x0F, 0, m_dataWriteAddress,(*m_originalDataValue |= m_dataOutBit));

	WaitMicroSeconds (5);

	for(i=0x80;i!=0;i>>=1)      			// Input Eight Bits
	{
		val <<= 1;
		if(ClockDataIn(FALSE))
			val |= 1;
	}

	if(do_ack)
		return(!ClockDataIn(FALSE));		// Check for Ack

	return(TRUE);
}

// *************************************************************************

void SerialEEProm_2416::StopData(void)			// Terminate Tx
{
		// Clock Low
	boxWrite(0x0F, 0, m_clockAddress,(*m_originalClockValue &= ~m_clockBit));

	WaitMicroSeconds (5);

		// Data low
	if(m_dataOutInverted)
		boxWrite(0x0F, 0, m_dataWriteAddress,(*m_originalDataValue |= m_dataOutBit));
	else
		boxWrite(0x0F, 0, m_dataWriteAddress,(*m_originalDataValue &= ~m_dataOutBit));

	WaitMicroSeconds (5);

		// Clock High
	boxWrite(0x0F, 0, m_clockAddress,(*m_originalClockValue |= m_clockBit));

	WaitMicroSeconds (5);

		// Data High
	if(m_dataOutInverted)
		boxWrite(0x0F, 0, m_dataWriteAddress,(*m_originalDataValue &= ~m_dataOutBit));
	else
		boxWrite(0x0F, 0, m_dataWriteAddress,(*m_originalDataValue |= m_dataOutBit));

	WaitMicroSeconds (5);
}

// *************************************************************************

unsigned short SerialEEProm_2416::ReadSingle(unsigned short addr)
{
	unsigned char ret_val = 0;

	m_readFailed = FALSE;

	m_pageNumber = (addr & 0x0700) >> 8;

	if(InitiateAccess(FALSE))		// Do Start, Page Addr etc (got to use write)
	{
		if(SendData(addr))			// Output Word Address
		{
			if(InitiateAccess())	// Setup For Read
			{
				GetData(ret_val,FALSE);	// No Ack
			}
			else
				m_readFailed = TRUE;
		}
		else
			m_readFailed = TRUE;
	}
	else
		m_readFailed = TRUE;
	StopData();
	WaitMicroSeconds (5);
	return(ret_val);
}

// *************************************************************************

void SerialEEProm_2416::ReadBlock(unsigned short addr,unsigned short len,void *ptr)
{
	unsigned short i = 0;
	unsigned char *arr,temp;

	m_readFailed = FALSE;

	arr = (unsigned char *)ptr;

	m_pageNumber = (addr & 0x0700) >> 8;

	if(InitiateAccess(FALSE))		// Do Start, Page Addr etc (got to use write)
	{
		if(SendData(addr))			// Output Word Address
		{
			if(InitiateAccess())	// Setup For Read
			{
				do
				{
					if(!GetData(temp,FALSE))
						break;
					arr[i++] = temp;
					if(len != 1)
						ClockDataOut(0);	// Send Ack
					WaitMicroSeconds (5);
				}
				while(--len);
			}
			else
				m_readFailed = TRUE;
		}
		else
			m_readFailed = TRUE;
	}
	else
		m_readFailed = TRUE;
	StopData();
	WaitMicroSeconds (5);
}

// *************************************************************************

short SerialEEProm_2416::WriteSingle(unsigned short addr,unsigned short val)
{
	short ret_val = TRUE,count = 0;
	m_pageNumber = (addr & 0x0700) >> 8;

	if(InitiateAccess(FALSE))		// Do Start, Page Addr etc
	{
		if(SendData(addr))			// Output Word Address
		{
			SendData(val);			// Do Ack
		}
		else
			ret_val = FALSE;
	}
	else
		ret_val = FALSE;
	StopData();

	while(!InitiateAccess(FALSE))
	{
		if(++count == 350)			// 10mS max delay (InitiateAccess > 30uS)
		{
			ret_val = FALSE;
			break;
		}
	}

	StopData();

	return(ret_val);
}

// *************************************************************************

short SerialEEProm_2416::WriteBlock(unsigned short addr,unsigned short len,void *ptr)
{
	unsigned char *arr = (unsigned char *)ptr;
	unsigned short count = 0,page = addr & 0x000F;
	short ret_val = TRUE;

	m_pageNumber = (addr & 0x0700) >> 8;

	while(len)
	{
		if(!ret_val)
			break;

		if(InitiateAccess(FALSE))		// Do Start, Page Addr etc
		{
			if(SendData(addr))			// Output Word Address
			{
				short wait_count = 0;

				do
				{
					if(!SendData(arr[count++]))
					{
						ret_val = FALSE;
						break;
					}
					++addr;
				}
				while(--len && (++page != 16));

				if((addr & 0x00FF) == 0)
				{
					++m_pageNumber;
					m_pageNumber &= 0x0007;
				}

				page = 0;

				StopData();
				while(ret_val && !InitiateAccess(FALSE))
				{
					if(++wait_count == 350)		// Max 10mS (InitiateAccess > 30uS)
					{
						ret_val = FALSE;
						break;
					}
				}
				StopData();
			}
			else
				ret_val = FALSE;
		}
		else
			ret_val = FALSE;
	}
	return(ret_val);
}

// *************************************************************************

short SerialEEProm_2416::EraseAll(unsigned short val)
{
	unsigned char *ptr;
	short ret_val = TRUE;

	ptr = new unsigned char[2048];

	memset(ptr,val,2048);
	ret_val = WriteBlock(0,2048,ptr);

	delete [] ptr;

	return(ret_val);
}

