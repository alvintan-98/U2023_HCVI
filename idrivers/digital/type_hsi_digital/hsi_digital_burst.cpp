// ************************************+**************************************** 
// HSI_digital_burst.cpp
// This is the physical driver for the burst syntax of the DPIN96 digital type. 
// ***************************************************************************** 

#define TPA 1   // required to pick up definition of evReg
#include "hsi_digital.h"
#include <dev/UTLDigitalSupport.h>
#include "UTL_CosmosExceptions.h"

// #include <HSI_BurstLoader.h>

#include "HSI_Pattern.h"
#include "HSI_PatternExec.h"
#include "HSI_BurstLoader.h"
#include "manager/TesterBusIf.h"
#include "UTLDigitalSupport.h"
#include "UTLPatSetupSupport.h"

#include "testerbus/resource/SiteHelper.h"
#include "testerbus/resource/SiteRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include <Profiler/Region_Timer.hxx>

#include "config/phx_hsi1x/HeliosGlobals.h"
#include "XDB/Phoenix/derived/registers/PHX_HSI2x.h"
#include "HSI_burst_section_data.h"

// #include "HSIModesCache.h"
// #include "HSI_support/HSIDigitalSupport.h"

static UTL_PROPERTY_MANAGER *pMan = NULL;
extern "C" UTL_DRIVER *get_type_hsi_digital_driver_instance();  // defined in type_hsi_digital.cpp
// void cacheFailCycles(unsigned int burstId, const DigitalCollectModeS& collectMode, const IntS& collectSize);

static bool _debugPrint = false;
static StringS activeDigBurst;

using namespace LTXC;
using namespace LTXC::PHX_HSI2x::SEG1::HS2;  // derived registers
// typedef std::vector<Core::HwStatus::ItemPtr> HwStatusItems;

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

#if MAKE_HSI_DIGITAL
static bool HSI_BurstIsRunning(HSI_PatternExec &patExec)
{
    bool status = false;
    UTLDigitalSetupSupport patternSetup(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
    if(!patternSetup.Valid()) return status;
    utl_IPinML iPins = UTL_GetInternalPinML(patternSetup.GetPatternPins());
    iPins.SetFilter(HSI_DIGITAL_DRIVER::GetHSIHWAttrFilter());
    const Core::Resource &hsiRsrcs(iPins.GetFilteredTesterBusResource());
    if (hsiRsrcs.empty()) return status;
    HSI_PatSeqHwAccess seqAccess;
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    for (Core::SegmentRsrcIter segItr(hsiRsrcs); !segItr.atEnd() && !status; ++segItr) {
        Core::HWContext::ResourcePusher pushit(hwc, *segItr);
        if (seqAccess.isSeqRunning(hwc)) {
            status = true;
        }
    }
    if (status) {  // burst is running
        const char *hsiHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(HSI_DIGITAL_DRIVER::Get_HSI_HWType());
        std::stringstream errMsg;
        errMsg << "For digital type \"" << hsiHWType << "\" new pattern burst can only be started from an idle or keep alive state. " 
               << "Detected pattern sub-system in busy state. "
               << "Pattern burst \"" << (const char *)(patExec.GetBurstExecSupport().GetFullName()) << "\" will not be started.";
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errMsg.str().c_str(),  NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    return status;
}
#endif // MAKE_HSI_DIGITAL



// ***************************************************************************** 
// ***************************************************************************** 

// ***************************************************************************** 
// HSI_PB_WAIT_DONE Property
// ***************************************************************************** 
class HSI_PB_WAIT_DONE : public UTL_PROPERTY_STRUCT
{
public:
    HSI_PB_WAIT_DONE () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_PB_WAIT_DONE,
                        GetUsageFlags(false, true, false, false, false, false, false))
    {}

    void Write(const UTL_GENERIC_STRUCT & value);
};

void HSI_PB_WAIT_DONE::Write(const UTL_GENERIC_STRUCT& value)
{
    try {
        // constrain resources to HSI channels in the current PatternSetup (across all domains/slices)
        UTLDigitalSetupSupport patternSetup(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
        if(!patternSetup.Valid()) return;
        utl_IPinML iPins = UTL_GetInternalPinML(patternSetup.GetPatternPins());
        iPins.SetFilter(HSI_DIGITAL_DRIVER::GetHSIHWAttrFilter());
        const Core::Resource &hsiRsrcs(iPins.GetFilteredTesterBusResource());

        if (hsiRsrcs.any()) {
            UTL_WAIT_FOR_BURST_DONE_STRUCT& st = (UTL_WAIT_FOR_BURST_DONE_STRUCT&) value;
            bool burstDone = true;
            UTL_BOOL_RESULTS_STRUCT& dt_res = st.GetResultStruct(HSI_DIGITAL_DRIVER::GetDriver());
            dt_res.SetResult(burstDone);
        }
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
}

// *****************************************************************************
// HSI_PB_SET_JSRI Property
// *****************************************************************************
class HSI_PB_SET_JSRI : public UTL_PROPERTY_INT_M
{
public:
        HSI_PB_SET_JSRI () : UTL_PROPERTY_INT_M(
                        DIGITAL_PR_DT_PB_SET_JSRI,
                        GetUsageFlags(false, true, false, false, false, false, false),
                        -1)
    {}

    void Write(const IntM& unused);
    
};

void HSI_PB_SET_JSRI::Write(const IntM& unused)
{
    // Intentionally left blank
}

// *****************************************************************************
// HSI_PB_ABORT Property
// *****************************************************************************
class HSI_PB_ABORT : public UTL_PROPERTY_INT_S
{
public:
    HSI_PB_ABORT () : UTL_PROPERTY_INT_S(
                        DIGITAL_PR_DT_PB_ABORT,
                        GetUsageFlags(false, true, false, false, false, false, false),
                        -1)
    {}

    void Write(const IntS& unused);
};

void HSI_PB_ABORT::Write(const IntS& unused)
{
    UTLDigitalSetupSupport patternSetup(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
    if(!patternSetup.Valid()) return;
    utl_IPinML iPins = UTL_GetInternalPinML(patternSetup.GetPatternPins());
    iPins.SetFilter(HSI_DIGITAL_DRIVER::GetHSIHWAttrFilter());
    const Core::Resource &hsiRsrcs(iPins.GetFilteredTesterBusResource());
    if (hsiRsrcs.empty())
        return;

    UTL_PROPERTY_MANAGER *SerdesPMan = HSI_BurstLoader::GetSerderPropertyManager();

    UTLBurstExecSupport peAccess(UTLBurstExecSupport::GetActiveBurstId());
    StringS sequenceName = peAccess.GetFullName();

    UTL_SERDES_SEQUENCER_CNTRL_STRUCT stSelect(UTL_SERDES_SEQUENCER_DIG_STOP_TASK, sequenceName);
    SerdesPMan->WriteProperty(UTL_SERDES_PR_SEQUENCER_CONTROL, stSelect);
    activeDigBurst = UTL_VOID;

}



class HSI_PB_SET_EXEC_LAST : public UTL_PROPERTY_INT_S
{
public:
    HSI_PB_SET_EXEC_LAST () : UTL_PROPERTY_INT_S(
                        DIGITAL_PR_DT_PB_SET_EXEC_LAST,
                        GetUsageFlags(false, true, false, false, false, false, false),
                        -1)
    {}

    void Write(const IntS& unused);
};

void HSI_PB_SET_EXEC_LAST::Write(const IntS& unused)
{
    try {
#if MAKE_HSI_DIGITAL
        //        HSI_TesterBusTracer TraceScope(HSI_TesterBusTracer::PB_Execute);
        // constrain resources to HSI channels in the current PatternSetup (across all domains/slices)
        UTLDigitalSetupSupport patternSetup(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
        if(!patternSetup.Valid()) return;
        utl_IPinML iPins = UTL_GetInternalPinML(patternSetup.GetPatternPins());
        iPins.SetFilter(HSI_DIGITAL_DRIVER::GetHSIHWAttrFilter());
        const Core::Resource &hsiRsrcs(iPins.GetFilteredTesterBusResource());
        if (hsiRsrcs.empty())
            return;

        Core::HWContext& hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::HWContext::ResourcePusher pushit(hwc, hsiRsrcs); 
        UTLBurstExecSupport peAccess(UTLBurstExecSupport::GetActiveBurstId());
        if (!peAccess.Valid())
            return;
        bool hasHardwareMultisite = peAccess.HasHardwareMultisite();
        if (hasHardwareMultisite)
            HSI_DoStart(hwc);  // Start pattern only for the current ActiveSites
        else {
            // Start pattern only for all the LoadedSites
            LTXC::Core::SiteHelper siteHelper;
            siteHelper.changeSites(LTXC::Core::ResourceManager::Reference().getLoadedSites());
            HSI_DoStart(hwc);
        }
#endif // MAKE_HSI_DIGITAL
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
}

// ***************************************************************************** 
// HSI_PB_PAT_RES Property
// ***************************************************************************** 

class HSI_PB_PAT_RES : public UTL_PROPERTY_STRUCT
{
public:
    HSI_PB_PAT_RES () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_PB_PAT_RES,
                        GetUsageFlags(true, false, false, true, false, false, false))
    {}
    
    void Read(UTL_GENERIC_STRUCT& value);
};

void HSI_PB_PAT_RES::Read(UTL_GENERIC_STRUCT& value)
{
    UTL_RD_PAT_RESULT_STRUCT& st = (UTL_RD_PAT_RESULT_STRUCT &)value;
    UTL_DT_RD_PAT_RESULT_STRUCT& dt_result = st.GetResultStruct(get_type_hsi_digital_driver_instance());
    dt_result.Result = TM_PASS;
}

// ***************************************************************************** 
// HSI_PB_PAT_STAT Property
// ***************************************************************************** 

class HSI_PB_PAT_STAT : public UTL_PROPERTY_STRUCT
{
public:
    HSI_PB_PAT_STAT () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_PB_PAT_STAT,
                        GetUsageFlags(true, false, false, true, false, false, false))
    {}

    void Read(UTL_GENERIC_STRUCT& value);
};

// ReadPatternStatus(SimulatedValue)
void HSI_PB_PAT_STAT::Read(UTL_GENERIC_STRUCT& value)
{

    UTL_RD_PAT_STATUS_STRUCT& st = (UTL_RD_PAT_STATUS_STRUCT &)value;
    UTLDigitalSetupSupport patternSetup(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
    UTLDigitalSliceIter slice_iter(patternSetup);
    UTL_DT_RD_PAT_STATUS_STRUCT& dt_status = st.GetResultStruct(HSI_DIGITAL_DRIVER::GetDriver());
    dt_status.Status.Resize(slice_iter.GetNumSlices(), UTL_VOID);
    for (slice_iter.Begin(HSI_DIGITAL_DRIVER::GetHSIHWAttrFilter()); !slice_iter.End(); ++slice_iter) {
        const UTL::PinML burstPins = patternSetup.GetPins(*slice_iter);
        if (burstPins.ValidGroup() == false)
            continue;
        int slice_index = (*slice_iter).GetSliceIndex();
        utl_IPinML iBurstPins = UTL_GetInternalPinML(burstPins);
        iBurstPins.SetFilter(HSI_DIGITAL_DRIVER::GetHSIHWAttrFilter());
        utl_IPinMLIter iBurstPinIter = iBurstPins.Begin(NO_SITES);
        // The following needs to happen only if one or more pins fails on HSI
        // If there no pins for HSI type driver, it should NOT submit any status.
        if (!iBurstPinIter.End()) {
            // make sure the result does not affect the merge result (HSI does not contribute to result)
            dt_status.Status[slice_index] = UTL_VOID;
        }
    } // if (!iBurstPinIter.End())
}

// ***************************************************************************** 
// HSI_PB_PAT_PIN_FAILS Property
// ***************************************************************************** 

class HSI_PB_PAT_PIN_FAILS : public UTL_PROPERTY_STRUCT
{
public:
    HSI_PB_PAT_PIN_FAILS () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_PB_PAT_PIN_FAILS,
                        GetUsageFlags(false, true, false, true, false, false, false))
    {}

    void Write(const UTL_GENERIC_STRUCT & value);
};

// ReadPatternPinFailCounts(Pins, SimulatedValue)
void HSI_PB_PAT_PIN_FAILS::Write(const UTL_GENERIC_STRUCT & value)
{
}


// ***************************************************************************** 
// HSI_CF_EXEC Property
// ***************************************************************************** 

class HSI_CF_EXEC : public UTL_PROPERTY_STRUCT
{
public:
    HSI_CF_EXEC () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_CF_EXEC,
                        GetUsageFlags(true, false, false, true, false, false, false))
    {
    }
    
    void Read(UTL_GENERIC_STRUCT & value);
private:
};

void HSI_CF_EXEC::Read(UTL_GENERIC_STRUCT & value)
{
    UTL_DTCaptureFailsStruct& Data = (UTL_DTCaptureFailsStruct &)value;
    std::map<UTL_DRIVER*, UTL_DTCaptureFailsResStruct> &resmap = Data.GetResultStructMap();
    UTL_DTCaptureFailsResStruct &res = resmap[HSI_DIGITAL_DRIVER::GetDriver()];

    if (res.Done == false) {		// if Done we NOP
        int nslices = Data.ValidSlice.size();
        int si = 0;

        try {
            // if the Phase is 0 we save and setup the tester, if the phase is < 0 we restore
            if (Data.Phase > 0) {	// everything else we collect results and then setup the next execution
                // retrieve DCM captured cycles into the return structure
                if (res.Fails == NULL) {
                    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "NULL Fails structure passed to GX CaptureFails driver.", NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return;
                }

                (*res.Fails).clear();
                (*res.Fails).resize(nslices);
                res.Done = true;
            }
        }
        UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
    }
}



// ***************************************************************************** 
// HSI_BURST_TASK (DIGITAL_PR_DT_BURST_TASK) Property
// HSI_PB_STARTED Property
// TestPattern()
// *****************************************************************************
class HSI_PB_STARTED : public UTL_PROPERTY_INT_S
{
public:
        HSI_PB_STARTED () : UTL_PROPERTY_INT_S(
                        DIGITAL_PR_DT_PB_STARTED,
                        GetUsageFlags(false, true, false, false, false, false, false),
                        -1)
    {}

    void Write(const IntS& burstId);
};


void HSI_PB_STARTED::Write(const IntS& burstId)
{
    //    HSI_TesterBusTracer TraceScope(HSI_TesterBusTracer::PB_Execute);
    Region_Timer rt("HSI_PB_STARTED::Write()", __FILE__, __LINE__, 0);

    int burstid = (int) burstId;                
    if (burstid == -1) 
        burstid = UTLBurstExecSupport::GetActiveBurstId();


    UTLBurstExecSupport peAccess(burstid);
    PinML burstPins = peAccess.GetPins();
    utl_IPinML burstIPins = UTL_GetInternalPinML(burstPins);
    burstIPins.SetFilter(HSI_DIGITAL_DRIVER::GetHSIHWAttrFilter());
    const Core::Resource &myRsrcs(burstIPins.GetFilteredTesterBusResource());
    if (myRsrcs.empty()) return; // only process slices that apply to HSI pins

    HSI::BURST_SECTION_DATA *bsd = HSI::BURST_SECTION_DATA::GetInstance();
    bool started = true;
    bsd->init(false, started);
        
    UTLBurstExecSupport ActBurstSupport(burstId);
    StringS sequenceName = (ActBurstSupport.Valid()) ? ActBurstSupport.GetFullName() : UTL_VOID;
    if (sequenceName != UTL_VOID)
        activeDigBurst = sequenceName;
    else
        sequenceName = activeDigBurst;

    const char* seqName = (const char*) sequenceName;
    if (sequenceName == UTL_VOID || (seqName == NULL) || (strcmp(seqName,"") == 0))
        return;
        
    UTL_PROPERTY_MANAGER *SerdesPMan = HSI_BurstLoader::GetSerderPropertyManager();
    BoolS hwTrig = true;  

    // Need to prepare the sequence to make sure the sequence image is loaded before we
    // run the pattern. First select the sequence then call prepareSeqeuence. The prepare
    // should only load the sequence data because the patterns have already been loaded.
    UTL_SERDES_SEQUENCER_CNTRL_STRUCT stSelect(UTL_SERDES_SEQUENCE_DIG_SELECT_TASK, sequenceName);
    SerdesPMan->WriteProperty(UTL_SERDES_PR_SEQUENCER_CONTROL, stSelect);

    // load the sequence image before running the pattern (does not load patterns, they were loaded by HSI_PatternExec::Execute
    UTL_SERDES_SEQUENCER_CNTRL_STRUCT stPrepare(UTL_SERDES_SEQUENCE_DIG_LOAD_TASK, sequenceName);
    SerdesPMan->WriteProperty(UTL_SERDES_PR_SEQUENCER_CONTROL, stPrepare);

    // setup to execute the pattern
    UTL_SERDES_SEQUENCER_CNTRL_STRUCT st(UTL_SERDES_SEQUENCER_DIG_START_TASK, sequenceName, hwTrig);
    SerdesPMan->WriteProperty(UTL_SERDES_PR_SEQUENCER_CONTROL, st);
    
    utl_IPinMLIter pinItr;
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    for (pinItr = burstIPins.Begin(); !pinItr.End(); ++pinItr) {        
        reg.setResource(pinItr->GetTesterBusResourceItem());
        int val = (TRIG_CSR_PSTART_EN_1_WE | TRIG_CSR_PSTART_EN_1 |  // Enable pattern start on event out 1
                   TRIG_CSR_ARM_1_WE       |  TRIG_CSR_ARM_1 |
                   TRIG_CSR_TRIG_SEL_1_WE  | TRIG_CSR_TRIG_SEL_1 ); 

        reg.write(TRIG_CSR, val);    
    }    
   
    bsd->resultValid( true );

    // Save current values that may be needed later to datalog this burst.
    // Concurrent Test may change these "active" values so they are referencing a different
    // burst setup by the time datalogging is performed.
    DIGITAL_COLLECT_MODE collectMode = UTLBurstExecSupport(burstId).GetActiveDatalogMode();
    int collectSize = UTLBurstExecSupport::GetActiveDatalogSize();
    UTL::PatternSetup patternSetup = RunTime.GetActivePatternSetup();
    bsd->savedCollectMode() = collectMode;
    bsd->savedCollectSize() = collectSize;
}

//**********************************************************************
//      HSI_PB_CACHE_FC
//**********************************************************************
class HSI_PB_CACHE_FC: public UTL_PROPERTY_INT_S {
public:

    HSI_PB_CACHE_FC () : UTL_PROPERTY_INT_S(
                    DIGITAL_PR_DT_PB_CACHE_FC,
                    GetUsageFlags(false, true, false, false, false, false, false),
                    -1)
        {
            _debugPrint = (getenv("DataCaptureDebug") != NULL);
        }

        void Write(const IntS& unused);

    private:
};

void cacheFailCycles(unsigned int burstId, const DigitalCollectModeS& collectMode, const IntS& burstCollectSize )
{

    // NOTE: in HSI datalog returns pass for all pins (it is drive only, this will create on passing
    // datalog record for all pins.
    Region_Timer rt( "cacheFailCycles_HSI", __FILE__, __LINE__, 0 );
    UTLBurstExecSupport peAccess(burstId);
    const unsigned int maxDatalogSize = 1024;

    try {
        int hwType = HSI_DIGITAL_DRIVER::Get_HSI_HWType();

        HSI_PatternExec &patExec = HSI_PatternExecMgr::getInstance()->getPatternExec(burstId);

        int dsIdx = 0;
        UTLDigitalSliceIter dsIter = peAccess.GetDigitalSliceIter();
        for (dsIter.Begin(HSI_DIGITAL_DRIVER::GetHSIHWAttrFilter()); !dsIter.End(); ++dsIter, ++dsIdx) {

            UTLDigitalDlogSliceCache* dlogCache = UTLDigitalDlogCache::instance()->GetDriverCache(hwType, *dsIter);
            UTL::PinML pins = peAccess.GetPins(*dsIter);
            utl_IPinML iPins = UTL_GetInternalPinML(pins);
            iPins.SetFilter(HSI_DIGITAL_DRIVER::GetHSIHWAttrFilter());
            const Core::Resource &myRsrcs(iPins.GetFilteredTesterBusResource());
            if (myRsrcs.empty()) continue; // only process slices that apply to HSI pins
            unsigned int nPins = iPins.GetNumPins();

            Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
            Core::SegmentRsrcIter segItr(myRsrcs);
            Core::HWContext::ResourcePusher pushit(hwc, *segItr);
          
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                SITE site = *siteItr;
                {
                    unsigned int totalCycles = patExec.GetBurstCount(iPins);
                    std::string patName;
                    unsigned int curVectorOffset = patExec.GetBurstLastVecOffset(iPins, patName);
                    //                    totalCycles = 0;
                    //                    curVectorOffset = 0;

                    bool isPass = true;
                    UTL::Pattern passPat(patName.c_str());
                    UTLDigitalDlogSiteCache* dlogSiteCache = dlogCache->GetSiteRecord(site, 0);
                    dlogSiteCache->SetPatternInfo(isPass, totalCycles, passPat, curVectorOffset, (*dsIter).GetDataRatio() ); 

                    if (_debugPrint) {
                        printf("Site %d: passed, Total Cycles = %d\n", site, totalCycles);
                    }
                    continue;
                }
            } // for (SiteIter siteItr = ActiveSites.Begin() ....
        }
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
}

void HSI_PB_CACHE_FC::Write(const IntS& unused)
{
    HSI::BURST_SECTION_DATA *bsd = HSI::BURST_SECTION_DATA::GetInstance();

    if (bsd->savedCollectSize() > 0 )
    {
        // Initialize datalog cache
        UTLDigitalSliceIter dsIter = UTLBurstExecSupport(UTLBurstExecSupport::GetActiveBurstId()).GetDigitalSliceIter();
        for (dsIter.Begin(HSI_DIGITAL_DRIVER::GetHSIHWAttrFilter()); !dsIter.End(); ++dsIter)
            {
                UTLDigitalDlogCache::instance()->GetDriverCache( HSI_DIGITAL_DRIVER::Get_HSI_HWType(), *dsIter)->Initialize();
            }
        cacheFailCycles( UTLBurstExecSupport::GetActiveBurstId(), bsd->savedCollectMode(), bsd->savedCollectSize());
    }
}



// *****************************************************************************
// PatternBurst Task property; multiple tasks can be performed using this property.
//                             The task performed is controlled by the property
//                             struct 'Task' enumerated value.

class HSI_BURST_TASK : public UTL_PROPERTY_STRUCT
{
public:
    HSI_BURST_TASK() :
        UTL_PROPERTY_STRUCT(DIGITAL_PR_DT_BURST_TASK, GetUsageFlags(false, true, false, true, false, true, false))
    {
    }       
    void Write(const UTL_GENERIC_STRUCT& value);
};

void HSI_BURST_TASK::Write(const UTL_GENERIC_STRUCT& value)
{
    UTL_PAT_BURST_STRUCT& st = (UTL_PAT_BURST_STRUCT&) value;
    HSI::BURST_SECTION_DATA *bsd = HSI::BURST_SECTION_DATA::GetInstance();
    HSI_PatternExec &patExec = HSI_PatternExecMgr::getInstance()->getPatternExec(st.BurstId);
    UTLBurstExecSupport peAccess(st.BurstId);
    PinML burstPins = peAccess.GetPins();
    utl_IPinML burstIPins = UTL_GetInternalPinML(burstPins);
    burstIPins.SetFilter(HSI_DIGITAL_DRIVER::GetHSIHWAttrFilter());
    const Core::Resource &myRsrcs(burstIPins.GetFilteredTesterBusResource());
    if (myRsrcs.empty()) return; // only process slices that apply to HSI pins


    switch (st.Task) {
        case UTL_PAT_BURST_EVALUATE:
            st.Result &= patExec.Evaluate();
            break;
        case UTL_PAT_BURST_ALLOCATE:
            st.Result &= patExec.Allocate();
            break;
        case UTL_PAT_BURST_EXECPREP:
            //            st.Result &= patExec.ExecPrep();
            break;
        case UTL_PAT_BURST_DEBUG:
            patExec.debugDump(st.File, st.Indent);
            break;
        case UTL_PAT_BURST_EXECUTE: 
        {
            // load the burst if needed (update keepAlive pattern in the sequence image if needed)
            st.Result &= patExec.Execute();
        }
        break;
        default:
            break;
    }
}

// ***************************************************************************** 
// HSI_MP_KAP_RES Property
// ***************************************************************************** 

class HSI_PB_KAP_RES : public UTL_PROPERTY_STRUCT
{
public:
    HSI_PB_KAP_RES () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_PB_KAP_RES,
                        GetUsageFlags(true, false, false, true, false, false, false))
    {}

    void Read(UTL_GENERIC_STRUCT& value);
};


void HSI_PB_KAP_RES::Read(UTL_GENERIC_STRUCT& value)
{
#if MAKE_HSI_DIGITAL
    //    HSI_TesterBusTracer TraceScope(HSI_TesterBusTracer::PB_Execute);
    UTL_RD_KAP_RESULT_STRUCT& st = (UTL_RD_KAP_RESULT_STRUCT &)value;
    // Note: The following needs to happen only if one or more pins falls on HSI
    //       If there no pins for HSI type driver, it should NOT submit any result.
    UTLBurstExecSupport ActBurstSupport(UTLBurstExecSupport::GetActiveBurstId());
    const UTL::PinML burstPins = ActBurstSupport.GetPins();
    if (burstPins.ValidGroup() == false)
        return;
    utl_IPinML iBurstPins = UTL_GetInternalPinML(burstPins);
    iBurstPins.SetFilter (HSI_DIGITAL_DRIVER::GetHSIHWAttrFilter());
    const Core::Resource &myRsrcs(iBurstPins.GetFilteredTesterBusResource());
    if (myRsrcs.any()) {
       UTL_DT_RD_KAP_RESULT_STRUCT& dt_result = st.GetResultStruct(get_type_hsi_digital_driver_instance());
       dt_result.Result = false;
       try {
           HSI_PatSeqHwAccess seqAccess;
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
                           const char *hsiHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(HSI_DIGITAL_DRIVER::Get_HSI_HWType());
                           std::stringstream errMsg;
                           errMsg << "For digital type \"" << hsiHWType << "\", resuming from keep alive requires all involved instruments be in the keep alive state."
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
#endif // MAKE_HSI_DIGITAL
}


// ***************************************************************************** 
// ***************************************************************************** 

void HSI_DIGITAL_DRIVER::InitializeBurst()
{
    pMan = GetPropertyManager();

    RegisterProperty (new HSI_PB_STARTED ());
    RegisterProperty (new HSI_PB_CACHE_FC ());
    RegisterProperty (new HSI_PB_WAIT_DONE ());
    RegisterProperty (new HSI_PB_SET_JSRI ());
    RegisterProperty (new HSI_PB_ABORT ());   
    RegisterProperty (new HSI_PB_SET_EXEC_LAST ());
    RegisterProperty (new HSI_PB_PAT_RES ());
    RegisterProperty (new HSI_PB_PAT_STAT ());
    RegisterProperty (new HSI_PB_PAT_PIN_FAILS ());
    RegisterProperty (new HSI_BURST_TASK ());
    RegisterProperty (new HSI_PB_KAP_RES ());
    RegisterProperty (new HSI_CF_EXEC());
}


HSI::BURST_SECTION_DATA *HSI::BURST_SECTION_DATA::GetInstance( void )
{
    // This is thread safe.
    static HSI::BURST_SECTION_DATA *_instance = new HSI::BURST_SECTION_DATA();

    int sectionNum = UTLRuntimeSupport::GetActiveSection();
    if ( sectionNum < 0 ) {
       sectionNum = 0;
    }
    if ( sectionNum > _instance->_maxSectionNum ) {
        _instance->_burstStarted.resize(sectionNum + 1, HSI_SiteBool());
        _instance->_burstDone.resize(sectionNum + 1, HSI_SiteBool());
        _instance->_timeoutOccurred.resize(sectionNum + 1, HSI_SiteBool());
        _instance->_resultValid.resize(sectionNum + 1, HSI_SiteBool());
        _instance->_savedCollectMode.resize(sectionNum + 1);
        _instance->_savedCollectSize.resize(sectionNum + 1);
        _instance->_maxSectionNum = sectionNum;
    }
    _instance->_sectionNum = sectionNum;
    return _instance;
}


