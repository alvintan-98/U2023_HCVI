/*************************************************************************\    
* (c) Copyright 2023 COHU Inc, unpublished work.                          *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of COHU.  All use, disclosure, and/or           *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of COHU.  All Rights Reserved.                                        *
\*************************************************************************/    
/*! @file
 *
 * I2C HDC3022 type Temp and Humidity sensor
 *  Devices selected via I2C code 0x9X, where X bit 0: 0= write, 1= Read
 *    bits 1-3: chip select fo upto 8 devices on the bus.
 *
 *   Supports OS output control.
 *
*/

#pragma once

#include "I2cBus.h"

namespace LTXC
{
	namespace Core {

		class I2C_HDC3022Sensor {
			I2C_Bus   &_i2c;
			const int _chipId;

			I2C_Bus::Speed _speed;

		public:
			I2C_HDC3022Sensor(I2C_Bus&, int chipId, I2C_Bus::Speed speed= I2C_Bus::S400k);
			~I2C_HDC3022Sensor();

			int getI2cBaseAddr() const;
			int     getId()  const { return _chipId; }
			
			I2C_Bus::Speed getSpeed()  const { return _speed; }
			void setSpeed(I2C_Bus::Speed s) { _speed=s; }

			bool isAvailable(HWContext&) const; // True if available, false otherwise (no responce).
			double readTemp(HWContext&) const;
			double readHumidity(HWContext&) const;

			std::pair<double, double> readTempAndHumidity(HWContext&) const;

		private: // Disallow copies of any kind.
			I2C_HDC3022Sensor(const I2C_HDC3022Sensor&);
			I2C_HDC3022Sensor &operator=(const I2C_HDC3022Sensor&);
		};
	}
}

