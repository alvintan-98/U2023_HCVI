// ***************************************************************************** 
// phx_digital_capture.cpp
// ***************************************************************************** 
#include "UnisonDriver.h"
#include "phx_digital.h"
#include "dev/UTLDigitalSupport.h"
#include "phx_digital_capture.h"
#include <Profiler/Region_Timer.hxx>
#undef TC
#include "dev/UTLWFCaptureSupport.h" // for UTLWFCaptureSupport

using namespace std;

static UTL_PROPERTY_MANAGER *pMan = NULL;

static UTL_PROPERTY_DESCRIPTION GetUsageFlags(bool RD, bool WR, bool VL, bool
DC, bool NI, bool RND)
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
extern void PhxStartBurst();

void CaptureStartBurst()
{
    Region_Timer rt( "CaptureStartBurst", __FILE__, __LINE__, 0 );
    pMan->WriteProperty(DIGITAL_PR_DT_PB_SET_EXEC_LAST, IntS(-1)); // passed value is unused
    pMan->WriteProperty(DIGITAL_PR_PB_PAT_START, IntS(-1));
}

//
// Capture tool has a feature called the On Continuous Function Call. The idea
// is that if capture tool encounters a pattern looking on a continuous flag, 
// we call a callback that gives the user a chance to clear the flag. This allows
// capture to work on patterns that otherwise would never complete.
extern bool PhxWaitForBurstDone(UTL_PROPERTY_MANAGER *pMan);
bool CaptureWaitForBurstDone(UTL::FunctionCall &funcObj, FloatS TimeoutSec)
{
    Region_Timer rt (__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);

    unsigned int timeoutMicroSec = TimeoutSec*1e6;
    LTXC::Cosmos::MicroSecDelay myTimeOut = timeoutMicroSec;
    BoolS burstDone = true;
    bool haltFlag = false;
    do
    {
        // Each type driver is expected to check locally for a timeout and abort the instruments
        // it controls.
        //
        // Returns false if the burst is left running due to a CPU loop on any instrument.
        // Returns true if the burst completed naturally on all instruments, or was forced to
        // stop due to a timeout on any instrument driver.
        burstDone = PhxWaitForBurstDone(pMan);
        //
        // If burst done is false, then some pattern is in a continuous loop.
        // Execute the OnContinuous callback if any.
        if (!burstDone && funcObj != UTL_VOID)
        {
            funcObj.Execute();
            myTimeOut = timeoutMicroSec; // reset the timeout
        }
        haltFlag = UTLWFCaptureSupport::GetHaltFlag();
    }
    while (!burstDone && !haltFlag && !myTimeOut.isDone());
     
    return (bool) burstDone;
}

//
// Cached list of drivers to be called for capture save. We want to remember these
// so that we can call the same drivers for the restore.
UTL_PIN2DRIVER_LIST cachedSaveDrivers;

//
// This property is used to save any hardware state that might be modified by
// the capture execution. This property is also used to gather information
// about the pattern execution.
PHX_WFCP_SAVE::PHX_WFCP_SAVE () :UTL_PROPERTY_INT_PINML(
                  UTL::DIGITAL_PR_WFCP_SAVE,
                  GetUsageFlags(false, true, false, false, false, false))
{
}

void
PHX_WFCP_SAVE::Write(const utl_IPinML& pins, const int & value)
{
    Region_Timer rt (__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);
    const PinML &CurrentPins = *pMan->GetCurrentPins();
    unsigned int id = value;
    FloatS Timeout;
    pMan->GetProperty(DIGITAL_PR_TIMEOUT, Timeout);
    UTLWFCaptureGlobalParams globalParams = UTLWFCaptureSupport(id).GetGlobalParams();
    //
    // Cache the driver list for the restore property
    pMan->GetDrivers (DIGITAL_PR_DT_WFCP_SAVE, CurrentPins, cachedSaveDrivers);
    //
    // The diamond capture tool does a single pattern execution to gather info about
    // the pattern. Iteration 0 sets up the HW for the execution and iteration 1
    // reads the results of the hardware execution.
    pMan->WriteProperty(DIGITAL_PR_DT_WFCP_SAVE, CurrentPins, UTL_WFCaptureStruct(id, 0));
    CaptureStartBurst();
    CaptureWaitForBurstDone(globalParams.onContinuousFunctionCall, Timeout);
    pMan->WriteProperty(DIGITAL_PR_DT_WFCP_SAVE, CurrentPins, UTL_WFCaptureStruct(id, 1));
}

//
// This property is used to restore the saved hardware state
PHX_WFCP_RESTORE::PHX_WFCP_RESTORE () : UTL_PROPERTY_INT(
                    UTL::DIGITAL_PR_WFCP_RESTORE,
                    GetUsageFlags(false, true, false, false, false, false))
{
}

void
PHX_WFCP_RESTORE::Write(const int & value)
{
    Region_Timer rt (__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);
    if (!cachedSaveDrivers.empty())
    {
        pMan->WritePropertyPerDriverList(DIGITAL_PR_DT_WFCP_RESTORE, UTL_WFCaptureStruct(value, 0), cachedSaveDrivers );
    }
    cachedSaveDrivers.clear();
}

//
// This property is used to set up the capture progress bar. To do this, 
// it invokes the Read method on the DIGITAL_PR_DT_WFCP_PROGRESS_CALC property
// in the digital type drivers. Those drivers will modify the return struct
// to contain the max number of pattern exections required to do the response
// capture and the max number of pattern executions required to do the scope capture.
// The sum of these is the total number of pattern executions and will be the
// max value for our progress bar.

PHX_WFCP_PROGRESS_CALC::PHX_WFCP_PROGRESS_CALC () :UTL_PROPERTY_INT_PINML(
                    UTL::DIGITAL_PR_WFCP_PROGRESS_CALC,
                    GetUsageFlags(false, true, false, false, false, false))
{
}

void
PHX_WFCP_PROGRESS_CALC::Write(const utl_IPinML & pins, const int & value)
{
    Region_Timer rt (__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);
    unsigned int id = (unsigned int)value;
    //
    // Call progress calc to figure out how many total pattern executions
    // are required to do the capture.
    UTL_WFCaptureProgressCalcStruct wfcp(id);
    pMan->ReadPropertyPerDriver(DIGITAL_PR_DT_WFCP_PROGRESS_CALC, wfcp);
    int numResponseIterations = 0, numScopeIterations = 0;
    std::map<UTL_DRIVER*, UTL_WFCaptureProgressCalcPerDriverStruct>& resmap = wfcp.GetResultStructMap();
    for(const auto & driverResult : resmap)
    {
        numResponseIterations = max(numResponseIterations, driverResult.second.numResponseIterations);
        numScopeIterations = max(numScopeIterations, driverResult.second.numScopeIterations);
    }
    int total = numResponseIterations + numScopeIterations;
    //
    // Store the results in the progress tracker object
    UTLWFCaptureSupport(id).SetProgressMax(total);
}

//
// This property executes the response waveform for the capture.
PHX_WFCP_TRI_LEVEL_EXEC::PHX_WFCP_TRI_LEVEL_EXEC () :UTL_PROPERTY_INT_PINML(
                 UTL::DIGITAL_PR_WFCP_TRI_LEVEL_EXEC,
                 GetUsageFlags(false, true, false, false, false, false))
{
}

void
PHX_WFCP_TRI_LEVEL_EXEC::Write(const utl_IPinML& pins, const int & value)
{
    Region_Timer rt (__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);
    unsigned int id = (unsigned int)value;   
    UTLWFCaptureSupport utlWFCapture(id);

    const PinML &CurrentPins = *pMan->GetCurrentPins();
    //
    // Call progress calc to figure out how many total pattern executions
    // are required to do the capture.
    UTL_WFCaptureProgressCalcStruct wfcp(id);
    pMan->ReadPropertyPerDriver(DIGITAL_PR_DT_WFCP_PROGRESS_CALC, wfcp);
    int numIterations = 0;
    std::map<UTL_DRIVER*, UTL_WFCaptureProgressCalcPerDriverStruct>& resmap = wfcp.GetResultStructMap();
    for(const auto & driverResult : resmap)
        numIterations = max(numIterations, driverResult.second.numResponseIterations);

    if (numIterations == 0) // no response log is enabled, return
        return;

    FloatS Timeout;
    pMan->GetProperty(DIGITAL_PR_TIMEOUT, Timeout);
    UTLWFCaptureGlobalParams globalParams = UTLWFCaptureSupport(id).GetGlobalParams();
    // Call the type drivers to do the capture
    bool burstDone = true;
    bool oneMoreTime = false;
    UTL_WFCaptureStruct captureStruct(id, 0);
    for (int iteration = 0; (iteration < numIterations || oneMoreTime) && burstDone; iteration++)
    {
        captureStruct.iteration = iteration;
        captureStruct.captureNotComplete = false;
        if ((burstDone = CaptureWaitForBurstDone(globalParams.onContinuousFunctionCall, Timeout))) {
            pMan->WriteProperty(DIGITAL_PR_DT_WFCP_TRI_LEVEL_EXEC, CurrentPins, captureStruct);
            if (iteration < numIterations || captureStruct.captureNotComplete)
            {
                CaptureStartBurst();
                utlWFCapture.Advance();
                oneMoreTime = true;  // we need to call the property one more time to read the result of this burst
            }
            else
                oneMoreTime = false;
        }
    }
}

//
//  This property executes the scope waveform for the capture.
PHX_WFCP_SCOPE_EXEC::PHX_WFCP_SCOPE_EXEC () :UTL_PROPERTY_INT_PINML(
                 UTL::DIGITAL_PR_WFCP_SCOPE_EXEC,
                 GetUsageFlags(false, true, false, false, false, false))
{
}


void
PHX_WFCP_SCOPE_EXEC::Write(const utl_IPinML& pins, const int & value)
{
    Region_Timer rt (__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);
    unsigned int id = (unsigned int)value;   
    UTLWFCaptureSupport utlWFCapture(id);

    const PinML &CurrentPins = *pMan->GetCurrentPins();
    //
    // Call progress calc to figure out how many total pattern executions
    // are required to do the capture.
    UTL_WFCaptureProgressCalcStruct wfcp(id);
    pMan->ReadPropertyPerDriver(DIGITAL_PR_DT_WFCP_PROGRESS_CALC, wfcp);
    int numIterations = 0;
    std::map<UTL_DRIVER*, UTL_WFCaptureProgressCalcPerDriverStruct>& resmap = wfcp.GetResultStructMap();
    for(const auto & driverResult : resmap)
        numIterations = max(numIterations, driverResult.second.numScopeIterations);

    if (numIterations == 0) // no response log is enabled, return
        return;

    FloatS Timeout;
    pMan->GetProperty(DIGITAL_PR_TIMEOUT, Timeout);
    UTLWFCaptureGlobalParams globalParams = UTLWFCaptureSupport(id).GetGlobalParams();
    //
    // Iterate over however many pattern executions are requires to do the capture
    bool burstDone = true;
    bool oneMoreTime = false;
    UTL_WFCaptureStruct captureStruct(id, numIterations);
    for (int iteration = 0; (iteration < numIterations || oneMoreTime) && burstDone; iteration++)
    {
        captureStruct.iteration = iteration;
        captureStruct.captureNotComplete = false;
        if ((burstDone = CaptureWaitForBurstDone(globalParams.onContinuousFunctionCall, Timeout))) {
            pMan->WriteProperty(DIGITAL_PR_DT_WFCP_SCOPE_EXEC, CurrentPins, captureStruct);
            if (iteration < numIterations || captureStruct.captureNotComplete)
            {
                CaptureStartBurst();
                utlWFCapture.Advance();
                oneMoreTime = true;  // we need to call the property one more time to read the result of this burst
            }
            else
                oneMoreTime = false;
        }
    }
}


void DIGITAL_PHX_DRIVER::InitializeCapture()
{
    pMan = GetPropertyManager();

    RegisterProperty (new PHX_WFCP_SAVE ());
    RegisterProperty (new PHX_WFCP_RESTORE());
    RegisterProperty (new PHX_WFCP_TRI_LEVEL_EXEC());
    RegisterProperty (new PHX_WFCP_SCOPE_EXEC());
    RegisterProperty (new PHX_WFCP_PROGRESS_CALC());
}

