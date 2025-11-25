// ***************************************************************************** 
// phx_digital_misc.cpp
// This is the physical driver for the misc functionality of the Phoenix digital. 
// ***************************************************************************** 

#include "UnisonDriver.h"
#include "phx_digital.h"
#include "dev/UTLDigitalSupport.h"
#include <time.h>

#include "support_lib/phx_digital/phx_event_folder_manager.h"
#include "support_lib/include/DigitalSetPeriod.h"
#include "testerbus/eventbus/EventFolder.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"

using namespace LTXC;
using namespace std;
// #define MP1_DEBUG

namespace {
#if defined(MP1_DEBUG)
   int showDebug(1);
#else
   int showDebug(0);
#endif

	UTL_PROPERTY_MANAGER *pMan = NULL;
};


// ***************************************************************************** 
// general service

static UTL_PROPERTY_DESCRIPTION GetUsageFlags(bool RD, bool WR, bool VL, bool DC, bool CO, bool WCC, bool RND)
{
    int ret = 0;
    if (RD == false)
        ret |= UTL_PROPERTY_WITHOUT_READ;
    if (WR == false)
        ret |= UTL_PROPERTY_WITHOUT_WRITE;
    if (VL == false)
        ret |= UTL_PROPERTY_WITHOUT_VALIDATE;
    if (CO)
    {
        ret |= UTL_PROPERTY_CACHE_ONLY;
    }
    else if (DC)
        ret |= UTL_PROPERTY_WITHOUT_CACHE;
    if (WCC)
        ret |= UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS;
    if (RND)
    	UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
						"The Round property method is no longer supported.",
						NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return UTL_PROPERTY_DESCRIPTION(ret);
}


// ***************************************************************************** 
// PHX_MC_DATA Property
// ***************************************************************************** 

                       
class PHX_MC_DATA : public  UTL_PROPERTY_STRUCT  
{
public:
    PHX_MC_DATA () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_MC_DATA,
                        GetUsageFlags(false, true, true, true, false, false, false)
                        )
    {
    }
                                                                                              
    void Write(const UTL_GENERIC_STRUCT & value);    
    bool Validate(const UTL_GENERIC_STRUCT& value) const;
};

void PHX_MC_DATA::Write(const UTL_GENERIC_STRUCT& value)
{
	pMan->WriteProperty(DIGITAL_PR_DT_MC_DATA, value);
       
    return;
}

bool PHX_MC_DATA::Validate(const UTL_GENERIC_STRUCT& value) const
{
	return pMan->ValidateProperty(DIGITAL_PR_DT_MC_DATA, value);
}


namespace {
  class PHX_PR_SET_PERIOD : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    PHX_PR_SET_PERIOD () :
      UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_SET_PERIOD_GLOBAL,
                                // Stored states (SS) are used in conjunction with the data sequencer; we don't need them for period control.
                                static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE)) {
    }
    virtual ~PHX_PR_SET_PERIOD() {}

    void trySetPeriod(utl_IPinML const &pins, DiagPeriodInfo const &value);
    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);
  };
};


// For internal use -- called only by PHX_PR_SET_PERIOD::Write
void PHX_PR_SET_PERIOD::trySetPeriod(utl_IPinML const &iPins, DiagPeriodInfo const &constval)
{
	DiagPeriodInfo &val(const_cast<DiagPeriodInfo &>(constval));
	const Core::Resource rsrcs(iPins.GetFilteredTesterBusResource());
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::HWContext::ResourcePusher pushit(hwc, rsrcs);
  LTXC::Cosmos::PooledString psMoonA("MoonAlign");

	// If there are no MP1 pins in the pin list, then the type_mp_digital driver
	// will not be called by the property manager, and the moon counts will not
	// be provided by that driver.  Set default values to cover that case.  The
	// default is 1 microsec, the minimum moon period.  The faster, the better.
	val.ref50MoonCount  = 100;     // 1 usec period for Ref50 moon count (system-wide)
	val.SeqDdsMoonCount = 0;       // Sequencer moon count applies only for MP1
	int const pgid = iPins.GetPgid();
	UTL::PinML const & pins = UTL_GetPinMLFromPgid(pgid);
	UTL_PIN2DRIVER_LIST currentDigitalDrivers;
	pMan->GetDrivers(DIGITAL_PR_PRE_MOON_SETUP, pins, currentDigitalDrivers);
	for (int i = 0; i < currentDigitalDrivers.size(); i++) {
		UTL_DRIVER *drv = currentDigitalDrivers[i].Driver;
		if (strcasestr(drv->GetDriverName(), "type_mp_digital") ) {
			// The MP1 physical driver specifies the ref50 moon count value that other
			// instruments (e.g. DPIN96, GX1) will use.  This is a little non-generic,
			// but is a lot less complicated than the generic approach, and this is the
			// same approach used by the system SW set period driver.
			val.task = DIAG_PERIOD_GET_MOON_COUNTS;
			pMan->WriteProperty(DIGITAL_PR_PRE_MOON_SETUP, pins, constval);
		}
	}

	// When calling a property in another driver (e.g. global_phx_digital calls
	// type_mp_digital), you must pass in the UTL::PinML.  The property manager
	// can dispatch property calls with utl_IPinML only to the current driver.
	val.task = DIAG_PERIOD_INIT_MOON;
	pMan->WriteProperty(DIGITAL_PR_PRE_MOON_SETUP, pins, constval);

	Core::EventFolder const *eventFolder = PhxEventFolderMgr::Instance()->registerDiagEventFolder();
	// Issue a MoonAlign event (Msync).  MoonAlign is only sent if the current
	// EventFolder has a MoonAlign event defined, which is only true if there
	// are pins in the associated PatternSetup which require MoonAlign.
	if (eventFolder->findMessage(psMoonA) != NULL) {
			eventFolder->getMessage(psMoonA).generateEvent(hwc);      // Send global MSync
			hwc.usDelay().wait();                                   // Wait for bus write.
	}
	PhxEventFolderMgr::Instance()->unregisterDiagEventFolder();
	eventFolder = 0;

	// No need to disable Msync; the enable bit it is cleared automatically upon
	// receipt of the event.

	// Do moon alignment for all participating digital boards.  Instruments
	// which do not need moon alignment must implement the property, but can
	// return immediately.
	pMan->WriteProperty(DIGITAL_PR_MOON_ALIGN, pins, constval);

	// Post-moon cleanup.  Disable receipt of Msync by the moon counters on each
	// board.
	pMan->WriteProperty(DIGITAL_PR_POST_MOON_CLEANUP, pins, constval);
}

// Try the SetPeriod algorithm twice, if the first execution throws specific
// exceptions.  This is a HACK (hopefully temporary) to compensate for
// unexplained intermittent "flat-lining" behavior in the MP1 FPGA.  Because
// this is a global digital driver, the consequence is that we will re-try
// SetPeriod for all selected digital cards.
void PHX_PR_SET_PERIOD::Write(utl_IPinML const &iPins, UTL_GENERIC_STRUCT const &value)
{
	DiagPeriodInfo const &constval(static_cast<DiagPeriodInfo const &>(value));
	DiagPeriodInfo &val(const_cast<DiagPeriodInfo &>(constval));
	try {
		trySetPeriod(iPins, val);
	}
	catch (DCV::FlatLineException &e) {
		// If a FlatLineException occurs during pipe alignment (e.g.
		// the flat-lining condition) try again once.  If it fails again,
		// re-throw the exception and abort the diag.
#if defined(DEBUG)
		std::cout << "Caught FlatLineException " << e.what()
			<< " -- re-trying." << std::endl;
#endif
#if 0
		// Re-register the event folder before re-trying.
		// NOTE:  this should not be necessary.  Event folder registration
		// should be done immediately before generating the event.
		if (eventFolder && eventFolder->isRegistered()) {
			eventFolderMgr->UnregisterSysEvtFolder(-1);
		}
		if (eventFolder && !eventFolder->isRegistered()) {
			eventFolderMgr->RegisterSysEvtFolder(-1);
		}
#endif
		trySetPeriod(iPins, val);
	}

}

void DIGITAL_PHX_DRIVER::InitializeMisc()
{
    pMan = GetPropertyManager();
    // RegisterProperty calls should start here.
    RegisterProperty (new PHX_MC_DATA());     

    // Make sure you only register diag properties in the physical driver when
    // the diag generic driver is loaded (registration will fail if the apps
    // driver is loaded instead). 
    if (UTL_DRIVER_MANAGER::GetDriverManager()->GetDriverType(GetGenericName()) == UTL_DRIVER_TYPE_GENERIC_DIAG) {
      RegisterProperty (new PHX_PR_SET_PERIOD());
    }
    
}


