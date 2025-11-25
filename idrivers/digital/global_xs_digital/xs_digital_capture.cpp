// ***************************************************************************** 
// xs_digital_capture.cpp
// ***************************************************************************** 
#include "xs_digital.h"
#include "dev/UTLDigitalSupport.h"
#include "XS_WFCaptureSupport.h"
//#include "xs_digital_capture.h"
#include <Profiler/Region_Timer.hxx>
#undef TC
#include <boost/foreach.hpp>

using namespace std;
using namespace LTXC;

static UTL_PROPERTY_MANAGER *pMan = NULL;

static UTL_PROPERTY_DESCRIPTION GetUsageFlags(bool RD, bool WR, bool VL, bool
DC, bool NI, bool RND)
{
    int ret = (UTL_PROPERTY_WITHOUT_GLOBAL_SS);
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



void CaptureStartBurst()
{
    Region_Timer rt( "CaptureStartBurst", __FILE__, __LINE__, 0 );
    XS_WFCManager::XsStartBurst();
}

//
// Capture tool has a feature called the On Continuous Function Call. The idea
// is that if capture tool encounters a pattern looking on a continuous flag, 
// we call a callback that gives the user a chance to clear the flag. This allows
// capture to work on patterns that otherwise would never complete.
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
        burstDone = XS_WFCManager::XsWaitForBurstDone();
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
     
    return ((bool) burstDone && !haltFlag && !myTimeOut.isDone());
}

//
// This property is used to save any hardware state that might be modified by the capture execution.
class XS_WFCP_SAVE : public UTL_PROPERTY_INT_PINML
{
public:
    XS_WFCP_SAVE () :UTL_PROPERTY_INT_PINML(
                  UTL::DIGITAL_PR_WFCP_SAVE,
                  GetUsageFlags(false, true, false, false, false, false)) {}

    void Write(const utl_IPinML& pins, const int & value);
};

void
XS_WFCP_SAVE::Write(const utl_IPinML& pins, const int & value)
{
    Region_Timer rt (__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);

    XS_WFCManager *wfcpMgr(XS_WFCManager::getInstance());
    UTLWFCaptureSupport wfCapture(value);
    wfcpMgr->ProcessGlobalParams(wfCapture, pins);
    wfcpMgr->SaveSliceRegisters ();
    wfcpMgr->SavePinRegisters (pins);
}

//
// This property is used to restore the saved hardware state
class XS_WFCP_RESTORE : public UTL_PROPERTY_INT
{
public:
    XS_WFCP_RESTORE () : UTL_PROPERTY_INT(
                    UTL::DIGITAL_PR_WFCP_RESTORE,
                    GetUsageFlags(false, true, false, false, false, false)){}
    void Write(const int & value);
};

void
XS_WFCP_RESTORE::Write(const int & value)
{
    Region_Timer rt (__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);
    XS_WFCManager *wfcpMgr(XS_WFCManager::getInstance());
    wfcpMgr->RestorePinRegisters ();
    wfcpMgr->RestoreSliceRegisters ();
}

//
// This property is used to set up the capture progress bar. To do this, 
// it invokes the Read method on the DIGITAL_PR_DT_WFCP_PROGRESS_CALC property
// in the digital type drivers. Those drivers will modify the return struct
// to contain the max number of pattern exections required to do the response
// capture and the max number of pattern executions required to do the scope capture.
// The sum of these is the total number of pattern executions and will be the
// max value for our progress bar.
class XS_WFCP_PROGRESS_CALC : public UTL_PROPERTY_INT_PINML
{
public:
    XS_WFCP_PROGRESS_CALC () :UTL_PROPERTY_INT_PINML(
                    UTL::DIGITAL_PR_WFCP_PROGRESS_CALC,
                    GetUsageFlags(false, true, false, false, false, false)) {}

    void Write(const utl_IPinML & pins, const int & value);
};

void
XS_WFCP_PROGRESS_CALC::Write(const utl_IPinML & pins, const int & value)
{
    Region_Timer rt(__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);
    unsigned int id = (unsigned int)value;

    UTLWFCaptureSupport wfCapture(id);
    UTLWFCaptureGlobalParams globalParams(wfCapture.GetGlobalParams());
    int total = 0;
    // try
    {
        XS_WFCManager *wfcpMgr(XS_WFCManager::getInstance());
        wfcpMgr->ProcessGlobalParams(wfCapture, pins);

        // Get the responseLog / scopeLog enables
        bool trilevelEnabled(false), scopeEnabled(false); // true if this slice contains rows with trilevel/scope

        // No need to iterate per slice since numBursts depends only on resolution vs. 
        // sample period and burst duration vs DCM size (all these variables are not slice 
        // dependent)
        for (int idx(0), numRows(wfCapture.GetNumRows()); idx < numRows && !(trilevelEnabled && scopeEnabled); ++idx)
        {
            UTLWFCaptureRowParams rowParams(wfCapture.GetRowParams(idx));
            if (rowParams.rowType != UTLWFCaptureRowDisabled)
            {
                trilevelEnabled |= rowParams.rowType == UTLWFCaptureRowTrilevel;
                scopeEnabled    |= rowParams.rowType == UTLWFCaptureRowScope;
                // else skip if row does not contain any XS1 pins
            }
            // else skip if row is not enabled
        }

        // Get the aproximated number of bursts per pair of voltage levels
        // resolution, duration, phaseIdxMax and numBursts (sliceless) are stored here
        int const numBurstsPerLevel((!trilevelEnabled && !scopeEnabled) ? -1 :
                                    wfcpMgr->getNumBursts());

        int numResponseIterations = (!trilevelEnabled) ? 0 : numBurstsPerLevel;
        // scope mode processes levels two at a time, so round the number of vsteps up to the next even number
        int numScopeIterations = (!scopeEnabled) ? 0 : numBurstsPerLevel * wfcpMgr->getVSteps(globalParams.numberVoltageSteps);
        total = numResponseIterations + numScopeIterations;

#ifdef XS1_WFC_DEBUG
        std::cout << "XS1_WFCP_PROGRESS_CALC::Read numResponseIterations=" << numResponseIterations << ", numScopeIterations=" << numScopeIterations << std::endl;
#endif
    }

    //
    // Store the results in the progress tracker object
    UTLWFCaptureSupport(id).SetProgressMax(total);
}

//
// This property executes the response waveform for the capture.
class XS_WFCP_TRI_LEVEL_EXEC : public UTL_PROPERTY_INT_PINML
{
public:
    XS_WFCP_TRI_LEVEL_EXEC () :UTL_PROPERTY_INT_PINML(
       UTL::DIGITAL_PR_WFCP_TRI_LEVEL_EXEC,
       GetUsageFlags(false, true, false, false, false, false)){}

    void Write(const utl_IPinML& pins, const int & value);
};

void
XS_WFCP_TRI_LEVEL_EXEC::Write(const utl_IPinML& pins, const int & value)
{
    Region_Timer rt (__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);
    unsigned int id = (unsigned int)value;   
    UTLWFCaptureSupport utlWFCapture(id);
    XS_WFCManager *wfcpMgr(XS_WFCManager::getInstance());

    FloatS Timeout;
    pMan->GetProperty(DIGITAL_PR_TIMEOUT, Timeout);
    UTLWFCaptureGlobalParams globalParams = UTLWFCaptureSupport(id).GetGlobalParams();

    bool burstDone = true;
    bool captureNotComplete = true;
    int iteration = 0;
    while (captureNotComplete && burstDone)
    {
        if ((burstDone = CaptureWaitForBurstDone(globalParams.onContinuousFunctionCall, Timeout)))
        {
            captureNotComplete = wfcpMgr->DoResponseLogStep (utlWFCapture, iteration, pins);
            if (captureNotComplete)
            {
                CaptureStartBurst();
                utlWFCapture.Advance();
            }
        }
        iteration++;
    }
}

//
//  This property executes the scope waveform for the capture.
class XS_WFCP_SCOPE_EXEC : public UTL_PROPERTY_INT_PINML
{
public:
    XS_WFCP_SCOPE_EXEC () :UTL_PROPERTY_INT_PINML(
       UTL::DIGITAL_PR_WFCP_SCOPE_EXEC,
       GetUsageFlags(false, true, false, false, false, false)) {}

    void Write(const utl_IPinML& pins, const int & value);
};


void
XS_WFCP_SCOPE_EXEC::Write(const utl_IPinML& pins, const int & value)
{
    Region_Timer rt (__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);
    unsigned int id = (unsigned int)value;   
    UTLWFCaptureSupport utlWFCapture(id);
    XS_WFCManager *wfcpMgr(XS_WFCManager::getInstance());

    FloatS Timeout;
    pMan->GetProperty(DIGITAL_PR_TIMEOUT, Timeout);
    UTLWFCaptureGlobalParams globalParams = UTLWFCaptureSupport(id).GetGlobalParams();

    bool burstDone = true;
    bool captureNotComplete = true;
    int iteration = 0;
    while (captureNotComplete && burstDone)
    {
        if ((burstDone = CaptureWaitForBurstDone(globalParams.onContinuousFunctionCall, Timeout)))
        {
            captureNotComplete = wfcpMgr->DoScopeLogStep (utlWFCapture, iteration, pins);
            if (captureNotComplete)
            {
                CaptureStartBurst();
                utlWFCapture.Advance();
            }
        }
        iteration++;
    }
}


void XS_DIGITAL_DRIVER::InitializeCapture()
{
    pMan = GetPropertyManager();

    RegisterProperty (new XS_WFCP_SAVE ());
    RegisterProperty (new XS_WFCP_RESTORE());
    RegisterProperty (new XS_WFCP_TRI_LEVEL_EXEC());
    RegisterProperty (new XS_WFCP_SCOPE_EXEC());
    RegisterProperty (new XS_WFCP_PROGRESS_CALC());
}




