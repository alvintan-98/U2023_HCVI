/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * I2C DS1621 type Temp sensor
 *  Devices selected via I2C code 0x9X, where X bit 0: 0= write, 1= Read
 *    bits 1-3: chip select fo upto 8 devices on the bus.
 *
 *   Supports Tout output control, with limit selection.
 *   If singleShot mode, readTemp triggers and waits for conversion.
 *
*/

#pragma once

#include "I2cBus.h"

namespace LTXC
{
	namespace Core {

		class I2C_DS1621TempSensor {
			I2C_Bus   &_i2c;
			const int _chipId;
			I2C_Bus::Speed _speed;

			bool _waitForProg(Core::HWContext&, const std::string&);
		public:
			I2C_DS1621TempSensor(I2C_Bus&, int chipId, I2C_Bus::Speed speed= I2C_Bus::S400k);
			~I2C_DS1621TempSensor();

			int getI2cBaseAddr() const;
			int     getId()  const { return _chipId; }
			I2C_Bus::Speed getSpeed()  const { return _speed; }
			void setSpeed(I2C_Bus::Speed s) { _speed=s; }

			bool isAvailable(HWContext&) const; // True if available, false otherwise (no responce).
			double readTemp(HWContext&) const;
			void init(HWContext&, int pol=1); // Required to start measuring sequence.
			void initTOut(HWContext&, int pol=1, double tlo=-10.0, double thi=75.0);

		private: // Disallow copies of any kind.
			I2C_DS1621TempSensor(const I2C_DS1621TempSensor&);
			I2C_DS1621TempSensor &operator=(const I2C_DS1621TempSensor&);
		};
	}
}

