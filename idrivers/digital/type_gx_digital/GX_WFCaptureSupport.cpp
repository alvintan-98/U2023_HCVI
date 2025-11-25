#include "GX_WFCaptureSupport.h"
#include "gx_digital.h"
#include "config/phx_gx1/GX1Globals.h"
#include "dev/UTLDigitalSupport.h"
#include "support_lib/gx_digital/burst_support/GX_BurstLoader.h"
#include "support_lib/gx_digital/pattern/GX_PLId.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include <cmath>

//#define GX1_WFC_DEBUG

using namespace LTXC;
using namespace PHX_GX1::SEG1::STG;

namespace
{
#define IS_EQUAL_DOUBLE(val1, val2)  \
           ( fabs(val1-val2) < 1.0e-4 ? true:false)

unsigned int const MAX_SAMPLES =  (1 << 25) - 1 - 32; // this is the maximum number of samples that will fit in capture memory. 32 samples reserved.
double const MAX_DURATION(MAX_SAMPLES * GX_RESOLUTION_DC); // Max 32M samples @ 10ns can be saved in the DCM
double const CMPH_TH_REF_VAL_MIN(-1.4);
double const CMPH_TH_REF_VAL_MAX(6.0);
double const CMPH_TH_REF_VAL_LSBl((CMPH_TH_REF_VAL_MAX - CMPH_TH_REF_VAL_MIN)/ 0x10000);
unsigned int const CSC_CSR_CAPT_OVF_MASK(CSC_CSR_CAPT_OVF | CSC_CSR_CSC_MEM_END);
unsigned int const WORD_PER_CYCLE(4); // 4 * 32 bit words per sample 

unsigned short convertVoltToHex(double voltage)
{
    return ((voltage - CMPH_TH_REF_VAL_MIN) / CMPH_TH_REF_VAL_LSBl);
}

}

/******************************************************************************/
GXWaveToolCompareLevel::GXWaveToolCompareLevel(int nResId, double hi, double lo) :
   m_nResId(nResId), m_hi(hi), m_lo(lo)
{
}

GXWaveToolCompareLevel::GXWaveToolCompareLevel(int nResId, int vSteps, double hi, double lo) :
   m_nResId(nResId), m_hi(hi), m_lo(lo)
{
    m_fStep = (m_hi - m_lo) / vSteps;
}

void GXWaveToolCompareLevel::getCompareLevels(int nStep, double& hi, double& lo)
{
    lo = m_lo + nStep * 2 * m_fStep;
    hi = lo + m_fStep;
}

RegistersSet& RegistersSet::operator = (const RegistersSet& other)
{
    if (this != &other)
    {
        armMode     = other.armMode;       // Register CGEN_INPUT_FILT_CSR - ARM_MD
        trigMode    = other.trigMode;      // Register CGEN_INPUT_FILT_CSR - TRIG_MD
        dcQualMode  = other.dcQualMode;    // Register CGEN_INPUT_FILT_CSR - DC_QUAL_MD
        armAddr     = other.armAddr;       // Register CGEN_ARM_ADR
        trigCyc     = other.trigCyc;       // Register CGEN_TRIG_CNT
        stopCounter = other.stopCounter;   // Register CGEN_LEN
        vol         = other.vol;           // Register CMPL_TH_REF
        voh         = other.voh;           // Register CMPH_TH_REF
        phase       = other.phase;         // Register TG_WFCAP

    }
    return (*this);
}

bool LTXC::operator==(const RegistersSet& lhs, const RegistersSet& rhs)
{
    if (lhs.armMode != rhs.armMode || lhs.trigMode != rhs.trigMode ||
        lhs.dcQualMode != rhs.dcQualMode || lhs.armAddr != rhs.armAddr ||
        lhs.trigCyc != rhs.trigCyc || lhs.stopCounter != rhs.stopCounter || lhs.vol != rhs.vol ||
        lhs.voh != rhs.voh || lhs.phase != rhs.phase)
        return (false);
    return (true);
}

bool LTXC::operator!=(const RegistersSet& lhs, const RegistersSet& rhs)
{
    return (!(lhs == rhs));
}

/******************************************************************************/
GX_WFCPContext::GX_WFCPContext()
{
}

// Save HW state before capturing started
void GX_WFCPContext::saveContext(utl_IPinML const& pins)
{
    m_mapRegisters.clear();
    ipins = pins;
    save_dcm();
}

// Save DCM state before capturing started
void GX_WFCPContext::save_dcm()
{
    GX_PatCaptHwAccess capHWA;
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
                m_mapRegisters[resID].phase         = reg.read(TG_WFCAP) | TG_WFCAP_WFCV_WE | TG_WFCAP_MODE_WE;    // WE
                m_mapRegisters[resID].voh           = reg.read(CMPH_TH_REF);
                m_mapRegisters[resID].vol           = reg.read(CMPL_TH_REF);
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
                m_mapRegisters[resID].voh           = reg.read(CMPH_TH_REF);
                m_mapRegisters[resID].vol           = reg.read(CMPL_TH_REF);
            }
        }
    }
}    // void GX_WFCPContext::save_dcm()

// Restore previously saved HW state
void GX_WFCPContext::restoreContext()
{
    if (m_mapRegisters.empty())
        return;

    GX_PatCaptHwAccess capHWA;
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
                capHWA.setCaptStartCycle(hwc, m_mapRegisters[resID].trigCyc, GX_CAPT_WAVEFORM);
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
            reg.write(CMPH_TH_REF, m_mapRegisters[resID].voh);    // setVOH
            reg.write(CMPL_TH_REF, m_mapRegisters[resID].vol);    // setVOL
        }
    }
    m_mapRegisters.clear();
}

void GX_WFCPContext::dumpContext(RegisterMap& dumpMap)
{
    dumpMap.clear();
    for (RegisterMap::iterator iter = m_mapRegisters.begin(); iter != m_mapRegisters.end(); ++iter)
        dumpMap[iter->first] = iter->second;
}       // void GX_WFCPContext::dumpContext( RegisterMap &dumpMap )

/******************************************************************************/
GX_WFCManager *GX_WFCManager::m_pInstance = 0;

GX_WFCManager::GX_WFCManager() :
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

GX_WFCManager::~GX_WFCManager()
{
    releaseCapture();
}

// compute hw resolution
double GX_WFCManager::getResolution(double res) const
{
    return (static_cast<signed int>(res / TG_WFCAP_WFCV_LSB + 0.5) * TG_WFCAP_WFCV_LSB); // LSB = 10ns / 0x400
}
// return real hw resolution from evened out resolution
double GX_WFCManager::getHwResolution() const
{
    return (getResolution(resolution));
}

// return num voltage steps (pair of compare levels captured per burst) from user vsteps
int GX_WFCManager::getVSteps(int vstep)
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
unsigned int GX_WFCManager::getNumBursts(double res, double duration)
{
    // LSB <= resolution <= GX_RESOLUTION_DC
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
#ifdef GX1_WFC_DEBUG
    std::cout << "getNumBursts(res=" << res << ", duration=" << duration << "): MAX_DURATION=" << (MAX_SAMPLES * m_sampleResolution) << ", resolution=" << resolution << ", phaseIdxMax=" << phaseIdxMax << ", nBurstsPerPhase=" << nBurstsPerPhase << ", numBursts=" << nBursts << std::endl;
#endif
    return (nBursts);
}

// Sets new capture object.
// Get input parameters, calculate inputs count, total duration, and check is memory enough
// in case no, perform additional calculations to know how use the memory to gather all required data
void GX_WFCManager::wfCaptureObjectSetup(int objectId)
{
    UTLWFCaptureSupport wfCapture(objectId);
    m_sampleResolution = GX_RESOLUTION_DC * UTLTestProgSupport::GetActivePeriodRatio();
    m_5nsResolution = 5e-9 * UTLTestProgSupport::GetActivePeriodRatio();
    utl_HWAttr GX_HWAttr(GX_DIGITAL_DRIVER::GetGXHWAttrFilter());
    SITE site(wfCapture.GetGlobalParams().site);
    UTLBurstExecSupport ActBurstSupport(UTLBurstExecSupport::GetActiveBurstId()); // we need this for the digital slices
    UTLDigitalSliceIter sliceItr = ActBurstSupport.GetDigitalSliceIter();
    m_aSliceParams.resize(sliceItr.GetNumSlices());
    int nIndex = 0;
    int vecNum, scanBit;
    PinML m_CurPins(UTL_GetPinMLFromPgid(m_CurIPins.GetPgid()));
    for (sliceItr.Begin(); !sliceItr.End(); ++sliceItr, ++nIndex)
    {
        UTLDigitalSlice tempSlice(*sliceItr);
        PinML slicePinML = ActBurstSupport.GetPins(tempSlice);
        PinML tempPinML = m_CurPins * slicePinML; // intersection of row pins and slice pins
        m_aSliceParams[nIndex].activeIPins = UTL_GetInternalPinML(tempPinML);
        if (!(m_aSliceParams[nIndex].activeIPins.GetHWTypes(site).Contains(GX_HWAttr)))
        {
            --nIndex;
            continue;
        }
        m_aSliceParams[nIndex].activeIPins.SetFilter(GX_HWAttr);
        m_aSliceParams[nIndex].sliceParams = wfCapture.GetSliceParams(tempSlice);
        UTLWFCaptureSliceParams& sliceParams(m_aSliceParams[nIndex].sliceParams);

        if (sliceParams.stopTriggerType == UTLWFCaptureTriggerLabel) //TODO trigger on label
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Stop on address not supported on GX1",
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
void GX_WFCManager::setupResponseCapture(int objectId, utl_IPinML const& pins)
{
// GX_WFCManager setup
#ifdef DEBUG_REGS_setupResponseCapture
    GX_TesterBusTracer *ptbTracer = new GX_TesterBusTracer(true);
#endif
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
    utl_HWAttr GX_HWAttr(GX_DIGITAL_DRIVER::GetGXHWAttrFilter());
    for (int i = 0; i < numOfRows; i++)
    {
        UTLWFCaptureRowParams rowParams = wfCapture.GetRowParams(i);

        // skip if row is not in Response mode (TriLevel mode)
        if (rowParams.rowType != UTLWFCaptureRowTrilevel)
            continue;

        // skip if row does not contain any GX1 pins
        utl_IPinML rowIPinML = UTL_GetInternalPinML(rowParams.pins);
        if (!(rowIPinML.GetHWTypes(site).Contains(GX_HWAttr)))
            continue;

        // Capture object has at least one enabled row in response mode with GX1 pins
        m_bCaptureInProgress = true;

        // perform levels values calculation
        rowIPinML.SetFilter(GX_HWAttr);
        processCompareLevels(rowIPinML, rowParams.low, rowParams.lowVoltageType,
                             rowParams.high, rowParams.highVoltageType);
    }
    if (!m_bCaptureInProgress)
        releaseCapture();
    else
        hwSetup(true);        // true indicates scope mode

#ifdef DEBUG_REGS_setupResponseCapture
    delete ptbTracer;
#endif
}

void GX_WFCManager::hwSetup(bool isResponseMode)
{
    static unsigned int const nWFCAPData(TG_WFCAP_MODE_WE | (1 << TG_WFCAP_MODE_OFFSET) | TG_WFCAP_WFCV_WE);

    GX_PatCaptHwAccess capHWA;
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
                reg.write(CMPH_TH_REF, convertVoltToHex(voh)); // setVOH
                reg.write(CMPL_TH_REF, convertVoltToHex(vol)); // setVOL
            }
        }
    }
}

// Setup HW and data storage for new capturing in scope mode
bool GX_WFCManager::setupScopeCapture(int objectId, utl_IPinML const& pins)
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
    utl_HWAttr GX_HWAttr(GX_DIGITAL_DRIVER::GetGXHWAttrFilter());
    for (int i = 0; i < numOfRows; i++)
    {
        UTLWFCaptureRowParams rowParams = wfCapture.GetRowParams(i);

        // skip if row is not in Response mode (TriLevel mode)
        if (rowParams.rowType != UTLWFCaptureRowScope)
            continue;

        // skip if row does not contain any GX1 pins
        utl_IPinML rowIPinML = UTL_GetInternalPinML(rowParams.pins);
        if (!rowIPinML.GetHWTypes(site).Contains(GX_HWAttr))
            continue;

        // Capture object has at least one enabled row in response mode with GX1 pins
        m_bCaptureInProgress = true;

        // perform levels values calculation
        rowIPinML.SetFilter(GX_HWAttr);
        if (rowParams.highVoltageType == UTLWFCaptureMinMaxVoltage && rowParams.lowVoltageType == UTLWFCaptureMinMaxVoltage) // assuming both htype and ltype are UTLWFCaptureMinMaxVoltage in scope mode
            processCompareLevels(rowIPinML, vstepIdxMax << 1, rowParams.low, rowParams.high);
    }
    if (!m_bCaptureInProgress)
        releaseCapture();
    else
        hwSetup(false);       // false indicates scope mode

    return (true);
}

void GX_WFCManager::releaseCapture()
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

    std::map<int, GXWaveToolCompareLevel *>::iterator levelIter;
    for (levelIter =  m_mapCapResidLevels.begin(); levelIter != m_mapCapResidLevels.end(); ++levelIter)
        delete levelIter->second;

    m_mapCapResidLevels.clear();
    volM1D = UTL_VOID;
    vohM1D = UTL_VOID;
}

bool GX_WFCManager::isLastBurst() const
{
    bool isLastPhase(isBurstComplete && (phaseIdxCurrent == phaseIdxMax - 1));
    return ((vstepIdxCurrent >= 0) ? isLastPhase && vstepIdxCurrent == vstepIdxMax - 1 : isLastPhase);
}

// In case memory is not enough for capturing all necessary data we should divide
// each shift among several bursts, so for some bursts we need to change phase shift
// and for others Trigger startCycle and cycles count
void GX_WFCManager::setupNextBurst(int objectId)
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
#ifdef GX1_WFC_DEBUG
    if (!isBurstComplete)
    {
        std::cout << "setupNextBurst: duration=" << globalParams.duration << ": timestampMax=" << timestampMax << ", isBurstComplete=" << isBurstComplete << ", phaseIdxCurrent=" << phaseIdxCurrent << ", phaseShift=" << (resolution * phaseIdxCurrent) << std::endl;
    }
#endif
    utl_HWAttr GX_HWAttr(GX_DIGITAL_DRIVER::GetGXHWAttrFilter());
    UTLBurstExecSupport ActBurstSupport(UTLBurstExecSupport::GetActiveBurstId());
    UTLDigitalSliceIter sliceItr(ActBurstSupport.GetDigitalSliceIter());
    for (sliceItr.Begin(GX_HWAttr); !sliceItr.End(); ++sliceItr)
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
#ifdef GX1_WFC_DEBUG
        if (timestampMax > 0)
            cout << "corrected timestampMax=" << timestampMax << " newStartCycle=" << sliceParams.startCycle << " expectedPeriod=" << feng(timestampMax/(sliceParams.startCycle-1), 6) << endl;
#endif
        unsigned int samplesCount  = static_cast<unsigned int>(static_cast<int>(ceil((globalParams.duration - sliceParams.refTime + maxPipelineOffset - m_5nsResolution - phaseIdxCurrent * resolution) / m_sampleResolution)));
        if (samplesCount > MAX_SAMPLES)
            samplesCount = MAX_SAMPLES;
        unsigned int memSize(samplesCount * WORD_PER_CYCLE);
#ifdef GX1_WFC_DEBUG
        std::cout << "  sliceRsrc=" << rsrc << ", refTime=" << sliceParams.refTime << ": samplesCount=" << (memSize / WORD_PER_CYCLE) << ", memSize=" << memSize << ", startCycle=" << sliceParams.startCycle << std::endl;
#endif

#ifdef DEBUG_REGS_setupNextBurst
        GX_TesterBusTracer *ptbTracer = new GX_TesterBusTracer(true);
#endif
        GX_PatCaptHwAccess capHWA;
        capHWA.resetCaptStoreEngine(hwc); // reset capture hardware for next burst
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
        {
            Core::HWContext::ResourcePusher push(hwc, *segItr);
            reg.setResource(hwc.getResource());
            if (isBurstComplete)
            {
                reg.write(TG_WFCAP, phaseRegVal); // phase shift
#ifdef DEBUG_REGS_setupNextBurst
                reg.read(TG_WFCAP);
#endif
            }
#ifdef GX1_WFC_DEBUG
            std::cout << "    segrsrc=" << hwc.getResource() << ": startCycle=" << sliceParams.startCycle << std::endl;
#endif
            capHWA.setupWFCaptureControl(hwc);
            int startCycle = sliceParams.startCycle;
            int startAddr = -1;
            if (sliceParams.startTriggerType == UTLWFCaptureTriggerLabel) // trigger on label
            {
                GX_PLId plid(*sliceItr, sliceParams.startPlid);
                if (plid.Valid())
                {
                    unsigned int patternLoadAddr(0xFFFFFFFF), len(0xFFFFFFFF);
                    if (GX_MTDPatternAllocator::Instance()->GetPatternInfo(plid.GetPid(), patternLoadAddr, len))
                        startAddr = plid.GetVectorOffset() + patternLoadAddr / 8;
                    if (startCycle == 0)
                        startCycle = 1;
                }
            }
            capHWA.setTriggerAndArmMode(hwc, startCycle, startAddr);
            capHWA.setCaptMaxSampleCount(hwc, memSize);
            capHWA.setCLCStartAddress(hwc, 0);
        }
#ifdef DEBUG_REGS_setupNextBurst
        delete ptbTracer;
#endif
    }

}

// Setup HW for capturing of next voltage step
// mut be called after setupNextBurst which setups phaseIdxCurrent
void GX_WFCManager::setupNextStep()
{
    if (!phaseIdxCurrent) // starting a new phase: increment vstep
        ++vstepIdxCurrent;

    double vol, voh;
#ifdef GX1_WFC_DEBUG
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
                reg.write(CMPH_TH_REF, convertVoltToHex(voh));    // setVOH
                reg.write(CMPL_TH_REF, convertVoltToHex(vol));    // setVOL
#ifdef GX1_WFC_DEBUG
                if (isPrint)
                {
                    std::cout << "  rsrc=" << (*segiter) << ": vol=" << vol << ", voh=" << voh << std::endl;
                    isPrint = false;
                }
#endif
            }
        }

}    // void GX_WFCManager::setupNextStep( int nStep )

void GX_WFCManager::setupResToPinMap()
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
}    // void GX_WFCManager::setupResToPinMap()

GX_WFCManager* GX_WFCManager::getInstance()
{
    if (!m_pInstance)
        m_pInstance = new GX_WFCManager();
    return (m_pInstance);
}

void GX_WFCManager::releaseInstance()
{
    if (m_pInstance)
        delete m_pInstance;
    m_pInstance = 0;
}

void GX_WFCManager::setSimDataCallbackFunction(SimDataSetupCallback callbackFunc)
{
    // callback that can be set in an EUT to setup some simulated data for the iteration
    simDataSetupCallback = callbackFunc;
}

void GX_WFCManager::processCompareLevels(utl_IPinML const& rowPins, int nSteps, double vmin, double vmax)
{
    // scope mode only supports UTLWFCaptureMinMaxVoltage, checked by caller
    if (!rowPins.GetNumPins())
        return;

    UTL_PROPERTY_MANAGER *propMgr(UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(DIGITAL_NAME));
    UTL_PROPERTY_MANAGER::StuffContext stuffer(propMgr, DIGITAL_PR_VOL, GX_DIGITAL_DRIVER::Get_GX1_HWType());
    if (!propMgr->ValidateProperty(DIGITAL_PR_VOL, rowPins, FloatM1D(rowPins.GetNumPins(), vmin)) ||
        !propMgr->ValidateProperty(DIGITAL_PR_VOH, rowPins, FloatM1D(rowPins.GetNumPins(), vmax)))
        return;

    //TODO remove, use idriver to write voh/vol
    //TODO filter to display site?
    for (utl_IPinMLIter pinItr(rowPins.Begin()); !pinItr.End(); ++pinItr)
    {
        int nResID((*pinItr).GetTesterBusResourceItem().getRsrcNum());
        m_mapCapResidLevels[nResID] = new GXWaveToolCompareLevel(nResID, nSteps, vmax, vmin);
    }
}

void GX_WFCManager::processCompareLevels(utl_IPinML const& rowPins, double vol, UTLWFCaptureVoltageType volType, double voh, UTLWFCaptureVoltageType vohType)
{
    // response mode only supports types UTLWFCaptureFixedVoltage, UTLWFCaptureRatioVoltage and UTLWFCaptureNoVoltage
    if (volType == UTLWFCaptureMinMaxVoltage || vohType == UTLWFCaptureMinMaxVoltage)
        return;
    if (!rowPins.GetNumPins())
        return;

    FloatM1D vihM1D(rowPins.GetNumPins()), vilM1D(rowPins.GetNumPins());
    UTL_PROPERTY_MANAGER *propMgr(UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(DIGITAL_NAME));
    UTL_PROPERTY_MANAGER::StuffContext stuffer(propMgr, DIGITAL_PR_VOL, GX_DIGITAL_DRIVER::Get_GX1_HWType());
    if (volType == UTLWFCaptureRatioVoltage || vohType == UTLWFCaptureRatioVoltage) // ratio: get vil and vih
    {
        propMgr->GetProperty(DIGITAL_PR_VIL, rowPins, vilM1D);
        propMgr->GetProperty(DIGITAL_PR_VIH, rowPins, vihM1D);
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
        if (!propMgr->ValidateProperty(DIGITAL_PR_VOL, rowPins, volM1D))
            volM1D = UTL_VOID;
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
        if (!propMgr->ValidateProperty(DIGITAL_PR_VOH, rowPins, vohM1D))
            vohM1D = UTL_VOID;
    }

    //TODO use idriver to write voh/vol
    if (volM1D == UTL_VOID || vohM1D == UTL_VOID) // UTLWFCaptureNoVoltage or fail validate
        return;
    utl_IPinMLIter pinItr;
    utl_IRFloatM1DIter volItr(volM1D, pinItr);
    utl_IRFloatM1DIter vohItr(vohM1D, pinItr);
    //TODO filter to display site?
    for (pinItr = rowPins.Begin(); !pinItr.End(); ++pinItr)
    {
        int resId((*pinItr).GetTesterBusResourceItem().getRsrcNum());
        m_mapCapResidLevels[resId] = new GXWaveToolCompareLevel(resId, *vohItr, *volItr);
    }
}

void GX_WFCManager::calcPipelineOffset()
{
    maxPipelineOffset = 0;

    Core::Register& reg = Core::TesterBusIf().getThreadInfo().getHWContext().getRegister();
    for (Core::SegmentRsrcIter segItr(m_curRsrc); !segItr.atEnd(); ++segItr)
    {
        for (Core::RsrcItemIter rtr(*segItr); !rtr.atEnd(); ++rtr)
        {
            const Core::Resource& resource = *rtr;
            reg.setResource(resource);
            double pipelineOffset = (reg.read(TG_STROBE_T0) & TG_STROBE_T0_DAT) * m_5nsResolution;
        
            maxPipelineOffset = max(maxPipelineOffset, pipelineOffset);
        }
    }
}

// Retrieve capture data memory
void GX_WFCManager::fillResponseDatalogStream(Core::HWContext& hwc, GX_WFCManager::TransInfoMap& pgidTransInfos)
{
    unsigned int maxSamples = 0;
    GX_PatCaptHwAccess capHWA;
    std::vector<unsigned int> anResults;
#ifdef GX1_WFC_DEBUG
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
        if (!(capStatus & CSC_CSR_CSC_MEM_WR)) //TODO support sim
        ; //TODO throw no capture acquired
          // burst completion flag per phase

        // setup simulated data for the capture iteration
        if (simDataSetupCallback != NULL)
        {
            // using Pgid of the first pin in the segment to id the segment
            Core::RsrcItemIter rtr(*segItr);
            int nPgId(m_mResToPin[rtr.getIterId()]->GetPgid());
            (*simDataSetupCallback)(m_mResToSlice[rtr.getIterId()], phaseIdxCurrent, vstepIdxCurrent);
        }

        if (isBurstComplete)
        {
            unsigned int capDataPtr = capHWA.getCaptureDataPtr(hwc);
            unsigned int maxSampleCount = capHWA.getCaptMaxSampleCount(hwc);
            // if we captured enough data to completely fill capture ram, assume that we did not capture
            // the whole burst.
            isBurstComplete = (capDataPtr < MAX_SAMPLES * WORD_PER_CYCLE);
            // TBD, burst complete should be based on the overflow flag, but the firmware
            // is not working for that field
//    isBurstComplete &= !((capStatus & CSC_CSR_CAPT_OVF_MASK) == CSC_CSR_CAPT_OVF_MASK); // capture occurred, not overflow
        }
        anResults.clear();
        capHWA.getCaptureData(hwc, 0, capHWA.getCaptureDataPtr(hwc), anResults, true);
        // extract and save data for userPins
        for (Core::RsrcItemIter rtr(*segItr); !rtr.atEnd(); ++rtr)
        {
            int nPgId(m_mResToPin[rtr.getIterId()]->GetPgid());
            int nChannel(rtr.getInstrRelativeId() % 64);
            int nOffset((nChannel % 16) << 1); // 2 bits per channel
            int nMask(3 << nOffset);
            TransInfo& transInfo(pgidTransInfos[nPgId]);
            transInfo.resId = rtr.getIterId();
            TimeStateList& timeStates(transInfo.timeStates);

            reg.setResource(*rtr);
            unsigned int tgdrvDat0 = (reg.read(TG_STROBE_T0) & TG_STROBE_T0_DAT);
            double stageOffset(getResolution(phaseIdxCurrent * resolution) + timestampMax);
#ifdef GX1_WFC_DEBUG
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
            //  Each hardware sample is a record of 4 32-bit words, which contains 2-bit state for all 64 channels on given segment,
            //  The state of particular channel for particular sample van be extracted from sample array 'anResults' using following expression
            //  anResults[sampleNo*4 +  channelNo / 16] >> (channelNo % 16) * 2
            //  The value of 'offset' variable  is equal to sampleNo*4 +  channelNo / 16.
            //  The value initialized for sampleNo = firstSampleNo and incremented by 4 (WORD_PER_CYCLE) on each iteration.

            unsigned int firstSampleNo = static_cast<unsigned int>(static_cast<int>(floor((capturePipelineOffset + sampleOffset - phaseIdxCurrent * resolution) / m_sampleResolution)));
            unsigned int numSamples = anResults.size() / WORD_PER_CYCLE;
            double sampleTime = sampleOffset + stageOffset - capturePipelineOffset + firstSampleNo * m_sampleResolution;
            int offset = firstSampleNo * WORD_PER_CYCLE + nChannel / 16;

            unsigned int stateLast = 0xFFFFFFFF; // impossible state

            for (int sampleNo = firstSampleNo; sampleNo < numSamples; sampleNo++)
            {
                static int exchange2LsbBits[] = { 0, 2, 1, 3 };
                char state = exchange2LsbBits[(anResults[offset] & nMask) >> nOffset];
                if (state != stateLast)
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
void GX_WFCManager::fillScopeDatalogStream(Core::HWContext& hwc, GX_WFCManager::TransInfoMap& pgidTransInfos)
{
    fillResponseDatalogStream(hwc, pgidTransInfos); // retrieve data for the last burst
    for (TransInfoMap::iterator ttr(pgidTransInfos.begin()), tEnd(pgidTransInfos.end()); ttr != tEnd; ++ttr)
    {
        TransInfo& transInfo(ttr->second);
        if (m_mapCapResidLevels.find(transInfo.resId) != m_mapCapResidLevels.end())
            m_mapCapResidLevels[transInfo.resId]->getCompareLevels(vstepIdxCurrent, transInfo.voh, transInfo.vol);
    }
#ifdef GX1_WFC_DEBUG
    std::cout << "timeStates[pgid=" << std::setw(2) << pgidTransInfos.begin()->first << "] vol=" << pgidTransInfos.begin()->second.vol << ", voh=" << pgidTransInfos.begin()->second.voh << std::endl;
#endif
}


