/*************************************************************************\
* (c) Copyright 2013 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*
 * I2C Eeprom Auto Read/Write driver interface for user space
 * is intended to determine eeprom type 1-byte vs. 2-byte addressing
 * and operate with each of types.
 * The read/write/restore technique is used in eeprom type
 * detection algorithm.
 *
 * Basic steps of algorithm:
 * 		1. Assume that eeprom is 1-byte addressing
 * 		2. Read and save from an address(saved data will be restored in case of 1-byte eeprom)
 * 		3. Change the data(write different data)
 * 		4. Read again from the same address
 * 		5. Check whether the data has changed
 * (for more details see the comments in .cpp file)
 *
 * In case of 2-byte eeproms the sizes are stored once into size info space
 * for further use(to not determine eeprom size every time).
 * Size determination algorithm:
 * 		1. Read one byte from an address(which can be written without corrupting user data)
 * 		2. Start reading from supposed end of eeprom to fall back to the previously accesed address
 * 		3. If read results of 1 and 2 steps matches, change the data
 * 		4. Repeate 1 and 2 steps and again compare the results
 * 		5. If matches then supposed end address was right
 * 		6. End address shows the eeprom size
 * */
#pragma once

#include "instrument_generic/eeprom/Eeprom.h"
#include "I2cBus.h"

namespace LTXC
{
	namespace Core {

		class I2C_EepromAuto : public HwEeprom {
			I2C_Bus   &_i2c;
			int _devAddr;
			int _size;
			int _pgSize;
			I2C_Bus::Speed _speed;
			HwEeprom* _eeprom;
		protected:
			void _waitForAccess(HWContext&, bool wflg, const std::string &name);
			void _checkForError(HWContext&, const std::string &name);

		public:
			I2C_EepromAuto(const InstrumentInfo&, const std::string &name, I2C_Bus&, int chipId);
			virtual ~I2C_EepromAuto();

			int     devAddr() const { return _devAddr; }
			virtual int getI2cBaseAddr() const;
			int     getSize() const { return _size; }

			I2C_Bus::Speed getSpeed()  const { return _speed; }
			void setSpeed(I2C_Bus::Speed s) { _speed=s; }

			bool detect(HWContext&);
			bool isAvailable(HWContext&) const; // True if available, false otherwise (no device/busy).

            // Used in detect method
			bool is1byteEeprom(HWContext&); //true if 1 byte addressing eeprom
			bool findEeprom(HWContext&, int end_addr); //true if found = Obsolete.

			bool detect(HWContext&, bool redo);
		private:
            bool _checkEndWrap(Core::HWContext&, int end_addr, unsigned char &curr251);
			int eRead (HWContext&, int addr, unsigned char data[], int size);
			int eWrite(HWContext&, int addr, const unsigned char data[], int size, bool, bool byPage);

			// Disallow copies of any kind.
			I2C_EepromAuto(const I2C_EepromAuto&);
			I2C_EepromAuto &operator=(const I2C_EepromAuto&);
		};
	}
}
