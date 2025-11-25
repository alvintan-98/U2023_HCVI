#pragma once
/*************************************************************************\
* (c) Copyright 2013-2013, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "support_lib/include/DigitalSetPeriod.h"

namespace LTXC {

namespace Core {
	class HWContext;   // forward
};

  class D96SetPeriod : public DigitalSetPeriod {
	// This group of methods is inherited from the base class.
  public:
    static D96SetPeriod *instance();

		// This function is similar to setPeriod (below), but only sets the clock
		// period / frequency, and does not perform moon alignment.  This is
		// useful for setting up multiple instrument types, where everything must
		// be done one step at a time.
		virtual unsigned int setClockPeriod(Core::HWContext &hwc, unsigned numUI, double baseUI, unsigned repDecRate=0);

		// Set the pattern start delay per instrument type.  LSB weight For DPIN96
		// is 10 nsec.
		virtual void setStartDelay(Core::HWContext &hwc, int delay);

		// Sets the fundamental period for the specified MP1 boards.
		//  Default rate 0 indicates keep current rate.
		virtual void setPeriod(Core::HWContext &hwc, unsigned numUI, double baseUI, unsigned repDecRate=0);

		// Determine the count values for moon_ref50 and moon_ddsm counters.
		// Dpin96 has no sequencer moon counter (AKA DDS moon counter), but the
		// function signature must conform to the base class.
		//   Return values are integer counter values.
		virtual void getMoonCounts(
				const double ref50_per, const unsigned int seq_per,
				int &ref50_moon_cnt, int &seq_moon_cnt, int &moon_period);
		virtual void initForMoonAlign(Core::HWContext &hwc, int ref50_moon_cnt,
			int seq_moon_cnt, int moon_period);

		virtual void enableMsync(Core::HWContext &hwc, DCV::msyncEnum msyncType, bool enable);

		// Generate Msync from EVS to all participating DPIN96 boards.
		void msync(Core::HWContext &hwc);
	public:

		// These functions are no-op for DPIN96, but are present to conform to
		// with other instruments.
		virtual void moonAlignCoarse(unsigned const period, Core::HWContext &hwc, int moon_period) {} ;
		virtual void moonAlignFine(unsigned const period, Core::HWContext &hwc, int moon_period) {} ;
		virtual void loadBitCellAlignment(unsigned const period, Core::HWContext &hwc) {} ;
		virtual void cleanup(Core::HWContext &hwc) {} ;

  private:
    static D96SetPeriod *_instance;

    // Singleton constructor is private.
    D96SetPeriod();
    ~D96SetPeriod();

    // Disallow copies of any kind.
    D96SetPeriod(D96SetPeriod const &);
    D96SetPeriod &operator=(D96SetPeriod const &);
  };
}

