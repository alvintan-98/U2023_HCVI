#include "UnisonDriver.h"
#include "PD_WFCaptureSupport.h"
#include "pd_digital.h"
#include "dev/UTLDigitalSupport.h"
#include "UTL_ModelSupport.h"
#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/RsrcItemIter.h"
#include <cmath>
#include "PD_PatHwAccess.h"
#include "PD_PLId.h"
#include "PD_BurstLoader.h"

//#define PD_WFC_DEBUG

using namespace LTXC;
using namespace LTXC::Core;
using namespace PHX_PD3x::SEG1::PD3;


namespace
{
#define IS_EQUAL_DOUBLE(val1, val2)  \
           ( fabs(val1-val2) < 1.0e-4 ? true:false)
unsigned int const MAX_SAMPLES =  (1 << 15) - 1 - 32; // this is the maximum number of samples that will fit in capture memory. (32K) 32 samples reserved.
double const MAX_DURATION(MAX_SAMPLES * PD_RESOLUTION_DC); // Max 32K samples @ 10ns can be saved in the DCM
double const CMPH_TH_REF_VAL_MIN(-1.4);
double const CMPH_TH_REF_VAL_MAX(6.0);
double const CMPH_TH_REF_VAL_LSBl((CMPH_TH_REF_VAL_MAX - CMPH_TH_REF_VAL_MIN)/ 0x10000);
unsigned int const WORD_PER_CYCLE(5); // 5 * 32 bit words per sample 

unsigned  convertVoltToHex(double voltage)
{

    unsigned int hwVal(round( fabs(voltage) / PE_CMP_VOL_REF_VAL_LSB ));
 
    if (voltage < 0)
        hwVal = ~hwVal + 1;
    hwVal &= 0x1FFFF;
    return hwVal;
} 

}

/******************************************************************************/
PDWaveToolCompareLevel::PDWaveToolCompareLevel(int nResId, double hi, double lo) :
   m_nResId(nResId), m_hi(hi), m_lo(lo)
{
}

PDWaveToolCompareLevel::PDWaveToolCompareLevel(int nResId, int vSteps, double hi, double lo) :
   m_nResId(nResId), m_hi(hi), m_lo(lo)
{
    m_fStep = (m_hi - m_lo) / vSteps;
}

void PDWaveToolCompareLevel::getCompareLevels(int nStep, double& hi, double& lo)
{
    lo = m_lo + nStep * 2 * m_fStep;
    hi = lo + m_fStep;
}

PD_WFCPContext::PD_WFCPContext()
{
}

// Save HW state before capturing started
void PD_WFCPContext::saveContext(utl_IPinML const& pins)
{
    m_mapRegisters.clear();
    ipins = pins;
    save_dcm();
}

// Save DCM state before capturing started
void PD_WFCPContext::save_dcm()
{
    PD_PatCaptHwAccess capHWA;
    Core::HWContext& hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register& reg(hwc.getRegister());
    const Core::Resource rsrc(ipins.GetFilteredTesterBusResource());
    for (Core::SegmentRsrcIter segiter(rsrc); !segiter.atEnd(); ++segiter)
    {
        bool bFirst = true;
        int nFirstID;
        for (Core::RsrcItemIter rsrciter(*segiter); !rsrciter.atEnd(); ++rsrciter)
        {
            Core::HWContext::ResourcePusher push(hwc, *rsrciter);
            int resID = rsrciter.getIterId();
            if (bFirst)
            {

                m_mapRegisters[resID].dcQualMode    = capHWA.getDCQualMode(hwc);
                m_mapRegisters[resID].trigMode      = capHWA.getCaptTrigMode(hwc);
                m_mapRegisters[resID].armMode       = capHWA.getCaptArmMode(hwc);

                m_mapRegisters[resID].armAddr       = capHWA.getArmStartAddress(hwc);
                m_mapRegisters[resID].trigCyc       = capHWA.getCaptStartCycle(hwc);
                m_mapRegisters[resID].stopCounter   = capHWA.getCaptMaxSampleCount(hwc);

                reg.setResource(*rsrciter);

                m_mapRegisters[resID].phase         = reg.read(TG_WFCAP) | TG_WFCAP_WFCV_WE;    // WE
                m_mapRegisters[resID].tg_mode_stb   = reg.read(TG_MODE_STB) | TG_MODE_STB_STB_WE;    // WE
                m_mapRegisters[resID].voh           = reg.read(PE_CMP_VOH_REF);
                m_mapRegisters[resID].vol           = reg.read(PE_CMP_VOL_REF);
                bFirst = false;
                nFirstID = resID;
            }
            else
            {
                m_mapRegisters[resID].dcQualMode    = m_mapRegisters[nFirstID].dcQualMode;
                m_mapRegisters[resID].trigMode      = m_mapRegisters[nFirstID].trigMode;
                m_mapRegisters[resID].armMode       = m_mapRegisters[nFirstID].armMode;

                m_mapRegisters[resID].armAddr       = m_mapRegisters[nFirstID].armAddr;
                m_mapRegisters[resID].trigCyc       = m_mapRegisters[nFirstID].trigCyc;
                m_mapRegisters[resID].stopCounter   = m_mapRegisters[nFirstID].stopCounter;
                m_mapRegisters[resID].phase         = m_mapRegisters[nFirstID].phase;

                reg.setResource(*rsrciter);
                m_mapRegisters[resID].tg_mode_stb   = reg.read(TG_MODE_STB) | TG_MODE_STB_STB_WE;    // WE
                m_mapRegisters[resID].voh           = reg.read(PE_CMP_VOH_REF);
                m_mapRegisters[resID].vol           = reg.read(PE_CMP_VOL_REF);
            }
        }
    }
}    // void PD_WFCPContext::save_dcm()

// Restore previously saved HW state
void PD_WFCPContext::restoreContext()
{
    if (m_mapRegisters.empty())
        return;

    PD_PatCaptHwAccess capHWA;
    Core::HWContext& hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register& reg(hwc.getRegister());
    const Core::Resource rsrc(ipins.GetFilteredTesterBusResource());
    for (Core::SegmentRsrcIter segiter(rsrc); !segiter.atEnd(); ++segiter)
    {
        bool bFirst = true;
        for (Core::RsrcItemIter rsrciter(*segiter); !rsrciter.atEnd(); ++rsrciter)
        {
            int resID = rsrciter.getIterId();
            Core::HWContext::ResourcePusher push(hwc, *rsrciter);
            if (bFirst)
            {
                capHWA.setArmStartAddress(hwc, m_mapRegisters[resID].armAddr);
                capHWA.setCaptStartCycle(hwc, m_mapRegisters[resID].trigCyc, PD_CAPT_WAVEFORM);
                capHWA.setCaptMaxSampleCount(hwc, m_mapRegisters[resID].stopCounter);
                capHWA.setDCQualifyMode(hwc, m_mapRegisters[resID].dcQualMode);
                capHWA.setCaptTriggerMode(hwc, m_mapRegisters[resID].trigMode);
                capHWA.setCaptArmMode(hwc, m_mapRegisters[resID].armMode);
                reg.setResource(*rsrciter);
                reg.write(TG_WFCAP, m_mapRegisters[resID].phase);
                bFirst = false;
            }
            reg.setResource(*rsrciter);
            reg.write(PSR_MODE_STB, PSR_MODE_STB_WFCAP_WE);
            reg.write(TG_MODE_STB, m_mapRegisters[resID].tg_mode_stb);
            reg.write(PE_CMP_VOH_REF, m_mapRegisters[resID].voh);    // setVOH
            reg.write(PE_CMP_VOL_REF, m_mapRegisters[resID].vol);    // setVOL
        }
    }
    m_mapRegisters.clear();
    
}

void PD_WFCPContext::dumpContext(RegisterMap& dumpMap)
{
    dumpMap.clear();
    for (RegisterMap::iterator iter = m_mapRegisters.begin(); iter != m_mapRegisters.end(); ++iter)
        dumpMap[iter->first] = iter->second;
} 

/******************************************************************************/
PD_WFCManager *PD_WFCManager::m_pInstance = 0;

PD_WFCManager::PD_WFCManager() :
   m_bCaptureInProgress(false),
   vstepIdxMax(-1),
   vstepIdxCurrent(-1),
   timestampMax(0.0),
   phaseIdxMax(-1),
   phaseIdxCurrent(0),
   isBurstComplete(false),
   volM1D(UTL_VOID), vohM1D(UTL_VOID),
   simDataSetupCallback(NULL),
   m_Context(),
   m_sampleResolution(10e-9),
   m_5nsResolution(5e-9),
   maxPipelineOffset(0)
{
}

PD_WFCManager::~PD_WFCManager()
{
    releaseCapture();
}

// compute hw resolution
double PD_WFCManager::getResolution(double res) const
{
    return (static_cast<signed int>(res / TG_WFCAP_WFCV_LSB + 0.5) * TG_WFCAP_WFCV_LSB); // LSB = 10ns / 0x400
}
// return real hw resolution from evened out resolution
double PD_WFCManager::getHwResolution() const
{
    return PD_RESOLUTION_DC;
}

// return num voltage steps (pair of compare levels captured per burst) from user vsteps
int PD_WFCManager::getVSteps(int vstep)
{
    if (vstep >= 0)
    {
        // real vstep = half of even up user vsteps
        vstepIdxMax = vstep + (vstep % 2);
        vstepIdxMax >>= 1;
    }
    return (vstepIdxMax);
}

// Compute phaseIdxMax and approximated resolution and numBurts (per pair of compare levels)
unsigned int PD_WFCManager::getNumBursts(double res, double duration)
{
    // LSB <= resolution <= PD_RESOLUTION_DC
    if (res < TG_WFCAP_WFCV_LSB)
        res = TG_WFCAP_WFCV_LSB;
    else if (res > m_sampleResolution)
        res = m_sampleResolution;
    
    phaseIdxMax = std::ceil(m_sampleResolution / res);
    resolution = m_sampleResolution / phaseIdxMax; // even out resolution within sampling period, thus not a fixed hw resolution

    // duration is the total duration of the capture in the phase, from user start (cycle/label) till stop cycle count.
    // Because each burst cycle may have different period, calculation should all be time based, not cycle.
    // duration is already taking into account the cycle count.
    // cycle count is the number of cycles to capture, adjusted to the current refTime.
    // No use here since there is no fixed relationship between cycle period and num samples.
    // use durationRemainder = duration - refTime instead to compute num samples to capture

    int nBurstsPerPhase(std::ceil(duration / (MAX_SAMPLES * m_sampleResolution)));
    int nBursts(phaseIdxMax * nBurstsPerPhase); // approximation since num burst per shift (num stages) may vary
#ifdef PD_WFC_DEBUG
    std::cout << "getNumBursts(res=" << res << ", duration=" << duration << "): MAX_DURATION=" << (MAX_SAMPLES * m_sampleResolution) << ", resolution=" << resolution << ", phaseIdxMax=" << phaseIdxMax << ", nBurstsPerPhase=" << nBurstsPerPhase << ", numBursts=" << nBursts << std::endl;
#endif
    return (nBursts);
}

// Sets new capture object.
// Get input parameters, calculate inputs count, total duration, and check is memory enough
// in case no, perform additional calculations to know how use the memory to gather all required data
void PD_WFCManager::wfCaptureObjectSetup(int objectId)
{
    UTLWFCaptureSupport wfCapture(objectId);
    m_sampleResolution = PD_RESOLUTION_DC * UTLTestProgSupport::GetActivePeriodRatio();
    utl_HWAttr PD_HWAttr(PD_DIGITAL_DRIVER::GetPDHWAttrFilter());
    SITE site(wfCapture.GetGlobalParams().site);
    UTLBurstExecSupport ActBurstSupport(UTLBurstExecSupport::GetActiveBurstId()); // we need this for the digital slices
    UTLDigitalSliceIter sliceItr = ActBurstSupport.GetDigitalSliceIter();
    m_aSliceParams.resize(sliceItr.GetNumSlices());
    int nIndex = 0;
    PinML m_CurPins(UTL_GetPinMLFromPgid(m_CurIPins.GetPgid()));
    for (sliceItr.Begin(); !sliceItr.End(); ++sliceItr, ++nIndex)
    {
        UTLDigitalSlice tempSlice(*sliceItr);
        PinML slicePinML = ActBurstSupport.GetPins(tempSlice);
        PinML tempPinML = m_CurPins * slicePinML; // intersection of row pins and slice pins
        m_aSliceParams[nIndex].activeIPins = UTL_GetInternalPinML(tempPinML);
        if (!(m_aSliceParams[nIndex].activeIPins.GetHWTypes(site).Contains(PD_HWAttr)))
        {
            --nIndex;
            continue;
        }
        m_aSliceParams[nIndex].activeIPins.SetFilter(PD_HWAttr);
        m_aSliceParams[nIndex].sliceParams = wfCapture.GetSliceParams(tempSlice);
        UTLWFCaptureSliceParams& sliceParams(m_aSliceParams[nIndex].sliceParams);

        if (sliceParams.stopTriggerType == UTLWFCaptureTriggerLabel) 
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Stop on address not supported on PD",
             m_CurPins, NO_SITES,
                           UTL_VOID,
             __FILE__, __LINE__);
        }
    }
    m_aSliceParams.resize(nIndex);
    // Generate std::map< resID, utl_PinSRec *>
    setupResToPinMap();
    timestampMax = 0.0;
}

// Setups HW and data storage for new capturing in response mode (logic mode)
void PD_WFCManager::setupResponseCapture(int objectId, utl_IPinML const& pins)
{
    m_CurIPins = pins;

    // initialize UTLWFCapture
    wfCaptureObjectSetup(objectId);

// Hardware setup
// Set up compare levels and control registers
    UTLWFCaptureSupport wfCapture(objectId);
    SITE site(wfCapture.GetGlobalParams().site);
    m_curRsrc = (m_CurIPins.GetFilteredTesterBusResource());
    Core::Resource const& siteRsrc(Core::ResourceManager::Reference().getSiteGroup(site));
    m_curRsrc &= siteRsrc; // filter by current site

    int numOfRows = wfCapture.GetNumRows();
    utl_HWAttr PD_HWAttr(PD_DIGITAL_DRIVER::GetPDHWAttrFilter());
    for (int i = 0; i < numOfRows; i++)
    {
        UTLWFCaptureRowParams rowParams = wfCapture.GetRowParams(i);

        // skip if row is not in Response mode (TriLevel mode)
        if (rowParams.rowType != UTLWFCaptureRowTrilevel)
            continue;

        // skip if row does not contain any PD pins
        utl_IPinML rowIPinML = UTL_GetInternalPinML(rowParams.pins);
        if (!(rowIPinML.GetHWTypes(site).Contains(PD_HWAttr)))
            continue;

        // Capture object has at least one enabled row in response mode with PD1 pins
        m_bCaptureInProgress = true;

        // perform levels values calculation
        rowIPinML.SetFilter(PD_HWAttr);
        processCompareLevels(rowIPinML, rowParams.low, rowParams.lowVoltageType,
                             rowParams.high, rowParams.highVoltageType);
    }
    if (!m_bCaptureInProgress)
        releaseCapture();
    else
        hwSetup(true);        // true indicates scope mode

}

void PD_WFCManager::hwSetup(bool isResponseMode)
{
    static unsigned int const nWFCAPData(TG_WFCAP_WFCV_WE);

    PD_PatCaptHwAccess capHWA;
    Core::HWContext& hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register& reg(hwc.getRegister());

    double voh, vol;
    for (int n(0), len(m_aSliceParams.size()); n < len; ++n)
    {
        Core::HWContext::ResourcePusher push(hwc, m_aSliceParams[n].activeIPins.GetFilteredTesterBusResource());
        capHWA.resetCaptStoreEngine(hwc);
        capHWA.setupWFCaptureControl(hwc);
        capHWA.setDCQualifyMode(hwc, DC_ALWAYS);
        capHWA.setCLCStartAddress(hwc, 0);
        reg.setResource(hwc.getResource());
        reg.write(TG_WFCAP, nWFCAPData); // WE and shift = 0

        for (utl_IPinMLIter piter(m_aSliceParams[n].activeIPins.Begin()); !piter.End(); ++piter)
        {
            int nResID((*piter).GetTesterBusResourceItem().getRsrcNum());
            reg.setResource((*piter).GetTesterBusResourceItem());
            reg.write(PSR_MODE_STB, PSR_MODE_STB_WFCAP_WE | PSR_MODE_STB_WFCAP);
                                              // Setup voltage Levels
            if (m_mapCapResidLevels.find(nResID) != m_mapCapResidLevels.end())
            {
                if (isResponseMode)
                    m_mapCapResidLevels[nResID]->getCompareLevels(voh, vol);
                else
                    m_mapCapResidLevels[nResID]->getCompareLevels(0, voh, vol);
                reg.write(PE_CMP_VOH_REF, convertVoltToHex(voh)); // setVOH
                reg.write(PE_CMP_VOL_REF, convertVoltToHex(vol)); // setVOL
            }
        }
    }
}

// Setup HW and data storage for new capturing in scope mode
bool PD_WFCManager::setupScopeCapture(int objectId, utl_IPinML const& pins)
{
    // initialize UTLWFCapture
    m_CurIPins = pins;

    // initialize UTLWFCapture
    wfCaptureObjectSetup(objectId);

// Hardware setup
// Set up compare levels and control registers
    UTLWFCaptureSupport wfCapture(objectId);
    SITE site(wfCapture.GetGlobalParams().site);

    m_curRsrc = (m_CurIPins.GetFilteredTesterBusResource());
    Core::Resource const& siteRsrc(Core::ResourceManager::Reference().getSiteGroup(site));
    m_curRsrc &= siteRsrc; // filter by current site

    int numOfRows = wfCapture.GetNumRows();
    utl_HWAttr PD_HWAttr(PD_DIGITAL_DRIVER::GetPDHWAttrFilter());
    for (int i = 0; i < numOfRows; i++)
    {
        UTLWFCaptureRowParams rowParams = wfCapture.GetRowParams(i);

        // skip if row is not in Response mode (TriLevel mode)
        if (rowParams.rowType != UTLWFCaptureRowScope)
            continue;

        // skip if row does not contain any PD1 pins
        utl_IPinML rowIPinML = UTL_GetInternalPinML(rowParams.pins);
        if (!rowIPinML.GetHWTypes(site).Contains(PD_HWAttr))
            continue;

        // Capture object has at least one enabled row in response mode with PD1 pins
        m_bCaptureInProgress = true;

        // perform levels values calculation
        rowIPinML.SetFilter(PD_HWAttr);
        if (rowParams.highVoltageType == UTLWFCaptureMinMaxVoltage && rowParams.lowVoltageType == UTLWFCaptureMinMaxVoltage) // assuming both htype and ltype are UTLWFCaptureMinMaxVoltage in scope mode
            processCompareLevels(rowIPinML, vstepIdxMax << 1, rowParams.low, rowParams.high);
    }
    if (!m_bCaptureInProgress)
        releaseCapture();
    else
        hwSetup(false);       // false indicates scope mode

    return (true);
}

void PD_WFCManager::releaseCapture()
{
    m_bCaptureInProgress = false;
    vstepIdxMax = -1;
    vstepIdxCurrent = -1;
    timestampMax = 0.0;
    phaseIdxMax = -1;
    phaseIdxCurrent = 0;
    isBurstComplete = false;

    // Data storage release
    m_aMergedScopeArray.clear();
    m_aMergedResponseArray.clear();

    std::map<int, PDWaveToolCompareLevel *>::iterator levelIter;
    for (levelIter =  m_mapCapResidLevels.begin(); levelIter != m_mapCapResidLevels.end(); ++levelIter)
        delete levelIter->second;

    m_mapCapResidLevels.clear();
    volM1D = UTL_VOID;
    vohM1D = UTL_VOID;
}

bool PD_WFCManager::isLastBurst() const
{
    bool isLastPhase(isBurstComplete && (phaseIdxCurrent == phaseIdxMax - 1));
    return ((vstepIdxCurrent >= 0) ? isLastPhase && vstepIdxCurrent == vstepIdxMax - 1 : isLastPhase);
}

// In case memory is not enough for capturing all necessary data we should divide
// each shift among several bursts, so for some bursts we need to change phase shift
// and for others Trigger startCycle and cycles count
void PD_WFCManager::setupNextBurst(int objectId)
{
    unsigned int phaseRegVal(TG_WFCAP_WFCV_WE);
    // We finished capturing the burst, advance to the next phase
    if (isBurstComplete) // get next phase shift modulo phase shift Max
    {
        ++phaseIdxCurrent;
        phaseIdxCurrent %= phaseIdxMax;
        phaseRegVal |= static_cast<unsigned int>(static_cast<int>(resolution * phaseIdxCurrent / TG_WFCAP_WFCV_LSB + 0.5));
        timestampMax = 0;
    }
    UTLWFCaptureSupport wfCapture(objectId);
    UTLWFCaptureGlobalParams globalParams(wfCapture.GetGlobalParams());
#ifdef PD_WFC_DEBUG
    if (!isBurstComplete)
    {
        std::cout << "setupNextBurst: duration=" << globalParams.duration << ": timestampMax=" << timestampMax << ", isBurstComplete=" << isBurstComplete << ", phaseIdxCurrent=" << phaseIdxCurrent << ", phaseShift=" << (resolution * phaseIdxCurrent) << std::endl;
    }
#endif
    utl_HWAttr PD_HWAttr(PD_DIGITAL_DRIVER::GetPDHWAttrFilter());
    UTLBurstExecSupport ActBurstSupport(UTLBurstExecSupport::GetActiveBurstId());
    UTLDigitalSliceIter sliceItr(ActBurstSupport.GetDigitalSliceIter());
    for (sliceItr.Begin(PD_HWAttr); !sliceItr.End(); ++sliceItr)
    {
        UTLDigitalSlice const& slice(*sliceItr);
        Core::HWContext& hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::Register& reg(hwc.getRegister());
        Core::Resource rsrc(m_CurIPins.GetFilteredTesterBusResource());
        PinML slicePinML(ActBurstSupport.GetPins(slice));
        rsrc &= UTL_GetInternalPinML(slicePinML).GetFilteredTesterBusResource(); // filter by slice
        Core::Resource const& siteRsrc(Core::ResourceManager::Reference().getSiteGroup(globalParams.site));
        rsrc &= siteRsrc; // filter by current site
        if (rsrc.empty())
            continue;

        UTLWFCaptureSliceParams sliceParams(wfCapture.GetSliceParams(slice, timestampMax));
        timestampMax = sliceParams.refTime;
#ifdef PD_WFC_DEBUG
        if (timestampMax > 0)
            cout << "corrected timestampMax=" << timestampMax << " newStartCycle=" << sliceParams.startCycle << " expectedPeriod=" << feng(timestampMax/(sliceParams.startCycle-1), 6) << endl;
#endif

        unsigned int samplesCount  = static_cast<unsigned int>(static_cast<int>(ceil((globalParams.duration - sliceParams.refTime + maxPipelineOffset - m_5nsResolution - phaseIdxCurrent * resolution) / m_sampleResolution)));
        if (samplesCount > MAX_SAMPLES)
            samplesCount = MAX_SAMPLES;

        unsigned int memSize(samplesCount);
        
#ifdef PD_WFC_DEBUG
        std::cout << "  sliceRsrc=" << rsrc << ", refTime=" << sliceParams.refTime << ": samplesCount=" << (memSize / WORD_PER_CYCLE) << ", memSize=" << memSize << ", startCycle=" << sliceParams.startCycle << std::endl;
#endif

#ifdef DEBUG_REGS_setupNextBurst
        PD_TesterBusTracer *ptbTracer = new PD_TesterBusTracer(true);
#endif
        PD_PatCaptHwAccess capHWA;
        capHWA.resetCaptStoreEngine(hwc); // reset capture hardware for next burst
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
        {
            Core::HWContext::ResourcePusher push(hwc, *segItr);
            reg.setResource(hwc.getResource());
            if (isBurstComplete)
            {
                reg.write(TG_WFCAP, phaseRegVal); // phase shift
            }
#ifdef PD_WFC_DEBUG
            std::cout << "    segrsrc=" << hwc.getResource() << ": startCycle=" << sliceParams.startCycle << std::endl;
#endif
            capHWA.setupWFCaptureControl(hwc);
            int startCycle = sliceParams.startCycle;
            int startAddr = -1;
            if (sliceParams.startTriggerType == UTLWFCaptureTriggerLabel) // trigger on label
            {
                PD_PLId plid(*sliceItr, sliceParams.startPlid);
                if (plid.Valid())
                {
                    unsigned int patternLoadAddr(0xFFFFFFFF), len(0xFFFFFFFF);
                    if (PD_MTDPatternAllocator::Instance()->GetPatternInfo(plid.GetPid(), patternLoadAddr, len))
                        startAddr = plid.GetVectorOffset() + patternLoadAddr / 8;
                    if (startCycle == 0)
                        startCycle = 1;
                }
            }
            capHWA.setTriggerAndArmMode(hwc, startCycle, startAddr);
            capHWA.setCaptMaxSampleCount(hwc, memSize);
            capHWA.setCLCStartAddress(hwc, 0);
        }
    }
}

// Setup HW for capturing of next voltage step
// mut be called after setupNextBurst which setups phaseIdxCurrent
void PD_WFCManager::setupNextStep()
{
    if ((!phaseIdxCurrent && isBurstComplete) || vstepIdxCurrent == -1) // starting a new phase: increment vstep
        ++vstepIdxCurrent;

    double vol, voh;
#ifdef PD_WFC_DEBUG
    std::cout << "setupNextStep vstep=" << vstepIdxCurrent << std::endl;
    bool isPrint(true);
#endif

    Core::HWContext& hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register& reg(hwc.getRegister());
    for (Core::SegmentRsrcIter segiter(m_curRsrc); !segiter.atEnd(); ++segiter)
        for (Core::RsrcItemIter rsrciter(*segiter); !rsrciter.atEnd(); ++rsrciter)
        {
            int nResID = rsrciter.getIterId();
            reg.setResource(*rsrciter);

            // Setup voltage Levels
            if (m_mapCapResidLevels.find(nResID) != m_mapCapResidLevels.end())
            {
                m_mapCapResidLevels[nResID]->getCompareLevels(vstepIdxCurrent, voh, vol);
                reg.write(PE_CMP_VOH_REF, convertVoltToHex(voh));    // setVOH
                reg.write(PE_CMP_VOL_REF, convertVoltToHex(vol));    // setVOL
                hwc.usDelay() |= reg.getTag(0).get();

#ifdef PD_WFC_DEBUG
                if (isPrint)
                {
                    std::cout << "  rsrc=" << (*segiter) << ": vol=" << vol << ", voh=" << voh << std::endl;
                    isPrint = false;
                }
#endif
            }
        }
    hwc.usDelay().wait();
} 

void PD_WFCManager::setupResToPinMap()
{
    UTLBurstExecSupport ActBurstSupport(UTLBurstExecSupport::GetActiveBurstId()); // we need this for the digital slices
    for (utl_IPinMLIter piter = m_CurIPins.Begin(); !piter.End(); piter++)
    {
        int res = (*piter).GetTesterBusResourceItem().getRsrcNum();
        m_mResToPin[res] = piter;

        // find slice for this pin
        UTLDigitalSliceIter sliceItr = ActBurstSupport.GetDigitalSliceIter();
        for (sliceItr.Begin(); !sliceItr.End(); ++sliceItr)
        {   
            PinML slicePinML = ActBurstSupport.GetPins(*sliceItr);// filter by slice
            if (slicePinML.Find(UTL_GetPinMFromPgid(piter->GetPgid())) >= 0)
                m_mResToSlice[res] = *sliceItr;
        }
    }
}

PD_WFCManager* PD_WFCManager::getInstance()
{
    if (!m_pInstance)
        m_pInstance = new PD_WFCManager();
    return (m_pInstance);
}

void PD_WFCManager::releaseInstance()
{
    if (m_pInstance)
        delete m_pInstance;
    m_pInstance = 0;
}

void PD_WFCManager::setSimDataCallbackFunction(SimDataSetupCallback callbackFunc)
{
    // callback that can be set in an EUT to setup some simulated data for the iteration
    simDataSetupCallback = callbackFunc;
}

void PD_WFCManager::processCompareLevels(utl_IPinML const& rowPins, int nSteps, double vmin, double vmax)
{
    // scope mode only supports UTLWFCaptureMinMaxVoltage, checked by caller
    if (!rowPins.GetNumPins())
        return;

    UTL_PROPERTY_MANAGER *propMgr(UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(DIGITAL_NAME));
    UTL_PROPERTY_MANAGER::StuffContext stuffer(propMgr, DIGITAL_PR_VOL, PD_DIGITAL_DRIVER::Get_PD3_HWType());
    if (!propMgr->ValidateProperty(DIGITAL_PR_VOL, rowPins, FloatM1D(rowPins.GetNumPins(), vmin)) ||
        !propMgr->ValidateProperty(DIGITAL_PR_VOH, rowPins, FloatM1D(rowPins.GetNumPins(), vmax)))
        return;

    for (utl_IPinMLIter pinItr(rowPins.Begin()); !pinItr.End(); ++pinItr)
    {
        int nResID((*pinItr).GetTesterBusResourceItem().getRsrcNum());
        m_mapCapResidLevels[nResID] = new PDWaveToolCompareLevel(nResID, nSteps, vmax, vmin);
    }
}

void PD_WFCManager::processCompareLevels(utl_IPinML const& rowPins, double vol, UTLWFCaptureVoltageType volType, double voh, UTLWFCaptureVoltageType vohType)
{
    // response mode only supports types UTLWFCaptureFixedVoltage, UTLWFCaptureRatioVoltage and UTLWFCaptureNoVoltage
    if (volType == UTLWFCaptureMinMaxVoltage || vohType == UTLWFCaptureMinMaxVoltage)
        return;
    if (!rowPins.GetNumPins())
        return;

    FloatM1D vihM1D(rowPins.GetNumPins()), vilM1D(rowPins.GetNumPins());
    UTL_PROPERTY_MANAGER *propMgr(UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(DIGITAL_NAME));
    UTL_PROPERTY_MANAGER::StuffContext stuffer(propMgr, DIGITAL_PR_VOL, PD_DIGITAL_DRIVER::Get_PD3_HWType());
    if (volType == UTLWFCaptureRatioVoltage || vohType == UTLWFCaptureRatioVoltage) // using UTLWFCaptureRatioVoltage to indicate this is PatterDebug tool which does not support VOL/VOH user selection
        return;

    if (volType == UTLWFCaptureFixedVoltage) // voltage
    {
        volM1D = FloatM1D(rowPins.GetNumPins(), vol);
        if (!propMgr->ValidateProperty(DIGITAL_PR_VOL, rowPins, volM1D))
            volM1D = UTL_VOID;
    }

    if (vohType == UTLWFCaptureFixedVoltage) // voltage
    {
        vohM1D = FloatM1D(rowPins.GetNumPins(), voh);
        if (!propMgr->ValidateProperty(DIGITAL_PR_VOH, rowPins, vohM1D))
            vohM1D = UTL_VOID;
    }

    if (volM1D == UTL_VOID || vohM1D == UTL_VOID) // UTLWFCaptureNoVoltage or fail validate
        return;
    utl_IPinMLIter pinItr;
    utl_IRFloatM1DIter volItr(volM1D, pinItr);
    utl_IRFloatM1DIter vohItr(vohM1D, pinItr);
    for (pinItr = rowPins.Begin(); !pinItr.End(); ++pinItr)
    {
        int resId((*pinItr).GetTesterBusResourceItem().getRsrcNum());
        m_mapCapResidLevels[resId] = new PDWaveToolCompareLevel(resId, *vohItr, *volItr);
    }
}

// Retrieve capture data memory
void PD_WFCManager::fillResponseDatalogStream(Core::HWContext& hwc, PD_WFCManager::TransInfoMap& pgidTransInfos)
{
    unsigned int maxSamples = 0;
    PD_PatCaptHwAccess capHWA;
    std::vector<unsigned int> anResults;
#ifdef PD_WFC_DEBUG
    bool isPrint(true);
#endif
    isBurstComplete = true;
    Core::Register& reg(hwc.getRegister());
    // Capture memory is  per segment
    for (Core::SegmentRsrcIter segItr(m_curRsrc); !segItr.atEnd(); ++segItr)
    {
        Core::HWContext::ResourcePusher push(hwc, *segItr);
        Core::Register& reg(hwc.getRegister());
        reg.setResource(hwc.getResource().getFirstResourceItem());

        unsigned int capStatus(reg.read(CSC_CSR));
        if (!(capStatus & CSC_CSR_CSC_MEM_WR)) 
        ; //TDO throw no capture acquired
          // burst completion flag per phase


        // setup simulated data for the capture iteration
        if (simDataSetupCallback != NULL)
        {
            // using Pgid of the first pin in the segment to id the segment
            Core::RsrcItemIter rtr(*segItr);
            int nPgId(m_mResToPin[rtr.getIterId()]->GetPgid());
            (*simDataSetupCallback)(m_mResToSlice[rtr.getIterId()], phaseIdxCurrent, vstepIdxCurrent);
        }

        unsigned int numSamples = capHWA.getCaptureDataPtr(hwc) -1;
        unsigned int maxSampleWords = numSamples*5;

        if (isBurstComplete)
        {
            // if we captured enough data to completely fill capture ram, assume that we did not capture
            // the whole burst.
            isBurstComplete = (numSamples < MAX_SAMPLES);
        }

        anResults.clear();

        capHWA.getCaptureData(hwc, 0, maxSampleWords, anResults, true);
        // extract and save data for userPins
        for (Core::RsrcItemIter rtr(*segItr); !rtr.atEnd(); ++rtr)
        {
            int nPgId(m_mResToPin[rtr.getIterId()]->GetPgid());
            int nChannel(rtr.getInstrRelativeId() % 80);
            int nOffset((nChannel % 16) << 1); // 2 bits per channel
            int nMask(3 << nOffset);
            TransInfo& transInfo(pgidTransInfos[nPgId]);
            transInfo.resId = rtr.getIterId();
            TimeStateList& timeStates(transInfo.timeStates);

            reg.setResource(*rtr);
            unsigned int tgdrvDat0 = (reg.read(TG_STROBE_T0) & TG_STROBE_T0_DAT);
            double stageOffset(getResolution(phaseIdxCurrent * resolution) + timestampMax);
#ifdef PD_WFC_DEBUG
            std::cout << "timeStates[pgid=" << std::setw(2) << nPgId << " rsrc=" << *rtr << "] ch=" << std::setw(2) << nChannel << ", nMask=0x" << std::hex << std::setw(8) << nMask << std::dec << ", rawDataSize=" << anResults.size() << ", CGEN_LEN=" << capHWA.getCaptMaxSampleCount(hwc) << ", isBurstComplete=" << isBurstComplete << ", CSC_CSR=0x" << std::hex << capStatus << std::dec << ", timestampFirst=" << stageOffset << " (t,s)=" << endl;
#endif
            // this is some hardware delay that the comparators go though that the capture trigger
            // does not. The capture triggers early by this amount making the comparators seem later.
            // So subtract this amount off of our time offsets.
            double sampleOffset = m_5nsResolution; // note: theis offset is needed since WFC strobe path is one 5nS tick longer than a normal functional strobe (Refer to SPR157971)
            double capturePipelineOffset = tgdrvDat0 * m_5nsResolution;


            ////////////////////////////////////////////////////////////////////
            //  The hardware starts sampling before the pattern starts. Because of that
            //  a few first samples should be discarded.
            //  The following loop iterates thru all valid samples.
            //  The value of firstSampleNo variable is a calculated number of first valid sample for given phase.
            //  All samples taken before that number will be discarded.
            //  The  numSamples variable is equal to the number of all captured cycles.
            //  The sampleTime variable contains the time of sample, initially calculated for the firstSampleNo and
            //  incremented by m_sampleResolution on each iteration.
            //  Each hardware sample is a record of 5 32-bit words, which contains 2-bit state for all 80 channels on given segment,
            //  The state of particular channel for particular sample van be extracted from sample array 'anResults' using following expression
            //  anResults[sampleNo*5 +  channelNo / 16] >> (channelNo % 16) * 2
            //  The value of 'offset' variable  is equal to sampleNo*4 +  channelNo / 16.
            //  The value initialized for sampleNo = firstSampleNo and incremented by 5 (WORD_PER_CYCLE) on each iteration.

            unsigned int firstSampleNo = static_cast<unsigned int>(static_cast<int>(floor((capturePipelineOffset + sampleOffset - phaseIdxCurrent * resolution) / m_sampleResolution)));
            unsigned int numSamples = anResults.size() / WORD_PER_CYCLE;
            double sampleTime = sampleOffset + stageOffset - capturePipelineOffset + firstSampleNo * m_sampleResolution;
            int offset = firstSampleNo * WORD_PER_CYCLE + nChannel / 16;

            unsigned int stateLast = 0xFFFFFFFF; // impossible state

            for (int sampleNo = firstSampleNo; sampleNo < numSamples; sampleNo++)
            {
                static int exchange2LsbBits[] = { 0, 2, 1, 3 };
                char state = exchange2LsbBits[(anResults[offset] & nMask) >> nOffset];
                if (state != stateLast || sampleNo == firstSampleNo+numSamples-1)
                {
                    timeStates.push_back(TimeStateList::value_type(sampleTime, state));
                    stateLast = state;
                }
                sampleTime += m_sampleResolution;
                offset += WORD_PER_CYCLE;
            }
            maxSamples = max(maxSamples, numSamples - firstSampleNo);
        }
        // move to 0 address for the next writing
        capHWA.setCLCStartAddress(hwc, 0);
    }
    timestampMax += (maxSamples * m_sampleResolution); // advance to the next stage
}

// Retrieve capture data memory, fill scope extras
void PD_WFCManager::fillScopeDatalogStream(Core::HWContext& hwc, PD_WFCManager::TransInfoMap& pgidTransInfos)
{
    fillResponseDatalogStream(hwc, pgidTransInfos); // retrieve data for the last burst
    for (TransInfoMap::iterator ttr(pgidTransInfos.begin()), tEnd(pgidTransInfos.end()); ttr != tEnd; ++ttr)
    {
        TransInfo& transInfo(ttr->second);
        if (m_mapCapResidLevels.find(transInfo.resId) != m_mapCapResidLevels.end())
            m_mapCapResidLevels[transInfo.resId]->getCompareLevels(vstepIdxCurrent, transInfo.voh, transInfo.vol);
    }
#ifdef PD_WFC_DEBUG
    std::cout << "timeStates[pgid=" << std::setw(2) << pgidTransInfos.begin()->first << "] vol=" << pgidTransInfos.begin()->second.vol << ", voh=" << pgidTransInfos.begin()->second.voh << std::endl;
#endif
}










