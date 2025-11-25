// ***************************************************************************** 
// MP_digital_burst.cpp
// This is the physical driver for the burst syntax of the MP digital type.
// ***************************************************************************** 

#include "mp_digital.h"
#include "dev/UTLDigitalSupport.h"
#include "UTL_CosmosExceptions.h"

#include "support_lib/mp_digital/burst_support/MP_BurstLoader.h"
#include "support_lib/mp_digital/burst_support/MP_PatHwAccess.h"
#include "support_lib/mp_digital/burst_support/MP_PatternExec.h"
#include "support_lib/mp_digital/pattern_support/MP_PatternLV.h"
#include "support_lib/mp_digital/waveform_compiler_support/MP_WFCompiler.h"

#include "testerbus/resource/SiteHelper.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SiteRsrcIter.h"

#include "Profiler/Region_Timer.hxx"
#include "burst_section_data.h"

#include "XDB/Phoenix/derived/registers/PHX_MP1.h"

using namespace LTXC;
using namespace LTXC::PHX_MP1::SEG1::PAT;

static UTL_PROPERTY_MANAGER *pMan = NULL;

static void cacheFailCycles(unsigned int burstId, const DigitalCollectModeS& collectMode, const IntS& collectSize);

static bool _debugPrint = false;

extern "C" UTL_DRIVER *get_type_mp_digital_driver_instance(); // defined in mp_digital.cpp


// ***************************************************************************** 
// general service

static UTL_PROPERTY_DESCRIPTION GetUsageFlags(bool RD, bool WR, bool VL, bool DC, bool /*CO*/, bool WCC, bool /*RND*/)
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
    if (WCC)
        ret |= UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS;
    return UTL_PROPERTY_DESCRIPTION(ret);
}

static void checkBurstViolation(LTXC::Core::HWContext &hwc)
{
    static bool const isSim(Core::TesterBus::TesterItf::isSimMode());
    if (isSim) return;

    bool frameError(false);
    bool matchError(false);
    bool adrError(false);
    bool cacheError(false);
    Core::Register &reg(hwc.getRegister());
    for (Core::SegmentRsrcIter rtr(hwc.getResource()); !rtr.atEnd(); ++rtr) {
        reg.setResource(rtr.getFirstResourceItem());
        Core::HwStatus::ItemPtr burst_err(reg.getStatusItem("BURST_ERR"));
        if (burst_err->isSet()) {
            unsigned int vgen_csr(reg.read(VGEN_CSR));
            if(vgen_csr & VGEN_CSR_ADR_ERR) { adrError= true; }
            if(vgen_csr & VGEN_CSR_CACHE_ERR) { cacheError= true; }
            if(vgen_csr & VGEN_CSR_FRM_ERR) { frameError = true; }
            if(vgen_csr & VGEN_CSR_MTCH_ERR) { matchError= true; }
            reg.write(VGEN_CSR, VGEN_CSR_ADR_ERR | VGEN_CSR_CACHE_ERR | VGEN_CSR_FRM_ERR | VGEN_CSR_MTCH_ERR);  // clear any error status found
        }
    }
    if(adrError || cacheError || frameError || matchError) {
        UTLBurstExecSupport ActBurstSupport(UTLBurstExecSupport::GetActiveBurstId());
        UTL::StringS burstName(ActBurstSupport.GetName());
        UTL::StringS instrName(UTL_RESOURCE_MANAGER::instance() -> GetHardwareTypeFamilyName (MP_DIGITAL_DRIVER::Get_MP_HWType()));
        std::ostringstream detail;
        detail << "The following violation was detected for burst \"" << burstName << "\" on the " << instrName << " instrument.\n";
        if(adrError) detail << "- Pattern address violation\n";
        if(cacheError) detail << "- Pattern data underflow violation\n";
        if(frameError) detail << "- Frame length violation\n";
        if(matchError) detail << "- Match length violation\n";
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, detail.str().c_str());
    }
}

static bool BurstIsRunning()
{
    static bool const isSim(Core::TesterBus::TesterItf::isSimMode());
    if (isSim) return false;

    UTLDigitalSetupSupport patternSetup(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
    if(!patternSetup.Valid()) return false;
    utl_IPinML iPins = UTL_GetInternalPinML(patternSetup.GetPatternPins());
    iPins.SetFilter(MP_DIGITAL_DRIVER::GetHwAttrFilter());
    const Core::Resource &mpRsrcs(iPins.GetFilteredTesterBusResource());
    if (mpRsrcs.empty()) return false;
    MP_PatSeqHwAccess seqAccess;
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    for (Core::SegmentRsrcIter segItr(mpRsrcs); !segItr.atEnd(); ++segItr) {
        reg.setResource(segItr.getFirstResourceItem());
        if(seqAccess.isSeqRunning(reg))
            return true;
    }
    return false;
}

static void MP_WaitForBurstDone(const LTXC::Cosmos::CpuTickTime &globalStartTime, bool& burstDone)
{
    const int cpuFlag = 4;
    try {
        Region_Timer rt( "MP_WaitForBurstDone", __FILE__, __LINE__, 0 );

        // constrain resources to MP channels in the current PatternSetup (across all domains/slices)
        MP_BSD::BURST_SECTION_DATA *bsd = MP_BSD::BURST_SECTION_DATA::GetInstance();
        UTLDigitalSetupSupport patternSetup(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
        if(!patternSetup.Valid()) return;
        utl_IPinML iPins = UTL_GetInternalPinML(patternSetup.GetPatternPins());
        iPins.SetFilter(MP_DIGITAL_DRIVER::GetHwAttrFilter());
        const Core::Resource &mpRsrcs(iPins.GetFilteredTesterBusResource());
        if (mpRsrcs.empty())
            return;

        FloatS timeoutLimit;
        pMan->GetProperty(DIGITAL_PR_TIMEOUT, timeoutLimit);

        MP_PatSeqHwAccess seqAccess;
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg(hwc.getRegister());

        // This algorithm stays in the loop until the hardware has actually stopped running,
        // even when it has been stopped manually from a timeout.  Also, if the burst has
        // stopped before this function is called, a timeout will not be declared, even if
        // the elapsed time would justify it.
        bool burstRunning = false;
        double globalElapsedTime;
        do {
            // check for one or more boards running
            burstRunning = false;
            for (Core::SegmentRsrcIter segItr(mpRsrcs); !segItr.atEnd(); ++segItr) {
                reg.setResource(segItr.getFirstResourceItem());
                burstRunning = seqAccess.isSeqRunning(reg);
                if (burstRunning)
                    break;
            }

            if (burstRunning) {
                globalElapsedTime = LTXC::Cosmos::CpuTickTime().time(globalStartTime);
                if ( globalElapsedTime >= timeoutLimit ) {
                    bsd->timeoutOccurred( true );
                    {
                        LTXC::Core::SiteHelper siteHelper;
                        siteHelper.changeSites(LTXC::Core::ResourceManager::Reference().getLoadedSites());
                        for (Core::SegmentRsrcIter segItr(mpRsrcs); !segItr.atEnd(); ++segItr) {
                            reg.setResource(segItr.getFirstResourceItem());
                            seqAccess.stopSequencer(reg);
                        }
                    }
                }
                else {

                    // If the burst is still running on any board, but no timeout has occurred, and
                    // at least one board is in a continuous loop based on the CPU flag, then return
                    // immediately, leaving the burst running.
                    for (Core::SegmentRsrcIter segItr(mpRsrcs); !segItr.atEnd(); ++segItr) {
                        reg.setResource(segItr.getFirstResourceItem());
                        if (seqAccess.getSeqFlag(reg, cpuFlag) == true) {
                            burstDone = false;
                            return;
                        }
                    }
                }
                UTL_DRIVER::CheckForReset();
            }
        } while (burstRunning);
        bsd->burstDone( true );

        {
            Core::HWContext::ResourcePusher pushit(hwc, mpRsrcs);
            checkBurstViolation(hwc);
        }

        // if we get here, the burst has truly stopped, so cache the number of cycles executed
        // TODO: With multiple timing domains, data ratios, and mixed instrument drivers, saving the
        // cycle count doesn't make sense anymore because it can vary by data ratio and/or timing domain.
        unsigned int totalCycles = 0;
        for (Core::SegmentRsrcIter segItr(mpRsrcs); !segItr.atEnd(); ++segItr) {
            reg.setResource(segItr.getFirstResourceItem());
            totalCycles = seqAccess.getTotalCycleCount(reg);
        }
        UTLBurstExecSupport burstSupport(bsd->savedBurstId());
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            burstSupport.SetLastBurstCycleCount(*siteItr, totalCycles);
        }
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)
}

// ***************************************************************************** 
// ***************************************************************************** 

// ***************************************************************************** 
// MP_PB_WAIT_DONE Property
// ***************************************************************************** 
class MP_PB_WAIT_DONE : public UTL_PROPERTY_STRUCT
{
public:
    MP_PB_WAIT_DONE () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_PB_WAIT_DONE,
                        GetUsageFlags(false, true, false, false, false, false, false))
    {}

    void Write(const UTL_GENERIC_STRUCT & value);
};

void MP_PB_WAIT_DONE::Write(const UTL_GENERIC_STRUCT& value)
{
    try {
        // constrain resources to MP channels in the current PatternSetup (across all domains/slices)
        UTLDigitalSetupSupport patternSetup(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
        if(!patternSetup.Valid()) return;
        utl_IPinML iPins = UTL_GetInternalPinML(patternSetup.GetPatternPins());
        iPins.SetFilter(MP_DIGITAL_DRIVER::GetHwAttrFilter());
        const Core::Resource &mpRsrcs(iPins.GetFilteredTesterBusResource());

        if (mpRsrcs.any()) {
            UTL_WAIT_FOR_BURST_DONE_STRUCT& st = (UTL_WAIT_FOR_BURST_DONE_STRUCT&) value;
            const LTXC::Cosmos::CpuTickTime &startTime = st.GetStartTime();
            bool burstDone = true;
            MP_WaitForBurstDone(startTime, burstDone);

            UTL_BOOL_RESULTS_STRUCT& dt_res = st.GetResultStruct(MP_DIGITAL_DRIVER::GetDriver());
            dt_res.SetResult(burstDone);
        }
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)
}

// *****************************************************************************
// MP_PB_SET_JSRI Property
// *****************************************************************************
class MP_PB_SET_JSRI : public UTL_PROPERTY_INT_M
{
public:
        MP_PB_SET_JSRI () : UTL_PROPERTY_INT_M(
                        DIGITAL_PR_DT_PB_SET_JSRI,
                        GetUsageFlags(false, true, false, false, false, false, false),
                        -1)
    {}

    void Write(const IntM& unused);
};

void MP_PB_SET_JSRI::Write(const IntM& unused)
{
    try {
        // constrain resources to MP channels in the current PatternSetup (across all domains/slices)
        UTLDigitalSetupSupport patternSetup(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
        if(!patternSetup.Valid()) return;
        utl_IPinML iPins = UTL_GetInternalPinML(patternSetup.GetPatternPins());
        iPins.SetFilter(MP_DIGITAL_DRIVER::GetHwAttrFilter());
        const Core::Resource &mpRsrcs(iPins.GetFilteredTesterBusResource());

        if (mpRsrcs.any()) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "MP: SetJSRIAddress() is not supported.");
        }
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)
}

// *****************************************************************************
// MP_PB_ABORT Property
// *****************************************************************************
class MP_PB_ABORT : public UTL_PROPERTY_INT_S
{
public:
        MP_PB_ABORT () : UTL_PROPERTY_INT_S(
                        DIGITAL_PR_DT_PB_ABORT,
                        GetUsageFlags(false, true, false, false, false, false, false),
                        -1)
    {}

    void Write(const IntS& unused);
};

void MP_PB_ABORT::Write(const IntS& unused)
{
    try {
        SitesContext site_cxt(LOADED_SITES_TYPE); // will cause LoadedSites to be enforced for the duration of this scope
        // constrain resources to MP channels in the current PatternSetup (across all domains/slices)
        UTLDigitalSetupSupport patternSetup(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
        if(!patternSetup.Valid()) return;
        utl_IPinML iPins = UTL_GetInternalPinML(patternSetup.GetPatternPins());
        iPins.SetFilter(MP_DIGITAL_DRIVER::GetHwAttrFilter());
        const Core::Resource &mpRsrcs(iPins.GetFilteredTesterBusResource());

        // stop any MP board pattern sequencer that is running
        if (mpRsrcs.any()) {

            Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
            MP_PatSeqHwAccess seqAccess;
            for (Core::SegmentRsrcIter segItr(mpRsrcs); !segItr.atEnd(); ++segItr) {
                reg.setResource(segItr.getFirstResourceItem());
                seqAccess.stopSequencer(reg);
            }
            LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
            LTXC::Core::HWContext::ResourcePusher pushit(hwc, mpRsrcs);
            checkBurstViolation(hwc);
        }
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)
}

// *****************************************************************************
// MP_PB_STARTED Property
// *****************************************************************************
class MP_PB_STARTED : public UTL_PROPERTY_INT_S
{
public:
        MP_PB_STARTED () : UTL_PROPERTY_INT_S(
                        DIGITAL_PR_DT_PB_STARTED,
                        GetUsageFlags(false, true, false, false, false, false, false),
                        -1)
    {}

    void Write(const IntS& burstId);
};

void MP_PB_STARTED::Write(const IntS& burstId)
{
    UTLBurstExecSupport burstSupport(burstId);
    MP_BSD::BURST_SECTION_DATA *bsd = MP_BSD::BURST_SECTION_DATA::GetInstance();

    bsd->burstDone( false );
    bsd->timeoutOccurred( false );
    bsd->burstStarted( true );

    // if burstId < 0, keep previous value
    if (burstId >= 0)
        bsd->savedBurstId() = burstId;

    // Set the flag that determines whether WaitForPatternResult() should return TM_NOTEST.
    // This occurs when the original burst was started with ExecutePattern() which is defined
    // not to return a value.
    switch (UTLBurstExecSupport::GetActiveTask()) {
        case UTL_BURST_TEST:
        case UTL_BURST_START:
            bsd->resultValid( true );
        break;

        case UTL_BURST_EXEC:
            bsd->resultValid( false );
            break;

        default:
            bsd->resultValid( false );
            break;
    }

    // Save current values that may be needed later to datalog this burst.
    // Concurrent Test may change these "active" values so they are referencing a different
    // burst setup by the time datalogging is performed.
    DIGITAL_COLLECT_MODE collectMode = burstSupport.GetActiveDatalogMode();
    int collectSize = UTLBurstExecSupport::GetActiveDatalogSize();
    bsd->needToCacheFails( collectSize > 0 );
    bsd->savedCollectMode() = collectMode;
    bsd->savedCollectSize() = collectSize;

    // Initialize datalog cache to "empty" for each slice
    try {
        int hwType = MP_DIGITAL_DRIVER::Get_MP_HWType();
        UTLDigitalSliceIter dsIter = burstSupport.GetDigitalSliceIter();
        for (dsIter.Begin(); !dsIter.End(); ++dsIter) {

            // constrain resources to MP channels in the current slice
            UTL::PinML pins = burstSupport.GetPins(*dsIter);
            utl_IPinML iPins = UTL_GetInternalPinML(pins);
            iPins.SetFilter(MP_DIGITAL_DRIVER::GetHwAttrFilter());
            const LTXC::Core::Resource& mpRsrcs(iPins.GetFilteredTesterBusResource());

            if (mpRsrcs.any()) {
                UTLDigitalDlogSliceCache* dlogCache = UTLDigitalDlogCache::instance()->GetDriverCache(hwType, *dsIter);
                dlogCache->Initialize();
            }
        }
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)
}

// *****************************************************************************
// MP_PB_SET_EXEC_LAST Property
// *****************************************************************************
class MP_PB_SET_EXEC_LAST : public UTL_PROPERTY_INT_S
{
public:
        MP_PB_SET_EXEC_LAST () : UTL_PROPERTY_INT_S(
                        DIGITAL_PR_DT_PB_SET_EXEC_LAST,
                        GetUsageFlags(false, true, false, false, false, false, false),
                        -1)
    {}

    void Write(const IntS& unused);
};

void MP_PB_SET_EXEC_LAST::Write(const IntS& unused)
{
    try {
        SitesContext site_cxt(LOADED_SITES_TYPE); // will cause LoadedSites to be enforced for the duration of this scope
        // constrain resources to MP channels in the current PatternSetup (across all domains/slices)
        UTLDigitalSetupSupport patternSetup(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
        if(!patternSetup.Valid()) return;
        utl_IPinML iPins = UTL_GetInternalPinML(patternSetup.GetPatternPins());
        iPins.SetFilter(MP_DIGITAL_DRIVER::GetHwAttrFilter());
        const Core::Resource &mpRsrcs(iPins.GetFilteredTesterBusResource());
        if (mpRsrcs.any()) {

            MP_PatSeqHwAccess seqAccess;
            Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());

            // start prime on all MP instruments
            for (Core::SegmentRsrcIter segItr(mpRsrcs); !segItr.atEnd(); ++segItr) {
                reg.setResource(segItr.getFirstResourceItem());
                seqAccess.primeCaches(reg);
            }

            // wait for prime to complete on all instruments
            // Start all instruments before waiting on any to gain some small overlap in time
            for (Core::SegmentRsrcIter segItr(mpRsrcs); !segItr.atEnd(); ++segItr) {
                reg.setResource(segItr.getFirstResourceItem());
                seqAccess.waitForPrimeDone(reg);
            }
        }
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)
}

//**********************************************************************
//      MP_PB_CACHE_FC
//**********************************************************************
class MP_PB_CACHE_FC: public UTL_PROPERTY_INT_S {
public:

    MP_PB_CACHE_FC () : UTL_PROPERTY_INT_S(
                    DIGITAL_PR_DT_PB_CACHE_FC,
                    GetUsageFlags(false, true, false, false, false, false, false),
                    -1)
    {
        _debugPrint = (getenv("DataCaptureDebug") != NULL);
    }

    void Write(const IntS& unused);

private:
};

void MP_PB_CACHE_FC::Write(const IntS& unused)
{
    MP_BSD::BURST_SECTION_DATA *bsd = MP_BSD::BURST_SECTION_DATA::GetInstance();
    if ( bsd->burstDone() && bsd->needToCacheFails() ) {
        cacheFailCycles( bsd->savedBurstId(), bsd->savedCollectMode(), bsd->savedCollectSize());
        bsd->needToCacheFails( false );
    }
}

static void cacheFailCycles(unsigned int burstId, const DigitalCollectModeS& collectMode, const IntS& collectSize )
{
    Region_Timer rt( "cacheFailCycles_MP", __FILE__, __LINE__, 0 );
    MP_MTDPatternAllocator* patAlloc = MP_MTDPatternAllocator::Instance();

    UTLBurstExecSupport burstSupport(burstId);

    try {
        int hwType = MP_DIGITAL_DRIVER::Get_MP_HWType();
        if (_debugPrint) printf("Maximum fail cycles to log = %d\n", (int) collectSize);

        // load the fail capture data into the return structure (by site)
        UTLDigitalSliceIter dsIter = burstSupport.GetDigitalSliceIter();
        Core::ResourceManager &rmgr(Core::ResourceManager::Reference());
        for (dsIter.Begin(); !dsIter.End(); ++dsIter) {

            UTL::PinML pins = burstSupport.GetPins(*dsIter);
            utl_IPinML iPins = UTL_GetInternalPinML(pins);
            iPins.SetFilter(MP_DIGITAL_DRIVER::GetHwAttrFilter());
            const LTXC::Core::Resource& mpRsrcs = iPins.GetFilteredTesterBusResource();
            if (mpRsrcs.empty()) continue; // only process slices that apply to MP pins

            UTLDigitalDlogSliceCache* dlogCache = UTLDigitalDlogCache::instance()->GetDriverCache(hwType, *dsIter);
            Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
            // Read captured fails from hardware capture memory.  Merges failing cycles across multiple boards.
            unsigned int captStartAddr = 0; // always start capture at address 0
            MP_FailCaptureData failData;
            failData.retrieveCaptureData(pins, captStartAddr, collectSize);

            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                SITE site = *siteItr;
                std::vector<unsigned int> cycleVec;
                unsigned failCount = failData.getNumCapturedCycles(site, cycleVec);
                bool sitePassed(failCount == 0);

                if (sitePassed) {
                    MP_PatSeqHwAccess seqAccess;
                    unsigned totalCycles = seqAccess.getTotalCycleCount(reg);
                    UTLDigitalDlogSiteCache* dlogSiteCache = dlogCache->GetSiteRecord(site, 0);

                    // Check to see if site executed a StopFail instruction
                    bool siteHadStopFailInstruction(false);
                    unsigned int last_iptr(0);

                    utl_IPinMLIter sitePinIter = iPins.Begin(*siteItr);
                    if ( !sitePinIter.End() ) {
                        Core::Resource rsrc(rmgr.getResourceId((*sitePinIter).GetTesterBusResourceItem().getRsrcNum()));
                        reg.setResource(rsrc);
                        last_iptr = (reg.read(LAST_IPTR) & LAST_IPTR_ADR);
                        if (seqAccess.hadStopFailInstruction(reg))
                            siteHadStopFailInstruction = true;
                    }
                    if (_debugPrint)
                        printf("Site %d: passed for slice domain ID %d, siteHadStopFailInstruction = %d, last_iptr = 0x%x\n", 
                               site, (*dsIter).GetDomainId(), siteHadStopFailInstruction, last_iptr);

                    // get passing pattern and source pattern-relative vector offset
                    unsigned int testerAddrOffset = 0;
                    int pid = patAlloc->FindPid(iPins.GetPinRec(site,0), last_iptr, testerAddrOffset);
                    if ( MP::RsrcAllocManager::GetOperationMode() == MP::Mode1066Mbit)
                        testerAddrOffset = ((testerAddrOffset / 13) * 8);
                    else
                        testerAddrOffset = ((testerAddrOffset / 21) * 8);

                    MP_PatternLV* mpPatLV = MP_PatternLVManager::Instance()->GetParallelPatternPid(pid);
                    if (mpPatLV == NULL) {
                        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "Internal error in MP cacheFailCycles(): Burst failed outside the loaded pattern range.");
                        break;
                    }

                    UTLInstrPatVarSupport instrPatVar(mpPatLV->GetPatternLVId());
                    UTLPatternSupport patSupport = instrPatVar.GetParent();
                    UTLSrcPatVarSupport srcPatVarSupport = patSupport.GetSourcePatternVar(*dsIter);
                    UTL::Pattern passPat(srcPatVarSupport.GetName().c_str());
                    int genericSourceAddress = mpPatLV->GetGenericSourceOffset(testerAddrOffset, *dsIter);
                    unsigned int sourceAddrOffset = (genericSourceAddress >= 0) ? genericSourceAddress : 0;

                    std::string srcFile("");
                    int sourceLine = 0;
                    srcPatVarSupport.GetFileAndLine(sourceAddrOffset, srcFile, sourceLine );
                    UTL::StringS sourceFile(srcFile.c_str());

                    bool is_passing(!siteHadStopFailInstruction);
                    dlogSiteCache->SetPatternInfo(is_passing, totalCycles, passPat, testerAddrOffset, sourceFile, sourceLine,8); // must post the passing datalog record

                    if (_debugPrint) {
                        printf("Site %d: passed, Total Cycles = %d\n", site, totalCycles);
                    }
                    continue;
                }
                if (_debugPrint) printf("Site %d: failed for slice domain ID %d, Fail Count = %d\n", site, (*dsIter).GetDomainId(), failCount);
                if (failCount > collectSize)
                    failCount = collectSize;

                unsigned int nPins = iPins.GetNumPins();
                std::vector<Core::Resource> userResources(nPins);
                int pinIdx = 0;
                for (utl_IPinMLIter piter = iPins.Begin(site); !piter.End(); piter++, pinIdx++)          // capture the user pin signalIds for use later
                    userResources[pinIdx] = Core::Resource((*piter).GetTesterBusResourceItem());

                for (unsigned cycIdx = 0; cycIdx < failCount; cycIdx++) {
                    unsigned failTesterAddr;
                    unsigned failCycle(cycleVec[cycIdx]);
                    Core::Resource failingRsrcs;
                    if (failData.getNextFailCycleData(failCycle, failTesterAddr, failingRsrcs) == false) {
                        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "Internal error in MP cacheFailCycles(): Attempt to access beyond end of capture data.");
                        break;
                    }
                    UTLDigitalDlogSiteCache* dlogSiteCache = dlogCache->GetSiteRecord(site, cycIdx);

                    UTLPatternSupport failPatSupport;
                    UTLSrcPatVarSupport srcPatVarSupport;
                    MP_PatternLV* mpPatLV = NULL;
                    int patLVId;
                    unsigned int failSourceAddrOffset = 0;
                    double failTime = 0.0;
                    int scanBit = -1;
                    int scanRegister = 0;
                    //bool isScan = false;

                    // get failing pattern and source pattern-relative vector offset
                    unsigned int failTesterAddrOffset = 0;
                    int pid = patAlloc->FindPid(iPins.GetPinRec(site,0),(unsigned int) failTesterAddr, failTesterAddrOffset);
                    if ( MP::RsrcAllocManager::GetOperationMode() == MP::Mode1066Mbit)
                        failTesterAddrOffset = ((failTesterAddrOffset / 13) * 8) + ((failCycle - 1) % 8);       // 13 = 52/4
                    else
                        failTesterAddrOffset = ((failTesterAddrOffset / 21) * 8) + ((failCycle - 1) % 8);       // 21 = 84/4
                    mpPatLV = MP_PatternLVManager::Instance()->GetParallelPatternPid(pid);
                    if (mpPatLV == NULL) {
                        mpPatLV = MP_PatternLVManager::Instance()->GetScanPatternPid(pid);
                        //isScan = true;
                    }
                    if (mpPatLV == NULL) {
                        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "Internal error in MP cacheFailCycles(): Burst failed outside the loaded pattern range.");
                        break;
                    }

                    UTLInstrPatVarSupport instrPatVar(mpPatLV->GetPatternLVId());
                    failPatSupport = instrPatVar.GetParent();
                    srcPatVarSupport = failPatSupport.GetSourcePatternVar(*dsIter);
                    int genericSourceAddress = mpPatLV->GetGenericSourceOffset(failTesterAddrOffset, *dsIter);
                    failSourceAddrOffset = (genericSourceAddress >= 0) ? genericSourceAddress : 0;
                    // Check if scan pattern
                    if (srcPatVarSupport.GetPatternSize(UTL_ScanBlk) > 0) {
                       // If scan pattern then go get information for this fail.  We already know the
                       // ScanVec - it is genericSourceAddress.
                       burstSupport.GetScanInfo(*dsIter, failCycle, scanBit, scanRegister);
                       /*
                       if (! isScan ) {
                           UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "Internal error in MP cacheFailCycles(): Burst failed in scan pattern but loader shows failure in parallel pattern");
                           break;
                       }
                       */
                    }

                    std::string srcFile("");
                    int sourceLine = 0;
                    srcPatVarSupport.GetFileAndLine(failSourceAddrOffset, srcFile, sourceLine );

                    UTL::Pattern failPat(srcPatVarSupport.GetName().c_str());
                    if (cycIdx == 0) {
                        // cache the first failing cycle count, overwriting the total cycles cached by WaitForBurstDone()
                        burstSupport.SetLastBurstCycleCount(site, failCycle);
                        if (_debugPrint) printf("Site %d: failed, First Failing Cycle = %d\n", site, failCycle);
                    }

                    // store fail info in the per-site datalog cache
                    StringS sourceFile(srcFile.c_str());
                    dlogSiteCache->SetPatternInfo(false, failCycle, failPat, failTesterAddrOffset, sourceFile, (unsigned int)sourceLine, 8);
                    if (scanBit > 0) dlogSiteCache->SetScanInfo(scanRegister, scanBit);

                    // if requested, store per-pin pass/fail info in the per-site datalog cache
                    if (collectMode == DIGITAL_COLLECT_PIN_FAILS || collectMode == DIGITAL_COLLECT_ALL_PINS) {

                        unsigned int nFails = failingRsrcs.getNumResourceItems();

                        if (_debugPrint)
                            printf("  Cycle %d, Addr 0x%x, Logged %d failed Pins:", failCycle, failSourceAddrOffset, nFails);

                        int prntIdx = 0;
                        int pinIdx = 0;
                        for (utl_IPinMLIter piter = iPins.Begin(site); !piter.End(); piter++, pinIdx++) { // walk user pins
                            bool pinStatus = true;
                            for (Core::RsrcItemIter itemItr(failingRsrcs); !itemItr.atEnd(); ++itemItr) {
                                if (userResources[pinIdx] == *itemItr) {
                                    pinStatus = false;
                                    break;
                                }
                            }
                            char dlogChar = (pinStatus == false) ? 'F' : '.';

                            if (collectMode == DIGITAL_COLLECT_PIN_FAILS && pinStatus == false) {
                                dlogSiteCache->SetPinFail((*piter).GetPgid(), dlogChar);
                                if (_debugPrint) {
                                    StringS signalName = pins[pinIdx].GetName();
                                    printf(((prntIdx++ % 16) == 0 ? "\n    %s(%c)" : ", %s(%c)"),
                                        (const char *) signalName, dlogChar);
                                }
                            }
                            else if (collectMode == DIGITAL_COLLECT_ALL_PINS) {
                                dlogSiteCache->SetPinStatus((*piter).GetPgid(), pinStatus, dlogChar);
                                if (_debugPrint) {
                                    StringS signalName = pins[pinIdx].GetName();
                                    printf(((prntIdx++ % 16) == 0 ? "\n    %s(%c)" : ", %s(%c)"),
                                        (const char *) signalName, dlogChar);
                                }
                            }
                        }
                        if (_debugPrint) printf("\n");
                    }
                } // for (unsigned cycIdx = 0; .....
            } // for (SiteIter siteItr = ActiveSites.Begin() ....
        } // for (dsIter.Begin(); .....
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
}

// ***************************************************************************** 
// MP_PB_KAP_RES Property
// ***************************************************************************** 

class MP_PB_KAP_RES : public UTL_PROPERTY_STRUCT
{
public:
    MP_PB_KAP_RES () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_PB_KAP_RES,
                        GetUsageFlags(true, false, false, true, false, false, false))
    {}
    
    void Read(UTL_GENERIC_STRUCT& value);
};

void MP_PB_KAP_RES::Read(UTL_GENERIC_STRUCT& value)
{
    try {
        // constrain resources to MP channels in the current PatternSetup (across all domains/slices)
        UTLDigitalSetupSupport patternSetup(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
        if(!patternSetup.Valid()) return;
        utl_IPinML iPins = UTL_GetInternalPinML(patternSetup.GetPatternPins());
        iPins.SetFilter(MP_DIGITAL_DRIVER::GetHwAttrFilter());
        const Core::Resource &mpRsrcs(iPins.GetFilteredTesterBusResource());

        // Note: The following needs to happen only if one or more pins falls on MP
        //       If there no pins for MP type driver, it should NOT submit any result.
        if (mpRsrcs.any()) {
            UTL_RD_KAP_RESULT_STRUCT& st = (UTL_RD_KAP_RESULT_STRUCT &)value;
            UTL_DT_RD_KAP_RESULT_STRUCT& dt_result = st.GetResultStruct(get_type_mp_digital_driver_instance());

            dt_result.Result = false;
            MP_PatSeqHwAccess seqAccess;
            bool first = true;
            Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
            for (Core::SegmentRsrcIter segItr(mpRsrcs); !segItr.atEnd(); ++segItr) {
                reg.setResource(segItr.getFirstResourceItem());
                bool seqInKeepAlive = seqAccess.isSeqInKeepAlive(reg);
                if (first) {
                    dt_result.Result = seqInKeepAlive;
                }
                else {
                    if (dt_result.Result != seqInKeepAlive) {
                        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL,
                             "MP: Can't start/resume a burst because some instruments are in the Keep-Alive state, while others are not.");
                        dt_result.Result = false;
                        break;
                    }
                }
                first = false;
            }
        }
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
}

// ***************************************************************************** 
// MP_PB_PAT_RES Property
// ***************************************************************************** 

class MP_PB_PAT_RES : public UTL_PROPERTY_STRUCT
{
public:
    MP_PB_PAT_RES () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_PB_PAT_RES,
                        GetUsageFlags(true, false, false, true, false, false, false))
    {}
    
    void Read(UTL_GENERIC_STRUCT& value);
};

void MP_PB_PAT_RES::Read(UTL_GENERIC_STRUCT& value)
{
    try {
        // constrain resources to MP channels in the current PatternSetup (across all domains/slices)
        UTLDigitalSetupSupport patternSetup(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
        if(!patternSetup.Valid()) return;
        utl_IPinML iPins = UTL_GetInternalPinML(patternSetup.GetPatternPins());
        iPins.SetFilter(MP_DIGITAL_DRIVER::GetHwAttrFilter());
        const Core::Resource &mpRsrcs(iPins.GetFilteredTesterBusResource());

        // Note: The following needs to happen only if one or more pins falls on MP
        //       If there no pins for MP type driver, it should NOT submit any result.
        if (mpRsrcs.any()) {
            UTL_RD_PAT_RESULT_STRUCT& st = (UTL_RD_PAT_RESULT_STRUCT &)value;
            UTL_DT_RD_PAT_RESULT_STRUCT& dt_result = st.GetResultStruct(get_type_mp_digital_driver_instance());

            dt_result.Result = TM_NOTEST;
            MP_BSD::BURST_SECTION_DATA *bsd = MP_BSD::BURST_SECTION_DATA::GetInstance();
            if (bsd->burstDone()) {
                if (bsd->timeoutOccurred())
                    dt_result.Result = TM_TIMEOUT;
                else if (!bsd->burstStarted())
                    dt_result.Result = TM_FAIL;
                else if (bsd->resultValid()) {
 
                    dt_result.Result = TM_PASS;  // start with all sites passing, then mark some fail
 
                        // read fail flags per segment and build a set of failing resources
                        MP_PatSeqHwAccess seqAccess;
                        Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
                        Core::ResourceManager &rmgr(Core::ResourceManager::Reference());
                        Cosmos::BitMask failRsrcs;
                        for (Core::SegmentRsrcIter segItr(mpRsrcs); !segItr.atEnd(); ++segItr) {
                            for (int i = 0; i < 3; i++) {        // read 3 fail flag words per segment
                                int rsrcOffset = segItr.getCurrIterMask().first() + (i * 32);
                                reg.setResource(rmgr.getResourceId(rsrcOffset));
                                unsigned int failFlags = seqAccess.getPinFailFlags(reg);

                                if (_debugPrint) {
                                    std::cout << "MP_PB_PAT_RES::Read i " << i 
                                              << ", rsrcOffset 0x" << std::hex << rsrcOffset 
                                              << ", failFlags 0x"  << std::hex << failFlags
                                              << std::dec << std::endl;
                                }

                                failRsrcs.insert(rsrcOffset, failFlags);
                            }
                        }
                        // read single pass match fail per segment and add to the failing resources
                        for (Core::SegmentRsrcIter segItr(mpRsrcs); !segItr.atEnd(); ++segItr) {
                            reg.setResource(segItr.getFirstResourceItem());
                            if (seqAccess.hadSinglePassMatchFail(reg)) {
                                failRsrcs += segItr.getCurrIterMask();
                            }
                        }
 
                        // walk sites and set per-site result based on failing resources
                        for (Core::SiteRsrcIter siteItr(mpRsrcs); !siteItr.atEnd(); ++siteItr) {
                            SITE site = (UTL::SITE) (siteItr.getSiteId());
                            if (failRsrcs.hasIntersect(siteItr.getCurrIterMask())) {
                                if (site == NO_SITES) continue; // Skip the bad site
                                dt_result.Result[site] = TM_FAIL;
                            }

                            if (_debugPrint) {
                                std::cout << "MP_PB_PAT_RES::Read site " << site
                                          << ", failRsrcs " << failRsrcs
                                          << ", siteItr.getCurrIterMask() " << siteItr.getCurrIterMask()
                                          << ", dt_result.Result[site] " << dt_result.Result[site]
                                          << std::endl;
                            }
                        }
 
                        // Walk sites again and set per-site result to fail if site executed a StopFail instruction.
                        // When hardware-multisite is implemented, not all sites may execute the StopFail, so the
                        // per-site results may be different.  Support that possibility now.
                        for (Core::SiteRsrcIter siteItr(mpRsrcs); !siteItr.atEnd(); ++siteItr) {
                            // read the first resource for each site and assume any other site segments have same status
                            reg.setResource(siteItr.getFirstResourceItem());
                            if (seqAccess.hadStopFailInstruction(reg)) {
                                 SITE site = (UTL::SITE) (siteItr.getSiteId());
                                 if (site == NO_SITES) continue; // Skip the bad site
                                 dt_result.Result[site] = TM_FAIL;
                        }
                    }
                }
            }
        }
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
}

// ***************************************************************************** 
// MP_PB_PAT_STAT Property
// ***************************************************************************** 

class MP_PB_PAT_STAT : public UTL_PROPERTY_STRUCT
{
public:
    MP_PB_PAT_STAT () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_PB_PAT_STAT,
                        GetUsageFlags(true, false, false, true, false, false, false))
    {}

    void Read(UTL_GENERIC_STRUCT& value);
};

// ReadPatternStatus(SimulatedValue)
void MP_PB_PAT_STAT::Read(UTL_GENERIC_STRUCT& value)
{
    Region_Timer rt( "MP_PB_PAT_STAT::Read()", __FILE__, __LINE__, 0 );
    UTL_RD_PAT_STATUS_STRUCT& st = (UTL_RD_PAT_STATUS_STRUCT &)value;
    UTLDigitalSetupSupport patternSetup(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
    UTLDigitalSliceIter slice_iter(patternSetup);
    UTL_DT_RD_PAT_STATUS_STRUCT& dt_status = st.GetResultStruct(MP_DIGITAL_DRIVER::GetDriver());
    dt_status.Status.Resize(slice_iter.GetNumSlices(), UTL_VOID);
    for (slice_iter.Begin(MP_DIGITAL_DRIVER::GetHwAttrFilter()); !slice_iter.End(); ++slice_iter) {
        const UTL::PinML burstPins = patternSetup.GetPins(*slice_iter);
        if (burstPins.ValidGroup() == false)
            continue;
        int slice_index = (*slice_iter).GetSliceIndex();
        utl_IPinML iBurstPins = UTL_GetInternalPinML(burstPins);
        iBurstPins.SetFilter(MP_DIGITAL_DRIVER::GetHwAttrFilter());
        utl_IPinMLIter iBurstPinIter = iBurstPins.Begin(NO_SITES);
        // The following needs to happen only if one or more pins fails on MP
        // If there no pins for MP type driver, it should NOT submit any status.
        if (!iBurstPinIter.End()) {
            dt_status.Status[slice_index] = DIGITAL_PATTERN_IDLE;

            try {
                Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
                MP_PatSeqHwAccess seqAccess;
                bool anySiteRunning = false;
                std::map<unsigned int, bool>segmentIsSiteRunning;
                std::map<unsigned int, bool>segmentIsInKeepAlive;
                std::set<unsigned int> existedSegment;
                // only need to check the status of the first pin of the site
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    bool siteInKeepAlive = false;
                    bool siteRunning = false;
                    utl_IPinMLIter piter = iBurstPins.Begin(*siteItr);
                    Core::Resource siteRsrcs = (*piter).GetTesterBusResourceItem();
                    unsigned int segmentId = siteRsrcs.getRegisterBus().getUid();
                    set< unsigned int >::iterator it = existedSegment.find(segmentId);
                    if (it == existedSegment.end()) {
                        existedSegment.insert(segmentId);
                        Core::SegmentRsrcIter segItr(siteRsrcs);
                        reg.setResource(segItr.getFirstResourceItem());
                        siteRunning = seqAccess.isSeqRunningOrInKeepAlive(reg, &siteInKeepAlive);
                        segmentIsSiteRunning[segmentId] = siteRunning;
                        segmentIsInKeepAlive[segmentId] = siteInKeepAlive;
                        anySiteRunning |= siteRunning;
                    }
                    if (segmentIsSiteRunning[segmentId]) {
                        dt_status.Status[slice_index][*siteItr] = DIGITAL_PATTERN_RUNNING;
                    } else {
                        if (segmentIsInKeepAlive[segmentId]) 
                            dt_status.Status[slice_index][*siteItr] = DIGITAL_PATTERN_KAP;
                    }
                }
                MP_BSD::BURST_SECTION_DATA::GetInstance()->burstDone( !anySiteRunning );
            }
            UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
        }
    }
}

// ***************************************************************************** 
// MP_PB_PAT_PIN_FAILS Property
// ***************************************************************************** 

class MP_PB_PAT_PIN_FAILS : public UTL_PROPERTY_STRUCT
{
public:
    MP_PB_PAT_PIN_FAILS () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_PB_PAT_PIN_FAILS,
                        GetUsageFlags(false, true, false, true, false, false, false))
    {}

    void Write(const UTL_GENERIC_STRUCT & value);
};

// ReadPatternPinFailCounts(Pins, SimulatedValue)
void MP_PB_PAT_PIN_FAILS::Write(const UTL_GENERIC_STRUCT & value)
{
    UTL_PinFailCountStruct* pValue((UTL_PinFailCountStruct*) &value);

    try {
        MP_BSD::BURST_SECTION_DATA *bsd = MP_BSD::BURST_SECTION_DATA::GetInstance();
        if (bsd->burstDone()) {

            // constrain pins to MP pins
            utl_IPinML iPins = UTL_GetInternalPinML(pValue->Pins);
            iPins.SetFilter(MP_DIGITAL_DRIVER::GetHwAttrFilter());

            // get fail counts per-site, per-pin
            MP_PatSeqHwAccess seqAccess;
            Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                int pinIdx = 0;
                for (utl_IPinMLIter piter = iPins.Begin(*siteItr); !piter.End(); piter++, pinIdx++) {
                    reg.setResource((*piter).GetTesterBusResourceItem());
                    pValue->Result[*siteItr][pinIdx] = seqAccess.getPinFailCount(reg);
                }
            }
        }
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)
}

// ***************************************************************************** 
// MP_BURST_TASK (DIGITAL_PR_DT_BURST_TASK) Property
// PatternBurst Task property; multiple tasks can be performed using this property.
//                             The task performed is controlled by the property
//                             struct 'Task' enumerated value.

class MP_BURST_TASK : public UTL_PROPERTY_STRUCT
{
public:
    MP_BURST_TASK() :
        UTL_PROPERTY_STRUCT(DIGITAL_PR_DT_BURST_TASK, GetUsageFlags(false, true, false, true, false, true, false))
    {
    }       
    void Write(const UTL_GENERIC_STRUCT& value);
};

void MP_BURST_TASK::Write(const UTL_GENERIC_STRUCT& value)
{
    UTL_PAT_BURST_STRUCT& st = (UTL_PAT_BURST_STRUCT&) value;
    MP_PatternExec& patExec = MP_PatternExecMgr::getInstance()->getPatternExec(st.BurstId);

    UTLBurstExecSupport peAccess(st.BurstId);
    PinML burstPins = peAccess.GetPins();
    utl_IPinML burstIpins = UTL_GetInternalPinML(burstPins);
    burstIpins.SetFilter(MP_DIGITAL_DRIVER::GetHwAttrFilter());
    const Core::Resource &mpRsrcs(burstIpins.GetFilteredTesterBusResource());
    if (mpRsrcs.empty() == true)  return;  // no pins for MP

    // Scope the call to use LoadedSites
    {
        SitesContext site_cxt(LOADED_SITES_TYPE); // will cause LoadedSites to be enforced for the duration of this scope
        MP_BSD::BURST_SECTION_DATA *bsd = MP_BSD::BURST_SECTION_DATA::GetInstance();
        switch (st.Task) {
        case UTL_PAT_BURST_EVALUATE:
            st.Result &= patExec.Evaluate();
            break;
        case UTL_PAT_BURST_ALLOCATE:
            st.Result &= patExec.Allocate();
            break;
        case UTL_PAT_BURST_EXECPREP:
            st.Result &= patExec.ExecPrep();
            break;
        case UTL_PAT_BURST_EXECUTE:
            if (BurstIsRunning()) {
                UTLBurstExecSupport ActBurstSupport(UTLBurstExecSupport::GetActiveBurstId());
                UTL::StringS burstName(ActBurstSupport.GetName());
                const char* typeName(UTL_RESOURCE_MANAGER::instance() -> GetHardwareTypeFamilyName (MP_DIGITAL_DRIVER::Get_MP_HWType()));
                std::stringstream errMsg;
                errMsg << "For digital type \"" << typeName << "\" a new pattern burst can only be started from an idle or keep alive state. "
                       << "Detected pattern sub-system in busy state. "
                       << "Pattern burst \"" << burstName << "\" will not be started.";
                UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str(),  NO_SITES, UTL_VOID, __FILE__, __LINE__);
                st.Result &= false;
                return;
            }
            bsd->burstStarted(false);
            st.Result &= patExec.Execute();
            break;
        case UTL_PAT_BURST_DEBUG:
            patExec.debugDump(st.File, st.Indent);
            break;
        default: break;
        }
    }
    // Scope the call to use ActiveSites
    switch (st.Task) {
    case UTL_PAT_BURST_EXECUTE:
        // Sync to active sites:
        //   For newly disable sites, mask   strobes and place  the driver in hold state
        //   For newly active  sites, enable strobes and remove the hold from the driver
        MP::WFCompilerManager::Instance()->SyncToActiveSites();
        break;
    default: break;
    }
}

// ***************************************************************************** 
// ***************************************************************************** 

void MP_DIGITAL_DRIVER::InitializeBurst()
{
    pMan = GetPropertyManager();

    RegisterProperty (new MP_PB_WAIT_DONE ());
    RegisterProperty (new MP_PB_SET_JSRI ());
    RegisterProperty (new MP_PB_ABORT ());
    RegisterProperty (new MP_PB_STARTED ());
    RegisterProperty (new MP_PB_SET_EXEC_LAST ());
    RegisterProperty (new MP_PB_CACHE_FC ());
    RegisterProperty (new MP_PB_KAP_RES ());
    RegisterProperty (new MP_PB_PAT_RES ());
    RegisterProperty (new MP_PB_PAT_STAT ());
    RegisterProperty (new MP_PB_PAT_PIN_FAILS ());
    RegisterProperty (new MP_BURST_TASK ());
}


MP_BSD::BURST_SECTION_DATA *MP_BSD::BURST_SECTION_DATA::GetInstance( void )
{
    // This is thread safe.
    static MP_BSD::BURST_SECTION_DATA *_instance = new MP_BSD::BURST_SECTION_DATA();

    int sectionNum = UTLRuntimeSupport::GetActiveSection();
    if ( sectionNum < 0 ) {
       sectionNum = 0;
    }
    if ( sectionNum > _instance->_maxSectionNum ) {
        _instance->_burstStarted.resize(sectionNum + 1, false);
        _instance->_burstDone.resize(sectionNum + 1, false);
        _instance->_timeoutOccurred.resize(sectionNum + 1, false);
        _instance->_resultValid.resize(sectionNum + 1, false);
        _instance->_needToCacheFails.resize( sectionNum + 1, false);
        _instance->_savedBurstId.resize(sectionNum + 1);
        _instance->_burstSupport.resize(sectionNum + 1);
        _instance->_savedCollectMode.resize(sectionNum + 1);
        _instance->_savedCollectSize.resize(sectionNum + 1);
        _instance->_savedSetup.resize(sectionNum + 1);
        _instance->_savedBurst.resize(sectionNum + 1);
        _instance->_maxSectionNum = sectionNum;
    }
    _instance->_sectionNum = sectionNum;
    return _instance;
}

