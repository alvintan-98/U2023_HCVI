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
 *   GX1_TcalFB.h
 *   Specialized Instrument-specific GX1 Fingercard, used only on Mainstreet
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
namespace PHX_GX1 {

// GX1_TcalFB is dervived from the basic FingerCard Module (FingerChickletModule)
// It provides access to the on-board FPGA, which contains the counters and controls the relay,
// and to the on-board ADC which provides the comparator voltage.
// Since there is one fingerboard for each slot, this is NOT a singleton;
// and it does not have an "m_instance" member.
class GX1_TcalFB : public CommonSys::FingerChickletModule
{
	Core::I2C_Bus &_i2c;
	LTXC::Phoenix::Tcal_FB_FPGA _tcal_fpga;
	LTXC::Phoenix::Tcal_FB_DAC _tcal_dac;
	// Note: GX1 does not have caldata.
	// TODO: find or create a class definition for the MAX5805A ADC, near the other I2C's in lc-comp
	// TODO: add the ADC at device-select 26 (i2c_addr 0x34)
	// TODO: initialize the ADC's "REF" register (2.0/2.5/4.1V) as a parameter to the ADC constructor
public:
	GX1_TcalFB(CommonSys::LoadBoard &par, const std::string& name, Core::I2C_Bus& i2c, int devId);

public:
	virtual ~GX1_TcalFB() {};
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
	//                 GX1 uses all 12 of them
	// Returns true on success
	bool readCounters(Core::HWContext &hwc, std::vector<unsigned short > &counterValues);
	
	bool readSingleCounter(Core::HWContext &hwc, unsigned short &counterValue, size_t counterNum);

	// connectPhaseDetector() - controls the relay to the Mainstreet phase detector.
	// Used in Slot-to-Slot cal.
	// Returns true on success
	bool connectPhaseDetector(Core::HWContext &hwc, bool closed);

	// Note: GX1 does not have caldata, however, if it did, there would be an access method here.

	// setDAC_ReferenceLevel() - set the comparator's DAC level to 2.5V.
	// Returns true on success
	bool setDAC_ReferenceLevel(Core::HWContext & hwc);

	// setComparatorLevel() - set the comparator level on the FB's DAC source to its comparators
	// Returns true on success
	bool setComparatorLevel(Core::HWContext & hwc, double voltage);

	// instance(slot)
	//   Get pre-existing instance of this object based on slot number.
	static GX1_TcalFB *instance(int slotNum);

	// See if the DAC on the FB is available.
	bool isDAC_Available(Core::HWContext & hwc);

	// See if the FPGA on the FB is available.
	bool isFPGA_Available(Core::HWContext & hwc);
//-----------------------------------------------------------------------------
	
private: // Disallow copies of any kind.
	GX1_TcalFB();
	GX1_TcalFB(const GX1_TcalFB&);
	GX1_TcalFB &operator=(const GX1_TcalFB&);

}; // end class GX1_TcalFB

}; // end namespace Phoenix
}; // end namespace LTXC
