///////////////////////////////////////////////////////
// Global Digital physical driver for HSI type instruments
// It handles all global digital properties.
///////////////////////////////////////////////////////

#include <sstream>
#include "hsi_digital.h"
#include "config/phx_hsi1x/HeliosGlobals.h"
#include "config/phx_hsi1x/HSI2xInstrument.h"
#include "target_name.h"
#include "HSI_BurstLoader.h"
#include "HSI_Pattern.h"
#include "manager/TesterBusIf.h"
#include "XDB/Phoenix/derived/registers/PHX_HSI2x.h"
#include "UTLDigitalSupport.h"
#include "support_lib/hsi_digital/waveform_compile/HSI_WFCompiler.h"

// #include "HSI_burst_section_data.h"

// lc-comp/core/testerbus
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/SiteHelper.h"

static HSI_DIGITAL_DRIVER *HSIDigitalDriver = NULL;
static UTL_PROPERTY_MANAGER *pMan = NULL;

int HSI_DIGITAL_DRIVER::HWTypeHSI(0);
int HSI_DIGITAL_DRIVER::NumHSIBoards = 0;

HSI_DIGITAL_DRIVER *HSI_DIGITAL_DRIVER::driver = NULL;

// DIGITAL_PHX_DRIVER class
// driver name is the unique driver directory name
HSI_DIGITAL_DRIVER::HSI_DIGITAL_DRIVER() :
    UTL_DRIVER("type_hsi_digital", "digital", BUILD_ID, UTL_DRIVER_TYPE_GLOBAL_PHYSICAL)
{
    // Register all supported hardware types:
    HWTypeHSI = RegisterHardwareType( LTXC::Helios::UTL_HWTYPE_HSI2x_TX, LTXC::UTL_PHX_DIGITAL_TYPE_HSI);
    if (driver == NULL)
        driver = this;
}

HSI_DIGITAL_DRIVER::~HSI_DIGITAL_DRIVER()
{
}



// ***************************************************************************** 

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
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "The Round property method is no longer supported.",
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return UTL_PROPERTY_DESCRIPTION(ret);
}

// *****************************************************************************

class HSI_MOON_ALIGN : public UTL_PROPERTY_STRUCT
{
public:
    HSI_MOON_ALIGN () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_MOON_ALIGN_EVENT, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE |
                                                                                   UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS |
                                                                                   UTL_PROPERTY_WITHOUT_GLOBAL_SS))
    {
    }

    void Read(UTL_GENERIC_STRUCT & value);
private:
   int DoPhase1(int moon_period);
   int DoPhase2();
};

int HSI_MOON_ALIGN::
DoPhase1(int moon_period)
{
    int ret = -1;
    UTLDigitalSetupSupport setup(UTLTestProgSupport::GetActiveDigitalID());
    if (setup.Valid()) {
        using namespace LTXC::PHX_HSI2x::SEG1::HS2;
        utl_IPinML ipins = UTL_GetInternalPinML(setup.GetPins());
        ipins.SetFilter(LTXC::HSI::WFCompilerManager::Instance()->GetHWType());

        LTXC::Core::HWContext &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
        LTXC::Core::Register &reg(hwc.getRegister());
        for (LTXC::Core::SegmentRsrcIter sItr(ipins.GetFilteredTesterBusResource()); !sItr.atEnd(); ++sItr) {
            reg.setResource(*sItr);
            reg.write(MOON_REF50_CNT, MOON_REF50_CNT_CVAL_WE | (((moon_period / 10) - 1) << MOON_REF50_CNT_CVAL_OFFSET) | MOON_REF50_CNT_MSYNC_EN_WE | MOON_REF50_CNT_MSYNC_EN);
            hwc.usDelay() |= reg.getTag(1).get();
            ret = 0;
        }
        if (ret == 0)
            hwc.usDelay().wait();
    }
    return ret;
}

int HSI_MOON_ALIGN::
DoPhase2()
{
    int ret = -1;
    UTLDigitalSetupSupport setup(UTLTestProgSupport::GetActiveDigitalID());
    if (setup.Valid()) {
        using namespace LTXC::PHX_HSI2x::SEG1::HS2;
        utl_IPinML ipins = UTL_GetInternalPinML(setup.GetPins());
        ipins.SetFilter(LTXC::HSI::WFCompilerManager::Instance()->GetHWType());

        LTXC::Core::HWContext &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
        LTXC::Core::Register &reg(hwc.getRegister());
        for (LTXC::Core::SlotRsrcIter sItr(ipins.GetFilteredTesterBusResource()); !sItr.atEnd(); ++sItr) {
            int slot = (*sItr).getSlotId();
            LTXC::Core::Instrument *instr = LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
            if (instr) {
                LTXC::Core::RegisterBus &regBus(instr -> getRegisterBusByIndex(1));
                reg.setRegisterBus(regBus);
                reg.write(MOON_REF50_CNT, MOON_REF50_CNT_MSYNC_EN_WE);
                hwc.usDelay() |= reg.getTag(1).get();
                ret = 0;
            }
        }
        if (ret == 0)
            hwc.usDelay().wait();
    }
    return ret;
}

void HSI_MOON_ALIGN::
Read(UTL_GENERIC_STRUCT & value)
{
    UTL_DTMoonAlignStruct &DTinfo = (UTL_DTMoonAlignStruct &)value;
    std::map<UTL_DRIVER*, int> &dtmap = DTinfo.GetResultStructMap();
    int &res = dtmap[HSI_DIGITAL_DRIVER::GetDriver()];
    switch(DTinfo.Phase) {
        case UTL_MOON_COLLECT_PER:
            res = 0;            // tells caller to use default
            break;
        case UTL_MOON_PRE_MSYNC:
            res = DoPhase1(DTinfo.MoonPeriod);
            break;
        case UTL_MOON_POST_MSYNC:
            res = DoPhase2();
            break;
        default:
            break;
    }
}

// *****************************************************************************

class HSI_BLOAD_EVENT: public UTL_PROPERTY_STRUCT
{
public:
    HSI_BLOAD_EVENT();
    virtual ~HSI_BLOAD_EVENT();
    void Write(const UTL_GENERIC_STRUCT &value);
};

HSI_BLOAD_EVENT::HSI_BLOAD_EVENT() : UTL_PROPERTY_STRUCT(UTL::DIGITAL_PR_DT_BL_TASK,
        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_GLOBAL_SS))
{
}

HSI_BLOAD_EVENT::~HSI_BLOAD_EVENT()
{
}

void HSI_BLOAD_EVENT::Write(const UTL_GENERIC_STRUCT &value)
{
    UTL_DT_BURST_LOADER_EVENT_STRUCT &dt_struct = (UTL_DT_BURST_LOADER_EVENT_STRUCT &)value;
    UTL_DT_BURST_LOADER_RESULT_STRUCT& dt_result = dt_struct.GetResultStruct(HSI_DIGITAL_DRIVER::GetDriver());
    dt_result.Result = true;
    if ( dt_struct.GetEvent() == UTL_BL_QUERY_CONTIG ) {
        dt_result.Result = false;
        return;
    }
    else if ((dt_struct.GetEvent() == UTL_BL_DEBUG_DUMP) && (dt_struct.GetData() == -1) && (dt_struct.GetBurst() == 0)) {
        HSIPatternAllocator::Instance()->DebugDump(stdout, 0);
        dt_result.Result = false;
        return;
    }
    HSI_BurstLoader Ldr(dt_struct.GetBurst());
    bool status = Ldr.ExecuteEvent(dt_struct.GetEvent(), dt_struct.GetData());
    if (status == false)
        dt_result.Result = false;
}

// *****************************************************************************
// Pattern Task property;

class HSI_PATTERN_TASK : public UTL_PROPERTY_STRUCT
{
public:
    HSI_PATTERN_TASK () : UTL_PROPERTY_STRUCT(DIGITAL_PR_DT_PATTERN_TASK, GetUsageFlags(false, true, false, true, false, true, false)) {}
    void Write(const UTL_GENERIC_STRUCT& value);
};

void HSI_PATTERN_TASK::Write(const UTL_GENERIC_STRUCT& value)
{
    // #if MAKE_HSI_DIGITAL
    UTL_PATTERN_TASK_STRUCT& st = (UTL_PATTERN_TASK_STRUCT &) value;
    st.Result = false;

    HSI_Pattern* pat = HSI_PatternManager::Instance()->GetPattern(st.Id);
    if ( pat == NULL && 
         (st.Task == UTL_LoadPattern ||
          st.Task == UTL_RemapPattern ||
          st.Task == UTL_DebugDumpPattern ||
          st.Task == UTL_SetupPatternTranslation ||
          st.Task == UTL_TranslatePattern ||
          st.Task == UTL_VerifyPattern)) { 
        st.Result = false;
        return;
    }

    switch ( st.Task ) {
    case UTL_LoadPattern:
        st.Result = pat->Load(true);
        break;

    case UTL_RemapPattern:
        pat->RemapPattern();
        st.Result = true;
        break;

    case UTL_DebugDumpPattern:
        pat->DebugDump(stdout, st.Data);
        st.Result = true;
        break;

    case UTL_SetupPatternTranslation:
        st.Result = pat->SetupPatternTranslation();
        break;

    case UTL_TranslatePattern:
        st.Result = pat->Translate();
        break;

    case UTL_VerifyPattern:
        st.Result = pat->VerifyPattern(0);
        break;

    case UTL_DestructPattern:
        HSI_PatternManager::Instance()->DeletePattern(st.Id);
        st.Result = true;
        break;

    case UTL_DestructPatternLV:
        HSI_PatternLVManager::Instance()->DeletePatternLV(st.Id);
        st.Result = true;
        break;

    case UTL_CheckVecLicense:
        {
#if MAKE_HSI_DIGITAL
            HSI_MTDPatternAllocator *PA = HSI_MTDPatternAllocator::Instance();
#endif // MAKE_HSI_DIGITAL
            st.Result = true;
        }
        break;

    default:
        st.Result = false;
        break;
    }
    // #endif // MAKE_HSI_DIGITAL
}


// *****************************************************************************
// HSI_MC_DATA Property
// *****************************************************************************


class HSI_MC_DATA : public  UTL_PROPERTY_STRUCT
{
public:
    HSI_MC_DATA () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_MC_DATA,
                        GetUsageFlags(false, true, true, true, false, false, false)
                        )
    {
    }

    void Write(const UTL_GENERIC_STRUCT & value);
    bool Validate(const UTL_GENERIC_STRUCT& value) const;
};

void HSI_MC_DATA::Write(const UTL_GENERIC_STRUCT& value)
{
    const UTL_ModCounterStruct* pValue = dynamic_cast<const UTL_ModCounterStruct*>(&value);
    // HSI only supports Task1 and Task2  versions of this property.
    switch (pValue->Task)
    {
        case 1:
            HSI_PatternManager::Instance()->ModifyLoopCounter(*pValue);
            break;
        case 2:
            HSI_PatternManager::Instance()->ModifyRepeatCounter(*pValue);
            break;
        default:
        {
           UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                       "Error with ModifyCounter(): Task is not supported by GX type.");

        }
    }

    return;
}

bool HSI_MC_DATA::Validate(const UTL_GENERIC_STRUCT& value) const
{

    UTL_ModCounterStruct* pValue = (UTL_ModCounterStruct*)&value;
    // Here do basic error checking

    bool retStatus = true;
    // Validate here..
    return retStatus;
}



// ***************************************************************************** 
// WaveformCompiler Property Task
    
class HSI_WFCOMPILER_TASK : public UTL_PROPERTY_STRUCT
{
public:
    HSI_WFCOMPILER_TASK  () : UTL_PROPERTY_STRUCT (DIGITAL_PR_WFCOMPILER_TASK, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ | 
                                                                                                           UTL_PROPERTY_WITHOUT_VALIDATE | 
                                                                                                           UTL_PROPERTY_WITHOUT_CACHE | 
                                                                                                           UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS)) { }
    void Write(const UTL_GENERIC_STRUCT& value);
};  
    
void HSI_WFCOMPILER_TASK::Write(const UTL_GENERIC_STRUCT& value)
{   
    UTLWaveformCompileEventStruct &wfc_struct = (UTLWaveformCompileEventStruct &)value;
    LTXC::HSI::WFCompilerManager::Instance () -> ProcessEvent (wfc_struct.PatSetupId, (UTL_WFC_EXEC_EVENTS) wfc_struct.Event, wfc_struct.Data1, wfc_struct.Data2);
#if MAKE_HSI_DIGITAL
    UTLWFCompilerSupport WFComp(wfcs.PatSetupId);
    if (WFComp.Valid()) {
        HSI::WFCompilerManager::instance() -> ProcessEvent(wfcs.PatSetupId, UTL_WFC_EXEC_EVENTS(wfcs.Event), wfcs.Data1, wfcs.Data2);
        if ((UTL_WFC_EXEC_EVENTS(wfcs.Event)) == UTL_WFC_EXECUTE_EVENT) {
            HSI::BURST_SECTION_DATA *bsd = HSI::BURST_SECTION_DATA::GetInstance();
            UTLDigitalSetupSupport setupSupport(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
            bool hwms(setupSupport.HasHardwareMultisite());
            bool started = false;
            bsd->init(hwms, started);
        }
    }
#endif // MAKE_HSI_DIGITAL
}

// ---------------------------------------------------------------------------
// DIGITAL_PR_DT_MCL_EXEC property handler class
// ---------------------------------------------------------------------------

class HSI_MCL_EXEC : public UTL_PROPERTY_STRUCT_PINML
{
public:
    HSI_MCL_EXEC() : UTL_PROPERTY_STRUCT_PINML(UTL::DIGITAL_PR_DT_MCL_EXEC, 
        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_GLOBAL_SS))
    {}
    virtual ~HSI_MCL_EXEC ()
    {}
    void Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value);
};

void HSI_MCL_EXEC::Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value)
{
    UTLMCLCallbackDataStruct &mclStruct = (UTLMCLCallbackDataStruct &)value;
    if (mclStruct.Value.Valid()) {
        UTL_PROPERTY_MANAGER* propMgr = (HSI_DIGITAL_DRIVER::GetDriver()) -> GetPropertyManager();
        LTXC::HSI::WFCompilerManager::Instance () -> ExecHSITiming(mclStruct.Id, *propMgr->GetCurrentPins(), mclStruct.Value);
    }
}

// ---------------------------------------------------------------------------
// DIGITAL_PR_DT_SS_TASK property handler class
// ---------------------------------------------------------------------------

class HSI_SS_TASK : public UTL_PROPERTY_STRUCT
{
public:
    HSI_SS_TASK () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_SS_TASK,
                        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE | 
                         UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS))
    { }
    virtual ~HSI_SS_TASK ()
    { }
    void Write(const UTL_GENERIC_STRUCT& value);
};

void HSI_SS_TASK::Write(const UTL_GENERIC_STRUCT& value)
{
    UTL_SS_TASK_STRUCT_DT &st = (UTL_SS_TASK_STRUCT_DT &)value;
    int task = st.GetTask();
    unsigned int ssid = st.GetStoredStateId();
    bool res = LTXC::HSI::WFCompilerManager::Instance () -> ProcessSSEvent(task, ssid);
    UTL_BOOL_RESULTS_STRUCT &dt_res = st.GetResultStruct(HSI_DIGITAL_DRIVER::GetDriver());
    dt_res.SetResult(res);
}

// ---------------------------------------------------------------------------
// DIGITAL_PR_DT_MASTER_CLOCK property handler class
// ---------------------------------------------------------------------------

// ***************************************************************************** 

void HSI_DIGITAL_DRIVER::Initialize(UTL_DRIVER_MODE driver_mode)
{
    // if this is the case it is likely a DiamondX tester and type_hsi_digital
    // will be registering the DP pins

    if (driver_mode == UTL_DRIVER_MODE_RUNTIME) {
    }

    // register the digital type name, it is now installed.
    UTLPatternSupport::RegisterDigitalTypeName(LTXC::UTL_PHX_DIGITAL_TYPE_HSI, true);
    LTXC::HSI::WFCompilerManager::Instance () -> Config (HWTypeHSI);

    // Register properties here.
    RegisterProperty(new HSI_BLOAD_EVENT ());
    RegisterProperty(new HSI_PATTERN_TASK ());
    RegisterProperty(new HSI_MOON_ALIGN());
    RegisterProperty(new HSI_WFCOMPILER_TASK());
    RegisterProperty (new HSI_MCL_EXEC ());
    RegisterProperty (new HSI_SS_TASK ());
    RegisterProperty (new HSI_MC_DATA());

    InitializeBurst();
    InitializeFlags();
#if MAKE_HSI_DIGITAL
    InitializeMisc();
    InitializeFailLog(); 
//   InitializeFlags();
    InitializeUtilities();
    InitializeDSPCapt();
    InitializeDSPSend();
    InitializeCapture();
    InitializeSync();
    InitializeDiags();
#endif // MAKE_HSI_DIGITAL
}

// ***************************************************************************** 

void HSI_DIGITAL_DRIVER::PreInitialize()
{
    // register the digital type name, initially it is uninstalled.
    UTLPatternSupport::RegisterDigitalTypeName(LTXC::UTL_PHX_DIGITAL_TYPE_HSI, false); 
    std::vector<int> hwtypes;
    hwtypes.push_back(HWTypeHSI);

    LTXC::HSI::WFCompilerManager::Instance() -> ReportInstrumentModes(hwtypes);    
}

// ***************************************************************************** 

utl_HWAttr &HSI_DIGITAL_DRIVER::GetHSIHWAttrFilter()
{
    static utl_HWAttr DigitalFilter;
    if (DigitalFilter.GetNumHWTypes() == 0) {
        DigitalFilter.Add(HWTypeHSI);
        DigitalFilter.DisableInvalidPins();
    }
    return DigitalFilter;
}

// *****************************************************************************
void HSI_DIGITAL_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
    //  #if MAKE_HSI_DIGITAL
  OkayToUnload = true;
  // determine tester type
  // must be done only after board inventory in UTLDriverManager::bootTP()
  std::string testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty() || (testerType != "PHX") )
    return; // no tester type found (when no user_config) or not PHX tester
  
  std::string const boardNameHSI(testerType + "_" + LTXC::Helios::UTL_INSTR_NAME_HSI2x);

  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, LTXC::Helios::UTL_PHX_BOARD_NAME_HSI2x);
  NumHSIBoards = 0;
 
  for (UTL_DRIVER::UTL_BOARD_ENTRY_LIST::const_iterator bItr(BoardIDs.begin()), bEnd(BoardIDs.end()); bItr != bEnd; ++bItr) {
    UTL_DRIVER::UTL_BOARD_ENTRY const &board(*bItr);
    if (!boardNameHSI.compare(board.brd_name))
        ++NumHSIBoards;
  }
  // #endif // MAKE_HSI_DIGITAL
}

// ***************************************************************************** 

static const LTXC::Core::Resource &GetAllHSIResources()
{
    static bool buildResource = true;
    static LTXC::Core::Resource allHsiResource;
    if (buildResource == true) {
        buildResource = false;
        allHsiResource |= LTXC::Core::Resource(LTXC::Helios::UTL_INSTR_NAME_HSI2x);
    }
    return (allHsiResource);
}

void HSI_DIGITAL_DRIVER::SetDUTSafeMode(bool value)
{
#if  MAKE_HSI_DIGITAL

    UTL::Adapterboard ab = UTL::TestProg.GetActiveAdapterboard();
    const UTL::PinML &allPins = ab.GetPinList();
    if (allPins.Valid()) {
        LTXC::Core::HWContext &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
        LTXC::Core::Register &reg(hwc.getRegister());
        SitesContext site_cxt(LOADED_SITES_TYPE); // will cause LoadedSites to be enforced for the duration of this scope
        utl_IPinML iPins = UTL_GetInternalPinML(allPins);
        iPins.SetFilter(HSI::WFCompilerManager::GetHardwareTypes());
        const LTXC::Core::Resource& allRsrcs = iPins.GetFilteredTesterBusResource();
        unsigned int data = LTXC::PHX_HSI::SEG1::STG::DUT_CONNECT_SAFE_EN_WE;
        if (value) {
            data |= LTXC::PHX_HSI::SEG1::STG::DUT_CONNECT_SAFE_EN;
        }
        for (LTXC::Core::SegmentRsrcIter segItr(allRsrcs); !segItr.atEnd(); ++segItr) {
            reg.setResource(*segItr);
            reg.write(LTXC::PHX_HSI::SEG1::STG::DUT_CONNECT, data);
        }
    }
#endif // MAKE_HSI_DIGITAL
}

void StopSequencer()
{
    const LTXC::Core::Resource hsiRsrcs = GetAllHSIResources();
#if  MAKE_HSI_DIGITAL
    LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
    LTXC::Core::Register &reg(hwc.getRegister());
    LTXC::Core::SiteHelper siteHelper;
    siteHelper.changeSites(LTXC::Core::ResourceManager::Reference().getLoadedSites());
    for (LTXC::Core::SegmentRsrcIter segItr(hsiRsrcs); !segItr.atEnd(); ++segItr) {
        reg.setResource(*segItr);
        reg.write(LTXC::PHX_HSI::SEG1::STG::VGEN_CSR, LTXC::PHX_HSI::SEG1::STG::VGEN_CSR_CPU_HALT); // initiate sequencer stop
    }
#endif //  MAKE_HSI_DIGITAL
}

// ***************************************************************************** 

void HSI_DIGITAL_DRIVER::ProcessEvent(UTL_DRIVER_EVENT event)
{
#if  MAKE_HSI_DIGITAL
    static int display_check_and_clear_status = -1;
    if (display_check_and_clear_status < 0) {
        const char *display_check_and_clear_status_str = getenv("HSI_DISPLAY_CHECK_AND_CLEAR_STATUS");
        display_check_and_clear_status = (display_check_and_clear_status_str != NULL) ? 1 : 0;
    }
    // LTXC::Core::TesterBusIf().enableLog();
    switch(event) {
        case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD: {
            // The idriver is called with no discernible resources, so opearte on all known HSI resources from testerbus area
            const LTXC::Core::Resource allHSIResource = GetAllHSIResources();
            LTXC::Core::HWContext& hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
            for (LTXC::Core::InstrItemRsrcIter itemIter(allHSIResource); !itemIter.atEnd(); ++itemIter) { // Iterate across all instruments
                LTXC::Core::Instrument &instr(itemIter.getInstrument()); // Get the instrument object
                LTXC::Core::HWContext::ResourcePusher push(hwc, *itemIter); // Push the resource on the context
                instr.fullReset(hwc); // Invoke its fullReset
            }
        }
        break;
        case UTL_DRIVER_EVENT_PROGRAM_PINMAP:
            HSI_ScanSetup::clearScanSetups();
            break;
        case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD: {
            // Get the configuration setting for Section: user_controls, Key: revert_digital_alignment_fix from options configuration setup
            const StringS SectionName("user_controls");
            const StringS ConfigVar("revert_digital_alignment_fix");
            bool revert_digital_alignment_fix(false), bValue(false);
            if (UTL::TestProg.GetConfigVariableValue(SectionName, ConfigVar, bValue)) {
                revert_digital_alignment_fix = bValue;
            }
             // The idriver is called with no discernible resources, so opearte on all known HSI resources from testerbus area
            LTXC::Core::TesterBus::ErrorStatus estat; // HELP, What to do with estat?
            const LTXC::Core::Resource allHSIResource = GetAllHSIResources();
            LTXC::Core::HWContext& hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
            LTXC::Core::Register &reg(hwc.getRegister());
            for (LTXC::Core::InstrItemRsrcIter itemIter(allHSIResource); !itemIter.atEnd(); ++itemIter) { // Iterate across all instruments
                LTXC::Core::Instrument &instr(itemIter.getInstrument()); // Get the instrument object
                LTXC::Core::HWContext::ResourcePusher push(hwc, *itemIter); // Push the resource on the context
                instr.fastReset(hwc); // Invoke its fastReset
                instr.checkAndClearStatus(estat); // Check and clear the error status bits before next run
                // instr.dutSafeMode(hwc); // Place the instrument in DUT Safe mode
                for (LTXC::Core::SegmentRsrcIter sItr(*itemIter); !sItr.atEnd(); ++sItr) {
                    reg.setResource(*sItr);
                    using namespace LTXC::PHX_HSI::SEG1;
                    reg.write(CPIN::EVTRG_DLY, (CPIN::EVTRG_DLY_ENEVA_WE | ((revert_digital_alignment_fix ? 0 : 1) << CPIN::EVTRG_DLY_ENEVA_OFFSET))); // enable/disable source event delay feature
                    reg.write(CPIN::ITRG_CSR_P, (CPIN::ITRG_CSR_P_ENEVA_WE | ((revert_digital_alignment_fix ? 0 : 1) << CPIN::ITRG_CSR_P_ENEVA_OFFSET))); // enable/disable event alignment mode
                }
            }
            // Temp. code, till checkAndClearStatus() is called from system driver
            // Build the error message for reporting ErrorStatus
            if (display_check_and_clear_status) {
                bool hasError = false;
                std::ostringstream ostr;
                ostr << "HSI driver detected following error during PROGRAM_POST_LOAD event:" << std::endl;
                for (LTXC::Core::TesterBus::ErrorStatus::MsgMap::const_iterator sitr(estat.msgMap().begin()), seitr(estat.msgMap().end()); sitr != seitr; ++sitr) {
                    for (LTXC::Core::TesterBus::ErrorStatus::ErrList::const_iterator mitr(sitr->second.begin()), meItr(sitr->second.end()); mitr != meItr; ++mitr) {
                        hasError = true;
                        if (sitr->first < 0) ostr <<" System: 0x";
                        else ostr <<" Slot[" << sitr->first << "]: 0x";
                        ostr << std::hex << mitr->first << std::dec << " " << mitr->second << std::endl;
                    }
                }
                if (hasError) {
                    // UTL_ReportExtValidationError(ostr.str().c_str());
                    std::cout << ostr.str().c_str() << std::endl;
                }
            }
        }
        break;
        case UTL_DRIVER_EVENT_PROGRAM_START:
            SetDUTSafeMode(false);
            break;
        case UTL_DRIVER_EVENT_END_OF_TEST: {
             // The idriver is called with no discernible resources, so opearte on all known HSI resources from testerbus area
            LTXC::Core::TesterBus::ErrorStatus estat; // HELP, What to do with estat?
            const LTXC::Core::Resource allHSIResource = GetAllHSIResources();
            LTXC::Core::HWContext& hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
            for (LTXC::Core::InstrItemRsrcIter itemIter(allHSIResource); !itemIter.atEnd(); ++itemIter) { // Iterate across all instruments
                LTXC::Core::Instrument &instr(itemIter.getInstrument()); // Get the instrument object
                LTXC::Core::HWContext::ResourcePusher push(hwc, *itemIter); // Push the resource on the context
                instr.fastReset(hwc); // Invoke its fastReset
                instr.checkAndClearStatus(estat); // Check and clear the error status bits before next run
                // instr.dutSafeMode(hwc); // Place the instrument in DUT Safe mode
            }
            // Temp. code, till checkAndClearStatus() is called from system driver
            // Build the error message for reporting ErrorStatus
            if (display_check_and_clear_status) {
                bool hasError = false;
                std::ostringstream ostr;
                ostr << "HSI driver detected following error during END_OF_TEST event:" << std::endl;
                for (LTXC::Core::TesterBus::ErrorStatus::MsgMap::const_iterator sitr(estat.msgMap().begin()), seitr(estat.msgMap().end()); sitr != seitr; ++sitr) {
                    for (LTXC::Core::TesterBus::ErrorStatus::ErrList::const_iterator mitr(sitr->second.begin()), meItr(sitr->second.end()); mitr != meItr; ++mitr) {
                        hasError = true;
                        if (sitr->first < 0) ostr <<" System: 0x";
                        else ostr <<" Slot[" << sitr->first << "]: 0x";
                        ostr << std::hex << mitr->first << std::dec << " " << mitr->second << std::endl;
                    }
                }
                if (hasError) {
                    // UTL_ReportExtValidationError(ostr.str().c_str());
                    std::cout << ostr.str().c_str() << std::endl;
                }
            }
            SetDUTSafeMode(true);
            StopSequencer();
            HSI::ResAllocatorManager::ResetSpeedLicense(-2);
        }
        break;
        case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
            break;
        case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
            break;
        case UTL_DRIVER_EVENT_POWER_CYCLED:
            break;
        case UTL_DRIVER_GLOBAL_STORED_STATE_OPENED:
            break;
        case UTL_DRIVER_GLOBAL_STORED_STATE_EXECUTED:
            break;
        case UTL_DRIVER_GLOBAL_STORED_STATE_CLOSED:
            break;
        case UTL_DRIVER_MESSAGE_SYNCBUS_FREE:
            break;
        case UTL_DRIVER_EVENT_POST_INITIALIZE:
            break;
        default:
            break;
    }
    // LTXC::Core::TesterBusIf().disableLog();
#endif //  MAKE_HSI_DIGITAL
}


// function name must be get_<unique_driver_directory_name>_driver_instance
extern "C" UTL_DRIVER *get_type_hsi_digital_driver_instance()
{
    if (!HSIDigitalDriver)
    {
        HSIDigitalDriver = new HSI_DIGITAL_DRIVER();
        pMan = HSIDigitalDriver->GetPropertyManager();
    }

    return HSIDigitalDriver;
}

















