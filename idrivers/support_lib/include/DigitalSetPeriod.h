#pragma once
/*************************************************************************\
* (c) Copyright 2014-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "cosmlib/exception/BaseException.h"
#include <sstream>

// DCV is not nested inside namespace LTXC for consistency: previous
// developers didn't do it that way.
namespace DCV {
	enum msyncEnum {
		moonMsync,
		patStartMsync,
	};
};

namespace DCV {
	COSMOS_DEFINE_EXCEPTION(FlatLineException,    LTXC::Cosmos::BaseException)
};

namespace LTXC {

namespace Core {
	class HWContext;    // forward
	class Register;
	class RegisterBus;
};

  class DigitalSetPeriod {
  public:
		// This function is similar to setPeriod (above), but only sets the clock
		// period / frequency, and does not perform moon alignment.  This is
		// useful for setting up multiple instrument types, where everything must
		// be done one step at a time.
		virtual unsigned int setClockPeriod(Core::HWContext &hwc, unsigned numUI, double baseUI, unsigned repDecRate = 0) = 0;

		// Set the pattern start delay per instrument type.  LSB weight may vary
		// per instrument type.
		virtual void setStartDelay(Core::HWContext &hwc, int delay) = 0;

		// Sets the fundamental period for the specified digital boards.
		// Both setPeriod() and a Diag pattern file sequence block can specify a
		// period.  So, whichever API is called last wins, when it comes to
		// setting the period. 
		// For compatibility with multiple digital instruments, perod is specified
		// here as number of user intervals, and length of the base user interval
		// (in seconds).
		// Default repDecrate 0 indicates keep current rate.
		virtual void setPeriod(Core::HWContext &hwc, unsigned numUI, double baseUI, unsigned repDecRate = 0) = 0;

		// Determine the count values for moon_ref50 and moon_ddsm counters.
		//   Return values are integer counter values.
		virtual void getMoonCounts(
				const double ref50_per, const unsigned int seq_per,
				int &ref50_moon_cnt, int &seq_moon_cnt, int &moon_period) = 0;

		// Align the Sequencer clock to the 50 MHz reference clock from the
		// backplane, per the procedure specified in the MPT functional spec.
		virtual void initForMoonAlign(Core::HWContext &hwc, int ref50_moon_cnt,
			int seq_moon_cnt, int moon_period) {};
		virtual void moonAlignCoarse(unsigned const period, Core::HWContext &hwc, int moon_period) {};
		virtual void moonAlignFine(unsigned const period, Core::HWContext &hwc, int moon_period) {};

		// Program TX / RX timing cal values (AKA bit cell alignment) into the
		// hardware.
		virtual void loadBitCellAlignment(unsigned const period, Core::HWContext &hwc) {};

		// Enable Msync from EVS to all participating boards.
		virtual void enableMsync(Core::HWContext &hwc, DCV::msyncEnum msyncType, bool enable) = 0;

		virtual void cleanup(Core::HWContext &hwc) {};

  public:
    DigitalSetPeriod() {};
    virtual ~DigitalSetPeriod() {};

	private:
    // Disallow copies of any kind.
    DigitalSetPeriod(DigitalSetPeriod const &) {};
    DigitalSetPeriod &operator=(DigitalSetPeriod const &) {return (*this);};
  };
}

