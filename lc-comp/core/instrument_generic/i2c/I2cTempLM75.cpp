/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "I2cTempLM75.h" // Assure can build standalone
#include "testerbus/hwaccess/HWContext.h"

using namespace LTXC;
using Core::I2C_LM75TempSensor;

//-----------------------------------------------------------------------------
I2C_LM75TempSensor::I2C_LM75TempSensor(int swId, std::string const &name, Core::I2C_Bus &i2c, int chipId,
                                       bool isThreaded, double lsb, I2C_Bus::Speed spd) :
	Sensor(swId, name, 300e-3, isThreaded),
	_i2c(i2c), _i2cAddress(0x90 | (chipId << 1)), _lsb(lsb), _speed(spd), // datasheet: convTime, slave address
    usConversionDelay(), lastValue(-273.15)
{
	if (chipId < 0 || chipId > 7) // datasheet: max 8 sensors per i2c bus
		COSMOS_THROW(Cosmos::RuntimeError, "I2C_LM75TempSensor:: Illegal chipId",
					 /*name()+':'+*/_i2c.name()+" Id="+std::to_string(chipId));

	if (lsb < 0)
		COSMOS_THROW(Cosmos::RuntimeError, "I2C_LM75TempSensor:: Illegal lsb",
					 /*name()+':'+*/_i2c.name()+" Lsb="+std::to_string(lsb));
}

I2C_LM75TempSensor::~I2C_LM75TempSensor()
{
}

//-----------------------------------------------------------------------------
bool I2C_LM75TempSensor::isAvailable(Core::HWContext &hwc) const
{
	if (hwc.isSimMode()) return true;

	unsigned char cmd(_i2cAddress);
	Cosmos::Mutex::Lock portLock(_i2c.getMutex()); // Get access to port.
	_i2c.init(hwc,_speed); // Select port and set scan speed.
	// Trigger busy poll on port by doing a device select.
	bool avail(_i2c.write(hwc, &cmd, 1, true, true) || // Try 2 times.
			   _i2c.write(hwc, &cmd, 1, true, true));
	_i2c.disable(hwc);			// Done, disable access.
	return avail;
}

//-----------------------------------------------------------------------------
void I2C_LM75TempSensor::init(Core::HWContext &hwc)
{
	initOS(hwc);
}

//-----------------------------------------------------------------------------
void I2C_LM75TempSensor::initOS(Core::HWContext &hwc, int mode, double tOS, double tHys)
{
	if (hwc.isSimMode()) return;
	Cosmos::Mutex::Lock portLock(_i2c.getMutex()); // Get access to port.
	_i2c.init(hwc,_speed);		// Select port and set scan speed.

	unsigned char buff[4];
	bool err(false);
	union {
		short whole;
		unsigned char buff[2];
	} split16;

	buff[0] = _i2cAddress;
	buff[1] = 1; // Point to mode config register.
	buff[2] = mode;
	err = !_i2c.write(hwc, buff, 3, true, true);
	if (err) err = !_i2c.write(hwc, buff, 3, true, true); // Try 2nd time.

	if (!err) { 				// Write HYS temp (low-trip).
		split16.whole = (short)(tHys / _lsb);
		buff[1] = 2; // Point to tHYS.
		buff[2] = split16.buff[0];
		buff[3] = split16.buff[1];
		err = !_i2c.write(hwc, buff, 4, true, true);
		if (err) err = !_i2c.write(hwc, buff, 4, true, true); // Try 2nd time.
	}

	if (!err) { 				// Write OverTempShutdown (high-trip).
		split16.whole = (short)(tOS / _lsb);
		buff[1] = 3; // Point to tOS.
		buff[2] = split16.buff[0];
		buff[3] = split16.buff[1];
		err = !_i2c.write(hwc, buff, 4, true, true);
		if (err) err = !_i2c.write(hwc, buff, 4, true, true); // Try 2nd time.
	}
	std::string errStr;
	if (_i2c.hasError(hwc, &errStr)) err = true;

	buff[1] = 0; // Leave pointing to tempReg even if error occured.
	if (!_i2c.write(hwc, buff, 2, true, true))
		if (!_i2c.write(hwc, buff, 2, true, true))
			_i2c.write(hwc, buff, 2, true, true); // Try 3rd time for pointer restore

	_i2c.disable(hwc);			// Done, disable access.
	if (err) {
		hwc.getCOut()<<"****I2C_LM75TempSensor::"<<name()<<':'<<_i2c.name()<<" init error= "<<errStr<<std::endl;
	}
}

//-----------------------------------------------------------------------------
// caller Sensor::read*() already validated type before calling readHw()
double I2C_LM75TempSensor::readHw(HWContext &hwc, int)
{
    if (isThreaded())
        return lastValue = readTemp(hwc);
    if (!hwc.isSimMode() && usConversionDelay.isDone()) { // read sensor only after conversionTime has passed
        lastValue = readTemp(hwc);
        static unsigned const usConversionTime(conversionTime() * 1e6);
        usConversionDelay = usConversionTime;
    }
	return lastValue;
}

//-----------------------------------------------------------------------------
double I2C_LM75TempSensor::readTemp(Core::HWContext &hwc) const
{
	if (hwc.isSimMode()) return -273.15;

	Cosmos::Mutex::Lock portLock(_i2c.getMutex()); // Get access to port.
	_i2c.init(hwc,_speed);		// Select port and set scan speed.

	bool err(false);
	std::string errStr;

	unsigned char wcmd[2];
	unsigned char cval[2];
	wcmd[0] = _i2cAddress;
	wcmd[1] = 0;				// Set to point to Temp Readback 
	unsigned char rcmd(_i2cAddress | 1); 
	for(int trys = 2; trys > 0; --trys) { // Try access 2 times.
		_i2c.blockRead(hwc, wcmd,2, &rcmd,1, cval, 2);
		err = _i2c.hasError(hwc, &errStr);
		if (!err) break;
	}
	_i2c.disable(hwc);			// Done, disable access.

	if (err) {
		hwc.getCOut()<<"****I2C_LM75TempSensor::"<<name()<<':'<<_i2c.name()<<" access error= "<<errStr<<std::endl;
		return 0.0;
	}
	union { // Convert value to 
		short whole;
		unsigned char buff[2];
	} split16;
	split16.whole = 0;
	split16.buff[1] = cval[0];
	split16.buff[0] = cval[1];
	return _lsb * split16.whole;
}
