/*************************************************************************\    
* (c) Copyright 2002-2016 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * I2C MAX1236-1239 type ADC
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

		class I2C_MAX1239Adc {
			I2C_Bus   &_i2c;
			const int _chipId; // Different part variations, see MAX datasheet
			const int _numChan; // Number of channels supported by this instance
			double *_lsb; // Array of double values for each channel's lsb correction
			I2C_Bus::Speed _speed;
			bool _allocLsb; // Flag if lsb was allocated internally

		public:
			enum MAX123xchipID {
			  MAX1236 = 4, MAX1236K = 0, MAX1236L = 2, MAX1236M = 6, 
			  MAX1237 = 4, MAX1237K = 0, MAX1237L = 2, MAX1237M = 6, 
			  MAX1238 = 5, MAX1238K = 1, MAX1238L = 3, MAX1238M = 7, 
			  MAX1239 = 5, MAX1239K = 1, MAX1239L = 3, MAX1239M = 7
			};
			  
			I2C_MAX1239Adc(I2C_Bus&, int chipId, int numChan = 4,
				       double *lsb = NULL, I2C_Bus::Speed speed= I2C_Bus::S400k);
			~I2C_MAX1239Adc();

			int getI2cBaseAddr() const;
			int     getId()  const { return _chipId; }
			double getLsb(int chan) const;
			void setLsb(int chan, double v);
			I2C_Bus::Speed getSpeed()  const { return _speed; }
			void setSpeed(I2C_Bus::Speed s) { _speed=s; }
			static const double getAdcLsb() { return 2.048/4096; }
			bool isAvailable(HWContext&) const; // True if available, false otherwise (no response).
			double readAdc(HWContext&, int adcChan) const;
			void   initOS(HWContext&);

		private: // Disallow copies of any kind.
			I2C_MAX1239Adc(const I2C_MAX1239Adc&);
			I2C_MAX1239Adc &operator=(const I2C_MAX1239Adc&);
		};
	}
}
