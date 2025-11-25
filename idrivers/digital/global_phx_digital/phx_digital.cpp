///////////////////////////////////////////////////////
// Global Digital physical driver on Phoenix.
// It handles all global digital properties.
///////////////////////////////////////////////////////

// .h is intentionally a non self contained (see comment in .h)
// and requires prior necessary inclusions.
#include "UTLDMDHelpers.h"
#include "phx_digital.h"
#include "dev/UTLDigitalSupport.h"
#include "DMD_ModelSupport.h"
#include "phx_global_digital.h"
#include "phx_event_folder_manager.h"
#include "target_name.h"
#if       ENABLE_MP1
#include "config/phx_mp1/MP1Globals.h"
#endif /* ENABLE_MP1 */
#if       ENABLE_GX1
#include "config/phx_gx1/GX1Globals.h"
#endif /* ENABLE_GX1 */
#include "config/phx_pd3x/PD3xGlobals.h"
#include "config/phx_hsi1x/HeliosGlobals.h"
#include "core/testerbus/eventbus/EventFolder.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include <Profiler/Region_Timer.hxx>
#include "cosmlib/autolog/AutoLog.h"


using namespace LTXC;
using namespace LTXC::PHX_PD3x;

namespace PHX_DIGITAL_CPP {
  UTL_DRIVER *driverInstance = NULL;
  UTL_PROPERTY_MANAGER *propMgr = NULL;
  char const DRIVER_NAME[] = "global_phx_digital";

#if       ENABLE_MP1

#define SHOW_MOON_ALIGN_TIME	0

  // class UTL_RESOURCE_DIGITAL_MP1_DESCRIPTOR
  //  This derived class is needed to override the resource name generator,
  //   which for MP1 would otherwise use the channel number (83) = DP_83_CN
  //   instead of the port number (6) = DP_6_CN
  //   which would otherwise generate DP_83_CN instead of DP_6_CN for MP1
  //   or DP_9_D9 instead of DP_0_D9
  class UTL_RESOURCE_DIGITAL_MP1_DESCRIPTOR : public UTL_RESOURCE_DIGITAL_DESCRIPTOR
  {
  public:
      UTL_RESOURCE_DIGITAL_MP1_DESCRIPTOR()
          : UTL_RESOURCE_DIGITAL_DESCRIPTOR(
		/* resourceTypeName      */ "MP1",
		/* numChannels           */ MAX_PORT_PER_BOARD_MP1,
		/* resources_per_channel */ MAX_CHANNELS_PER_PORT_MP1,
		/* offset                */ 0,
		/* evC_PinResourceType   */ EVc_LogicPin) {
      }

      virtual ~UTL_RESOURCE_DIGITAL_MP1_DESCRIPTOR() {
      }

      // For MP1, "Channel" is ambiguous.
      // A UTL_RESOURCE Channel is actually an MP1 Port (one out of 7)
      //   my_NumChannelsPerBoard actually contains the number of ports
      // A DCV or idriver Channel is one (out of 12) pin of the port.
      // This function returns the board-relative Pin number(0-83)
      void Initialize(int the_res_type_id, int the_first_instance_id) {
          // Call the base class Initialize(), then fix the Channel value.
          UTL_RESOURCE_DESCRIPTOR::Initialize(the_res_type_id, the_first_instance_id);
          for(int idx(0); idx < my_ResourceNum; ++idx) {
              RESOURCE_DATA &rDat(my_Instances[idx]);
              rDat.SetSlotChan(rDat.GetSlot(), idx % (GetNumChannelsPerBoard() * GetNumResourcesPerChannel()));
          }
      }

      UTL_RESOURCE_DIGITAL_MP1_DESCRIPTOR(const UTL_RESOURCE_DIGITAL_MP1_DESCRIPTOR&) = delete; // No copies
  };

#endif /* ENABLE_MP1 */

  class UTL_RESOURCE_GX1_DESCRIPTOR : public UTL_RESOURCE_DIGITAL_DESCRIPTOR
  {
  public:
      UTL_RESOURCE_GX1_DESCRIPTOR( ):
          UTL_RESOURCE_DIGITAL_DESCRIPTOR("GX1", LTXC::PHX_GX1::MAX_CHANNELS_PER_BOARD, 1, 0, EVc_LogicPin) {
      }
      
      virtual ~UTL_RESOURCE_GX1_DESCRIPTOR() {
      }

      void Initialize(int the_res_type_id, int the_first_instance_id) {
          PerSegmentInitialize(the_res_type_id, the_first_instance_id); // GX1 supports per segment MIU instances.
      }

      UTL_RESOURCE_GX1_DESCRIPTOR(const UTL_RESOURCE_GX1_DESCRIPTOR&) = delete; // No copies
      UTL_RESOURCE_GX1_DESCRIPTOR &operator=(const UTL_RESOURCE_GX1_DESCRIPTOR&) = delete; // No assignment
  };
};


using namespace PHX_DIGITAL_CPP;

UTL_PROPERTY_MANAGER* DIGITAL_PHX_DRIVER::GetPropManager()
{
    return propMgr;
}

int DIGITAL_PHX_DRIVER::hwTypeDD1096_32 = 0;
int DIGITAL_PHX_DRIVER::hwTypeDD1096_64 = 0;
#if       ENABLE_MP1
int DIGITAL_PHX_DRIVER::hwTypeMP1 = 0;
int DIGITAL_PHX_DRIVER::NumMP1Boards = 0;
#endif /* ENABLE_MP1 */
#if       ENABLE_GX1
int DIGITAL_PHX_DRIVER::hwTypeGX1 = 0;
int DIGITAL_PHX_DRIVER::hwTypeGX1_256 = 0;
int DIGITAL_PHX_DRIVER::hwTypeGX1_SPEARLET = 0;
int DIGITAL_PHX_DRIVER::NumGX1Boards = 0;
int DIGITAL_PHX_DRIVER::NumGX1_256_Boards = 0;
int DIGITAL_PHX_DRIVER::NumGX1SpearletBoards = 0;
#endif /* ENABLE_GX1 */
int DIGITAL_PHX_DRIVER::hwTypePD3x = 0;
int DIGITAL_PHX_DRIVER::NumPD3xBoards = 0;
int DIGITAL_PHX_DRIVER::hwTypeHSI2x_TX = 0;
int DIGITAL_PHX_DRIVER::NumHSI2xBoards = 0;
int DIGITAL_PHX_DRIVER::Num32MBoards = 0;
int DIGITAL_PHX_DRIVER::Num64MBoards = 0;

static UTL_PROPERTY_DESCRIPTION GetUsageFlags(bool RD, bool WR, bool VL, bool DC, bool NI, bool RND)
{
    int ret = 0;
    if (RD == false)
        ret |= UTL_PROPERTY_WITHOUT_READ;
    if (WR == false)
        ret |= UTL_PROPERTY_WITHOUT_WRITE;
    if (VL == false)
        ret |= UTL_PROPERTY_WITHOUT_VALIDATE;
    if (DC)
        ret |= UTL_PROPERTY_WITHOUT_CACHE;
    if (RND)
    	UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
						"The Round property method is no longer supported.",
						NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return UTL_PROPERTY_DESCRIPTION(ret);
}

class BLOAD_EVENT: public UTL_PROPERTY_STRUCT
{
public:
        BLOAD_EVENT();
        virtual ~BLOAD_EVENT();
        void Write(const UTL_GENERIC_STRUCT &value);
};

BLOAD_EVENT::BLOAD_EVENT() : UTL_PROPERTY_STRUCT(UTL::DIGITAL_PR_BL_TASK,
        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ))
{
}

BLOAD_EVENT::~BLOAD_EVENT()
{
}

void
BLOAD_EVENT::Write(const UTL_GENERIC_STRUCT &value)
{
    UTLBurstLoadEventStruct &bl_struct = (UTLBurstLoadEventStruct &) value;
    // Create DT struct to be passed down using global struct
    UTL_DT_BURST_LOADER_EVENT_STRUCT dt_struct(bl_struct);
    // Step 1: Create template based struct for digital type driver
    propMgr->WriteProperty(DIGITAL_PR_DT_BL_TASK, dt_struct);

    // Step 2: Merge the per digital type driver values
    std::map<UTL_DRIVER*, UTL_DT_BURST_LOADER_RESULT_STRUCT>& resmap = dt_struct.GetResultStructMap();
    std::map<UTL_DRIVER*, UTL_DT_BURST_LOADER_RESULT_STRUCT>::iterator miter = resmap.begin();

    bool result(false);
    if (resmap.size() == 0) {
        // None of the DT contributed, mark the result as false
    }
    else if (resmap.size() == 1) {
        // If only one DT contributed, it dictates the return result
        result = miter->second.Result;
    }
    else { // (resmap.size() > 1)
        // Multiple DT contributed, merge the result per DT driver for active site
        // Take the return value from first DT driver as starting value
        result = miter->second.Result;
        ++miter; // Skip the first DT result
        // For DT >=2 merge the result, update return result per site
        for (; miter != resmap.end(); ++miter) {
            // merge the status from each digital type iterator
            result |= miter->second.Result;
        } // for (; miter != resmap.end(); ...)
    } // (resmap.size() > 1)
    // Update the composite result in return struct
    bl_struct.Result = result;
}

// ***************************************************************************** 
// general service

static UTL_PROPERTY_DESCRIPTION GetUsageFlags(bool RD, bool WR, bool VL, bool DC, bool CO, bool WCC, bool RND)
{
    int ret = UTL_PROPERTY_WITHOUT_GLOBAL_SS;

    if (RD == false)
        ret |= UTL_PROPERTY_WITHOUT_READ;
    if (WR == false)
        ret |= UTL_PROPERTY_WITHOUT_WRITE;
    if (VL == false)
        ret |= UTL_PROPERTY_WITHOUT_VALIDATE;
    if (CO)
    {
        if ((RD != false) || (WR != false))
        {
            std::cout << "error!! with RD = " << RD << ", WR = " << WR << ", CO = " << CO << std::endl;
        }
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

// NOTE: PHX_CAL_FIXTURE_NO_OP is "No Operation" property registration to avoid missing property error for DIGITAL_PR_CAL_FIXTURE.
class PHX_CAL_FIXTURE_NO_OP : public UTL_PROPERTY_STRUCT_PINML
{
public:
    PHX_CAL_FIXTURE_NO_OP() : UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_CAL_FIXTURE, GetUsageFlags(true, true, false, true, false, true, false))
    { /* Intentionally left blank */ }
    virtual ~PHX_CAL_FIXTURE_NO_OP() { /* Intentionally left blank */ }
    void Write(utl_IPinML const & /* pins */, UTL_GENERIC_STRUCT const & /* value */) { /* Intentionally left blank */ }
    void Read(utl_IPinML const & /* pins */, UTL_GENERIC_STRUCT & /* value */) { /* Intentionally left blank */ }
};

// NOTE: PHX_PHASED_FIXTURE_CAL_NO_OP is "No Operation" property registration to avoid missing property error for DIGITAL_PR_PHASED_FIXTURE_CAL.
class PHX_PHASED_FIXTURE_CAL_NO_OP : public UTL_PROPERTY_STRUCT_PINML
{
public:
    PHX_PHASED_FIXTURE_CAL_NO_OP() : UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_PHASED_FIXTURE_CAL, GetUsageFlags(true, true, false, true, false, true, false))
    { /* Intentionally left blank */ }
    virtual ~PHX_PHASED_FIXTURE_CAL_NO_OP() { /* Intentionally left blank */ }
    void Write(utl_IPinML const & /* pins */, UTL_GENERIC_STRUCT const & /* value */) { /* Intentionally left blank */ }
    void Read(utl_IPinML const & /* pins */, UTL_GENERIC_STRUCT & /* value */) { /* Intentionally left blank */ }
};


// ***************************************************************************** 

// NOTE: PHX_CAL_TIMING_NO_OP is "No Operation" property registration to avoid missing property error for DIGITAL_PR_CAL_TIMING.
class PHX_CAL_TIMING_NO_OP : public UTL_PROPERTY_STRUCT_PINML
{
public:
    PHX_CAL_TIMING_NO_OP() : UTL_PROPERTY_STRUCT_PINML(UTL::DIGITAL_PR_CAL_TIMING, GetUsageFlags(false, true, false, true, false, true, false))
    { /* Intentionally left blank */ }
    virtual ~PHX_CAL_TIMING_NO_OP() { /* Intentionally left blank */ }
    void Write(const utl_IPinML & /* pins */, const UTL_GENERIC_STRUCT & /* value */) { /* Intentionally left blank */ }
};

// ***************************************************************************** 

// NOTE: PHX_CALFILE_STATUS_NO_OP is "No Operation" property registration to avoid missing property error for DIGITAL_PR_CALFILE_STATUS.
class PHX_CALFILE_STATUS_NO_OP : public UTL_PROPERTY_STRUCT_PINML
{
public:
    PHX_CALFILE_STATUS_NO_OP() : UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_CALFILE_STATUS, GetUsageFlags(true, true, false, true, false, true, false))
    { /* Intentionally left blank */ }
    virtual ~PHX_CALFILE_STATUS_NO_OP() { /* Intentionally left blank */ }
    void Read(utl_IPinML const & /* pins */, UTL_GENERIC_STRUCT & /* value */) { /* Intentionally left blank */ }
};

// ***************************************************************************** 
// PatternBurst Task property; multiple tasks can be performed using this property.
//                            The task performed is controlled by the property
//                            struct 'Task' enumerated value.

class PHX_BURST_TASK : public UTL_PROPERTY_STRUCT
{
public:
    PHX_BURST_TASK () : UTL_PROPERTY_STRUCT(DIGITAL_PR_BURST_TASK, GetUsageFlags(false, true, false, true, false, true, false)) 
    {
    }       
    void Write(const UTL_GENERIC_STRUCT& value);
};

void PHX_BURST_TASK::Write(const UTL_GENERIC_STRUCT& value)
{
	propMgr->WriteProperty(DIGITAL_PR_DT_BURST_TASK, value);
}

// ***************************************************************************** 
// StoredState Task property; multiple tasks can be performed using this property.  The task performed
// is controlled by the property struct 'Task' enumerated value.

class PHX_SS_TASK : public UTL_PROPERTY_STRUCT
{
public:
    PHX_SS_TASK () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_SS_TASK, 
                        GetUsageFlags(false, true, false, true, false, true, false)
                        ) 
    { /*intentionally left blank*/ }
    void Write(const UTL_GENERIC_STRUCT& value);
};

void PHX_SS_TASK::Write(const UTL_GENERIC_STRUCT& value)
{
    UTL_SS_TASK_STRUCT& st = (UTL_SS_TASK_STRUCT&) value;

    // Step 1: Create template based struct which separates const data
    //         v/s non-const data which varies per digital type driver
    UTL_SS_TASK_STRUCT_DT dt_struct(st);
    propMgr->WriteProperty(DIGITAL_PR_DT_SS_TASK, dt_struct);

    // Step 2: Merge the per digital type driver values
    bool CompositeResult = true;    // Defaults to true for current property
    std::map<UTL_DRIVER*, UTL_BOOL_RESULTS_STRUCT>& resmap = dt_struct.GetResultStructMap();
    for (std::map<UTL_DRIVER*, UTL_BOOL_RESULTS_STRUCT>::iterator miter = resmap.begin(); miter != resmap.end(); ++miter)
    {
        CompositeResult &= miter->second.GetResult();
    }
    // Update the composite result in return structure
    st.SetResult(CompositeResult);
}

// ***************************************************************************** 

class PHX_MASTER_CLOCK : public UTL_PROPERTY_FLOAT_S
{
public:
    PHX_MASTER_CLOCK () : UTL_PROPERTY_FLOAT_S( DIGITAL_PR_MASTER_CLOCK,
        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
        1.0)
    {}
    virtual ~PHX_MASTER_CLOCK ()
    {}
    void Write (const FloatS &ratio);
};

void PHX_MASTER_CLOCK::Write(const FloatS &ratio)
{
    UTL::PatternSetup setup = RunTime.GetActivePatternSetup();
    if (!setup.Valid())
        return;

    Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("PHX_MASTER_CLOCK::Write begin"));
    GlobalPhxDigital *global_phx = GlobalPhxDigital::instance();
    if (global_phx != NULL) {
        SitesContext site_cxt(LOADED_SITES_TYPE);  // perform Pll reset an all sites
        propMgr->WriteProperty(DIGITAL_PR_DT_MASTER_CLOCK, ratio);
        const PinML &pins = setup.GetPatternPins();
        utl_IPinML ipins = UTL_GetInternalPinML(pins);
        ipins.DisableInvalidPins();
        Core::Resource rsrc = ipins.GetFilteredTesterBusResource();
        if (rsrc.any()) {
            global_phx->SetDDSChangeFlag();
            global_phx->SystemResetPll();
        }
    }
    Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("PHX_MASTER_CLOCK::Write end"));
}


// ***************************************************************************** 

class PHX_POST_MCL_EXEC : public UTL_PROPERTY_INT_S
{
public:
    PHX_POST_MCL_EXEC () : UTL_PROPERTY_INT_S( DIGITAL_PR_POST_MCL_EXEC,
        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
        1.0)
    {}
    virtual ~PHX_POST_MCL_EXEC ()
    {}
    void Write (const IntS &value1);
};

void PHX_POST_MCL_EXEC::Write(const IntS &values)
{
    GlobalPhxDigital *global_phx = GlobalPhxDigital::instance();
    if ((global_phx != NULL) && (global_phx -> NeedSpeedLicenseCheck())) {	// Process speed license check
        global_phx -> SetSpeedLicenseCheck(false);				// Reset flag before calling check since it can result in an exception
        propMgr -> WriteProperty(DIGITAL_PR_DT_SPEED_LIC_CHK, IntS(1));
    }
    UTLDigitalSetupSupport setup(UTLTestProgSupport::GetActiveDigitalID());
    if ((global_phx != NULL) && setup.Valid()) {                        // This can get called out of context (PinType, etc.), need to filter those calls out 
        int which = 0;
        if (global_phx -> GlobalMoonAlignNeeded())
            which |= 0x1;
        if (global_phx -> MarkerUpdateNeeded())
            which |= 0x2;

        if (which == 0)
            return;                     // nothng to do
        // Generate Msync using MSYNC_CSR.  This will broadcast the MSYNC event.
        // All boards with a moon counter will respond to this.
        const char *event_name = PhxEventFolderMgr::Instance()->GetSysEvtFolderName();
        Core::TesterBus::ThreadInfo &tInfo(Core::TesterBusIf().getThreadInfo());
        const Core::EventFolder *digEvents(tInfo.findEventFolder(event_name));
        std::vector<UTL_DRIVER *> drivers = global_phx -> GetTypeDrivers();
        if ((digEvents != NULL) && (drivers.size() > 0)) {
            ProfilerTimer pt("GlobalMoonAlign", __FILE__, __LINE__, 0);
#if SHOW_MOON_ALIGN_TIME
            Cosmos::CpuTickTime startTime;
#endif
            Core::HWContext &hwc(tInfo.getHWContext());
            UTL_DTMoonAlignStruct DTinfo(UTL_MOON_COLLECT_PER);
            UTL_PIN2DRIVER_LIST driver_list(drivers.size());
            std::map<UTL_DRIVER*, int> &dtmap = DTinfo.GetResultStructMap();
            int ii;
            for (ii = 0; ii < drivers.size(); ii++) {
                dtmap[drivers[ii]] = 0;
                driver_list[ii].Driver = drivers[ii];
            }
            if (which & 0x1) {
                // Do Phase 0
                SitesContext site_cxt(LOADED_SITES_TYPE); // will cause LoadedSites to be enforced for the duration of this scope
                DTinfo.Phase = UTL_MOON_COLLECT_PER;
                propMgr->ReadPropertyPerDriverList(DIGITAL_PR_DT_MOON_ALIGN_EVENT, DTinfo, driver_list);
                int moon_period = 200;                  // default to 200ns moon period (this number comes from Tim Alton doing the sim of MOON_ALIGN on Diamondx across all different digital instrumentation)
                for (ii = 0; ii < drivers.size(); ii++)
                    if (moon_period < dtmap[drivers[ii]])
                        moon_period = dtmap[drivers[ii]];
                if (moon_period > 0) {

                    // Certain digital instruments require multiple passes for PRE-MSYNC, MOON-ALIGN, and POST-MSYNC.
                    // The following do-while loop is used to control the multiple passes based on requests from
                    // instrument drivers (via global_phx->SetNeedsRetry)
                    int num_loops = 0;
                    global_phx -> SetRetryCounter(num_loops);
                    do {
                        global_phx -> SetNeedsRetry(false);

                        DTinfo.MoonPeriod = moon_period;

                        // --------------------------------------------------------------------------------------------------
                        // Do UTL_MOON_PRE_MSYNC phase ----------------------------------------------------------------------
                        // --------------------------------------------------------------------------------------------------
                        DTinfo.Phase = UTL_MOON_PRE_MSYNC;
                        propMgr->ReadPropertyPerDriverList(DIGITAL_PR_DT_MOON_ALIGN_EVENT, DTinfo, driver_list);
                        hwc.usDelay().wait(); // Wait for prior writes. 
#if SHOW_MOON_ALIGN_TIME
                        double ph1Time(Cosmos::CpuTickTime().time(startTime));
#endif
                        // Do 1st Msync
                        // The following will result in a call to MP1Msync::doCpuAction()
                        digEvents -> getMessage(Cosmos::PooledString("MoonAlign")).generateEvent(hwc);
                        hwc.usDelay().wait(); // Wait for bus write. 
    
#if SHOW_MOON_ALIGN_TIME
                        double msync1Time(Cosmos::CpuTickTime().time(startTime));
#endif

                        // --------------------------------------------------------------------------------------------------
                        // Do UTL_MOON_POST_MSYNC phase ---------------------------------------------------------------------
                        // --------------------------------------------------------------------------------------------------
                        DTinfo.Phase = UTL_MOON_POST_MSYNC;
                        propMgr->ReadPropertyPerDriverList(DIGITAL_PR_DT_MOON_ALIGN_EVENT, DTinfo, driver_list);
                        hwc.usDelay().wait(); // Wait for prior writes. 
    
#if SHOW_MOON_ALIGN_TIME
                        double ph2Time(Cosmos::CpuTickTime().time(startTime));
#endif
                        // Do 2nd Msync
                        // SPR 155376:  As of MPAT firmware rev 1.4.18, the second
                        // Msync is no longer necessary.

                        // --------------------------------------------------------------------------------------------------
                        // Do UTL_MOON_PIPE_ALIGN phase ---------------------------------------------------------------------
                        // --------------------------------------------------------------------------------------------------
                        DTinfo.Phase = UTL_MOON_PIPE_ALIGN;
                        propMgr->ReadPropertyPerDriverList(DIGITAL_PR_DT_MOON_ALIGN_EVENT, DTinfo, driver_list);
                        hwc.usDelay().wait(); // Wait for prior writes. 
    
#if SHOW_MOON_ALIGN_TIME
                        double totalTime(Cosmos::CpuTickTime().time(startTime));
                        fprintf(stdout, "Global Moon Alignment took %fus (phase1: %fus, msync1: %fus, phase2: %fus, phase3: %fus)\n",
                                totalTime * 1e6,
                                ph1Time   * 1e6,
                                (msync1Time - ph1Time)    * 1e6,
                                (ph2Time    - msync1Time) * 1e6,
                                (totalTime  - ph2Time) * 1e6);
#endif

                        global_phx -> SetRetryCounter(++num_loops);
                    }
                    while (global_phx -> GetNeedsRetry());
                }
                global_phx -> ResetDDSChangeFlag();             // We've serviced the request, reset the dirty flag
            }
            if (which & 0x2) {
                // --------------------------------------------------------------------------------------------------
                // Do UTL_MOON_MARKER_UPDATE phase ------------------------------------------------------------------
                // --------------------------------------------------------------------------------------------------
                DTinfo.Phase = UTL_MOON_MARKER_UPDATE;
                propMgr->ReadPropertyPerDriverList(DIGITAL_PR_DT_MOON_ALIGN_EVENT, DTinfo, driver_list);
                hwc.usDelay().wait(); // Wait for prior writes. 
                global_phx -> ResetMarkerChangeFlag();          // We've serviced the request, reset the dirty flag
            }
        }
    }
}

// ***************************************************************************** 
// Pattern Task property; 

class PHX_PATTERN_TASK : public UTL_PROPERTY_STRUCT
{
public:
    PHX_PATTERN_TASK () : UTL_PROPERTY_STRUCT(DIGITAL_PR_PATTERN_TASK, GetUsageFlags(false, true, false, true, false, true, false)) {}
    void Write(const UTL_GENERIC_STRUCT& value);
};

void PHX_PATTERN_TASK::Write(const UTL_GENERIC_STRUCT& value)
{
    propMgr->WriteProperty(UTL::DIGITAL_PR_DT_PATTERN_TASK, value);
}

// ***************************************************************************** 

class PHX_SYNCREF_MAPPING_TASK : public UTL_PROPERTY_STRUCT
{
public:
    PHX_SYNCREF_MAPPING_TASK () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_MAP_SYNCREFS_TASK,
                        GetUsageFlags(false, true, false, true, false, true, false)
                        )
    {
    }
    void Write(const UTL_GENERIC_STRUCT& value);
};

void PHX_SYNCREF_MAPPING_TASK::Write(const UTL_GENERIC_STRUCT& value)
{
    propMgr->WriteProperty(UTL::DIGITAL_PR_DT_SR_MAPPING_TASK, value);
}




// DIGITAL_PHX_DRIVER class
// driver name is the unique driver directory name
DIGITAL_PHX_DRIVER::DIGITAL_PHX_DRIVER() :
  UTL_DRIVER(DRIVER_NAME, "digital", BUILD_ID, UTL_DRIVER_TYPE_GLOBAL_PHYSICAL)
{
  // Register all supported hardware types:
  hwTypeDD1096_32 = RegisterHardwareType(UTL_DMD_HWTYPE_DD1096_32, UTL_DMD_DIGITAL_TYPE_DD1096);
  hwTypeDD1096_64 = RegisterHardwareType(UTL_DMD_HWTYPE_DD1096_64, UTL_DMD_DIGITAL_TYPE_DD1096);
#if       ENABLE_MP1
  hwTypeMP1 = RegisterHardwareType(UTL_PHX_HWTYPE_MP1, UTL_PHX_DIGITAL_TYPE_MP1);
#endif /* ENABLE_MP1 */
#if       ENABLE_GX1
  hwTypeGX1 = RegisterHardwareType(UTL_PHX_HWTYPE_GX1, UTL_PHX_DIGITAL_TYPE_GX1);
  hwTypeGX1_256 = RegisterHardwareType(UTL_PHX_HWTYPE_GX1_256, UTL_PHX_DIGITAL_TYPE_GX1);
  hwTypeGX1_SPEARLET = RegisterHardwareType(UTL_PHX_HWTYPE_GX1_SPEARLET, UTL_PHX_DIGITAL_TYPE_GX1);
#endif /* ENABLE_GX1 */
  hwTypePD3x = RegisterHardwareType( UTL_PHX_HWTYPE_PD3x, UTL_PHX_DIGITAL_TYPE_PD );
  hwTypeHSI2x_TX = RegisterHardwareType(LTXC::Helios::UTL_HWTYPE_HSI2x_TX, UTL_PHX_DIGITAL_TYPE_HSI);
}


class PHX_MCL_EXEC : public UTL_PROPERTY_STRUCT_PINML
{
    public:
        PHX_MCL_EXEC ():UTL_PROPERTY_STRUCT_PINML(
                        UTL::DIGITAL_PR_MCL_EXEC,
                        GetUsageFlags(false, true, false, false, false, false)
                        ) { }

        void Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value);
};

void PHX_MCL_EXEC::Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value)
{
	propMgr->WriteProperty(DIGITAL_PR_DT_MCL_EXEC, pins, value);
}

class PHX_INVALID_FLOAT : public UTL_PROPERTY_FLOAT_S
{
    public:
    PHX_INVALID_FLOAT() : UTL_PROPERTY_FLOAT_S(
                               DIGITAL_PR_INVALID_FLOAT, 
                               GetUsageFlags(false, false, false , false, true, false, false),
                               8589934592.0) //default value 2**33 per syntax document
    {}
};

class PHX_INVALID_INT : public UTL_PROPERTY_INT_S
{
    public:
    PHX_INVALID_INT() : UTL_PROPERTY_INT_S(
                               DIGITAL_PR_INVALID_INT, 
                               GetUsageFlags(false, false, false , false, true, false, false),
                               2147483630) //default value
    {}
};

// ---------------------------------------------------------------------------

class PHX_PROGRAM_SECTION_EVENT: public UTL_PROPERTY_STRUCT
{
public:
    PHX_PROGRAM_SECTION_EVENT() :
        UTL_PROPERTY_STRUCT(UTL::DIGITAL_PR_PROGRAM_SECTION, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_GLOBAL_SS))
    { }
    void Write(const UTL_GENERIC_STRUCT &value);
};

void
PHX_PROGRAM_SECTION_EVENT::Write(const UTL_GENERIC_STRUCT &value)
{
    extern void PhxDigitalProgSecHandler (const UTL_GENERIC_STRUCT &);
    PhxDigitalProgSecHandler (value);
}

void DIGITAL_PHX_DRIVER::Initialize(UTL_DRIVER_MODE mode)
{
  // determine tester type
  // must be done only after board inventory in UTLDriverManager::bootTP()
  std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty() || testerType.compare("PHX"))
    return; // no tester type found (when no user_config) or not PHX tester

  if (UTL_DRIVER_MODE_RUNTIME == mode) {
	std::vector< std::string >	dpPrefixes;		//	there is one prefix
	std::vector< std::string >	dpSuffixes;		//	there is no suffix

	dpPrefixes.push_back( "DP" );

	UTL_RESOURCE_BOARD_INFO	boardInfo;
    if (Num64MBoards > 0 || Num32MBoards > 0)
    {
      // Register the resource descriptor
      UTL_RESOURCE_DESCRIPTOR	*rsrc = new UTL_RESOURCE_DIGITAL_DESCRIPTOR("DPIN96", MAX_CHANNELS_PER_BOARD_DD1096_32, 1, 0, EVc_LogicPin);
      rsrc->SetMaxSite(256);		// DPIN96 firmware supports 256 sites max

      boardInfo.HardwareType 	=	hwTypeDD1096_32;
      boardInfo.BoardName 	=	"PHX_DD1096_32";
      boardInfo.PartNumber 	=	"982-7419";
      boardInfo.Revision   	=	"";
      boardInfo.MinVariation  =	0;
      boardInfo.MaxVariation  =	9;
      rsrc->AddHardwareType(hwTypeDD1096_32, boardInfo);

      boardInfo.HardwareType 	=	hwTypeDD1096_64;
      boardInfo.BoardName 	=	"PHX_DD1096_64";
      boardInfo.PartNumber 	=	"982-7419";
      boardInfo.Revision   	=	"";
      boardInfo.MinVariation  =	10;
      boardInfo.MaxVariation  =	255;
      rsrc->AddHardwareType(hwTypeDD1096_64, boardInfo);
      rsrc->SetPrefixes(dpPrefixes);
      RegisterResource(rsrc);
    }

#if       ENABLE_MP1								//	becomes its own resource descriptor
    if (NumMP1Boards > 0)
    {
      UTL_RESOURCE_DESCRIPTOR	*rsrc = new UTL_RESOURCE_DIGITAL_MP1_DESCRIPTOR();

      boardInfo.HardwareType 	=	hwTypeMP1;
      boardInfo.BoardName 	=	"PHX_MP1";
      boardInfo.PartNumber 	=	"979-1469";
      boardInfo.Revision   	=	"";
      boardInfo.MinVariation  =	0;
      boardInfo.MaxVariation  =	255;
      rsrc->AddHardwareType( hwTypeMP1, boardInfo );

      // With prefix "DP" and the suffixes below
      // the resource names will be DP_0_D0, DP_0_D1, DP_0_D2, etc up to DP_6_CN
      rsrc->SetPrefixes( dpPrefixes );

      std::vector< std::string > mp1Suffixes;
      mp1Suffixes.push_back( "D0" );
      mp1Suffixes.push_back( "D1" );
      mp1Suffixes.push_back( "D2" );
      mp1Suffixes.push_back( "D3" );
      mp1Suffixes.push_back( "D4" );
      mp1Suffixes.push_back( "D5" );
      mp1Suffixes.push_back( "D6" );
      mp1Suffixes.push_back( "D7" );
      mp1Suffixes.push_back( "D8" );
      mp1Suffixes.push_back( "D9" );
      mp1Suffixes.push_back( "CP" );
      mp1Suffixes.push_back( "CN" );
      rsrc->SetSuffixes( mp1Suffixes );

      RegisterResource(rsrc);
    }
#endif /* ENABLE_MP1 */

#if       ENABLE_GX1
    if ((NumGX1Boards > 0) || (NumGX1_256_Boards > 0))
    {
      // GX1 has 192 channels
        UTL_RESOURCE_DESCRIPTOR	*rsrc = new UTL_RESOURCE_GX1_DESCRIPTOR( ); // GX1 supports segmentation.

      boardInfo.HardwareType  = hwTypeGX1;
      boardInfo.BoardName     = "PHX_GX1";
      boardInfo.PartNumber    = "979-1597";
      boardInfo.Revision      = "";
      boardInfo.MinVariation  = 0;
      boardInfo.MaxVariation  = 9;
      rsrc->AddHardwareType(hwTypeGX1, boardInfo);

      boardInfo.HardwareType  = hwTypeGX1_256;
      boardInfo.BoardName     = "PHX_GX1_256";
      boardInfo.PartNumber    = "979-1597";
      boardInfo.Revision      = "";
      boardInfo.MinVariation  = 10;
      boardInfo.MaxVariation  = 255;
      rsrc->AddHardwareType(hwTypeGX1_256, boardInfo);

      rsrc->SetPrefixes( dpPrefixes );
      RegisterResource(rsrc);
    }

    if (NumGX1SpearletBoards > 0)
    {
	  // SPEARLET has 128 channels
      UTL_RESOURCE_DESCRIPTOR	*rsrc = new UTL_RESOURCE_DIGITAL_DESCRIPTOR("GX1_SPEARLET", LTXC::PHX_GX1_SPEARLET::MAX_CHANNELS_PER_BOARD, 1, 0, EVc_LogicPin);

      boardInfo.HardwareType  = hwTypeGX1_SPEARLET;
      boardInfo.BoardName     = "PHX_GX1_SPEARLET";
      boardInfo.PartNumber    = "974-1576";
      boardInfo.Revision      = "";
      boardInfo.MinVariation  = 0;
      boardInfo.MaxVariation  = 255;
      rsrc->AddHardwareType(hwTypeGX1_SPEARLET, boardInfo);

      rsrc->SetPrefixes( dpPrefixes );
      RegisterResource(rsrc);
    }

#endif /* ENABLE_GX1 */

                                // The following identifies the relationship between the driver and the variable master clock
    if ((Num64MBoards > 0) || (Num32MBoards > 0)) {
        UTLTestProgSupport::SetPeriodResolution(
            hwTypeDD1096_32,        // just need to make sure it doesn't collide with another instrument
            1024,                   // 8 clocks between master clock (20ns) and base period (2.5ns) and 128 period adder bits
            262144,                 // with 8 extended period addr bits
            512,                    // 10nS is the fastest period, that is 512 of the step LSBs
            250e-12,                // Go with EPA of 250ps
            hwTypeDD1096_64);       // Any new DPIN hardware types should be added beyond this one
        UTLTestProgSupport::SetPeriodUsage(hwTypeDD1096_32, UTL_MC_T0Used);
    }

/*
 * Don't set period resolution for MP1 here.  An email from Mark Deome
 * (2014-01-21) states:
 * [I already have this instrumented into
 * /vobs/idrivers/digital/type_mp_digital/digital.cpp.]
 * [...]
 * The proper thing is to move the SetPeriodResolution for DD_1096 to
 * type_D96_digital and for GX1 to type_gx_digital but it requires some
 * changes to those drivers related to initialization (they were setup
 * incorrectly in the first place) before it will work correctly. I have not
 * had the time to get to that in the other projects and I don't have the time
 * to guide you through that. So I recommend that you do nothing.
 */


#if       ENABLE_GX1
    if ((NumGX1Boards > 0) || (NumGX1_256_Boards > 0)) {
        UTLTestProgSupport::SetPeriodResolution(
            hwTypeGX1,              // just need to make sure it doesn't collide with another instrument
            2048,                   // 8 clocks between master clock (20ns) and base period (2.5ns) and 256 period adder bits
            2048,                   // with no extended period addr bits
            512,                    // 5nS is the fastest period, that is 512 of the step LSBs
            200e-12,                // Go with EPA of 200ps
            hwTypeGX1_SPEARLET,     // Any new GX1 hardware types should be added beyond this one
            hwTypeGX1_256);
        UTLTestProgSupport::SetPeriodUsage(hwTypeGX1, UTL_MC_T0Used);
    }
#endif
  }

  // Register properties here.
  RegisterProperty (new BLOAD_EVENT ());
  RegisterProperty (new PHX_PATTERN_TASK());
  RegisterProperty (new PHX_MASTER_CLOCK());
  RegisterProperty (new PHX_SS_TASK ());
  RegisterProperty (new PHX_SYNCREF_MAPPING_TASK());
  RegisterProperty (new PHX_CAL_FIXTURE_NO_OP());
  RegisterProperty (new PHX_CAL_TIMING_NO_OP ());
  RegisterProperty (new PHX_CALFILE_STATUS_NO_OP ());
  RegisterProperty (new PHX_PHASED_FIXTURE_CAL_NO_OP());
  RegisterProperty (new PHX_INVALID_FLOAT());
  RegisterProperty (new PHX_INVALID_INT());  
  RegisterProperty (new PHX_POST_MCL_EXEC());  
  RegisterProperty (new PHX_PROGRAM_SECTION_EVENT ());
  RegisterProperty (new PHX_BURST_TASK ());
  InitializeBurst();
  InitializeFailLog();
  InitializeFlags();
  InitializeSync();
  InitializeCapture();
  InitializeDSPSend();
  InitializeDSPCapt();
  InitializeMisc();
}

void DIGITAL_PHX_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  OkayToUnload = true;
  // determine tester type
  // must be done only after board inventory in UTLDriverManager::bootTP()
  std::string testerType(Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty() || testerType.compare("PHX"))
    return; // no tester type found (when no user_config) or not PHX tester

  std::string const boardName32old(testerType + "_DD1096");
  std::string const boardName32(testerType + "_" + UTL_DMD_HWTYPE_DD1096_32);
  std::string const boardName64(testerType + "_" + UTL_DMD_HWTYPE_DD1096_64);
#if       ENABLE_MP1
  std::string const boardNameMP1(testerType + "_" + LTXC::UTL_PHX_HWTYPE_MP1);
#endif /* ENABLE_MP1 */
#if       ENABLE_GX1
  std::string const boardNameGX1(testerType + "_" + UTL_PHX_HWTYPE_GX1);
  std::string const boardNameGX1_256(testerType + "_" + UTL_PHX_HWTYPE_GX1_256);
  std::string const boardNameGX1_SPEARLET(testerType + "_" + UTL_PHX_HWTYPE_GX1_SPEARLET);
#endif /* ENABLE_GX1 */
  std::string const boardNamePD3x(testerType + "_" + UTL_PHX_HWTYPE_PD3x);
  std::string const boardNameHSI2x(testerType + "_" + LTXC::Helios::UTL_INSTR_NAME_HSI2x);

  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, boardName32old.c_str()); // backward compatibility
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, boardName32.c_str());
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, boardName64.c_str());
#if       ENABLE_MP1
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, UTL_PHX_BOARD_NAME_MP1);
  NumMP1Boards = 0;
#endif /* ENABLE_MP1 */
#if       ENABLE_GX1
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, boardNameGX1.c_str());
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, boardNameGX1_256.c_str());
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, boardNameGX1_SPEARLET.c_str());
  NumGX1Boards = 0;
  NumGX1_256_Boards = 0;
  NumGX1SpearletBoards = 0;
#endif /* ENABLE_GX1 */
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, LTXC::Helios::UTL_PHX_BOARD_NAME_HSI2x);
  NumHSI2xBoards = 0;
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, boardNamePD3x.c_str());
  NumPD3xBoards = 0;


  Num32MBoards = Num64MBoards = 0;
  for (UTL_DRIVER::UTL_BOARD_ENTRY_LIST::const_iterator bItr(BoardIDs.begin()), bEnd(BoardIDs.end()); bItr != bEnd; ++bItr) {
    UTL_DRIVER::UTL_BOARD_ENTRY const &board(*bItr);
    if (!boardName32.compare(board.brd_name) || !boardName32old.compare(board.brd_name)) {
      ++Num32MBoards;
      // Create board info instance, Add board info for future simulation
      DMD_Simulator::BoardInfo boardInfo(board.crate, board.slot, DMD_Simulator::UTL_DMD_SIM_DPIN96, DMD_Simulator::UTL_DMD_SIM_DPIN96_32);
      DMD_Simulator::addBoardInfo(boardInfo);
      AddInstalledHWType(hwTypeDD1096_32);
    }
    else if (!boardName64.compare(board.brd_name)) {
      ++Num64MBoards;
      DMD_Simulator::BoardInfo boardInfo(board.crate, board.slot, DMD_Simulator::UTL_DMD_SIM_DPIN96, DMD_Simulator::UTL_DMD_SIM_DPIN96_64);
      DMD_Simulator::addBoardInfo(boardInfo);
      AddInstalledHWType(hwTypeDD1096_64);
    }
#if       ENABLE_MP1
    else if (!boardNameMP1.compare(board.brd_name)) {
      ++NumMP1Boards;
      AddInstalledHWType(hwTypeMP1);
    }
#endif
#if       ENABLE_GX1
    else if (!boardNameGX1.compare(board.brd_name)) {
      ++NumGX1Boards;
      AddInstalledHWType(hwTypeGX1);
    }
    else if (!boardNameGX1_256.compare(board.brd_name)) {
      ++NumGX1_256_Boards;
      AddInstalledHWType(hwTypeGX1_256);
    }
    else if (!boardNameGX1_SPEARLET.compare(board.brd_name)) {
      ++NumGX1SpearletBoards;
      AddInstalledHWType(hwTypeGX1_SPEARLET);
    }
#endif
    else if (!boardNameHSI2x.compare(board.brd_name)) {
      ++NumHSI2xBoards;
      AddInstalledHWType(hwTypeHSI2x_TX);
    }
    else if (!boardNamePD3x.compare(board.brd_name)) {
      ++NumPD3xBoards;
      AddInstalledHWType(hwTypePD3x);
    }

  }
}

void DIGITAL_PHX_DRIVER::ProcessEvent(UTL_DRIVER_EVENT event)
{
  switch(event) {
  case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
    break;
  case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
    break;
  case UTL_DRIVER_EVENT_PROGRAM_START: // = SOT
    GetProperty(DIGITAL_PR_TIMEOUT)->InitializeCache();
    UTL_DIGITAL_SEND_WAVEFORM_MANAGER::InitializeCacheForAllInstances();
    UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER::InitializeCacheForAllInstances();
    break;
  case UTL_DRIVER_EVENT_END_OF_TEST: // = EOT
    PhxEventFolderMgr::Instance()->ClearSysEvtFolderStacks();
    break;
  case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
    break;
  case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD: // handled by dmd_system
    break;
  case UTL_DRIVER_EVENT_PROGRAM_PINMAP:
    break;
  default:
    break;
  }
}

// function name must be get_<unique_driver_directory_name>_driver_instance
extern "C" UTL_DRIVER *get_global_phx_digital_driver_instance()
{
  if (!driverInstance) {
    driverInstance = new DIGITAL_PHX_DRIVER();
    propMgr = driverInstance->GetPropertyManager();
  }
  return driverInstance;
}
