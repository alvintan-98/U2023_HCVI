/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "SpiFlashXilinx.h" // Assure can compile standalone.
#include "testerbus/hwaccess/HWContext.h"
#include <iomanip>

using namespace LTXC;
using Core::SPI_FlashXilinx;

namespace {
	std::string htos(int v) {
		std::stringstream sstr;
		sstr<<"0x"<<std::hex<<v<<std::dec;
		return sstr.str();
	}

	unsigned char CMD_RDSR = 0xD7; // Read status, result = next byte.
	unsigned char CMD_RDID = 0x9f; // Read ID,     result = next 4 bytes.
	unsigned char CMD_FAST = 0x0B; // Fast Read<address>+dummyByte

	unsigned char CMD_BLKC = 0x50; // Block Clear   ( 4k)<address>.
	unsigned char CMD_SEGC = 0x7C; // Segment Clear (64k)<address>.
	unsigned char CMD_BWRT = 0x84; // BufferWrite<address>, next n bytes
	unsigned char CMD_PPRG = 0x88; // PageProgram<address>, next n bytes

	unsigned int BUSY_STAT = 0x8000; // 2 byte status busy indication.
        unsigned int xilinxNumPage[] = {0, 0, 512, 0, 2048, 4096, 4096, 0}; // Number of pages

}

//-----------------------------------------------------------------------------
SPI_FlashXilinx::SPI_FlashXilinx(const Core::InstrumentInfo &iInfo, const std::string &name, 
						   Core::SPI_Bus &spi, int size, int spd)
	: SpiFlash(iInfo,name,spi,size), _speed(spd), _pageSize(0), _deviceId(0)
{
        if ((size < 256 * 512) || (size > 4096 * 528)) // XC3S50 is smallest at 512 pages @ 256 bytes/page. Largest is XC3S1400 with 4096 pages at 528 bytes/page
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "SPI_FlashXilinx:: Illegal size",("Size="+htos(size)));

}

SPI_FlashXilinx::~SPI_FlashXilinx()
{
}

void SPI_FlashXilinx::_calcAddr(unsigned char *buf, unsigned int addr) const {
  if (_pageSize == 264) { // Default addressing mode, 264 byte page size
    buf[1] = (addr / 264) >> 7; // Get high address
    buf[2] = (((addr / 264) & 0x7F) << 1) | ((addr % 264) >> 8); // Get page number and add in remainder from address within page
    buf[3] = (addr % 264) & 0xFF; // Only lower 8 bits
  }
  else { // Optional power of 2 addressing, 256 byte page size
    buf[1] = (addr / 65536) & 0xFF;
    buf[2] = (addr / 256) & 0xFF; // Get page number and add in remainder from address within page
    buf[3] = addr & 0xFF; // Only lower 8 bits
  }
}

double SPI_FlashXilinx::getDelayTime(enum DelayCode dc) const
{
	switch(dc) {
	case SectorClrTimeOut: return +Xilinx_SecClearTimeOut * 1e-6; // Timeout    = 5sec + 10%
	case BlockClrTimeOut: return +Xilinx_BlkClearTimeOut * 1e-6; // Timeout    = 100ms + 10%
	case SectorClrPollDly: return +Xilinx_SecClearPollDly * 1e-6; // Poll delay = 10ms
	case PageProgTimeOut:  return +Xilinx_PageProgTimeOut * 1e-6; // Timeout    = 6ms + 10%
	case PageProgPollDly:  return +Xilinx_PageProgPollDly * 1e-6; // Poll delay = 1ms
	default: return 0;
	}
}

//-----------------------------------------------------------------------------
unsigned int SPI_FlashXilinx::readStatus(Core::HWContext &cxt)
{
	Cosmos::Mutex::Lock spiLock(_spi.getMutex());
	_spi.init(cxt, _speed);
								// Read 2 bytes of status for generic support.
	unsigned short stat(0);     //  1 byte status eeproms repeat status byte.
	_spi.blockRead(cxt, &CMD_RDSR, 1, (unsigned char*)&stat, 2);
	
	if ((stat == 0xffff) && (_deviceId == 0))
		_deviceId = 0xffffffff; // Set to not available mode.

								// Read id if not busy and not previously set.
	else if ((_deviceId == 0) && ((stat & BUSY_STAT) != 0)) {
		_spi.blockRead(cxt, &CMD_RDID, 1, (unsigned char*)&_deviceId, 4);
		if (_deviceId == 0)
			_deviceId = 0xffffffff; // Set to not available mode.
		else { 					// Read UID if one exists.
			unsigned char ubuf[4];
			memcpy(ubuf,&_deviceId,sizeof(ubuf));
			unsigned int rsize(sizeof(ubuf));

			if (rsize > 0) { // Convert UID to a Hex coded string.
				std::stringstream sstr;
				sstr<<std::setfill('0')<<std::hex;
				bool nz(false);
				for(unsigned int i(0); i<rsize; ++i) {
					sstr<<std::setw(2)<<(int)ubuf[i];
					nz |= (ubuf[i] != 0);
				}
				if (nz)			// Only set value if non-zero.
					_uid = sstr.str();
			}
			_pageSize = ((stat & 0x1) ? 256 : 264) * (((_deviceId >> 8) & 0x7 == 0x6) ? 2 : 1); // set page size based on model and organization
			if (_pageSize == 0)
			  COSMOS_THROW(Cosmos::HwError, "SPI_FlashXilinx::readStatus unknown Xilinx device ID.","ID read from device : "+htos(_deviceId));
			_devSize = _pageSize * xilinxNumPage[(_deviceId >> 8) & 0x7]; // Memory size
			_sec0BSt = 8 * _pageSize; // Address where sector 0B starts
			_secSize = 256 * _pageSize; // Size of each sector 1-n
		}
	}
	return stat;
}

//-----------------------------------------------------------------------------
bool SPI_FlashXilinx::isAvailable(Core::HWContext &cxt)
{
	if (_deviceId == 0xffffffff) return false;
	if (_deviceId != 0) return true;

	unsigned int val(readStatus(cxt));
	if ((val != 0xffff) && (val != 0)) return true;
	return _deviceId != 0xffffffff;
}

//-----------------------------------------------------------------------------
bool SPI_FlashXilinx::isBusy(Core::HWContext &cxt, bool wflg, bool cflg, bool *errFlg)
{   // Delays taken from Atmel/STmicro,Winbond max values.
	// Wait upto 8ms for prior write to complete. 
	Cosmos::MicroSecDelay timeOut = Xilinx_PageProgTimeOut;
	if (cflg) timeOut = Xilinx_SecClearTimeOut; 
	int hardDly = ((cflg) ? Xilinx_SecClearPollDly : Xilinx_PageProgPollDly);
	bool tout = false;
	int trys = 2;
	while(trys > 0) {			// Wait for two tries after time-out.
		if (wflg) 
		  cxt.usDelay().wait();	// Wait for poll delay.
		unsigned int stat(readStatus(cxt));
		if ((stat & BUSY_STAT) != 0) return false; // Not busy.
		if (!tout) cxt.usDelay() |= hardDly; // Set polling hardDly.
		if (!wflg) return true;	// Is busy.
		if (!tout) tout = timeOut.isDone(); // Assure we get one last try on time-out.
		else --trys;
	}
	COSMOS_THROW(Cosmos::HwError, "SPI_FlashXilinx:: TimeOut detected on access.","");
}


//-----------------------------------------------------------------------------
int SPI_FlashXilinx::eRead(Core::HWContext &cxt, int addr, unsigned char dtbl[], int size)
{
	if (isBusy(cxt)) return 0;

	union {
		unsigned int  whole;
		unsigned char byte[4];
	} splitter;
	splitter.whole = addr;

	unsigned char cmd[5];
	cmd[0] = CMD_FAST;				// Fast read Select.
	_calcAddr(cmd, addr);
	cmd[4] = 0; // Dummy byte to flush the read pipeline.

	Cosmos::Mutex::Lock spiLock(_spi.getMutex());
	_spi.init(cxt, _speed);
	_spi.blockRead(cxt, cmd, 5, dtbl, size);
	_spi.disable(cxt);

	return size;
}

//-----------------------------------------------------------------------------
int SPI_FlashXilinx::_clearBlock(HWContext &cxt, int addr, bool fullSeg)
{
	if (addr+1 > _devSize)
		COSMOS_THROW(Cosmos::RuntimeError, "SPI_FlashXilinx:: Clear sector access out of range.",
					 ("Accessed "+htos(addr)+" > "+htos(_devSize)));

	union {
		unsigned int  whole;
		unsigned char byte[4];
	} splitter;
	unsigned char cmd[4];
	unsigned int clrDelay;
	if (fullSeg) {
	        if (addr == 0) { // Sector 0A, 8 pages
		        _calcAddr(cmd, addr);
			addr += _sec0BSt;
		}
		else if (addr == _sec0BSt) { // Sector 0B, remaining pages to sector 1
		        _calcAddr(cmd, addr);
			addr += _secSize - _sec0BSt;
		}
		else {
		        if ((addr % _secSize) != 0)
			  COSMOS_THROW(Cosmos::RuntimeError, "SPI_FlashXilinx:: Clear sector address err.",
				       ("Address must be sector aligned, sector size = "+htos(_secSize)+", Address = "+htos(addr)));
			_calcAddr(cmd, addr);
			addr += _secSize;
		}
		cmd[0] = CMD_SEGC; // Do a sector erase.
		clrDelay = Xilinx_SecClearTimeOut;
	}
	else {
		if ((addr % _sec0BSt) != 0)
			COSMOS_THROW(Cosmos::RuntimeError, "SPI_FlashXilinx:: Clear block address err.",
						 ("Address must be block aligned, block size="+htos(_sec0BSt)+", addr="+htos(addr)));
		cmd[0] = CMD_BLKC; // Do a  4k block erase.
		_calcAddr(cmd, addr);
		addr += _sec0BSt;
		clrDelay = Xilinx_BlkClearTimeOut;
	}

	if (isBusy(cxt)) return 0;

	Cosmos::Mutex::Lock spiLock(_spi.getMutex());
	_spi.init(cxt, _speed);
	_spi.write(cxt, cmd, 4);
	_spi.disable(cxt);

	cxt.usDelay() |= clrDelay;
	return addr;
}

int SPI_FlashXilinx::clearSector(Core::HWContext &cxt, int addr)
{
	return _clearBlock(cxt,addr,true);
}

int SPI_FlashXilinx::clear(Core::HWContext &cxt, int addr, int size)
{
	int last = addr + size; 
	while(true) {
		addr = _clearBlock(cxt, addr, (last-addr>=_secSize));
		if (addr >= last) return addr;
		isBusy(cxt,true,true);
	}
}

//-----------------------------------------------------------------------------
int SPI_FlashXilinx::eWrite(Core::HWContext &cxt, int addr, const unsigned char dtbl[], 
						 int size, bool preClear, bool byPage)
{
	bool clrDly(true); // Always start with a clearDly

	if (preClear)
		clear(cxt,addr,size);

	for(int idx(0); idx < size; ) {
		int wcnt = (_pageSize <= _devSize-addr) ? _pageSize : _devSize-addr; // Limit to pageSize per write.
		if (wcnt > (size-idx)) wcnt = size-idx; // Limit to remaining size.
		union {
			unsigned int  whole;
			unsigned char byte[4];
		} splitter;
		splitter.whole = addr;

		unsigned char cmd[4];
		cmd[0] = CMD_BWRT;				// Load data into buffer
		_calcAddr(cmd, addr);
		cmd[1] = 0; // Only byte offset in buffer
		if (!byPage) // Waiting is redundant if we are in by page mode, we have already checked
		  isBusy(cxt,true,clrDly); // Wait for busy.
		clrDly = false;

		Cosmos::Mutex::Lock spiLock(_spi.getMutex());
		_spi.init(cxt, _speed);
		_spi.blockWrite(cxt, cmd, 4, &dtbl[idx], wcnt); // Load buffer
		_calcAddr(cmd, addr);
		cmd[0] = CMD_PPRG;
		_spi.write(cxt, cmd, 4); // Write from buffer to page
		_spi.disable(cxt);
		cxt.usDelay() |= Xilinx_PageProgPollDly;
		if (byPage) return wcnt;
		addr += wcnt;			// Move write address and buffer index to next page.
		idx  += wcnt;
	}
	return size;				// Return bytes written.
}

//-----------------------------------------------------------------------------
