/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

// Tcal_FB_FPGA.cpp
//
// Implements the Timing Cal FPGA, which is used on Mainstreet Fingerboards,
// including Stinger(GX1) and Tornado/MPT(MP1)
//
#include "Tcal_FB_FPGA.h"

#include <vector>                                               // for std::vector
#include <algorithm>                                            // for std::min

using namespace LTXC;
using namespace Core;

namespace LTXC {
namespace Phoenix {

//-----------------------------------------------------------------------------

Tcal_FB_FPGA::Tcal_FB_FPGA(Core::I2C_Bus &i2c, int chipId, I2C_Bus::Speed speed)
	: _i2c(i2c)
	, _chipId(chipId)
	, _speed(speed)
{
}

bool Tcal_FB_FPGA::isAvailable(HWContext& hwc) const // True if available, false if no response.
{
	unsigned char cmd(getI2cBaseAddr() | _chipId);
	Cosmos::Mutex::Lock portLock(_i2c.getMutex()); // Get access to port.
	_i2c.init(hwc,_speed); // Select port and set scan speed.
	// Trigger busy poll on port by doing a device select.
	bool avail(_i2c.write(hwc, &cmd, 1, true, true) || // try 2 times.
			   _i2c.write(hwc, &cmd, 1, true, true));
	_i2c.disable(hwc);			// done, disable access.
	return avail;
}

void Tcal_FB_FPGA::writeReg(HWContext& hwc, REG_ADDR_TYPE regSel, REG_VALUE_TYPE regValue)
{
	Cosmos::Mutex::Lock portLock(_i2c.getMutex()); // Get access to port.
	_i2c.init(hwc,_speed);		// Select port and set scan speed.

	union {
		unsigned short whole;
		unsigned char buff[2];
	} split16;
	split16.whole = regValue;
	unsigned char wcmd[4];
	wcmd[0] = (getI2cBaseAddr() | _chipId);
	wcmd[1] = regSel;
	wcmd[2] = split16.buff[0]; // TODO: Confirm byte order
	wcmd[3] = split16.buff[1];

	_i2c.write(hwc, wcmd, 4, true, true);

	std::string errStr;
	bool err = _i2c.hasError(hwc, &errStr);
	if (err) {
		//COSMOS_THROW(Cosmos::HwError, ("Tcal_FB_FPGA::"+_i2c.name()+" writeReg error"), errStr);
		hwc.getCOut()<<"****Tcal_FB_FPGA::"<<_i2c.name()<<" writeReg error= "<<errStr<<std::endl;
	}
	return;

}; // end Tcal_FB_FPGA::writeReg

void Tcal_FB_FPGA::readReg(HWContext& hwc, REG_ADDR_TYPE regSel, REG_VALUE_TYPE &regValue)
{
	Cosmos::Mutex::Lock portLock(_i2c.getMutex()); // Get access to port.
	_i2c.init(hwc,_speed);		// Select port and set scan speed.

	unsigned char wcmd[2];
	unsigned char rcmd[1];
	unsigned char rval[2];
	wcmd[0] = (getI2cBaseAddr() | _chipId);
	wcmd[1] = regSel;
	rcmd[0] = (getI2cBaseAddr() | _chipId | 1);
	bool err(false);
	std::string errStr;
	for(int trys = 2; trys > 0; --trys) { // Try access 2 times.
		_i2c.blockRead(hwc, wcmd, 2, rcmd, 1, rval, 2);
		err = _i2c.hasError(hwc, &errStr);
		if (!err) break;
	}
	_i2c.disable(hwc);			// Done, disable access.

	union { // Convert 2-byte value to short
		unsigned short whole;
		unsigned char buff[2];
	} split16;
	split16.whole = 0;
	split16.buff[1] = rval[1];
	split16.buff[0] = rval[0];
	regValue = split16.whole;

	if (err) {
		//COSMOS_THROW(Cosmos::HwError, ("Tcal_FB_FPGA::"+_i2c.name()+" readReg error"), errStr);
		hwc.getCOut()<<"****Tcal_FB_FPGA::"<<_i2c.name()<<" readReg error= "<<errStr<<std::endl;
	}
	return;
}; // end Tcal_FB_FPGA::readReg

void Tcal_FB_FPGA::initI2c(HWContext& hwc)
{  
	_i2c.init(hwc,_speed);		// Select port and set scan speed.
}

void Tcal_FB_FPGA::disableI2c(HWContext& hwc)
{  
	_i2c.disable(hwc);		// Select port and set scan speed.
}

// this version of write does not do a Mutex lock nor it does I2c Init and disable.
void Tcal_FB_FPGA::writeI2cDirect(HWContext& hwc, REG_ADDR_TYPE regSel, REG_VALUE_TYPE regValue)
{
	union {
		unsigned short whole;
		unsigned char buff[2];
	} split16;
	split16.whole = regValue;
	unsigned char wcmd[4];
	wcmd[0] = (getI2cBaseAddr() | _chipId);
	wcmd[1] = regSel;
	wcmd[2] = split16.buff[0]; // TODO: Confirm byte order
	wcmd[3] = split16.buff[1];

	_i2c.write(hwc, wcmd, 4, true, true);

	std::string errStr;
	bool err = _i2c.hasError(hwc, &errStr);
	if (err) {
		//COSMOS_THROW(Cosmos::HwError, ("Tcal_FB_FPGA::"+_i2c.name()+" writeReg error"), errStr);
		hwc.getCOut()<<"****Tcal_FB_FPGA::"<<_i2c.name()<<" writeReg error= "<<errStr<<std::endl;
	}
	return;
}; // end Tcal_FB_FPGA::writeReg

// this version of read does not do a Mutex lock nor it does I2c Init and disable.
void Tcal_FB_FPGA::readI2cDirect(HWContext& hwc, REG_ADDR_TYPE regSel, REG_VALUE_TYPE &regValue)
{
	unsigned char wcmd[2];
	unsigned char rcmd[1];
	unsigned char rval[2];
	wcmd[0] = (getI2cBaseAddr() | _chipId);
	wcmd[1] = regSel;
	rcmd[0] = (getI2cBaseAddr() | _chipId | 1);
	bool err(false);
	std::string errStr;
	for(int trys = 2; trys > 0; --trys) { // Try access 2 times.
		_i2c.blockRead(hwc, wcmd, 2, rcmd, 1, rval, 2);
		err = _i2c.hasError(hwc, &errStr);
		if (!err) break;
	}

	union { // Convert 2-byte value to short
		unsigned short whole;
		unsigned char buff[2];
	} split16;
	split16.whole = 0;
	split16.buff[1] = rval[1];
	split16.buff[0] = rval[0];
	regValue = split16.whole;

	if (err) {
		//COSMOS_THROW(Cosmos::HwError, ("Tcal_FB_FPGA::"+_i2c.name()+" readReg error"), errStr);
		hwc.getCOut()<<"****Tcal_FB_FPGA::"<<_i2c.name()<<" readReg error= "<<errStr<<std::endl;
	}
	return;
}; // end Tcal_FB_FPGA::readReg



//-----------------------------------------------------------------------------

}; // end namespace Phoenix
}; // end namespace LTXC
