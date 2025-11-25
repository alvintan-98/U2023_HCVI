/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  I2C device scanner
 * 
 *   Given a list of Id's, scans the I2C bus looking for 
 *   device acq indicating there presences the bus.
 *   Returns a list of responding Id's.
 *
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#pragma once

#include "cosmlib/bitmask/BitMask.h"
#include "I2cBus.h"

namespace LTXC
{
	namespace Core {

		class I2C_DeviceScanner {
			I2C_Bus   &_i2c;
			I2C_Bus::Speed _speed;

			int _deviceDetect(HWContext&, int devId, int maxDly);

		public:
			I2C_DeviceScanner(I2C_Bus&, I2C_Bus::Speed speed= I2C_Bus::S400k);
			~I2C_DeviceScanner();

			bool scan(HWContext&, const Cosmos::BitMask &scanIds, 
					  Cosmos::BitMask &availIds, Cosmos::BitMask *collIds=0);

		private: // Disallow copies of any kind.
			I2C_DeviceScanner(const I2C_DeviceScanner&);
			I2C_DeviceScanner &operator=(const I2C_DeviceScanner&);
		};
	}
}
