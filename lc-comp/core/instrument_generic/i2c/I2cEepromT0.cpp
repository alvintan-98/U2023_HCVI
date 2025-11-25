/*************************************************************************\    
* (c) Copyright 2002-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "I2cEepromT0.h" // Assure can compile standalone.
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/time/CpuTickTime.h"
#include "testerbus/instrument/InstrumentInfo.h"
#include <sstream>

using namespace LTXC;
using Core::I2C_EepromT0;

namespace {
	enum { BaseAddr = 0xA0 };

	std::string itos(int v) {
		std::stringstream sstr;
		sstr<<v;
		return sstr.str();
	}

	// This only works for eeproms (not for the PCA9501)
	int computePageSize(int sizeInBytes)
	{
		switch (sizeInBytes)
		{
		case 2048: return 16;
		case 1024: return 16;
		case  512: return  8;
		case  256: return  2;
		default  : return  2;
		}
	}

}

//-----------------------------------------------------------------------------
I2C_EepromT0::I2C_EepromT0(const Core::InstrumentInfo &iInfo, const std::string &name, 
						   Core::I2C_Bus &i2c, int chipId, int size, Core::I2C_Bus::Speed spd):
	HwEeprom(iInfo, name, size), _i2c(i2c), _devAddr((chipId*2) | BaseAddr), _speed(spd),
	_pageSize(computePageSize(size))
{
	if ((chipId < 0) || (chipId > 7)) {
		COSMOS_THROW(Cosmos::RuntimeError,
					 "I2C_EepromT0:: Illegal chipId, expected 0-7",("Id="+itos(chipId)));
	}

	if ((size > 2048) || (size < 128))
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "I2C_EepromT0:: Illegal size, expected 128-2048",("Size="+itos(size)));

	// Check size and addr combinations
	if (((size > 0x100) && ((chipId & 1) != 0)) ||
		((size > 0x200) && ((chipId & 3) != 0)) || 
		((size > 0x400) && ((chipId & 7) != 0)))
	{
		COSMOS_THROW(Cosmos::RuntimeError, "I2C_EepromT0:: Illegal combination of size and chipId", 
					 ("Size="+itos(size)+", Id="+itos(chipId)));
	}
}

I2C_EepromT0::I2C_EepromT0(const Core::InstrumentInfo &iInfo, int addr, const std::string &name, 
						   Core::I2C_Bus &i2c, int size, Core::I2C_Bus::Speed spd):
	HwEeprom(iInfo, name, size), _i2c(i2c), _devAddr(addr), _speed(spd),
	_pageSize(computePageSize(size))
{
	if (addr & 1) {
		COSMOS_THROW(Cosmos::RuntimeError,
					 "I2C_EepromT0:: Illegal addr; must be even",("addr="+itos(addr)));
	}

	if (((size > 0x100) && ((addr & 0x02) != 0)) ||
		((size > 0x200) && ((addr & 0x06) != 0)) || 
		((size > 0x400) && ((addr & 0x0E) != 0)))
	{
		COSMOS_THROW(Cosmos::RuntimeError, "I2C_EepromT0:: Illegal combination of size and addr", 
					 ("Size="+itos(size)+", Id="+itos(addr)));
	}
}

I2C_EepromT0::~I2C_EepromT0()
{
}

int I2C_EepromT0::getI2cBaseAddr() const
{
	return BaseAddr;
}
	
int I2C_EepromT0::getId() const
{
	return (_devAddr - getI2cBaseAddr()) / 2;
}

//-----------------------------------------------------------------------------
void I2C_EepromT0::_waitForAccess(Core::HWContext &hwc, bool wflg, const std::string &name)
{
	// Max time-out for I2c IdEeprom (24xx02) == 5ms / PC9501 == 10ms
	// Wait upto 12ms for prior write to complete. 
	Cosmos::MicroSecDelay timeOut = 12000;
	Cosmos::CpuTickTime startTime;
	int hardDly = ((wflg) ? 1000 : 250);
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
				if (hardDly < 250) hardDly = 250;
			}
		}
		else --trys;
	}
	Cosmos::CpuTickTime stopTime;
	std::string busErr;
	std::stringstream detail;
	detail<<(wflg?"WriteMode":"ReadMode")<<" wait delay= "<<Cosmos::SecondsValue(stopTime.time(startTime))
		  <<", num checks= "<<checks;
	if (_i2c.hasError(hwc, &busErr))
		detail<<", BusErr="<<busErr;
	COSMOS_THROW(Cosmos::HwError,
				 ("I2C_EepromT0::"+getInstrInfo().getName()+":"+getName()+" "+name+" access TimeOut"), 
				 detail.str());
}

//-----------------------------------------------------------------------------
void I2C_EepromT0::_checkForError(Core::HWContext &hwc, const std::string &name)
{
	std::string errStr;
	bool err(_i2c.hasError(hwc, &errStr));

	if (err)
		COSMOS_THROW(Cosmos::HwError, 
					 ("I2C_EepromT0::"+getInstrInfo().getName()+":"+getName()+" "+name+" access error"), errStr);
}

//-----------------------------------------------------------------------------
bool I2C_EepromT0::isAvailable(Core::HWContext &hwc) const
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
int I2C_EepromT0::eRead(Core::HWContext &hwc, int addr, unsigned char dtbl[], int size)
{
	Cosmos::Mutex::Lock portLock(_i2c.getMutex()); // Get access to port.
	_i2c.init(hwc,_speed);		// Select port and set scan speed.

	_waitForAccess(hwc, false, "pre-read"); // Wait till ready, exception if not.
	_checkForError(hwc,"pre-read");

	int total = 0, remaining = size;
	while (remaining > 0) {
		int bSel = (addr & 0x700); //Address block select.
		if (bSel!=0) bSel >>= 7;
		unsigned char wcmd[2];
		wcmd[0] = _devAddr | bSel;
		wcmd[1] = (addr & 0xff);

		unsigned char rcmd(wcmd[0] | 1); // Or in Rd for read switch-over.
		// Limit read size to data on 1 page (256bytes).
		int rcnt = 256 - (addr & 0xff);
		if (rcnt > remaining) rcnt = remaining;
		_i2c.blockRead(hwc, wcmd, 2, &rcmd, 1, &dtbl[total], rcnt);
		_checkForError(hwc,"Read");
		remaining -= rcnt;
		total     += rcnt;
		addr      += rcnt;
	}
	_i2c.disable(hwc);			// Done, disable access.
	return size;
}

//-----------------------------------------------------------------------------
int I2C_EepromT0::eWrite(Core::HWContext &hwc, int addr, const unsigned char dtbl[], 
						 int size, bool, bool byPage)
{
	Cosmos::Mutex::Lock portLock(_i2c.getMutex()); // Get access to port.
	_i2c.init(hwc,_speed);		// Select port and set scan speed.

	_waitForAccess(hwc, false, "pre-write"); // Wait till ready, exception if not.

	int total = 0, remaining = size;
	while (remaining > 0) {
		int bSel = (addr & 0x700); //Address block select.
		if (bSel!=0) bSel >>= 7;
		unsigned char wcmd[2];
		wcmd[0] = _devAddr | bSel;
		wcmd[1] = (addr & 0xff);

		int wcnt = _pageSize - (addr & (_pageSize-1)); // Limit to pageSize/Alignment per write.
		if (wcnt > remaining) wcnt = remaining;
		_i2c.blockWrite(hwc, wcmd, 2, &dtbl[total], wcnt);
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
