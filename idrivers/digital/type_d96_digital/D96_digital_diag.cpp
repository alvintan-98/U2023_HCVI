///////////////////////////////////////////////////////
// DPIN96 physical driver properties for diags.
///////////////////////////////////////////////////////

// .h is intentionally a non self contained (see comment in .h)
// and requires prior necessary inclusions.
#include "UTLDMDHelpers.h" // including UnisonDriver.h
#include "D96_digital.h"
#include "dev/UTLDigitalSupport.h"
#include "testerbus/manager/TesterBusIf.h"
#include "support_lib/d96_digital/D96SetPeriod.h"

#include "testerbus/manager/ThreadInfo.h"

using namespace LTXC;

namespace {
	// Moon period, in nanosec.  This value is set by D96_PR_PRE_MOON_SETUP,
	// and used by other moon-related properties.
	int moon_period(0);   // in nanosec
	// DPIN96 sequencer period, in units of nanoseconds.  This value is set by
	// D96_PR_PRE_MOON_SETUP, and used by other moon-related properties.
	unsigned int d96SeqPeriod;
}

/////////////////////// Set Period & Moon Alignment/////////////////////////
class DPIN96_PR_PRE_MOON_SETUP : public UTL_PROPERTY_STRUCT_PINML
{
	public:
     DPIN96_PR_PRE_MOON_SETUP() : 
      UTL_PROPERTY_STRUCT_PINML(UTL::DIGITAL_PR_PRE_MOON_SETUP,  // generic driver property id
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
													 UTL_PROPERTY_WITHOUT_VALIDATE |
													 UTL_PROPERTY_WITHOUT_GLOBAL_SS |
													 UTL_PROPERTY_WITHOUT_LOCAL_SS )) {
    }
    virtual ~DPIN96_PR_PRE_MOON_SETUP() {}
    void Write(const utl_IPinML& pins, UTL_GENERIC_STRUCT const & value);
};

namespace {
	DPIN96_PR_PRE_MOON_SETUP *d96_pr_pre_moon_setup = 0;
}

// This property is responsible for all DPIN96 setPeriod activities leading up to
// the global Msync.  This includes:
//   Set the DDS clock period
//   Load TX/RX bit cell alignment cal values
//   Load the moon counters
//   Enable receipt of Msync event
void DPIN96_PR_PRE_MOON_SETUP::Write(const utl_IPinML& pins, UTL_GENERIC_STRUCT const & value)
{
  DiagPeriodInfo const & val(static_cast<DiagPeriodInfo const &>(value));
	const Core::Resource rsrcs(pins.GetFilteredTesterBusResource());
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::HWContext::ResourcePusher pushit(hwc, rsrcs);
	// Moon Ref50 period in nsec.  This is really a 100 MHz clock.
	const double ref50_period = 10.0;

	if (val.task == DIAG_PERIOD_GET_MOON_COUNTS) {
		// Nothing to be done for task DIAG_PERIOD_GET_MOON_COUNTS for DPIN96.
		// The moon counter values are obtained from the MP1 driver.
		return;
	}

	// task == DIAG_PERIOD_INIT_MOON:
	// The D96 support lib has the code that does the actual programming of hdw.
	D96SetPeriod *d96Per = D96SetPeriod::instance();
	d96SeqPeriod = d96Per->setClockPeriod(hwc,
		val.numUI.GetScalarValue(), val.baseUI.GetScalarValue());
	d96Per->loadBitCellAlignment(d96SeqPeriod, hwc);
	// The MP1 driver has filled in the struct members for ref50 moon count, and
	// seq moon count is N/A for DPIN96.
	int moon_period = ref50_period * val.ref50MoonCount.GetScalarValue();
	d96Per->initForMoonAlign(hwc, val.ref50MoonCount.GetScalarValue(),
		val.SeqDdsMoonCount.GetScalarValue(), moon_period);
	d96Per->enableMsync(hwc, DCV::moonMsync, true);
}

class DPIN96_PR_SET_MOON_PERIOD : public UTL_PROPERTY_STRUCT_PINML
{
	public:
     DPIN96_PR_SET_MOON_PERIOD() : 
      UTL_PROPERTY_STRUCT_PINML(UTL::DIGITAL_PR_SET_MOON_PERIOD_GLOBAL,  // generic driver property id
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
													 UTL_PROPERTY_WITHOUT_VALIDATE |
													 UTL_PROPERTY_WITHOUT_GLOBAL_SS |
													 UTL_PROPERTY_WITHOUT_LOCAL_SS )) {
    }
    virtual ~DPIN96_PR_SET_MOON_PERIOD() {}
    void Write(const utl_IPinML& pins, UTL_GENERIC_STRUCT const & value);
};

// This property sets the moon period without changing DUT period.
// Since this property simply calls another exising DPIN96 driver property, why
// create a new property at all?  The answer is, because other drivers
// (notably MP1) do not handle it the same way, so every driver needs a
// distinct property for setting the moon period.
void DPIN96_PR_SET_MOON_PERIOD::Write(const utl_IPinML& pins, UTL_GENERIC_STRUCT const & value)
{
	d96_pr_pre_moon_setup->Write(pins,value);
}

class DPIN96_PR_MOON_ALIGN : public UTL_PROPERTY_STRUCT_PINML
{
	public:
     DPIN96_PR_MOON_ALIGN() : 
      UTL_PROPERTY_STRUCT_PINML(UTL::DIGITAL_PR_MOON_ALIGN,  // generic driver property id
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
													 UTL_PROPERTY_WITHOUT_VALIDATE |
													 UTL_PROPERTY_WITHOUT_GLOBAL_SS |
													 UTL_PROPERTY_WITHOUT_LOCAL_SS )) {
    }
    virtual ~DPIN96_PR_MOON_ALIGN() {}
    void Write(const utl_IPinML& pins, UTL_GENERIC_STRUCT const & value);
};

// This property is responsible for DPIN96 moon alignment.  It should be
// called after the global Msync event.
// While there is no actual moon alignment required for the DPIN96 hardware,
// the property exists for compatibility with other digital instrument
// drivers, so the global_phx_digital driver can process all digital pins the
// same way.
void DPIN96_PR_MOON_ALIGN::Write(const utl_IPinML& pins, UTL_GENERIC_STRUCT const & value)
{
  DiagPeriodInfo const & val(static_cast<DiagPeriodInfo const &>(value));
	const Core::Resource rsrcs(pins.GetFilteredTesterBusResource());
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::HWContext::ResourcePusher pushit(hwc, rsrcs);

	D96SetPeriod *d96Per = D96SetPeriod::instance();
	d96Per->moonAlignCoarse(d96SeqPeriod, hwc, moon_period);
	d96Per->moonAlignFine(d96SeqPeriod, hwc, moon_period);
}

class DPIN96_PR_POST_MOON_CLEANUP : public UTL_PROPERTY_STRUCT_PINML
{
	public:
     DPIN96_PR_POST_MOON_CLEANUP() : 
      UTL_PROPERTY_STRUCT_PINML(UTL::DIGITAL_PR_POST_MOON_CLEANUP,  // generic driver property id
                                (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
													 UTL_PROPERTY_WITHOUT_VALIDATE |
													 UTL_PROPERTY_WITHOUT_GLOBAL_SS |
													 UTL_PROPERTY_WITHOUT_LOCAL_SS )) {
    }
    virtual ~DPIN96_PR_POST_MOON_CLEANUP() {}
    void Write(const utl_IPinML& pins, UTL_GENERIC_STRUCT const & value);
};

// This property is responsible for any DPIN96 cleanup tasks (e.g. disabling
// Msync) that occur after moon alignment.
void DPIN96_PR_POST_MOON_CLEANUP::Write(const utl_IPinML& pins, UTL_GENERIC_STRUCT const & value)
{
  DiagPeriodInfo const & val(static_cast<DiagPeriodInfo const &>(value));
	const Core::Resource rsrcs(pins.GetFilteredTesterBusResource());
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::HWContext::ResourcePusher pushit(hwc, rsrcs);

	D96SetPeriod *d96Per = D96SetPeriod::instance();
	d96Per->cleanup(hwc);
	// As of CPID 1.2.22, a second Msync to setup for pattern start is not
	// necessary.
}
/////////////////////// End Set Period & Moon Alignment/////////////////////////

void DIGITAL_D96_DRIVER::InitializeDiags()
{
  // Make sure you only register diag properties in the physical driver when
  // the diag generic driver is loaded (registration will fail if the apps
  // driver is loaded instead). 
  if (UTL_DRIVER_MANAGER::GetDriverManager()->GetDriverType(GetGenericName()) != UTL_DRIVER_TYPE_GENERIC_DIAG)
    return;

	// This group of properties is related to SetPeriod and moon alignment.
	RegisterProperty(d96_pr_pre_moon_setup = new DPIN96_PR_PRE_MOON_SETUP());
	RegisterProperty(new DPIN96_PR_MOON_ALIGN());
	RegisterProperty(new DPIN96_PR_POST_MOON_CLEANUP());
	RegisterProperty(new DPIN96_PR_SET_MOON_PERIOD());
}

