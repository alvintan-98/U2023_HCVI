#pragma once
/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

/*! @file
 *
 *   Tcal_FB_DAC.h
 *   Specialized Instrument-specific Fingercards (for Mainstreet)
 *
*/
#include "config/infrastructures/InfrastrucSupport/loadboard/FingerChickletModule.h"   // for FingerChickletModule

#include <vector>                                                         // for std::vector

namespace LTXC {
namespace Phoenix {

// TODO: Should this inherit from Core::Dac?  (Is there such as a thing?)
// If so, how do we load it?

//------------------------------------------------------
// Register definitions for the Tcal_FB_DAC
//
// All registers are 16-bits; unmentioned bits are reserved
// This enum includes both register addresses and bit-field masks.

enum {
	CODE_LOAD		= 0xA0,	// address for DAC code p. 23
	ENABLE_REF		= 0x2D,	//  == 45. REF for Drive Pin, Always On, Ref Mode @ 2.5 V.
};

class Tcal_FB_DAC
{
private:
	Core::I2C_Bus        &_i2c;
	int                   _chipId;
	Core::I2C_Bus::Speed  _speed;

public:
	typedef unsigned char REG_ADDR_TYPE;
	typedef unsigned short REG_VALUE_TYPE;

	Tcal_FB_DAC(Core::I2C_Bus &i2c, int chipId, Core::I2C_Bus::Speed speed);
	virtual ~Tcal_FB_DAC() {};

	// TODO: What address does the DAC respond to?
	int getI2cBaseAddr() const { return 0x40; };

//	int     getId()  const { return _chipId; }
//	Core::I2C_Bus::Speed getSpeed()  const { return _speed; }
//	void setSpeed(Core::I2C_Bus::Speed s) { _speed=s; }
	bool isAvailable(Core::HWContext&) const; // True if DAC responds to I2C address query

	void writeReg(Core::HWContext &hwc, REG_ADDR_TYPE regSel, REG_VALUE_TYPE regValue);
	void readReg(Core::HWContext &hwc, REG_ADDR_TYPE regSel, REG_VALUE_TYPE &regValue);
	// this version of write does not do a Mutex lock nor it does I2c Init and disable.
	void writeI2cDirect(Core::HWContext& hwc, REG_ADDR_TYPE regSel, REG_VALUE_TYPE regValue);

}; // end class Tcal_FB_DAC

}; // end namespace Phoenix
}; // end namespace LTXC
