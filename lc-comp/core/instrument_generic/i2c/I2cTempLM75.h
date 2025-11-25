#pragma once
/*************************************************************************\
* (c) Copyright 2002-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
/*! @file
 *
 * I2C LM75 type Temp sensor
 *  Devices selected via I2C code 0x9X, where X bit 0: 0= write, 1= Read
 *    bits 1-3: chip select fo upto 8 devices on the bus.
 *
 *   Supports OS output control.
 *
*/

#include "I2cBus.h"
#include "instrument_generic/generic/SensorMgr.h"

namespace LTXC {
	namespace Core {

      class I2C_LM75TempSensor : public Sensor {
		public:
			I2C_LM75TempSensor(int swId, std::string const &name, I2C_Bus &i2c, int chipId,
			                   bool isThreaded=false, double lsb=0.125/32.0, I2C_Bus::Speed speed=I2C_Bus::S400k);
			~I2C_LM75TempSensor();

			bool isAvailable(HWContext &hwc) const; // true if available, false otherwise (no responce)
			void init(HWContext &hwc);
			void initOS(HWContext &hwc, int mode=0, double tOS=80.0, double tHys=75.0); // datasheet: power up defaults
			double readTemp(HWContext &hwc) const;

		protected:
			double readHw(HWContext &hwc, int type = SensorType::Temperature); //!< read sensor value for an index

		private:
			I2C_Bus &_i2c;
			int const _i2cAddress;
			double const _lsb;
			I2C_Bus::Speed const _speed;
			Cosmos::MicroSecDelay usConversionDelay;
			double lastValue; // last sensor value read,

			// Disallow copies of any kind.
			I2C_LM75TempSensor(I2C_LM75TempSensor const &) = delete;
			I2C_LM75TempSensor &operator=(I2C_LM75TempSensor const &) = delete;
		};
	}
}

