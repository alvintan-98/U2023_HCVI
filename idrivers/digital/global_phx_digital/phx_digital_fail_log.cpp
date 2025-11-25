// ***************************************************************************** 
// phx_digital_fail_log.cpp
// This is the physical driver for the fail log syntax of the Phoenix digital. 
// ***************************************************************************** 

#include "UnisonDriver.h"
#include "phx_digital.h"
#include <dev/UTLDigitalSupport.h>
#include "dev/UTLBurstSupport.h"

static UTL_PROPERTY_MANAGER *pMan = NULL;

using namespace LTXC;
//namespace {
//    const Cosmos::PooledString _psTestStart("TestStart");
//}

extern void PhxStartBurst();
extern bool PhxWaitForBurstDone(UTL_PROPERTY_MANAGER *PMan);


// ============================================================================= 
// DIGITAL_PR_CF_XXX property support services 
// ============================================================================= 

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
// PHX_CF_EXEC Property
// ***************************************************************************** 

class PHX_CF_EXEC : public UTL_PROPERTY_STRUCT
{
public:
    PHX_CF_EXEC () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_CF_EXEC,
                        GetUsageFlags(true, false, false, true, false, false, false))
    {
    }
    
    void Read(UTL_GENERIC_STRUCT & value);
};

void PHX_CF_EXEC::Read(UTL_GENERIC_STRUCT & value)
{
    UTL_CaptureFailsStruct &info = (UTL_CaptureFailsStruct &)value;

    // Validate the input parameters
    if ((info.Task != UTLDigitalFailsCache::FailCycles) && (info.Task != UTLDigitalFailsCache::AllCycles))
        info.Task = UTLDigitalFailsCache::FailCycles; // Default to capture fails

    // Figure out how drivers connected to my pins
    UTL_PIN2DRIVER_LIST drivers;
    pMan -> GetDrivers(DIGITAL_PR_DT_CF_EXEC, info.Pins, drivers);
    if (drivers.size() > 0) {
        int ii = 0;
        unsigned int ref_start = (info.StartCycle == UTL_VOID) ? 0 : (unsigned int)info.StartCycle;
        UTLDigitalFailsCache FCache(UTLDigitalFailsCache::DigitalFailTask(info.Task), info.Pins, info.MaxFails, ref_start);
        UTL_DTCaptureFailsStruct DTinfo(info.Task, info.BurstId, info.Pins, info.MaxFails);
        DTinfo.Slice = FCache.GetSlices();
        DTinfo.ValidSlice = FCache.GetValidSlice();

        // Initialize the DigitalType structures
        std::map<UTL_DRIVER*, UTL_DTCaptureFailsResStruct> &resmap = DTinfo.GetResultStructMap();
        int nsites = ActiveSites.GetLargestSite() + 1;
        for (ii = 0; ii < drivers.size(); ii++) {
            UTL_DRIVER *drv = drivers[ii].Driver;
            if (drv != NULL) {
                resmap[drv].Pins = drivers[ii].Pins;
                resmap[drv].Fails = NULL; // Phase zero should not be collecting, make sure DigitalType won't work
                resmap[drv].TotalCycles.resize(DTinfo.Slice.size(), 0);
                resmap[drv].Done = false;
                resmap[drv].StartCycle = FCache.GetStartCycle();
            }
        }

        // loop the Digital types to interpret the last results and setup for next execution.
        // This will start with the Digital types just doing the setup (Phase == 0).
        bool not_done = true;
        DTinfo.Phase = 0;
        std::map<UTL_DRIVER*, UTL_DTCaptureFailsResStruct>::iterator it1;
        std::vector<unsigned int> TotalCycles;
        TotalCycles.resize(DTinfo.Slice.size(), 0);
        while(not_done) {
            // Assign the fail records from the Fail Cache
            if (DTinfo.Phase > 0) {
                for (ii = 0; ii < drivers.size(); ii++) {
                    UTL_DRIVER *drv = drivers[ii].Driver;
                    if (drv != NULL)
                        resmap[drv].Fails = FCache.GetArray(*drv, DTinfo.Phase);
                }
            }
            // Execute DigitalType drivers
            pMan->ReadPropertyPerDriverList(DIGITAL_PR_DT_CF_EXEC, DTinfo, drivers);
            // Figure out if we can terminate
            if (DTinfo.Phase > info.MaxExec)
                not_done = false;
            else {
                bool all_done = true;
                for (it1 = resmap.begin(); it1 != resmap.end(); ++it1) {
                    if ((it1 -> second.HasError == false) && (it1 -> second.Done == false))
                        all_done = false;
                    for (ii = 0; ii < it1 -> second.TotalCycles.size(); ii++)
                        if (it1 -> second.TotalCycles[ii] > TotalCycles[ii])
                            TotalCycles[ii] = it1 -> second.TotalCycles[ii];
                }
                if (all_done)
                    not_done = false;
            }
            // Until digital types say they are done, do the next execution
            if (not_done) {
                pMan->WriteProperty(DIGITAL_PR_PB_PAT_START, IntS(info.BurstId));
            }
            DTinfo.Phase++;
        }
        FCache.SetTotalCycles(TotalCycles);
        FCache.ProcessFails((info.Pack == DIGITAL_PACK_BY_CYCLE) ? UTLDigitalFailsCache::PackByCycle : UTLDigitalFailsCache::PackByPins, info.Data);
        DTinfo.Phase = -1;
        pMan->ReadPropertyPerDriverList(DIGITAL_PR_DT_CF_EXEC, DTinfo, drivers); // call for restore
    }
}

// ***************************************************************************** 

void DIGITAL_PHX_DRIVER::InitializeFailLog()
{
    pMan = GetPropertyManager();

    RegisterProperty (new PHX_CF_EXEC ());
}
