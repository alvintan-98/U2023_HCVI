/*************************************************************************\
* (c) Copyright 2019      Cohu Inc,         unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.      All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Cohu.          All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 * SPI x25 series Flash memory Read/Write driver interface
 *  x25 series == 3 or 4 byte address (up to 256MBtye in size).
 *  Standard parts in  YY25XXZZ,  YY = Vendor, XX = Speed, ZZ = Size.
 *  Page size specifies max programming page size.
 *
*/
/*
Acknowledgments: Derived from I2c T1Eeprom.
*/

#pragma once

#include "SpiFlash.h"

namespace LTXC
{
	namespace Core {

		class SPI_FlashX25 : public SpiFlash {
			int _speed;
			int _pageSize;
			unsigned int _deviceId; // Read from part on first access.
			std::string  _uid;	// Uid string (if available), read with deviceId;

			unsigned int readStatus(HWContext&);

			enum {				// Worst-case timeOut values.
				X25_SegClearTimeOut =  3300000, // Timeout    = 3sec + 10%
				X25_PageProgTimeOut =    16500, // Timeout    = 15ms + 10%
				X25_SegClearPollDly =    10000, // Poll delay = 10ms
				X25_PageProgPollDly =     1000  // Poll delay =  1ms
			};

			int _clearBlock(HWContext&, int addr, bool fullseg);

		public:
			SPI_FlashX25(const InstrumentInfo &iInfo, const std::string &name, SPI_Bus &spi, 
						 int size=0x200000, int pageSize=256, int mhzSpeed=75);
			~SPI_FlashX25();

			unsigned int  getDeviceId() const { return _deviceId; }
			const std::string &getUid() const { return _uid; }

			int getPageSize() const { return _pageSize; }
			void setSpeed(unsigned int mhzSpeed) { _speed = mhzSpeed; }

            // OneTimeProgram access. Returns false is not supported on this device type.
            //  OTP: each bit can be written to 0, but never be written a 1. ** Becarefull
            //  Typical OTP size is 64 bytes.
			bool readOTP (HWContext&, int addr, unsigned char data[], int size);
            bool writeOTP(HWContext&, int addr, const unsigned char data[], int size);

			void expandSize(int newSize, int newPageSize=0); // Exception if size shrinks.

			bool isAvailable(HWContext&); // True if available, false no device.

			// See if busy, and wait.  Clearwait can be 3 sec per 64kByte sector cleared.
			bool isBusy(HWContext&, bool wait=false, bool clearWait=false, bool *hasErr=0); 

			int clearSector(HWContext&, int addr);
			int clear(HWContext &cxt, int addr, int size);

			double getDelayTime(enum DelayCode) const;

		private:
			int eRead (HWContext&, int addr, unsigned char data[], int size);
			int eWrite(HWContext&, int addr, const unsigned char data[], int size, bool preClear, bool byPage);

			// Disallow copies of any kind.
			SPI_FlashX25(const SPI_FlashX25&);
			SPI_FlashX25 &operator=(const SPI_FlashX25&);
		};
	}
}
