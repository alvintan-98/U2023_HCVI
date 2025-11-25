/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "I2cEepromT1.h" // Assure can compile standalone.
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/time/CpuTickTime.h"
#include "testerbus/instrument/InstrumentInfo.h"
#include <sstream>

using namespace LTXC;
using Core::I2C_EepromT1;

namespace {
	enum { BaseAddr = 0xA0 };

	std::string itos(int v) {
		std::stringstream sstr;
		sstr<<v;
		return sstr.str();
	}
}

//-----------------------------------------------------------------------------
I2C_EepromT1::I2C_EepromT1(const Core::InstrumentInfo &iInfo, const std::string &name, 
						   Core::I2C_Bus &i2c, int chipId, int size,
						   int pageSize,
						   Core::I2C_Bus::Speed spd):
	HwEeprom(iInfo, name, size), _i2c(i2c), _devAddr((chipId*2) | BaseAddr), _speed(spd),
	_pageSize(pageSize)
{
	if ((chipId < 0) || (chipId > 7)) {
		COSMOS_THROW(Cosmos::RuntimeError,
					 "I2C_EepromT1:: Illegal chipId, expected 0-7",("Id="+itos(chipId)));
	}

	if ((size > 262016) || (size < 2048))
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "I2C_EepromT1:: Illegal size, expected 2048-262016",("Size="+itos(size)));

	if ((pageSize > 256) || (pageSize < 16))
		COSMOS_THROW(Cosmos::RuntimeError,
					 "I2C_EepromT1:: Illegal page size",("Size="+itos(pageSize)));

	// Check size and addr combinations
	if (((size > 0x10000) && ((chipId & 1) != 0)) ||
		((size > 0x20000) && ((chipId & 3) != 0)))
	{
		COSMOS_THROW(Cosmos::RuntimeError, "I2C_EepromT1:: Illegal combination of size and chipId", 
					 ("Size="+itos(size)+", Id="+itos(chipId)));
	}
}

I2C_EepromT1::I2C_EepromT1(const Core::InstrumentInfo &iInfo, int addr, const std::string &name, 
						   Core::I2C_Bus &i2c, int size,
						   int pageSize,
						   Core::I2C_Bus::Speed spd):
	HwEeprom(iInfo, name, size), _i2c(i2c), _devAddr(addr), _speed(spd),
	_pageSize(pageSize)
{
	if ((addr & 1) || (addr < 0xA0) || (addr > 0xAE)) {
		COSMOS_THROW(Cosmos::RuntimeError,
					 "I2C_EepromT1:: Illegal addr, expected 160,162..174",("addr="+itos(addr)));
	}

	if (((size > 0x10000) && ((addr & 0x02) != 0)) ||
		((size > 0x20000) && ((addr & 0x06) != 0)) || 
		((size > 0x40000) && ((addr & 0x0E) != 0)))
	{
		COSMOS_THROW(Cosmos::RuntimeError, "I2C_EepromT1:: Illegal combination of size and addr", 
					 ("Size="+itos(size)+", Id="+itos(addr)));
	}
}

I2C_EepromT1::~I2C_EepromT1()
{
}

int I2C_EepromT1::getI2cBaseAddr() const
{
	return BaseAddr;
}
	
int I2C_EepromT1::getId() const
{
	return (_devAddr - getI2cBaseAddr()) / 2;
}

//-----------------------------------------------------------------------------
void I2C_EepromT1::_waitForAccess(Core::HWContext &hwc, bool wflg, const std::string &name)
{
	// Max time-out for I2c IdEeprom (24xx32) == 5ms.
	// Wait upto 8ms for prior write to complete. 
	Cosmos::MicroSecDelay timeOut = 8000;
	Cosmos::CpuTickTime startTime;
	int hardDly = ((wflg) ? 1000 : 100);
	bool tout = false;
	unsigned char cmd(_devAddr);
	int trys = 2, checks(0);
	while(trys > 0) {			// Wait for two tries after time-out.
		// Trigger busy poll on port by doing a device select.
		if (_i2c.write(hwc, &cmd, 1, true, true)) return;
		checks++;
		if (!tout) {
			tout = timeOut.isDone(); // Assure we get one last try on time-out.
			if (!tout) {
				Cosmos::MicroSecDelay::wait(hardDly); // Do a hard wait between polls.
				hardDly /= 2;
				if (hardDly < 100) hardDly = 100;
			}
		}
		else --trys;
	}
	Cosmos::CpuTickTime stopTime;
	std::stringstream detail;
	detail<<(wflg?"WriteMode":"ReadMode")<<" wait delay= "<<Cosmos::SecondsValue(stopTime.time(startTime))
		  <<", num checks= "<<checks;
	COSMOS_THROW(Cosmos::HwError,
				 ("I2C_EepromT1::"+getInstrInfo().getName()+":"+getName()+" "+name+" access TimeOut"), 
				 detail.str());
}

//-----------------------------------------------------------------------------
void I2C_EepromT1::_checkForError(Core::HWContext &hwc, const std::string &name)
{
	std::string errStr;
	bool err(_i2c.hasError(hwc, &errStr));

	if (err)
		COSMOS_THROW(Cosmos::HwError, 
					 ("I2C_EepromT1::"+getInstrInfo().getName()+":"+getName()+" "+name+" access error"), errStr);
}

//-----------------------------------------------------------------------------
bool I2C_EepromT1::isAvailable(Core::HWContext &hwc) const
{
	unsigned char cmd(_devAddr);
	Cosmos::Mutex::Lock portLock(_i2c.getMutex()); // Get access to port.
	_i2c.init(hwc,_speed);		// Select port and set scan speed.
	// Trigger busy poll on port by doing a device select.
	bool avail(_i2c.write(hwc, &cmd, 1, true, true) || // Try 2 times.
			   _i2c.write(hwc, &cmd, 1, true, true));
	_i2c.disable(hwc);			// Done, disable access.
	return avail;
}

//-----------------------------------------------------------------------------
int I2C_EepromT1::eRead(Core::HWContext &hwc, int addr, unsigned char dtbl[], int size)
{
	Cosmos::Mutex::Lock portLock(_i2c.getMutex()); // Get access to port.
	_i2c.init(hwc,_speed);		// Select port and set scan speed.

	_waitForAccess(hwc, false, "pre-read"); // Wait till ready, exception if not.
	_checkForError(hwc,"pre-read");

	int total = 0, remaining = size;
	while (remaining > 0) {
		int bSel = (addr & 0x30000); //Address block select.
		if (bSel!=0) bSel >>= ((getSize() > 131072) ? 14 : 13);
		unsigned char wcmd[3];
		wcmd[0] = _devAddr | bSel;
		wcmd[1] = (addr & 0xff00) >> 8; //Address high byte
		wcmd[2] = (addr & 0xff);		//Address low byte
		unsigned char rcmd(wcmd[0] | 1); 	// Or in Rd for read switch-over.
		// Limit read size to data on 1 page (64kbytes).
		int rcnt = 65536 - (addr & 0xffff);
		if (rcnt > remaining) rcnt = remaining;
		_i2c.blockRead(hwc, wcmd, 3, &rcmd, 1, &dtbl[total], rcnt);
		_checkForError(hwc,"Read");
		remaining -= rcnt;
		total     += rcnt;
		addr      += rcnt;
	}
	_i2c.disable(hwc);			// Done, disable access.
	return size;
}

//-----------------------------------------------------------------------------
int I2C_EepromT1::eWrite(Core::HWContext &hwc, int addr, const unsigned char dtbl[], 
						 int size, bool, bool byPage)
{
	Cosmos::Mutex::Lock portLock(_i2c.getMutex()); // Get access to port.
	_i2c.init(hwc,_speed);		// Select port and set scan speed.

	_waitForAccess(hwc, false, "pre-write"); // Wait till ready, exception if not.

	int total = 0, remaining = size;
	while (remaining > 0) {
		int bSel = (addr & 0x30000); //Address block select.
		if (bSel!=0) bSel >>= ((getSize() > 131072) ? 14 : 13);
		unsigned char wcmd[3];
		wcmd[0] = _devAddr | bSel;
		wcmd[1] = (addr & 0xff00) >> 8; //Address high byte
		wcmd[2] = (addr & 0xff);		//Address low byte
		int wcnt = _pageSize - (addr & (_pageSize-1)); // Limit to pageSize/Alignment per write.
		if (wcnt > remaining) wcnt = remaining;
		_i2c.blockWrite(hwc, wcmd, 3, &dtbl[total], wcnt);
		if (byPage) {
			_checkForError(hwc,"Write");
			_i2c.disable(hwc);
			return wcnt;
		}
		_waitForAccess(hwc, true, "Write"); // Wait till ready, exception if not.
		_checkForError(hwc,"Write");
		remaining -= wcnt;
		total     += wcnt;
		addr      += wcnt;
	}
	_i2c.disable(hwc);			// Done, disable access.
	return size;
}

//-----------------------------------------------------------------------------
