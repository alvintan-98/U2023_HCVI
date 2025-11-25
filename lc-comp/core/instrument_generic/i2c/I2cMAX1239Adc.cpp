/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "I2cMAX1239Adc.h" // Assure can build standalone
#include "testerbus/hwaccess/HWContext.h"
#include <sstream>

using namespace LTXC;
using Core::I2C_MAX1239Adc;

namespace {
	std::string itos(int v) {
		std::stringstream sstr;
		sstr<<v;
		return sstr.str();
	}
}

//-----------------------------------------------------------------------------
I2C_MAX1239Adc::I2C_MAX1239Adc(Core::I2C_Bus &i2c, int chipId, int numChan, 
			       double *lsb, I2C_Bus::Speed spd)
  : _i2c(i2c), _chipId(chipId << 1), _numChan(numChan), _lsb(lsb), _speed(spd), _allocLsb(false)
{
	if ((chipId < 0) || (chipId > 7))
		COSMOS_THROW(Cosmos::RuntimeError, "I2C_MAX1239Adc:: Illegal chipId",
					 (_i2c.name()+" Id="+itos(chipId)));

	if ((numChan < 1) || (numChan > 12))
		COSMOS_THROW(Cosmos::RuntimeError, "I2C_MAX1239Adc:: Illegal maxChan",
					 (_i2c.name()+" numChan="+itos(numChan)));

	if (!_lsb) { // Fill in default lsb values
	  _lsb = new double[numChan];
	  _allocLsb = true;
	  for (int i(0);i < numChan;i++) {
	    _lsb[i] = getAdcLsb();
	  }
	}
}

I2C_MAX1239Adc::~I2C_MAX1239Adc()
{
  if (_allocLsb && _lsb)
    delete [] _lsb;
}

double I2C_MAX1239Adc::getLsb(int chan) const {
  if (chan < 0 || chan >= _numChan)
    COSMOS_THROW(Cosmos::RuntimeError, ("I2C_MAX1239Adc: Illegal channel"),
		 (_i2c.name()+" numChan="+itos(chan)));
  return _lsb[chan];
}

void I2C_MAX1239Adc::setLsb(int chan, double v) {
  if (chan < 0 || chan >= _numChan)
    COSMOS_THROW(Cosmos::RuntimeError, ("I2C_MAX1239Adc: Illegal channel"),
		 (_i2c.name()+" numChan="+itos(chan)));
  _lsb[chan] = v;
}

int I2C_MAX1239Adc::getI2cBaseAddr() const
{
	return 0x60;
}
	
//-----------------------------------------------------------------------------
bool I2C_MAX1239Adc::isAvailable(Core::HWContext &hwc) const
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
double I2C_MAX1239Adc::readAdc(Core::HWContext &hwc, int adcChan) const
{

	std::string errStr;
	if (adcChan < 0 || adcChan >= _numChan) {
		COSMOS_THROW(Cosmos::HwError, ("I2C_MAX1239Adc::"+_i2c.name()+" Illegal channel"), errStr);
		//		hwc.getCOut()<<"****I2C_MAX1239Adc::"<<_i2c.name()<<" access error= "<<errStr<<std::endl;
		//		return 0.0;
	}
	if (hwc.isSimMode()) return -123.456;
	Cosmos::Mutex::Lock portLock(_i2c.getMutex()); // Get access to port.
	_i2c.init(hwc,_speed);		// Select port and set scan speed.

	bool err(false);

	unsigned char wcmd[2];
	unsigned char cval[2];
	wcmd[0] = (getI2cBaseAddr() | _chipId);
	wcmd[1] = 0x61 | ((adcChan & 0xF) << 1); // Configuration command - Scan only selected channel, single ended
	unsigned char rcmd(getI2cBaseAddr() | _chipId | 1); 
	for(int trys = 2; trys > 0; --trys) { // Try access 2 times.
	        _i2c.write(hwc, wcmd, 2, true, true); // Set configuration command
		_i2c.blockRead(hwc, wcmd, 0, &rcmd, 1, cval, 2);
		err = _i2c.hasError(hwc, &errStr);
		if (!err) break;
	}
	_i2c.disable(hwc);			// Done, disable access.

	if (err) {
		//COSMOS_THROW(Cosmos::HwError, ("I2C_MAX1239Adc::"+_i2c.name()+" access error"), errStr);
		hwc.getCOut()<<"****I2C_MAX1239Adc::"<<_i2c.name()<<" access error= "<<errStr<<std::endl;
		return 0.0;
	}
	union { // Convert value to 
		short whole;
		unsigned char buff[2];
	} split16;
	split16.whole = 0;
	split16.buff[1] = cval[0] & 0xF;
	split16.buff[0] = cval[1];
	return _lsb[adcChan] * split16.whole;
}

//-----------------------------------------------------------------------------
void I2C_MAX1239Adc::initOS(Core::HWContext &hwc)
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

	buff[0] = getI2cBaseAddr() | _chipId;
	buff[1] = 0xD0; // Setup byte, Internal reference always powered, internal clock, unipolar input
	err = !_i2c.write(hwc, buff, 2, true, true);
	if (err) err = !_i2c.write(hwc, buff, 2, true, true); // Try 2nd time.

	std::string errStr;
	if (_i2c.hasError(hwc, &errStr)) err = true;

	_i2c.disable(hwc);			// Done, disable access.
	if (err) {
		//COSMOS_THROW(Cosmos::HwError, ("I2C_MAX1239Adc::"+_i2c.name()+" Init error"), errStr);
		hwc.getCOut()<<"****I2C_MAX1239Adc::"<<_i2c.name()<<" init error= "<<errStr<<std::endl;
	}
}

//-----------------------------------------------------------------------------
