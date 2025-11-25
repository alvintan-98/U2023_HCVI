#pragma once
/*************************************************************************\
* (c) Copyright 2002-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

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
