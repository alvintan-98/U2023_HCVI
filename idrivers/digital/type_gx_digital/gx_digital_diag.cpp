///////////////////////////////////////////////////////
// GX1 physical driver properties for diags.
///////////////////////////////////////////////////////

#include "gx_digital.h"
#include "dev/UTLDigitalSupport.h"
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "UnisonDriver.h"

using namespace LTXC;

namespace {
	// Moon period, in nanosec.  This value is set by GX_PR_PRE_MOON_SETUP,
	// and used by other moon-related properties.
	int moon_period(1000);   // in nanosec.  Default = 1.0 usec

}

/////////////////////// Set Period & Moon Alignment/////////////////////////
class GX_PR_PRE_MOON_SETUP : public UTL_PROPERTY_STRUCT_PINML
{
	public:
		GX_PR_PRE_MOON_SETUP() : 
			UTL_PROPERTY_STRUCT_PINML(UTL::DIGITAL_PR_PRE_MOON_SETUP,  // generic driver property id
																(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
				UTL_PROPERTY_WITHOUT_VALIDATE |
				UTL_PROPERTY_WITHOUT_GLOBAL_SS |
				UTL_PROPERTY_WITHOUT_LOCAL_SS )) {
    }
    virtual ~GX_PR_PRE_MOON_SETUP() {}
    void Write(const utl_IPinML& pins, UTL_GENERIC_STRUCT const & value);
};
namespace {
	GX_PR_PRE_MOON_SETUP *gx_pr_pre_moon_setup = 0;
}

// This property is responsible for all GX1 setPeriod activities leading up to
// the global Msync.  This includes:
//   Set the clock period
//   Load the moon counters
//   Enable receipt of Msync event
void GX_PR_PRE_MOON_SETUP::Write(const utl_IPinML& pins, UTL_GENERIC_STRUCT const & value)
{
  DiagPeriodInfo const & val(static_cast<DiagPeriodInfo const &>(value));
	const Core::Resource rsrcs(pins.GetFilteredTesterBusResource());
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());
	Core::HWContext::ResourcePusher pushit(hwc, rsrcs);
	// Moon Ref50 period in nsec.  This is really a 100 MHz clock.
	//const double ref50_period = 10.0;
	using namespace LTXC::PHX_GX1::SEG1::STG;

	if (val.task == DIAG_PERIOD_GET_MOON_COUNTS) {
		// Nothing to be done for task DIAG_PERIOD_GET_MOON_COUNTS for GX1.
		// The moon counter values are obtained from the MP1 driver.
		return;
	}

	// task == DIAG_PERIOD_INIT_MOON:
	// No need to set the clock period (tester period) for GX1.  Period varies
	// on a per-vector basis, and is not related to moon period.
	// The MP1 driver will supply the data for ref50 moon count, and seq moon
	// count is N/A for GX1.
  //	int moon_period = ref50_period * val.ref50MoonCount.GetScalarValue();


	int wrDat = ( val.ref50MoonCount.GetScalarValue()) - 1;	 // e.g. wrDat==99 gives moon period 1000 nsec

  for (Core::SegmentRsrcIter segItr(rsrcs); !segItr.atEnd(); ++segItr){
    reg.setResource(*segItr); 

    reg.write(MOON_REF50_CNT, MOON_REF50_CNT_CVAL_WE | wrDat);
    // The moon counter reset is enabled in GX1Events.cpp (doCpuPreAction).
    // The Msync event (the actual reset) originates in property
    // PHX_PR_SET_PERIOD, and eventually generates in EvsEventHandler.cpp
    // "pre-moon" setup code.

  }

}

class GX_PR_SET_MOON_PERIOD : public UTL_PROPERTY_STRUCT_PINML
{
	public:
		GX_PR_SET_MOON_PERIOD() : 
			UTL_PROPERTY_STRUCT_PINML(UTL::DIGITAL_PR_SET_MOON_PERIOD_GLOBAL,  // generic driver property id
																(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
				UTL_PROPERTY_WITHOUT_VALIDATE |
				UTL_PROPERTY_WITHOUT_GLOBAL_SS |
				UTL_PROPERTY_WITHOUT_LOCAL_SS )) {
    }
    virtual ~GX_PR_SET_MOON_PERIOD() {}
    void Write(const utl_IPinML& pins, UTL_GENERIC_STRUCT const & value);
};

// This property sets the moon period without changing DUT period.
// Since this property simply calls another exising GX driver property, why
// create a new property at all?  The answer is, because other drivers
// (notably MP1) do not handle it the same way, so every driver needs a
// distinct property for setting the moon period.
void GX_PR_SET_MOON_PERIOD::Write(const utl_IPinML& pins, UTL_GENERIC_STRUCT const & value)
{
	gx_pr_pre_moon_setup -> Write(pins, value);
}

class GX_PR_MOON_ALIGN : public UTL_PROPERTY_STRUCT_PINML
{
	public:
     GX_PR_MOON_ALIGN() : 
      UTL_PROPERTY_STRUCT_PINML(UTL::DIGITAL_PR_MOON_ALIGN,  // generic driver property id
				(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
				 UTL_PROPERTY_WITHOUT_VALIDATE |
				 UTL_PROPERTY_WITHOUT_GLOBAL_SS |
				 UTL_PROPERTY_WITHOUT_LOCAL_SS )) {
    }
    virtual ~GX_PR_MOON_ALIGN() {}
    void Write(const utl_IPinML& pins, UTL_GENERIC_STRUCT const & value);
};

// This property is responsible for GX1 moon alignment.  It should be
// called after the global Msync event.
// While there is no software moon alignment required for the GX1,
// the property exists for compatibility with other digital instrument
// drivers, so the global_phx_digital driver can process all digital pins the
// same way.
void GX_PR_MOON_ALIGN::Write(const utl_IPinML& pins, UTL_GENERIC_STRUCT const & value)
{
   // nothing to do here for GX1.
}

class GX_PR_POST_MOON_CLEANUP : public UTL_PROPERTY_STRUCT_PINML
{
	public:
		 GX_PR_POST_MOON_CLEANUP() : 
			UTL_PROPERTY_STRUCT_PINML(UTL::DIGITAL_PR_POST_MOON_CLEANUP,  // generic driver property id
				(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
				 UTL_PROPERTY_WITHOUT_VALIDATE |
				 UTL_PROPERTY_WITHOUT_GLOBAL_SS |
				 UTL_PROPERTY_WITHOUT_LOCAL_SS )) {
    }
    virtual ~GX_PR_POST_MOON_CLEANUP() {}
    void Write(const utl_IPinML& pins, UTL_GENERIC_STRUCT const & value);
};

// This property is responsible for any GX1 cleanup tasks (e.g. disabling
// Msync) that occur after moon alignment.
void GX_PR_POST_MOON_CLEANUP::Write(const utl_IPinML& pins, UTL_GENERIC_STRUCT const & value)
{
	// nothing to do here for GX1.
}
/////////////////////// End Set Period & Moon Alignment/////////////////////////


void GX_DIGITAL_DRIVER::InitializeDiags()
{
	// Make sure you only register diag properties in the physical driver when
	// the diag generic driver is loaded (registration will fail if the apps
	// driver is loaded instead). 
	if (UTL_DRIVER_MANAGER::GetDriverManager()->GetDriverType(GetGenericName()) != UTL_DRIVER_TYPE_GENERIC_DIAG)
		return;

	// This group of properties is related to SetPeriod and moon alignment.
	RegisterProperty(gx_pr_pre_moon_setup = new GX_PR_PRE_MOON_SETUP());
	RegisterProperty(new GX_PR_MOON_ALIGN());
	RegisterProperty(new GX_PR_POST_MOON_CLEANUP());
	RegisterProperty(new GX_PR_SET_MOON_PERIOD());
}

