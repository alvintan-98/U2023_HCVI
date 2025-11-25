/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * Generic SPI Eeprom (2byte address: 64k or smaller)
 *
*/
/*
Acknowledgments: Derived from I2c T1Eeprom.
*/

#pragma once

#include "instrument_generic/eeprom/Eeprom.h"
#include "SpiBus.h"

namespace LTXC
{
	namespace Core {

		class SPI_Eeprom : public HwEeprom {
			SPI_Bus &_spi;
			int _pageSize;
			int _speed;

			unsigned int _waitReady(HWContext&);

		public:
			SPI_Eeprom(const InstrumentInfo &iInfo, const std::string &name, SPI_Bus &spi, 
					   int size=16384, int pageSize=64, int mhzSpeed=5);
			virtual ~SPI_Eeprom();

			SPI_Bus &getBus() { return _spi; }
			int getPageSize() const { return _pageSize; }
			int    getSpeed() const { return _speed; }
			void setSpeed(unsigned int mhzSpeed) { _speed = mhzSpeed; }

			int eRead (HWContext&, int addr, unsigned char[], int size);
			int eWrite(HWContext&, int addr, const unsigned char[], int size, bool,bool);

		private: // Disallow copies of any kind.
			SPI_Eeprom(const SPI_Eeprom&);
			SPI_Eeprom &operator=(const SPI_Eeprom&);
		};
	}
}
