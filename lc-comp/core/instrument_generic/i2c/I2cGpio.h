/*************************************************************************\    
* (c) Copyright 2011-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * I2C generic GPIO device (supports PCA9501 GPIO section).
 *  The device provides an 8bit IO GPIO port at the defined address.
 *
*/

#pragma once

#include "I2cBus.h"
#include "cosmlib/array/ArrayDefinitions.h"

namespace LTXC
{
	namespace Core {

		class I2C_Gpio {
			I2C_Bus   &_i2c;
			const int _devAddr;
			I2C_Bus::Speed _speed;

		public:
			I2C_Gpio(I2C_Bus&, int devAddr, I2C_Bus::Speed speed= I2C_Bus::S400k);
			virtual ~I2C_Gpio();

			int     devAddr() const { return _devAddr; }
			I2C_Bus::Speed getSpeed()  const { return _speed; }
			void setSpeed(I2C_Bus::Speed s) { _speed=s; }

			bool isAvailable(HWContext&); // True if available, false otherwise (no device/busy).

			bool setGpio(HWContext&, unsigned char);
			unsigned char getGpio(HWContext&);

			// Array methods to generate/capture a sequence of data on the GPIO port.
			int writeGpio (HWContext&, const Cosmos::ConstArrayOfOctet&);
			int readGpio (HWContext&, Cosmos::ArrayOfOctet&);

		private: // Disallow copies of any kind.
			I2C_Gpio(const I2C_Gpio&);
			I2C_Gpio &operator=(const I2C_Gpio&);
		};
	}
}
