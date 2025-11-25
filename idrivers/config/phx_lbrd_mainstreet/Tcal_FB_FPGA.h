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
 *   Tcal_FB_FPGA.h
 *   Specialized Instrument-specific Fingercards (for Mainstreet)
 *
*/
#include "config/infrastructures/InfrastrucSupport/loadboard/FingerChickletModule.h"   // for FingerChickletModule

#include <vector>                                                         // for std::vector

namespace LTXC {
namespace Phoenix {

// TODO: Should this inherit from Core::Fpga?
// If so, how do we load it?

//------------------------------------------------------
// Register definitions for the Tcal_FB_FPGA
//
// All registers are 16-bits; unmentioned bits are reserved
// This enum includes both register addresses and bit-field masks.

enum {
	COUNTER_CSR     = 0x00,
		// Bits of COUNTER_CSR:
		TERM_CNT_R      = 0x80,
		SLOT_CAL_RLY_WE = 0x20,
		SLOT_CAL_RLY    = 0x10,
		RST_CTRS_WE     = 0x08,
		RST_CTRS        = 0x04,
		ST_CTRS_WE      = 0x02,
		ST_CTRS         = 0x01,
	TERMINAL_COUNT  = 0x04,
		COUNT_MASK      = 0xFFF, // All counters are 12-bit, 4095 max value
	CYCLE_COUNT     = 0x08,
	COUNTER_COUNT0  = 0x0C,
	COUNTER_COUNT1  = 0x10,
	COUNTER_COUNT2  = 0x14,
	COUNTER_COUNT3  = 0x18,
	COUNTER_COUNT4  = 0x1C,
	COUNTER_COUNT5  = 0x20,
	COUNTER_COUNT6  = 0x24,
	COUNTER_COUNT7  = 0x28,
	COUNTER_COUNT8  = 0x2C,
	COUNTER_COUNT9  = 0x30,
	COUNTER_COUNT10 = 0x34,
	COUNTER_COUNT11 = 0x38,
	TCAL_DIAG       = 0x3C, // 16-bit do-nothing register; 0xFFFF max
	TCAL_FPGA_REV   = 0x40  // 8-bit rev in [7:0] 0xFF max
};

class Tcal_FB_FPGA
{
private:
	Core::I2C_Bus        &_i2c;
	int                   _chipId;
	Core::I2C_Bus::Speed  _speed;

public:
	typedef unsigned char REG_ADDR_TYPE;
	typedef unsigned short REG_VALUE_TYPE;

	Tcal_FB_FPGA(Core::I2C_Bus &i2c, int chipId, Core::I2C_Bus::Speed speed);
	virtual ~Tcal_FB_FPGA() {};

	// TODO: What address does the FPGA respond to?
	int getI2cBaseAddr() const { return 0x40; };

//	int     getId()  const { return _chipId; }
//	Core::I2C_Bus::Speed getSpeed()  const { return _speed; }
//	void setSpeed(Core::I2C_Bus::Speed s) { _speed=s; }
	bool isAvailable(Core::HWContext&) const; // True if FPGA responds to I2C address query

	void writeReg(Core::HWContext &hwc, REG_ADDR_TYPE regSel, REG_VALUE_TYPE regValue);
	void readReg(Core::HWContext &hwc, REG_ADDR_TYPE regSel, REG_VALUE_TYPE &regValue);
  
	void initI2c(Core::HWContext& hwc);
	void disableI2c(Core::HWContext& hwc);
	// this version of write does not do a Mutex lock nor it does I2c Init and disable.
	void writeI2cDirect(Core::HWContext& hwc, REG_ADDR_TYPE regSel, REG_VALUE_TYPE regValue);
	// this version of read does not do a Mutex lock nor it does I2c Init and disable.
	void readI2cDirect(Core::HWContext& hwc, REG_ADDR_TYPE regSel, REG_VALUE_TYPE &regValue);


}; // end class Tcal_FB_FPGA

}; // end namespace Phoenix
}; // end namespace LTXC
