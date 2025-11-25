// ***************************************************************************** 
// D96_digital_burst.cpp
// This is the physical driver for the burst syntax of the DPIN96 digital type. 
// ***************************************************************************** 

#include "D96_digital.h"
#include <DMD_BurstLoader.h>
#include <CInstrumentManager.h>
#include <vector>
#include <string>
#include <CSCVFMManager.h>
#include <map>
#include <DMD_PatternExec.h>
#include "DMD_DigCaptMemMgr.h"
#include <Profiler/Region_Timer.hxx>
#include <boost/algorithm/string.hpp> 
#include "XDB/DMD/derived/registers/DPIN96.h"
#include "DMD_ModelSupport.h"

#include "burst_section_data.h"

static UTL_PROPERTY_MANAGER *pMan = NULL;

static void cacheFailCycles(unsigned int burstId, const DigitalCollectModeS& collectMode, const IntS& collectSize);
static void cacheScanFailCycles(unsigned int burstId, int collectSize );

static bool _debugPrint = false;

using namespace LTXC::DMD_DPIN96::DMD;

// ***************************************************************************** 
// general service

static UTL_PROPERTY_DESCRIPTION GetUsageFlags(bool RD, bool WR, bool VL, bool DC, bool CO, bool WCC, bool RND)
{
    int ret = UTL_PROPERTY_WITHOUT_GLOBAL_SS;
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
        UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
                                                "The Round property method is no longer supported.",
                                                NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return UTL_PROPERTY_DESCRIPTION(ret);
}

static void D96_Trigger()
{
    // On DMD, masterboard issue the trigger here.
    // On PHX, only perform all related setup. trigger will be issued by global phx driver.

    try {
        Region_Timer rt( "DMD_StartBurst", __FILE__, __LINE__, 0 );
        static UTL_DELAY_MANAGER*  delayMgr = UTL_DELAY_MANAGER::GetDelayManager();
        // wait for any delays requested by other instrument drivers before starting the burst
        delayMgr->WaitForSystem();
        CSCInstrumentManager::getIMInstance()->startSequencer();
    }
    UTL_DMD_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
}

static void checkBurstViolation(LTXC::Core::HWContext &hwc)
{
    static bool isSim(LTXC::Core::TesterBus::TesterItf::isSimMode());
    if (isSim) return;

    static unsigned int FRM_ERR_MASK (0x20000000); // BIT 29
    static unsigned int MTCH_ERR_MASK(0x00800000); // BIT 23

    LTXC::Core::Register &reg(hwc.getRegister());
    for (LTXC::Core::SegmentRsrcIter rtr(hwc.getResource()); !rtr.atEnd(); ++rtr) {
        reg.setResource(rtr.getFirstResourceItem());
        bool frameError(false);
        bool matchError(false);

        unsigned int vmc_vgen_csr_0(reg.read(DPIN96_VMC::VMC_VGEN_CSR_0));
        if(vmc_vgen_csr_0 & FRM_ERR_MASK)  frameError= true;
        if(vmc_vgen_csr_0 & MTCH_ERR_MASK) matchError= true;

        unsigned int vmc_vgen_csr_1(reg.read(DPIN96_VMC::VMC_VGEN_CSR_1));
        if(vmc_vgen_csr_1 & FRM_ERR_MASK)  frameError= true;
        if(vmc_vgen_csr_1 & MTCH_ERR_MASK) matchError= true;

        if(frameError || matchError) {
            UTLBurstExecSupport ActBurstSupport(UTLBurstExecSupport::GetActiveBurstId());
            UTL::StringS burstName(ActBurstSupport.GetName());
            UTL::StringS instrName(UTL_RESOURCE_MANAGER::instance() -> GetHardwareTypeName (DIGITAL_D96_DRIVER::Get_DD1096_32_HWType()));
            std::ostringstream detail;
            detail << "The following violation was detected for burst \"" << burstName << "\" on the " << instrName << " instrument.\n";
            if(frameError) detail << "- Frame length violation\n";
            if(matchError) detail << "- Match length violation\n";
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, detail.str().c_str());
            break; // Just report the first one.
        }
    }
}

static void D96_WaitForBurstDone(const LTXC::Cosmos::CpuTickTime &globalStartTime, bool& burstDone)
{
    const int flagNum = 4;      // the CPU flag
    try {
        Region_Timer rt( "D96_WaitForBurstDone", __FILE__, __LINE__, 0 );

        UTLDigitalSetupSupport patternSetup(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
        utl_IPinML iPins = UTL_GetInternalPinML(patternSetup.GetPatternPins());
        iPins.SetFilter(DIGITAL_D96_DRIVER::GetHwAttrFilter());
        const LTXC::Core::Resource &d96Rsrcs(iPins.GetFilteredTesterBusResource());
        if (d96Rsrcs.empty())
            return;

        CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
        D96::BURST_SECTION_DATA *bsd = D96::BURST_SECTION_DATA::GetInstance();

        FloatS timeoutLimit;
        pMan->GetProperty(DIGITAL_PR_TIMEOUT, timeoutLimit);

        // This algorithm stays in the loop until the hardware has actually stopped running,
        // even when it has been stopped manually from a timeout.  Also, if the burst has
        // stopped before this function is called, a timeout will not be declared, even if
        // the elapsed time would justify it.
        bool burstRunning = false;
        double globalElapsedTime;
        do {
            instrMgr->getSeqRunStatus(burstRunning);
            if (burstRunning) {
                globalElapsedTime = LTXC::Cosmos::CpuTickTime().time(globalStartTime);
                if ( globalElapsedTime >= timeoutLimit ) {
                    bsd->timeoutOccurred( true );
                    instrMgr->stopSequencer();
                }
                else {

                    // If the burst is still running, but no timeout has occurred, and at least one
                    // site is in a continuous loop based on the CPU flag, then return immediately,
                    // leaving the burst running.
                    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                        int dmdSite = UTL_DMDSites::getDMDSite(*siteItr);
                        if (instrMgr->getSequencerFlagBySite(dmdSite, flagNum) == true) {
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
            LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
            LTXC::Core::HWContext::ResourcePusher pushit(hwc, d96Rsrcs);
            checkBurstViolation(hwc);
        }

        // flush any residual in capture store cache to capture memory.
        CSCInstrumentManager::getIMInstance()->flush_now_capture_store_cache();

        // if we get here, the burst has truly stopped, so cache the number of cycles executed
        // TODO: With multiple timing domains, data ratios, and mixed instrument drivers, saving the
        // cycle count doesn't make sense anymore because it can vary by data ratio and/or timing domain.
        UTLBurstExecSupport burstSupport(bsd->savedBurstId());
        unsigned int totalCycles = CSCInstrumentManager::getIMInstance()->getTotalCycleCount();
        if (totalCycles == 0)   // invalid readback or simulator
            totalCycles = 0xFFFFFFFF;  // flag as an unknown
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            burstSupport.SetLastBurstCycleCount(*siteItr, totalCycles);
        }
    }
    UTL_DMD_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
}

// ***************************************************************************** 
// ***************************************************************************** 

// ***************************************************************************** 
// D96_PB_WAIT_DONE Property
// ***************************************************************************** 
class D96_PB_WAIT_DONE : public UTL_PROPERTY_STRUCT
{
public:
    D96_PB_WAIT_DONE () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_PB_WAIT_DONE,
                        GetUsageFlags(false, true, false, false, false, false, false))
    {}

    void Write(const UTL_GENERIC_STRUCT & value);
};

void D96_PB_WAIT_DONE::Write(const UTL_GENERIC_STRUCT& value)
{
    UTL_WAIT_FOR_BURST_DONE_STRUCT& st = (UTL_WAIT_FOR_BURST_DONE_STRUCT&) value;
    const LTXC::Cosmos::CpuTickTime &startTime = st.GetStartTime();
    bool burstDone = true;
    // Existing logic / method call
    D96_WaitForBurstDone(startTime, burstDone);
    UTL_BOOL_RESULTS_STRUCT& dt_res = st.GetResultStruct(DIGITAL_D96_DRIVER::GetDriver());
    dt_res.SetResult(burstDone);
}

// *****************************************************************************
// D96_PB_SET_JSRI Property
// *****************************************************************************
class D96_PB_SET_JSRI : public UTL_PROPERTY_INT_M
{
public:
        D96_PB_SET_JSRI () : UTL_PROPERTY_INT_M(
                        DIGITAL_PR_DT_PB_SET_JSRI,
                        GetUsageFlags(false, true, false, false, false, false, false),
                        -1)
    {}

    void Write(const IntM& unused);
};

void D96_PB_SET_JSRI::Write(const IntM& unused)
{
    // Note: The following check needs to happen only if one or more pins falls on D96
    //       If there no pins for D96 type driver, it should NOT fault.
    UTLBurstExecSupport ActBurstSupport(UTLBurstExecSupport::GetActiveBurstId());
    const UTL::PinML burstPins = ActBurstSupport.GetPins();
    if (burstPins.ValidGroup() == false)
        return;
    utl_IPinML iBurstPins = UTL_GetInternalPinML(burstPins);
    iBurstPins.SetFilter (DIGITAL_D96_DRIVER::GetHwAttrFilter());
    utl_IPinMLIter iBurstPinIter = iBurstPins.Begin(NO_SITES);
    if (!iBurstPinIter.End()) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "D96: SetJSRIAddress() is not supported.");
    }
}

// *****************************************************************************
// D96_PB_ABORT Property
// *****************************************************************************
class D96_PB_ABORT : public UTL_PROPERTY_INT_S
{
public:
        D96_PB_ABORT () : UTL_PROPERTY_INT_S(
                        DIGITAL_PR_DT_PB_ABORT,
                        GetUsageFlags(false, true, false, false, false, false, false),
                        -1)
    {}

    void Write(const IntS& unused);
};

void D96_PB_ABORT::Write(const IntS& unused)
{
    try {
        CSCInstrumentManager::getIMInstance()->stopSequencer();

        UTLDigitalSetupSupport patternSetup(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
        if(patternSetup.Valid()) {
            utl_IPinML iPins = UTL_GetInternalPinML(patternSetup.GetPatternPins());
            iPins.SetFilter(DIGITAL_D96_DRIVER::GetHwAttrFilter());
            const LTXC::Core::Resource &d96Rsrcs(iPins.GetFilteredTesterBusResource());
            if (d96Rsrcs.any()) {
                LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
                LTXC::Core::HWContext::ResourcePusher pushit(hwc, d96Rsrcs);
                checkBurstViolation(hwc);
            }
        }
    }
    UTL_DMD_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
}

// *****************************************************************************
// D96_PB_STARTED Property
// *****************************************************************************
class D96_PB_STARTED : public UTL_PROPERTY_INT_S
{
public:
        D96_PB_STARTED () : UTL_PROPERTY_INT_S(
                        DIGITAL_PR_DT_PB_STARTED,
                        GetUsageFlags(false, true, false, false, false, false, false),
                        -1)
    {}

    void Write(const IntS& burstId);
};

void D96_PB_STARTED::Write(const IntS& burstId)
{
    D96::BURST_SECTION_DATA *bsd = D96::BURST_SECTION_DATA::GetInstance();

    if (UTL_DRIVER_MANAGER::IsExtendedValidation()) {
        UTLDigitalSetupSupport patternSetup(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
        utl_IPinML iPins = UTL_GetInternalPinML(patternSetup.GetPatternPins());
        iPins.SetFilter(DIGITAL_D96_DRIVER::GetHwAttrFilter());
        const LTXC::Core::Resource &d96Rsrcs(iPins.GetFilteredTesterBusResource());
        DMD_Levels_Cache::Instance()->checkVihVilSeparation(iPins);
    }

    D96_Trigger(); // On DMD, masterboard issue the trigger here.
                   // On PHX, only perform all D96 trigger setups. trigger will be issued by global phx driver.
                   //         This is to support testers with other digital boards.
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
    DIGITAL_COLLECT_MODE collectMode = UTLBurstExecSupport(burstId).GetActiveDatalogMode();
    bool scanFailMode = (collectMode == DIGITAL_COLLECT_SCAN) ? true : false;
    int collectSize = UTLBurstExecSupport::GetActiveDatalogSize();
    UTL::PatternSetup patternSetup = RunTime.GetActivePatternSetup();
    bsd->needToCacheFails( collectSize > 0 );
    bsd->savedCollectMode() = collectMode;
    bsd->savedCollectSize() = collectSize;
    bsd->savedSetup() = patternSetup;

    // Initialize datalog cache 
    UTLBurstExecSupport burstSupport(burstId);
    UTLDigitalSliceIter dsIter = burstSupport.GetDigitalSliceIter();
    for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
        const UTL::PinML pins = burstSupport.GetPins(*dsIter);
        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        iPins.SetFilter(DIGITAL_D96_DRIVER::GetHwAttrFilter());
        if (iPins.GetFilteredTesterBusResource().any()) {
            if (scanFailMode)
                UTLDigitalScanFailCache::instance()->GetDriverCache(DIGITAL_D96_DRIVER::Get_DD1096_32_HWType(), *dsIter)->Initialize();
            else
                UTLDigitalDlogCache::instance()->GetDriverCache(DIGITAL_D96_DRIVER::Get_DD1096_32_HWType(), *dsIter)->Initialize();
        }
    }
}

// *****************************************************************************
// D96_PB_SET_EXEC_LAST Property
// *****************************************************************************
class D96_PB_SET_EXEC_LAST : public UTL_PROPERTY_INT_S
{
public:
        D96_PB_SET_EXEC_LAST () : UTL_PROPERTY_INT_S(
                        DIGITAL_PR_DT_PB_SET_EXEC_LAST,
                        GetUsageFlags(false, true, false, false, false, false, false),
                        -1)
    {}

    void Write(const IntS& unused);
    static void SetupBurstRestart();
};

void D96_PB_SET_EXEC_LAST::Write(const IntS& unused)
{
    SetupBurstRestart();
}

void D96_PB_SET_EXEC_LAST::SetupBurstRestart()
{
    // perform low-level preparation to restart the last executed burst
    csc::VecMemAddr startAddr = DMD_PatternExec::getLastBurstStartAddr();
    csc::VecMemAddr captStartAddr = DMD_DigCaptMemMgr::getInstance()->getNextAvailAddr();
    DMD_PatternExec::setStartAddress(startAddr, captStartAddr);
}

//**********************************************************************
//      D96_PB_CACHE_FC
//**********************************************************************
class D96_PB_CACHE_FC: public UTL_PROPERTY_INT_S {
public:

    D96_PB_CACHE_FC () : UTL_PROPERTY_INT_S(
                    DIGITAL_PR_DT_PB_CACHE_FC,
                    GetUsageFlags(false, true, false, false, false, false, false),
                    -1)
        {
            _debugPrint = (getenv("DataCaptureDebug") != NULL);
        }

        void Write(const IntS& unused);

    private:
};

void D96_PB_CACHE_FC::Write(const IntS& unused)
{
    D96::BURST_SECTION_DATA *bsd = D96::BURST_SECTION_DATA::GetInstance();

    if ( bsd->burstDone() && bsd->needToCacheFails() ) {
        if (bsd->savedCollectMode() == DIGITAL_COLLECT_SCAN)
           cacheScanFailCycles( bsd->savedBurstId(), bsd->savedCollectSize());
        else
           cacheFailCycles( bsd->savedBurstId(), bsd->savedCollectMode(), bsd->savedCollectSize());
    }
    bsd->needToCacheFails( false );
}

static void exceptionMessage(std::string &s, const UTLBurstExecSupport &bes)
{
    boost::replace_last(s, "\n", "");
    std::stringstream ss;
    ss << "Internal error in D96_PB_CACHE_FC::Write(): ";
    UTL::StringS name(bes.GetFullName());
    if(name != UTL_VOID)
        ss << "for Burst '" << name << "'";
    ss << std::endl << s;
    s = ss.str().c_str();
}

static void cacheFailCycles(unsigned int burstId, const DigitalCollectModeS& collectMode, const IntS& collectSize )
{
    static bool isSim(LTXC::Core::TesterBus::TesterItf::isSimMode());

    Region_Timer rt( "cacheFailCycles", __FILE__, __LINE__, 0 );
    CSCVFMManager* vfmMgr = CSCVFMManager::getInstance();
    CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
    DMD_PatternAllocator* patAlloc = DMD_PatternAllocator::Instance();

    UTLBurstExecSupport burstSupport(burstId);
    DMD_PatternExec* patExec = DMD_PatExecMgr::Instance()->GetPatternExec(burstId);
    int failDepth = (patExec->isSharedVmcSlotSite()) ? MaxDPIN96RestrictedFailCaptures : (int)collectSize;
    bool overFlowCheck = patExec->needCheckOverflow();
    int overflowCount = (overFlowCheck == true) ? patExec->getCollectedDatalogSize() - 1 : -1;

    try {
        // Set the VFM data source to DCM (not History RAM).  Set the VFM capture depth, which is the
        // maximum number of cycles to be recorded by the VFM software.
        vfmMgr->setCaptureSource(CSC::DMD::DCM);        
        vfmMgr->setCaptureDepth(failDepth); 
        if (_debugPrint) printf("Maximum fail cycles to log = %d\n", (int) failDepth);

        // initialize the Virtual Fail Memory and load it from the DCM hardware capture memory
        vfmMgr->createVFM();
        vfmMgr->retrieveFailMemory();   // only retrieves failing cycle number on 16M boards

        // load the VFM data into the return structure (by site)
        UTLDigitalSliceIter dsIter = burstSupport.GetDigitalSliceIter();
        for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
            UTL::PinML pins = burstSupport.GetPins(*dsIter);
            utl_IPinML iPins = UTL_GetInternalPinML(pins);
            iPins.SetFilter(DIGITAL_D96_DRIVER::GetHwAttrFilter());
            if (iPins.GetFilteredTesterBusResource().empty())
                continue;       // not a D96 slice

            UTLDigitalDlogSliceCache* dlogCache = UTLDigitalDlogCache::instance()->GetDriverCache(DIGITAL_D96_DRIVER::Get_DD1096_32_HWType(), *dsIter);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {

                SITE site = *siteItr;
                int dmdSite = UTL_DMDSites::getDMDSite(*siteItr);

                bool sitePassed = (vfmMgr->getSiteStatus(dmdSite) == CSC::DMD::PASS) ? true : false;
                if (_debugPrint && sitePassed) printf("Site %d: passed\n", site);

                if (sitePassed && isSim) {
                    UTLDigitalDlogSiteCache* dlogSiteCache = dlogCache->GetSiteRecord(site, 0);
                    dlogSiteCache->SetPatternInfo(true, 0, UTL::Pattern(), 0, 1);
                    continue;
                }
                if (sitePassed) {
                    unsigned total_cycles = instrMgr->getTotalCycleCount();
                    unsigned int seq_curr_iptr = instrMgr->getSeqCurrIptr();
                    unsigned int tester_addr_offset = 0;
                    int patLVId = patAlloc->FindPid((unsigned int) seq_curr_iptr-1, tester_addr_offset);
                    DMD_PatternLV* dmdPatLV = DMD_PatternLVManager::Instance()->GetPatternLV(patLVId);
                    int generic_src_addr = dmdPatLV->GetGenericSourceOffset(tester_addr_offset);
                    unsigned int src_addr_offset = (generic_src_addr >= 0) ? generic_src_addr : 0;
                    UTLInstrPatVarSupport instrPatVar(patLVId);
                    UTLPatternSupport passPatSupport = instrPatVar.GetParent();
                    UTLSrcPatVarSupport srcPatVarSupport = passPatSupport.GetSourcePatternVar(*dsIter);
                    UTL::Pattern pass_pat(srcPatVarSupport.GetName().c_str());

                    // store pass info in the per-site datalog cache
                    UTLDigitalDlogSiteCache* dlogSiteCache = dlogCache->GetSiteRecord(site, 0);
                    dlogSiteCache->SetPatternInfo(true, total_cycles, pass_pat, src_addr_offset, 1);

                    if (_debugPrint) {
                        std::cout << "Site " << site << ": passed"
                                  << ", total_cycles " << total_cycles
                                  << ", seq_curr_iptr " << seq_curr_iptr
                                  << ", DMD_PatternExec::getLastBurstStartAddr() " << DMD_PatternExec::getLastBurstStartAddr()
                                  << ", DMD_PatternExec::getLastBurstStopAddr() " << DMD_PatternExec::getLastBurstStopAddr()
                                  << ", tester_addr_offset " << tester_addr_offset
                                  << ", generic_src_addr " << generic_src_addr
                                  << ", src_addr_offset " << src_addr_offset
                                  << ", srcPatVarSupport.GetName() " << srcPatVarSupport.GetName()
                                  << std::endl;
                    }
                    continue;
                }

                CSCVFM* vfm = vfmMgr->getVFM(dmdSite);
                if (!vfm) {
                    continue;
                }
                unsigned failCount = vfm->getFailCount();
                if (_debugPrint) printf("Site %d: failed, Fail Count = %d\n", site, failCount);
                if (failCount > collectSize)
                    failCount = collectSize;
                
                for (unsigned cycIdx = 0; cycIdx < failCount; cycIdx++) {
                    if (cycIdx == overflowCount) {
                        if (overFlowCheck) {
                            dlogCache->SetFailOverflow(site);
                            break;
                        }
                    }
                    UTLDigitalDlogSiteCache* dlogSiteCache = dlogCache->GetSiteRecord(site, cycIdx);
                    // select the fail cycle data to which the following vfm operations apply
                    vfm->setIndex(cycIdx);
                    // get failing cycle number and failing tester vector address
                    csc::CycleCount failCycle;
                    CSCVFMData* failData;
                    vfm->getFailRecord(&failCycle, &failData);
                    csc::VecMemAddr failTesterAddr = failData->getVmemAddr();
                    UTLPatternSupport failPatSupport;
                    UTLSrcPatVarSupport srcPatVarSupport;
                    DMD_PatternLV* dmdPatLV = NULL;
                    int patLVId;
                    unsigned int failSourceAddrOffset = 0;
                    double failTime = 0.0;
                    int scanBit = -1;
                    int scanRegister = 0;

                    if (failTesterAddr == 0xffffffffffffffffLL) { // 16M
                        // The failing tester address is not available because all boards participating in
                        // the burst are 16M, which does not support the DCM feature to capture the vector
                        // address on each failing cycle.  The address must be determined by software.  If
                        // there is at least one 32M board participating in the burst, the failTesterAddr
                        // will not be the maximum value, and a software conversion will not be needed.

                        burstSupport.GetUserInfo(*dsIter, failCycle, failPatSupport, failSourceAddrOffset, failTime, scanBit, scanRegister);
                        srcPatVarSupport = failPatSupport.GetSourcePatternVar(*dsIter);
                        }
                    else { // 32M
                        // get failing pattern and source pattern-relative vector offset
                        unsigned int failTesterAddrOffset = 0;
                        int patLVId = patAlloc->FindPid((unsigned int) failTesterAddr, failTesterAddrOffset);
                        UTLInstrPatVarSupport instrPatVar(patLVId);
                        failPatSupport = instrPatVar.GetParent();
                        srcPatVarSupport = failPatSupport.GetSourcePatternVar(*dsIter);
                        dmdPatLV = DMD_PatternLVManager::Instance()->GetPatternLV(patLVId);
                        int genericSourceAddress = dmdPatLV->GetGenericSourceOffset(failTesterAddrOffset);
                        failSourceAddrOffset = (genericSourceAddress >= 0) ? genericSourceAddress : 0;
                        // Check if scan pattern
                        if (srcPatVarSupport.GetPatternSize(UTL_ScanBlk) > 0) {
                           // If scan pattern then go get information for this fail.  We already know the
                           // ScanRegister - it is genericSourceAddress.
                           burstSupport.GetScanInfo(*dsIter, failCycle, scanBit, scanRegister);
                        }
                    }

                    std::string srcFile("");
                    int sourceLine = 0;
                    srcPatVarSupport.GetFileAndLine(failSourceAddrOffset, srcFile, sourceLine );

                    UTL::Pattern failPat(srcPatVarSupport.GetName().c_str());
                    if (cycIdx == 0) {
                        // cache the first failing cycle count, overwriting the total cycles cached by WaitForBurstDone()
                        burstSupport.SetLastBurstCycleCount(site, failCycle);
                        if (_debugPrint) printf("Site %d: failed, First Failing Cycle = %lu\n", site, failCycle); //SPR 161389
                    }

                    if (UTLBurstExecSupport::GetCaptFirstFailCycle() &&  UTLBurstExecSupport::GetActiveDatalogSize() <= 0)
                        continue;       // No datalog setups to collect data

                    // store fail info in the per-site datalog cache
                    StringS sourceFile(srcFile.c_str());
                    dlogSiteCache->SetPatternInfo(false, failCycle, failPat, failSourceAddrOffset, sourceFile, (unsigned int)sourceLine, 1);
                    if (scanBit > 0) dlogSiteCache->SetScanInfo(scanRegister, scanBit);

                    // if requested, store per-pin pass/fail info in the per-site datalog cache
                    if (collectMode == DIGITAL_COLLECT_PIN_FAILS || collectMode == DIGITAL_COLLECT_ALL_PINS) {

                        if (_debugPrint)
                            printf("  Cycle %lu, Addr 0x%x, Logged Pins:", failCycle, failSourceAddrOffset); //SPR 161389

                        std::vector<csc::SignalID> failSignals;
                        failData->getFailSignals(failSignals);          // from rtom/CSCVFMImpl::getCumulativeFail()
                        unsigned int nFails = failSignals.size();

                        int prntIdx = 0;
                        int pinIdx = 0;
                        for (utl_IPinMLIter piter = iPins.Begin(site); !piter.End(); piter++, pinIdx++) { // walk user pins
                            csc::SignalID userSignalId = UTL_DMDGetSignalID(*piter);
                            bool pinStatus = true;
                            for (unsigned failIdx = 0; failIdx < nFails; failIdx++) { // walk failing pins
                                csc::SignalID failSignalId = failSignals[failIdx];
                                if (userSignalId == failSignalId) { // pin is failing
                                    pinStatus = false;
                                    break;
                                }
                            }
                            // TODO: determine datalog character based on the expected event
                            //       type (edge, window, high, low, etc.) and the pass/fail pin status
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
        // release the VFM memory
        vfmMgr->removeVFM();                                    // from rtom/CSCVFMImpl::acquireFailStatus()
    }
    catch (CSCFatalException &e) {
        std::string s(e.getMessage().c_str());
        exceptionMessage(s, burstSupport);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, s.c_str());
        vfmMgr->removeVFM();
    }
    catch (CSCErrorException &e) {
        std::string s(e.getMessage().c_str());
        exceptionMessage(s, burstSupport);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, s.c_str());
        vfmMgr->removeVFM();
    }
    catch (CSCException &e) {
        std::string s(e.getMessage().c_str());
        exceptionMessage(s, burstSupport);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, s.c_str());
        vfmMgr->removeVFM();
    }
    catch (std::exception &e) {
        std::string s(e.what());
        exceptionMessage(s, burstSupport);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, s.c_str());
        vfmMgr->removeVFM();
    }
}

static void cacheScanFailCycles(unsigned int burstId, int collectSize )
{
    static bool isSim(LTXC::Core::TesterBus::TesterItf::isSimMode());

    Region_Timer rt( "cacheScanFailCycles", __FILE__, __LINE__, 0 );
    CSCVFMManager* vfmMgr = CSCVFMManager::getInstance();
    CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
    DMD_PatternAllocator* patAlloc = DMD_PatternAllocator::Instance();

    UTLBurstExecSupport burstSupport(burstId);
    DMD_PatternExec* patExec = DMD_PatExecMgr::Instance()->GetPatternExec(burstId);
    int failDepth = collectSize;

    try {
        // Set the VFM data source to DCM (not History RAM).  Set the VFM capture depth, which is the
        // maximum number of cycles to be recorded by the VFM software.
        vfmMgr->setCaptureSource(CSC::DMD::DCM);        
        vfmMgr->setCaptureDepth(failDepth);
        if (_debugPrint) printf("Maximum fail cycles to log = %d\n", failDepth);

        // initialize the Virtual Fail Memory and load it from the DCM hardware capture memory
        vfmMgr->createVFM();
        vfmMgr->retrieveFailMemory();   // only retrieves failing cycle number on 16M boards

        // load the VFM data into the return structure (by site)
        UTLDigitalSliceIter dsIter = burstSupport.GetDigitalSliceIter();
        for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
            UTL::PinML pins = burstSupport.GetPins(*dsIter);
            utl_IPinML iPins = UTL_GetInternalPinML(pins);
            iPins.SetFilter(DIGITAL_D96_DRIVER::GetHwAttrFilter());
            if (iPins.GetFilteredTesterBusResource().empty())
                continue;       // not a D96 slice

            UTLDigitalScanFailSliceCache* scanCache = UTLDigitalScanFailCache::instance()->GetDriverCache(DIGITAL_D96_DRIVER::Get_DD1096_32_HWType(), *dsIter);
            scanCache -> SetHWTypes(DIGITAL_D96_DRIVER::GetHwAttrFilter());
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {

                SITE site = *siteItr;
                int dmdSite = UTL_DMDSites::getDMDSite(*siteItr);

                bool sitePassed = (vfmMgr->getSiteStatus(dmdSite) == CSC::DMD::PASS) ? true : false;
                if (_debugPrint && sitePassed) printf("Site %d: passed\n", site);

                if (sitePassed) {
                    scanCache -> AddTotalFails(site, 0);
                    continue;
                }

                CSCVFM* vfm = vfmMgr->getVFM(dmdSite);
                if (!vfm) {
                    continue;
                }
                unsigned failCount = vfm->getFailCount();
                if (_debugPrint) printf("Site %d: failed, Fail Count = %d\n", site, failCount);
                if (failCount > collectSize)
                    failCount = collectSize;
                
                std::map<csc::SignalID, int> signal2Pgid;
                unsigned int total_fails = 0;
                std::vector<unsigned int> failCounts;
                // Build lookup from signalId to pgid for performance reasons
                for (utl_IPinMLIter piter = iPins.Begin(site); !piter.End(); piter++) {
                    csc::SignalID userSignalId = UTL_DMDGetSignalID(*piter);
                    signal2Pgid[userSignalId] = (*piter).GetPgid();
                    // get all fails from pin fail counters
                    instrMgr->getPinFailCntBySite(userSignalId, dmdSite, failCounts);
                    total_fails += failCounts[0];
                }
                scanCache -> AddTotalFails(site, total_fails);

                for (unsigned cycIdx = 0; cycIdx < failCount; cycIdx++) {
                    // select the fail cycle data to which the following vfm operations apply
                    vfm->setIndex(cycIdx);
                    // get failing cycle number and failing tester vector address
                    csc::CycleCount failCycle;
                    CSCVFMData* failData;
                    vfm->getFailRecord(&failCycle, &failData);

                    if (cycIdx == 0) {
                        // cache the first failing cycle count, overwriting the total cycles cached by WaitForBurstDone()
                        burstSupport.SetLastBurstCycleCount(site, failCycle);
                        if (_debugPrint) printf("Site %d: failed, First Failing Cycle = %lu\n", site, failCycle);
                    }

                    if (UTLBurstExecSupport::GetCaptFirstFailCycle() &&  UTLBurstExecSupport::GetActiveDatalogSize() <= 0)
                        continue;       // No datalog setups to collect data

                    std::vector<csc::SignalID> failSignals;
                    failData->getFailSignals(failSignals);          // from rtom/CSCVFMImpl::getCumulativeFail()
                    unsigned int nFails = failSignals.size();
                    for (int ii = 0; ii < nFails; ii++) {
                        if (signal2Pgid.find(failSignals[ii]) != signal2Pgid.end())
                           scanCache -> AddFail(site, failCycle, signal2Pgid[failSignals[ii]]);
                    }

                }
            }
        } 
        // release the VFM memory
        vfmMgr->removeVFM();                                    // from rtom/CSCVFMImpl::acquireFailStatus()
    }
    catch (CSCFatalException &e) {
        std::string s(e.getMessage().c_str());
        exceptionMessage(s, burstSupport);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, s.c_str());
        vfmMgr->removeVFM();
    }
    catch (CSCErrorException &e) {
        std::string s(e.getMessage().c_str());
        exceptionMessage(s, burstSupport);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, s.c_str());
        vfmMgr->removeVFM();
    }
    catch (CSCException &e) {
        std::string s(e.getMessage().c_str());
        exceptionMessage(s, burstSupport);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, s.c_str());
        vfmMgr->removeVFM();
    }
    catch (std::exception &e) {
        std::string s(e.what());
        exceptionMessage(s, burstSupport);
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, s.c_str());
        vfmMgr->removeVFM();
    }
}

// ***************************************************************************** 
// D96_PB_KAP_RES Property
// ***************************************************************************** 

class D96_PB_KAP_RES : public UTL_PROPERTY_STRUCT
{
public:
    D96_PB_KAP_RES () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_PB_KAP_RES,
                        GetUsageFlags(true, false, false, true, false, false, false))
    { /* Intentionally left blank */ }
    
    void Read(UTL_GENERIC_STRUCT& value);
};

void D96_PB_KAP_RES::Read(UTL_GENERIC_STRUCT& value)
{
    UTL_RD_KAP_RESULT_STRUCT& st = (UTL_RD_KAP_RESULT_STRUCT &)value;
    // Note: The following needs to happen only if one or more pins falls on D96
    //       If there no pins for D96 type driver, it should NOT submit any result.
    UTLBurstExecSupport ActBurstSupport(UTLBurstExecSupport::GetActiveBurstId());
    const UTL::PinML burstPins = ActBurstSupport.GetPins();
    if (burstPins.ValidGroup() == false)
        return;
    utl_IPinML iBurstPins = UTL_GetInternalPinML(burstPins);
    iBurstPins.SetFilter (DIGITAL_D96_DRIVER::GetHwAttrFilter());
    utl_IPinMLIter iBurstPinIter = iBurstPins.Begin(NO_SITES);
    if (!iBurstPinIter.End()) {
       UTL_DT_RD_KAP_RESULT_STRUCT& dt_result = st.GetResultStruct(DIGITAL_D96_DRIVER::GetDriver());
       dt_result.Result = false;
    } // if (!iBurstPinIter.End())
}

// ***************************************************************************** 
// D96_PB_PAT_RES Property
// ***************************************************************************** 

class D96_PB_PAT_RES : public UTL_PROPERTY_STRUCT
{
public:
    D96_PB_PAT_RES () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_PB_PAT_RES,
                        GetUsageFlags(true, false, false, true, false, false, false))
    { /* Intentionally left blank */ }
    
    void Read(UTL_GENERIC_STRUCT& value);
};

void D96_PB_PAT_RES::Read(UTL_GENERIC_STRUCT& value)
{
    UTL_RD_PAT_RESULT_STRUCT& st = (UTL_RD_PAT_RESULT_STRUCT &)value;
    // Note: The following needs to happen only if one or more pins falls on D96
    //       If there no pins for D96 type driver, it should NOT submit any result.
    UTLBurstExecSupport ActBurstSupport(UTLBurstExecSupport::GetActiveBurstId());

    const UTL::PinML burstPins = ActBurstSupport.GetPins();
    if (burstPins.ValidGroup() == false)
        return;
    utl_IPinML iBurstPins = UTL_GetInternalPinML(burstPins);
    iBurstPins.SetFilter (DIGITAL_D96_DRIVER::GetHwAttrFilter());
    utl_IPinMLIter iBurstPinIter = iBurstPins.Begin(NO_SITES);
    if (!iBurstPinIter.End()) {
       UTL_DT_RD_PAT_RESULT_STRUCT& dt_result = st.GetResultStruct(DIGITAL_D96_DRIVER::GetDriver());
       dt_result.Result = TM_NOTEST;
       try {
           D96::BURST_SECTION_DATA *bsd = D96::BURST_SECTION_DATA::GetInstance();
           if (bsd->burstDone()) {
               if (bsd->timeoutOccurred())
                   dt_result.Result = TM_TIMEOUT;
               else if (!bsd->burstStarted())
                   dt_result.Result = TM_FAIL;
               else if (bsd->resultValid()) {
                   int hwType = DIGITAL_D96_DRIVER::Get_DD1096_32_HWType();
                   //  csc::SignalID signalID = UTL_DMDGetSignalID(iCarePins, hwType);
                   csc::SignalID signalID = UTL_DMDGetSignalID(iBurstPins, hwType);

                   CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();

                   LTXC::Cosmos::BitMask failSitesMT;
                   CSCInstrumentType::ThreadTable threadedReader;
                   instrMgr->getInstrumentTypePtr(csc::keInstrumentType_DPin96)->initBurstResultReaderMT(signalID, threadedReader);
                   {
                       Region_Timer rt("D96_PB_PAT_RES::Read - getBurstResultMT()", __FILE__, __LINE__, 0);
                       for (CSCInstrumentType::ThreadTable::const_iterator itr(threadedReader.begin()), etr(threadedReader.end()); itr != etr; ++itr) {
                         (*itr)->getBurstResultMT(signalID, failSitesMT);
                       }
                   }

                   // retrieve per-site pass/fail status, examining fail counts only on the strobed care pins
                   for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                       int dmdSite = UTL_DMDSites::getDMDSite(*siteItr);
                       dt_result.Result[*siteItr] = (failSitesMT[dmdSite] ? TM_FAIL : TM_PASS);
                   }
               }
           }
       }
       UTL_DMD_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
    } // if (!iBurstPinIter.End())
}

// ***************************************************************************** 
// D96_PB_PAT_STAT Property
// ***************************************************************************** 

class D96_PB_PAT_STAT : public UTL_PROPERTY_STRUCT
{
public:
    D96_PB_PAT_STAT () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_PB_PAT_STAT,
                        GetUsageFlags(true, false, false, true, false, false, false))
    { /* Intentionally left blank */ }

    void Read(UTL_GENERIC_STRUCT& value);
};

// ReadPatternStatus(SimulatedValue)
void D96_PB_PAT_STAT::Read(UTL_GENERIC_STRUCT& value)
{
    UTL_RD_PAT_STATUS_STRUCT& st = (UTL_RD_PAT_STATUS_STRUCT &)value;
    UTLBurstExecSupport ActBurstSupport(UTLBurstExecSupport::GetActiveBurstId());
    UTLDigitalSliceIter slice_iter(ActBurstSupport);
    UTL_DT_RD_PAT_STATUS_STRUCT& dt_status = st.GetResultStruct(DIGITAL_D96_DRIVER::GetDriver());
    dt_status.Status.Resize(slice_iter.GetNumSlices(), UTL_VOID);
    for (slice_iter.Begin(DIGITAL_D96_DRIVER::GetHwAttrFilter()); !slice_iter.End(); ++slice_iter) {
        const UTL::PinML burstPins = ActBurstSupport.GetPins(*slice_iter);
        if (burstPins.ValidGroup() == false)
            continue;
        int slice_index = (*slice_iter).GetSliceIndex();
        utl_IPinML iBurstPins = UTL_GetInternalPinML(burstPins);
        iBurstPins.SetFilter (DIGITAL_D96_DRIVER::GetHwAttrFilter());
        utl_IPinMLIter iBurstPinIter = iBurstPins.Begin(NO_SITES);
        // The following needs to happen only if one or more pins falls on D96
        // If there no pins for D96 type driver, it should NOT submit any status.
        if (!iBurstPinIter.End()) {
            dt_status.Status[slice_index] = DIGITAL_PATTERN_IDLE;

            try {
                D96::BURST_SECTION_DATA *bsd = D96::BURST_SECTION_DATA::GetInstance();
                bool burstRunning = false;
                CSCInstrumentManager::getIMInstance()->getSeqRunStatus(burstRunning);
                bsd->burstDone( !burstRunning );

                // The global digital driver initializes "value" to DIGITAL_PATTERN_IDLE.  If a type driver has boards
                // still running, change the value to DIGITAL_PATTERN_RUNNING.
                // TODO: add support for unique status per site
                if (burstRunning)
                    dt_status.Status[slice_index] = DIGITAL_PATTERN_RUNNING;
            }
            UTL_DMD_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
        } // if (!iBurstPinIter.End())
    }
}

// ***************************************************************************** 
// D96_PB_PAT_PIN_FAILS Property
// ***************************************************************************** 

class D96_PB_PAT_PIN_FAILS : public UTL_PROPERTY_STRUCT
{
public:
    D96_PB_PAT_PIN_FAILS () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_PB_PAT_PIN_FAILS,
                        GetUsageFlags(false, true, false, true, false, false, false))
    {}

    void Write(const UTL_GENERIC_STRUCT & value);
};

// ReadPatternPinFailCounts(Pins, SimulatedValue)
void D96_PB_PAT_PIN_FAILS::Write(const UTL_GENERIC_STRUCT & value)
{
    UTL_PinFailCountStruct* pValue((UTL_PinFailCountStruct*) &value);
    try {
        D96::BURST_SECTION_DATA *bsd = D96::BURST_SECTION_DATA::GetInstance();
        if (bsd->burstDone()) {
            CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();

            // constrain pins to D96 pins
            utl_IPinML iPins = UTL_GetInternalPinML(pValue->Pins);
            // get fail counts per-site, per-pin
            iPins.SetFilter(DIGITAL_D96_DRIVER::GetHwAttrFilter());
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                int dmdSite = UTL_DMDSites::getDMDSite(*siteItr);
                int pinIdx = 0;
                for (utl_IPinMLIter piter = iPins.Begin(*siteItr); !piter.End(); piter++, pinIdx++) {
                    csc::SignalID sigId = UTL_DMDGetSignalID(*piter);
                    pValue->Result[*siteItr][pinIdx] = instrMgr->getPinFailCounter(dmdSite, sigId);
                }
            }
        }
    }
    UTL_DMD_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
}

// ***************************************************************************** 
// D96_BURST_TASK (DIGITAL_PR_DT_BURST_TASK) Property
// PatternBurst Task property; multiple tasks can be performed using this property.
//                             The task performed is controlled by the property
//                             struct 'Task' enumerated value.

class D96_BURST_TASK : public UTL_PROPERTY_STRUCT
{
public:
    D96_BURST_TASK() :
        UTL_PROPERTY_STRUCT(DIGITAL_PR_DT_BURST_TASK, GetUsageFlags(false, true, false, true, false, true, false))
    {
    }       
    void Write(const UTL_GENERIC_STRUCT& value);
};

void D96_BURST_TASK::Write(const UTL_GENERIC_STRUCT& value)
{
    UTL_PAT_BURST_STRUCT& st = (UTL_PAT_BURST_STRUCT&) value;
    DMD_PatternExec* patExec = DMD_PatExecMgr::Instance()->GetPatternExec(st.BurstId);

    UTLBurstExecSupport peAccess(st.BurstId);
    PinML burstPins = peAccess.GetPins();
    utl_IPinML burstIpins = UTL_GetInternalPinML(burstPins);
    burstIpins.SetFilter(DIGITAL_D96_DRIVER::GetHwAttrFilter());
    const LTXC::Core::Resource &d96Rsrcs(burstIpins.GetFilteredTesterBusResource());
    if (d96Rsrcs.empty() == true)  return;  // no pins for D96

    switch (st.Task) {
        case UTL_PAT_BURST_EVALUATE:
            st.Result &= patExec->Evaluate();
            break;
        case UTL_PAT_BURST_ALLOCATE:
            // Not used for D96
            break;
        case UTL_PAT_BURST_EXECPREP:
            //st.Result &= patExec->ExecPrep();
            break;
        case UTL_PAT_BURST_EXECUTE:
            st.Result &= patExec->Execute();
            break;
        case UTL_PAT_BURST_DEBUG:
            patExec->DebugDump(st.File, st.Indent);
            break;
        default: break;
    }
}

// ***************************************************************************** 
// ***************************************************************************** 

void DIGITAL_D96_DRIVER::SetupBurstRestart()
{
    D96_PB_SET_EXEC_LAST::SetupBurstRestart();
}

void DIGITAL_D96_DRIVER::InitializeBurst()
{
    pMan = GetPropertyManager();

    RegisterProperty (new D96_PB_WAIT_DONE ());
    RegisterProperty (new D96_PB_SET_JSRI ());
    RegisterProperty (new D96_PB_ABORT ());
    RegisterProperty (new D96_PB_STARTED ());
    RegisterProperty (new D96_PB_SET_EXEC_LAST ());
    RegisterProperty (new D96_PB_CACHE_FC ());
    RegisterProperty (new D96_PB_KAP_RES ());
    RegisterProperty (new D96_PB_PAT_RES ());
    RegisterProperty (new D96_PB_PAT_STAT ());
    RegisterProperty (new D96_PB_PAT_PIN_FAILS ());
    RegisterProperty (new D96_BURST_TASK ());
}


D96::BURST_SECTION_DATA *D96::BURST_SECTION_DATA::GetInstance()
{
    // This is thread safe.
    static D96::BURST_SECTION_DATA *_instance = new D96::BURST_SECTION_DATA();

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

