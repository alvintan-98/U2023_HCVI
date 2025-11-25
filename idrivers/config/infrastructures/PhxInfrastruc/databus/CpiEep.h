#ifndef _PHOENIX_CPI_EEP_H_
#define _PHOENIX_CPI_EEP_H_
/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Phoenix CPI Eeprom device interface
 *   The interface provides a sectioning of the memory objects which
 *   then reference the physical device provided by the instrument impl.
 *
 *  -------------------------------------------------
 *  CpiIdEEp:
 *    This is the 24C64C I2c eeprom located on all CPI modules
 *    for the Instrument ID / rev information.  It is implemented 
 *    with  a 8kbyte eeprom, though typical ID only needs 256 bytes.  
 *    The extra size is to:
 *      Use a 2byte-address eeprom so that multiple devices (upto 8) 
 *       can be used on the I2c bus when needed.
 *    The cost and chip size are the same (basically) as the smaller devices.
 *
 *   Space allocation:
 *       Scratch pad:    0 to  255.
 *       InstrId:      256 to 1279. This is the ID(1K) for the FRU (Field Replaceable Unit)
 *       AdapterId:   1280 to 1535. The adapter ID if one exists
 *       InterposerId:1536 to 1791. The interposer ID.
 *       FlyoverId:   1792 to 2047. X Series Flyover ID
 *       BaseId:      2048 to 2303. Baseboard ID
 *       Spare:       2304 to endOfMemory
 *
 *  -------------------------------------------------
 *  CpiFlash:
 *    This is the (8MByte) SPI eeprom located on all CPI modules.
 *    There are two of these devices per instrument, 
 *      one for CalData and InstrumentHistory, the other for the CPI Fpga code.
 *
 *    Space allocation:
 *       Code    : CPI-Code Eeprom = full device size
 *       Scratch : Data Eeprom     = first 64kBytes
 *       CalData : Data EEprom     = 3/4memory - first 64kBytes.
 *       History : Data Eeprom     = 1/4memory
 *
*/
#include "instrument_generic/eeprom/Eeprom.h"

namespace LTXC
{
	namespace Phoenix {

		class CpiIdEep : public Core::EepromSection {
		public:
			enum SecType { Scratch, InstrId, AdapterId, InterposerId, FlyoverId, BaseId, Spare };
			CpiIdEep(const Core::InstrumentInfo &iInfo, SecType, Core::HwEeprom&);
			~CpiIdEep();

		private: // Disallow copies of any kind.
			CpiIdEep(const CpiIdEep&);
			CpiIdEep &operator=(const CpiIdEep&);
		};

		class CpiFlash : public Core::EepromSection {
		public:
			enum SecType { Code, Scratch, CalData, History };
			CpiFlash(const Core::InstrumentInfo &iInfo, SecType, Core::HwEeprom&);
			~CpiFlash();

			virtual int getBaseAddr() const;
			virtual int     getSize() const;

		protected:
			enum SecType _secType;

		private: // Disallow copies of any kind.
			CpiFlash(const CpiFlash&);
			CpiFlash &operator=(const CpiFlash&);
		};
	}
}

#endif //_PHOENIX_CPI_EEP_H_










