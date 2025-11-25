/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * Generic SPI flash baseclass object.
 *
 *  All calls except isAvailable issue exception on device communication errors.
 *
 *  Read  returns 0 if device is busy/not available, otherwise read data size.
 *  clearSector initiates a clear action and returns address of next sector.  
 *    Caller can check this for the needed size,repeating the clear/wait 
 *    action till the needed size is ready to write.
 *   User needs to wait for non-busy.  Could be upto 3sec (1sec typical).
 *   Issues exception if not able to with info about detected reason, 
 *     such as protection settings.
 *   Address must be on a minumum of a 64k boundary, exception if not.
 *
 *  Write returns number of bytes written, 0 if device busy/not available. 
 *   Writes will break at page program boundarys with the number of bytes
 *   written (device dependent).  User must repeat to write all pages.
 *   Write area must be cleared (set to 1's) before writing data.
 *   User needs to wait for non-busy.  Could be upto 15ms per page.
 *
 *  Poll delays are added to context.usDelay on write/clear operations.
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

		class SpiFlash : public HwEeprom {
		protected:
			SPI_Bus   &_spi;

			SpiFlash(const InstrumentInfo &iInfo, const std::string &name, SPI_Bus &spi, int size):
				HwEeprom(iInfo, name, size), _spi(spi) {}

		public:
			virtual ~SpiFlash() {}

			SPI_Bus &getBus() { return _spi; }

			virtual bool isAvailable(HWContext&) =0; // True if available, false no device.
			virtual bool isBusy(HWContext&, bool wait=false, bool clearWait=false, bool *hasErr=0) =0; 
			virtual int clearSector(HWContext&, int addr) =0;

			int clear(HWContext &cxt, int addr, int size) {
				int last = addr + size;
				while((addr = clearSector(cxt, addr)) < last)
					isBusy(cxt,true,true);
				return last;
			}

			// Flash devices have large variance based on size, force implementation to provide values.
			enum DelayCode { SectorClrTimeOut, SectorClrPollDly, PageProgTimeOut, PageProgPollDly, BlockClrTimeOut };
			virtual double getDelayTime(enum DelayCode) const = 0;

            // Many SpiFlash devices have a OneTimeProgram (OTP) area upto 64bytes. Default is false (non-existant).
			virtual bool readOTP (HWContext&, int addr, unsigned char data[], int size)       { return false; }
            virtual bool writeOTP(HWContext&, int addr, const unsigned char data[], int size) { return false; }

		private: // Disallow copies of any kind.
			SpiFlash(const SpiFlash&);
			SpiFlash &operator=(const SpiFlash&);
		};
	}
}

