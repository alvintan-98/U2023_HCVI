/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
// ============================================================================
// The serial EEProm classes are used to read and write data to serial EEProms
// using the OEM system StepBus.  The class are instanciated with the addressing
// and data bits.  Read and write functions work after instanciation.
// ============================================================================ 

#ifndef EEProm_H
#define EEProm_H

#include "MSVSDefs.h"

// ============================================================================
// Base class for serial EEProm parts.
// ============================================================================ 
class CXSerialEEProm
{
public:
	unsigned int  			m_clockAddress;
    unsigned int  			m_dataWriteAddress;
    unsigned int  			m_dataReadAddress;
    unsigned short			m_wordBit;
    unsigned short			m_dataInBit;
	unsigned short 			m_dataOutBit;
	unsigned short			m_writeProtectBit;
    unsigned short			m_clockBit;
    unsigned short			m_chipSelectBit;
    unsigned short          m_originalData;
    unsigned short          m_originalClock;
	unsigned short			*m_originalDataValue;
    unsigned short			*m_originalClockValue;
    unsigned short			m_pageNumber;
	char					m_dataOutInverted;
    char                    m_readFailed;
    char                    m_sixteenBits;  // Data length

	void					ClockDataOut(unsigned char bit);
	unsigned char			ClockDataIn(char lower_data_out = TRUE);
	static unsigned short	CalculateChecksum(void *block, int block_length);
	virtual unsigned short  ReadSingle(unsigned short addr) = 0;
	virtual void			ReadBlock(unsigned short addr,unsigned short len, void *ptr) = 0;
	virtual short			WriteSingle(unsigned short addr, unsigned short val = 0xFFFF) = 0;
	virtual short			WriteBlock(unsigned short addr,unsigned short len, void *ptr) = 0;
	virtual short			EraseAll(unsigned short val = 0xFFFF) = 0;
    void                    WaitMicroSeconds (UINT microSeconds);
    ULONG                   ReadEEPromRegister (UINT offset, unsigned short* data);
};

#define WRITE_OPCODE_9346   0x0000
#define WRITE_9346			0x0001
#define READ_9346			0x0002

#define ERAL_16				0x0020
#define ERAL_8              0x0040
#define WRAL_16				0x0010
#define WRAL_8				0x0020
#define WEN_16				0x0030
#define WEN_8				0x0060

// ============================================================================
// This part is not used in the OEM system, but pre-existed in the code.
// ============================================================================ 
class CXSerialEEProm_9346 : public CXSerialEEProm
{
public:
					CXSerialEEProm_9346(unsigned int addr,
						unsigned short *org_value,
						unsigned short data_in,
						unsigned short data_out,unsigned short clock,
						unsigned short word,unsigned short write_prot,
						unsigned short chip_sel);

					~CXSerialEEProm_9346();
private:
	short 			m_addressBits;
	short 			m_dataBits;
	short 			m_writeEnabled;

	void			OutputOpcode(unsigned short op,unsigned short addr);
	void			OutputAddress(unsigned short addr);
	void 			SetupForTransfer(void);
	void 			DeselectDevice(void);
	short			WaitForProgramDone(void);
public:

	unsigned short  ReadSingle(unsigned short addr);
	void			ReadBlock(unsigned short addr,unsigned short len, void *ptr);
	short			WriteSingle(unsigned short addr,unsigned short val);
	short			WriteBlock(unsigned short addr,unsigned short len,	void *ptr);
	short			EraseAll(unsigned short val);
};

// ============================================================================
// The MicroChip 2416 is used in OEM system test head boards.
// ============================================================================ 
class CXSerialEEProm_2416 : public CXSerialEEProm
{
public:
					CXSerialEEProm_2416(unsigned int addr,	// Usually data & clock
						unsigned short org_value,
						unsigned short data_in,
						unsigned short data_out,
						unsigned short clock,
						unsigned short write_prot = 0,
						unsigned int   data_write_addr = 0,
						unsigned int   data_read_addr = 0,
						unsigned short data_org_value = 0,
						char invert_data = FALSE);

					~CXSerialEEProm_2416();
private:
	short			InitiateAccess(char read = TRUE);
	short			SendData(unsigned char val);
	short			GetData(unsigned char& val,char do_ack = TRUE);
public:
	void			StopData(void);

	unsigned short 	ReadSingle(unsigned short addr);
	void			ReadBlock(unsigned short addr,unsigned short len, void *ptr);
	short		 	WriteSingle(unsigned short addr,unsigned short val);
	short			WriteBlock(unsigned short addr,unsigned short len, void *ptr);
	short			EraseAll(unsigned short val);
};

#endif
