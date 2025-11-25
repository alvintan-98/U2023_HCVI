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
 *   This class is used for DMD loadboards only.
 *
 *  -------------------------------------------------
 *    The DMD implementation uses a I2C_EepromAuto 2K or greater eeprom,
 *    even though the ID only needs 256 bytes.  
 *    The extra size is used to provide additional features, including
 *    Scratch, User, Cal, and History.
 *
 *    Use a 2byte-address eeprom so that multiple devices (up to 8) 
 *       can be used on the I2c bus when needed.
 *    The cost and chip size are the same (basically) as the smaller devices.
 *
 *  -------------------------------------------------
 *
 *	Space allocation for Diamond(1byte-address eeprom):
 *       InstrId:        0 to   255
 *       Scratch pad:  256 to   511
 *       User:         512 to   end
 *       Hist:            zero size
 *       Cal:             zero size
 *
 *	Space allocation for Diamond(2byte-address eeprom):
 *   Size = 4096:
 *       Scratch pad:    0 to   255
 *       InstrId:      256 to   511
 *       User:         512 to  4091
 *       SizeInfo:    4092 to  4095
 *       Hist:        zero size
 *       Cal:         zero size
 *
 *	 Size = 8192 and higher:
 *       Scratch pad:    0 to   255
 *       InstrId:      256 to   511
 *       Cal:          512 to  2047
 *       Hist:        2048 to  4091
 *       SizeInfo:    4092 to  4095
 *       User:        4096 to   end
 *
 *    SizeInfo: See CommonSys::LBEepSec for details.
 *
*/
#include "config/infrastructures/InfrastrucSupport/loadboard/LBEepSec.h"

namespace LTXC {
namespace Diamond {

class LBEepSec : public CommonSys::LBEepSec {

public:

	virtual ~LBEepSec();

protected: // Only defineable by sub-class.
	LBEepSec(CommonSys::LBEepSec::SecType t, Core::HwEeprom&, unsigned int addr, unsigned int size);

private: // Disallow copies of any kind.
	LBEepSec(const LBEepSec&);
	LBEepSec &operator=(const LBEepSec&);

}; // end class Diamond::LBEepSec

//------------------------------------------------------

class LBEepScratchSec : public LBEepSec {
public:
	LBEepScratchSec(Core::HwEeprom&);
	~LBEepScratchSec();


private: // Disallow copies of any kind.
	LBEepScratchSec(const LBEepScratchSec&);
	LBEepScratchSec &operator=(const LBEepScratchSec&);
};

//------------------------------------------------------

class LBEepIdSec : public LBEepSec {
public:
	LBEepIdSec(Core::HwEeprom&);
	~LBEepIdSec();


private: // Disallow copies of any kind.
	LBEepIdSec(const LBEepIdSec&);
	LBEepIdSec &operator=(const LBEepIdSec&);
};

//------------------------------------------------------

class LBEepUserSec : public LBEepSec {
public:
	LBEepUserSec(Core::HwEeprom&);
	~LBEepUserSec();


private: // Disallow copies of any kind.
	LBEepUserSec(const LBEepUserSec&);
	LBEepUserSec &operator=(const LBEepUserSec&);
};

//------------------------------------------------------

class LBEepHistSec : public LBEepSec {
public:
	LBEepHistSec(Core::HwEeprom&);
	~LBEepHistSec();


private: // Disallow copies of any kind.
	LBEepHistSec(const LBEepHistSec&);
	LBEepHistSec &operator=(const LBEepHistSec&);
};

//------------------------------------------------------

class LBEepCalSec : public LBEepSec {
public:
	LBEepCalSec(Core::HwEeprom&);
	~LBEepCalSec();
	

private: // Disallow copies of any kind.
	LBEepCalSec(const LBEepCalSec&);
	LBEepCalSec &operator=(const LBEepCalSec&);
};

} // end namespace Diamond
} // end namespace LTXC
