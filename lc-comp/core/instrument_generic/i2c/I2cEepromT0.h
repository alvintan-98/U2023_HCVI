#pragma once
/*************************************************************************\
* (c) Copyright 2002-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
/*! @file
 *
 * I2C Type0 Eeprom Read/Write driver interface
 *  Type0 == 1-Byte address, max size = 2kBytes.
 *  Standard parts in   YY24XXZZ,  YY = Vendor, XX = Speed, ZZ = Size.
 *  Devices selected via I2C code 0xAX, where X bit 0: 0= write, 1= Read
 *    bits 1-3: chip select for 256byte (or smaller) parts
 *     chip selects consumed as address bits for devices larger than 256Bytes,
 *     where a 2kByte part has no chip select and can only exist singly.
 *
 *  Use I2C_EepromT0 for 24LCxx eeproms up to 24LC16; pageSize is be computed from numBytes.
 *
 *  Do not use this class for PCA9501; see I2cPca9501.h
 *
 * Sizes (from the datasheets) for reference:
 *            Memory    Page
 *           in bytes   Size
 * PCA9501:    256       16
 * 24LC01B:    128        2 (Note 1)
 * 24LC02B:    256        2 (Note 1)
 * 24LC04B:    512        8 (Note 1)
 * 24LC08B:   1024       16
 * 24LC16B:   2048       16
 *
 * Note 1)
 *   These sizes are not compatible with Envision, because Xseries uses 16-byte page size
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#include "instrument_generic/eeprom/Eeprom.h"
#include "I2cBus.h"

namespace LTXC
{
	namespace Core {

		class I2C_EepromT0 : public HwEeprom {
			I2C_Bus       &_i2c;
			const int      _devAddr;
			I2C_Bus::Speed _speed;
			int            _pageSize;

		protected:
			void _waitForAccess(HWContext&, bool wflg, const std::string &name);
			void _checkForError(HWContext&, const std::string &name);

		public:
			I2C_EepromT0(const InstrumentInfo&, int devAddr, const std::string &name, 
						 I2C_Bus&, int size, I2C_Bus::Speed);
			I2C_EepromT0(const InstrumentInfo&, const std::string &name, I2C_Bus&, 
						 int chipId, int size=256, I2C_Bus::Speed speed= I2C_Bus::S400k);
			virtual ~I2C_EepromT0();

			int devAddr() const { return _devAddr; }
			virtual int getI2cBaseAddr() const;
			virtual int getId() const;

			I2C_Bus::Speed getSpeed() const { return _speed; }
			void setSpeed(I2C_Bus::Speed s) { _speed=s; }

			int getPageSize() const { return _pageSize; }
			void setPageSize(int p) { _pageSize = p; }

			bool isAvailable(HWContext&) const; // True if available, false otherwise (no device/busy).

		private:
			// Implementation of pure-virtual methods from the HwEeprom base class
			virtual int eRead (HWContext&, int addr, unsigned char data[], int size);
			virtual int eWrite(HWContext&, int addr, const unsigned char data[], int size, bool /*preClear*/, bool byPage);

			// Disallow copies of any kind.
			I2C_EepromT0(const I2C_EepromT0&);
			I2C_EepromT0 &operator=(const I2C_EepromT0&);
		}; // end class I2C_EepromT0


	}
}
