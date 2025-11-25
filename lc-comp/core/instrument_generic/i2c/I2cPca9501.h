#pragma once
/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
/*! @file
 *
 * This is the Read/Write driver interface for the PCA9501,
 * which is a combination 256-byte "Type 0" (1-byte address) Eeprom plus an 8-bit data port.
 *
 *  PCA9501 is used on Chicklets and FingerCards
 *  PCA9501 has 6 external "devAddr" bits, and responds to 2 I/O addresses for each devAddr,
 *  e.g. devAddr 0 responds to 0x00 (data port) and address 0x80 (memory),
 *  up to devaddr 63 which responds to 0x3E (data port) and address 0FE (memory)
 *  It also has a non-standard page size (16), as compared to other 256-byte eeproms (page size 2)
*/
/*
Acknowledgments: Copied from I2CEepromT0
*/

#include "instrument_generic/eeprom/Eeprom.h"
#include "I2cBus.h"

namespace LTXC
{
	namespace Core {

		class I2C_Pca9501 : public HwEeprom {
			I2C_Bus       &_i2c;
			const int      _devAddr;
			I2C_Bus::Speed _speed;
			int            _pageSize;

		protected:
			void _waitForAccess(HWContext&, bool wflg, const std::string &name);
			void _checkForError(HWContext&, const std::string &name);

		public:
			I2C_Pca9501(const InstrumentInfo&, const std::string &name, I2C_Bus&,
						 int chipId, I2C_Bus::Speed speed= I2C_Bus::S400k);
			virtual ~I2C_Pca9501() {};

			int devAddr() const { return _devAddr; }
			int getI2cBaseAddr() const { return 0; }
			int getId() const { return _devAddr / 2; }

			I2C_Bus::Speed getSpeed() const { return _speed; }
			void setSpeed(I2C_Bus::Speed s) { _speed=s; }

			int getPageSize() const { return _pageSize; }

			bool isAvailable(HWContext&) const; // True if available, false otherwise (no device/busy).

			// read/write methods for the data port:
			void readPort (HWContext&, unsigned char &data);
			void writePort(HWContext&, const unsigned char data);

			// read/write methods for the eeprom are inherited from HwEeprom; see Eeprom.h
			// int read (hwc, addr, data[], size);
			// int write(hwc, addr, data[], size, preClear, byPage);

		private:
			// Implementation of pure-virtual methods from the HwEeprom base class
			virtual int eRead (HWContext&, int addr, unsigned char data[], int size);
			virtual int eWrite(HWContext&, int addr, const unsigned char data[], int size, bool /*preClear*/, bool byPage);

			// Disallow copies of any kind.
			I2C_Pca9501(const I2C_Pca9501&);
			I2C_Pca9501 &operator=(const I2C_Pca9501&);
		}; // end class I2C_Pca9501


	}
}
