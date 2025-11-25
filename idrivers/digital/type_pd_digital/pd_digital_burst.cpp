// ************************************+**************************************** 
// pd_digital_burst.cpp
// This is the physical driver for the burst syntax of the PD3x digital type. 
// ***************************************************************************** 

//#define TPA 1   // required to pick up definition of evReg
#include <dev/UTLDigitalSupport.h>
#include "UTL_CosmosExceptions.h"

#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"
#include "pd_digital.h"
#include "PD_burst_section_data.h"
#include "PD_BurstLoader.h"
#include "PD_PatternExec.h"
#include "PD3xGlobals.h"

#include "testerbus/resource/SiteHelper.h"
#include "testerbus/resource/SiteRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include <Profiler/Region_Timer.hxx>


static UTL_PROPERTY_MANAGER *pMan = NULL;
extern "C" UTL_DRIVER *get_type_pd_digital_driver_instance();  // defined in type_pd_digital.cpp
void cacheFailCycles(unsigned int burstId, const DigitalCollectModeS& collectMode, const IntS& collectSize);

static bool _debugPrint = false;
using namespace LTXC;
using namespace PHX_PD3x;
//using namespace PHX_PD3x::SEG1::STG;
typedef std::vector<Core::HwStatus::ItemPtr> HwStatusItems;

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

static bool PD_BurstIsRunning(PD_PatternExec &patExec)
{
    bool status = false;
    UTLDigitalSetupSupport patternSetup(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
    if(!patternSetup.Valid()) return status;
    utl_IPinML iPins = UTL_GetInternalPinML(patternSetup.GetPatternPins());
    iPins.SetFilter(PD_DIGITAL_DRIVER::GetPDHWAttrFilter());
    const Core::Resource &pdRsrcs(iPins.GetFilteredTesterBusResource());
    if (pdRsrcs.empty()) return status;
    PD_PatSeqHwAccess seqAccess;
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    for (Core::SegmentRsrcIter segItr(pdRsrcs); !segItr.atEnd() && !status; ++segItr) {
        Core::HWContext::ResourcePusher pushit(hwc, *segItr);
        if (seqAccess.isSeqRunning(hwc)) {
            status = true;
        }
    }
    if (status) {  // burst is running
        const char *pdHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_PD3x));
        std::stringstream errMsg;
        errMsg << "For digital type \"" << pdHWType << "\" new pattern burst can only be started from an idle or keep alive state. " 
               << "Detected pattern sub-system in busy state. "
               << "Pattern burst \"" << (const char *)(patExec.GetBurstExecSupport().GetFullName()) << "\" will not be started.";
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str(),  NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    return status;
}

// This call is applied to all ActiveSites 
static void PD_WaitForBurstDone(const LTXC::Cosmos::CpuTickTime &globalStartTime, bool& burstDone)
{
    PD_TesterBusTracer TraceScope(PD_TesterBusTracer::PB_Execute);
    const int cpuFlag = 4;
    try {
        Region_Timer rt( "PD_WaitForBurstDone", __FILE__, __LINE__, 0 );        
        // constrain resources to PD channels in the current PatternSetup (across all domains/slices)
        PD::BURST_SECTION_DATA *bsd = PD::BURST_SECTION_DATA::GetInstance();
        UTLDigitalSetupSupport patternSetup(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
        if(!patternSetup.Valid()) return;
        utl_IPinML iPins = UTL_GetInternalPinML(patternSetup.GetPatternPins());
        iPins.SetFilter(PD_DIGITAL_DRIVER::GetPDHWAttrFilter());
        const Core::Resource &pdRsrcs(iPins.GetFilteredTesterBusResource());
        if (pdRsrcs.empty())
            return;
        UTLBurstExecSupport peAccess(UTLBurstExecSupport::GetActiveBurstId());
        bool hasHardwareMultisite = peAccess.HasHardwareMultisite();

        FloatS timeoutLimit;
        pMan->GetProperty(DIGITAL_PR_TIMEOUT, timeoutLimit);

        PD_PatSeqHwAccess seqAccess;
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::HWContext::ResourcePusher pushit(hwc, pdRsrcs); // Set the default resource context as all pins of PatternBurst

        // This algorithm stays in the loop until the hardware has actually stopped running,
        // even when it has been stopped manually from a timeout.  Also, if the burst has
        // stopped before this function is called, a timeout will not be declared, even if
        // the elapsed time would justify it.
        bool burstRunning = false;
        double globalElapsedTime;
        Core::ResourceManager &rsrcMgr(Core::ResourceManager::Reference());
        
        do {
           burstRunning = false;

           for (Core::SegmentRsrcIter segItr(pdRsrcs); !segItr.atEnd(); ++segItr) {
               const Cosmos::BitMask &segMask(segItr.getCurrIterMask());
               Core::HWContext::ResourcePusher pushit(hwc, *segItr);
               burstRunning = seqAccess.isSeqRunning(hwc);
               if (burstRunning)
                   break;
            }
            if (burstRunning) {
                globalElapsedTime = LTXC::Cosmos::CpuTickTime().time(globalStartTime);
                // if timeout occur
                if ( globalElapsedTime >= timeoutLimit ) {
                    if (hasHardwareMultisite) {
                        LTXC::Core::SiteHelper siteHelper;
                        // find down which site is still running
                        for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                            Cosmos::BitMask actSite;
                            actSite += *s1;
                            siteHelper.changeSites(actSite);
                            Core::HWContext::ResourcePusher pushit(hwc, pdRsrcs);
                            if (seqAccess.isSeqRunning(hwc))
                                bsd->timeoutOccurred(true); // set only for current actSite 
                        }
                    } else {
                        bsd->timeoutOccurred(true);
                    }
                    // Change the site context to loaded site to stop sequences on all sites
                    {
                        LTXC::Core::SiteHelper siteHelper;
                        siteHelper.changeSites(LTXC::Core::ResourceManager::Reference().getLoadedSites());
                        HwStatusItems patRunens;                    
                        for (Core::SegmentRsrcIter segItr(pdRsrcs); !segItr.atEnd(); ++segItr) {
                            Core::HWContext::ResourcePusher pushit(hwc, *segItr);
                            seqAccess.stopSequencer(hwc, patRunens);
                        }
                        seqAccess.waitForSequencerStop(hwc, patRunens); // Uses the default all pins of PatternBurst resoures
                        patRunens.clear();
                    }
                    seqAccess.checkStatus(hwc, "PD_WaitForBurstDone", (const char *)(peAccess.GetFullName()));
                }
                // if not timeout, check if burst in cpu mode
                else {

                    // If the burst is still running on any board, but no timeout has occurred, and
                    // at least one board is in a continuous loop based on the CPU flag, then return
                    // immediately, leaving the burst running.
                    for (Core::SegmentRsrcIter segItr(pdRsrcs); !segItr.atEnd(); ++segItr) {
                        Core::HWContext::ResourcePusher pushit(hwc, *segItr);
                        if (seqAccess.getSeqFlag(hwc, cpuFlag) == true) {
                            burstDone = false;
                            return;
                        }
                    }
                }
                UTL_DRIVER::CheckForReset();
            }
        } while (burstRunning);
        bsd->burstDone( true );

        // Check for error status in hardware and report to user
        if (bsd->timeoutOccurred().AllEqual(false)) {
            seqAccess.checkStatus(hwc, "PD_WaitForBurstDone", (const char *)(peAccess.GetFullName())); // Uses the default all pins of PatternBurst resoures
        }

        // if we get here, the burst has truly stopped, so cache the number of cycles executed
        unsigned int totalCycles = 0;
        bool doneGet = false;
        //std::cout << "TotalCycles = " << totalCycles << std::endl;
        LTXC::Core::SiteHelper siteHelper;
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            if (hasHardwareMultisite) {
                Cosmos::BitMask actSite;
                actSite += *siteItr;
                siteHelper.changeSites(actSite);
                Core::HWContext::ResourcePusher pushit(hwc, pdRsrcs);
                totalCycles = seqAccess.getTotalCycleCount(hwc);
            } else if (!doneGet) {  // for non HWMS, just read dirst segment
                Core::SegmentRsrcIter segItr(pdRsrcs);
                Core::HWContext::ResourcePusher pushit1stSegmentOnly(hwc, *segItr);
                totalCycles = seqAccess.getTotalCycleCount(hwc); 
                doneGet = true;
            }
            peAccess.SetLastBurstCycleCount(*siteItr, totalCycles);
        }
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)
}



// ***************************************************************************** 
// ***************************************************************************** 

// ***************************************************************************** 
// PD_PB_WAIT_DONE Property
// ***************************************************************************** 
class PD_PB_WAIT_DONE : public UTL_PROPERTY_STRUCT
{
public:
    PD_PB_WAIT_DONE () : UTL_PROPERTY_STRUCT(DIGITAL_PR_DT_PB_WAIT_DONE, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE))
    {}

    void Write(const UTL_GENERIC_STRUCT & value);
};

void PD_PB_WAIT_DONE::Write(const UTL_GENERIC_STRUCT& value)
{
    try {
        PD_TesterBusTracer TraceScope(PD_TesterBusTracer::PB_Execute);
        // constrain resources to PD channels in the current PatternSetup (across all domains/slices)
        UTLDigitalSetupSupport patternSetup(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
        if(!patternSetup.Valid()) return;
        utl_IPinML iPins = UTL_GetInternalPinML(patternSetup.GetPatternPins());
        iPins.SetFilter(PD_DIGITAL_DRIVER::GetPDHWAttrFilter());
        const Core::Resource &pdRsrcs(iPins.GetFilteredTesterBusResource());

        if (pdRsrcs.any()) {
            UTL_WAIT_FOR_BURST_DONE_STRUCT& st = (UTL_WAIT_FOR_BURST_DONE_STRUCT&) value;
            const LTXC::Cosmos::CpuTickTime &startTime = st.GetStartTime();
            bool burstDone = true;
            PD_WaitForBurstDone(startTime, burstDone);
            UTL_BOOL_RESULTS_STRUCT& dt_res = st.GetResultStruct(PD_DIGITAL_DRIVER::GetDriver());
            dt_res.SetResult(burstDone);
        }
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
}

// *****************************************************************************
// PD_PB_SET_JSRI Property
// *****************************************************************************
class PD_PB_SET_JSRI : public UTL_PROPERTY_INT_M
{
public:
    PD_PB_SET_JSRI() : UTL_PROPERTY_INT_M(DIGITAL_PR_DT_PB_SET_JSRI, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE), -1)
    {}

    void Write(const IntM& value);
//    bool Validate(const UTL_GENERIC_STRUCT & value) const;
};

void PD_PB_SET_JSRI::Write(const IntM& /* value */)
{
    PD_TesterBusTracer TraceScope(PD_TesterBusTracer::PB_Execute);
    Region_Timer rt("PD_PB_SET_JSRI::Write()", __FILE__, __LINE__, 0);

    // constrain resources to PD channels in the current PatternSetup (across all domains/slices)
    UTLDigitalSetupSupport patternSetup(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
    if(!patternSetup.Valid()) return;
    utl_IPinML iPins = UTL_GetInternalPinML(patternSetup.GetPatternPins());
    iPins.SetFilter(PD_DIGITAL_DRIVER::GetPDHWAttrFilter());
    const Core::Resource &pdRsrcs(iPins.GetFilteredTesterBusResource());
    if (pdRsrcs.any()) {
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        // Check if burst is running
        PD_PatSeqHwAccess seqAccess;
        bool burstRunning = false;
        for (Core::SegmentRsrcIter segItr(pdRsrcs); !segItr.atEnd(); ++segItr) {
            Core::HWContext::ResourcePusher pushit(hwc, *segItr);
            burstRunning = seqAccess.isSeqRunning(hwc);
            if (burstRunning)
                break;
        }
        if (burstRunning) {
            PD_PatternExecMgr::getInstance()->getPatternExec(UTLBurstExecSupport::GetActiveBurstId()).SetJSRI();
        }
    }
}


// *****************************************************************************
// PD_PB_ABORT Property
// *****************************************************************************
class PD_PB_ABORT : public UTL_PROPERTY_INT_S
{
public:
    PD_PB_ABORT() : UTL_PROPERTY_INT_S(DIGITAL_PR_DT_PB_ABORT, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE), -1)
    {}

    void Write(const IntS& unused);
};

static void PD_DoAbort(Core::HWContext &hwc, UTLBurstExecSupport &peAccess)
{
    // stop any PD board pattern sequencer that is running
    PD_PatSeqHwAccess seqAccess;
    HwStatusItems patRunens;
    seqAccess.stopSequencer(hwc, patRunens);
    seqAccess.waitForSequencerStop(hwc, patRunens);
    patRunens.clear();
    seqAccess.checkStatus(hwc, "PD_DoAbort", (const char *)(peAccess.GetFullName()));
}

void PD_PB_ABORT::Write(const IntS& unused)
{
    try {
        PD_TesterBusTracer TraceScope(PD_TesterBusTracer::PB_Execute);
        // constrain resources to PD channels in the current PatternSetup (across all domains/slices)
        UTLDigitalSetupSupport patternSetup(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
        if(!patternSetup.Valid()) return;
        utl_IPinML iPins = UTL_GetInternalPinML(patternSetup.GetPatternPins());
        iPins.SetFilter(PD_DIGITAL_DRIVER::GetPDHWAttrFilter());
        const Core::Resource &pdRsrcs(iPins.GetFilteredTesterBusResource());
        if (pdRsrcs.empty())
            return;
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::HWContext::ResourcePusher pushit(hwc, pdRsrcs);

        UTLBurstExecSupport peAccess(UTLBurstExecSupport::GetActiveBurstId());
        bool hasHardwareMultisite = peAccess.HasHardwareMultisite();
        // stop any PD board pattern sequencer that is running
        if (hasHardwareMultisite)
            PD_DoAbort(hwc, peAccess);  // Abort pattern only for the current ActiveSites
        else {
            // Abort pattern only for all the LoadedSites
            LTXC::Core::SiteHelper siteHelper;
            siteHelper.changeSites(LTXC::Core::ResourceManager::Reference().getLoadedSites());
            PD_DoAbort(hwc, peAccess);
        }
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)
}


// *****************************************************************************
// PD_PB_SET_EXEC_LAST Property
// *****************************************************************************
static void PD_DoStart(Core::HWContext &hwc)
{
    PD_PatSeqHwAccess seqAccess;
    HwStatusItems  patRunEnList, lvlBusyList; 
    // start prime on all PD instruments
    seqAccess.primeCaches(hwc, patRunEnList, lvlBusyList);           
    // Wait for prime to be done on all PD instruments 
    seqAccess.waitForPrimeDone(hwc, patRunEnList, lvlBusyList);
    patRunEnList.clear();
    lvlBusyList.clear();
}

class PD_PB_SET_EXEC_LAST : public UTL_PROPERTY_INT_S
{
public:
    PD_PB_SET_EXEC_LAST() : UTL_PROPERTY_INT_S(DIGITAL_PR_DT_PB_SET_EXEC_LAST, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE), -1)
    {}

    void Write(const IntS& unused);
};

void PD_PB_SET_EXEC_LAST::Write(const IntS& unused)
{
    try {
        PD_TesterBusTracer TraceScope(PD_TesterBusTracer::PB_Execute);
        // constrain resources to PD channels in the current PatternSetup (across all domains/slices)
        UTLDigitalSetupSupport patternSetup(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
        if(!patternSetup.Valid()) return;
        utl_IPinML iPins = UTL_GetInternalPinML(patternSetup.GetPatternPins());
        iPins.SetFilter(PD_DIGITAL_DRIVER::GetPDHWAttrFilter());
        const Core::Resource &pdRsrcs(iPins.GetFilteredTesterBusResource());
        if (pdRsrcs.empty())
            return;

        Core::HWContext& hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::HWContext::ResourcePusher pushit(hwc, pdRsrcs); 
        UTLBurstExecSupport peAccess(UTLBurstExecSupport::GetActiveBurstId());
        if (!peAccess.Valid())
            return;
        bool hasHardwareMultisite = peAccess.HasHardwareMultisite();
        if (hasHardwareMultisite)
            PD_DoStart(hwc);  // Start pattern only for the current ActiveSites
        else {
            // Start pattern only for all the LoadedSites
            LTXC::Core::SiteHelper siteHelper;
            siteHelper.changeSites(LTXC::Core::ResourceManager::Reference().getLoadedSites());
            PD_DoStart(hwc);
        }
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
}

// ***************************************************************************** 
// PD_PB_PAT_RES Property
// ***************************************************************************** 

class PD_PB_PAT_RES : public UTL_PROPERTY_STRUCT
{
public:
    PD_PB_PAT_RES() : UTL_PROPERTY_STRUCT(DIGITAL_PR_DT_PB_PAT_RES, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE))
    {}
    
    void Read(UTL_GENERIC_STRUCT& value);
};

void PD_PB_PAT_RES::Read(UTL_GENERIC_STRUCT& value)
{
    try {
        PD_TesterBusTracer TraceScope(PD_TesterBusTracer::PB_Execute);
        // constrain resources to PD channels in the current PatternSetup (across all domains/slices)
        UTLDigitalSetupSupport patternSetup(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
        if(!patternSetup.Valid()) return;
        utl_IPinML iPins = UTL_GetInternalPinML(patternSetup.GetPatternPins());
        iPins.SetFilter(PD_DIGITAL_DRIVER::GetPDHWAttrFilter());
        const Core::Resource &pdRsrcs(iPins.GetFilteredTesterBusResource());

        // Note: The following needs to happen only if one or more pins falls on MP
        //       If there no pins for PD type driver, it should NOT submit any result.
        if (pdRsrcs.any()) {
            UTL_RD_PAT_RESULT_STRUCT& st = (UTL_RD_PAT_RESULT_STRUCT &)value;
            UTL_DT_RD_PAT_RESULT_STRUCT& dt_result = st.GetResultStruct(PD_DIGITAL_DRIVER::GetDriver());
            dt_result.Result = TM_NOTEST;
            PD::BURST_SECTION_DATA *bsd = PD::BURST_SECTION_DATA::GetInstance();
            UTLBurstExecSupport peAccess(UTLBurstExecSupport::GetActiveBurstId());
            bool hasHardwareMultisite = peAccess.HasHardwareMultisite();
            if (bsd->burstDone().AnyEqual(true)) {     
                if (bsd->timeoutOccurred().AnyEqual(true) && (hasHardwareMultisite==false)) {
                        dt_result.Result = TM_TIMEOUT;
                } else if (bsd->burstStarted().AllEqual(false))
                    dt_result.Result = TM_FAIL;
                else if (bsd->resultValid().AllEqual(true)) {    
                    dt_result.Result = TM_PASS;  // start with all sites passing, then mark some fail
                    PD_PatternExec &patExec = PD_PatternExecMgr::getInstance()->getPatternExec(UTLBurstExecSupport::GetActiveBurstId());
                    // read fail flags per segment and build a set of failing resources
                    PD_PatSeqHwAccess seqAccess;
                    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
                    Core::Register &reg(hwc.getRegister());
                    Core::ResourceManager &rmgr(Core::ResourceManager::Reference());
                    Cosmos::BitMask failRsrcs;
                    for (Core::SegmentRsrcIter segItr(pdRsrcs); !segItr.atEnd(); ++segItr) {
                        int numLoops = 3;
                        if (segItr->siteAny()) {
                            // Need to read 3 fail flag words per segment
                            for (int i = 0; i < numLoops; i++) {      
                                int rsrcOffset = segItr.getIterId() + i * 32;
                                Core::Resource rsrc(rmgr.getResourceId(rsrcOffset));
                                Core::HWContext::ResourcePusher pushit(hwc, rsrc);
                                unsigned int failFlags = seqAccess.getPinFailFlags(hwc);
                                failRsrcs.insert(rsrcOffset, failFlags);
                            }
                        }
                    }
                    // walk sites and set per-site result based on failing resources
                    // if the site is not fail, check if it execute stopFail
                    // if the site is not fail again, check if it is DEADDUT
                    for (Core::SiteRsrcIter siteItr(pdRsrcs); !siteItr.atEnd(); ++siteItr) {
                        SITE site = (UTL::SITE) (siteItr.getSiteId());

                        if (site == NO_SITES) continue; // Skip the bad site
                        // if hwms, check if site is timeout first
                        if (hasHardwareMultisite && (bsd->timeoutOccurred().IsEqual(true, site)))
                            dt_result.Result[site] = TM_TIMEOUT;
                        else {
                            if (failRsrcs.hasIntersect(siteItr.getCurrIterMask()))
                                dt_result.Result[site] = TM_FAIL;
                            else {
                                // read the first resource for each site and assume any other site segments have same status 
                                Core::Resource tmpRsrc(siteItr.getFirstResourceItem()); // Make tempRsrc with lifetime longer than the scope usage.
                                Core::HWContext::ResourcePusher pushit(hwc, tmpRsrc);                            
                                if (dt_result.Result[site] == TM_PASS) {
                                    if (seqAccess.hadStopFailInstruction(hwc)) {
                                        dt_result.Result[site] = TM_FAIL;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
}

// ***************************************************************************** 
// PD_PB_PAT_STAT Property
// ***************************************************************************** 

class PD_PB_PAT_STAT : public UTL_PROPERTY_STRUCT
{
public:
    PD_PB_PAT_STAT() : UTL_PROPERTY_STRUCT(DIGITAL_PR_DT_PB_PAT_STAT, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE))
    {}

    void Read(UTL_GENERIC_STRUCT& value);
};

// ReadPatternStatus(SimulatedValue)
void PD_PB_PAT_STAT::Read(UTL_GENERIC_STRUCT& value)
{
    PD_TesterBusTracer TraceScope(PD_TesterBusTracer::PB_Execute);
    UTL_RD_PAT_STATUS_STRUCT& st = (UTL_RD_PAT_STATUS_STRUCT &)value;
    UTLDigitalSetupSupport patternSetup(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
    UTLDigitalSliceIter slice_iter(patternSetup);
    UTL_DT_RD_PAT_STATUS_STRUCT& dt_status = st.GetResultStruct(PD_DIGITAL_DRIVER::GetDriver());
    dt_status.Status.Resize(slice_iter.GetNumSlices(), UTL_VOID);
    for (slice_iter.Begin(PD_DIGITAL_DRIVER::GetPDHWAttrFilter()); !slice_iter.End(); ++slice_iter) {
        const UTL::PinML burstPins = patternSetup.GetPins(*slice_iter);
        if (burstPins.ValidGroup() == false)
            continue;
        int slice_index = (*slice_iter).GetSliceIndex();
        utl_IPinML iBurstPins = UTL_GetInternalPinML(burstPins);
        iBurstPins.SetFilter(PD_DIGITAL_DRIVER::GetPDHWAttrFilter());
        utl_IPinMLIter iBurstPinIter = iBurstPins.Begin(NO_SITES);
        // The following needs to happen only if one or more pins fails on PD
        // If there no pins for PD type driver, it should NOT submit any status.
        if (!iBurstPinIter.End()) {
            dt_status.Status[slice_index] = DIGITAL_PATTERN_IDLE;

            try {
                // get current hardware context to PD channels in the current PatternSetup (across all domains/slices)
                Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
                PD_PatSeqHwAccess seqAccess;

                // determine if any PD board pattern sequencer is still running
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
                        Core::HWContext::ResourcePusher pushit(hwc, *segItr);
                        siteRunning = seqAccess.isSeqRunningOrInKeepAlive(hwc, &siteInKeepAlive);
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
                PD::BURST_SECTION_DATA::GetInstance()->burstDone( !anySiteRunning );
            }
            UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
        }
    } // if (!iBurstPinIter.End())
}

// ***************************************************************************** 
// PD_PB_PAT_PIN_FAILS Property
// ***************************************************************************** 

class PD_PB_PAT_PIN_FAILS : public UTL_PROPERTY_STRUCT
{
public:
    PD_PB_PAT_PIN_FAILS() : UTL_PROPERTY_STRUCT(DIGITAL_PR_DT_PB_PAT_PIN_FAILS, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE))
    {}

    void Write(const UTL_GENERIC_STRUCT & value);
};

// ReadPatternPinFailCounts(Pins, SimulatedValue)
void PD_PB_PAT_PIN_FAILS::Write(const UTL_GENERIC_STRUCT & value)
{
    UTL_PinFailCountStruct* pValue((UTL_PinFailCountStruct*) &value);

    try {
        PD_TesterBusTracer TraceScope(PD_TesterBusTracer::PB_Execute);
        PD::BURST_SECTION_DATA *bsd = PD::BURST_SECTION_DATA::GetInstance();
        if (bsd->burstDone().AllEqual(true)) {
            // constrain pins to PD pins
            utl_IPinML iPins = UTL_GetInternalPinML(pValue->Pins);
            iPins.SetFilter(PD_DIGITAL_DRIVER::GetPDHWAttrFilter());

            // get fail counts per-site, per-pin
            PD_PatSeqHwAccess seqAccess;
            Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
            Core::ResourceManager &rmgr(Core::ResourceManager::Reference());
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                for (utl_IPinMLIter piter = iPins.Begin(*siteItr); !piter.End(); piter++) {
                    int pinIdx =(*piter).GetPinIndex();
                    Core::Resource rsrc(rmgr.getResourceId((*piter).GetTesterBusResourceItem().getRsrcNum()));
                    Core::HWContext::ResourcePusher pushit(hwc, rsrc);
                    pValue->Result[*siteItr][pinIdx] = seqAccess.getPinFailCount(hwc);
                }
            }
        }
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)
}

// ***************************************************************************** 
// PD_BURST_TASK (DIGITAL_PR_DT_BURST_TASK) Property
// PD_PB_STARTED Property
// TestPattern()
// *****************************************************************************
class PD_PB_STARTED : public UTL_PROPERTY_INT_S
{
public:
    PD_PB_STARTED() : UTL_PROPERTY_INT_S(DIGITAL_PR_DT_PB_STARTED, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE), -1)
    {}

    void Write(const IntS& burstId);
};


void PD_PB_STARTED::Write(const IntS& burstId)
{
    PD_TesterBusTracer TraceScope(PD_TesterBusTracer::PB_Execute);
    Region_Timer rt("PD_PB_STARTED::Write()", __FILE__, __LINE__, 0);
    try {
        PD::BURST_SECTION_DATA *bsd = PD::BURST_SECTION_DATA::GetInstance();
        UTLBurstExecSupport ActBurstSupport(burstId);
        bool hwms(ActBurstSupport.HasHardwareMultisite());
        bool started = true;
        bsd->init(hwms, started);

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
        DIGITAL_COLLECT_MODE collectMode = UTLBurstExecSupport(burstId).GetActiveDatalogMode();
        int collectSize = UTLBurstExecSupport::GetActiveDatalogSize();
        UTL::PatternSetup patternSetup = RunTime.GetActivePatternSetup();
        bsd->savedCollectMode() = collectMode;
        bsd->savedCollectSize() = collectSize;
        if(ActBurstSupport.HasJSRIUsage())
            PD_PatternExecMgr::getInstance()->getPatternExec(burstId).SetJSRI();
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)
}

//**********************************************************************
//      PD_PB_CACHE_FC
//**********************************************************************
class PD_PB_CACHE_FC: public UTL_PROPERTY_INT_S {
public:
    PD_PB_CACHE_FC() : UTL_PROPERTY_INT_S(DIGITAL_PR_DT_PB_CACHE_FC, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE), -1)
    {
        _debugPrint = (getenv("DataCaptureDebug") != NULL);
    }

    void Write(const IntS& unused);
};

void PD_PB_CACHE_FC::Write(const IntS& unused)
{
    PD_TesterBusTracer TraceScope(PD_TesterBusTracer::PB_Execute);
    PD::BURST_SECTION_DATA *bsd = PD::BURST_SECTION_DATA::GetInstance();
    if ( bsd->burstDone().AllEqual(true) && (bsd->savedCollectSize() > 0) )
    {
        // Initialize datalog cache
        UTLDigitalSliceIter dsIter = UTLBurstExecSupport(UTLBurstExecSupport::GetActiveBurstId()).GetDigitalSliceIter();
        for (dsIter.Begin(PD_DIGITAL_DRIVER::GetPDHWAttrFilter()); !dsIter.End(); ++dsIter)
            {
                UTLDigitalDlogCache::instance()->GetDriverCache(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_PD3x), *dsIter)->Initialize();
            }
        cacheFailCycles( UTLBurstExecSupport::GetActiveBurstId(), bsd->savedCollectMode(), bsd->savedCollectSize());
    }
    // NO NEEDED bsd->needToCacheFails( false );
}

void cacheFailCycles(unsigned int burstId, const DigitalCollectModeS& collectMode, const IntS& burstCollectSize )
{
    // NOTE: in PD the collectSize for each slice can be different after execPrep as the size limit can be depend
    // on whether multisites per segment resource or if HWMS or if one site per segment: therefore collectSize will
    // not be used here but will be retrieved from each slice
    Region_Timer rt( "cacheFailCycles_PD", __FILE__, __LINE__, 0 );
    PD_MTDPatternAllocator* patAlloc = PD_MTDPatternAllocator::Instance();
    UTLBurstExecSupport peAccess(burstId);
    const unsigned int maxDatalogSize = 1024;

    try {
        int hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_PD3x);

        PD_PatternExec &patExec = PD_PatternExecMgr::getInstance()->getPatternExec(burstId);
        UTLBurstExecSupport &burstExecSupport = patExec.GetBurstExecSupport();
        int collectSize = burstCollectSize; // start out by using user request value
        // cout << "collectSize = " << collectSize << endl;
        // load the fail capture data into the returned structure (by site)
        int dsIdx = 0;
        UTLDigitalSliceIter dsIter = peAccess.GetDigitalSliceIter();
        for (dsIter.Begin(PD_DIGITAL_DRIVER::GetPDHWAttrFilter()); !dsIter.End(); ++dsIter, ++dsIdx) {
            // locate PD_PatternExec::SliceSetup object
            PD_PatternExec::SliceSetup* sliceSetup = patExec.getPDSliceSetup(dsIdx);
            // then update based on build slice
            collectSize = sliceSetup->getCollectDatalogSize();
            UTLDigitalDlogSliceCache* dlogCache = UTLDigitalDlogCache::instance()->GetDriverCache(hwType, *dsIter);
            UTL::PinML pins = peAccess.GetPins(*dsIter);
            utl_IPinML iPins = UTL_GetInternalPinML(pins);
            iPins.SetFilter(PD_DIGITAL_DRIVER::GetPDHWAttrFilter());
            const Core::Resource &myRsrcs(iPins.GetFilteredTesterBusResource());
            if (myRsrcs.empty()) continue; // only process slices that apply to PD pins
            unsigned int nPins = iPins.GetNumPins();

            Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
            Core::SegmentRsrcIter segItr(myRsrcs);
            Core::HWContext::ResourcePusher pushit(hwc, *segItr);
          
            // Read captured fails from hardware capture memory.  Merges failing cycles across multiple boards.
            unsigned int captStartAddr = 0; // always start capture at address 0
            PD_HistoryRam failData; 
            // Determine the number of fails to read from HW, if shared, read all, else only read upto requested collectSize
            unsigned int maxFailsToRead = (sliceSetup->isSharedSegment()) ? maxDatalogSize : collectSize;
            failData.retrieveHistRamCaptureData(pins, captStartAddr, maxFailsToRead);
            Core::ResourceManager &rmgr(Core::ResourceManager::Reference());
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                SITE site = *siteItr;
                std::vector<Core::Resource> userResources(nPins);
                int pinIdx = 0;
                int saveFirstPinIdx = 0;
                bool setSave = false;
                for (utl_IPinMLIter piter = iPins.Begin(site); !piter.End(); ++piter) { // capture the user pin signalIds for use later
                    pinIdx = (*piter).GetPinIndex();
                    userResources[pinIdx] = Core::Resource((*piter).GetTesterBusResourceItem());
                    if (setSave == false) {
                        saveFirstPinIdx = pinIdx;
                        setSave = true;
                    }
                }

                vector<unsigned int> cycleVec;
                unsigned int failCount = failData.getNumHistRamCapturedCycles(site, cycleVec);
                if (!failCount) {
                    unsigned int totalCycles = 0;
                    unsigned int currentPtr  = 0;
                    unsigned int curVectorOffset = 0;
                    bool isPass = true;
                    UTL::Pattern passPat;
                    PD_PatternLV *pdPatLV = NULL;
                    PD_PatSeqHwAccess hwAccess;
                    UTLDigitalDlogSiteCache* dlogSiteCache = dlogCache->GetSiteRecord(site, 0);
                    utl_IPinMLIter sitePinIter = iPins.Begin(*siteItr);
                    if ( !sitePinIter.End() ) {
                        Core::Resource rsrc(rmgr.getResourceId((*sitePinIter).GetTesterBusResourceItem().getRsrcNum()));
                        Core::HWContext::ResourcePusher pushFirstResource(hwc, rsrc);
                        totalCycles = hwAccess.getTotalCycleCount(hwc);
                        currentPtr  = hwAccess.getCurrentInstructionPointer(hwc);
                        isPass = !hwAccess.hadStopFailInstruction(hwc);
                        int pid = patAlloc->FindPid(iPins.GetFilteredPinRec(site,saveFirstPinIdx),(unsigned int) currentPtr, curVectorOffset);
                        pdPatLV = PD_PatternLVManager::Instance()->GetParallelPatternPid(pid);
                    }
                    int srcVecOffset = 0;
                    if (pdPatLV) {
                        UTLInstrPatVarSupport instrPatVar(pdPatLV->GetPatternLVId());
                        UTLPatternSupport passPatSupport = instrPatVar.GetParent();
                        UTLSrcPatVarSupport srcPatVarSupport = passPatSupport.GetSourcePatternVar(*dsIter);
                        passPat = srcPatVarSupport.GetName().c_str();
                        int srcBegin, srcEnd = 0;
                        bool singleDest = pdPatLV->GetSrcOffset(curVectorOffset, srcBegin, srcEnd);
                        if (singleDest)
                            srcVecOffset = srcEnd;
                        else
                            srcVecOffset = srcBegin;
                    } 
                    // store pass info in the per-site datalog cache
                    dlogSiteCache->SetPatternInfo(isPass, totalCycles, passPat, srcVecOffset, (*dsIter).GetDataRatio() ); 

                    if (_debugPrint) {
                        printf("Site %d: passed, Total Cycles = %d\n", site, totalCycles);
                    }
                    continue;
                }
                if (_debugPrint) printf("Site %d: failed, Fail Count = %d\n", site, failCount);
                if (failCount > collectSize)
                    failCount = collectSize;
                int overflow_num = sliceSetup->needCheckOverflow() ? collectSize - 1 : -1; 
                for (unsigned cycIdx = 0; cycIdx < failCount; cycIdx++) {
                    if (cycIdx == overflow_num) {
                        // Report more fails indicator and stop here
                        if (sliceSetup->needCheckOverflow()) {
                            dlogCache->SetFailOverflow(site);
                            break;
                        }
                    }
                    UTLDigitalDlogSiteCache* dlogSiteCache = dlogCache->GetSiteRecord(site, cycIdx);
                    // Get failing cycle number and failing tester vector address
                    unsigned int failCycle, failTesterAddr;
                    Core::Resource failingRsrcs;
                    failCycle = cycleVec[cycIdx];
                    int pinIdx = 0;
                    {
                        failTesterAddr = -1;
                        if (failData.getNextHistRamFailCycleData(failCycle,failTesterAddr, failingRsrcs)) {
                            // if it is default invalid address, dont process it
                            if (failTesterAddr == -1) continue;
                            // if (_debugPrint) cout << "*****  failTesterAddr = " << failTesterAddr << " failingRcrcs = " << failingRsrcs << endl;
                            UTLPatternSupport failPatSupport;
                            UTLSrcPatVarSupport srcPatVarSupport;
                            int patLVId;
                            unsigned int failSourceAddrOffset = 0;
                            double failTime = 0.0;
                            std::string srcFile("");
                            int sourceLine = 0;
                            // get failing pattern and source pattern-relative vector offset
                            unsigned int failTesterAddrOffset = 0;
                            int pid = -1;
                            pid = patAlloc->FindPid(iPins.GetFilteredPinRec(site,saveFirstPinIdx),(unsigned int) failTesterAddr, failTesterAddrOffset);
                            // The failTesterAddrOffset is in user vector offset terms
                            PD_PatternLV *pdPatLV = PD_PatternLVManager::Instance()->GetParallelPatternPid(pid);
                            if (pdPatLV == NULL) {
                                std::stringstream errMsg;
                                errMsg << "Internal error in PD cacheFailCycles(): Burst \"" << (const char *)(peAccess.GetFullName()) << "\" failed outside the loaded pattern range.";
                                UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str(),  NO_SITES, UTL_VOID, __FILE__, __LINE__);
                            }
                            UTLInstrPatVarSupport instrPatVar(pdPatLV->GetPatternLVId());
                            failPatSupport = instrPatVar.GetParent();
                            srcPatVarSupport = failPatSupport.GetSourcePatternVar(*dsIter);
                            if ( failTesterAddrOffset < 0) 
                                failTesterAddrOffset = 0;
                            int srcBegin, srcEnd = 0;
                            bool singleDest = pdPatLV->GetSrcOffset(failTesterAddrOffset, srcBegin, srcEnd);
                            if (singleDest)
                                failSourceAddrOffset = srcEnd;
                            else
                                failSourceAddrOffset = srcBegin;


                            srcPatVarSupport.GetFileAndLine(failSourceAddrOffset/(*dsIter).GetDataRatio(), srcFile, sourceLine );


                            UTL::Pattern failPat(srcPatVarSupport.GetName().c_str());

                            // store fail info in the per-site datalog cache
                            StringS sourceFile(srcFile.c_str());
                            dlogSiteCache->SetPatternInfo(false, failCycle, failPat, failSourceAddrOffset, sourceFile, (unsigned int)sourceLine, (*dsIter).GetDataRatio());

                            // if requested, store per-pin pass/fail info in the per-site datalog cache
                            if (collectMode == DIGITAL_COLLECT_PIN_FAILS || collectMode == DIGITAL_COLLECT_ALL_PINS) {

                                unsigned int nFails = failingRsrcs.getNumResourceItems();

                                if (_debugPrint)
                                    printf("  Cycle %d, Addr 0x%x, Logged %d failed Pins:", failCycle, failSourceAddrOffset, nFails);

                                int prntIdx = 0;
                                
                                //if (_debugPrint )cout <<"++++  failCycle = " << failCycle << endl;
                                for (utl_IPinMLIter piter = iPins.Begin(site); !piter.End(); piter++) { // walk user pins
                                    bool pinStatus = true;
                                    pinIdx = (*piter).GetPinIndex();
                                    // if (_debugPrint) cout << "   pinIdx1 = " << pinIdx << endl;
                                    for (Core::RsrcItemIter itemItr(failingRsrcs); !itemItr.atEnd(); ++itemItr) {
                                        if (userResources[pinIdx] == *itemItr) {
                                            // if (_debugPrint) cout << "             **** pinIdx2 = "  << pinIdx << endl;
                                            pinStatus = false;
                                            break;
                                        }
                                    }
                                    char dlogChar = (pinStatus == false) ? 'F' : '.';

                                    if (collectMode == DIGITAL_COLLECT_PIN_FAILS && pinStatus == false) {
                                        //if (_debugPrint) cout << "          Fail RecNum = " << dlogSiteCache->GetRecNum() << endl;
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
                            } // collect_mode
                        } // if getNext
                    } 
                } // for (unsigned cycIdx = 0; .....
            } // for (SiteIter siteItr = ActiveSites.Begin() ....
        } // for (dsIter.Begin(); .....
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
}


// *****************************************************************************
// PatternBurst Task property; multiple tasks can be performed using this property.
//                             The task performed is controlled by the property
//                             struct 'Task' enumerated value.

class PD_BURST_TASK : public UTL_PROPERTY_STRUCT
{
public:
    PD_BURST_TASK() :
        UTL_PROPERTY_STRUCT(DIGITAL_PR_DT_BURST_TASK, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS))
    {}       
    void Write(const UTL_GENERIC_STRUCT& value);
};

void PD_BURST_TASK::Write(const UTL_GENERIC_STRUCT& value)
{
    UTL_PAT_BURST_STRUCT& st = (UTL_PAT_BURST_STRUCT&) value;
    PD::BURST_SECTION_DATA *bsd = PD::BURST_SECTION_DATA::GetInstance();
    PD_PatternExec &patExec = PD_PatternExecMgr::getInstance()->getPatternExec(st.BurstId);

    UTLBurstExecSupport peAccess(st.BurstId);
    PinML burstPins = peAccess.GetPins();
    utl_IPinML burstIpins = UTL_GetInternalPinML(burstPins);
    burstIpins.SetFilter(PD_DIGITAL_DRIVER::GetPDHWAttrFilter());
    const Core::Resource &pd3xRsrcs(burstIpins.GetFilteredTesterBusResource());
    if (pd3xRsrcs.empty() == true)  return;  // no pins for PD3x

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
        case UTL_PAT_BURST_DEBUG:
            patExec.debugDump(st.File, st.Indent);
            break;
        case UTL_PAT_BURST_EXECUTE: {
            bool hasHardwareMultisite = peAccess.HasHardwareMultisite();
            if (hasHardwareMultisite) {
                // if burst is not done, then check to see if sequencer is still running
                if (RunTime.ConnectedToTester()) {
                    if (PD_BurstIsRunning(patExec)) {
                        st.Result &= false;
                        return;
                    }
                }
                st.Result &= patExec.Execute();
            } else  {
                // Sync to active sites: (Only called when not under HWMS, as its not needed under HWMS since we do not prime the deactivated site segments and hence the PatStart event does NOT run them and they hold on to their last state)
                //   For newly disable sites, mask   strobes and place  the driver in hold state
                //   For newly active  sites, enable strobes and remove the hold from the driver
                PD::WFCompilerManager::instance()->SyncToActiveSites(); 
                SitesContext site_cxt(LOADED_SITES_TYPE); // will cause LoadedSites to be enforced for the duration of this scope
                // if burst is not done, then check to see if sequencer is still running
                if (RunTime.ConnectedToTester()) {
                    if (PD_BurstIsRunning(patExec)) {
                        st.Result &= false;
                        return;
                    }
                }
                bsd->burstStarted (false);
                st.Result &= patExec.Execute();
            }
        }
        break;
        default:
            break;
    }
}

// ***************************************************************************** 
// PD_MP_KAP_RES Property
// ***************************************************************************** 

class PD_PB_KAP_RES : public UTL_PROPERTY_STRUCT
{
public:
    PD_PB_KAP_RES() : UTL_PROPERTY_STRUCT(DIGITAL_PR_DT_PB_KAP_RES, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE))
    {}

    void Read(UTL_GENERIC_STRUCT& value);
};


void PD_PB_KAP_RES::Read(UTL_GENERIC_STRUCT& value)
{
    PD_TesterBusTracer TraceScope(PD_TesterBusTracer::PB_Execute);
    UTL_RD_KAP_RESULT_STRUCT& st = (UTL_RD_KAP_RESULT_STRUCT &)value;
    // Note: The following needs to happen only if one or more pins falls on PD
    //       If there no pins for PD type driver, it should NOT submit any result.
    UTLBurstExecSupport ActBurstSupport(UTLBurstExecSupport::GetActiveBurstId());
    const UTL::PinML burstPins = ActBurstSupport.GetPins();
    if (burstPins.ValidGroup() == false)
        return;
    utl_IPinML iBurstPins = UTL_GetInternalPinML(burstPins);
    iBurstPins.SetFilter (PD_DIGITAL_DRIVER::GetPDHWAttrFilter());
    const Core::Resource &myRsrcs(iBurstPins.GetFilteredTesterBusResource());
    if (myRsrcs.any()) {
       UTL_DT_RD_KAP_RESULT_STRUCT& dt_result = st.GetResultStruct(PD_DIGITAL_DRIVER::GetDriver());
       dt_result.Result = false;
       try {
           PD_PatSeqHwAccess seqAccess;
           bool first = true;
           Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
           for (Core::SegmentRsrcIter segItr(myRsrcs); !segItr.atEnd(); ++segItr) {
               if (segItr->siteAny()) {
                   Core::HWContext::ResourcePusher pushit(hwc, *segItr);
                   bool seqInKeepAlive = seqAccess.isSeqInKeepAlive(hwc);
                   if (first) {
                       dt_result.Result = seqInKeepAlive;
                       first = false;
                   }
                   else {
                       if (dt_result.Result != seqInKeepAlive) {
                           const char *pdHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_PD3x));
                           std::stringstream errMsg;
                           errMsg << "For digital type \"" << pdHWType << "\", resuming from keep alive requires all involved instruments be in the keep alive state."
                                  << "For pattern burst \"" << (const char *)(ActBurstSupport.GetFullName()) << "\" detected combination of keep alive and idle instruments."
                                  << "Pattern burst \"" << (const char *)(ActBurstSupport.GetFullName()) << "\" will not be resumed from keep alive."; 
                           UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str(),  NO_SITES, UTL_VOID, __FILE__, __LINE__);
                           dt_result.Result = false;
                           break;
                       }
                   }
               }
           }
       }
       UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
    } // if (myRsrcs.any())
}


// ***************************************************************************** 
// ***************************************************************************** 

void PD_DIGITAL_DRIVER::InitializeBurst()
{
    pMan = GetPropertyManager();

    RegisterProperty (new PD_PB_STARTED ());
    RegisterProperty (new PD_PB_CACHE_FC ());
    RegisterProperty (new PD_PB_WAIT_DONE ());
    RegisterProperty (new PD_PB_SET_JSRI ());
    RegisterProperty (new PD_PB_ABORT ());   
    RegisterProperty (new PD_PB_SET_EXEC_LAST ());
    RegisterProperty (new PD_PB_PAT_RES ());
    RegisterProperty (new PD_PB_PAT_STAT ());
    RegisterProperty (new PD_PB_PAT_PIN_FAILS ());
    RegisterProperty (new PD_BURST_TASK ());
    RegisterProperty (new PD_PB_KAP_RES ());
}


PD::BURST_SECTION_DATA *PD::BURST_SECTION_DATA::GetInstance( void )
{
    // This is thread safe.
    static PD::BURST_SECTION_DATA *_instance = new PD::BURST_SECTION_DATA();

    int sectionNum = UTLRuntimeSupport::GetActiveSection();
    if ( sectionNum < 0 ) {
       sectionNum = 0;
    }
    if ( sectionNum > _instance->_maxSectionNum ) {
        _instance->_burstStarted.resize(sectionNum + 1, PD_SiteBool());
        _instance->_burstDone.resize(sectionNum + 1, PD_SiteBool());
        _instance->_timeoutOccurred.resize(sectionNum + 1, PD_SiteBool());
        _instance->_resultValid.resize(sectionNum + 1, PD_SiteBool());
        _instance->_savedCollectMode.resize(sectionNum + 1);
        _instance->_savedCollectSize.resize(sectionNum + 1);
        _instance->_maxSectionNum = sectionNum;
    }
    _instance->_sectionNum = sectionNum;
    return _instance;
}

