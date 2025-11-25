///////////////////////////////////////////////////////
// Global Digital physical driver for GX type instruments
// It handles all global digital properties.
///////////////////////////////////////////////////////


#include <sstream>
#include "gx_digital.h"
#include "config/phx_gx1/GX1Globals.h"
#include "config/phx_gx1/GX1Instrument.h"
#include "target_name.h"
#include "GX_BurstLoader.h"
#include "GX_Pattern.h"
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include "GX_burst_section_data.h"
#include "support_lib/phx_digital/phx_global_digital.h"
#include "testerbus/manager/InstanceTable.h"
#include "stgcore/licensing/server/InstanceContext.h"
#include "cap/worker/server/CapServer.h"
#include "cap/worker/capconnect/RootNavigator.h"
#include "cap/worker/capconnect/SysMutex.h"

// lc-comp/core/testerbus
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/SiteHelper.h"
#include "core/testerbus/resource/InstrTypeRsrcIter.h"
#include "cosmlib/autolog/AutoLog.h"
#include "shmem_struct.h"
#include "time.h"

#include "rt/SubflowSyncPublisherImpl.h"
#include "UTL_ModelInterface.h"
#include "testerbus/manager/InstanceTable.h"

using namespace LTXC;

static GX_DIGITAL_DRIVER *GXDigitalDriver = NULL;
static UTL_PROPERTY_MANAGER *pMan = NULL;

int GX_DIGITAL_DRIVER::HWTypeGX1(0);
int GX_DIGITAL_DRIVER::HWTypeGX1_256(0);
int GX_DIGITAL_DRIVER::HWTypeGX1_SPEARLET(0);
int GX_DIGITAL_DRIVER::NumGXBoards = 0;

GX_DIGITAL_DRIVER *GX_DIGITAL_DRIVER::driver = NULL;

// DIGITAL_PHX_DRIVER class
// driver name is the unique driver directory name
GX_DIGITAL_DRIVER::GX_DIGITAL_DRIVER() :
    UTL_DRIVER("type_gx_digital", "digital", BUILD_ID, UTL_DRIVER_TYPE_GLOBAL_PHYSICAL)
{
    // Register all supported hardware types:
    HWTypeGX1 = RegisterHardwareType( LTXC::UTL_PHX_HWTYPE_GX1, LTXC::UTL_PHX_DIGITAL_TYPE_GX1 );
    HWTypeGX1_256 = RegisterHardwareType( LTXC::UTL_PHX_HWTYPE_GX1_256, LTXC::UTL_PHX_DIGITAL_TYPE_GX1 );
    HWTypeGX1_SPEARLET = RegisterHardwareType( LTXC::UTL_PHX_HWTYPE_GX1_SPEARLET, LTXC::UTL_PHX_DIGITAL_TYPE_GX1 );
    if (driver == NULL)
        driver = this;
}

GX_DIGITAL_DRIVER::~GX_DIGITAL_DRIVER()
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

class GX_MOON_ALIGN : public UTL_PROPERTY_STRUCT
{
public:
    GX_MOON_ALIGN () : UTL_PROPERTY_STRUCT(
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

int GX_MOON_ALIGN::
DoPhase1(int moon_period)
{
    int ret = -1;
    UTLDigitalSetupSupport setup(UTLTestProgSupport::GetActiveDigitalID());
    if (setup.Valid()) {
        using namespace LTXC::PHX_GX1::SEG1::STG;
        utl_IPinML ipins = UTL_GetInternalPinML(setup.GetPins());
        ipins.SetFilter(GX::WFCompilerManager::GetHardwareTypes());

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

int GX_MOON_ALIGN::
DoPhase2()
{
    int ret = -1;
    UTLDigitalSetupSupport setup(UTLTestProgSupport::GetActiveDigitalID());
    if (setup.Valid()) {
	using namespace LTXC::PHX_GX1::SEG1::STG;
	utl_IPinML ipins = UTL_GetInternalPinML(setup.GetPins());
	ipins.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
	
	LTXC::Core::HWContext &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
	LTXC::Core::Register &reg(hwc.getRegister());
        for (LTXC::Core::SegmentRsrcIter sItr(ipins.GetFilteredTesterBusResource()); !sItr.atEnd(); ++sItr) {
	    reg.setResource(*sItr);
	    reg.write(MOON_REF50_CNT, MOON_REF50_CNT_MSYNC_EN_WE);
	    //	    std::cout << "GX_MOON_ALIGN::DoPhase2 - disable MSync rsrc = " << *sItr << std::endl;

	    hwc.usDelay() |= reg.getTag(1).get();
	    ret = 0;
	}
	if (ret == 0)
	    hwc.usDelay().wait();
    }
    return ret;
}

void GX_MOON_ALIGN::
Read(UTL_GENERIC_STRUCT & value)
{
       
    UTL_DTMoonAlignStruct &DTinfo = (UTL_DTMoonAlignStruct &)value;
    std::map<UTL_DRIVER*, int> &dtmap = DTinfo.GetResultStructMap();
    int &res = dtmap[GX_DIGITAL_DRIVER::GetDriver()];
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

class GX_BLOAD_EVENT: public UTL_PROPERTY_STRUCT
{
public:
    GX_BLOAD_EVENT();
    virtual ~GX_BLOAD_EVENT();
    void Write(const UTL_GENERIC_STRUCT &value);
};

GX_BLOAD_EVENT::GX_BLOAD_EVENT() : UTL_PROPERTY_STRUCT(UTL::DIGITAL_PR_DT_BL_TASK,
        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_GLOBAL_SS))
{
}

GX_BLOAD_EVENT::~GX_BLOAD_EVENT()
{
}

void GX_BLOAD_EVENT::Write(const UTL_GENERIC_STRUCT &value)
{
    UTL_DT_BURST_LOADER_EVENT_STRUCT &dt_struct = (UTL_DT_BURST_LOADER_EVENT_STRUCT &)value;
    UTL_DT_BURST_LOADER_RESULT_STRUCT& dt_result = dt_struct.GetResultStruct(GX_DIGITAL_DRIVER::GetDriver());
    if ( dt_struct.GetEvent() == UTL_BL_QUERY_CONTIG ) {
        dt_result.Result = false;
        return;
    }
    else if ((dt_struct.GetEvent() == UTL_BL_DEBUG_DUMP) && (dt_struct.GetData() == -1) && (dt_struct.GetBurst() == 0)) {
        GX_MTDPatternAllocator::Instance()->DebugDump(stdout, 0);
        dt_result.Result = false;
        return;
    }
    GX_BurstLoader Ldr(dt_struct.GetBurst());
    Ldr.ExecuteEvent(dt_struct.GetEvent(), dt_struct.GetData());
}

// *****************************************************************************
// Pattern Task property;

class GX_PATTERN_TASK : public UTL_PROPERTY_STRUCT
{
public:
    GX_PATTERN_TASK () : UTL_PROPERTY_STRUCT(DIGITAL_PR_DT_PATTERN_TASK, GetUsageFlags(false, true, false, true, false, true, false)) {}
    void Write(const UTL_GENERIC_STRUCT& value);
};

void GX_PATTERN_TASK::Write(const UTL_GENERIC_STRUCT& value)
{
    UTL_PATTERN_TASK_STRUCT& st = (UTL_PATTERN_TASK_STRUCT &) value;
    st.Result = false;

    GX_Pattern* pat = GX_PatternManager::Instance()->GetPattern(st.Id);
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
        GX_PatternManager::Instance()->DeletePattern(st.Id);
        st.Result = true;
        break;

    case UTL_DestructPatternLV:
        GX_PatternLVManager::Instance()->DeletePatternLV(st.Id);
        st.Result = true;
        break;

    case UTL_CheckVecLicense:
        {
            GX_MTDPatternAllocator *PA = GX_MTDPatternAllocator::Instance();
            st.Result = PA->CheckLicenseUsage();
        }
        break;

    default:
        st.Result = false;
        break;
    }
}

// ***************************************************************************** 
// WaveformCompiler Property Task
    
class GX_WFCOMPILER_TASK : public UTL_PROPERTY_STRUCT
{
public:
    GX_WFCOMPILER_TASK () : UTL_PROPERTY_STRUCT(DIGITAL_PR_WFCOMPILER_TASK, GetUsageFlags(false, true, false, true, false, true, false))
    {
    }
    void Write(const UTL_GENERIC_STRUCT& value);
};  
    
void GX_WFCOMPILER_TASK::Write(const UTL_GENERIC_STRUCT& value)
{   
    UTLWaveformCompileEventStruct &wfcs = (UTLWaveformCompileEventStruct &)value;
    UTLWFCompilerSupport WFComp(wfcs.PatSetupId);
    if (WFComp.Valid()) {
        GX::WFCompilerManager::instance() -> ProcessEvent(wfcs.PatSetupId, UTL_WFC_EXEC_EVENTS(wfcs.Event), wfcs.Data1, wfcs.Data2);
        if ((UTL_WFC_EXEC_EVENTS(wfcs.Event)) == UTL_WFC_EXECUTE_EVENT) {
            GX::BURST_SECTION_DATA *bsd = GX::BURST_SECTION_DATA::GetInstance();
            UTLDigitalSetupSupport setupSupport(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
            bool hwms(setupSupport.HasHardwareMultisite());
            bool started = false;
            bsd->init(hwms, started);
        }
    }
}

// ***************************************************************************** 

class GX_MCL_EXEC : public UTL_PROPERTY_STRUCT_PINML
{
    public:
        GX_MCL_EXEC ():UTL_PROPERTY_STRUCT_PINML(
                        UTL::DIGITAL_PR_DT_MCL_EXEC,
                        GetUsageFlags(false, true, false, false, false, false, false)
                        ) { }

        void Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value);
};

void GX_MCL_EXEC::Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value)
{
  UTLMCLCallbackDataStruct &mclStruct = (UTLMCLCallbackDataStruct &)value;
  if (mclStruct.Value.Valid())
      GX::ResAllocatorManager::instance() -> ExecGXTiming(mclStruct.Id, pins, mclStruct.Value, mclStruct.Modifier);
}

// ***************************************************************************** 

class GX_SS_TASK : public UTL_PROPERTY_STRUCT
{
public:
    GX_SS_TASK () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_SS_TASK,
                        GetUsageFlags(false, true, false, true, false, true, false)
                        )
    { /*intentionally left blank*/ }
    void Write(const UTL_GENERIC_STRUCT& value);
};

void GX_SS_TASK::Write(const UTL_GENERIC_STRUCT& value)
{
    UTL_SS_TASK_STRUCT_DT &st = (UTL_SS_TASK_STRUCT_DT &)value;
    int task = st.GetTask();
    unsigned int ssid = st.GetStoredStateId();
    bool res = GX::ResAllocatorManager::ProcessSSEvent(task, ssid);
    UTL_BOOL_RESULTS_STRUCT &dt_res = st.GetResultStruct(GX_DIGITAL_DRIVER::GetDriver());
    dt_res.SetResult(res);
}

// *****************************************************************************
// GX_SYNCREF_MAP_TASK property handler class
// *****************************************************************************
class GX_SYNCREF_MAP_TASK : public UTL_PROPERTY_STRUCT
{
public:

    GX_SYNCREF_MAP_TASK () : UTL_PROPERTY_STRUCT( DIGITAL_PR_DT_SR_MAPPING_TASK, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
                                                                                                             UTL_PROPERTY_WITHOUT_VALIDATE |
                                                                                                             UTL_PROPERTY_WITHOUT_CACHE |
                                                                                                             UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS |
                                                                                                             UTL_PROPERTY_WITHOUT_GLOBAL_SS)) { }

    void Write(const UTL_GENERIC_STRUCT& value);
};

void GX_SYNCREF_MAP_TASK::Write(const UTL_GENERIC_STRUCT& value)
{
    UTL_PAT_SYNCREF_MAP_TASK_STRUCT& st = (UTL_PAT_SYNCREF_MAP_TASK_STRUCT &) value;

    GX_Pattern* pat = GX_PatternManager::Instance()->GetPattern(st.PatId);
    if ( pat != NULL )
        pat->NotifySyncRefMapping(st.SyncRefId, st.Triggers);
}


// ***************************************************************************** 


class GX_MASTER_CLOCK : public UTL_PROPERTY_FLOAT_S
{
public:
    GX_MASTER_CLOCK () : UTL_PROPERTY_FLOAT_S( DIGITAL_PR_DT_MASTER_CLOCK,
        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
        1.0)
    {}
    virtual ~GX_MASTER_CLOCK ()
    {}
    void Write (const FloatS &ratio);
};

void GX_MASTER_CLOCK::Write(const FloatS &ratio)
{
    long double long_ratio = UTLTestProgSupport::GetActivePeriodRatio();
    GX::ResAllocatorManager::UpdateMasterClock(long_ratio);
}

// ***************************************************************************** 

class GX_SPEED_LICENSE : public UTL_PROPERTY_INT_S
{
public:
    GX_SPEED_LICENSE () : UTL_PROPERTY_INT_S( DIGITAL_PR_DT_SPEED_LIC_CHK,
        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
        0)
    {}
    virtual ~GX_SPEED_LICENSE ()
    {}
    void Write (const IntS &param);
};

void GX_SPEED_LICENSE::Write(const IntS &param)
{
    switch (param) {
    case 0: // Clear speed license cach
        (void)GX::ResAllocatorManager::ResetSpeedLicense(-3);
        break;
    case 1: // Test speed license
        (void)GX::ResAllocatorManager::TestSpeedLicense();
        break;
    default:
        break;
    }
}

// ***************************************************************************** 

void GX_DIGITAL_DRIVER::Initialize(UTL_DRIVER_MODE driver_mode)
{
    // if this is the case it is likely a DiamondX tester and type_gx_digital
    // will be registering the DP pins

    if (driver_mode == UTL_DRIVER_MODE_RUNTIME) {
    }

    // register the digital type name, it is now installed.
    UTLPatternSupport::RegisterDigitalTypeName(LTXC::UTL_PHX_DIGITAL_TYPE_GX1, true);
    GX::WFCompilerManager::instance() -> GenerateTranslationTables();

    // Register properties here.
    RegisterProperty(new GX_BLOAD_EVENT ());
    RegisterProperty(new GX_PATTERN_TASK ());
    RegisterProperty(new GX_WFCOMPILER_TASK());
    RegisterProperty(new GX_MASTER_CLOCK());
    RegisterProperty(new GX_MOON_ALIGN());
    RegisterProperty(new GX_SPEED_LICENSE());
    RegisterProperty(new GX_MCL_EXEC());
    RegisterProperty(new GX_SYNCREF_MAP_TASK ());
    RegisterProperty(new GX_SS_TASK ());

    InitializeBurst();
    InitializeMisc();
    InitializeFailLog(); 
    InitializeFlags();
    InitializeUtilities();
    InitializeDSPCapt();
    InitializeDSPSend();
    InitializeCapture();
    InitializeSync();
    InitializeDiags();
}

// ***************************************************************************** 

void GX_DIGITAL_DRIVER::PreInitialize()
{
    // register the digital type name, initially it is uninstalled.
    UTLPatternSupport::RegisterDigitalTypeName(LTXC::UTL_PHX_DIGITAL_TYPE_GX1, false);
    std::vector<int> hwtypes;
    hwtypes.push_back(HWTypeGX1);
    hwtypes.push_back(HWTypeGX1_256);
    hwtypes.push_back(HWTypeGX1_SPEARLET);
    GX::WFCompilerManager::instance() -> ReportInstrumentModes(hwtypes);
}

// ***************************************************************************** 

utl_HWAttr &GX_DIGITAL_DRIVER::GetGXHWAttrFilter()
{
    static utl_HWAttr DigitalFilter;
    if (DigitalFilter.GetNumHWTypes() == 0) {
        DigitalFilter.Add(HWTypeGX1);
        DigitalFilter.Add(HWTypeGX1_256);
        DigitalFilter.Add(HWTypeGX1_SPEARLET);
        DigitalFilter.DisableInvalidPins();
    }
    return DigitalFilter;
}

// *****************************************************************************
void GX_DIGITAL_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  OkayToUnload = true;
  // determine tester type
  // must be done only after board inventory in UTLDriverManager::bootTP()
  std::string testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty() || (testerType != "PHX") )
    return; // no tester type found (when no user_config) or not PHX tester
  
  std::string const boardNameGX1(testerType + "_" + LTXC::UTL_PHX_HWTYPE_GX1);

  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, LTXC::UTL_PHX_BOARD_NAME_GX1);
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, LTXC::UTL_PHX_BOARD_NAME_GX1_256);
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, LTXC::UTL_PHX_BOARD_NAME_GX1_SPEARLET);
  NumGXBoards = 0;
 
  for (UTL_DRIVER::UTL_BOARD_ENTRY_LIST::const_iterator bItr(BoardIDs.begin()), bEnd(BoardIDs.end()); bItr != bEnd; ++bItr) {
    UTL_DRIVER::UTL_BOARD_ENTRY const &board(*bItr);
    if (!boardNameGX1.compare(board.brd_name))
        ++NumGXBoards;
  }
}

// ***************************************************************************** 


static const LTXC::Core::Resource &GetAllGXResources()
{
    // Return all the GX1x boards in the system; regardless of Instancing
    static bool buildResource = true;
    static LTXC::Core::Resource allGxResource;
    if (buildResource == true) {
        buildResource = false;
        allGxResource |= LTXC::Core::Resource(LTXC::UTL_PHX_HWTYPE_GX1);
        allGxResource |= LTXC::Core::Resource(LTXC::UTL_PHX_HWTYPE_GX1_256);
        allGxResource |= LTXC::Core::Resource(LTXC::UTL_PHX_HWTYPE_GX1_SPEARLET);
    }
    return (allGxResource);
}


void GX_DIGITAL_DRIVER::SetDUTSafeMode(bool value)
{
    UTL::Adapterboard ab = UTL::TestProg.GetActiveAdapterboard();
    const UTL::PinML &allPins = ab.GetPinList();
    if (allPins.Valid()) {
        LTXC::Core::HWContext &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
        LTXC::Core::Register &reg(hwc.getRegister());
        SitesContext site_cxt(LOADED_SITES_TYPE); // will cause LoadedSites to be enforced for the duration of this scope
        utl_IPinML iPins = UTL_GetInternalPinML(allPins);
        iPins.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
        const LTXC::Core::Resource& allRsrcs = iPins.GetFilteredTesterBusResource();
        unsigned int data = LTXC::PHX_GX1::SEG1::STG::DUT_CONNECT_SAFE_EN_WE;
        if (value) {
            data |= LTXC::PHX_GX1::SEG1::STG::DUT_CONNECT_SAFE_EN;
        }
        for (LTXC::Core::SegmentRsrcIter segItr(allRsrcs); !segItr.atEnd(); ++segItr) {
            reg.setResource(*segItr);
            reg.write(LTXC::PHX_GX1::SEG1::STG::DUT_CONNECT, data);
        }
    }
}

void GX_DIGITAL_DRIVER::SetPostUnload()
{
    UTL::Adapterboard ab = UTL::TestProg.GetActiveAdapterboard();
    const UTL::PinML &allPins = ab.GetPinList();
    if (allPins.Valid()) {
        LTXC::Core::HWContext &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
        LTXC::Core::Register &reg(hwc.getRegister());
        SitesContext site_cxt(LOADED_SITES_TYPE); // will cause LoadedSites to be enforced for the duration of this scope
        utl_IPinML iPins = UTL_GetInternalPinML(allPins);
        iPins.SetFilter(GX::WFCompilerManager::GetHardwareTypes());

        const LTXC::Core::Resource& allRsrcs = iPins.GetFilteredTesterBusResource();
        for(LTXC::Core::InstrTypeRsrcIter typeItr(allRsrcs); !typeItr.atEnd(); ++typeItr) {
            LTXC::Core::HWContext::ResourcePusher push(hwc, *typeItr);
            typeItr->getInstrument().fullReset(hwc); // call config driver to do full reset
        }
    }
}

// ***************************************************************************** 

void GX_DIGITAL_DRIVER::ProcessEvent(UTL_DRIVER_EVENT event)
{
    static int display_check_and_clear_status = -1;
    if (display_check_and_clear_status < 0) {
        const char *display_check_and_clear_status_str = getenv("GX1_DISPLAY_CHECK_AND_CLEAR_STATUS");
        display_check_and_clear_status = (display_check_and_clear_status_str != NULL) ? 1 : 0;
    }
    Core::TesterBus::InstanceTable &instanceTbl(Core::TesterBus::InstanceTable::Reference());
    static Cosmos::SysMutex processEventMutex("GX_DIGITAL_DRIVER::ProcessEvent", true);
    
    // LTXC::Core::TesterBusIf().enableLog();
    switch(event) {
        case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD: {
            Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("GX_DIGITAL_DRIVER::UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD"));
            if (Core::TesterBus::InstanceTable::Reference().isActive() == false) {
                // The idriver is called with no discernible resources, so opearte on all known GX resources from testerbus area
                const LTXC::Core::Resource allGXResource = GetAllGXResources();
                LTXC::Core::HWContext& hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
                for (LTXC::Core::InstrItemRsrcIter itemIter(allGXResource); !itemIter.atEnd(); ++itemIter) { // Iterate across all instruments
                    LTXC::Core::Instrument &instr(itemIter.getInstrument()); // Get the instrument object
                    LTXC::Core::HWContext::ResourcePusher push(hwc, *itemIter); // Push the resource on the context
                    instr.fullReset(hwc);
                }
            }
        }
        break;
        case UTL_DRIVER_EVENT_PROGRAM_PINMAP:
	    Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("GX_DIGITAL_DRIVER::UTL_DRIVER_EVENT_PROGRAM_PINMAP"));
            GX_ScanSetup::clearScanSetups();
            break;
        case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD: {
            Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("GX_DIGITAL_DRIVER::UTL_DRIVER_EVENT_END_OF_TEST"));
            Cosmos::SysMutex::Lock lockForCheck(processEventMutex, instanceTbl.isActive()); // Wait for exclusive access to HW.
            bool disabled = false;
            // execute the SystemCheckPll() on only one instances, other wait unit it is done
            Cosmos::SysMutex::Lock::WaitForSingleExecute waitForIt(lockForCheck,"ProcssEvent-PostLoad", disabled);
            if (waitForIt.selfExecute()) {
                GlobalPhxDigital *global_phx = GlobalPhxDigital::instance();
                if (global_phx != NULL) {
                    global_phx->SystemCheckPll();
                }
            }
        }
        break;

        case UTL_DRIVER_EVENT_PROGRAM_START:
	        Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("GX_DIGITAL_DRIVER::UTL_DRIVER_EVENT_PROGRAM_START"));
            SetDUTSafeMode(false);
            break;
        case UTL_DRIVER_EVENT_END_OF_TEST: {
            bool multiInstancesRunning = tr_sp->isInstancedExecution();
            bool instancedTestProgram = tr_sp->isInstanced();
            // running in instanced test program and the program is running mulitple instances 
            if (instancedTestProgram && multiInstancesRunning == true) {
                Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("GX_DIGITAL_DRIVER::UTL_DRIVER_EVENT_END_OF_TEST"));
                Cosmos::SysMutex::Lock lockForCheck(processEventMutex, instanceTbl.isActive()); // Wait for exclusive access to HW.
                bool disabled = false;
                // execute the SystemCheckPll() on only one instances, other wait unit it is done
                Cosmos::SysMutex::Lock::WaitForSingleExecute waitForIt(lockForCheck,"ProcssEvent-EndOfTest", disabled);
                if (waitForIt.selfExecute()) {
                    GlobalPhxDigital *global_phx = GlobalPhxDigital::instance();
                    if (global_phx != NULL) {
                        global_phx->SystemCheckPll();
                    }
                }
            }
            else {
                // not running a instanced test program or running only one instance of a instanced test program
                GlobalPhxDigital *global_phx = GlobalPhxDigital::instance();
                if (global_phx != NULL) {
                    global_phx->SystemCheckPll();
                }
            }
            SetDUTSafeMode(true);
            GX::ResAllocatorManager::ResetSpeedLicense(-2);
        }
        break;

        case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
	    Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("GX_DIGITAL_DRIVER::UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD"));
	    break;
        case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
	    Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("GX_DIGITAL_DRIVER::UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD"));
            SetPostUnload();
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
	    Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("GX_DIGITAL_DRIVER::UTL_DRIVER_EVENT_POST_INITIALIZE"));
            break;
        default:
            break;
    }
    // LTXC::Core::TesterBusIf().disableLog();
}


// function name must be get_<unique_driver_directory_name>_driver_instance
extern "C" UTL_DRIVER *get_type_gx_digital_driver_instance()
{
    if (!GXDigitalDriver)
    {
        GXDigitalDriver = new GX_DIGITAL_DRIVER();
        pMan = GXDigitalDriver->GetPropertyManager();
    }

    return GXDigitalDriver;
}
