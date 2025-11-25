/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "I2cGpio.h" // Assure can build standalone
#include "testerbus/hwaccess/HWContext.h"
#include <iostream>
#include <sstream>

using namespace LTXC;
using Core::I2C_Gpio;

namespace {
	std::string itos(int v) {
		std::stringstream sstr;
		sstr<<v;
		return sstr.str();
	}
}

//-----------------------------------------------------------------------------
I2C_Gpio::I2C_Gpio(I2C_Bus &i2c, int addr, I2C_Bus::Speed spd):
	_i2c(i2c), _devAddr(addr), _speed(spd)
{
	if ((addr & 1) || (addr > 254) || (addr < 0))
		COSMOS_THROW(Cosmos::RuntimeError,
					 "I2C_Gpio:: Illegal deviceId",("Id="+itos(addr)));
}

I2C_Gpio::~I2C_Gpio()
{
}

bool I2C_Gpio::isAvailable(Core::HWContext &hwc)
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

unsigned char I2C_Gpio::getGpio(Core::HWContext &hwc)
{
	bool err(false);
	std::string errStr;
	unsigned char rcmd(_devAddr | 1);
	unsigned char rval(0);

	Cosmos::Mutex::Lock portLock(_i2c.getMutex()); // Get access to port.
	_i2c.init(hwc,_speed);		// Select port and set scan speed.
	_i2c.blockRead(hwc, 0,0, &rcmd,1, &rval,1);
	err = _i2c.hasError(hwc, &errStr);
	_i2c.disable(hwc);			// Done, disable access.

	if (err) {
		//COSMOS_THROW(Cosmos::HwError, ("I2C_LM75TempSensor::"+_i2c.name()+" access error"), errStr);
		hwc.getCOut() <<"****I2C::"<<_i2c.name()<<":GPIO["<<std::hex<<_devAddr<<std::dec
					  <<"] read error= "<<errStr<<std::endl;
		return 0;
	}
	return rval;
}

bool I2C_Gpio::setGpio(Core::HWContext &hwc, unsigned char data)
{
	bool err(false);
	std::string errStr;
	unsigned char wcmd[2];
	wcmd[0] = _devAddr;
	wcmd[1] = data;

	Cosmos::Mutex::Lock portLock(_i2c.getMutex()); // Get access to port.
	_i2c.init(hwc,_speed);		// Select port and set scan speed.
	_i2c.write(hwc, wcmd, 2, true, true);
	err = _i2c.hasError(hwc, &errStr);
	_i2c.disable(hwc);			// Done, disable access.

	if (err) {
		//COSMOS_THROW(Cosmos::HwError, ("I2C_LM75TempSensor::"+_i2c.name()+" Init error"), errStr);
		hwc.getCOut() <<"****I2C::"<<_i2c.name()<<":GPIO["<<std::hex<<_devAddr<<std::dec
					  <<"] write error= "<<errStr<<std::endl;
		return false;
	}
	return true;
}

int I2C_Gpio::writeGpio(Core::HWContext &hwc, const Cosmos::ConstArrayOfOctet &arr)
{
	if (arr.size() <= 0) return 0;

	bool err(false);
	std::string errStr;
	unsigned char wcmd(_devAddr);

	Cosmos::Mutex::Lock portLock(_i2c.getMutex()); // Get access to port.
	_i2c.init(hwc,_speed);		// Select port and set scan speed.
	_i2c.blockWrite(hwc, &wcmd, 1, arr.getBuffer(), arr.size());
	err = _i2c.hasError(hwc, &errStr);
	_i2c.disable(hwc);			// Done, disable access.

	if (err) {
		//COSMOS_THROW(Cosmos::HwError, ("I2C_LM75TempSensor::"+_i2c.name()+" Init error"), errStr);
		hwc.getCOut() <<"****I2C::"<<_i2c.name()<<":GPIO["<<std::hex<<_devAddr<<std::dec
					  <<"] blockWrite error= "<<errStr<<std::endl;
		return 0;
	}
	return arr.size();
}

int I2C_Gpio::readGpio(HWContext &hwc, Cosmos::ArrayOfOctet &arr)
{
	if (arr.size() <= 0) return 0;

	bool err(false);
	std::string errStr;
	unsigned char rcmd(_devAddr | 1);

	Cosmos::Mutex::Lock portLock(_i2c.getMutex()); // Get access to port.
	_i2c.init(hwc,_speed);		// Select port and set scan speed.
	_i2c.blockRead(hwc, 0,0, &rcmd,1, arr.getBuffer(), arr.size());
	err = _i2c.hasError(hwc, &errStr);
	_i2c.disable(hwc);			// Done, disable access.

	if (err) {
		//COSMOS_THROW(Cosmos::HwError, ("I2C_LM75TempSensor::"+_i2c.name()+" access error"), errStr);
		hwc.getCOut() <<"****I2C::"<<_i2c.name()<<":GPIO["<<std::hex<<_devAddr<<std::dec
					  <<"] blockRead error= "<<errStr<<std::endl;
		return 0;
	}
	return arr.size();
}

//-----------------------------------------------------------------------------
