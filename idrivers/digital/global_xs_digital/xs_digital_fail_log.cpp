// ***************************************************************************** 
// xs_digital_fail_log.cpp
// This is the global physical driver for the X series digital. It handles all 
// global digital properties of Fail log.
// ***************************************************************************** 

#ifndef UNISON_DRIVER_H
#endif

#ifndef	XS_DIGITAL_DRIVER_H
#include "xs_digital.h"
#endif

#ifndef UTL_DIGITAL_SUPPORT_H
#endif

#ifndef VIRTARRAY_HXX
#endif

#ifndef XS_CAPTURE_FAILS_H
#include <XS_CaptureFails.h>
#endif

#include "dev/UTLBurstSupport.h"
#include <primitives.h>

using namespace std;

static UTL_PROPERTY_MANAGER *pMan = NULL;

// ============================================================================= 
// Local utility 
// 
// ============================================================================= 


// ============================================================================= 
// Supports for UTL_CaptureFailsStruct
// 
// ============================================================================= 
enum CF_ERROR_TYPE {  // Any addition/removal should also change const char *CF_ErrorFormat
    Error_Scope = 0,
    Error_Context,
    Error_Param,
    Error_Param_SValue,
    Error_Unsupported,
    Error_Improper_Setup,
    Error_Etic_Error,
    Error_Invalid
}; // enum CF_ERROR_TYPE

const char *CF_ErrorFormat[] = {  // Uses enum CF_ERROR_TYPE as index
    "Attempt made to perform \"%s\" when no proper pattern setup object has set up.",           // Error_Scope
    "Attempt made to perform \"%s\" when no %s pattern setup object is in scope.",              // Error_Context
    "Attempt made to perform \"%s\" with invalid parameter \"%s\" setting.",                    // Error_Param
    "Attempt made to perform \"%s\" with invalid parameter \"%s (%s)\" setting.",               // Error_Param_SValue
    "Attempt made to perform \"%s\" which is not ready for this time.",                         // Error_Unsupported
    "Attempt made to perform \"%s\" while no proper parameter(s) set correctly.",               // Error_Improper_Setup
    "Attempt made to perform \"%s\" while Etic return error status %d.",                        // Error_Etic_Error
    "Illegal calls (only supported CaptureFailCycles, CaptureAllCycles)"                        // Error_Invalid
}; // const char *CF_ErrorFormat[]

const char *CF_FunctionName[] = {  // Uses enum UTL_CaptureFailsStruct::CaptureFailTaskType as index (File : /vobs/idrivers/include/dev/UTLDigitalSupport.h)
    "CaptureFailCycles",                                                    // FailCycles
    "CaptureAllCycles",                                                     // AllCycles
    "Illegal calls (only supported CaptureFailCycles, CaptureAllCycles)"    // Invalid_CF_TASK
}; // const char *CF_FunctionName[]

// ---------------------------------------------------------------------------

ostream &
operator<< (ostream &dout, const UTL_CaptureFailsStruct &obj)
{
    dout << "DebugDump of UTL_CaptureFailsStruct:" << endl;
    dout << "    Task = " << obj.Task << endl;
    dout << "    Pins = " << obj.Pins << endl;
    dout << "    BurstId = " << obj.BurstId << endl;
    dout << "    MaxExec = " << obj.MaxExec << endl;
    dout << "    MaxFails = " << obj.MaxFails << endl;
    dout << "    StartCycle = " << obj.StartCycle << endl;
    dout << "    Pack = " << obj.Pack << endl;
    return (dout);
} // operator<< ()

// ============================================================================= 
// Static / Generic Data shared by Properties classes for the fails log interface
// ============================================================================= 

// ***************************************************************************** 
// general service

static UTL_PROPERTY_DESCRIPTION GetUsageFlags (bool RD, bool WR, bool VL, bool DC, bool CO, bool WCC, bool RND)
{
    int ret = (UTL_PROPERTY_WITHOUT_GLOBAL_SS);
    if (RD == false) ret |= UTL_PROPERTY_WITHOUT_READ;
    if (WR == false) ret |= UTL_PROPERTY_WITHOUT_WRITE;
    if (VL == false) ret |= UTL_PROPERTY_WITHOUT_VALIDATE;
    if (CO) {
        ret |= UTL_PROPERTY_CACHE_ONLY;
    }
    else if (DC) {
        ret |= UTL_PROPERTY_WITHOUT_CACHE;
    }
    if (WCC) ret |= UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS;
    if (RND) 
    	UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
						"The Round property method is no longer supported.",
						NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return UTL_PROPERTY_DESCRIPTION(ret);
} // GetUsageFlags ()

// ***************************************************************************** 
// Properties classes
class XS_CF_EXEC;

// *****************************************************************************
// XS_CF_EXEC Property
                        
// Note that Should use value is IntM1D reference
// 
class XS_CF_EXEC : public  UTL_PROPERTY_STRUCT  
{
public:
    XS_CF_EXEC () : UTL_PROPERTY_STRUCT(DIGITAL_PR_CF_EXEC, GetUsageFlags (true, false, false, true, false, false, false)) {
        // Intentionally kept blank
    } // XS_CF_EXEC ()
                                                                                              
    void Read (UTL_GENERIC_STRUCT &value);
}; // class XS_CF_EXEC

// ---------------------------------------------------------------------------
void
XS_CF_EXEC::Read (UTL_GENERIC_STRUCT &value)
{
    static UTL_DELAY_MANAGER*  delayMgr = UTL_DELAY_MANAGER::GetDelayManager();

    UTL_CaptureFailsStruct &info = (UTL_CaptureFailsStruct &)value;

    if (TR_DEBUG (PAT_SIM, BIT_16, FALSE)) {
        cout << info << endl;
    }

	    // wait for any delays requested by other instrument drivers before starting the burst and collection
    delayMgr->WaitForSystem();
    
    bool not_done = true;
    XS_CaptureFails CapFails(info);

    // Validate the input parameters
    if ((info.Task != UTLDigitalFailsCache::FailCycles) && (info.Task != UTLDigitalFailsCache::AllCycles))
        info.Task = UTLDigitalFailsCache::FailCycles;		// Default to capture fails
    
    // Figure out how drivers connected to my pins
    UTL_PIN2DRIVER_LIST drivers;
    pMan -> GetDrivers(DIGITAL_PR_CF_EXEC, info.Pins, drivers);
    if (drivers.size() > 0) {
        int ii;
        unsigned int ref_start = (info.StartCycle == UTL_VOID) ? 0 : (unsigned int)info.StartCycle;
        UTLDigitalFailsCache FCache(UTLDigitalFailsCache::DigitalFailTask(info.Task), info.Pins, info.MaxFails, ref_start);
        UTL_DTCaptureFailsStruct DTinfo(info.Task, info.BurstId, info.Pins, info.MaxFails);
        DTinfo.Slice = FCache.GetSlices();
        DTinfo.ValidSlice = FCache.GetValidSlice();
        
        // Initialize the DigitalType structures
        std::map<UTL_DRIVER*, UTL_DTCaptureFailsResStruct> &resmap = DTinfo.GetResultStructMap();
        int nsites = ActiveSites.GetLargestSite() + 1;
        for (ii = 0; ii < drivers.size(); ii++) {  //only one driver for XS.
            UTL_DRIVER *drv = drivers[ii].Driver;
            if (drv != NULL) {
                resmap[drv].Pins = drivers[ii].Pins;
                resmap[drv].Fails = NULL;		// Phase zero should not be collecting, make sure DigitalType won't work
                resmap[drv].TotalCycles.resize(DTinfo.Slice.size(), 0);
                resmap[drv].Done = false;
                resmap[drv].StartCycle = FCache.GetStartCycle();
            }
        }
        
        std::vector<unsigned int> TotalCycles;
        TotalCycles.resize(DTinfo.Slice.size(), 0);
        
        DTinfo.Phase = 1;
        
        // Assign the fail records from the Fail Cache
        std::map<UTL_DRIVER*, UTL_DTCaptureFailsResStruct>::iterator it1;
        for (ii = 0; ii < drivers.size(); ii++) {  //only one driver for XS.
            UTL_DRIVER *drv = drivers[ii].Driver;
            if (drv != NULL)
                resmap[drv].Fails = FCache.GetArray(*drv, DTinfo.Phase);
        }
    
        CapFails.Execute(DTinfo); // collect the actual fails
        
        for (it1 = resmap.begin(); it1 != resmap.end(); ++it1) {
            for (ii = 0; ii < it1 -> second.TotalCycles.size(); ii++)
                TotalCycles[ii] = it1 -> second.TotalCycles[ii];
        }
        
        
        FCache.SetTotalCycles(TotalCycles);
        FCache.ProcessFails((info.Pack == DIGITAL_PACK_BY_CYCLE) ? UTLDigitalFailsCache::PackByCycle : UTLDigitalFailsCache::PackByPins, info.Data);
    }
} // XS_CF_EXEC::Read ()


// ***************************************************************************** 

void XS_DIGITAL_DRIVER::InitializeFailLog ()
{
    pMan = GetPropertyManager ();
    // RegisterProperty calls should start here.
    RegisterProperty (new XS_CF_EXEC ());     // GD
} // XS_DIGITAL_DRIVER::InitializeFailLog ()

// ***************************************************************************** 
