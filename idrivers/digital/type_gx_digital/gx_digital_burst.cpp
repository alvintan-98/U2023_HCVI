// ************************************+**************************************** 
// GX_digital_burst.cpp
// This is the physical driver for the burst syntax of the DPIN96 digital type. 
// ***************************************************************************** 

#define TPA 1   // required to pick up definition of evReg
#include "gx_digital.h"
#include <dev/UTLDigitalSupport.h>
#include "UTL_CosmosExceptions.h"

#include <GX_BurstLoader.h>

#include "testerbus/resource/SiteHelper.h"
#include "testerbus/resource/SiteRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include <Profiler/Region_Timer.hxx>

#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include "GX_burst_section_data.h"

#include "GXModesCache.h"
#include "gx_support/GXDigitalSupport.h"

static UTL_PROPERTY_MANAGER *pMan = NULL;
extern "C" UTL_DRIVER *get_type_gx_digital_driver_instance();  // defined in type_gx_digital.cpp
void cacheFailCycles(unsigned int burstId, const DigitalCollectModeS& collectMode, const IntS& collectSize);
void cacheScanFailCycles( unsigned int burstId, DIGITAL_COLLECT_MODE collectMode, unsigned int collectSize );

static bool _debugPrint = false;
using namespace LTXC;
using namespace PHX_GX1;
using namespace PHX_GX1::SEG1::STG;
typedef std::vector<Core::HwStatus::ItemPtr> HwStatusItems;

static UTL_PROPERTY_DESCRIPTION GetUsageFlags(bool RD, bool WR, bool VL, bool DC, bool CO, bool WCC, bool RND)
{
    int ret = (UTL_PROPERTY_WITHOUT_GLOBAL_SS);
    if (RD == false)
        ret |= UTL_PROPERTY_WITHOUT_READ;
    if (WR == false)
        ret |= UTL_PROPERTY_WITHOUT_WRITE;
    if (VL == false)
        ret |= UTL_PROPERTY_WITHOUT_VALIDATE;
    if (CO)
    {
        ret |= UTL_PROPERTY_CACHE_ONLY;
    }
    else if (DC)
        ret |= UTL_PROPERTY_WITHOUT_CACHE;
    if (WCC)
        ret |= UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS;
    if (RND)
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "The Round property method is no longer supported.",
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return UTL_PROPERTY_DESCRIPTION(ret);
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

static bool GX_BurstIsRunning(GX_PatternExec &patExec)
{
    bool status = false;
    UTLDigitalSetupSupport patternSetup(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
    if(!patternSetup.Valid()) return status;
    utl_IPinML iPins = UTL_GetInternalPinML(patternSetup.GetPatternPins());
    iPins.SetFilter(GX_DIGITAL_DRIVER::GetGXHWAttrFilter());
    const Core::Resource &gxRsrcs(iPins.GetFilteredTesterBusResource());
    if (gxRsrcs.empty()) return status;
    GX_PatSeqHwAccess seqAccess;
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    for (Core::SegmentRsrcIter segItr(gxRsrcs); !segItr.atEnd() && !status; ++segItr) {
        Core::HWContext::ResourcePusher pushit(hwc, *segItr);
        if (seqAccess.isSeqRunning(hwc)) {
            status = true;
        }
    }
    if (status) {  // burst is running
        const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(GX_DIGITAL_DRIVER::Get_GX1_HWType());
        std::stringstream errMsg;
        errMsg << "For digital type \"" << gxHWType << "\" new pattern burst can only be started from an idle or keep alive state. " 
               << "Detected pattern sub-system in busy state. "
               << "Pattern burst \"" << (const char *)(patExec.GetBurstExecSupport().GetFullName()) << "\" will not be started.";
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str(),  NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    return status;
}

// This call is applied to all ActiveSites 
static void GX_WaitForBurstDone(const LTXC::Cosmos::CpuTickTime &globalStartTime, bool& burstDone)
{
    GX_TesterBusTracer TraceScope(GX_TesterBusTracer::PB_Execute);
    const int cpuFlag = 4;
    try {
        Region_Timer rt( "GX_WaitForBurstDone", __FILE__, __LINE__, 0 );        
        // constrain resources to GX channels in the current PatternSetup (across all domains/slices)
        GX::BURST_SECTION_DATA *bsd = GX::BURST_SECTION_DATA::GetInstance();
        UTLDigitalSetupSupport patternSetup(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
        if(!patternSetup.Valid()) return;
        utl_IPinML iPins = UTL_GetInternalPinML(patternSetup.GetPatternPins());
        iPins.SetFilter(GX_DIGITAL_DRIVER::GetGXHWAttrFilter());
        const Core::Resource &gxRsrcs(iPins.GetFilteredTesterBusResource());
        if (gxRsrcs.empty())
            return;
        UTLBurstExecSupport peAccess(UTLBurstExecSupport::GetActiveBurstId());
        bool hasHardwareMultisite = peAccess.HasHardwareMultisite();

        FloatS timeoutLimit;
        pMan->GetProperty(DIGITAL_PR_TIMEOUT, timeoutLimit);

        GX_PatSeqHwAccess seqAccess;
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::HWContext::ResourcePusher pushit(hwc, gxRsrcs); // Set the default resource context as all pins of PatternBurst

        // This algorithm stays in the loop until the hardware has actually stopped running,
        // even when it has been stopped manually from a timeout.  Also, if the burst has
        // stopped before this function is called, a timeout will not be declared, even if
        // the elapsed time would justify it.
        bool burstRunning = false;
        double globalElapsedTime;
        Core::ResourceManager &rsrcMgr(Core::ResourceManager::Reference());
        
        do {
           burstRunning = false;

           for (Core::SegmentRsrcIter segItr(gxRsrcs); !segItr.atEnd(); ++segItr) {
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
                            Core::HWContext::ResourcePusher pushit(hwc, gxRsrcs);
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
                        for (Core::SegmentRsrcIter segItr(gxRsrcs); !segItr.atEnd(); ++segItr) {
                            Core::HWContext::ResourcePusher pushit(hwc, *segItr);
                            seqAccess.stopSequencer(hwc, patRunens);
                        }
                        seqAccess.waitForSequencerStop(hwc, patRunens); // Uses the default all pins of PatternBurst resoures
                        patRunens.clear();
                    }
                    seqAccess.checkStatus(hwc, "GX_WaitForBurstDone", (const char *)(peAccess.GetFullName()));
                }
                // if not timeout, check if burst in cpu mode
                else {

                    // If the burst is still running on any board, but no timeout has occurred, and
                    // at least one board is in a continuous loop based on the CPU flag, then return
                    // immediately, leaving the burst running.
                    for (Core::SegmentRsrcIter segItr(gxRsrcs); !segItr.atEnd(); ++segItr) {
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
            seqAccess.checkStatus(hwc, "GX_WaitForBurstDone", (const char *)(peAccess.GetFullName())); // Uses the default all pins of PatternBurst resoures
        }

        // if we get here, the burst has truly stopped, so cache the number of cycles executed
        // TODO: With multiple timing domains, data ratios, and mixed instrument drivers, saving the
        // cycle count doesn't make sense anymore because it can vary by data ratio and/or timing domain.
        unsigned int totalCycles = 0;
        bool doneGet = false;
        //std::cout << "TotalCycles = " << totalCycles << std::endl;
        LTXC::Core::SiteHelper siteHelper;
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            if (hasHardwareMultisite) {
                Cosmos::BitMask actSite;
                actSite += *siteItr;
                siteHelper.changeSites(actSite);
                Core::HWContext::ResourcePusher pushit(hwc, gxRsrcs);
                totalCycles = seqAccess.getTotalCycleCount(hwc);
            } else if (!doneGet) {  // for non HWMS, just read dirst segment
                Core::SegmentRsrcIter segItr(gxRsrcs);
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
// GX_PB_WAIT_DONE Property
// ***************************************************************************** 
class GX_PB_WAIT_DONE : public UTL_PROPERTY_STRUCT
{
public:
    GX_PB_WAIT_DONE () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_PB_WAIT_DONE,
                        GetUsageFlags(false, true, false, false, false, false, false))
    {}

    void Write(const UTL_GENERIC_STRUCT & value);
};

void GX_PB_WAIT_DONE::Write(const UTL_GENERIC_STRUCT& value)
{
    try {
        GX_TesterBusTracer TraceScope(GX_TesterBusTracer::PB_Execute);
        // constrain resources to GX channels in the current PatternSetup (across all domains/slices)
        UTLDigitalSetupSupport patternSetup(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
        if(!patternSetup.Valid()) return;
        utl_IPinML iPins = UTL_GetInternalPinML(patternSetup.GetPatternPins());
        iPins.SetFilter(GX_DIGITAL_DRIVER::GetGXHWAttrFilter());
        const Core::Resource &gxRsrcs(iPins.GetFilteredTesterBusResource());

        if (gxRsrcs.any()) {
            UTL_WAIT_FOR_BURST_DONE_STRUCT& st = (UTL_WAIT_FOR_BURST_DONE_STRUCT&) value;
            const LTXC::Cosmos::CpuTickTime &startTime = st.GetStartTime();
            bool burstDone = true;
            GX_WaitForBurstDone(startTime, burstDone);
            UTL_BOOL_RESULTS_STRUCT& dt_res = st.GetResultStruct(GX_DIGITAL_DRIVER::GetDriver());
            dt_res.SetResult(burstDone);
        }
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
}

// *****************************************************************************
// GX_PB_SET_JSRI Property
// *****************************************************************************
class GX_PB_SET_JSRI : public UTL_PROPERTY_INT_M
{
public:
    GX_PB_SET_JSRI () : UTL_PROPERTY_INT_M(
                        DIGITAL_PR_DT_PB_SET_JSRI,
                        GetUsageFlags(false, true, false, false, false, false, false),
                        -1)
    {}

    void Write(const IntM& value);
//    bool Validate(const UTL_GENERIC_STRUCT & value) const;
};

void GX_PB_SET_JSRI::Write(const IntM& /* value */)
{
    GX_TesterBusTracer TraceScope(GX_TesterBusTracer::PB_Execute);
    Region_Timer rt("GX_PB_SET_JSRI::Write()", __FILE__, __LINE__, 0);

    // constrain resources to GX channels in the current PatternSetup (across all domains/slices)
    UTLDigitalSetupSupport patternSetup(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
    if(!patternSetup.Valid()) return;
    utl_IPinML iPins = UTL_GetInternalPinML(patternSetup.GetPatternPins());
    iPins.SetFilter(GX_DIGITAL_DRIVER::GetGXHWAttrFilter());
    const Core::Resource &gxRsrcs(iPins.GetFilteredTesterBusResource());
    if (gxRsrcs.any()) {
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        // Check if burst is running
        GX_PatSeqHwAccess seqAccess;
        bool burstRunning = false;
        for (Core::SegmentRsrcIter segItr(gxRsrcs); !segItr.atEnd(); ++segItr) {
            Core::HWContext::ResourcePusher pushit(hwc, *segItr);
            burstRunning = seqAccess.isSeqRunning(hwc);
            if (burstRunning)
                break;
        }
        if (burstRunning) {
            GX_PatternExecMgr::getInstance()->getPatternExec(UTLBurstExecSupport::GetActiveBurstId()).SetJSRI();
        }
    }
}


// *****************************************************************************
// GX_PB_ABORT Property
// *****************************************************************************
class GX_PB_ABORT : public UTL_PROPERTY_INT_S
{
public:
    GX_PB_ABORT () : UTL_PROPERTY_INT_S(
                        DIGITAL_PR_DT_PB_ABORT,
                        GetUsageFlags(false, true, false, false, false, false, false),
                        -1)
    {}

    void Write(const IntS& unused);
};

static void GX_DoAbort(Core::HWContext &hwc, UTLBurstExecSupport &peAccess)
{
    // stop any GX board pattern sequencer that is running
    GX_PatSeqHwAccess seqAccess;
    HwStatusItems patRunens;
    seqAccess.stopSequencer(hwc, patRunens);
    seqAccess.waitForSequencerStop(hwc, patRunens);
    patRunens.clear();
    seqAccess.checkStatus(hwc, "GX_DoAbort", (const char *)(peAccess.GetFullName()));
}

void GX_PB_ABORT::Write(const IntS& unused)
{
    try {
        GX_TesterBusTracer TraceScope(GX_TesterBusTracer::PB_Execute);
        // constrain resources to GX channels in the current PatternSetup (across all domains/slices)
        UTLDigitalSetupSupport patternSetup(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
        if(!patternSetup.Valid()) return;
        utl_IPinML iPins = UTL_GetInternalPinML(patternSetup.GetPatternPins());
        iPins.SetFilter(GX_DIGITAL_DRIVER::GetGXHWAttrFilter());
        const Core::Resource &gxRsrcs(iPins.GetFilteredTesterBusResource());
        if (gxRsrcs.empty())
            return;
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::HWContext::ResourcePusher pushit(hwc, gxRsrcs);

        UTLBurstExecSupport peAccess(UTLBurstExecSupport::GetActiveBurstId());
        bool hasHardwareMultisite = peAccess.HasHardwareMultisite();
        // stop any GX board pattern sequencer that is running
        if (hasHardwareMultisite)
            GX_DoAbort(hwc, peAccess);  // Abort pattern only for the current ActiveSites
        else {
            // Abort pattern only for all the LoadedSites
            LTXC::Core::SiteHelper siteHelper;
            siteHelper.changeSites(LTXC::Core::ResourceManager::Reference().getLoadedSites());
            GX_DoAbort(hwc, peAccess);
        }
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)
}


// *****************************************************************************
// GX_PB_SET_EXEC_LAST Property
// *****************************************************************************
static void GX_DoStart(Core::HWContext &hwc)
{
    GX_PatSeqHwAccess seqAccess;
    HwStatusItems  patRunEnList, lvlBusyList; 
    // start prime on all GX instruments
    seqAccess.primeCaches(hwc, patRunEnList, lvlBusyList);           
    // Wait for prime to be done on all GX instruments 
    seqAccess.waitForPrimeDone(hwc, patRunEnList, lvlBusyList);
    patRunEnList.clear();
    lvlBusyList.clear();
}

class GX_PB_SET_EXEC_LAST : public UTL_PROPERTY_INT_S
{
public:
    GX_PB_SET_EXEC_LAST () : UTL_PROPERTY_INT_S(
                        DIGITAL_PR_DT_PB_SET_EXEC_LAST,
                        GetUsageFlags(false, true, false, false, false, false, false),
                        -1)
    {}

    void Write(const IntS& unused);
};

void GX_PB_SET_EXEC_LAST::Write(const IntS& unused)
{
    try {
        GX_TesterBusTracer TraceScope(GX_TesterBusTracer::PB_Execute);
        // constrain resources to GX channels in the current PatternSetup (across all domains/slices)
        UTLDigitalSetupSupport patternSetup(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
        if(!patternSetup.Valid()) return;
        utl_IPinML iPins = UTL_GetInternalPinML(patternSetup.GetPatternPins());
        iPins.SetFilter(GX_DIGITAL_DRIVER::GetGXHWAttrFilter());
        const Core::Resource &gxRsrcs(iPins.GetFilteredTesterBusResource());
        if (gxRsrcs.empty())
            return;

        Core::HWContext& hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::HWContext::ResourcePusher pushit(hwc, gxRsrcs); 
        UTLBurstExecSupport peAccess(UTLBurstExecSupport::GetActiveBurstId());
        if (!peAccess.Valid())
            return;
        bool hasHardwareMultisite = peAccess.HasHardwareMultisite();
        if (hasHardwareMultisite)
            GX_DoStart(hwc);  // Start pattern only for the current ActiveSites
        else {
            // Start pattern only for all the LoadedSites
            LTXC::Core::SiteHelper siteHelper;
            siteHelper.changeSites(LTXC::Core::ResourceManager::Reference().getLoadedSites());
            GX_DoStart(hwc);
        }
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
}

// ***************************************************************************** 
// GX_PB_PAT_RES Property
// ***************************************************************************** 

class GX_PB_PAT_RES : public UTL_PROPERTY_STRUCT
{
public:
    GX_PB_PAT_RES () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_PB_PAT_RES,
                        GetUsageFlags(true, false, false, true, false, false, false))
    {}
    
    void Read(UTL_GENERIC_STRUCT& value);
};

void GX_PB_PAT_RES::Read(UTL_GENERIC_STRUCT& value)
{
    try {
        GX_TesterBusTracer TraceScope(GX_TesterBusTracer::PB_Execute);
        // constrain resources to GX channels in the current PatternSetup (across all domains/slices)
        UTLDigitalSetupSupport patternSetup(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
        if(!patternSetup.Valid()) return;
        utl_IPinML iPins = UTL_GetInternalPinML(patternSetup.GetPatternPins());
        iPins.SetFilter(GX_DIGITAL_DRIVER::GetGXHWAttrFilter());
        const Core::Resource &gxRsrcs(iPins.GetFilteredTesterBusResource());

        // Note: The following needs to happen only if one or more pins falls on MP
        //       If there no pins for GX type driver, it should NOT submit any result.
        if (gxRsrcs.any()) {
            UTL_RD_PAT_RESULT_STRUCT& st = (UTL_RD_PAT_RESULT_STRUCT &)value;
            UTL_DT_RD_PAT_RESULT_STRUCT& dt_result = st.GetResultStruct(get_type_gx_digital_driver_instance());
            dt_result.Result = TM_NOTEST;
            GX::BURST_SECTION_DATA *bsd = GX::BURST_SECTION_DATA::GetInstance();
            UTLBurstExecSupport peAccess(UTLBurstExecSupport::GetActiveBurstId());
            bool hasHardwareMultisite = peAccess.HasHardwareMultisite();
            if (bsd->burstDone().AnyEqual(true)) {     
                if (bsd->timeoutOccurred().AnyEqual(true) && (hasHardwareMultisite==false)) {
                        dt_result.Result = TM_TIMEOUT;
                } else if (bsd->burstStarted().AllEqual(false))
                    dt_result.Result = TM_FAIL;
                else if (bsd->resultValid().AllEqual(true)) {    
                    dt_result.Result = TM_PASS;  // start with all sites passing, then mark some fail
                    GX_PatternExec &patExec = GX_PatternExecMgr::getInstance()->getPatternExec(UTLBurstExecSupport::GetActiveBurstId());
                    // read fail flags per segment and build a set of failing resources
                    GX_PatSeqHwAccess seqAccess;
                    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
                    Core::Register &reg(hwc.getRegister());
                    Core::ResourceManager &rmgr(Core::ResourceManager::Reference());
                    Cosmos::BitMask failRsrcs;
                    for (Core::SegmentRsrcIter segItr(gxRsrcs); !segItr.atEnd(); ++segItr) {
                        if (segItr->siteAny()) {
                            // Need to read 2 fail flag words per segment
                            for (int i = 0; i < 2; i++) {      
                                int rsrcOffset = segItr.getIterId() + i * 32;
                                Core::Resource rsrc(rmgr.getResourceId(rsrcOffset));
                                Core::HWContext::ResourcePusher pushit(hwc, rsrc);
                                unsigned int failFlags = seqAccess.getPinFailFlags(hwc);
                                failRsrcs.insert(rsrcOffset, failFlags);
                            }
                        }
                    }
                    bool hasMspg = patExec.hasMSPG();
                    // walk sites and set per-site result based on failing resources
                    // if the site is not fail, check if it execute stopFail
                    // if the site is not fail again, check if it is DEADDUT
                    for (Core::SiteRsrcIter siteItr(gxRsrcs); !siteItr.atEnd(); ++siteItr) {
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
                                // now if MSPG check if DEAD_DUT
                                if ((hasMspg) && (dt_result.Result[site] == TM_PASS)) {
                                    int activeDigitalId = UTLTestProgSupport::GetActiveDigitalID();
                                    GX::WFCompiler *wfc = GX::WFCompilerManager::instance() -> GetWFCompiler(activeDigitalId, false);
                                    if (wfc == NULL)
                                        throw;
                                    // Iterate over all active Mspg ports and if any port has failed, mark the test fail
                                    const std::set<LTXC::Core::Resource> &gx_resource_by_mspg_ports = wfc -> GetPerSiteMSPGGroups(site);
                                    int numMspgPorts = gx_resource_by_mspg_ports.size();
                                    for (auto it1 = gx_resource_by_mspg_ports.begin(); it1 != gx_resource_by_mspg_ports.end(); ++it1) {
                                        Core::HWContext::ResourcePusher pushit(hwc, *it1);
                                        if (seqAccess.getPinFailCountDeadDut(hwc)) {
                                            dt_result.Result[site] = TM_FAIL;
                                            break; // out of for (auto it1 = gx_resource_by_mspg_ports.begin(); ...) loop
                                        }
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
// GX_PB_PAT_STAT Property
// ***************************************************************************** 

class GX_PB_PAT_STAT : public UTL_PROPERTY_STRUCT
{
public:
    GX_PB_PAT_STAT () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_PB_PAT_STAT,
                        GetUsageFlags(true, false, false, true, false, false, false))
    {}

    void Read(UTL_GENERIC_STRUCT& value);
};

// ReadPatternStatus(SimulatedValue)
void GX_PB_PAT_STAT::Read(UTL_GENERIC_STRUCT& value)
{
    GX_TesterBusTracer TraceScope(GX_TesterBusTracer::PB_Execute);
    UTL_RD_PAT_STATUS_STRUCT& st = (UTL_RD_PAT_STATUS_STRUCT &)value;
    UTLDigitalSetupSupport patternSetup(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
    UTLDigitalSliceIter slice_iter(patternSetup);
    UTL_DT_RD_PAT_STATUS_STRUCT& dt_status = st.GetResultStruct(GX_DIGITAL_DRIVER::GetDriver());
    dt_status.Status.Resize(slice_iter.GetNumSlices(), UTL_VOID);
    for (slice_iter.Begin(GX_DIGITAL_DRIVER::GetGXHWAttrFilter()); !slice_iter.End(); ++slice_iter) {
        const UTL::PinML burstPins = patternSetup.GetPins(*slice_iter);
        if (burstPins.ValidGroup() == false)
            continue;
        int slice_index = (*slice_iter).GetSliceIndex();
        utl_IPinML iBurstPins = UTL_GetInternalPinML(burstPins);
        iBurstPins.SetFilter(GX_DIGITAL_DRIVER::GetGXHWAttrFilter());
        utl_IPinMLIter iBurstPinIter = iBurstPins.Begin(NO_SITES);
        // The following needs to happen only if one or more pins fails on GX
        // If there no pins for GX type driver, it should NOT submit any status.
        if (!iBurstPinIter.End()) {
            dt_status.Status[slice_index] = DIGITAL_PATTERN_IDLE;

            try {
                // get current hardware context to GX channels in the current PatternSetup (across all domains/slices)
                Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
                GX_PatSeqHwAccess seqAccess;

                // determine if any GX board pattern sequencer is still running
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
                GX::BURST_SECTION_DATA::GetInstance()->burstDone( !anySiteRunning );
            }
            UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
        }
    } // if (!iBurstPinIter.End())
}

// ***************************************************************************** 
// GX_PB_PAT_PIN_FAILS Property
// ***************************************************************************** 

class GX_PB_PAT_PIN_FAILS : public UTL_PROPERTY_STRUCT
{
public:
    GX_PB_PAT_PIN_FAILS () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_PB_PAT_PIN_FAILS,
                        GetUsageFlags(false, true, false, true, false, false, false))
    {}

    void Write(const UTL_GENERIC_STRUCT & value);
};

// ReadPatternPinFailCounts(Pins, SimulatedValue)
void GX_PB_PAT_PIN_FAILS::Write(const UTL_GENERIC_STRUCT & value)
{
    UTL_PinFailCountStruct* pValue((UTL_PinFailCountStruct*) &value);

    try {
        GX_TesterBusTracer TraceScope(GX_TesterBusTracer::PB_Execute);
        GX::BURST_SECTION_DATA *bsd = GX::BURST_SECTION_DATA::GetInstance();
        if (bsd->burstDone().AllEqual(true)) {
            // constrain pins to GX pins
            utl_IPinML iPins = UTL_GetInternalPinML(pValue->Pins);
            iPins.SetFilter(GX_DIGITAL_DRIVER::GetGXHWAttrFilter());

            // get fail counts per-site, per-pin
            GX_PatSeqHwAccess seqAccess;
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
// GX_BURST_TASK (DIGITAL_PR_DT_BURST_TASK) Property
// GX_PB_STARTED Property
// TestPattern()
// *****************************************************************************
class GX_PB_STARTED : public UTL_PROPERTY_INT_S
{
public:
        GX_PB_STARTED () : UTL_PROPERTY_INT_S(
                        DIGITAL_PR_DT_PB_STARTED,
                        GetUsageFlags(false, true, false, false, false, false, false),
                        -1)
    {}

    void Write(const IntS& burstId);
};

static void setupScanFailCapture(unsigned int burst_id, int num_scan_fails)
{
    if (num_scan_fails > 0)
    {            
        UTLBurstExecSupport ActBurstSupport(burst_id);
        UTLDigitalSliceIter dsIter = ActBurstSupport.GetDigitalSliceIter();
        GX_PatCaptHwAccess captAccess;
        for (dsIter.Begin(GX_DIGITAL_DRIVER::GetGXHWAttrFilter()); !dsIter.End(); ++dsIter)
        {
            UTLDigitalScanFailCache::instance()->GetDriverCache( GX_DIGITAL_DRIVER::Get_GX1_HWType(), *dsIter)->Initialize();
            PinML pins = ActBurstSupport.GetPins(*dsIter);
            utl_IPinML ipins = UTL_GetInternalPinML(pins);
            ipins.SetFilter(GX_DIGITAL_DRIVER::GetGXHWAttrFilter());
            const Core::Resource myRsrcs(ipins.GetFilteredTesterBusResource());
            if (myRsrcs.empty()) continue; // only process slices that apply to GX pins
            Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
            unsigned startCycle = 1;
            double numPages = ceil(((double)num_scan_fails * 2.0)/63.0);
            unsigned int maxLen = static_cast<unsigned int>(static_cast<int>(numPages)) * 128;
            unsigned int captStartAddr = 0;
            for (Core::SegmentRsrcIter segItr(myRsrcs); !segItr.atEnd(); ++segItr)
            {
                Core::HWContext::ResourcePusher pushit(hwc, *segItr);
                captAccess.resetCaptStoreEngine(hwc);
                // always start capture at capture memory address zero
                captAccess.setCurrentCaptAddress(hwc, captStartAddr);
                // set maximum number of cycles to capture
                captAccess.setCaptMaxSampleCount(hwc, maxLen);
                // set first cycle within the burst to start capturing
                captAccess.setCaptStartCycle(hwc, startCycle, GX_CAPT_FAIL);
                captAccess.setCLCStartAddress(hwc, captStartAddr);
            }
        }
    }
}

void GX_PB_STARTED::Write(const IntS& burstId)
{
    GX_TesterBusTracer TraceScope(GX_TesterBusTracer::PB_Execute);
    Region_Timer rt("GX_PB_STARTED::Write()", __FILE__, __LINE__, 0);
    try {
        GX::BURST_SECTION_DATA *bsd = GX::BURST_SECTION_DATA::GetInstance();
        UTLBurstExecSupport ActBurstSupport(burstId);
        bool hwms(ActBurstSupport.HasHardwareMultisite());
        bool started = true, result_valid = false;
        bsd->init(hwms, started);

        // Set the flag that determines whether WaitForPatternResult() should return TM_NOTEST.
        // This occurs when the original burst was started with ExecutePattern() which is defined
        // not to return a value.
        switch (UTLBurstExecSupport::GetActiveTask()) {
            case UTL_BURST_TEST:
            case UTL_BURST_START:
                bsd->resultValid( true );
                result_valid = true;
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
        if (result_valid && (collectMode == DIGITAL_COLLECT_SCAN) && (collectSize > 0))
             setupScanFailCapture(burstId, collectSize);
        if(ActBurstSupport.HasJSRIUsage())
            GX_PatternExecMgr::getInstance()->getPatternExec(burstId).SetJSRI();
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)
}

//**********************************************************************
//      GX_PB_CACHE_FC
//**********************************************************************
class GX_PB_CACHE_FC: public UTL_PROPERTY_INT_S {
public:

    GX_PB_CACHE_FC () : UTL_PROPERTY_INT_S(
                    DIGITAL_PR_DT_PB_CACHE_FC,
                    GetUsageFlags(false, true, false, false, false, false, false),
                    -1)
        {
            _debugPrint = (getenv("DataCaptureDebug") != NULL);
        }

        void Write(const IntS& unused);

    private:
};

void GX_PB_CACHE_FC::Write(const IntS& unused)
{
    GX_TesterBusTracer TraceScope(GX_TesterBusTracer::PB_Execute);
    GX::BURST_SECTION_DATA *bsd = GX::BURST_SECTION_DATA::GetInstance();
    bool scanFailMode = (bsd->savedCollectMode() == DIGITAL_COLLECT_SCAN) ? true : false;

    if ( bsd->burstDone().AllEqual(true) && (bsd->savedCollectSize() > 0) )
    {
        if (scanFailMode)
            cacheScanFailCycles( UTLBurstExecSupport::GetActiveBurstId(), bsd->savedCollectMode(), bsd->savedCollectSize());
        else
        {
            // Initialize datalog cache
            UTLDigitalSliceIter dsIter = UTLBurstExecSupport(UTLBurstExecSupport::GetActiveBurstId()).GetDigitalSliceIter();
            for (dsIter.Begin(GX_DIGITAL_DRIVER::GetGXHWAttrFilter()); !dsIter.End(); ++dsIter)
            {
                UTLDigitalDlogCache::instance()->GetDriverCache( GX_DIGITAL_DRIVER::Get_GX1_HWType(), *dsIter)->Initialize();
            }
            cacheFailCycles( UTLBurstExecSupport::GetActiveBurstId(), bsd->savedCollectMode(), bsd->savedCollectSize());
        }
    }
    // NO NEEDED bsd->needToCacheFails( false );
}

void cacheFailCycles(unsigned int burstId, const DigitalCollectModeS& collectMode, const IntS& burstCollectSize )
{
    // NOTE: in GX the collectSize for each slice can be different after execPrep as the size limit can be depend
    // on whether multisites per segment resource or if HWMS or if one site per segment: therefore collectSize will
    // not be used here but will be retrieved from each slice
    Region_Timer rt( "cacheFailCycles_GX", __FILE__, __LINE__, 0 );
    GX_MTDPatternAllocator* patAlloc = GX_MTDPatternAllocator::Instance();
    UTLBurstExecSupport peAccess(burstId);
    const unsigned int maxDatalogSize = 1024;
    bool scanFailMode = (collectMode == DIGITAL_COLLECT_SCAN) ? true : false;

    try {
        int hwType = GX_DIGITAL_DRIVER::Get_GX1_HWType();

        GX_PatternExec &patExec = GX_PatternExecMgr::getInstance()->getPatternExec(burstId);
        UTLBurstExecSupport &burstExecSupport = patExec.GetBurstExecSupport();
        bool hasMSPG = patExec.hasMSPG();
        bool hasScan = patExec.hasScan();
        // Locate where the MSPG pattern is loaded as it doen't have SOT
        int firstReferencePatRow = -1;
        int fromPatRow = -1;
        int toPatRow = -1;
        int collectSize = burstCollectSize; // start out by using user request value
        // cout << "collectSize = " << collectSize << endl;
        if (hasMSPG) {
            int patRow = burstExecSupport.GetPatternRow();     // patRow = -1 if no pattern row selected
            fromPatRow = (patRow < 0) ? 0 : patRow;
            toPatRow = (patRow < 0) ? burstExecSupport.GetNumRows() - 1 : patRow;
        }
        // load the fail capture data into the returned structure (by site)
        int dsIdx = 0;
        UTLDigitalSliceIter dsIter = peAccess.GetDigitalSliceIter();
        for (dsIter.Begin(GX_DIGITAL_DRIVER::GetGXHWAttrFilter()); !dsIter.End(); ++dsIter, ++dsIdx) {
            // locate GX_PatternExec::SliceSetup object
            GX_PatternExec::SliceSetup* sliceSetup = patExec.getGXSliceSetup(dsIdx);
            // then update based on build slice
            collectSize = sliceSetup->getCollectDatalogSize();
            // Locate MspgPattern
            GX_PatternLV *mspgPatternLV = NULL;
            bool foundMspgPat = false;
            if (hasMSPG) {
                for (int row = fromPatRow; (row <= toPatRow) && !foundMspgPat; row++) {
                    UTLPatternSupport patSupport = burstExecSupport.GetPattern(row);
                    if (patSupport.Valid()) {
                        GX_PatternLV* patLV = GX_PatternExec::getPatternLV(*dsIter, patSupport);
                        if (!patLV) continue;
                        if (patLV && (patLV->IsMspgPattern())) {
                            mspgPatternLV = patLV;
                            foundMspgPat = true;
                        }
                    }
                }
            }
            UTLDigitalDlogSliceCache* dlogCache = UTLDigitalDlogCache::instance()->GetDriverCache(hwType, *dsIter);
            UTL::PinML pins = peAccess.GetPins(*dsIter);
            utl_IPinML iPins = UTL_GetInternalPinML(pins);
            iPins.SetFilter(GX_DIGITAL_DRIVER::GetGXHWAttrFilter());
            const Core::Resource &myRsrcs(iPins.GetFilteredTesterBusResource());
            if (myRsrcs.empty()) continue; // only process slices that apply to GX pins
            unsigned int nPins = iPins.GetNumPins();

            Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
            Core::SegmentRsrcIter segItr(myRsrcs);
            Core::HWContext::ResourcePusher pushit(hwc, *segItr);
          
            // Read captured fails from hardware capture memory.  Merges failing cycles across multiple boards.
            unsigned int captStartAddr = 0; // always start capture at address 0
            GX_HistRamCaptureData failData(hasMSPG, hasScan);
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
                for (utl_IPinMLIter piter = iPins.Begin(site); !piter.End(); ++piter)          // capture the user pin signalIds for use later
                {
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
                    GX_PatternLV *gxPatLV = NULL;
                    GX_PatSeqHwAccess hwAccess;
                    UTLDigitalDlogSiteCache* dlogSiteCache = dlogCache->GetSiteRecord(site, 0);
                    utl_IPinMLIter sitePinIter = iPins.Begin(*siteItr);
                    if ( !sitePinIter.End() ) {
                        Core::Resource rsrc(rmgr.getResourceId((*sitePinIter).GetTesterBusResourceItem().getRsrcNum()));
                        Core::HWContext::ResourcePusher pushFirstResource(hwc, rsrc);
                        totalCycles = hwAccess.getTotalCycleCount(hwc);
                        currentPtr  = hwAccess.getCurrentInstructionPointer(hwc);
                        isPass = !hwAccess.hadStopFailInstruction(hwc);
                        int pid = patAlloc->FindPid(iPins.GetFilteredPinRec(site,saveFirstPinIdx),(unsigned int) currentPtr, curVectorOffset);
                        gxPatLV = GX_PatternLVManager::Instance()->GetParallelPatternPid(pid);
                    }
                    if (gxPatLV) {
                        UTLInstrPatVarSupport instrPatVar(gxPatLV->GetPatternLVId());
                        UTLPatternSupport passPatSupport = instrPatVar.GetParent();
                        UTLSrcPatVarSupport srcPatVarSupport = passPatSupport.GetSourcePatternVar(*dsIter);
                        passPat = srcPatVarSupport.GetName().c_str();
                    } 
                    // store pass info in the per-site datalog cache
                    dlogSiteCache->SetPatternInfo(isPass, totalCycles, passPat, curVectorOffset, (*dsIter).GetDataRatio() ); 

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
                    unsigned int failCycle, failTesterAddr, scanAddr, scanCount;
                    Core::Resource failingRsrcs;
                    failCycle = cycleVec[cycIdx];
                    bool isMspg = false;
                    int mspgdspgLoopMax = ((hasMSPG || hasScan) ? 8 : 1);
                    int pinIdx = 0;
                    bool foundFailVector = false;
                    for (int mspgdspg = 0; !foundFailVector && (mspgdspg < mspgdspgLoopMax); mspgdspg++) {
                        failTesterAddr = -1;
                        if (failData.getNextHistRamFailCycleData(failCycle, mspgdspg, isMspg, scanCount, failTesterAddr, failingRsrcs)) {
                            // if it is default invalid address, dont process it
                            if (failTesterAddr == -1) continue;
                            // if (_debugPrint) cout << "***** MSPG = " << mspg << " failTesterAddr = " << failTesterAddr << " failingRcrcs = " << failingRsrcs << endl;
                            UTLPatternSupport failPatSupport;
                            UTLSrcPatVarSupport srcPatVarSupport;
                            int patLVId;
                            unsigned int failSourceAddrOffset = 0;
                            double failTime = 0.0;
                            int scanBit = -1;
                            int scanRegister = 0;
                            bool isScan = false;
                            std::string srcFile("");
                            int sourceLine = 0;
                            // get failing pattern and source pattern-relative vector offset
                            unsigned int failTesterAddrOffset = 0;
                            int pid = -1;
                            if (isMspg)  {
                                //cout << "$$$$$$ failTesterAddr before = " << failTesterAddr;
                                failTesterAddr += (mspgPatternLV->GetParallelPhysicalAddress() / 8);
                                //cout << " failTesterAddr after = " << failTesterAddr << endl;
                            }
                            pid = patAlloc->FindPid(iPins.GetFilteredPinRec(site,saveFirstPinIdx),(unsigned int) failTesterAddr, failTesterAddrOffset);
                            // The failTesterAddrOffset is in user vector offset terms
                            GX_PatternLV *gxPatLV = GX_PatternLVManager::Instance()->GetParallelPatternPid(pid);
                            if (gxPatLV == NULL) {
                                gxPatLV = GX_PatternLVManager::Instance()->GetScanPatternPid(pid);
                                isScan = true;
                            }
                            // This happen when fail happen in other MSPG but this MSPG has address of regular pattern and no fail
                            if (isMspg && (gxPatLV != mspgPatternLV)) 
                                continue;
                            if (gxPatLV == NULL) {
                                std::stringstream errMsg;
                                errMsg << "Internal error in GX cacheFailCycles(): Burst \"" << (const char *)(peAccess.GetFullName()) << "\" failed outside the loaded pattern range.";
                                UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str(),  NO_SITES, UTL_VOID, __FILE__, __LINE__);
                                break;
                            }
                            UTLInstrPatVarSupport instrPatVar(gxPatLV->GetPatternLVId());
                            failPatSupport = instrPatVar.GetParent();
                            srcPatVarSupport = failPatSupport.GetSourcePatternVar(*dsIter);
                            failSourceAddrOffset = ( failTesterAddrOffset >= 0) ? failTesterAddrOffset : 0;
                            // Check if scan pattern
                            if (srcPatVarSupport.GetPatternSize(UTL_ScanBlk) > 0) {
                               // If scan pattern then go get information for this fail.  We already know the
                               // ScanVec - it is genericSourceAddress.
                               isScan = gxPatLV->GetScanDatalogInfo(failTesterAddr, scanCount, scanRegister, scanBit);
                            }
                            srcPatVarSupport.GetFileAndLine(failSourceAddrOffset/(*dsIter).GetDataRatio(), srcFile, sourceLine );

                            UTL::Pattern failPat(srcPatVarSupport.GetName().c_str());

                            // store fail info in the per-site datalog cache
                            StringS sourceFile(srcFile.c_str());
                            dlogSiteCache->SetPatternInfo(false, failCycle, failPat, failSourceAddrOffset, sourceFile, (unsigned int)sourceLine, (*dsIter).GetDataRatio());
                            if (isScan)
                                dlogSiteCache->SetScanInfo(scanRegister, scanBit);

                            // if requested, store per-pin pass/fail info in the per-site datalog cache
                            if (collectMode == DIGITAL_COLLECT_PIN_FAILS || collectMode == DIGITAL_COLLECT_ALL_PINS) {

                                unsigned int nFails = failingRsrcs.getNumResourceItems();

                                if (_debugPrint)
                                    printf("  Cycle %d, Addr 0x%x, Logged %d failed Pins:", failCycle, failSourceAddrOffset, nFails);

                                int prntIdx = 0;
                                
                                //if (_debugPrint )cout <<"++++ mspg =  " << mspg << " failCycle = " << failCycle << endl;
                                for (utl_IPinMLIter piter = iPins.Begin(site); !piter.End(); piter++) { // walk user pins
                                    bool pinStatus = true;
                                    pinIdx = (*piter).GetPinIndex();
                                    // if (_debugPrint) cout << "   pinIdx1 = " << pinIdx << endl;
                                    for (Core::RsrcItemIter itemItr(failingRsrcs); !itemItr.atEnd(); ++itemItr) {
                                        if (userResources[pinIdx] == *itemItr) {
                                            // if (_debugPrint) cout << "             **** pinIdx2 = "  << pinIdx << endl;
                                            pinStatus = false;
                                            foundFailVector = true;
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
                    } // for (mspg = 0 ..)
                } // for (unsigned cycIdx = 0; .....
            } // for (SiteIter siteItr = ActiveSites.Begin() ....
        } // for (dsIter.Begin(); .....
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
}

static PinML FilterByCarePins(const PinML &pins)
{
    PinML ret_pins = pins;
    UTL::PatternSetup setup = RunTime.GetActivePatternSetup();
    if (setup.Valid())
    {
        int patSetupId = setup.GetIdentifier();
        UTLWFCompilerSupport wfcomp(patSetupId);
        if (wfcomp.Valid())
        {
            PinML care_pins = wfcomp.GetCachedTestPins();
            if (care_pins.GetNumPins() > 0)
                ret_pins = pins * care_pins;
        }
    }
    return ret_pins;
}

void cacheScanFailCycles( unsigned int burstId, DIGITAL_COLLECT_MODE collectMode, unsigned int collectSize )
{
    GX_MTDPatternAllocator* patAlloc = GX_MTDPatternAllocator::Instance();
    UTLBurstExecSupport peAccess(burstId);
    GX_PatternExec &patExec = GX_PatternExecMgr::getInstance()->getPatternExec(burstId);
    UTLBurstExecSupport &burstExecSupport = patExec.GetBurstExecSupport();
    bool hasMSPG = patExec.hasMSPG();
    if (hasMSPG)
    {
        std::stringstream errMsg;
        errMsg << "Burst \"" << (const char *)(peAccess.GetFullName()) << "\" is configured to datalog Scan fails but contains uSequencer patterns. This combination is not supported.";
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return;
    }

    try {
        int hwType = GX_DIGITAL_DRIVER::Get_GX1_HWType();

        // load the scan fail capture data into the returned structure (by site)
        int dsIdx = 0;
        UTLDigitalSliceIter dsIter = peAccess.GetDigitalSliceIter();
        for (dsIter.Begin(GX_DIGITAL_DRIVER::GetGXHWAttrFilter()); !dsIter.End(); ++dsIter, ++dsIdx)
        {
            UTLDigitalScanFailSliceCache* scanCache = UTLDigitalScanFailCache::instance()->GetDriverCache(GX_DIGITAL_DRIVER::Get_GX1_HWType(), *dsIter);
            scanCache -> SetHWTypes(GX_DIGITAL_DRIVER::GetGXHWAttrFilter());
            PinML slicePins = burstExecSupport.GetPins(*dsIter);
            PinML pins = FilterByCarePins(slicePins);
            utl_IPinML ipins = UTL_GetInternalPinML(pins);
            ipins.SetFilter(GX_DIGITAL_DRIVER::GetGXHWAttrFilter());
            const Core::Resource myRsrcs(ipins.GetFilteredTesterBusResource());
            if (myRsrcs.empty())
                continue;
            unsigned int nPins = pins.GetNumPins();

            // Read captured fails from hardware capture memory.  Merges failing cycles across multiple boards.
            // Always start at 0
            unsigned int captStartAddr = 0;
            GX_FailCaptureData failData;
            failData.retrieveFailCaptureData(pins, captStartAddr, collectSize);

            // get number of executed cycles by reading the first segment of the current digital slice
            Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
            GX_PatSeqHwAccess hwAccess;

            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
            {
                SITE site = *siteItr;
                vector<unsigned int> cycleVec;
                unsigned int failCount = failData.getNumFailCaptureCycles(site, cycleVec);
                if (failCount == 0) {
                    scanCache -> AddTotalFails(site, 0);
                    continue;
                }
                if (failCount > collectSize)
                    failCount = collectSize;
            
                unsigned int total_fails = 0;
                std::map<Core::Resource, int> resource2Pgid;
                std::vector<unsigned long> failCounts;
                Core::ResourceManager &rmgr(Core::ResourceManager::Reference());
                // Build lookup from Core::Resource to pgid for performance reasons
                for (utl_IPinMLIter piter = ipins.Begin(site); !piter.End(); piter++) {
                    Core::Resource rsrc(rmgr.getResourceId((*piter).GetTesterBusResourceItem().getRsrcNum()));
                    resource2Pgid[rsrc] = (*piter).GetPgid();
                    Core::HWContext::ResourcePusher pushit(hwc, rsrc);
                    unsigned long nfails = hwAccess.getPinFailCount(hwc);
                    total_fails += nfails;
                }
                scanCache -> AddTotalFails(site, total_fails);
                    
                for (unsigned cycIdx = 0; cycIdx < failCount; cycIdx++) {
                    unsigned int failCycle = cycleVec[cycIdx];
                    Core::Resource failingRsrcs;
                    if (failData.getNextFailCaptureCycleData(failCycle, failingRsrcs) == false) {
                        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "Attempt to access beyond end of data.");
                        break;
                    }
                    unsigned int nFails = failingRsrcs.getNumResourceItems();
                    int prntIdx = 0;

                    for (Core::RsrcItemIter itemItr(failingRsrcs); !itemItr.atEnd(); ++itemItr) {
                        auto it1 = resource2Pgid.find(*itemItr);
                        if (it1 != resource2Pgid.end()) 
                            scanCache -> AddFail(site, failCycle, it1 -> second);
                    }
                }
            }
        }
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
}

// *****************************************************************************
// PatternBurst Task property; multiple tasks can be performed using this property.
//                             The task performed is controlled by the property
//                             struct 'Task' enumerated value.

class GX_BURST_TASK : public UTL_PROPERTY_STRUCT
{
public:
    GX_BURST_TASK() :
        UTL_PROPERTY_STRUCT(DIGITAL_PR_DT_BURST_TASK, GetUsageFlags(false, true, false, true, false, true, false))
    {
    }       
    void Write(const UTL_GENERIC_STRUCT& value);
};

void GX_BURST_TASK::Write(const UTL_GENERIC_STRUCT& value)
{
    UTL_PAT_BURST_STRUCT& st = (UTL_PAT_BURST_STRUCT&) value;
    GX::BURST_SECTION_DATA *bsd = GX::BURST_SECTION_DATA::GetInstance();
    GX_PatternExec &patExec = GX_PatternExecMgr::getInstance()->getPatternExec(st.BurstId);

    UTLBurstExecSupport peAccess(st.BurstId);
    PinML burstPins = peAccess.GetPins();
    utl_IPinML burstIpins = UTL_GetInternalPinML(burstPins);
    burstIpins.SetFilter(GX_DIGITAL_DRIVER::GetGXHWAttrFilter());
    const Core::Resource &gx1Rsrcs(burstIpins.GetFilteredTesterBusResource());
    if (gx1Rsrcs.empty() == true)  return;  // no pins for GX1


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
        case UTL_PAT_BURST_EXECUTE: 
        {
            // Prime the burst and wait till prime finishes
            GXModesCache *modes_cache = GXModesCache::instance();
            if (modes_cache != NULL) {
                const LTXC::Core::Resource& burstIPinsFilteredRsrc = burstIpins.GetFilteredTesterBusResource();
                GXModesCache::ConstResourceItemList faultList;
                if (!modes_cache->checkLevelsModeOK(burstIPinsFilteredRsrc, faultList)) {
                    int fault_resource_count = 0;
                    string faultPinNames;
                    for (GXModesCache::ConstResourceItemList::iterator iter = faultList.begin(); ((iter != faultList.end()) && (fault_resource_count < 5)); ++iter, ++fault_resource_count) {
                        if (fault_resource_count > 0)
                            faultPinNames += ", ";
                        faultPinNames += (*iter)->getName();
                    }
                    if (faultList.size() > 5) {
                        faultPinNames += ", ...";
                    }
                    char errMsg[4096];
                    sprintf(errMsg, "Unacceptable voltage value in HighSpeed(HS) or FastEdge(FE) mode.\nThe acceptable range in HS mode is 0.0 - 3.0V.\nThe acceptable range in FE mode is 0.0 - 2.6V.\nDetected one or more GX pins %s violating these acceptable ranges.", faultPinNames.c_str());
                    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg, NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    st.Result &= false;
                    return;
                }
                // If extended validation is turned ON, do additional check to ensure all pins mode changes have been followed up with corresponding levels update
                if (UTL_DRIVER_MANAGER::IsExtendedValidation()) {
                    GXModesCache::ConstResourceItemList extWarnList;
                    if (!modes_cache->checkLevelsModeChangeOK(burstIPinsFilteredRsrc, extWarnList)) {
                        int extval_resource_count = 0;
                        string extValPinNames;
                        for (GXModesCache::ConstResourceItemList::iterator iter = extWarnList.begin(); ((iter != extWarnList.end()) && (extval_resource_count < 5)); ++iter, ++extval_resource_count) {
                            if (extval_resource_count > 0)
                                extValPinNames += ", ";
                            extValPinNames += (*iter)->getName();
                        }
                        if (extWarnList.size() > 5) {
                            extValPinNames += ", ...";
                        }
                        char errMsg[4096];
                        sprintf(errMsg, "Pattern Burst \"%s\" detected one or more GX1 pins \"%s\" missing levels (Vil, Vih, VRef) update after their %s/%s/%s mode change. For GX1 digital new pin levels are required to be programmed in the hardware to meet accuracy specification.", (const char *)(peAccess.GetFullName()), extValPinNames.c_str(), ::GX::GetPowerModeName(::GX::HighSpeed), ::GX::GetPowerModeName(::GX::HighVoltage), ::GX::GetPowerModeName(::GX::FastEdge));
                        UTL_ReportExtValidationWarning(errMsg);
                    }
                }
            }
            bool hasHardwareMultisite = peAccess.HasHardwareMultisite();
            if (hasHardwareMultisite) {
                // if burst is not done, then check to see if sequencer is still running
                if (RunTime.ConnectedToTester()) {
                    if (GX_BurstIsRunning(patExec)) {
                        st.Result &= false;
                        return;
                    }
                }
                st.Result &= patExec.Execute();
            } else  {
                // Sync to active sites: (Only called when not under HWMS, as its not needed under HWMS since we do not prime the deactivated site segments and hence the PatStart event does NOT run them and they hold on to their last state)
                //   For newly disable sites, mask   strobes and place  the driver in hold state
                //   For newly active  sites, enable strobes and remove the hold from the driver
                GX::WFCompilerManager::instance()->SyncToActiveSites();
                SitesContext site_cxt(LOADED_SITES_TYPE); // will cause LoadedSites to be enforced for the duration of this scope
                // if burst is not done, then check to see if sequencer is still running
                if (RunTime.ConnectedToTester()) {
                    if (GX_BurstIsRunning(patExec)) {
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
// GX_MP_KAP_RES Property
// ***************************************************************************** 

class GX_PB_KAP_RES : public UTL_PROPERTY_STRUCT
{
public:
    GX_PB_KAP_RES () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_PB_KAP_RES,
                        GetUsageFlags(true, false, false, true, false, false, false))
    {}

    void Read(UTL_GENERIC_STRUCT& value);
};


void GX_PB_KAP_RES::Read(UTL_GENERIC_STRUCT& value)
{
    GX_TesterBusTracer TraceScope(GX_TesterBusTracer::PB_Execute);
    UTL_RD_KAP_RESULT_STRUCT& st = (UTL_RD_KAP_RESULT_STRUCT &)value;
    // Note: The following needs to happen only if one or more pins falls on GX
    //       If there no pins for GX type driver, it should NOT submit any result.
    UTLBurstExecSupport ActBurstSupport(UTLBurstExecSupport::GetActiveBurstId());
    const UTL::PinML burstPins = ActBurstSupport.GetPins();
    if (burstPins.ValidGroup() == false)
        return;
    utl_IPinML iBurstPins = UTL_GetInternalPinML(burstPins);
    iBurstPins.SetFilter (GX_DIGITAL_DRIVER::GetGXHWAttrFilter());
    const Core::Resource &myRsrcs(iBurstPins.GetFilteredTesterBusResource());
    if (myRsrcs.any()) {
       UTL_DT_RD_KAP_RESULT_STRUCT& dt_result = st.GetResultStruct(get_type_gx_digital_driver_instance());
       dt_result.Result = false;
       try {
           GX_PatSeqHwAccess seqAccess;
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
                           const char *gxHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(GX_DIGITAL_DRIVER::Get_GX1_HWType());
                           std::stringstream errMsg;
                           errMsg << "For digital type \"" << gxHWType << "\", resuming from keep alive requires all involved instruments be in the keep alive state."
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

void GX_DIGITAL_DRIVER::InitializeBurst()
{
    pMan = GetPropertyManager();

    RegisterProperty (new GX_PB_STARTED ());
    RegisterProperty (new GX_PB_CACHE_FC ());
    RegisterProperty (new GX_PB_WAIT_DONE ());
    RegisterProperty (new GX_PB_SET_JSRI ());
    RegisterProperty (new GX_PB_ABORT ());   
    RegisterProperty (new GX_PB_SET_EXEC_LAST ());
    RegisterProperty (new GX_PB_PAT_RES ());
    RegisterProperty (new GX_PB_PAT_STAT ());
    RegisterProperty (new GX_PB_PAT_PIN_FAILS ());
    RegisterProperty (new GX_BURST_TASK ());
    RegisterProperty (new GX_PB_KAP_RES ());
}


GX::BURST_SECTION_DATA *GX::BURST_SECTION_DATA::GetInstance( void )
{
    // This is thread safe.
    static GX::BURST_SECTION_DATA *_instance = new GX::BURST_SECTION_DATA();

    int sectionNum = UTLRuntimeSupport::GetActiveSection();
    if ( sectionNum < 0 ) {
       sectionNum = 0;
    }
    if ( sectionNum > _instance->_maxSectionNum ) {
        _instance->_burstStarted.resize(sectionNum + 1, GX_SiteBool());
        _instance->_burstDone.resize(sectionNum + 1, GX_SiteBool());
        _instance->_timeoutOccurred.resize(sectionNum + 1, GX_SiteBool());
        _instance->_resultValid.resize(sectionNum + 1, GX_SiteBool());
        _instance->_savedCollectMode.resize(sectionNum + 1);
        _instance->_savedCollectSize.resize(sectionNum + 1);
        _instance->_maxSectionNum = sectionNum;
    }
    _instance->_sectionNum = sectionNum;
    return _instance;
}

