#pragma once
/*************************************************************************\
* (c) Copyright 2016-2016 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

/*! @file
 *
 *   DPS1_TcalFB.h
 *   Specialized Instrument-specific DPS1 Fingercard, used only on Mainstreet
 *
*/
#include "config/phx_lbrd_mainstreet/Tcal_FB_FPGA.h"                                   // for Tcal_FB_FPGA
#include "core/instrument_generic/generic/IdEeprom.h"
#include "core/instrument_generic/testsupport/TestHydrant.h"
#include "config/phx_lbrd_mainstreet/Tcal_FB_DAC.h"                                   // for Tcal_FB_DAC 
#include "core/instrument_generic/generic/IdEeprom.h"
#include "core/instrument_generic/testsupport/TestHydrant.h"

#include <vector>                       // for std::vector

namespace LTXC {
namespace PHX_DPS1 {

// DPS1_TcalFB is dervived from the basic FingerCard Module (FingerChickletModule)
// It provides access to the on-board FPGA, which contains the counters and controls the relay,
// and to the on-board ADC which provides the comparator voltage.
// Since there is one fingerboard for each slot, this is NOT a singleton;
// and it does not have an "m_instance" member.
class DPS1_TcalFB : public CommonSys::FingerChickletModule
{
	Core::I2C_Bus &_i2c;
	LTXC::Phoenix::Tcal_FB_FPGA _tcal_fpga;
	LTXC::Phoenix::Tcal_FB_DAC _tcal_dac;
public:
	DPS1_TcalFB(CommonSys::LoadBoard &par, const std::string& name, Core::I2C_Bus& i2c, int devId);

public:
	virtual ~DPS1_TcalFB() {};
public:

	// resetSerial() - Stops counters, opens relay.
	
	// Called autolatically when the FB is mounted.
	void resetSerial(Core::HWContext& hwc);

	// set the terminal counts
	void setTermCount(Core::HWContext& hwc, unsigned int terminalCount);

	// stop the counters
	void stopCounters(Core::HWContext& hwc);

	// startCounters() - start *all* the counters on an FB
	// Returns true on success
	bool startCounters(Core::HWContext &hwc);

	// readCounters()
	// Parameter:
	//   numCounters : The FPGA has 12 counters
	//                 DPS1 uses all 12 of them
	// Returns true on success
	bool readCounters(Core::HWContext &hwc, std::vector<unsigned short > &counterValues);
	
	bool readSingleCounter(Core::HWContext &hwc, unsigned short &counterValue, size_t counterNum);

	// connectPhaseDetector() - controls the relay to the Mainstreet phase detector.
	// Used in Slot-to-Slot cal.
	// Returns true on success
	bool connectPhaseDetector(Core::HWContext &hwc, bool closed);

	// Note: DPS1 does not have caldata, however, if it did, there would be an access method here.

	// setDAC_ReferenceLevel() - set the comparator's DAC level to 2.5V.
	// Returns true on success
	bool setDAC_ReferenceLevel(Core::HWContext & hwc);

	// setComparatorLevel() - set the comparator level on the FB's DAC source to its comparators
	// Returns true on success
	bool setComparatorLevel(Core::HWContext & hwc, double voltage);

	// instance(slot)
	//   Get pre-existing instance of this object based on slot number.
	static DPS1_TcalFB *instance(int slotNum);

	// See if the DAC on the FB is available.
	bool isDAC_Available(Core::HWContext & hwc);

	// See if the FPGA on the FB is available.
	bool isFPGA_Available(Core::HWContext & hwc);
//-----------------------------------------------------------------------------
	
private: // Disallow copies of any kind.
	DPS1_TcalFB();
	DPS1_TcalFB(const DPS1_TcalFB&);
	DPS1_TcalFB &operator=(const DPS1_TcalFB&);

}; // end class DPS1_TcalFB

}; // end namespace Phoenix
}; // end namespace LTXC
