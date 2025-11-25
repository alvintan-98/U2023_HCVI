/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * SPI x25 series Flash memory Read/Write driver interface
 *  x25 series == 3 byte address (up to 16MBtye in size).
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

		class SPI_FlashXilinx : public SpiFlash {
			int _speed;
			int _pageSize;
			unsigned int _deviceId; // Read from part on first access.
			std::string  _uid;	// Uid string (if available), read with deviceId;
			unsigned int _devSize; // Memory size
			unsigned int _sec0BSt; // Address where sector 0B starts
			unsigned int _secSize; // Size of each sector 1-n

			unsigned int readStatus(HWContext&);

			enum {				// Worst-case timeOut values.
				Xilinx_SecClearTimeOut =  5500000, // Timeout    = 5sec + 10%
				Xilinx_BlkClearTimeOut =  110000, // Timeout    = 100ms + 10%
				Xilinx_PageProgTimeOut =    6600, // Timeout    = 6ms + 10%
				Xilinx_SecClearPollDly =    10000, // Poll delay = 10ms
				Xilinx_PageProgPollDly =     1000  // Poll delay =  1ms
			};

			int _clearBlock(HWContext&, int addr, bool fullseg);
			void _calcAddr(unsigned char *buf, unsigned int addr) const;

		public:
			SPI_FlashXilinx(const InstrumentInfo &iInfo, const std::string &name, SPI_Bus &spi, 
						 int size=0x200000, int mhzSpeed=75);
			~SPI_FlashXilinx();

			unsigned int  getDeviceId() const { return _deviceId; }
			const std::string &getUid() const { return _uid; }

			int getPageSize() const { return _pageSize; }
			void setSpeed(unsigned int mhzSpeed) { _speed = mhzSpeed; }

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
			SPI_FlashXilinx(const SPI_FlashXilinx&);
			SPI_FlashXilinx &operator=(const SPI_FlashXilinx&);
		};
	}
}
