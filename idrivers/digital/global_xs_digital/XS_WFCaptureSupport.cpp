#include "XS_WFCaptureSupport.h"
#define TPA 1
#include "tpa_bus.h"
#include "standard_cal.h"
#undef TPA

#include "xs/XS_Plid.h"
#include "vector"
#include "map"
#include "set"
#include "XS_Pattern.h"
#include "UTLDigitalSupport.h"
#include "XS_ResourceAllocator.h"
#include "XS_Utilities.h"
#include "TestProg.hxx"
#include <cmath>

#define TPA 1
#define PHASE_TPA
#include "tpa_test_context.h"
#undef PHASE_TPA
#undef TPA

#include "xs_digital.h"
using namespace LTXC;
using namespace UTL;

// extern double const WFC_NUM_TICKS; // seems to be 8
/******************************************************************************/
XSWaveToolCompareLevel::XSWaveToolCompareLevel(int t_chan, double hi, double lo) :
   m_tchan(t_chan), m_hi(hi), m_lo(lo), m_fStep(-1)
{
}

XSWaveToolCompareLevel::XSWaveToolCompareLevel(int t_chan, int vSteps, double hi, double lo) :
   m_tchan(t_chan), m_hi(hi), m_lo(lo)
{
    m_fStep = (m_hi - m_lo) / vSteps;
}

void XSWaveToolCompareLevel::getCompareLevels(int nStep, double& hi, double& lo)
{
    if (m_fStep != -1)
    {
        lo = m_lo + nStep * 2 * m_fStep; 
        hi = lo + m_fStep;
    }
    else
    {
        lo = m_lo;
        hi = m_hi;
    }
}


/******************************************************************************/
XS_WFCManager::XS_WFCManager() :
   m_bCaptureInProgress(false),
   m_vstepIdxMax(-1),
   m_vstepIdxCurrent(-1),
   m_timestampMax(0.0),
   m_phaseIdxMax(-1),
   m_phaseIdxCurrent(0),
   m_numPass(0),
   m_isBurstComplete(false),
   m_simDataSetupCallback(NULL)
{
}

XS_WFCManager::~XS_WFCManager()
{
    releaseCapture();
}

// return num voltage steps (pair of compare levels captured per burst) from user vsteps
int XS_WFCManager::getVSteps(int vstep)
{
    return (m_vstepIdxMax);
}

// Compute phaseIdxMax and approximated resolution and numBurts (per pair of compare levels)
// only valid after ProcessGlobalParams
unsigned int XS_WFCManager::
getNumBursts()
{
    return (m_phaseIdxMax * m_numPass);
}

// Sets new capture object.
// Get input parameters, calculate inputs count, total duration, and check is memory enough
// in case no, perform additional calculations to know how use the memory to gather all required data
void XS_WFCManager::
ProcessGlobalParams(UTLWFCaptureSupport &wfCapture, utl_IPinML const& pins)
{
    UTLWFCaptureGlobalParams globalParams;
    if (wfCapture.Valid())
        globalParams = wfCapture.GetGlobalParams ();
    else
    {
        globalParams.resolution = EVw_RESOLUTION;
        globalParams.site = SITE_1;
    }
    m_site = globalParams.site;

    m_resolution = globalParams.resolution;
    double min_resolution = 1.0 / GetMarkerMulti ();

    UTLWFCaptureSliceParams sliceParams;
    if (wfCapture.Valid())
        sliceParams = (wfCapture.GetSliceParams(UTLDigitalSlice(0,1), 0));
    else
    {
        sliceParams.maxPeriod = 100e-9;
    }

    int multiplier = 0;
    if (m_resolution < min_resolution)
        m_resolution = min_resolution;
    else if (m_resolution > EVw_RESOLUTION)
    {
        utl_HWAttr hwTypes = pins.GetHWTypes();
        // low resolution mode is in effect if any period in the pattern exceeds the capture log size and
        // the user asked for a resolution > 5nS and we only have FX2 pins in the capture.
        if ((globalParams.resolution > EVw_RESOLUTION) &&            // resolution > 5nS
            (sliceParams.maxPeriod > GetMaxScanTime(pins)) &&     // longest period exceeds capture log size
            !hwTypes.Contains(XS_DIGITAL_DRIVER::GetFX1HWType()) &&
            !hwTypes.Contains(XS_DIGITAL_DRIVER::GetFXHVHWType()))
        {   // loRes mode has these choices for resolution: 640nS, 1280nS, 2560nS, 5120nS. We choose based on the
            // longest period in the pattern.
            m_resolution = LORES_RESOLUTION_BASE;
            if (sliceParams.maxPeriod > GetMaxScanTime(pins, LORES_RESOLUTION_BASE * 4))
                multiplier = 8;
            else if (sliceParams.maxPeriod > GetMaxScanTime(pins, LORES_RESOLUTION_BASE * 2))
                multiplier = 4;
            else if (sliceParams.maxPeriod > GetMaxScanTime(pins, LORES_RESOLUTION_BASE * 1))
                multiplier = 2;
            else
                multiplier = 1;
        }
        else
            m_resolution = EVw_RESOLUTION;
    }
    SetupLoresMode(multiplier);
    double hwResolution = GetHardwareResolution();
    m_duration = globalParams.duration;
    m_phaseIdxMax = std::ceil(hwResolution / m_resolution);
    m_numPass = std::ceil(m_duration / GetMaxScanTime(pins));

    // even out resolution within sampling period, thus not a fixed hw resolution
    m_resolution = hwResolution / m_phaseIdxMax; 
    // we do 2 voltages at a time so the number of voltage passes is the number of voltages / 2
    m_vstepIdxMax = ceil (globalParams.numberVoltageSteps / 2.0);
}

// Setups HW and data storage for new capturing in response mode (logic mode)
void XS_WFCManager::setupResponseCapture(UTLWFCaptureSupport &wfCapture, utl_IPinML const& pins)
{
    m_timestampMax = 0.0;
    m_CurIPins = pins;

    // initialize UTLWFCapture
    ProcessGlobalParams(wfCapture, pins);
    m_vstepIdxMax = -1;

    int numOfRows = wfCapture.GetNumRows();
    for (int i = 0; i < numOfRows; i++)
    {
        UTLWFCaptureRowParams rowParams = wfCapture.GetRowParams(i);

        // skip if row is not in Response mode (TriLevel mode)
        if (rowParams.rowType != UTLWFCaptureRowTrilevel)
            continue;

        // Capture object has at least one enabled row in response mode with XS1 pins
        m_bCaptureInProgress = true;

        utl_IPinML rowIPinML = UTL_GetInternalPinML(rowParams.pins);

        // perform levels values calculation
        processCompareLevels(rowIPinML, rowParams.low, rowParams.lowVoltageType,
                             rowParams.high, rowParams.highVoltageType);
    }
    if (!m_bCaptureInProgress)
        releaseCapture();
    else
        hwSetup(); 
}


// Setup HW and data storage for new capturing in scope mode
bool XS_WFCManager::
setupScopeCapture(UTLWFCaptureSupport &wfCapture, utl_IPinML const& pins)
{
    // initialize UTLWFCapture
    m_CurIPins = pins;

    // initialize UTLWFCapture
    ProcessGlobalParams(wfCapture, pins);

    int numOfRows = wfCapture.GetNumRows();
    for (int i = 0; i < numOfRows; i++)
    {
        UTLWFCaptureRowParams rowParams = wfCapture.GetRowParams(i);

        // skip if row is not in Response mode (TriLevel mode)
        if (rowParams.rowType != UTLWFCaptureRowScope)
            continue;

        // skip if row does not contain any XS1 pins
        utl_IPinML rowIPinML = UTL_GetInternalPinML(rowParams.pins);

        // Capture object has at least one enabled row in response mode with XS1 pins
        m_bCaptureInProgress = true;

        // Take channels out of differential mode, it really doesn't make sense to use differential
        // compare for scope mode.

        for (utl_IPinMLIter pinItr(rowIPinML.Begin()); !pinItr.End(); ++pinItr)
        {
            int t_pin = pinItr->GetInstance();

            if (evReg.Read(DCLCR, t_pin) & (1 << 16))  // differential compare
            {
                evReg.Write(DCLCR, t_pin, EVr_DCLCR_COMPARE_NORMAL | EVr_DCLCR_COMPARE_MODE_WP_MASK);
                while (evReg.Read(DCLCR, t_pin) & 0x80000000);

                int muxMode = evReg.Read(TGMODE, t_pin) & 0x700000;
                if (muxMode & 0x400000)
                    evReg.Write(TGMODE, t_pin, (muxMode & 0x300000) | 0x800000);  // reset MC bit -  MUX COMPARE
            }
        }

        // perform levels values calculation
        // assuming both htype and ltype are UTLWFCaptureMinMaxVoltage in scope mode
        if (rowParams.highVoltageType == UTLWFCaptureMinMaxVoltage && 
            rowParams.lowVoltageType == UTLWFCaptureMinMaxVoltage) 
            processCompareLevels(rowIPinML, m_vstepIdxMax << 1, rowParams.low, rowParams.high);
    }
    if (!m_bCaptureInProgress)
        releaseCapture();
    else
        hwSetup(); 

    return (true);
}

void XS_WFCManager::releaseCapture()
{
    m_bCaptureInProgress = false;
    m_vstepIdxMax	= -1;
    m_vstepIdxCurrent	= -1;
    m_timestampMax = 0.0;
    m_phaseIdxMax = -1;
    m_phaseIdxCurrent = 0;
    m_isBurstComplete = false;

    // Data storage release
    std::map<int, XSWaveToolCompareLevel *>::iterator levelIter;
    for (levelIter =  m_mapCapResidLevels.begin(); levelIter != m_mapCapResidLevels.end(); ++levelIter)
        delete levelIter->second;

    m_mapCapResidLevels.clear();
}

bool XS_WFCManager::isLastBurst() const
{
    bool isLastPhase(m_isBurstComplete && (m_phaseIdxCurrent == m_phaseIdxMax - 1));
    return ((m_vstepIdxCurrent >= 0) ? isLastPhase && m_vstepIdxCurrent >= (m_vstepIdxMax - 1) : isLastPhase);
}

// In case memory is not enough for capturing all necessary data we should divide
// each shift among several bursts, so for some bursts we need to change phase shift
// and for others Trigger startCycle and cycles count
void XS_WFCManager::setupNextBurst(UTLWFCaptureSupport &wfCapture)
{
    // We finished capturing the burst, advance to the next phase
    if (m_isBurstComplete) // get next phase shift modulo phase shift Max
    {
        ++m_phaseIdxCurrent;
        m_phaseIdxCurrent %= m_phaseIdxMax;
        m_timestampMax = 0;
        if (m_phaseIdxCurrent == 0)
	    setupVoltageLevels(m_CurIPins);
    }

    UTLWFCaptureGlobalParams globalParams(wfCapture.GetGlobalParams());
    UTLBurstExecSupport ActBurstSupport(UTLBurstExecSupport::GetActiveBurstId());
    UTLDigitalSliceIter sliceItr(ActBurstSupport.GetDigitalSliceIter());
    for (sliceItr.Begin(); !sliceItr.End(); ++sliceItr)
    {
        UTLDigitalSlice const& slice(*sliceItr);
        XS::SliceSegContext(slice, globalParams.site);

        PinML slicePinML(ActBurstSupport.GetPins(slice));
        UTLWFCaptureSliceParams sliceParams(wfCapture.GetSliceParams(slice, m_timestampMax));

        m_timestampMax = sliceParams.refTime;
        int startCycle = sliceParams.startCycle;
        int startAddr = -1;
        if (sliceParams.startTriggerType == UTLWFCaptureTriggerLabel) // trigger on label
        {
            XS_Plid plid(*sliceItr, sliceParams.startPlid);
            if (plid.Valid())
            {
                unsigned int patternLoadAddr(0xFFFFFFFF);
                XS_PatternLV *lv = XS_PatternLVManager::Instance()->GetPatternPid(plid.GetPid());
                patternLoadAddr = lv->GetPhysicalAddr();
                startAddr = plid.GetVectorOffset() + patternLoadAddr;
            }
        }
        SetDelayForPhase(m_resolution * m_phaseIdxCurrent);
        SetTriggerAndArmMode(startCycle, sliceParams.cycleCount, startAddr);
    }
}

XS_WFCManager* XS_WFCManager::getInstance()
{
    static XS_WFCManager *m_pInstance = new XS_WFCManager();
    return (m_pInstance);
}

void XS_WFCManager::processCompareLevels(utl_IPinML const& rowPins, int nSteps, double vmin, double vmax)
{
    // scope mode only supports UTLWFCaptureMinMaxVoltage, checked by caller
    if (!rowPins.GetNumPins())
        return;

    for (utl_IPinMLIter pinItr(rowPins.Begin()); !pinItr.End(); ++pinItr)
    {
        int t_pin = pinItr->GetInstance();
        m_mapCapResidLevels[t_pin] = new XSWaveToolCompareLevel(t_pin, nSteps, vmax, vmin);
    }
}

void XS_WFCManager::processCompareLevels(utl_IPinML const& rowPins, double vol, UTLWFCaptureVoltageType volType, double voh, UTLWFCaptureVoltageType vohType)
{
    // response mode only supports types UTLWFCaptureFixedVoltage, UTLWFCaptureRatioVoltage and UTLWFCaptureNoVoltage
    if (volType == UTLWFCaptureMinMaxVoltage || vohType == UTLWFCaptureMinMaxVoltage)
        return;
    if (!rowPins.GetNumPins())
        return;

    FloatM1D vihM1D(rowPins.GetNumPins()), vilM1D(rowPins.GetNumPins()), vohM1D(rowPins.GetNumPins()), volM1D(rowPins.GetNumPins());
    if (volType == UTLWFCaptureRatioVoltage || vohType == UTLWFCaptureRatioVoltage) // ratio: get vil and vih
    {
        evRead (PEDVH, rowPins, vihM1D);
        evRead (PEDVL, rowPins, vilM1D);
    }

    if (volType == UTLWFCaptureRatioVoltage) // ratio
    {
        volM1D = vihM1D; // compute vol = (vih - vil) * ratio + vil
        volM1D -= vilM1D;
        volM1D *= vol; // assuming prevalidated to be 0<vol ratio<1
        volM1D += vilM1D;
    }
    else if (volType == UTLWFCaptureFixedVoltage) // voltage
    {
        volM1D = FloatM1D(rowPins.GetNumPins(), vol);
    }

    if (vohType == UTLWFCaptureRatioVoltage) // ratio
    {
        vohM1D = vihM1D; // compute voh = (vih - vil) * ratio + vil
        vohM1D -= vilM1D;
        vohM1D *= voh; // assuming prevalidated to be 0<voh ratio<1
        vohM1D += vilM1D;
    }
    else if (vohType == UTLWFCaptureFixedVoltage) // voltage
    {
        vohM1D = FloatM1D(rowPins.GetNumPins(), voh);
    }

    if (volType == UTLWFCaptureNoVoltage || volType == UTLWFCaptureNoVoltage)
        return;
    utl_IPinMLIter pinItr;
    utl_IRFloatM1DIter volItr(volM1D, pinItr);
    utl_IRFloatM1DIter vohItr(vohM1D, pinItr);
    for (pinItr = rowPins.Begin(); !pinItr.End(); ++pinItr)
    {
        int t_pin = pinItr->GetInstance();
        m_mapCapResidLevels[t_pin] = new XSWaveToolCompareLevel(t_pin, *vohItr, *volItr);
    }
}

// Retrieve capture data memory
void XS_WFCManager::fillResponseDatalogStream(const utl_IPinML &pins, XS_WFCManager::TransInfoMap& pgidTransInfos)
{
    m_isBurstComplete = true;

    // loop over slices
    double maxTime = -1;
    double phaseOffset = m_resolution * m_phaseIdxCurrent; // phase offset, it will be incorporated into each sample read
    for (utl_IPinMLIter piter(pins.Begin()); !piter.End(); ++piter)
    {
        int pgid = piter->GetPgid();
        TimeStateList &timeStateList = pgidTransInfos[pgid].timeStates;
        pgidTransInfos[pgid].t_pin = piter->GetInstance();
        double maxPinTime = -1;
        double remainingTime = m_duration - m_timestampMax;
        if (remainingTime < 0)
            remainingTime = 0;
        ReadResponseLog (piter->GetInstance(), remainingTime, phaseOffset, timeStateList, maxPinTime);
        // add this burst's starting point to each sample
        for (TimeStateList::iterator timeStateIter = timeStateList.begin(); timeStateIter != timeStateList.end(); timeStateIter++)
            timeStateIter->first += m_timestampMax;
        maxTime = (maxTime == -1) ? maxPinTime : min(maxTime, maxPinTime);
        m_isBurstComplete &= (remainingTime == maxPinTime);
    }
    m_timestampMax += maxTime;

        //// setup simulated data for the capture iteration
        //if (simDataSetupCallback != NULL)
        //{
        //    // using Pgid of the first pin in the segment to id the segment
        //    Core::RsrcItemIter rtr(*segItr);
        //    int nPgId(m_mResToPin[rtr.getIterId()]->GetPgid());
        //    (*simDataSetupCallback)(m_mResToSlice[rtr.getIterId()], phaseIdxCurrent, vstepIdxCurrent);
        //}
}

// Retrieve capture data memory, fill scope extras
void XS_WFCManager::fillScopeDatalogStream(const utl_IPinML &pins, XS_WFCManager::TransInfoMap& pgidTransInfos)
{
    fillResponseDatalogStream(pins, pgidTransInfos); // retrieve data for the last burst
    // fill in the voltage levels used for this step
    for (TransInfoMap::iterator ttr(pgidTransInfos.begin()), tEnd(pgidTransInfos.end()); ttr != tEnd; ++ttr)
    {
        TransInfo& transInfo(ttr->second);
        if (m_mapCapResidLevels.find(transInfo.t_pin) != m_mapCapResidLevels.end())
            m_mapCapResidLevels[transInfo.t_pin]->getCompareLevels(m_vstepIdxCurrent, transInfo.voh, transInfo.vol);
    }
}

bool XS_WFCManager::
DoResponseLogStep (UTLWFCaptureSupport &wfCapture, int iteration, const utl_IPinML &pins)
{
    bool captureNotComplete = false;
        if (iteration > 0 && !CaptureInProgress()) // the capture is completed, nothing to do
            return captureNotComplete;

        XS_WFCManager::TransInfoMap pgidTransInfos; // capture results data structure
        if (iteration == 0) // First execution, only set up capture
        {
            setupResponseCapture(wfCapture, pins);
        }
        else // report the wave data captured from previous iteration
        {
            // XS_WFCManager keeps track of last burst/phase
            fillResponseDatalogStream(pins, pgidTransInfos);
            for (XS_WFCManager::TransInfoMap::const_iterator ttr(pgidTransInfos.begin()), tEnd(pgidTransInfos.end()); 
                  ttr != tEnd; ++ttr)
                wfCapture.TrilevelReportWaveform(0, ttr->first, 3, getResolution(), ttr->second.timeStates);
        }

        // isLasBurst is valid only after fillResponseDatalogStream
        captureNotComplete = !isLastBurst();

        if (captureNotComplete) // Setup for the next burst
            setupNextBurst(wfCapture);
        else // finalize results at last phase
        {
            UTLWFCaptureGlobalParams globalParams(wfCapture.GetGlobalParams());
            for (XS_WFCManager::TransInfoMap::const_iterator ttr(pgidTransInfos.begin()), tEnd(pgidTransInfos.end()); 
                  ttr != tEnd; ++ttr)
                wfCapture.TrilevelFinalizeWaveform(ttr->first, globalParams.duration, 0);
            releaseCapture();
        }

    return (captureNotComplete); 
}

bool XS_WFCManager::
DoScopeLogStep (UTLWFCaptureSupport &wfCapture, int iteration, const utl_IPinML &pins)
{
    bool captureNotComplete = false;
        if (iteration > 0 && !CaptureInProgress()) // the capture is completed, nothing to do
            return captureNotComplete;

        XS_WFCManager::TransInfoMap pgidTransInfos; // capture results data structure
        if (iteration == 0) // First execution, only set up capture
        {
            setupScopeCapture(wfCapture, pins);
        }
        else // report the wave data captured from previous iteration
        {
            // XS_WFCManager keeps track of last burst/phase
            fillScopeDatalogStream(pins, pgidTransInfos);
            for (XS_WFCManager::TransInfoMap::const_iterator ttr(pgidTransInfos.begin()), tEnd(pgidTransInfos.end()); 
                  ttr != tEnd; ++ttr)
                wfCapture.ScopeReportWaveform(0, ttr->first, 3, getResolution(), ttr->second.vol, ttr->second.voh, ttr->second.timeStates);
        }

        // isLasBurst is valid only after fillResponseDatalogStream
        captureNotComplete = !isLastBurst();

        if (captureNotComplete) {// Setup for the next burst
            setupNextBurst(wfCapture);
	    if (iteration == 0)
	        setupVoltageLevels(m_CurIPins);	    
	}
        else // finalize results at last phase
        {
            UTLWFCaptureGlobalParams globalParams(wfCapture.GetGlobalParams());
            for (XS_WFCManager::TransInfoMap::const_iterator ttr(pgidTransInfos.begin()), tEnd(pgidTransInfos.end()); 
                  ttr != tEnd; ++ttr)
                wfCapture.ScopeFinalizeWaveform(ttr->first, globalParams.duration, 0);
            releaseCapture();
        }
    return captureNotComplete;
}




//extern int dialMA_cache; // used for the loRes feature
int dialMA_cache = 0; // used for the loRes feature
const int EVw_MAX_TRANSITIONS = 4096;	/* number of samples that fit in the log */

// register contents for save/restore.
typedef pair<reg_names, int32> RegisterMaskPair;
typedef vector<RegisterMaskPair> SliceRegisterBackup;
typedef vector<RegisterMaskPair> PinRegisterBackup;

static map<UTLDigitalSlice, SliceRegisterBackup> m_sliceRegisterBackupMap;
static map<int, PinRegisterBackup> m_pinRegisterBackupMap;

void XS_WFCManager::
SaveSliceRegisters()
{
    static SliceRegisterBackup SliceRegisterBackupList;
    if (SliceRegisterBackupList.empty())
    {
        SliceRegisterBackupList.push_back(make_pair(TSSMODE, 0x3c0));
        SliceRegisterBackupList.push_back(make_pair(CPATM1, 0xffffffff));
        SliceRegisterBackupList.push_back(make_pair(CPAFTC, 0xffffffff));
        SliceRegisterBackupList.push_back(make_pair(CPAFTA, 0xffffffff));
        SliceRegisterBackupList.push_back(make_pair(PMDG, 0xffffffff));
    }
    int t_pin = 0;

//    PatternManagement::SetDefaultDlogMode(); // Resets DPRO - UDIG TBD, needed?
    UTLBurstExecSupport ActBurstSupport(UTLBurstExecSupport::GetActiveBurstId());
    UTLDigitalSliceIter sliceItr(ActBurstSupport.GetDigitalSliceIter());
    for (sliceItr.Begin(); !sliceItr.End(); ++sliceItr)
    {
        UTLDigitalSlice const& slice(*sliceItr);
        XS::SliceSegContext(slice, m_site);

        for (SliceRegisterBackup::iterator sliceRegisterBackupListIter = SliceRegisterBackupList.begin();
             sliceRegisterBackupListIter != SliceRegisterBackupList.end();
             sliceRegisterBackupListIter++)
        {
            reg_names reg = sliceRegisterBackupListIter->first;
            int32 mask = sliceRegisterBackupListIter->second;
            int32 value = evReg.Read(reg, t_pin) & mask;
            m_sliceRegisterBackupMap[slice].push_back(make_pair(reg, value));
        }
    }
}

void XS_WFCManager::
RestoreSliceRegisters()
{
    for (map<UTLDigitalSlice, SliceRegisterBackup>::iterator sliceRegisterBackupListIter = m_sliceRegisterBackupMap.begin();
         sliceRegisterBackupListIter != m_sliceRegisterBackupMap.end();
         sliceRegisterBackupListIter++)
    {
        XS::SliceSegContext(sliceRegisterBackupListIter->first, m_site);
        SliceRegisterBackup& sliceBackup = sliceRegisterBackupListIter->second;
        for (SliceRegisterBackup::iterator sliceBackupIter = sliceBackup.begin(); sliceBackupIter != sliceBackup.end(); sliceBackupIter++)
        {
            int t_pin = 0; // these are all format0 registers.
            reg_names reg = sliceBackupIter->first;
            int32 value = sliceBackupIter->second;
            evReg.Write(reg, t_pin, value);
        }
    }
}

void XS_WFCManager::
SavePinRegisters (const utl_IPinML &backupPins)
{
    static PinRegisterBackup PinRegisterBackupList;
    if (PinRegisterBackupList.empty())
    {
        PinRegisterBackupList.push_back (make_pair(SETUP, 0xffffffff));
        PinRegisterBackupList.push_back (make_pair(PECVH, 0xffffffff));
        PinRegisterBackupList.push_back (make_pair(PECVL, 0xffffffff));
        PinRegisterBackupList.push_back (make_pair(DCLCR, 0xffffffff));
        PinRegisterBackupList.push_back (make_pair(TGMODE, 0xffffffff));
    }

    m_pinRegisterBackupMap.clear();

	int ii = 0;
    for (utl_IPinMLIter piter(backupPins.Begin()); !piter.End(); ++piter)
    {
        int t_chan = piter->GetInstance();
        for (PinRegisterBackup::iterator pinRegisterBackupListIter = PinRegisterBackupList.begin(); 
              pinRegisterBackupListIter != PinRegisterBackupList.end(); 
              pinRegisterBackupListIter++)
        {
            reg_names reg = pinRegisterBackupListIter->first;
            int32 mask = pinRegisterBackupListIter->second;
            int32 value = evReg.Read (reg, t_chan) & mask;
            m_pinRegisterBackupMap[t_chan].push_back ( make_pair (reg, value) );
        }
    }
}


void XS_WFCManager::
RestorePinRegisters()
{
    for (map <int, PinRegisterBackup>::iterator pinRegisterBackupMapIter = m_pinRegisterBackupMap.begin(); 
              pinRegisterBackupMapIter != m_pinRegisterBackupMap.end(); 
              pinRegisterBackupMapIter++)
    {	
        int t_chan = pinRegisterBackupMapIter->first;
        PinRegisterBackup pinBackup = pinRegisterBackupMapIter->second;
        for (PinRegisterBackup::iterator pinBackupIter = pinBackup.begin(); pinBackupIter != pinBackup.end(); pinBackupIter++)
        {
            reg_names reg = pinBackupIter->first;
            int32 value = pinBackupIter->second;

            switch (reg)
            {
                case TGMODE:
                    evReg.Write(reg, t_chan, value | 0x800000);
                break;
                case DCLCR:
                    evReg.Write(DCLCR, t_chan, value | EVr_DCLCR_COMPARE_MODE_WP_MASK);
                break;
                default:
                    evReg.Write(reg, t_chan, value);
                break;
            }
        }
    }
}

void XS_WFCManager::hwSetup()
{
    /* Program timeset0 & timeset1 for channel D on Control PATI (used as waveform capture clock) */

    /* All Pin Write ON */
    evReg.Write (CBALL, 0, 0x3);

    /* Program timeset 0 */
    evReg.Write (TSPTRCTD, 0, 0x80);

    /* Program TG1 to fire DR_LOW at 0s */
    evReg.Write (TGD1CTD, 0, 0);
    evReg.Write (TGD2CTD, 0, 0);
    evReg.Write (TGD3CTD, 0, 0);
    evReg.Write (TGD4CTD, 0, 0);

    evReg.Write (TGD12EVCTD, 0, 0x00A000A2);
    evReg.Write (TGD34EVCTD, 0, 0x00A000A0);

    /* Program timeset 1 */
    evReg.Write (TSPTRCTD, 0, 0x81);

    /* Program DUAL CLOCK i.e HIGH at 0s, LOW at 1.25ns, HIGH at 2.5ns, LOW at 3.75ns*/

    evReg.Write (TGD1CTD, 0, 0x0);   
    evReg.Write (TGD2CTD, 0, 0x40);
    evReg.Write (TGD3CTD, 0, 0x80);
    evReg.Write (TGD4CTD, 0, 0xC0);

    evReg.Write (TGD12EVCTD, 0, 0x00A200A3);
    evReg.Write (TGD34EVCTD, 0, 0x00A200A3);

    /* All Pin Write OFF */
    evReg.Write (CBALL, 0, 0x2);
}


// Setup HW for capturing of next voltage step
// mut be called after setupNextBurst which setups phaseIdxCurrent
void XS_WFCManager::
setupVoltageLevels(const utl_IPinML& pins)
{
    if (!m_phaseIdxCurrent)  // starting a new phase: increment vstep
        ++m_vstepIdxCurrent; // initialized to -1
    else
        return;

    for (utl_IPinMLIter piter(pins.Begin()); !piter.End(); ++piter)
    {
        // Setup voltage Levels
        int t_pin = piter->GetInstance();
        if (m_mapCapResidLevels.find(t_pin) != m_mapCapResidLevels.end())
        {
            double vol, voh;
            m_mapCapResidLevels[t_pin]->getCompareLevels(m_vstepIdxCurrent, voh, vol);
            int32 voh_value = reg_info[PECVH].write_cal(PECVH, t_pin, voh, 0);
            evReg.Write (PECVH, t_pin, voh_value); 
            int32 vol_value = reg_info[PECVL].write_cal(PECVL, t_pin, vol, 0);
            evReg.Write (PECVL, t_pin, vol_value); 
        }
    }
    usleep(250);
}    // void XS_WFCManager::setupNextStep( int nStep )


double XS_WFCManager::
GetMarkerMulti()
{
    return ev_conf.GetMarkerMulti ();
}

// This function will not work properly until SetupLoresMode has been called
bool XS_WFCManager::
GetLoresEnabled() const
{
    return ((dialMA_cache >> 8 )& 0x1);
}

// This function will not work properly until SetupLoresMode has been called
// This function returns the sampler resolution of the hardware
double XS_WFCManager::
GetHardwareResolution() const
{
    int multiplier = 1;  // default setting
    bool enabled = ((dialMA_cache >> 8 )& 0x1);
    if (enabled) {
        switch ((dialMA_cache >> 5) & 0x7) {
        case 0 : multiplier = 128; break;
        case 1 : multiplier = 256; break;
        case 3 : multiplier = 512; break;
        case 7 : multiplier = 1024; break;
        default: ;// error
        }
    }
    return EVw_RESOLUTION * multiplier;
}

//
// tr_read_float will return a constant if the different sites have different values, even if
// you pass it a tester channel rather than a pgid. This turns out to be an issue when you try
// to read the RTD value which is naturally different on different sites. This function duplicates
// the functionality of tr_read_float. I got it from the legacy capture driver.
tr_float_t evW_read_float(reg_names reg, int32 t_pin)
{
    int32 bin_value = evReg.Read (reg, t_pin);
    tr_float_t val = reg_info[reg].read_cal (reg, t_pin, bin_value, 0);
    return val;
}

int XS_WFCManager::
StuffCalFactors (int t_pin, double offset, double &riseCalFactor, double &fallCalFactor )
{
    Region_Timer rt( "evW_StuffCalFactors", __FILE__, __LINE__, 0 );

    tr_float_t rise_cal = 0;
    tr_float_t fall_cal = 0;
    double ct2_high_cal = 0;
    tr_float_t rtd = 0;
    //
    // in lores mode, the cal factors are trivial
    if (!GetLoresEnabled())
    {
        rise_cal = ev_scal.GetTiming () -> GetWFCRise (t_pin);
        fall_cal = ev_scal.GetTiming () -> GetWFCFall (t_pin);

        ct2_high_cal = cxt->CurrentFocusCal->Get(t_pin, EVc_BFT_CT2, EVc_COMP_ES2_HIGH_DATA);
        if (ct2_high_cal == TR_NO_FLOAT)
            ct2_high_cal = ev_scal.GetTiming()->GetCT2Cal(t_pin, EVc_COMP_ES2_HIGH_DATA);

        rtd = evW_read_float (FAPRTD, t_pin);
    }
    riseCalFactor = rise_cal - rtd + ct2_high_cal + offset;
    fallCalFactor = fall_cal - rtd + ct2_high_cal + offset;
    
    // calibration values might offset the capture log, especially since on FX the capture sampler is
    // not affected by the RTD circuit. So we might not start reading the log on the first location.
    double evw_resolution = GetHardwareResolution();
    int Fall = int (fallCalFactor / evw_resolution) * -1;
    int Rise = int (riseCalFactor / evw_resolution) * -1;
    int evW_LogAdjustValue = ((Fall < Rise) ? Fall : Rise);
    if (evW_LogAdjustValue < 0) evW_LogAdjustValue = 0;
    
    tr_float_t LogAdjustValue = evW_LogAdjustValue * evw_resolution;
    riseCalFactor += LogAdjustValue;
    fallCalFactor += LogAdjustValue;
    evW_LogAdjustValue += ev_conf.GetWFCaptureClkState(t_pin);
    if (evW_LogAdjustValue < 0) evW_LogAdjustValue = 0;

    //
    // The resolution in low resolution mode is far too large to cause a shift of a whole log position, but there
    // is a bug in the log that causes the log to be written with the 2nd nibble instead of the first.
    // So start reading the log at position 1 instead of 0.
    if (GetLoresEnabled())
        evW_LogAdjustValue = 1;

    return evW_LogAdjustValue;
}

//
// Initialize hardware for lores mode, based on the selected resolution
void XS_WFCManager::
SetupLoresMode (int multiplier)
{
    int dialMA = 0;
    //
    // Setup lores mode
    int lores_wf_capture_divider = 0;
    switch (multiplier) {
    case 1 : lores_wf_capture_divider = 0;  break; // 640nS  mode, 4x160nS ticks
    case 2 : lores_wf_capture_divider = 1;  break; // 1.28uS mode, 8x160nS ticks
    case 4 : lores_wf_capture_divider = 3; break; // 2.56uS mode, 16x160nS ticks
    case 8 : lores_wf_capture_divider = 7; break; // 5.12uS mode, 32x160nS ticks
    default: ;// loRes mode disabled
    }
    int phase = 0;
    dialMA = (multiplier > 0) ? (0x100 | (lores_wf_capture_divider << 5) | phase) : 0;
    
    evReg.Write (DIALMA, 0, dialMA); // This is the only place dialMA gets written
    dialMA_cache = dialMA;           //   so cache the value here
}

//
// Setup the hardware to delay the capture timing for the current phase
void XS_WFCManager::
SetDelayForPhase (double delay)
{
    int32 binary_val = (int32)(delay * GetMarkerMulti()); 
    if (GetLoresEnabled())
    {
        binary_val = 0;
        int phase = delay / LORES_RESOLUTION_BASE;
        int32 dialMA = (dialMA_cache & 0xffffffe0) | phase;
        evReg.Write (DIALMA, 0, dialMA);
    }

    /* All Pin Write ON */
    evReg.Write (CBALL, 0, 0x3);
    
    evReg.Write (FAFMTMDCTD, 0, 0x20);    // enable the wfc clk output of the CT 
    evReg.Write (WFCPSYNC, 0, 0xC);       // causes resync of wfcapture clock in the CH PATGENS (this is part 
                                          // of the hardware BIBB solution to the PATGEN-00 capture bug)
    usleep (20);                          // delay for the BIBB to do its task

    /* Program timeset 1 */
    evReg.Write (TSPTRCTD, 0, 0x81);
    
    /* Program delay for the DUAL CLOCK i.e HIGH at 0s + delay , LOW at 1.25ns + delay , HIGH at 2.5ns + delay, LOW at 3.75ns + delay*/
    
    evReg.Write (TGD1CTD, 0, 0x0  + binary_val);   
    evReg.Write (TGD2CTD, 0, 0x40 + binary_val);
    evReg.Write (TGD3CTD, 0, 0x80 + binary_val);
    evReg.Write (TGD4CTD, 0, 0xC0 + binary_val);

    /* All Pin Write OFF */
    evReg.Write (CBALL, 0, 0x2);
}

//
// Get the maximum time span which can be captured in a single pass of capture.
// This is limited by the log depth and resolution time between log positions
double XS_WFCManager::
GetMaxScanTime(const utl_IPinML & pins, double log_resolution) const
{    
    bool hdmode = ev_conf.GetSystemTestChAttr().IsAttrFlagSet(evAttr_MD32CH) ? true : false;

    int log_depth = EVw_MAX_TRANSITIONS;        // This is the standard log depth
    if (hdmode)
        log_depth /= 2;                         // in 32-channel mode, there is only half of the log depth

    // Low Resolution mode wastes every other log position
    if (log_resolution > EVw_RESOLUTION) {
        log_depth /= 2;                   
    }
    return (log_depth * log_resolution);
}

void XS_WFCManager::
SetTriggerAndArmMode(int startCycle, int cycleCount, int startAddr)
{
    bool DualVectorMode = false;

    int32 TM1_word = (EVr_AC_TRIGCNT_OFF | EVr_AC_TRIGADD_OFF | EVr_AC_STPCNT_OFF | EVr_AC_STPADD_OFF |
                      EVr_AC_IGNADD_OFF | EVr_AC_IGNCNT_OFF | EVr_AC_DPS_TRIGADD_OFF | EVr_AC_DPS_TRIGCNT_OFF);

    if (startCycle > 0)
        TM1_word |= EVr_AC_TRIGCNT_ON;     // setting Trigger On Count for logging

    if (startAddr >= 0)                    // set trigger on addr on if startAddr specified
        TM1_word |= EVr_AC_TRIGADD_ON;

//    if (cycleCount > 0)                  // implement stop on count? It wasn't in the legacy driver
//        TM1_word |= EVr_AC_STPCNT_ON;

    // DVM fun
    if (evReg.Read (PMDG, 0) & 0x40) {
        DualVectorMode = true;
        startCycle = (startCycle + 1) / 2;
        cycleCount = cycleCount / 2 + 1;
        if (startAddr >= 0)
            startAddr = startAddr / 2;
    }

    if (startAddr >= 0)
        evReg.Write (CPAFTA, 0, startAddr);

    evReg.Write (CPAFTC, 0, startCycle);
//    evReg.Write (CPASOC, 0, startCycle + cycleCount - 1);   // implement stop on count? It wasn't in the legacy driver
    evReg.Write (CPATM1, 0, TM1_word);
    evReg.Write (CBALL, 0, 3);
    evReg.Write (PMDG, 0, (EVr_DNT_NON_FAIL_ONLY_MODE | EVr_DNT_LOG_WRAP_OFF | EVr_DNT_DLOG_WP | EVr_DNT_DLOGWFC | EVr_DNT_TRIG_LOG_OFF));
    evReg.Write (SETUP, 0, 0x10000);  /* DCOMP path off if setup by freq test */
    evReg.Write (CBALL, 0, 2);
}

void XS_WFCManager::
ReadResponseLog (int t_pin,  double remainingTime, double offset, TimeStateList &samples, double &maxTime)
{
    double hwResolution = GetHardwareResolution();
    double riseCal = 0, fallCal = 0;
    maxTime = 0;
    samples.clear();
    bool md32_mode = false;
    md32_mode = (t_pin > 512) ? true : ev_conf.FXSlot32ModeChanMap [t_pin/16];

    // this is the number of samples left to capture. If this is less than the size of the log, we are done.
    // otherwise we need to do another pass.
    int num_samples = std::ceil(remainingTime / hwResolution);
    int LogAdjust = StuffCalFactors (t_pin, offset, riseCal, fallCal);

    ev_tpa_t_set_exec (TRUE);	                                 /* turn on execute bit for dumps */

//Register: WFCP
//Data fields:
//+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+
//|L0|H0|L1|H1|L2|H2|L3|H3|L4|H4|L5|H5|L6|H6|L7|H7|L8|H8|L9|H9|LA|HA|LB|HB|LC|HC|LD|HD|LE|HE|LF|HF|
//+-----------+-----------+-----------+-----------+-----------+-----------+-----------+-----------+
// 31 30 29 28 27 26 25 24 23 22 21 20 19 18 17 16 15 14 13 12 11 10  9  8  7  6  5  4  3  2  1  0

    int numSamplesPerRead = 16;     // each 32bit word of the control patgen log holds 16 samples
    int logdepth = 1024-16;         // control patgen log is 1k deep, but we get glitches when we use it all
                                    // I'm not sure why, but the old capture code did the same thing.
    int readIncrement = (md32_mode ? 8 : 4); // each read increments the log pointer this many words

    evReg.Write (LGPTR, 0, 0);      // init the read pointer to 0

    vector<char> log;
    log.reserve(logdepth/readIncrement*numSamplesPerRead);
    int sampleIndex = 0;
    bool lores_enabled = GetLoresEnabled();
    for (int readAddr = 0; (readAddr < logdepth) && (log.size () < num_samples); readAddr += readIncrement)
    {
        int32 log_val = evReg.Read (WFCP, t_pin);
        for (int jj = 0; (jj < numSamplesPerRead) && (log.size () < num_samples); jj++) {
            if (lores_enabled && jj % 2) continue; // lo res mode wastes every alternate sample
            if (sampleIndex++ < LogAdjust) continue; // ignore samples until we reach LogAdjust value
            log.push_back ((char) ((log_val >> ((15-jj)*2)) & 0x3));
        }
    }
    ev_tpa_t_set_exec (FALSE);	                                 /* turn off execute bit  */

    // Now that we have read the log, build a TimeState list by adding time stamps
    samples.reserve(logdepth/readIncrement*numSamplesPerRead);
    char prevState = 0xff;
    double timeStamp = 0;
    for (vector<char>::iterator logIter = log.begin(); logIter != log.end(); logIter++)
    {
        if (prevState != *logIter)
        {
            bool rise = (prevState == 2 || (prevState == 0 && *logIter == 1));
            double calFactor = (rise) ? riseCal : fallCal;
            samples.push_back (make_pair (timeStamp + calFactor, *logIter));
            prevState = *logIter;
        }
        timeStamp += hwResolution;
    }
    if (log.size() >= num_samples)
        maxTime = remainingTime;   // we finished this phase
    else
        maxTime = timeStamp;       // another pass will be required, here's the max time we read

    // force wfc clock to low to ensure that it will not issue any additional clocks to the CH patgens
    evReg.Write (CBALL, 0, 0x3);
    evReg.Write (FAFMTMDCTD, 0, 0x28);     
    evReg.Write (CBALL, 0, 0x2);
}

void XS_WFCManager::
XsStartBurst()
{
    int32 BusyWord = evReg.Read(TSSMODE, 0);
    if (BusyWord & EVr_AC_KAP_BUSY)
    {
        evReg.Write(TSSMODE, 0, 0xC0 | EVr_AC_KAP_EXEC);  /* Ignore Fails and Causes pattern execution after KAP finishes */
        TR_DEBUG1(EV_RL_FIRE_CAPTURE, BIT_24, 0, "Running the pattern from KAP, writing TSSMODE to 0x%02X", 0xC0 | EVr_AC_KAP_EXEC);
    }
    else
    {
        evReg.Write(TSSMODE, 0, 0xC0 | EVr_AC_PATT_EXEC); /* Ignore Fails and Causes pattern execution */
        TR_DEBUG1(EV_RL_FIRE_CAPTURE, BIT_24, 0, "Running the pattern normally, writing TSSMODE to 0x%02X", 0xC0 | EVr_AC_PATT_EXEC);
    }
    ev_delay(200e-6); // this delay was in the legacy driver
}

bool XS_WFCManager::
XsWaitForBurstDone()
{
    int ii = 0;
    int32 tssmode_val = 0;
    unsigned32 igtsmd_val = 0;
    bool busy = true;
    while (busy)
    {
        ii++;
        tssmode_val = 0;
        if (tr_sp->hwp_to_hw) // connected to hardware
        {
            tssmode_val = evReg.Read(TSSMODE, 0);
            igtsmd_val  = evReg.Read(IGTSMD,  0);
        }
        TR_DEBUG2(EV_RL_FIRE_CAPTURE, BIT_16, FALSE, "loop: %d, tssmode_val: 0x%x", ii, tssmode_val);

        // The pattern is completed (as far as capture is concerned) and ready for the next cycle when
        if (((tssmode_val & EVr_AC_BUSY_BIT) == 0) || // Patgen sequencer is not busy OR
            (igtsmd_val & EVr_AC_CONT_FLAG) ||        // Pattern is in a continuous loop OR
                                                      // keep-alive is busy and KAL Register 
                                                      // Lockout is not set
            ((tssmode_val & EVr_AC_KAP_BUSY) && !(tssmode_val & EVr_AC_KAP_REG_LOCK)))
            busy = false;

        // Test whether user hit reset on the capture
        if ((UTLWFCaptureSupport::GetHaltFlag()) || (ii > 4000000))            /* reset was hit */
        {
            evReg.Write(TSSMODE, 0, EVr_AC_PATT_ABORT);        /* Jam busy off */
            TR_DEBUG1(EV_RL_FIRE_CAPTURE, BIT_4, FALSE, "Reset was pressed - busy loop at: %d", ii);
            busy = false;
        }
    }
    return (igtsmd_val & EVr_AC_CONT_FLAG) ? false : true;
}


// This code was pulled from FX1_EVe_CaptureCal.cxx, putting it here in case this bug appears in Unison
// PAR UDIG HELP - this code is not yet working, but I have not yet seen any issues occurring from its absense.
// The original workaround is detailed in SPRS 100336, 100364. The symptom would be the capture being off
// by 5 or 10nS.

/* The following routines were created to work around a HW bug. The HW bug 
 * is that the CH PATGENS sampling clock divider circuit is not tied to 
 * any reset lines. The routines below setup and run a small CPM pattern.
 * The wfcapture log is then evaluated to determine the state of the 
 * wfcapture sampling clock divider.
 */

#define EV_CAPTURE_INIT_ADDR 16

void ev_PrepareWFCaptureInit()
{
    // load a CPM pattern
    evReg.Write (IGSTART, 0, EV_CAPTURE_INIT_ADDR);
    evReg.Write (IGINS, 0, 0x8);                        // RPT
    evReg.Write (IGDAT, 0, 16);                        // RPT 16
    evReg.Write (IGSTART, 0, EV_CAPTURE_INIT_ADDR + 1);
    evReg.Write (IGINS, 0, 0);				// NOP
    evReg.Write (IGDAT, 0, 0);				// NOP
    evReg.Write (IGSTART, 0, EV_CAPTURE_INIT_ADDR + 2);
    evReg.Write (IGINS, 0, 0x8);                        // RPT
    evReg.Write (IGDAT, 0, 16);                         // RPT 16
    evReg.Write (IGSTART, 0, EV_CAPTURE_INIT_ADDR + 3);
    evReg.Write (IGINS, 0, 0x8);                        // RPT
    evReg.Write (IGDAT, 0, 128);                        // RPT 128 to protect igen run-on
    
    evReg.Write (CPMPTR, 0, EV_CAPTURE_INIT_ADDR);
    evReg.Write (TSCLTSA, 0, 0x80000000);               // program cpm pattern select & period ltsa 0
    evReg.Write (CBALL, 0, 0x3);
    evReg.Write (FACPM, 0, 0x00010000);                 // program cpm pattern to data 0, 0, 1, 1
    evReg.Write (CTCCON, 0, 0x00000800);                // program channel C on the CT cpm pattern to data 0, 0, 1, 0
    evReg.Write (CBALL, 0, 0x2);
    evReg.Write (SQCPM, 0, ((EV_CAPTURE_INIT_ADDR + 3) << 16) | EV_CAPTURE_INIT_ADDR);

    // load levels setup
    evWrite (PEDVL, cxt->init_dcl_pins, 0.0, 0);
    evWrite (PEDVH, cxt->init_dcl_pins, 2.0, 0);
    evWrite (PECVL, cxt->init_dcl_pins, 1.0, 0);
    evWrite (PECVH, cxt->init_dcl_pins, 1.0, 0);

    // load timing setup
    evReg.Write (TSPLTSA, 0, 0);                        // period timeset 0
    evReg.Write (TSPERIOD, 0, 0x00001300);              // set period to 95nS + 5nS = 100nS

    evReg.Write (CBALL, 0, 3);
    evReg.Write (FATSPTR, 0, 0x80);                     // program timeset 0
    evReg.Write (TGD12EV, 0, 0x00a000a0);               // init drive to NOA
    evReg.Write (TGD34EV, 0, 0x00a000a0);
    evReg.Write (TGR12EV, 0, 0x00a000a0);               // init compare to NOA
    evReg.Write (TGR34EV, 0, 0x00a000a0);
    evReg.Write (CBALL, 0, 2);
    evWrite (FATG1_ON, cxt->init_dcl_pins, 0.0e-9, 0);   // drive on at 0.0nS
    evWrite (FATG2_L, cxt->init_dcl_pins, 50.0e-9, 0);   // drive low at 50.0nS

    evReg.Write (CBALL, 0, 3);
    evReg.Write (FATSPTR, 0, 0x81);                     // program timeset 1
    evReg.Write (TGD12EV, 0, 0x00a000a0);               // init drive to NOA
    evReg.Write (TGD34EV, 0, 0x00a000a0);
    evReg.Write (TGR12EV, 0, 0x00a000a0);               // init compare to NOA
    evReg.Write (TGR34EV, 0, 0x00a000a0);
    evReg.Write (CBALL, 0, 2);
    evWrite (FATG2_H, cxt->init_dcl_pins, 50.0e-9, 0);   // drive high at 50nS
    evWrite (FATG4_ES2H, cxt->init_dcl_pins, 50.0e-9, 0);   // compare high at 60nS
    
    // load timing setup for the CT
    evReg.Write (CBALL, 0, 3);
    evReg.Write (TSPTRCTC, 0, 0x80);                    // program timeset 0
    evReg.Write (TGD1CTC, 0, 0x0);                      // 0nS
    evReg.Write (TGD2CTC, 0, 0xa00);                    // 50nS
    evReg.Write (TGD3CTC, 0, 0x0);                      // 0nS
    evReg.Write (TGD4CTC, 0, 0x0);                      // 0nS
    evReg.Write (TGD12EVCTC, 0, 0x00A300A2);            // T1 LOW; T2 HIGH
    evReg.Write (TGD34EVCTC, 0, 0x00A000A4);            // T3 OFF
    evReg.Write (TGR12EVCTC, 0, 0x00A000A0);
    evReg.Write (TGR34EVCTC, 0, 0x00A000A0);
    
    evReg.Write (TSPTRCTC, 0, 0x81);                    // program timeset 1
    evReg.Write (TGD1CTC, 0, 0x0);                      // 0nS
    evReg.Write (TGD2CTC, 0, 0xa00);                    // 50nS
    evReg.Write (TGD3CTC, 0, 0x0);                      // 0nS
    evReg.Write (TGD4CTC, 0, 0x0);                      // 0nS
    evReg.Write (TGD12EVCTC, 0, 0x00A300A2);            // T1 LOW; T2 HIGH
    evReg.Write (TGD34EVCTC, 0, 0x00A000A5);            // T4 OFF
    evReg.Write (TGR12EVCTC, 0, 0x00A000A0);
    evReg.Write (TGR34EVCTC, 0, 0x00A000A0);
    
    // load low speed setup
    evReg.Write (TGMODE, 0, 0x8a4a00);
    evReg.Write (FAFMTMD, 0, 0x23);
    evReg.Write (FAFMTMDCTC, 0, 0x2a);                  // force low and off (ensure no erroneous syncbus events are generated)
    evReg.Write (VXSCMD, 0, 0x4aa);                     // reset sync clock
    evReg.Write (VXSCMDCT, 0, 0x4aa);                   // reset sync clock on the CT PATGEN
    evReg.Write (PMDG, 0, (EVr_DNT_NON_FAIL_ONLY_MODE | 
    		       EVr_DNT_LOG_WRAP_OFF | 
    		       EVr_DNT_DLOG_WP | 
    		       EVr_DNT_DLOGWFC | 
    		       EVr_DNT_TRIG_LOG_OFF));
    evReg.Write (PERLY, 0, 0x2);                        // open DCL relay
    evReg.Write (CBALL, 0, 2);
	
    // pattern exec setup
    evReg.Write (CPATM1, 0, (EVr_AC_STPCNT_OFF |
			     EVr_AC_IGNCNT_OFF |
			     EVr_AC_TRIGCNT_ON |
			     EVr_AC_DPS_TRIGCNT_OFF));
    evReg.Write (CPAFTC, 0, 17);

    // setup the capture clock
    evReg.Write (TSSMODE, 0, 0xC0);	// ignore stop on fail
}

// PAR UDIG HELP - given that this code is invoked from the PRE_LOAD hook,
// is it really necessary to save and restore anything?
static int32 evw_FAPFM_backup[MAX_TESTER_PINS_ARRAYSIZE / 32];


//
// This hook is called from UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD
void XSInitializeWFCaptureHardware()
{
    XS_WFCManager::InitializeWFCaptureHW ();
}

void XS_WFCManager::InitializeWFCaptureHW ()
{
    ev_conf.InitWFCaptureClkState ();

    //
    // Note: this code gets called before the adapterboard load, so we have no pins or
    // pinlists. So drive this function entirely on tester channels. The HW bug was only
    // in the FX1 patgen, so we only need to do this for FX1/FXHV hardware types.
    std::vector <int> FX1Channels;
    for (int tchan = 0; tchan < MAX_TESTER_PINS; tchan++)
    {
        const evTestChAttr* attr = ev_conf.GetTesterChannelAttr (tchan);
        if (attr && (attr->IsAttrFlagSet(evAttr_PECFX) || attr->IsAttrFlagSet(evAttr_PECHV)))
            FX1Channels.push_back(tchan);
    }
    if (!FX1Channels.empty())
    {
        // temporarily set loaded sites to active sites
	ev_PackedSiteInfo backup_active_sites = cxt->ActiveSites;
	cxt->SetActiveSites(cxt->LoadedSites);

        utl_IPinML ipins; // dummy
        UTLWFCaptureSupport captureSupport; // dummy
        XS_WFCManager *wfcpMgr(XS_WFCManager::getInstance());
        wfcpMgr->ProcessGlobalParams(captureSupport, ipins);
        wfcpMgr->SaveSliceRegisters ();

	ev_PrepareWFCaptureInit(); // setup a cpm pattern and timesets
        for (std::vector<int>::iterator FX1ChannelsIter = FX1Channels.begin(); FX1ChannelsIter != FX1Channels.end(); FX1ChannelsIter++)
        {
            // load levels setup
            evWrite (PEDVL, evTestCh(*FX1ChannelsIter), 0.0, 0);
            evWrite (PEDVH, evTestCh(*FX1ChannelsIter), 2.0, 0);
            evWrite (PECVL, evTestCh(*FX1ChannelsIter), 1.0, 0);
            evWrite (PECVH, evTestCh(*FX1ChannelsIter), 1.0, 0);
            evReg.Write(FAPFMSK, evTestCh(*FX1ChannelsIter), 0);
        }

        wfcpMgr->hwSetup(); // setup capture hardware

        std::set<int> foundTchans;

	int pin;
	int tpin;
	evTestCh TestPin;
	for (int ii = 0; ii < 32; ii++) {
    	    evReg.Write (CBALL, 0, 3);
     	    evReg.Write (FATSPTR, 0, 0x81);                     // program timeset 1
    	    evReg.Write (CBALL, 0, 2);
            //
            // We can't do a broadcast write because we need the cal factors.
            for (std::vector<int>::iterator FX1ChannelsIter = FX1Channels.begin(); FX1ChannelsIter != FX1Channels.end(); FX1ChannelsIter++)
                evWrite (FATG2_H, evTestCh(*FX1ChannelsIter), 45.0e-9 + (ii * 625e-12), 0);
            // Set phase offset of 0
            wfcpMgr->SetDelayForPhase (0.0);
	    if (ii == 0)
            {   // initial burst to "prime the pump"
                XsStartBurst();
                XsWaitForBurstDone();
            }
            XsStartBurst();
	    if (XsWaitForBurstDone()) {
                for (std::vector<int>::iterator FX1ChannelsIter = FX1Channels.begin(); FX1ChannelsIter != FX1Channels.end(); FX1ChannelsIter++)
                {
                    int tchan = *FX1ChannelsIter;
                    if (foundTchans.count(tchan) == 0)
                    {
                        int pfcnt = evReg.Read(PFCNT, tchan); // error, never seeing a fail here
                        if (pfcnt > 0) {
                            XS_WFCManager::TimeStateList samples;
                            double maxTime;
                            wfcpMgr->ReadResponseLog (tchan,  100e-9, 0, samples, maxTime);
                            double failTime = (45e-9 + (ii * 625e-12)) - 50e-9;
                            double captureTime = samples[2].first;
                            int ticks = int ((failTime - captureTime + 2.5e-9) / 5e-9);
                            ev_conf.SetWFCaptureClkState (tchan, ticks);
                            foundTchans.insert(tchan);
                        }
                    }
                }
            }
        }
//	evw_RestoreFAPFM(cxt->init_dcl_pins);
	    
	// restore setup regs
//        wfcpMgr->RestorePinRegisters ();
        wfcpMgr->RestoreSliceRegisters ();

	// restore the caller's active sites
	cxt->SetActiveSites(backup_active_sites);
    }
}

