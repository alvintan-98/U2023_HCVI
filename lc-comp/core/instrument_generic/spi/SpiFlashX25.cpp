/*************************************************************************\
* (c) Copyright 2019      Cohu Inc,         unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.      All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Cohu.          All Rights Reserved.                                *
\*************************************************************************/
#include "SpiFlashX25.h" // Assure can compile standalone.
#include "cosmlib/string_util/EnvAccess.h"
#include "testerbus/hwaccess/HWContext.h"
#include <iomanip>

using namespace LTXC;
using Core::SPI_FlashX25;

namespace {
	std::string htos(int v) {
		std::stringstream sstr;
		sstr<<"0x"<<std::hex<<v<<std::dec;
		return sstr.str();
	}

	unsigned char CMD_RDSR  = 0x05; // Read status, result = next byte.
	unsigned char CMD_RDID  = 0x9f; // Read ID,     result = next 4 bytes.
	unsigned char CMD_READ  = 0x03; // Slow Read<address>, 30MHz max.
	unsigned char CMD_READ4 = 0x13; // 4-byte address Slow Read<address>, 30MHz max.
	unsigned char CMD_FAST  = 0x0B; // Fast Read<address>+dummyByte, 66MHz max.
	unsigned char CMD_FAST4 = 0x0C; // 4-byte address Fast Read<address>+dummyByte, 66MHz max.

	unsigned char CMD_WREN  = 0x06; // WriteEnable, 1 byte cmd only
	//unsigned char CMD_BLKC = 0x20; // Block Clear   ( 4k)<address>. Only supported on some devices.
	unsigned char CMD_SEGC  = 0xD8; // Segment Clear (64k)<address>.
	unsigned char CMD_SEGC4 = 0xDC; // 4-byte address Segment Clear (64k)<address>.
	unsigned char CMD_PPRG  = 0x02; // PageProgram<address>, next n bytes (page size = 256)
	unsigned char CMD_PPRG4 = 0x12; // 4-byte address PageProgram<address>, next n bytes (page size = 256)

	unsigned char CMD_OTPR = 0x4B; // OneTimeProgram area read.
	unsigned char CMD_OTPW = 0x42; // OneTimeProgram area write.

	unsigned int BUSY_STAT = 0x0100; // 2 byte status busy indication.

    bool hasOtpSpace(unsigned int id) {
        id &= 0xffff; // Mask to first 2 bytes.
        if (id == 0x7120) return true; // Micron M25P family.
        id &= 0xfeff; // Ignore bit 8, voltage select on 25Q family.
        if (id == 0xBA20) return true; // Micron N25Q family,  3V or 1.8V
        return false;
    }

    // Common routine to fill the first 4 or 5 bytes of the command buffer with either 3 byte are 4 byte address command
    // for read, write, erase, and page program operations.
    // EEPROM's greater than 128Mb use 4 byte addressing and a different command code.
    // The caller specifies the device address for the operation, the buffer to fill (which must be big enough to accomodate
    // the fourth address byte), the command codes for both 3 and 4 byte addressing, and the flag that specifies the addressing mode
    int doAddrCmd(int addr, unsigned char *cmd, unsigned char cmd3, unsigned char cmd4) {
	union {
		unsigned int  whole;
		unsigned char byte[4];
	} splitter; // Used to split the individual address bytes since they are sent in reverse order
	splitter.whole = addr;
	int i(1),j(2); // Address always starts right after the command
	if (addr >= 0x1000000) {
	  cmd[0] = cmd4;				// Command, 4 byte address.
	  j = 3; // 4 address bytes
	}
	else
	  cmd[0] = cmd3;                                // Command, 3 byte address
	for (;j>=0;j--)
	  cmd[i++] = splitter.byte[j];
	return i; // Return leftover index into command buffer
    }

}

//-----------------------------------------------------------------------------
SPI_FlashX25::SPI_FlashX25(const Core::InstrumentInfo &iInfo, const std::string &name, 
						   Core::SPI_Bus &spi, int size, int pageSize, int spd)
  : SpiFlash(iInfo,name,spi,size), _speed(spd), _pageSize(pageSize), _deviceId(0)
{
	if ((size < 0x10000) || (size > 0x10000000))
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "SPI_FlashX25:: Illegal size",("Size="+htos(size)));

	if ((pageSize > 1024) || ((pageSize & 0x3f) != 0))
		COSMOS_THROW(Cosmos::RuntimeError,
					 "SPI_FlashX25:: Illegal page size",("Size="+htos(pageSize)));
}

SPI_FlashX25::~SPI_FlashX25()
{
}

double SPI_FlashX25::getDelayTime(enum DelayCode dc) const
{
	switch(dc) {
	case SectorClrTimeOut: return +X25_SegClearTimeOut * 1e-6; // Timeout    = 3sec + 10%
	case SectorClrPollDly: return +X25_SegClearPollDly * 1e-6; // Poll delay = 10ms
	case PageProgTimeOut:  return +X25_PageProgTimeOut * 1e-6; // Timeout    = 15ms + 10%
	case PageProgPollDly:  return +X25_PageProgPollDly * 1e-6; // Poll delay = 1ms
	default: return 0;
	}
}

void SPI_FlashX25::expandSize(int newSize, int newPageSize)
{
	if (newSize < getSize())
		COSMOS_THROW(Cosmos::RuntimeError,
					 "SPI_FlashX25:: Illegal size reduction.",
					 ("New Size="+htos(newSize)+", current Size="+htos(getSize())+
					  " "+getInstrInfo().getName()));
	resize(newSize);
	if (newPageSize > 0) _pageSize = newPageSize;
}

//-----------------------------------------------------------------------------
unsigned int SPI_FlashX25::readStatus(Core::HWContext &hwc)
{
	Cosmos::Mutex::Lock spiLock(_spi.getMutex());
	_spi.init(hwc, _speed);
								// Read 2 bytes of status for generic support.
	unsigned short stat(0);     //  1 byte status eeproms repeat status byte.
	_spi.blockRead(hwc, &CMD_RDSR, 1, (unsigned char*)&stat, 2);
	
	if ((stat == 0xffff) && (_deviceId == 0))
		_deviceId = 0xffffffff; // Set to not available mode.

								// Read id if not busy and not previously set.
	else if ((_deviceId == 0) && ((stat & BUSY_STAT) == 0)) {
		_spi.blockRead(hwc, &CMD_RDID, 1, (unsigned char*)&_deviceId, 4);
		if (_deviceId == 0)
			_deviceId = 0xffffffff; // Set to not available mode.
		else { 					// Read UID if one exists.
			unsigned char cmd[6], ubuf[64];
			memset (cmd, 0,sizeof(cmd));
			memset (ubuf,0,sizeof(ubuf));
			unsigned int rsize(sizeof(ubuf));
			//			if (((_deviceId & 0xff000000) == 0x20000000) && ((_deviceId & 0x000000ff) != 0)) {
			//if (rsize > (_deviceId & 0x000000ff)) rsize = _deviceId & 0x000000ff;
			if ((_deviceId & 0x000000ff) == 0x00000020) { // Micron MT25Q
			  int newSize(0x800000); // Get its size from device ID, start at 64Mb
			  switch (_deviceId >> 16) {
			  case 0x18:             // 128Mb
			    newSize <<= 1;
			    break;
			  case 0x19:             // 256Mb
			    newSize <<= 2;
			    break;
			  case 0x20:             // 512Mb
			    newSize <<= 3;
			    break;
			  case 0x21:             // 1Gb
			    newSize <<= 4;
			    break;
			  case 0x22:             // 2Gb
			    newSize <<= 5;
			    break;
			  }
			  if (newSize > getSize()) // Can't go smaller
			    resize(newSize);
			  if ((_deviceId & 0xff000000) != 0) {
			    if (rsize > ((_deviceId >> 24) & 0xff)) rsize = ((_deviceId >> 24) & 0xff);
			    cmd[0] = 0x9f; // Read id and the attached UID on Numonyx flash.
			    _spi.blockRead(hwc, cmd, 5, ubuf, rsize);
			  }
			}
			//			else if ((_deviceId & 0xff000000) == 0x1f000000) {
			else if ((_deviceId & 0x000000ff) == 0x0000001f) {
				if (rsize > 64) rsize = 64;
				cmd[0] = 0x77;			// Read ATmel OTP area for UID
				cmd[3] =   64;			// UID starts at OTP[64]
				_spi.blockRead(hwc, cmd, 6, ubuf, rsize);
			}
			else rsize = 0;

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
            unsigned short nvCfg(0), vCfg1(0), vCfg2(0);
            if ((_deviceId & 0xfeff) == 0xba20) {  // N25Q device = set for 8 dummy read bits (1 byte).
				cmd[0] = 0xB5;			// Read NonVolatite config.
				_spi.blockRead(hwc, cmd, 1, (unsigned char *)&nvCfg, 2);
				cmd[0] = 0x85;			// Read Volatite config.
				_spi.blockRead(hwc, cmd, 1, (unsigned char *)&vCfg1, 2);
                if ((vCfg1 & 0xfb) != 0x8b) { // Not 8, Set for 8 dummy bits.
                    _spi.write(hwc, &CMD_WREN, 1); // Write Enable, with full CS toggle.
                    _spi.hasError(hwc);  // Status read for delay.
                    cmd[0] = 0x81;       // Write Volatite config reg.
                    cmd[1] = 0x8F;       // Set to 8bit dummy data, XIP disabled(default), no read-wrap(default).
                    _spi.write(hwc, cmd, 2); // Write Enable, with full CS toggle.
                    _spi.hasError(hwc);  // Status read for delay.
                    cmd[0] = 0x85;		 // Re-read Volatite config.
                    _spi.blockRead(hwc, cmd, 1, (unsigned char *)&vCfg2, 2);
                }
            }
            static bool doPrint(Cosmos::EnvAccess::getInt("CPI_OTP_EXTENDSIZE",-1)>=0);
            if (doPrint || ((vCfg2 != 0) && ((vCfg2 & 0xf0) != 0x80))) {
                hwc.getCOut()<<"  SPIFlash:"<<getName()<<" DevId="<<std::hex<<_deviceId<<std::dec<<" UID:"<<_uid;
                if (nvCfg != 0) hwc.getCOut()<<" NVCfg:"<<std::hex<<nvCfg<<" VCfg:"<<vCfg1;
                if (vCfg2 != 0) hwc.getCOut()<<" updated VCfg:"<<vCfg2;
                hwc.getCOut()<<std::endl;
            }
		}
	}
	_spi.disable(hwc);
	return stat;
}

//-----------------------------------------------------------------------------
bool SPI_FlashX25::isAvailable(Core::HWContext &hwc)
{
	if (_deviceId == 0xffffffff) return false;
	if (_deviceId != 0) return true;

	unsigned int val(readStatus(hwc));
	if ((val != 0xffff) && (val != 0)) return true;
	return _deviceId != 0xffffffff;
}

//-----------------------------------------------------------------------------
bool SPI_FlashX25::isBusy(Core::HWContext &hwc, bool wflg, bool cflg, bool *errFlg)
{   // Delays taken from Atmel/STmicro,Winbond max values.
	// Wait upto 8ms for prior write to complete. 
	Cosmos::MicroSecDelay timeOut = (unsigned int)(getDelayTime(PageProgTimeOut)/1e-6);
	if (cflg) timeOut = (unsigned int)(getDelayTime(SectorClrTimeOut)/1e-6);
	int hardDly((unsigned int)(getDelayTime(cflg ? SectorClrPollDly : PageProgPollDly)/1e-6));
	bool tout = false;
	int trys = 2;
	while(trys > 0) {			// Wait for two tries after time-out.
		if (wflg) 
		  hwc.usDelay().wait();	// Wait for poll delay.
		unsigned int stat(readStatus(hwc));
		if (errFlg) // Atmel flash has program error indication
			*errFlg = (((_deviceId & 0xff000000) == 0x1f000000) &&
					   ((stat & 0x2000) != 0));
		if ((stat & BUSY_STAT) == 0) return false; // Not busy.
		if (!tout) hwc.usDelay() |= hardDly; // Set polling hardDly.
		if (!wflg) return true;	// Is busy.
		if (!tout) tout = timeOut.isDone(); // Assure we get one last try on time-out.
		else --trys;
	}
	COSMOS_THROW(Cosmos::HwError, "SPI_FlashX25:: TimeOut detected on access.","");
}

//-----------------------------------------------------------------------------
int SPI_FlashX25::eRead(Core::HWContext &hwc, int addr, unsigned char dtbl[], int size)
{
	unsigned char cmd[6];
	int idx = doAddrCmd(addr, cmd, CMD_FAST, CMD_FAST4);
	cmd[idx++] = 0; // Dummy byte to flush the read pipeline.

	isBusy(hwc,true);			// Wait for prior write busy if needed.

	Cosmos::Mutex::Lock spiLock(_spi.getMutex());
	_spi.init(hwc, _speed);
	_spi.blockRead(hwc, cmd, idx, dtbl, size);
	_spi.disable(hwc);

	return size;
}

//-----------------------------------------------------------------------------
int SPI_FlashX25::_clearBlock(HWContext &hwc, int addr, bool)
{
	if (addr > getSize())
		COSMOS_THROW(Cosmos::RuntimeError, "SPI_FlashX25:: Clear sector access out of range.",
					 ("Accessed "+htos(addr)+" > "+htos(getSize())));

	unsigned char cmd[5];

	// 64Ksector erase is only erase sequence supported commonly across flash devices.
	if ((addr & 0xffff) != 0)
		COSMOS_THROW(Cosmos::RuntimeError, "SPI_FlashX25:: Clear sector address err.",
					 ("Address must be sector aligned, addr="+htos(addr)));
	int idx = doAddrCmd(addr, cmd, CMD_SEGC, CMD_SEGC4);
	addr += 0x10000;
	unsigned int bstat = readStatus(hwc);
	if (bstat & BUSY_STAT)
	  //	if (isBusy(hwc))
	  return 0;

	Cosmos::Mutex::Lock spiLock(_spi.getMutex());
	_spi.init(hwc, _speed);
	_spi.write(hwc, &CMD_WREN, 1); // Write Enable, with full CS toggle.
	_spi.hasError(hwc);  // Status read for delay.
	_spi.write(hwc, cmd, idx);
	_spi.hasError(hwc);  // Status read for delay.
	_spi.disable(hwc);

	hwc.usDelay() |= (unsigned int)(getDelayTime(SectorClrPollDly)/1e-6);

	return addr;
}

int SPI_FlashX25::clearSector(Core::HWContext &hwc, int addr)
{
	return _clearBlock(hwc,addr,true);
}

int SPI_FlashX25::clear(Core::HWContext &hwc, int addr, int size)
{
	int last = addr + size; 
	while(true) {
		addr = _clearBlock(hwc, addr, (last-addr>0x3fff));
		if (addr >= last) return addr;
		isBusy(hwc,true,true);
	}
}

//-----------------------------------------------------------------------------
int SPI_FlashX25::eWrite(Core::HWContext &hwc, int addr, const unsigned char dtbl[], 
						 int size, bool preClear, bool byPage)
{
	bool clrDly(true); // Always start with a clearDly

	if (preClear)
		clear(hwc,addr,size);

	for(int idx(0); idx < size; ) {
		int wcnt = _pageSize - (addr & (_pageSize-1)); // Limit to pageSize per write.
		if (wcnt > (size-idx)) wcnt = size-idx; // Limit to remaining size.

		unsigned char cmd[5];
		int cmdIdx = doAddrCmd(addr, cmd, CMD_PPRG, CMD_PPRG4);

		if (!byPage) // Waiting is redundant if we are in by page mode, we have already checked
		  isBusy(hwc,true,clrDly); // Wait for busy.
		clrDly = false;

		Cosmos::Mutex::Lock spiLock(_spi.getMutex());
		_spi.init(hwc, _speed);
		_spi.write(hwc, &CMD_WREN, 1); // Write Enable, with full CS toggle.
		_spi.hasError(hwc);  // Status read for delay.
		_spi.blockWrite(hwc, cmd, cmdIdx, &dtbl[idx], wcnt);
		_spi.hasError(hwc);  // Status read for delay.
		_spi.disable(hwc);
		hwc.usDelay() |= (unsigned int)(getDelayTime(PageProgPollDly)/1e-6);

		if (byPage) return wcnt;
		addr += wcnt;			// Move write address and buffer index to next page.
		idx  += wcnt;
	}
	return size;				// Return bytes written.
}

//-----------------------------------------------------------------------------
bool SPI_FlashX25::readOTP (Core::HWContext &hwc, int addr, unsigned char data[], int size)
{
    if (!_deviceId) readStatus(hwc);
    if (!hasOtpSpace(_deviceId)) return false;
	union {
		unsigned int  whole;
		unsigned char byte[4];
	} splitter;
	splitter.whole = addr;

	unsigned char cmd[5];
	cmd[0] = CMD_OTPR;				// OTP Read
	cmd[1] = splitter.byte[2];
	cmd[2] = splitter.byte[1];
	cmd[3] = splitter.byte[0];
	cmd[4] = 0; // Dummy byte to flush the read pipeline.

	isBusy(hwc,true);			// Wait for prior write busy if needed.

	Cosmos::Mutex::Lock spiLock(_spi.getMutex());
	_spi.init(hwc, _speed);
	_spi.blockRead(hwc, cmd, 5, data, size);
	_spi.disable(hwc);

	return true;
}

bool SPI_FlashX25::writeOTP(Core::HWContext &hwc, int addr, const unsigned char data[], int size)
{
    if (!_deviceId) readStatus(hwc);
    if (!hasOtpSpace(_deviceId)) return false;

    union {
        unsigned int  whole;
        unsigned char byte[4];
    } splitter;
    splitter.whole = addr;

    unsigned char cmd[4];
    cmd[0] = CMD_OTPW;				// OTPWrite.
    cmd[1] = splitter.byte[2];
    cmd[2] = splitter.byte[1];
    cmd[3] = splitter.byte[0];

    isBusy(hwc,true); // Wait for prior busy.

    Cosmos::Mutex::Lock spiLock(_spi.getMutex());
    _spi.init(hwc, _speed);
    _spi.write(hwc, &CMD_WREN, 1); // Write Enable, with full CS toggle.
    _spi.hasError(hwc);  // Status read for delay.
    _spi.blockWrite(hwc, cmd, 4, &data[0], size);
    _spi.hasError(hwc);  // Status read for delay.
    _spi.disable(hwc);
    hwc.usDelay() |= (unsigned int)(getDelayTime(PageProgPollDly)/1e-6);

    return true;
}

//-----------------------------------------------------------------------------
