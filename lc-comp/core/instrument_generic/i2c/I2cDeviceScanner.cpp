/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "I2cDeviceScanner.h" // Assure can build standalone

using namespace LTXC;
using Core::I2C_DeviceScanner;

//-----------------------------------------------------------------------------
I2C_DeviceScanner::I2C_DeviceScanner(Core::I2C_Bus &i2c, Core::I2C_Bus::Speed spd):
	_i2c(i2c), _speed(spd)
{
}

I2C_DeviceScanner::~I2C_DeviceScanner()
{
}

//-----------------------------------------------------------------------------
int I2C_DeviceScanner::_deviceDetect(Core::HWContext &hwc, int devId, int maxDly)
{
	Cosmos::MicroSecDelay timeOut = maxDly;
	bool tout = false;
	// Scan using write protocol to maintain bus direction, eliminating possible collisions.
	unsigned char cmd(devId);
	int trys = 2;
	while(trys > 0) {			// Wait for two tries after time-out.
		if (_i2c.hasError(hwc)) _i2c.init(hwc,_speed);
		if (_i2c.hasError(hwc)) return 0;
		// Trigger handshake. If address-cycle acknowledges, we have a device.
		if (_i2c.write(hwc, &cmd, 1, true, true)) return 1;
		if (_i2c.hasCollision(hwc)) {
			_i2c.init(hwc,_speed); // Clear error condition for retry.
			if (_i2c.write(hwc, &cmd, 1, true, true)) return 3;
			if (_i2c.hasError(hwc)) _i2c.init(hwc,_speed);
			if (_i2c.write(hwc, &cmd, 1, true, true)) return 3;
			if (_i2c.hasError(hwc)) _i2c.init(hwc,_speed);
			if (_i2c.write(hwc, &cmd, 1, true, true)) return 3;
		}
		if (!tout) {
			tout = timeOut.isDone(); // Assure we get one last try on time-out.
			if (!tout) Cosmos::MicroSecDelay::wait(250); // Do a hard wait between polls.
		}
		else --trys;
	}
	if (_i2c.hasCollision(hwc)) return 2;
	return 0;
}

//-----------------------------------------------------------------------------
bool I2C_DeviceScanner::scan(Core::HWContext &hwc, const Cosmos::BitMask &scanIds, 
							 Cosmos::BitMask &availIds, Cosmos::BitMask *collIds)
{
	Cosmos::MicroSecDelay overallTime = 20000; // Allow 20ms (TOTAL) for any device to respond.
	Cosmos::BitMask checkIds("0,2..254"); // Rem ID bit0 == Rd/Wr command, so only 128 devices available.
	checkIds &= scanIds;
	if (collIds) *collIds = 0;				// Clear collision Ids.

	Cosmos::Mutex::Lock portLock(_i2c.getMutex()); // Get access to port.
	_i2c.init(hwc,_speed);		// Select port and set scan speed.

	availIds = 0;				// Zero out selected items, do not delete memory.
	for(Cosmos::BitMask::iterator dItr = checkIds.begin(); !dItr.atEnd(); ++dItr) {
		int ack(_deviceDetect(hwc, *dItr, overallTime.remaining()));
		if (ack & 1) availIds += *dItr;
		if (collIds && (ack & 2)) *collIds += *dItr;
	}

	_i2c.disable(hwc);			// Done, disable access.

	return availIds.any();
}

//-----------------------------------------------------------------------------
