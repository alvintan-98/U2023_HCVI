// ***************************************************************************** 
// UTLWFCaptureSupport.cpp
// Model support library functions and classes
// ***************************************************************************** 

#include "ErrorMgmt.hxx"
#include "TestProg.hxx"
#include "symtab.hxx"
#include "BaseObjSupport.h"
#include "vector"
#include "map"
#include "queue"
#include <dev/UTLWFCaptureSupport.h>
#include "PatternDebug.hxx"

using namespace std;

// Capture.

#define UTLCAPTURE_ID_SHIFT         0           // index info is at bit zero
#define UTLCAPTURE_ID_MASK          0x0000FFFF  // 16 bits for index information
#define UTLCAPTURE_ROW_SHIFT        16          // capture row is at bit 16
#define UTLCAPTURE_ROW_MASK         0xFFFF0000  // 16 bits for capture row number


static unsigned int CachedID = 0xFFFFFFFF;
static BaseSymbol *CachedPtr = NULL;



UTLWFCaptureGlobalParams::UTLWFCaptureGlobalParams() : 
    site(UTL::NO_SITES), 
    numberVoltageSteps(0),
    resolution(5e-9),
    duration(0.0),
    onContinuousFunctionCall(UTL::UTL_VOID)
{}

UTLWFCaptureSliceParams::UTLWFCaptureSliceParams() : 
    startTriggerType(UTLWFCaptureTriggerCount), 
    stopTriggerType(UTLWFCaptureTriggerCount),
    slice(UTLDigitalSlice(0,1)),
    startCycle(-1),
    cycleCount(-1),
    startPlid(-1),
    stopPlid(-1),
    maxPeriod(TR_NO_FLOAT)
{}

UTLWFCaptureRowParams::UTLWFCaptureRowParams() :
    rowType(UTLWFCaptureRowDisabled),
    high(0.0), low(0.0),
    highVoltageType(UTLWFCaptureNoVoltage),
    lowVoltageType(UTLWFCaptureNoVoltage)
{}


///////////////////////////////////////////////////////////////////////////////////////////
///
UTLWFCaptureSupport::
UTLWFCaptureSupport() : UTLBaseWrapper(UTLBaseWrapper::WF_CAPTURE), CachedSymbol(NULL), CachedID(-1)
{
}

UTLWFCaptureSupport::
UTLWFCaptureSupport(const unsigned int code) : UTLBaseWrapper(UTLBaseWrapper::WF_CAPTURE, code), CachedSymbol(NULL), CachedID(-1)
{
}

UTLWFCaptureSupport::
UTLWFCaptureSupport(const UTLWFCaptureSupport&ot) : UTLBaseWrapper(ot), CachedSymbol(NULL), CachedID(-1)
{
}

UTLWFCaptureSupport & UTLWFCaptureSupport::
operator = (const UTLWFCaptureSupport &ot)
{
    CachedSymbol = NULL;
    CachedID = -1;
    SetID(ot.GetID());
    return *this;
}

UTLWFCaptureSupport::
~UTLWFCaptureSupport()
{
}

BaseSymbol*
UTLWFCaptureSupport::GetPtr()
{
    int id = GetID();
    if (id != CachedID)
    {
        CachedSymbol = EV_CURTP->GetObject(id);
        CachedID = id;
    }
    return (UTL_FaultIfNull(CachedSymbol, __FILE__, __LINE__));
}

const BaseSymbol*
UTLWFCaptureSupport::GetPtr() const
{
    UTLWFCaptureSupport *non_const_this = const_cast<UTLWFCaptureSupport*>(this);
    BaseSymbol* ptr = non_const_this->GetPtr();
    return (const_cast<const BaseSymbol*>(ptr));
}

UTLWFCaptureGlobalParams UTLWFCaptureSupport::
GetGlobalParams () const
{
    UTLWFCaptureGlobalParams params;
    const BaseSymbol* obj = GetPtr();

    if (obj->GetType() == EV_WFCAPTURE)
    {
        const EVW_WFCapture *wfCaptureObj = static_cast<const EVW_WFCapture *>(obj);
        const EVw_WFCaptureGlobalCache &cacheGlobal = wfCaptureObj->GetCacheGlobal();

        params.site = static_cast<UTL::SITE> (EV_CURTP->GetDisplayableSite() -1 + UTL::SITE_1);
        UTL_FunctionCall *funcCall =  wfCaptureObj->GetOnContinuousFunctionCall();
        if (funcCall)
            params.onContinuousFunctionCall = funcCall->GetName(); 

        params.duration = cacheGlobal.GetDuration();
        params.numberVoltageSteps = cacheGlobal.GetVoltageSteps();
        params.resolution = cacheGlobal.GetResolution();
    }
    else if (obj->GetType() == EV_PATTERN_DEBUG)
    {
        const EVO_PatternDebug *patdbgObj = static_cast<const EVO_PatternDebug *>(obj);
        params.site = static_cast<UTL::SITE> (EV_CURTP->GetDisplayableSite() -1 + UTL::SITE_1);

        const EVD_HWWaveformData &wfData = patdbgObj->GetWFData ();
        params.numberVoltageSteps = (int)wfData.GetVoltageStepValue();
        params.resolution = wfData.GetResolutionValue();
        if (params.resolution == TR_NO_FLOAT)
            params.resolution = 5.0e-9;
        params.duration = EV_CURTP->Stage3()->TicksToTime(wfData.GetStop() - wfData.GetStart());
    }
    return params;
}

UTLWFCaptureSliceParams UTLWFCaptureSupport::
GetSliceParams (const UTLDigitalSlice &slice, double refTime) const
{
    UTLWFCaptureSliceParams params;
    const BaseSymbol* obj = GetPtr();

    if (obj->GetType() == EV_WFCAPTURE)
    {
        const EVW_WFCapture *wfCaptureObj = static_cast<const EVW_WFCapture *>(obj);

        params.slice = slice;

        const EVw_WFCaptureGlobalCache &cacheGlobal = wfCaptureObj->GetCacheGlobal();

        cacheGlobal.GetStartStopFromReference (slice, params.startCycle, params.startTime, params.cycleCount, refTime);
        params.refTime = refTime;
        params.startPlid = cacheGlobal.GetStartPlid();
        params.startTriggerType = (params.startPlid == -1) ? UTLWFCaptureTriggerCount : UTLWFCaptureTriggerLabel;

        params.stopPlid = cacheGlobal.GetStopPlid();
        params.stopTriggerType = (params.stopPlid == -1) ? UTLWFCaptureTriggerCount : UTLWFCaptureTriggerLabel;
        params.maxPeriod = cacheGlobal.GetMaxPeriod(slice);
    }
    else if (obj->GetType() == EV_PATTERN_DEBUG)
    {
        const EVO_PatternDebug *patdbgObj = static_cast<const EVO_PatternDebug *>(obj);
        params.slice = slice;

        patdbgObj->GetStartStopFromReference (slice, params.startCycle, params.startTime, params.cycleCount, refTime);
        params.startTriggerType = UTLWFCaptureTriggerCount;
        params.stopTriggerType = UTLWFCaptureTriggerCount;
        params.refTime = refTime;
//        params.maxPeriod = patdbgObj->GetMaxPeriod(slice);
    }
    return params;
}

int UTLWFCaptureSupport::
GetNumRows() const
{
    const BaseSymbol* obj = GetPtr();

    if (obj->GetType() == EV_WFCAPTURE)
    {
        const EVW_WFCapture *wfCaptureObj = static_cast<const EVW_WFCapture *>(obj);
        return wfCaptureObj->NumRows();
    }
    else if (obj->GetType() == EV_PATTERN_DEBUG)
    {
        return 1;
    }
    return 0;
}

UTLWFCaptureRowParams UTLWFCaptureSupport::
GetRowParams(int rowIndex) const
{
    UTLWFCaptureRowParams rowParams;
    const BaseSymbol* obj = GetPtr();

    if (obj->GetType() == EV_WFCAPTURE)
    {
        const EVW_WFCapture *wfCaptureObj = static_cast<const EVW_WFCapture *>(obj);
        if (rowIndex >= 0 && rowIndex < wfCaptureObj->NumRows())
        {
            const EVw_WFCaptureRow *wfCaptureRow = wfCaptureObj->GetRow(rowIndex);

            // row pgid
            Expr* rowPins = wfCaptureRow->GetPins();
            if (rowPins)
                rowParams.pins = UTL_GetPinMLFromPgid(rowPins->GetPgid());
            // row type
            if (wfCaptureRow->GetRowEnable() && wfCaptureRow->GetResponseEnable())
            {
                rowParams.rowType = UTLWFCaptureRowTrilevel;
                const Expr *responseLow = wfCaptureRow->GetResponseVOL();
                if (responseLow)
                {
                    rowParams.low = static_cast<double>(responseLow->GetValue());
                    if (responseLow->GetString() == NULL || strlen(responseLow->GetString()) == 0)
                        rowParams.lowVoltageType = UTLWFCaptureNoVoltage;
                    else if (responseLow->GetFundementalType() == EXPR_RATIO)
                        rowParams.lowVoltageType = UTLWFCaptureRatioVoltage;
                    else
                        rowParams.lowVoltageType = UTLWFCaptureFixedVoltage;
                }
                const Expr *responseHigh = wfCaptureRow->GetResponseVOH();
                if (responseHigh)
                {
                    rowParams.high = static_cast<double>(responseHigh->GetValue());
                    if (responseHigh->GetString() == NULL || strlen(responseHigh->GetString()) == 0)
                        rowParams.highVoltageType = UTLWFCaptureNoVoltage;
                    else if (responseHigh->GetFundementalType() == EXPR_RATIO)
                        rowParams.highVoltageType = UTLWFCaptureRatioVoltage;
                    else
                        rowParams.highVoltageType = UTLWFCaptureFixedVoltage;
                }
            }
            else if (wfCaptureRow->GetRowEnable() && wfCaptureRow->GetScopeEnable())
            {
                rowParams.rowType = UTLWFCaptureRowScope;
                const Expr* scopeLow = wfCaptureRow->GetScopeLowLevel();
                if (scopeLow)
                {
                    rowParams.low = static_cast<double>(scopeLow->GetValue());
                    rowParams.lowVoltageType = UTLWFCaptureMinMaxVoltage;
                }
                const Expr* scopeHigh = wfCaptureRow->GetScopeHighLevel();
                if (scopeHigh)
                {
                    rowParams.high = static_cast<double>(scopeHigh->GetValue());
                    rowParams.highVoltageType = UTLWFCaptureMinMaxVoltage;
                }
            }
            else
                rowParams.rowType = UTLWFCaptureRowDisabled;
        }
    }
    else if (obj->GetType() == EV_PATTERN_DEBUG)
    {
        const EVO_PatternDebug *patdbgObj = static_cast<const EVO_PatternDebug *>(obj);
        EVO_PatSetup* patsetup = EV_CURTP->GetActivePatSetup();
        if (patsetup)
            rowParams.pins = UTL_GetPinMLFromPgid(patsetup->GetPatSetupPgid ());
        rowParams.rowType = UTLWFCaptureRowTrilevel;
        rowParams.lowVoltageType = UTLWFCaptureRatioVoltage;
        rowParams.low = .5;
        rowParams.highVoltageType = UTLWFCaptureRatioVoltage;
        rowParams.high = .5;
    }
    return rowParams;
}

bool UTLWFCaptureSupport::
GetHaltFlag()
{
    return EVW_WFCapture::HaltFlag();
}

void UTLWFCaptureSupport::
SetProgressMax(int total)
{
    BaseSymbol* obj = GetPtr();
    if (obj->GetType() == EV_WFCAPTURE)
    {
        EVW_WFCapture *wfCaptureObj = static_cast<EVW_WFCapture *>(obj);
        wfCaptureObj->GetProgressObj().Calc(total);
    }
}

void UTLWFCaptureSupport::
Advance()
{
    BaseSymbol* obj = GetPtr();
    if (obj->GetType() == EV_WFCAPTURE)
    {
        EVW_WFCapture *wfCaptureObj = static_cast<EVW_WFCapture *>(obj);
        wfCaptureObj->GetProgressObj().Advance(wfCaptureObj);
    }
}

EVW_WFDataLog * UTLWFCaptureSupport::
GetResultDatalog()
{
    EVW_WFDataLog *datalog = NULL;
    BaseSymbol* obj = GetPtr();

    if (obj->GetType() == EV_WFCAPTURE)
    {
        EVW_WFCapture *wfCaptureObj = static_cast<EVW_WFCapture *>(obj);
        datalog = wfCaptureObj->GetResultDatalog();
    }
    else if (obj->GetType() == EV_PATTERN_DEBUG)
    {
        EVO_PatternDebug *patdbgObj = static_cast<EVO_PatternDebug *>(obj);
        EVD_HWWaveformData &wfdata = patdbgObj->GetWFData ();
        datalog = wfdata.GetDLogNew ();
    }
    return datalog;
}

EVW_WFC_Waveform * UTLWFCaptureSupport::
GetResultWaveform(int pinPgid)
{
    return EVW_WFCapture::GetResponseWFByPgid(pinPgid);
}

EVW_WFC_Waveform * UTLWFCaptureSupport::
GetResultAnalogWaveform(int pinPgid)
{
    return EVW_WFCapture::GetScopeWFByPgid(pinPgid);
}

void UTLWFCaptureSupport::
TrilevelReportWaveform(int phase, int pinPgid, int pf_mask, double resolution, const std::vector<std::pair<double,char> >& transitionTimeStatePairs)
{
    EVW_WFC_Waveform *wf = GetResultWaveform(pinPgid);
    if (wf)
        wf->ReportWF(pf_mask, resolution, transitionTimeStatePairs);
}

void UTLWFCaptureSupport::
TrilevelFinalizeWaveform(int pinPgid, double duration, double hw_resolution)
{
    EVW_WFDataLog *datalog = UTL_FaultIfNull(GetResultDatalog(), __FILE__, __LINE__);
    EVW_WFStreamHdl stream = datalog->GetStream(pinPgid, EVW_WFCResponse);
    EVW_WFC_Waveform *wf = GetResultWaveform(pinPgid);
    if (datalog && wf && stream >= 0)
    {
        datalog->ProcessStream(stream);
        wf->GenResponseWF(datalog, duration);
    }
}


void UTLWFCaptureSupport::
ScopeReportWaveform (int phase, int pinPgid, int pf_mask, double resolution, double low_level, double high_level, const std::vector<std::pair<double,char> > &transSampleStatePairs)
{
    EVW_WFDataLog *datalog = UTL_FaultIfNull(GetResultDatalog(), __FILE__, __LINE__);
    EVW_WFStreamHdl stream = datalog->GetStream(pinPgid, EVW_WFCAnalogWaveform);
    EVW_WFC_Waveform *wf = GetResultAnalogWaveform(pinPgid);
    if (datalog && wf && stream >= 0)
    {
        datalog->ProcessStream(stream);
        wf->ReportWF(pf_mask, resolution, low_level, high_level, transSampleStatePairs);
    }
}

void UTLWFCaptureSupport::
ScopeFinalizeWaveform (int pinPgid, double duration, double hw_resolution)
{
    EVW_WFDataLog *datalog = UTL_FaultIfNull(GetResultDatalog(), __FILE__, __LINE__);
    EVW_WFStreamHdl stream = datalog->GetStream(pinPgid, EVW_WFCAnalogWaveform);
    EVW_WFC_Waveform *wf = GetResultAnalogWaveform(pinPgid);
    if (datalog && wf && stream >= 0)
    {
        datalog->ProcessStream(stream);
        wf->GenScopeWF(datalog, duration);
    }
}

