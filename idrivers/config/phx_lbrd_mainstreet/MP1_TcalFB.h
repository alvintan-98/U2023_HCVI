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
 *   MP1_TcalFB.h
 *   Specialized Instrument-specific MP1 Fingercard, used only on Mainstreet
 *
*/
#include "config/phx_lbrd_mainstreet/Tcal_FB_FPGA.h"                                   // for Tcal_FB_FPGA
#include "core/instrument_generic/generic/IdEeprom.h"
#include "core/instrument_generic/testsupport/TestHydrant.h"

#include <vector>                       // for std::vector

namespace LTXC {
namespace PHX_MP1 {

// MP1_TcalFB is dervived from the basic FingerCard Module (FingerChickletModule)
// It provides access to the on-board FPGA, which contains the counters and controls the relay,
// and to the on-board ADC which provides the comparator voltage.
// Since there is one fingerboard for each slot, this is NOT a singleton;
// and it does not have an "m_instance" member.
class MP1_TcalFB : public CommonSys::FingerChickletModule
{
	Core::I2C_Bus &_i2c;
	LTXC::Phoenix::Tcal_FB_FPGA _tcal_fpga;
	// TODO: Add the CalData, and update the constructor to read it from the eeprom
	// TODO: find or create a class definition for the MAX5805A ADC, near the other I2C's in lc-comp
	// TODO: add the ADC at device-select 26 (i2c_addr 0x34)
	// TODO: initialize the ADC's "REF" register (2.0/2.5/4.1V) as a parameter to the ADC constructor
public:
	MP1_TcalFB(CommonSys::LoadBoard &par, const std::string& name, Core::I2C_Bus& i2c, int devId);

public:
	virtual ~MP1_TcalFB() {};
public:

	// resetSerial() - Stops counters, opens relay.
	// Called autolatically when the FB is mounted.
	void resetSerial(Core::HWContext& hwc);

	// startCounters() - start *all* the counters on an FB
	// Returns true on success
	bool startCounters(Core::HWContext &hwc, unsigned int terminalCount);

	// readCounters()
	// Parameter:
	//   numCounters : The FPGA has 12 counters
	//                 MP1 only uses 7
	// Returns true on success
	// TODO: Does this also return the main (terminal count) counter?
	bool readCounters(Core::HWContext &hwc, std::vector<unsigned short > &counterValues, size_t numCounters);
	bool readSingleCounter(Core::HWContext &hwc, unsigned short &counterValue, size_t counterNum);
	bool connectPhaseDetector(Core::HWContext &hwc, bool closed);

	// TODO: Do we need a method to get the CalData structure?
	// Will caldata be stored globally, like it is for instruments?

	// setComparatorLevel() - set the comparator level on the FB's ADC source to its comparators
	// Returns true on success
	// TODO: add a proper implementation to the method
	bool setComparatorLevel(Core::HWContext & hwc, double voltage);

	// instance(slot)
	//   Get pre-existing instance of this object based on slot number.
	static MP1_TcalFB *instance(int slotNum);

//-----------------------------------------------------------------------------
	
private: // Disallow copies of any kind.
	MP1_TcalFB();
	MP1_TcalFB(const MP1_TcalFB&);
	MP1_TcalFB &operator=(const MP1_TcalFB&);

}; // end class MP1_TcalFB

}; // end namespace Phoenix
}; // end namespace LTXC
