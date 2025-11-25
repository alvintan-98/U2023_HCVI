/*************************************************************************\    
* (c) Copyright 2023 COHU Inc, unpublished work.                          *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of COHU.  All use, disclosure, and/or           *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of COHU.  All Rights Reserved.                                        *
\*************************************************************************/     
#include "I2cHDC3022.h" // Assure can build standalone
#include "testerbus/hwaccess/HWContext.h"
#include <sstream>

using namespace LTXC;
using Core::I2C_HDC3022Sensor;

namespace {
	std::string itos(int v) {
		std::stringstream sstr;
		sstr<<v;
		return sstr.str();
	}
	// std::string dtos(double v) {
	// 	std::stringstream sstr;
	// 	sstr<<v;
	// 	return sstr.str();
	// }
}

//-----------------------------------------------------------------------------
I2C_HDC3022Sensor::I2C_HDC3022Sensor(Core::I2C_Bus &i2c, int chipId, I2C_Bus::Speed spd)
	: _i2c(i2c), _chipId(chipId << 1), _speed(spd)
{
	if ((chipId < 0) || (chipId > 3))
		COSMOS_THROW(Cosmos::RuntimeError, "I2C_HDC3022Sensor:: Illegal chipId",
					 (_i2c.name()+" Id="+itos(chipId)));					 
					 
}

I2C_HDC3022Sensor::~I2C_HDC3022Sensor()
{
}

int I2C_HDC3022Sensor::getI2cBaseAddr() const
{
	return 0x88;
}
	
//-----------------------------------------------------------------------------
bool I2C_HDC3022Sensor::isAvailable(Core::HWContext &hwc) const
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
std::pair<double, double> I2C_HDC3022Sensor::readTempAndHumidity(Core::HWContext &hwc) const
{
   if (hwc.isSimMode()) return std::pair<double,double> (25, 50);

	Cosmos::Mutex::Lock portLock(_i2c.getMutex()); // Get access to port.
	_i2c.init(hwc,_speed);		// Select port and set scan speed.

	bool err(false);
	std::string errStr;

	unsigned char wcmd[3];
	unsigned char cval[6];
	wcmd[0] = (getI2cBaseAddr() | _chipId);
	wcmd[1] = 0x24;				// Set to point to Temp Readback 
	wcmd[2] = 0;				// Set to point to Temp Readback 
	unsigned char rcmd(getI2cBaseAddr() | _chipId | 1); 
	for(int trys = 2; trys > 0; --trys) { // Try access 2 times.
		_i2c.blockRead(hwc, wcmd,3, &rcmd,1, cval, 6);
		err = _i2c.hasError(hwc, &errStr);
		if (!err) break;
	}
	_i2c.disable(hwc);			// Done, disable access.

	if (err) {
		//COSMOS_THROW(Cosmos::HwError, ("I2C_HDC3022Sensor::"+_i2c.name()+" access error"), errStr);
		hwc.getCOut()<<"****I2C_HDC3022Sensor::"<<_i2c.name()<<" access error= "<<errStr<<std::endl;
		return std::pair<double, double> (-1.0, -1.0);
	}
	double resultTemp = -1.0, resultHumidity = -1.0;
	
	union { // Convert value to 
		unsigned short whole;
		unsigned char buff[2];
	} split16;
	
	// Temperature
	split16.whole = 0;
	split16.buff[1] = cval[0];
	split16.buff[0] = cval[1];
	//Convertion to Celsius, as stated in HDC3022 spec sheet
	resultTemp = -45 + ((175.0 / 65535) * split16.whole);

	// Humidity
    split16.whole = 0;
	split16.buff[1] = cval[3];
	split16.buff[0] = cval[4];
	//Convertion to 0-100%, as stated in HDC3022 spec sheet
	resultHumidity = (100.0/65535) * split16.whole;

	return std::pair<double,double>(resultTemp, resultHumidity);
}

//-----------------------------------------------------------------------------
double I2C_HDC3022Sensor::readTemp(Core::HWContext &hwc) const
{
    return readTempAndHumidity(hwc).first;
}

//-----------------------------------------------------------------------------
double I2C_HDC3022Sensor::readHumidity(Core::HWContext &hwc) const
{
     return readTempAndHumidity(hwc).second;
}

//-----------------------------------------------------------------------------
