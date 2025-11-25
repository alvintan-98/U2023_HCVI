/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "I2cTempDS1621.h" // Assure can build standalone
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/time/CpuTickTime.h"
#include "testerbus/hwaccess/HWContext.h"
#include <sstream>

using namespace LTXC;
using Core::I2C_DS1621TempSensor;

namespace {
	std::string itos(int v) {
		std::stringstream sstr;
		sstr<<v;
		return sstr.str();
	}

	const double _lsb(1.0 / 256);
}

//-----------------------------------------------------------------------------
I2C_DS1621TempSensor::I2C_DS1621TempSensor(Core::I2C_Bus &i2c, int chipId, I2C_Bus::Speed spd)
	: _i2c(i2c), _chipId(chipId << 1), _speed(spd)
{
	if ((chipId < 0) || (chipId > 7))
		COSMOS_THROW(Cosmos::RuntimeError, "I2C_DS1621TempSensor:: Illegal chipId",
					 (_i2c.name()+" Id="+itos(chipId)));
}

I2C_DS1621TempSensor::~I2C_DS1621TempSensor()
{
}

int I2C_DS1621TempSensor::getI2cBaseAddr() const
{
	return 0x90;
}
	
//-----------------------------------------------------------------------------
bool I2C_DS1621TempSensor::isAvailable(Core::HWContext &hwc) const
{
	if (hwc.isSimMode()) return true;

	unsigned char cmd(getI2cBaseAddr() | _chipId);
	Cosmos::Mutex::Lock portLock(_i2c.getMutex()); // Get access to port.
	_i2c.init(hwc,_speed); // Select port and set scan speed.
	// Trigger busy poll on port by doing a device select.
	bool avail(_i2c.write(hwc, &cmd, 1, true, true) || // Try 2 times.
			   _i2c.write(hwc, &cmd, 1, true, true));
	_i2c.disable(hwc);			// Done, disable access.
	return avail;
}

//-----------------------------------------------------------------------------
double I2C_DS1621TempSensor::readTemp(Core::HWContext &hwc) const
{
	if (hwc.isSimMode()) return -13.2654;

	Cosmos::Mutex::Lock portLock(_i2c.getMutex()); // Get access to port.
	_i2c.init(hwc,_speed);		// Select port and set scan speed.

	bool err(false);
	std::string errStr;

	unsigned char wcmd[2];
	unsigned char cval[2];
	wcmd[0] = (getI2cBaseAddr() | _chipId);
	wcmd[1] = 0xaa;				// Set to point to Temp Readback 
	unsigned char rcmd(getI2cBaseAddr() | _chipId | 1); 
	for(int trys = 2; trys > 0; --trys) { // Try access 2 times.
		_i2c.blockRead(hwc, wcmd,2, &rcmd,1, cval, 2);
		err = _i2c.hasError(hwc, &errStr);
		if (!err) break;
	}
	_i2c.disable(hwc);			// Done, disable access.

	if (err) {
		//COSMOS_THROW(Cosmos::HwError, ("I2C_DS1621TempSensor::"+_i2c.name()+" access error"), errStr);
		hwc.getCOut()<<"****I2C_DS1621TempSensor::"<<_i2c.name()<<" access error= "<<errStr<<std::endl;
		return 0.0;
	}
	union { // Convert value to 
		short whole;
		unsigned char buff[2];
	} split16;
	split16.whole = 0;
	split16.buff[1] = cval[0];
	split16.buff[0] = cval[1];
	return split16.whole * _lsb;
}

//-----------------------------------------------------------------------------
bool I2C_DS1621TempSensor::_waitForProg(Core::HWContext &hwc, const std::string &what)
{
	// Max time-out for NVProg == 10ms
	// Wait upto 12ms for prior write to complete. 
	Cosmos::MicroSecDelay timeOut = 12000;
	Cosmos::CpuTickTime startTime;
	int hardDly = 1000;
	bool tout = false;

	unsigned char wcmd[2];
	unsigned char rcmd(getI2cBaseAddr() | _chipId | 1);
	unsigned char rval(0);
	wcmd[0] = getI2cBaseAddr() | _chipId;
	wcmd[1] = 0xac; // Point to mode config register.

	int trys = 2, checks(0);
	while(trys > 0) {			// Wait for two tries after time-out.
		bool err(false);
		if (!_i2c.blockRead(hwc, wcmd,2, &rcmd,1,&rval, 1))
			err = !_i2c.blockRead(hwc, wcmd,2, &rcmd,1,&rval, 1);

		if (!err && ((rval & 0x10) == 0)) return true; // Return OK status.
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
	if (tout) hwc.getCOut()<<"****";
	hwc.getCOut()<<"I2C_DS1621TempSensor::"<<_i2c.name()
				 <<" NV prog wait error for "<<what
				 <<". Wait delay= "<<Cosmos::SecondsValue(stopTime.time(startTime))
				 <<", num checks= "<<checks
				 <<", rval= 0x"<<std::hex<<((int)rval)<<std::dec;
	std::string errStr;
	if (_i2c.hasError(hwc, &errStr))
		hwc.getCOut()<<", ";
	hwc.getCOut()<<std::endl;
	return false;
}

//-----------------------------------------------------------------------------
void I2C_DS1621TempSensor::init(Core::HWContext &hwc, int pol)
{
	if (hwc.isSimMode()) return;

	Cosmos::Mutex::Lock portLock(_i2c.getMutex()); // Get access to port.
	_i2c.init(hwc,_speed);		// Select port and set scan speed.

	unsigned char wcmd[3];
	unsigned char rcmd(getI2cBaseAddr() | _chipId | 1);
	unsigned char rval(0);
	wcmd[0] = getI2cBaseAddr() | _chipId;
	wcmd[1] = 0xac; // Point to mode config register.
	wcmd[2] = pol&1 *2; // User selects polarity. Bit0 = 0 == continuous mode.

	bool err(false);
	if (!_i2c.blockRead(hwc, wcmd,2, &rcmd,1,&rval, 1))
		err = !_i2c.blockRead(hwc, wcmd,2, &rcmd,1,&rval, 1);

	bool werr(false);
	if (!err && ((rval & 0x03) != wcmd[2])) { // Program to continuous mode.
		if (!_i2c.write(hwc, wcmd, 3, true, true))
			err = !_i2c.write(hwc, wcmd, 3, true, true); // Try 2nd time.

		werr = !_waitForProg(hwc, "Mode");
	}
	wcmd[1] = 0xee; // Trigger measurement.
	if (!_i2c.write(hwc, wcmd, 2, true, true))
		err |= !_i2c.write(hwc, wcmd, 2, true, true); // Try 2nd time.

	_i2c.disable(hwc);			// Done, disable access.
	if (err && !werr) {
		std::string errStr;
		_i2c.hasError(hwc, &errStr);
		if (errStr.empty())
			errStr = (werr ? "NVProg Timeout" : "SetupError");
		hwc.getCOut()<<"****I2C_DS1621TempSensor::"<<_i2c.name()<<" init error= "<<errStr<<std::endl;
	}
}

//-----------------------------------------------------------------------------
void I2C_DS1621TempSensor::initTOut(Core::HWContext &hwc, int pol, double tlo, double thi)
{
	if (hwc.isSimMode()) return;
	
	if (tlo > thi) { // Flip.  Chip has issues if backwards.
		double tmp(thi);
		thi = tlo;
		tlo = tmp;
	}
	
	if (thi > 125) thi = 125;
	if (tlo < -99) tlo = -99;
	
	Cosmos::Mutex::Lock portLock(_i2c.getMutex()); // Get access to port.
	_i2c.init(hwc,_speed);		// Select port and set scan speed.

	union { // Convert value to bytes.
		short whole;
		unsigned char buff[2];
	} split16;

		bool err(false), werr(false);
	unsigned char wcmd[4];
	unsigned char rcmd(getI2cBaseAddr() | _chipId | 1);
	unsigned char cval[2];
	wcmd[0] = getI2cBaseAddr() | _chipId;
		
	wcmd[1] = 0xa1; // Point THi limit register.
	split16.whole = thi / _lsb;
	wcmd[2] = split16.buff[1];
	wcmd[3] = split16.buff[0]; // Read current setting.
	if (!_i2c.blockRead(hwc, wcmd,2, &rcmd,1, cval,2))
		err = !_i2c.blockRead(hwc, wcmd,2, &rcmd,1, cval,2);
	if (!err && (cval[0] != wcmd[2])) { // Only check upper limit byte.
		if (!_i2c.write(hwc, wcmd, 4, true, true)) // Need to program limit.
			err = !_i2c.write(hwc, wcmd, 4, true, true); // Try 2nd time.

		werr = !_waitForProg(hwc, "HiLimit");
	}

		wcmd[1] = 0xa2; // Point TLo limit register.
	split16.whole = tlo / _lsb;
	wcmd[2] = split16.buff[1];
		wcmd[3] = split16.buff[0]; // Read current setting.
	if (!_i2c.blockRead(hwc, wcmd,2, &rcmd,1, cval,2))
		err = !_i2c.blockRead(hwc, wcmd,2, &rcmd,1, cval,2);
	if (!err && (cval[0] != wcmd[2])) { // Only check upper limit byte.
		if (!_i2c.write(hwc, wcmd, 4, true, true)) // Need to program limit.
			err = !_i2c.write(hwc, wcmd, 4, true, true); // Try 2nd time.

		werr = !_waitForProg(hwc, "LoLimit");
	}
	_i2c.disable(hwc);			// Done, disable access.

	if (err && !werr) {
		std::string errStr;
		_i2c.hasError(hwc, &errStr);
		if (errStr.empty())
			errStr = (werr ? "NVProg Timeout" : "SetupError");
		hwc.getCOut()<<"****I2C_DS1621TempSensor::"<<_i2c.name()
					 <<" init TLimit error= "<<errStr<<std::endl;
	}
	portLock.unlock();

	init(hwc, pol); // Trigger measurement sequence. 
}

//-----------------------------------------------------------------------------
