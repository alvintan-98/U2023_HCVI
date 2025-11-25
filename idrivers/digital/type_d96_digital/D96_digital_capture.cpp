// *****************************************************************************
// d96_digital_capture.cpp
// *****************************************************************************
#include "D96_digital.h"
#include "DPIN96.h"
#include "DMD_WFCaptureSupport.h"
#include <math.h>
#include "DMD_BurstLoader.h"
#include "D96_Plid.h"
#include <Profiler/Region_Timer.hxx>
#include <vector>
#undef TC

using namespace std;
static UTL_PROPERTY_MANAGER *pMan = NULL;
static UTL_PROPERTY_DESCRIPTION GetUsageFlags(bool RD, bool WR, bool VL, bool DC, bool NI, bool RND)
{
    int ret = UTL_PROPERTY_WITHOUT_GLOBAL_SS;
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


UTLDigitalSlice GetD96Slice()
{
    utl_HWAttr D96_HWAttr = DIGITAL_D96_DRIVER::GetHwAttrFilter();
    UTLBurstExecSupport ActBurstSupport(UTLBurstExecSupport::GetActiveBurstId()); // we need this for the digital slices
    UTLDigitalSliceIter sliceIter = ActBurstSupport.GetDigitalSliceIter();
    sliceIter.Begin(D96_HWAttr);
    if (!sliceIter.End())
        return (*sliceIter);
    return UTLDigitalSlice(-1,-1); // invalid slice
}

PinML GetD96SlicePins()
{
    UTLBurstExecSupport ActBurstSupport(UTLBurstExecSupport::GetActiveBurstId()); // we need this for the digital slices
    return ActBurstSupport.GetPins(GetD96Slice());
}

//**********************************************************************************
// This property allows the digital type driver to report to the global
// driver the total number of pattern executions that will be required
// to perform the capture on this digital type. The number of pattern
// executions is broken up into number of executions for response low (tri-level exec)
// and the number of executions for scope log.
//
// Inputs:
//    UTL_WFCaptureProgressCalcStruct.wfCaptureId - the object ID used to instantiate the UTLWFCapture model support class
//
// Outputs:
//    UTL_WFCaptureProgressCalcPerDriverStruct.numResponseIterations - number of iterations required for response log
//    UTL_WFCaptureProgressCalcPerDriverStruct.numScopeIterations    - number of iterations required for scope log
class D96_WFCP_PROGRESS_CALC : public UTL_PROPERTY_STRUCT
{
public:

    D96_WFCP_PROGRESS_CALC () :UTL_PROPERTY_STRUCT(
                    UTL::DIGITAL_PR_DT_WFCP_PROGRESS_CALC,
                    GetUsageFlags(true, false, false, true, false, false)) {}

void Read(UTL_GENERIC_STRUCT & value);
};

void
D96_WFCP_PROGRESS_CALC::Read(UTL_GENERIC_STRUCT & value)
{
    try
    {
        UTL_WFCaptureProgressCalcStruct& wfcp = (UTL_WFCaptureProgressCalcStruct&)value;
        Region_Timer rt(__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);
        utl_HWAttr D96_HWAttr = DIGITAL_D96_DRIVER::GetHwAttrFilter();
        UTLWFCaptureSupport utlWFCapture(wfcp.wfCaptureId);

        //
        // D96 does not support MTD, so there will be only one slice if any
        UTLDigitalSlice d96Slice = GetD96Slice();
        if (d96Slice == UTLDigitalSlice(-1,-1))
            return;

        UTL_WFCaptureProgressCalcPerDriverStruct& wfcpd = wfcp.GetResultStruct(DIGITAL_D96_DRIVER::GetDriver());
        DMD_WFCPManager *wfcpMgr = DMD_WFCPManager::getInstance();
        DMD_WFCPContext *context = wfcpMgr->getContext();
        if (!context || !context->Valid())
            return;

        int maxTrilevelIterations = 0, maxScopeIterations = 0;
        PinML slicePinML = GetD96SlicePins();
        //
        // get capture parameters.
        UTLWFCaptureGlobalParams globalParams = utlWFCapture.GetGlobalParams();
        //
        // Get the number of samples per voltage level

        bool trilevelEnabled = false, scopeEnabled = false; // true if this slice contains rows with trilevel/scope
                                                            //
                                                            // Get the responseLog / scopeLog enables
        int numRows = utlWFCapture.GetNumRows();
        for (int i = 0; i < numRows; i++)
        {
            UTLWFCaptureRowParams rowParams = utlWFCapture.GetRowParams(i);
            // skip if row is not enabled
            if (rowParams.rowType == UTLWFCaptureRowDisabled)
                continue;

            // skip if row does not contain any d96 pins
            PinML rowPinML = rowParams.pins * slicePinML; // intersection of row pins and slice pins
            utl_IPinML rowIPinML = UTL_GetInternalPinML(rowPinML);
            if (!(rowIPinML.GetHWTypes(globalParams.site).Contains(D96_HWAttr)))
                continue;

            trilevelEnabled |= (rowParams.rowType == UTLWFCaptureRowTrilevel);
            scopeEnabled |= (rowParams.rowType == UTLWFCaptureRowScope);
        }
        //
        // Get the number of samples per voltage level
        int numSamples = 0;
        if( trilevelEnabled || trilevelEnabled )
        	numSamples = wfcpMgr->getNumSamples(globalParams.resolution);

        if (trilevelEnabled)
        {
            //
            // Get the number of samples per voltage level
            int numSamples = wfcpMgr->getNumSamples(globalParams.resolution);
            int trilevelIterationsThisSlice = numSamples * 2; // two voltage levels for tri-level exec
            maxTrilevelIterations = max(maxTrilevelIterations, trilevelIterationsThisSlice);
        }
        if (scopeEnabled)
        {   // scope mode processes levels two at a time, so round the number of vsteps up to the next even number
            //
            // Get the number of samples per voltage level
            int numSamples = wfcpMgr->getNumSamples(globalParams.resolution);
            int numVoltagePasses = globalParams.numberVoltageSteps + (globalParams.numberVoltageSteps % 2);
            int scopeIterationsThisSlice = numSamples * numVoltagePasses;
            maxScopeIterations = max(maxScopeIterations, scopeIterationsThisSlice);
        }
        wfcpd.numResponseIterations = maxTrilevelIterations;
        wfcpd.numScopeIterations = maxScopeIterations;
    }
    catch (ResetException& e)
    {
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, e.what(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    catch (CSCException& e)
    {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.getMessage().c_str(),
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    catch (std::exception& e)
    {
        if (!strcmp(e.what(), "User Reset occurred")) // hack! why isn't the ResetException being caught as ResetException?
            UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, e.what(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        else
        {
            std::string msg("Waveform Capture Abort!");
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.c_str(), NO_SITES,
                            UTL_VOID, __FILE__, __LINE__);
        }
    }
}

//**********************************************************************************
// This property generates the response log trace of the waveform capture.
// The process is broken up into pattern executions which are executed at
// the global driver level. The number of executions is the value determined
// in the DIGITAL_PR_DT_WFCP_PROGRESS_CALC property + 1. The additional iteration
// allows the driver to collect results from the final pattern execution and
// report the final waveform to the model support object.
//
// Each time this property is called, it needs to gather results from the
// previous pattern execution and set up the hardware for the next pattern
// execution.
//
// Inputs:
//     UTL_WFCaptureStruct.objectId - the object ID used to instantiate the UTLWFCapture model support class
//     UTL_WFCaptureStruct.iteration - which iteration of the pattern executions is being executed.
//
// Outputs:
//     There are no outputs via the property interface. The result waveform is passed into the model support
//     layer via the UTLWFCaptureResult model support object.
class D96_WFCP_TRI_LEVEL_EXEC : public UTL_PROPERTY_STRUCT_PINML
{
    public:
		D96_WFCP_TRI_LEVEL_EXEC () :UTL_PROPERTY_STRUCT_PINML(
						 UTL::DIGITAL_PR_DT_WFCP_TRI_LEVEL_EXEC,
						 GetUsageFlags(false, true, false, false, false, false))
		{
		}

        void Write(const utl_IPinML& all_pins, const UTL_GENERIC_STRUCT & value);
};

void D96_WFCP_TRI_LEVEL_EXEC::Write(const utl_IPinML& all_pins, const UTL_GENERIC_STRUCT& value)
{
    Region_Timer rt (__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);
    //
    // D96 does not support MTD, so there will be only one slice if any
    UTLDigitalSlice d96Slice = GetD96Slice();
    if (d96Slice == UTLDigitalSlice(-1,-1))
        return;

    CSCInstrumentType *instrument = DIGITAL_D96_DRIVER::GetInstrumentPtr();
    utl_HWAttr D96_HWAttr = DIGITAL_D96_DRIVER::GetHwAttrFilter();
    UTL_WFCaptureStruct & wfcr = (UTL_WFCaptureStruct &)value;
    UTLWFCaptureSupport utlWFCapture(wfcr.objectId);
    int iteration = wfcr.iteration;

    UTLWFCaptureGlobalParams globalParams = utlWFCapture.GetGlobalParams(); // get capture parameters.
    DMD_WFCPManager *wfcpMgr = DMD_WFCPManager::getInstance();
    DMD_WFCPContext *context = wfcpMgr->getContext();
    if (!context || !context->Valid())
        return;

    if (iteration == 0)
    {
        // Set active site.
        UTL_DMDSites dmdSites(instrument);
        dmdSites.setSite(UTL_DMDSites::getDMDSite(globalParams.site));
    }

    if (iteration > 0 && !wfcpMgr->CaptureInProgress()) // the capture is completed, nothing to do
        return;

    //
    // get the wave data.
    try
    {
        //
        // First execution, set up capture
        if (iteration == 0)
        {
            bool triLevelCap = false; // true if any row with d96 pins had response log enabled
                                      // Set up compare levels

            if (!(all_pins.GetHWTypes(globalParams.site).Contains(D96_HWAttr)))
                return;

            utl_IPinML pins(all_pins);
            pins.SetFilter(D96_HWAttr);

            wfcpMgr->setFocus_Actual(UTL_DMDSites::getDMDSite(globalParams.site), globalParams.resolution, pins);
            int numRows = utlWFCapture.GetNumRows();
            for (int i = 0; i < numRows; i++)
            {
                UTLWFCaptureRowParams rowParams = utlWFCapture.GetRowParams(i);
                if (rowParams.rowType != UTLWFCaptureRowTrilevel)
                    continue;

                // skip if row does not contain any d96 pins
                utl_IPinML rowIPinML = UTL_GetInternalPinML(rowParams.pins);
                if (!(rowIPinML.GetHWTypes(globalParams.site).Contains(D96_HWAttr)))
                    continue;

                rowIPinML.SetFilter(D96_HWAttr);
                triLevelCap = true;

                wfcpMgr->processCompareLevels(rowIPinML, rowParams.low, rowParams.lowVoltageType, rowParams.high, rowParams.highVoltageType);
                // start, stop cycles
            }
            if (!triLevelCap)
                wfcpMgr->release_Actual();
        }
        unsigned int nSample = wfcpMgr->getNumSamples(globalParams.resolution);
        //
        // Setup for the next pattern execution
        if (iteration <  nSample * 2)
        {
            wfcpMgr->getWaveSchemeData_Actual(iteration, nSample);
        }
        //
        // After last pattern execution, generate results
        else if (iteration == nSample * 2)
        {
            //
            // Process results of capture
            wfcpMgr->getTransInfoFromCaptureMemory(nSample);
            // fill trans array.
            map<csc::SignalID, DMD_WFCPTrilevelTransInfo *> transInfo;
            wfcpMgr->fillResponseDatalogStream(transInfo);
            for(const auto & iter : transInfo)
            {
                DMD_WFCPTrilevelTransInfo *info = iter.second;
                if (info)
                {
                    utlWFCapture.TrilevelReportWaveform(0, info->GetPgid(), 0x3, globalParams.resolution, info->GetTransitionVector());
                    utlWFCapture.TrilevelFinalizeWaveform(info->GetPgid(), wfcpMgr->getDuration(), 0.0);
                }
            }
            wfcpMgr->release_Actual();
        }
    }
    catch (ResetException& e)
    {
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, e.what(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        wfcpMgr->release_Actual();
    }
    catch (CSCException& e)
    {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.getMessage().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    catch (std::exception& e)
    {
        if (!strcmp(e.what(), "User Reset occurred")) // hack! why isn't the ResetException being caught as ResetException?
        {
            wfcpMgr->release_Actual();
            UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, e.what(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
        else
        {
            std::string msg("Waveform Capture Abort!");
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
    }
}

//**********************************************************************************
// This property generates the scope log trace of the waveform capture.
// The process is broken up into pattern executions which are executed at
// the global driver level. The number of executions is the value determined
// in the DIGITAL_PR_DT_WFCP_PROGRESS_CALC property + 1. The additional iteration
// allows the driver to collect results from the final pattern execution and
// report the final waveform to the model support object.
//
// Each time this property is called, it needs to gather results from the
// previous pattern execution and set up the hardware for the next pattern
// execution.
//
// Inputs:
//     UTL_WFCaptureStruct.objectId - the object ID used to instantiate the UTLWFCapture model support class
//     UTL_WFCaptureStruct.iteration - which iteration of the pattern executions is being executed.
//
// Outputs:
//     There are no outputs via the property interface. The result waveform is passed into the model support
//     layer via the UTLWFCaptureResult model support object.
class D96_WFCP_SCOPE_EXEC : public UTL_PROPERTY_STRUCT_PINML
{
public:
    D96_WFCP_SCOPE_EXEC() : UTL_PROPERTY_STRUCT_PINML(
       UTL::DIGITAL_PR_DT_WFCP_SCOPE_EXEC,
       GetUsageFlags(false, true, false, false, false, false))
    {
    }
    void Write(const utl_IPinML& all_pins, const UTL_GENERIC_STRUCT& value);
};

void D96_WFCP_SCOPE_EXEC::Write(const utl_IPinML& all_pins, const UTL_GENERIC_STRUCT& value)
{
    Region_Timer rt(__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);

    //
    // D96 does not support MTD, so there will be only one slice if any
    UTLDigitalSlice d96Slice = GetD96Slice();
    if (d96Slice == UTLDigitalSlice(-1,-1))
        return;

    CSCInstrumentType *instrument = DIGITAL_D96_DRIVER::GetInstrumentPtr();
    utl_HWAttr D96_HWAttr = DIGITAL_D96_DRIVER::GetHwAttrFilter();

    UTL_WFCaptureStruct& wfcr = (UTL_WFCaptureStruct&)value;
    UTLWFCaptureSupport utlWFCapture(wfcr.objectId);
    int iteration = wfcr.iteration;

    //
    // get capture parameters.
    UTLWFCaptureGlobalParams globalParams = utlWFCapture.GetGlobalParams(); // get capture parameters.
    int vsteps = globalParams.numberVoltageSteps + globalParams.numberVoltageSteps % 2; // we do 2 levels at once, so round up to an even number

    DMD_WFCPManager *wfcpMgr = DMD_WFCPManager::getInstance();
    DMD_WFCPContext *context = wfcpMgr->getContext();
    if (!context || !context->Valid())
        return;
    if (iteration > 0 && !wfcpMgr->CaptureInProgress()) // the capture is completed, nothing to do
        return;

    if (iteration == 0)
    {
        // set active site.
        UTL_DMDSites dmdSites(instrument);
        dmdSites.setSite(UTL_DMDSites::getDMDSite(globalParams.site));
    }
    unsigned int nSample = wfcpMgr->getNumSamples(globalParams.resolution);
    unsigned int nSamplePerVoltageStep = nSample * 2;
    int numIteration = nSample * vsteps;

    int numRows = utlWFCapture.GetNumRows();
    double lowLevels[numRows];
    double highLevels[numRows];
    int pgids[numRows];
    map<int, double> lowestLevels;
    map<int, double> highestLevels;
    set<int> pgidList;
    int numScopeRows = 0;


    try
    {
        //
        // On the first iteration of each voltage step
        if (iteration % nSamplePerVoltageStep == 0)
        {
            for (int rowIndex = 0; rowIndex < numRows; rowIndex++)
            {
                UTLWFCaptureRowParams rowParams = utlWFCapture.GetRowParams(rowIndex);
                if (rowParams.rowType != UTLWFCaptureRowScope)
                    continue;
                //
                // skip if row does not contain any d96 pins
                utl_IPinML rowIPinML = UTL_GetInternalPinML(rowParams.pins);
                if (!(rowIPinML.GetHWTypes(globalParams.site).Contains(D96_HWAttr)))
                    continue;

                rowIPinML.SetFilter(D96_HWAttr);

                lowLevels[numScopeRows] = rowParams.low;
                highLevels[numScopeRows] = rowParams.high;

                // remember the voltage range per-tester channel for this row
                for (utl_IPinMLIter pItr = rowIPinML.Begin(globalParams.site); !pItr.End(); pItr++)
                {
                    int pgid = (*pItr).GetPgid();
                    lowestLevels[pgid] = rowParams.low;
                    highestLevels[pgid] = rowParams.high;
                    pgidList.insert(pgid);
                }
                pgids[numScopeRows++] = UTL_GetPgidFromPinML(rowParams.pins);
            }
            //
            // each "step" actually covers two voltages.
            int step = (iteration / nSamplePerVoltageStep) * 2;
            //
            // Gather data from previous step
            if (iteration != 0)
            {
                wfcpMgr->getTransInfoFromCaptureMemory(nSample);
                double refTime = 0;

                // fill trans array. The transInfo is alpha-beta order for signalID.
                map<csc::SignalID, DMD_WFCPScopeTransInfo *> transInfo;
                wfcpMgr->fillScopeDatalogStream(transInfo, globalParams.resolution, step - 2);

                map<csc::SignalID, DMD_WFCPScopeTransInfo *>::iterator iter;
                for (iter = transInfo.begin(); iter != transInfo.end(); ++iter)
                {
                    DMD_WFCPScopeTransInfo *info = iter->second;
                    const int pf_mask = 3; // Use both comparators
                    int reportStep = step - 2; // we're reporting results from the previous step at this point.
                    if (info)
                    {
                        int pgid = info->GetPgid();
                        double stepVal = (highestLevels[pgid] - lowestLevels[pgid]) / vsteps;
                        double levelLo = lowestLevels[pgid] + reportStep * stepVal;
                        double levelHi = levelLo + stepVal;
                        utlWFCapture.ScopeReportWaveform (0, pgid, pf_mask, globalParams.resolution, 
                                                          levelLo, levelHi, info->GetTransitionVector());
                        if (iteration == numIteration)
                            // Finalize the capture waveform if this is the last iteration of the capture
                            utlWFCapture.ScopeFinalizeWaveform (pgid, wfcpMgr->getDuration(), 0.0);
                    }
                }
                wfcpMgr->release_Actual(); // counterpart to setFocus_Actual, frees up what was allocated there
            }
            //
            // Setup for new voltage step, if this is not the last iteration of the capture
            if (iteration != numIteration)
            {
                if (!(all_pins.GetHWTypes(globalParams.site).Contains(D96_HWAttr)))
                    return;
                utl_IPinML pins(all_pins);
                pins.SetFilter(D96_HWAttr);

                wfcpMgr->setFocus_Actual(UTL_DMDSites::getDMDSite(globalParams.site), globalParams.resolution, pins);
                // go through each step to capture and combine the data.
                for (int i = 0; i < numScopeRows; i++)
                {
                    double stepVal = (highLevels[i] - lowLevels[i]) / vsteps;
                    double levelLo = lowLevels[i] + step * stepVal;
                    double levelHi = levelLo + stepVal;
                    utl_IPinML rowPins = UTL_GetInternalPinML(UTL_GetPinMLFromPgid(pgids[i]));
                    wfcpMgr->processCompareLevels(rowPins, levelLo, levelHi);
                }
            }
        }
        //
        // Every iteration, setup for the next pattern execution
        if (iteration < numIteration)
        {
            int nSample = wfcpMgr->getNumSamples(globalParams.resolution);
            int iterationOfThisStep = iteration % (nSample * 2);
            wfcpMgr->getWaveSchemeData_Actual(iterationOfThisStep, nSample);
        }
    }
    catch (ResetException& e)
    {
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, e.what(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        wfcpMgr->release_Actual();
    }
    catch (CSCException& e)
    {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.getMessage().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    catch (std::exception& e)
    {
        if (!strcmp(e.what(), "User Reset occurred")) // hack! why isn't the ResetException being caught as ResetException?
        {
            UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, e.what(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
            wfcpMgr->release_Actual();
        }
        else
        {
            std::string msg("Waveform Capture Abort!");
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
    }
}

//**********************************************************************************
// This property is used to save any hardware state (e.g. compare levels) that needs
// to be restored after the capture. This property is also used to gather information
// about the burst execution (e.g. number of cycles, tset/fset per cycle, period per
// cycle, etc.)
// The property will be called twice with a burst execution in between the two calls.
// Iteration 0 should set up the hardware for the burst execution and store hardware state.
// Iteration 1 should read the results of the burst execution.
// This property is used for both waveform capture and pattern debug
//
// Inputs:
//     UTL_WFCaptureStruct.objectId - the object ID used to instantiate the UTLWFCapture model support class
//     UTL_WFCaptureStruct.iteration - 0 = before burst execution, 1 = after burst execution
class D96_WFCP_SAVE : public UTL_PROPERTY_STRUCT_PINML
{
    public:
		D96_WFCP_SAVE () :UTL_PROPERTY_STRUCT_PINML(
						  UTL::DIGITAL_PR_DT_WFCP_SAVE,
						  GetUsageFlags(false, true, false, false, false, false))
		{
		}
        void Write(const utl_IPinML& pins,  const UTL_GENERIC_STRUCT & value);
};

void D96_WFCP_SAVE::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    Region_Timer rt (__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);

    UTL_WFCaptureStruct& wfcr = (UTL_WFCaptureStruct&)value;
    unsigned int id = wfcr.objectId;
    //
    // D96 does not support MTD, so there will be only one slice if any
    UTLDigitalSlice d96Slice = GetD96Slice();
    if (d96Slice == UTLDigitalSlice(-1,-1))
        return;

    DMD_WFCPContext *context = DMD_WFCPManager::getInstance()->getContext();
    if (!context)
        return;

    CSCInstrumentType *instrument = DIGITAL_D96_DRIVER::GetInstrumentPtr();
    if (instrument == NULL) {
        return;
    }

    try
    {
        int iteration = wfcr.iteration;
        FloatS Timeout;
        pMan->GetProperty(DIGITAL_PR_TIMEOUT, Timeout);

        UTLWFCaptureSupport utlWFCapture(id);
        //
        // Iteration 0 saves hardware state and does setup for the pattern execution.
        // Iteration 1 processes the results of the execution, to gather info on
        // the pattern, tsets, fsets, cycle times, etc.
        if (iteration == 0)
        {
            // get global parameters.
            UTLWFCaptureGlobalParams globalParams = utlWFCapture.GetGlobalParams(); // get capture parameters.
            context->SetInstrumentInfo(instrument, Timeout, id, UTL_DMDSites::getDMDSite(globalParams.site));
            UTLWFCaptureSliceParams sliceParams = utlWFCapture.GetSliceParams(d96Slice);
            int start = 1;         // start cycle for trigger on count
            int capStartAddr = -1; // start address for trigger on label (-1 if trigger on count)
            int count = 1;          // stop count
            if (sliceParams.startTriggerType == UTLWFCaptureTriggerCount)
            {
                start = sliceParams.startCycle;
            }
            else
            {   // trigger on label
                D96_Plid d96_plid (d96Slice, sliceParams.startPlid);         // get the d96 specific version of the label
                capStartAddr = d96_plid.GetStartVector();                      // get the vector offset of the label
                capStartAddr += DMD_PatternAllocator::GetVMCAddr(d96_plid.GetPid());  // add the pattern load address
            } 
            if (sliceParams.stopTriggerType == UTLWFCaptureTriggerCount)
            {
                count = sliceParams.cycleCount;
            }
            else
            {
                // stop on label not supported
                throw runtime_error ("WaveformCapture: stop on label not supported on DPin96.");
            }
            context->saveContext(pins, capStartAddr, start, count);
        }
        else if (iteration == 1)
        {
            if (context->Valid())
                context->getSweepableEdges(pins); 
        }
    }
    catch (ResetException& e)
    {
        UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, e.what(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    catch (CSCException& e)
    {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.getMessage().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    catch (std::exception& e)
    {
        if (!strcmp(e.what(), "User Reset occurred"))  // hack! why isn't the ResetException being caught as ResetException?
            UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, e.what(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        else
        {
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.what(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        }
    }
}


//**********************************************************************************
// This property is used to restore any hardware state which was saved during
// DIGITAL_PR_DT_WFCP_SAVE.
// This property is used for both waveform capture and pattern debug
class D96_WFCP_RESTORE : public UTL_PROPERTY_STRUCT
{
    public:
		D96_WFCP_RESTORE () :UTL_PROPERTY_STRUCT( UTL::DIGITAL_PR_DT_WFCP_RESTORE,
							   GetUsageFlags(false, true, false, false, false, false))
		{
		}

        void Write(const UTL_GENERIC_STRUCT & value);
};

void D96_WFCP_RESTORE::Write(const UTL_GENERIC_STRUCT & value)
{
    Region_Timer rt (__PRETTY_FUNCTION__, __FILE__, __LINE__, 0);

    static DMD_WFCPContext *s_context = 0;
    //
    // D96 does not support MTD, so there will be only one slice if any
    UTLDigitalSlice d96Slice = GetD96Slice();
    if (d96Slice == UTLDigitalSlice(-1,-1))
        return;

    DMD_WFCPContext *context = DMD_WFCPManager::getInstance()->getContext();
    if ( !context )
	return;

    CSCInstrumentType *instrument = DIGITAL_D96_DRIVER::GetInstrumentPtr();
    if (instrument == NULL) {
        return;
    }

    FloatS Timeout = 0;
    unsigned int id = 0;

    if ( s_context != context ) {
	context->SetInstrumentInfo(instrument, Timeout, id, 0 );
	s_context = context;
    }
    context->restoreContext();
    DMD_WFCPManager::getInstance()->removeContext();

}


//**********************************************************************************
void DIGITAL_D96_DRIVER::InitializeCapture()
{
    pMan = GetPropertyManager();

    RegisterProperty (new D96_WFCP_PROGRESS_CALC());
    RegisterProperty (new D96_WFCP_TRI_LEVEL_EXEC());
    RegisterProperty (new D96_WFCP_SCOPE_EXEC());
    RegisterProperty (new D96_WFCP_SAVE ());
    RegisterProperty (new D96_WFCP_RESTORE());
}




