#pragma once
/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or   *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  LoadBoard Eeprom device interface
 *   The interface provides a sectioning of the memory objects which
 *   then reference the physical device provided by the instrument impl.
 *
 *  -------------------------------------------------
 *    Xseries loadboards use an I2C_EepromT0. (1024 or 2048 bytes total size)
 *    I2C_EepromT0 has a 1-byte internal address with 8 chip-selects (3 bits).
 *    The first 256 eeprom bytes are reserved for the InstrID.
 *
 *    When a single 1-byte eeprom is installed, the remaining space in the 1-byte eeprom
 *    is reserved for User/Applications.  The reservation is made for Envision compatibility.
 *  -------------------------------------------------
 *	Space allocation for X-series:
 *       InstrId:        0 to   255
 *       Scratch pad:  256 to   511
 *       User:         512 to   end
 *       Hist:            zero size
 *       Cal:             zero size
 *  --------------------------------------------------
 *  Future:
 *  	To provide a larger user space the 2-byte addressing eeproms will be used
 *  	for Xseries loadboards and space allocation will be:
 *     	Size = 4096:
 *       Scratch pad:    0 to   255
 *       InstrId:      256 to   511
 *       User:         512 to  4091
 *       SizeInfo:    4092 to  4095
 *       Hist:        zero size
 *       Cal:         zero size
 *
 *	 	Size = 8192 and higher:
 *       Scratch pad:    0 to   255
 *       InstrId:      256 to   511
 *       Cal:          512 to  2047
 *       Hist:        2048 to  4091
 *       SizeInfo:    4092 to  4095
 *       User:        4096 to   end
*/

#include "config/infrastructures/InfrastrucSupport/loadboard/LBEepSec.h"

namespace LTXC {
namespace Xseries {

class LBEepSec : public CommonSys::LBEepSec {

public:

	virtual ~LBEepSec();

	static int determineSize(Core::HWContext&, Core::I2C_Bus &i2c);

protected: // Only defineable by sub-class.
	LBEepSec(CommonSys::LBEepSec::SecType t, unsigned int externAddr, Core::HwEeprom&, unsigned int addr, unsigned int size);

private: // Disallow copies of any kind.
	LBEepSec(const LBEepSec&);
	LBEepSec &operator=(const LBEepSec&);

}; // end class Xseries::LBEepSec

//------------------------------------------------------

class LBEepScratchSec : public LBEepSec {
public:
	LBEepScratchSec(Core::HwEeprom&, unsigned int externAddr);
	~LBEepScratchSec();
private: // Disallow copies of any kind.
	LBEepScratchSec(const LBEepScratchSec&);
	LBEepScratchSec &operator=(const LBEepScratchSec&);
};

//------------------------------------------------------

class LBEepIdSec : public LBEepSec {
public:
	LBEepIdSec(Core::HwEeprom&, unsigned int externAddr);
	~LBEepIdSec();
private: // Disallow copies of any kind.
	LBEepIdSec(const LBEepIdSec&);
	LBEepIdSec &operator=(const LBEepIdSec&);
};

//------------------------------------------------------

class LBEepUserSec : public LBEepSec {
public:
	LBEepUserSec(Core::HwEeprom&, unsigned int externAddr);
	~LBEepUserSec();
private: // Disallow copies of any kind.
	LBEepUserSec(const LBEepUserSec&);
	LBEepUserSec &operator=(const LBEepUserSec&);
};

//------------------------------------------------------

class LBEepHistSec : public LBEepSec {
public:
	LBEepHistSec(Core::HwEeprom&, unsigned int externAddr);
	~LBEepHistSec();
private: // Disallow copies of any kind.
	LBEepHistSec(const LBEepHistSec&);
	LBEepHistSec &operator=(const LBEepHistSec&);
};

//------------------------------------------------------

class LBEepCalSec : public LBEepSec {
public:
	LBEepCalSec(Core::HwEeprom&, unsigned int externAddr);
	~LBEepCalSec();
private: // Disallow copies of any kind.
	LBEepCalSec(const LBEepCalSec&);
	LBEepCalSec &operator=(const LBEepCalSec&);
};

} // end namespace Xseries
} // end namespace LTXC
