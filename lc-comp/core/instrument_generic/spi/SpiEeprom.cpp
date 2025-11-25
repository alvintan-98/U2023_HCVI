/*************************************************************************\    
* (c) Copyright 2009-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "SpiEeprom.h" // Assure can compile standalone.
#include "testerbus/hwaccess/HWContext.h"
#include <sstream>

using namespace LTXC;
using Core::SPI_Eeprom;

namespace {
	std::string htos(int v) {
		std::stringstream sstr;
		sstr<<"0x"<<std::hex<<v<<std::dec;
		return sstr.str();
	}

	unsigned char CMD_WREN = 0x06; // WriteEnable, 1 byte cmd only
	unsigned char CMD_WRDI = 0x04; // WriteDisable, 1 byte cmd only
	unsigned char CMD_RDSR = 0x05; // Read status, result = next byte.
	unsigned char CMD_WRSR = 0x01; // Write status, next byte = data.
	unsigned char CMD_READ = 0x03; // Read<address>. Data shifts out after address.
	unsigned char CMD_PPRG = 0x02; // PageProg<address> + n bytes (pagesize = X)

	unsigned int BUSY_STAT = 0x01; // 1 byte status busy indication.
}

//-----------------------------------------------------------------------------
SPI_Eeprom::SPI_Eeprom(const Core::InstrumentInfo &iInfo, const std::string &name, 
					   Core::SPI_Bus &spi, int size, int pageSize, int spd)
	: HwEeprom(iInfo,name,size), _spi(spi), _pageSize(pageSize), _speed(spd)
{
	if ((size < 256) || (size > 0x10000))
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "SPI_Eeprom:: Illegal size",("Size="+htos(size)));

	if ((pageSize > 256) || ((pageSize & 0x1f) != 0))
		COSMOS_THROW(Cosmos::RuntimeError,
					 "SPI_Eeprom:: Illegal page size",("Size="+htos(pageSize)));
}

SPI_Eeprom::~SPI_Eeprom()
{
}

//-----------------------------------------------------------------------------
unsigned int SPI_Eeprom::_waitReady(Core::HWContext &cxt)
{
	Cosmos::MicroSecDelay tout(8000); // 8ms timeout delay.
	for(int trys(2); (trys > 0); ) {
		unsigned char stat(0);		// Read status byte.
		_spi.blockRead(cxt, &CMD_RDSR, 1, &stat, 1);
		if ((stat & BUSY_STAT) == 0) return stat;
		if (tout.isDone()) --trys;
	}
	COSMOS_THROW(Cosmos::HwError, "SPI_Eeprom:: TimeOut detected on access.","");
}

//-----------------------------------------------------------------------------
int SPI_Eeprom::eRead(Core::HWContext &cxt, int addr, unsigned char dtbl[], int size)
{
	union {
		unsigned short word;
		unsigned char  byte[2];
	} splitter;
	splitter.word = addr;
	unsigned char cmd[3];
	cmd[0] = CMD_READ;				// Read Select.
	cmd[1] = splitter.byte[1];
	cmd[2] = splitter.byte[0];

	Cosmos::Mutex::Lock spiLock(_spi.getMutex());
	_spi.init(cxt, _speed);
	_waitReady(cxt);
	_spi.blockRead(cxt, cmd, 3, dtbl, size);
	_spi.disable(cxt);

	return size;
}

//-----------------------------------------------------------------------------
int SPI_Eeprom::eWrite(Core::HWContext &cxt, int addr, const unsigned char dtbl[], 
					   int size, bool, bool byPage)
{
	for(int idx(0); idx < size; ) {
		int wcnt = _pageSize - (addr & (_pageSize-1)); // Limit to pageSize per write.
		if (wcnt > (size-idx)) wcnt = size-idx; // Limit to remaining size.
		union {
			unsigned int  word;
			unsigned char byte[2];
		} splitter;
		splitter.word = addr;
		unsigned char cmd[3];
		cmd[0] = CMD_PPRG;				// Page program.
		cmd[1] = splitter.byte[1];
		cmd[2] = splitter.byte[0];

		Cosmos::Mutex::Lock spiLock(_spi.getMutex());
		_spi.init(cxt, _speed);
		_waitReady(cxt);
		_spi.write(cxt, &CMD_WREN, 1); // Write Enable, with full CS toggle.
		_spi.blockWrite(cxt, cmd, 3, &dtbl[idx], wcnt);
		_spi.disable(cxt);
		if (byPage) return wcnt;
		addr += wcnt;			// Move write address and buffer index to next page.
		idx  += wcnt;
	}
	return size;				// Return bytes written.
}

//-----------------------------------------------------------------------------
