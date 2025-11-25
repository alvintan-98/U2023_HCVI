/*************************************************************************\
* (c) Copyright 2014-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "mp_digital.h"
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"
#include "config/phx_mp1/MP1BoardCalData.h"
#include "dev/UTLDigitalSupport.h"
#include "support_lib/mp_digital/diag/patternLoader/MP1SetPeriod.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "UnisonDriver.h"


using namespace LTXC;

namespace {
	// MP1 moon period, in nanosec.  This value is set by MP1_PR_PRE_MOON_SETUP,
	// and used by other moon-related properties.
	int moon_period(0);   // in nanosec
	// MP1 sequencer period, in units of 1/10 femtosecond.  This value is set by
	// MP1_PR_PRE_MOON_SETUP, and used by other moon-related properties.
	unsigned int mp1SeqPeriod;
};


/////////////////////// Set Period & Moon Alignment/////////////////////////
class MP1_PR_PRE_MOON_SETUP : public UTL_PROPERTY_STRUCT_PINML
{
	public:
     MP1_PR_PRE_MOON_SETUP() : 
      UTL_PROPERTY_STRUCT_PINML(UTL::DIGITAL_PR_PRE_MOON_SETUP,  // generic driver property id
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
													 UTL_PROPERTY_WITHOUT_VALIDATE |
													 UTL_PROPERTY_WITHOUT_GLOBAL_SS |
													 UTL_PROPERTY_WITHOUT_LOCAL_SS )) {
    }
    virtual ~MP1_PR_PRE_MOON_SETUP() {}
    void Write(const utl_IPinML& pins, UTL_GENERIC_STRUCT const & value);
};

// This property is responsible for all MP1 setPeriod activities leading up to
// the global Msync.  This includes:
//   Set the DDS clock period
//   Load TX/RX bit cell alignment cal values
//   Load the moon counters
//   Enable receipt of Msync event
void MP1_PR_PRE_MOON_SETUP::Write(const utl_IPinML& pins, UTL_GENERIC_STRUCT const & value)
{
	MP1SetPeriod *mp1Per = MP1SetPeriod::instance();

	DiagPeriodInfo const & constval(static_cast<DiagPeriodInfo const &>(value));
	DiagPeriodInfo & val(const_cast<DiagPeriodInfo &>(constval));
	const Core::Resource rsrcs(pins.GetFilteredTesterBusResource());
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::HWContext::ResourcePusher pushit(hwc, rsrcs);
	// Moon Ref50 period in nsec.  The MP1 bit charts refer to this register as
	// TGEN_MOON_REF50_CNT, but it really counts at 100 MHz (period = 10 nsec).
	const double ref50_period = 10.0;
	
	static int ref50_moon_cnt(0);
	static int seq_moon_cnt(0);
	if (val.task == DIAG_PERIOD_GET_MOON_COUNTS) {
		mp1SeqPeriod = mp1Per->calcSeqPeriod(val.numUI.GetScalarValue(),
			val.baseUI.GetScalarValue());
		mp1Per->getMoonCounts(ref50_period, mp1SeqPeriod, ref50_moon_cnt, seq_moon_cnt, moon_period);
		val.ref50MoonCount  = ref50_moon_cnt;
		val.SeqDdsMoonCount = seq_moon_cnt;
		// If the caller wants only the moon counter values, then stop here.
		return;
	}
	else {
		// val.task == DIAG_PERIOD_INIT_MOON:
		// The MP1 support lib has the code that does the actual programming of hdw.
		if (mp1Per->doPipeAlign(hwc)) {
			// Setup for Pipe Stage alignment
			mp1Per->setTxClockDivider(hwc, 8);
		}
		mp1SeqPeriod = mp1Per->setClockPeriod(hwc,
			val.numUI.GetScalarValue(), val.baseUI.GetScalarValue());
		mp1Per->loadBitCellAlignment(mp1SeqPeriod, hwc);
		mp1Per->initForMoonAlign(hwc, ref50_moon_cnt, seq_moon_cnt, moon_period);
		mp1Per->enableMsync(hwc, DCV::moonMsync, true);
	}
}

class MP1_PR_SET_MOON_PERIOD : public UTL_PROPERTY_STRUCT_PINML
{
	public:
     MP1_PR_SET_MOON_PERIOD() : 
      UTL_PROPERTY_STRUCT_PINML(UTL::DIGITAL_PR_SET_MOON_PERIOD_GLOBAL,  // generic driver property id
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
													 UTL_PROPERTY_WITHOUT_VALIDATE |
													 UTL_PROPERTY_WITHOUT_GLOBAL_SS |
													 UTL_PROPERTY_WITHOUT_LOCAL_SS )) {
    }
    virtual ~MP1_PR_SET_MOON_PERIOD() {}
    void Write(const utl_IPinML& pins, UTL_GENERIC_STRUCT const & value);
};

void MP1_PR_SET_MOON_PERIOD::Write(const utl_IPinML& pins, UTL_GENERIC_STRUCT const & value)
{
	// Do nothing -- property not implemented for MP1.
}

class MP1_PR_MOON_ALIGN : public UTL_PROPERTY_STRUCT_PINML
{
	public:
     MP1_PR_MOON_ALIGN() : 
      UTL_PROPERTY_STRUCT_PINML(UTL::DIGITAL_PR_MOON_ALIGN,  // generic driver property id
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
													 UTL_PROPERTY_WITHOUT_VALIDATE |
													 UTL_PROPERTY_WITHOUT_GLOBAL_SS |
													 UTL_PROPERTY_WITHOUT_LOCAL_SS )) {
    }
    virtual ~MP1_PR_MOON_ALIGN() {}
    void Write(const utl_IPinML& pins, UTL_GENERIC_STRUCT const & value);
};

// This property is responsible for MP1 moon alignment, coarse and fine.  It
// should be called after the global Msync event.
void MP1_PR_MOON_ALIGN::Write(const utl_IPinML& pins, UTL_GENERIC_STRUCT const & value)
{
	MP1SetPeriod *mp1Per = MP1SetPeriod::instance();

  DiagPeriodInfo const & val(static_cast<DiagPeriodInfo const &>(value));
	const Core::Resource rsrcs(pins.GetFilteredTesterBusResource());
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::HWContext::ResourcePusher pushit(hwc, rsrcs);

	mp1Per->moonAlignCoarse(mp1SeqPeriod, hwc, moon_period);
	mp1Per->moonAlignFine(mp1SeqPeriod, hwc, moon_period);

}

class MP1_PR_POST_MOON_CLEANUP : public UTL_PROPERTY_STRUCT_PINML
{
	public:
     MP1_PR_POST_MOON_CLEANUP() : 
      UTL_PROPERTY_STRUCT_PINML(UTL::DIGITAL_PR_POST_MOON_CLEANUP,  // generic driver property id
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
													 UTL_PROPERTY_WITHOUT_VALIDATE |
													 UTL_PROPERTY_WITHOUT_GLOBAL_SS |
													 UTL_PROPERTY_WITHOUT_LOCAL_SS )) {
    }
    virtual ~MP1_PR_POST_MOON_CLEANUP() {}
    void Write(const utl_IPinML& pins, UTL_GENERIC_STRUCT const & value);
};

// This property is responsible for any MP1 cleanup tasks (e.g. disabling
// Msync) that occur after moon alignment.
void MP1_PR_POST_MOON_CLEANUP::Write(const utl_IPinML& pins, UTL_GENERIC_STRUCT const & value)
{
	MP1SetPeriod *mp1Per = MP1SetPeriod::instance();

  DiagPeriodInfo const & val(static_cast<DiagPeriodInfo const &>(value));
	const Core::Resource rsrcs(pins.GetFilteredTesterBusResource());
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::HWContext::ResourcePusher pushit(hwc, rsrcs);

	mp1Per->enableMsync(hwc, DCV::moonMsync, false);
	mp1Per->disablePhaseAdjustLoop(hwc);

	mp1Per->cleanup(hwc);
	// As of MPAT 1.4.18, a second Msync to setup for pattern start is no longer
	// necessary.
	if (mp1Per->doPipeAlign(hwc)) {
		// Main part of Pipe Stage alignment.
		double freq = mp1SeqPeriod * 10e-17; // Convert 1/10 fsec to seconds
		freq = (1.0/freq) * 8;
		mp1Per->rxPipeAlignment(hwc, freq);
		mp1Per->txPipeAlignment(hwc, freq);
	}
}
/////////////////////// End Set Period & Moon Alignment /////////////////////////

void MP_DIGITAL_DRIVER::InitializeDiags()
{
  // Make sure you only register diag properties in the physical driver when
  // the diag generic driver is loaded (registration will fail if the apps
  // driver is loaded instead). 
  if (UTL_DRIVER_MANAGER::GetDriverManager()->GetDriverType(GetGenericName()) != UTL_DRIVER_TYPE_GENERIC_DIAG)
    return;

	// This group of properties is related to SetPeriod and moon alignment.
	RegisterProperty(new MP1_PR_PRE_MOON_SETUP());
	RegisterProperty(new MP1_PR_MOON_ALIGN());
	RegisterProperty(new MP1_PR_POST_MOON_CLEANUP());
	RegisterProperty(new MP1_PR_SET_MOON_PERIOD());

}

