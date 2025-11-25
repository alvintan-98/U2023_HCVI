/*************************************************************************\
* (c) Copyright 2002-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
#include "I2cPca9501.h" // Assure can compile standalone.
#include "cosmos/cosmlib/numeric/EngValue.h"
#include "cosmos/cosmlib/time/CpuTickTime.h"
#include "testerbus/instrument/InstrumentInfo.h"
#include <sstream>

using namespace LTXC;
using Core::I2C_Pca9501;

namespace {
	enum { EepBase = 0x80 };

	std::string itos(int v) {
		std::stringstream sstr;
		sstr<<v;
		return sstr.str();
	}

}

//-----------------------------------------------------------------------------
I2C_Pca9501::I2C_Pca9501(const Core::InstrumentInfo &iInfo, const std::string &name, 
						   Core::I2C_Bus &i2c, int chipId, Core::I2C_Bus::Speed spd):
	HwEeprom(iInfo, name, /*size*/256),
	_i2c(i2c),
	_devAddr((chipId*2)),
	_speed(spd),
	_pageSize(16)
{
	if ((chipId < 0) || (chipId > 63)) {
		COSMOS_THROW(Cosmos::RuntimeError,
					 "I2C_Pca9501:: Illegal chipId, expected 0-63",("Id="+itos(chipId)));
	}

}

//-----------------------------------------------------------------------------
void I2C_Pca9501::_waitForAccess(Core::HWContext &hwc, bool wflg, const std::string &name)
{
	// The caller already owns the Mutex::Lock
	// Max time-out for PCA9501 == 10ms
	// Wait upto 12ms for prior write to complete. 
	Cosmos::MicroSecDelay timeOut = 12000;
	Cosmos::CpuTickTime startTime;
	int hardDly = ((wflg) ? 1000 : 250);
	bool tout = false;
	unsigned char cmd(_devAddr | EepBase);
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
	std::stringstream detail;
	detail<<(wflg?"WriteMode":"ReadMode")<<" wait delay= "<<Cosmos::SecondsValue(stopTime.time(startTime))
		  <<", num checks= "<<checks;
	COSMOS_THROW(Cosmos::HwError,
				 ("I2C_Pca9501::"+getInstrInfo().getName()+":"+getName()+" "+name+" access TimeOut"), 
				 detail.str());
}

//-----------------------------------------------------------------------------
void I2C_Pca9501::_checkForError(Core::HWContext &hwc, const std::string &name)
{
	std::string errStr;
	bool err(_i2c.hasError(hwc, &errStr));

	if (err)
		COSMOS_THROW(Cosmos::HwError, 
					 ("I2C_Pca9501::"+getInstrInfo().getName()+":"+getName()+" "+name+" access error"), errStr);
}

//-----------------------------------------------------------------------------
bool I2C_Pca9501::isAvailable(Core::HWContext &hwc) const
{
	unsigned char cmd(_devAddr | EepBase);
	Cosmos::Mutex::Lock portLock(_i2c.getMutex()); // Get access to port.
	_i2c.init(hwc,_speed);		// Select port and set scan speed.
	// Trigger busy poll on port by doing a device select.
	bool avail(_i2c.write(hwc, &cmd, 1, true, true) || // Try 2 times.
			   _i2c.write(hwc, &cmd, 1, true, true));
	_i2c.disable(hwc);			// Done, disable access.
	return avail;
}

//-----------------------------------------------------------------------------
int I2C_Pca9501::eRead(Core::HWContext &hwc, int addr, unsigned char dtbl[], int size)
{
	Cosmos::Mutex::Lock portLock(_i2c.getMutex()); // Get access to port.
	_i2c.init(hwc,_speed);		// Select port and set scan speed.

	_waitForAccess(hwc, false, "pre-read"); // Wait till ready, exception if not.
	_checkForError(hwc,"pre-read");

	unsigned char wcmd[2];
	wcmd[0] = _devAddr | EepBase;
	wcmd[1] = addr;

	unsigned char rcmd[1];
	rcmd[0] = _devAddr | EepBase | 0x01; // 0x01 = read control
	_i2c.blockRead(hwc, wcmd, 2, rcmd, 1, dtbl, size);
	_checkForError(hwc,"Read");
	_i2c.disable(hwc);			// Done, disable access.
	return size;
}

//-----------------------------------------------------------------------------
int I2C_Pca9501::eWrite(Core::HWContext &hwc, int addr, const unsigned char dtbl[], 
						 int size, bool /*preClear*/, bool byPage)
{
	Cosmos::Mutex::Lock portLock(_i2c.getMutex()); // Get access to port.
	_i2c.init(hwc,_speed);		// Select port and set scan speed.

	_waitForAccess(hwc, false, "pre-write"); // Wait till ready, exception if not.

	int total = 0, remaining = size;
	while (remaining > 0) {
		unsigned char wcmd[2];
		wcmd[0] = _devAddr | EepBase;
		wcmd[1] = addr;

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
void I2C_Pca9501::readPort(Core::HWContext &hwc, unsigned char &data)
{
	Cosmos::Mutex::Lock portLock(_i2c.getMutex()); // Get access to port.
	_i2c.init(hwc,_speed);		// Select port and set scan speed.

	_waitForAccess(hwc, false, "readPort"); // Wait till ready, exception if not.
	_checkForError(hwc,"readPort");

	unsigned char rcmd[1];
	rcmd[0] = (_devAddr | 0x01);

	_i2c.write(hwc, rcmd, 1, /*issueStartBefore*/  true, /*issueStopAfter*/ false);
	_i2c.read (hwc, &data, 1, /*issueStartBefore*/ false, /*issueStopAfter*/ true );
	_checkForError(hwc,"Read");

	_i2c.disable(hwc);			// Done, disable access.
}

//-----------------------------------------------------------------------------
void I2C_Pca9501::writePort(Core::HWContext &hwc, const unsigned char data)
{
	Cosmos::Mutex::Lock portLock(_i2c.getMutex()); // Get access to port.
	_i2c.init(hwc,_speed);		// Select port and set scan speed.

	_waitForAccess(hwc, false, "pre-writePort"); // Wait till ready, exception if not.

	unsigned char wcmd[2];
	wcmd[0] = _devAddr;
	wcmd[1] = data;

	_i2c.write(hwc, wcmd, 2, /*issueStartBefore*/  true, /*issueStopAfter*/ true);
	_checkForError(hwc,"writePort");

	_i2c.disable(hwc);			// Done, disable access.
}

//-----------------------------------------------------------------------------
