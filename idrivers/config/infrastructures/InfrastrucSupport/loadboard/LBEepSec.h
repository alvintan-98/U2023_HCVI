#pragma once
/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

/*! @file
 *
 *  LoadBoard Eeprom device interface
 *   The interface provides a sectioning of the memory objects which
 *   then reference the physical device provided by the instrument impl.
 *
 *   The base class is used directly for DMDx loadboards,
 *
 *  -------------------------------------------------
 *    The DMDx implementation uses a I2C_EepromT1 4K or greater eeprom,
 *    even though the ID only needs 256 bytes.  
 *    The extra size is used to provide additional features, including
 *    Scratch, User, Cal, and History.
 *
 *    Use a 2byte-address eeprom so that multiple devices (up to 8) 
 *       can be used on the I2c bus when needed.
 *    The cost and chip size are the same (basically) as the smaller devices.
 *
 *  -------------------------------------------------
 *    The allocation below is the default, used in the base class (DMDx only)
 *    See the derived classes for DMD and Xseries allocations.
 * 
 *   Space allocation for Phoenix:
 *   Size = 4096:
 *       Scratch pad:    0 to   255
 *       InstrId:      256 to   511
 *       User:         512 to  4091
 *       SizeMark1:   4092 to  4095
 *       Hist:        zero size
 *       Cal:         zero size
 *
 *	Size = 8192 and higher:
 *       Scratch pad:    0 to   255
 *       InstrId:      256 to   511
 *       Cal:          512 to  2047
 *       Hist:        2048 to  4091
 *       SizeMark1:   4092 to  4095
 *       User:        4096 to end-4
 *       SizeMark2:  eom-4 to endofmemory
 *
 *    SizeMarks contain the Eeprom length.
 *
*/
#include "instrument_generic/eeprom/Eeprom.h"
#include "instrument_generic/i2c/I2cBus.h"                 // for Core::I2C_Bus::Speed

namespace LTXC {
namespace CommonSys {

class LBEepSec : public Core::EepromSection {

public:

    static int minCapacity();
    static int recommendedCapacity();

	virtual ~LBEepSec();

	static int calcPageSize(int eeSize); //is used for Xseries and DMDx loadboards
	static Core::I2C_Bus::Speed calcSpeed(int eeSize); //is used for Xseries and DMDx loadboards
	static int determineSize(Core::HWContext&, Core::Eeprom&); //is used directly for DMDx loadboards
	static int determineSize(Core::HWContext&, Core::Eeprom&, bool restore4K);

	enum SecType { Scratch, InstrId, User, Hist, Cal };
	static const std::string &secName(SecType t);

protected: // Only defineable by sub-class.
	LBEepSec(SecType t, int stackpos, Core::HwEeprom&, unsigned int addr, unsigned int size);

private: // Disallow copies of any kind.
	LBEepSec(const LBEepSec&);
	LBEepSec &operator=(const LBEepSec&);

}; // end class CommonSys::LBEepSec

//------------------------------------------------------
// Force explicit type definition at usage.
class LBEepScratchSec : public LBEepSec {
public:
	LBEepScratchSec(Core::HwEeprom&, int stackpos=0);
	virtual ~LBEepScratchSec();
	static const std::string &secName();
private: // Disallow copies of any kind.
	LBEepScratchSec(const LBEepScratchSec&);
	LBEepScratchSec &operator=(const LBEepScratchSec&);
};

class LBEepIdSec : public LBEepSec {
public:
	LBEepIdSec(Core::HwEeprom&, int stackpos=0);
	~LBEepIdSec();
	static const std::string &secName();
private: // Disallow copies of any kind.
	LBEepIdSec(const LBEepIdSec&);
	LBEepIdSec &operator=(const LBEepIdSec&);
};

class LBEepHistSec : public LBEepSec {
public:
	LBEepHistSec(Core::HwEeprom&, int stackpos=0);
	~LBEepHistSec();
	static const std::string &secName();
private: // Disallow copies of any kind.
	LBEepHistSec(const LBEepHistSec&);
	LBEepHistSec &operator=(const LBEepHistSec&);
};

class LBEepUserSec : public LBEepSec {
public:
    LBEepUserSec(Core::HwEeprom&, int stackpos=0);
    LBEepUserSec(Core::HwEeprom&, int stackpos, bool userTakesAll, int realSize=-1);
	~LBEepUserSec();
	static const std::string &secName();
private: // Disallow copies of any kind.
	LBEepUserSec(const LBEepUserSec&);
	LBEepUserSec &operator=(const LBEepUserSec&);
};

class LBEepCalSec : public LBEepSec {
public:
	LBEepCalSec(Core::HwEeprom&, int stackpos=0);
	~LBEepCalSec();
	static const std::string &secName();
private: // Disallow copies of any kind.
	LBEepCalSec(const LBEepCalSec&);
	LBEepCalSec &operator=(const LBEepCalSec&);
};

} // end namespace CommonSys
} // end namespace LTXC
