///////////////////////////////////////////////////////
// Global Digital physical driver for PD type instruments
// It handles all global digital properties.
///////////////////////////////////////////////////////

#include <sstream>
#include "pd_digital.h"
#include "config/phx_pd3x/PD3xGlobals.h"
#include "config/phx_pd3x/PD3xInstrument.h"
#include "target_name.h"

#include "UnisonDriver.h"
#include "UTLDigitalSupport.h"
#include "UTLPatternSupport.h"
#include "manager/TesterBusIf.h"
#include "manager/ThreadInfo.h"

#include "PD_BurstLoader.h"
#include "PD_Pattern.h"
#include "PD_burst_section_data.h"

#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"

// lc-comp/core/testerbus
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/SiteHelper.h"
#include "core/testerbus/resource/InstrTypeRsrcIter.h"

using namespace UTL;
using namespace LTXC;
using namespace LTXC::PHX_PD3x;

static PD_DIGITAL_DRIVER *PDDigitalDriver = NULL;
static UTL_PROPERTY_MANAGER *pMan = NULL;

int PD_DIGITAL_DRIVER::HWTypePD3(UTL_INVALID_HARDWARE_TYPE);
int PD_DIGITAL_DRIVER::NumPDBoards = 0;

PD_DIGITAL_DRIVER *PD_DIGITAL_DRIVER::driver = NULL;

namespace {

  char const DRIVER_NAME[] = "type_pd_digital";

  // PD3x is a plugin idriver. It is loaded by our instrument ConfigDriver.
  // This eliminates the "extern C get_<>_driver_instance() method.
  class PD3xFactory : public UTL_DRIVER_MANAGER::PluginFactory<PD_DIGITAL_DRIVER> {
  public:
    PD3xFactory() : UTL_DRIVER_MANAGER::UTL_DRIVER_MANAGER::PluginFactory<PD_DIGITAL_DRIVER>(DRIVER_NAME) {
    }
    ~PD3xFactory() {}
  };
  PD3xFactory myFac;  // The load-time instantiator. Replaces the extern C get_driver interface.

}

// DIGITAL_PHX_DRIVER class
// driver name is the unique driver directory name
PD_DIGITAL_DRIVER::PD_DIGITAL_DRIVER() :
    UTL_DRIVER(DRIVER_NAME, "digital", BUILD_ID, UTL_DRIVER_TYPE_GLOBAL_PHYSICAL)
{
    // Register all supported hardware types:
    Core::Resource pd3xRsrc(UTL_PHX_HWTYPE_PD3x);
    if (pd3xRsrc.any()) { // 320 channel board
        HWTypePD3 = RegisterHardwareType( UTL_PHX_HWTYPE_PD3x, UTL_PHX_DIGITAL_TYPE_PD );
    }
    if (driver == NULL)
        driver = this;
}

PD_DIGITAL_DRIVER::~PD_DIGITAL_DRIVER()
{
    // Intentionally left blank    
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
                        UTL::NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return UTL_PROPERTY_DESCRIPTION(ret);
}



// *****************************************************************************

class PD_MOON_ALIGN : public UTL_PROPERTY_STRUCT
{
public:
    PD_MOON_ALIGN () : UTL_PROPERTY_STRUCT(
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

int PD_MOON_ALIGN::
DoPhase1(int moon_period)
{
    int ret = -1;
    UTLDigitalSetupSupport setup(UTLTestProgSupport::GetActiveDigitalID());
    if (setup.Valid()) {
        using namespace LTXC::PHX_PD3x::SEG1::PD3;
        utl_IPinML ipins = UTL_GetInternalPinML(setup.GetPins());
        ipins.SetFilter(PD::WFCompilerManager::GetHardwareTypes());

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

int PD_MOON_ALIGN::
DoPhase2()
{
    int ret = -1;
    UTLDigitalSetupSupport setup(UTLTestProgSupport::GetActiveDigitalID());
    if (setup.Valid()) {
        using namespace LTXC::PHX_PD3x::SEG1::PD3;
        utl_IPinML ipins = UTL_GetInternalPinML(setup.GetPins());
        ipins.SetFilter(PD::WFCompilerManager::GetHardwareTypes());

        LTXC::Core::HWContext &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
        LTXC::Core::Register &reg(hwc.getRegister());
        for (LTXC::Core::SegmentRsrcIter sItr(ipins.GetFilteredTesterBusResource()); !sItr.atEnd(); ++sItr) {
            reg.setResource(*sItr);
	    reg.write(MOON_REF50_CNT, MOON_REF50_CNT_MSYNC_EN_WE);
	    hwc.usDelay() |= reg.getTag(1).get();
	    ret = 0;
	}
        if (ret == 0)
            hwc.usDelay().wait();
    }
    return ret;
}

void PD_MOON_ALIGN::
Read(UTL_GENERIC_STRUCT & value)
{
    UTL_DTMoonAlignStruct &DTinfo = (UTL_DTMoonAlignStruct &)value;
    std::map<UTL_DRIVER*, int> &dtmap = DTinfo.GetResultStructMap();
    int &res = dtmap[PD_DIGITAL_DRIVER::GetDriver()];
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

class PD_CAL_TIMING : public UTL_PROPERTY_STRUCT_PINML
{
public:
    PD_CAL_TIMING () : UTL_PROPERTY_STRUCT_PINML(UTL::DIGITAL_PR_CAL_TIMING, GetUsageFlags(false, true, false, true, false, true, false))
    { /* Intentionally left blank */ }

    void Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value);
};


void PD_CAL_TIMING::Write(const utl_IPinML &iPins, const UTL_GENERIC_STRUCT &value)
{
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "DIGITAL.CalibrateTiming() is not supported on PD3X");
}


// *****************************************************************************

class PD_CALFILE_STATUS : public UTL_PROPERTY_STRUCT_PINML
{
public:
    PD_CALFILE_STATUS() : UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_CALFILE_STATUS, GetUsageFlags(/*RD=*/true, /*WR=*/false, /*VL=*/false, /*DC=*/true, /*CO=*/false, /*WCC=*/true, /*RND=*/false))
    { /* Intentionally left blank */ }
    virtual ~PD_CALFILE_STATUS() { /* Intentionally left blank */ }
    void Read(utl_IPinML const &pins, UTL_GENERIC_STRUCT &value);
};

void PD_CALFILE_STATUS::Read(const utl_IPinML &pins, UTL_GENERIC_STRUCT &value)
{
    UTL_CalFileStatusStruct &CS = (UTL_CalFileStatusStruct &)value;

    //Check related file time stamps here
    if (CS.FixtureCal) {
        //Check files related to fixture cal
        struct stat stbuf;
        if (stat(CS.FileName, &stbuf) == -1) { // file not found
            CS.Result = false;
            return;
        }
    }
    else {
        // No check for files related to timing cal for PD1 (as it does not support that option / parameter)
        // Stinger TimingCal always generates the timing vernier values based on given context using PD1CalApplicator
    }

    CS.Result = true;
}

// *****************************************************************************

// NOTE: PD_CAL_FIXTURE_NO_OP is "No Operation" property registration to avoid missing property error for DIGITAL_PR_CAL_FIXTURE.
// The real implementation of Fixture Cal property is being done in digital/gx1_digital/gx1_digital_fixtureCal.cpp.
class PD_CAL_FIXTURE_NO_OP : public UTL_PROPERTY_STRUCT_PINML
{
public:
    PD_CAL_FIXTURE_NO_OP() : UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_CAL_FIXTURE, GetUsageFlags(true, true, false, true, false, true, false))
    { /* Intentionally left blank */ }
    virtual ~PD_CAL_FIXTURE_NO_OP() { /* Intentionally left blank */ }
    void Write(utl_IPinML const & /* pins */, UTL_GENERIC_STRUCT const & /* value */) 
    { 
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "DIGITAL.CalibrateFixture() is not supported on PD3X");
    }
    void Read(utl_IPinML const & /* pins */, UTL_GENERIC_STRUCT & /* value */) 
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "DIGITAL.CalibrateFixture() is not supported on PD3X");
    }
};


// *****************************************************************************

class PD_BLOAD_EVENT: public UTL_PROPERTY_STRUCT
{
public:
    PD_BLOAD_EVENT();
    virtual ~PD_BLOAD_EVENT();
    void Write(const UTL_GENERIC_STRUCT &value);
};

PD_BLOAD_EVENT::PD_BLOAD_EVENT() : UTL_PROPERTY_STRUCT(UTL::DIGITAL_PR_DT_BL_TASK,
        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_GLOBAL_SS))
{
}

PD_BLOAD_EVENT::~PD_BLOAD_EVENT()
{
}

void PD_BLOAD_EVENT::Write(const UTL_GENERIC_STRUCT &value)
{
    UTL_DT_BURST_LOADER_EVENT_STRUCT &dt_struct = (UTL_DT_BURST_LOADER_EVENT_STRUCT &)value;
    UTL_DT_BURST_LOADER_RESULT_STRUCT& dt_result = dt_struct.GetResultStruct(PD_DIGITAL_DRIVER::GetDriver());
    if ( dt_struct.GetEvent() == UTL_BL_QUERY_CONTIG ) {
        dt_result.Result = false;
        return;
    }
    else if ((dt_struct.GetEvent() == UTL_BL_DEBUG_DUMP) && (dt_struct.GetData() == -1) && (dt_struct.GetBurst() == 0)) {
        PD_MTDPatternAllocator::Instance()->DebugDump(stdout, 0);
        dt_result.Result = false;
        return;
    }
    PD_BurstLoader Ldr(dt_struct.GetBurst());
    Ldr.ExecuteEvent(dt_struct.GetEvent(), dt_struct.GetData());
}

// *****************************************************************************
// Pattern Task property;

class PD_PATTERN_TASK : public UTL_PROPERTY_STRUCT
{
public:
    PD_PATTERN_TASK () : UTL_PROPERTY_STRUCT(DIGITAL_PR_DT_PATTERN_TASK, GetUsageFlags(false, true, false, true, false, true, false)) {}
    void Write(const UTL_GENERIC_STRUCT& value);
};

void PD_PATTERN_TASK::Write(const UTL_GENERIC_STRUCT& value)
{
    UTL_PATTERN_TASK_STRUCT& st = (UTL_PATTERN_TASK_STRUCT &) value;
    st.Result = false;

    PD_Pattern* pat = PD_PatternManager::Instance()->GetPattern(st.Id);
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
        PD_PatternManager::Instance()->DeletePattern(st.Id);
        st.Result = true;
        break;

    case UTL_DestructPatternLV:
        PD_PatternLVManager::Instance()->DeletePatternLV(st.Id);
        st.Result = true;
        break;

    case UTL_CheckVecLicense:
        {
            PD_MTDPatternAllocator *PA = PD_MTDPatternAllocator::Instance();
            st.Result = PA->CheckLicenseUsage();
        }
        break;

    default:
        st.Result = false;
        break;
    }
}

// *****************************************************************************
// PD3x_MC_DATA Property
// *****************************************************************************


class PD3x_MC_DATA : public  UTL_PROPERTY_STRUCT
{
public:
    PD3x_MC_DATA () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_MC_DATA,
                        GetUsageFlags(false, true, true, true, false, false, false)
                        )
    {
    }

    void Write(const UTL_GENERIC_STRUCT & value);
    bool Validate(const UTL_GENERIC_STRUCT& value) const;
};

void PD3x_MC_DATA::Write(const UTL_GENERIC_STRUCT& value)
{
    const UTL_ModCounterStruct* pValue = dynamic_cast<const UTL_ModCounterStruct*>(&value);

    // get digital setup pins of my instrument type
    UTLDigitalSetupSupport setup(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
    const PinML pins = setup.GetPatternPins();
    utl_IPinML iPins = UTL_GetInternalPinML(pins);
    iPins.SetFilter(PD_DIGITAL_DRIVER::GetPDHWAttrFilter());
    utl_IPinMLIter iter = iPins.Begin();
    if (iter.End()) return;

    // PD only supports Task1 and Task2  versions of this property.
    switch (pValue->Task)
    {
        case 1:
            PD_PatternManager::Instance()->ModifyLoopCounter(*pValue);
            break;
        case 2:
            PD_PatternManager::Instance()->ModifyRepeatCounter(*pValue);
            break;
        default:
        {
           const char *pdHWType = UTL_RESOURCE_MANAGER::instance()->GetHardwareTypeFamilyName(UTL_RESOURCE_MANAGER::instance()->GetHardwareType(UTL_PHX_HWTYPE_PD3x));
           std::stringstream errMsg;
           errMsg << "Error with ModifyCounter(): Task is not supported by " << pdHWType << " type.";
           UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg.str().c_str());

        }
    }

    return;
}

bool PD3x_MC_DATA::Validate(const UTL_GENERIC_STRUCT& value) const
{

    UTL_ModCounterStruct* pValue = (UTL_ModCounterStruct*)&value;
    // Here do basic error checking

    bool retStatus = true;
    // Validate here..
    return retStatus;
}

void PD_DIGITAL_DRIVER::InitializeMisc()
{
    // RegisterProperty calls should start here.

    RegisterProperty (new PD3x_MC_DATA());
}


// ***************************************************************************** 
// WaveformCompiler Property Task
    
class PD_WFCOMPILER_TASK : public UTL_PROPERTY_STRUCT
{
public:
    PD_WFCOMPILER_TASK () : UTL_PROPERTY_STRUCT(DIGITAL_PR_WFCOMPILER_TASK, GetUsageFlags(false, true, false, true, false, true, false))
    {
    }
    void Write(const UTL_GENERIC_STRUCT& value);
};  
    
void PD_WFCOMPILER_TASK::Write(const UTL_GENERIC_STRUCT& value)
{
    UTLWaveformCompileEventStruct &wfcs = (UTLWaveformCompileEventStruct &)value;
    UTLWFCompilerSupport WFComp(wfcs.PatSetupId);
    if (WFComp.Valid()) {
        PD::WFCompilerManager::instance() -> ProcessEvent(wfcs.PatSetupId, UTL_WFC_EXEC_EVENTS(wfcs.Event), wfcs.Data1, wfcs.Data2);
        if ((UTL_WFC_EXEC_EVENTS(wfcs.Event)) == UTL_WFC_EXECUTE_EVENT) {
            PD::BURST_SECTION_DATA *bsd = PD::BURST_SECTION_DATA::GetInstance();
            UTLDigitalSetupSupport setupSupport(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
            bool hwms(setupSupport.HasHardwareMultisite());
            bool started = false;
            bsd->init(hwms, started);
        }
    }
}

// ***************************************************************************** 

class PD_MCL_EXEC : public UTL_PROPERTY_STRUCT_PINML
{
    public:
        PD_MCL_EXEC ():UTL_PROPERTY_STRUCT_PINML(
                        UTL::DIGITAL_PR_DT_MCL_EXEC,
                        GetUsageFlags(false, true, false, false, false, false, false)
                        ) { }

        void Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value);
};

void PD_MCL_EXEC::Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value)
{
  UTLMCLCallbackDataStruct &mclStruct = (UTLMCLCallbackDataStruct &)value;
  if (mclStruct.Value.Valid())
      PD::ResAllocatorManager::instance() -> ExecPDTiming(mclStruct.Id, pins, mclStruct.Value, mclStruct.Modifier);
}

// ***************************************************************************** 

class PD_SS_TASK : public UTL_PROPERTY_STRUCT
{
public:
    PD_SS_TASK () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_SS_TASK,
                        GetUsageFlags(false, true, false, true, false, true, false)
                        )
    { /*intentionally left blank*/ }
    void Write(const UTL_GENERIC_STRUCT& value);
};

void PD_SS_TASK::Write(const UTL_GENERIC_STRUCT& value)
{
    UTLDigitalSetupSupport patternSetup(UTLDigitalSetupSupport::GetActiveDigitalSetupId());
    if(!patternSetup.Valid()) 
        return;
    utl_IPinML iPins = UTL_GetInternalPinML(patternSetup.GetPatternPins());
    iPins.SetFilter(PD_DIGITAL_DRIVER::GetPDHWAttrFilter());
    const Core::Resource &pdRsrcs(iPins.GetFilteredTesterBusResource());
    if (pdRsrcs.empty()) 
        return;

    UTL_SS_TASK_STRUCT_DT &st = (UTL_SS_TASK_STRUCT_DT &)value;
    int task = st.GetTask();
    unsigned int ssid = st.GetStoredStateId();
    bool res = PD::ResAllocatorManager::ProcessSSEvent(task, ssid);
    UTL_BOOL_RESULTS_STRUCT &dt_res = st.GetResultStruct(PD_DIGITAL_DRIVER::GetDriver());
    dt_res.SetResult(res);
}


// *****************************************************************************
// PD_SYNCREF_MAP_TASK property handler class
// *****************************************************************************
class PD_SYNCREF_MAP_TASK : public UTL_PROPERTY_STRUCT
{
public:

    PD_SYNCREF_MAP_TASK () : UTL_PROPERTY_STRUCT( DIGITAL_PR_DT_SR_MAPPING_TASK, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
                                                                                                             UTL_PROPERTY_WITHOUT_VALIDATE |
                                                                                                             UTL_PROPERTY_WITHOUT_CACHE |
                                                                                                             UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS |
                                                                                                             UTL_PROPERTY_WITHOUT_GLOBAL_SS)) { }

    void Write(const UTL_GENERIC_STRUCT& value);
};

void PD_SYNCREF_MAP_TASK::Write(const UTL_GENERIC_STRUCT& value)
{
    UTL_PAT_SYNCREF_MAP_TASK_STRUCT& st = (UTL_PAT_SYNCREF_MAP_TASK_STRUCT &) value;

    PD_Pattern* pat = PD_PatternManager::Instance()->GetPattern(st.PatId);
    if ( pat != NULL )
        pat->NotifySyncRefMapping(st.SyncRefId, st.Triggers);
}

// ***************************************************************************** 

class PD_MASTER_CLOCK : public UTL_PROPERTY_FLOAT_S
{
public:
    PD_MASTER_CLOCK () : UTL_PROPERTY_FLOAT_S( DIGITAL_PR_DT_MASTER_CLOCK,
        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
        1.0)
    {}
    virtual ~PD_MASTER_CLOCK ()
    {}
    void Write (const FloatS &ratio);
};

void PD_MASTER_CLOCK::Write(const FloatS &ratio)
{
    long double long_ratio = UTLTestProgSupport::GetActivePeriodRatio();
    PD::ResAllocatorManager::UpdateMasterClock(long_ratio);
}

// ***************************************************************************** 

void PD_DIGITAL_DRIVER::Initialize(UTL_DRIVER_MODE driver_mode)
{
    // if this is the case it is likely a DiamondX tester and type_pd_digital
    // will be registering the DP pins

    if (driver_mode == UTL_DRIVER_MODE_RUNTIME) {
    }

    // register the digital type name, it is now installed.
    UTLPatternSupport::RegisterDigitalTypeName(LTXC::PHX_PD3x::UTL_PHX_DIGITAL_TYPE_PD, true);

    PD::WFCompilerManager::instance() -> GenerateTranslationTables();
    UTLTestProgSupport::SetPeriodResolution (
        HWTypePD3,              // just need to make sure it doesn't collide with another instrument
        2048,                   // 8 clocks between master clock (20ns) and base period (2.5ns) and 256 period adder bits
        2048,                   // with no extended period addr bits
        512,                    // 5nS is the fastest period, that is 512 of the step LSBs
        200e-12,                // Go with EPA of 200ps
        HWTypePD3);
    UTLTestProgSupport::SetPeriodUsage(HWTypePD3, UTL_MC_T0Used);
    // Register properties here.
    RegisterProperty(new PD_BLOAD_EVENT ());
    RegisterProperty(new PD_PATTERN_TASK ());
    RegisterProperty(new PD_WFCOMPILER_TASK());
    RegisterProperty(new PD_MASTER_CLOCK());
    RegisterProperty(new PD_MOON_ALIGN());
    RegisterProperty(new PD_MCL_EXEC());
    RegisterProperty(new PD_SYNCREF_MAP_TASK ());
    RegisterProperty(new PD_SS_TASK ());

    RegisterProperty (new PD_CAL_TIMING());
    RegisterProperty (new PD_CALFILE_STATUS());
    RegisterProperty (new PD_CAL_FIXTURE_NO_OP());

    InitializeMisc();
    InitializeBurst();
    InitializeFailLog(); 
    InitializeFlags();
    InitializeSync();
    InitializeCapture();   
#ifdef MAKE_PD_DIGITAL    
    InitializeUtilities();
    InitializeDiags();
#endif // MAKE_PD_DIGITAL
}

// ***************************************************************************** 

void PD_DIGITAL_DRIVER::PreInitialize()
{
    // register the digital type name, initially it is uninstalled.
    UTLPatternSupport::RegisterDigitalTypeName(LTXC::PHX_PD3x::UTL_PHX_DIGITAL_TYPE_PD, false);
    std::vector<int> hwtypes;
    if (HWTypePD3 != UTL_INVALID_HARDWARE_TYPE)
        hwtypes.push_back(HWTypePD3);
    PD::WFCompilerManager::instance() -> ReportHWTypes(hwtypes);
}

// ***************************************************************************** 

utl_HWAttr &PD_DIGITAL_DRIVER::GetPDHWAttrFilter()
{
    static utl_HWAttr DigitalFilter;
    if (DigitalFilter.GetNumHWTypes() == 0) {
        if (HWTypePD3 != UTL_INVALID_HARDWARE_TYPE)
            DigitalFilter.Add(HWTypePD3);
        DigitalFilter.DisableInvalidPins();
    }
    return DigitalFilter;
}

// *****************************************************************************
void PD_DIGITAL_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  OkayToUnload = true;
  // determine tester type
  // must be done only after board inventory in UTLDriverManager::bootTP()
  std::string testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty() || (testerType != "PHX") )
    return; // no tester type found (when no user_config) or not PHX tester
  
  std::string const boardNamePD(testerType + "_" + LTXC::PHX_PD3x::UTL_PHX_HWTYPE_PD3x);

  if (HWTypePD3 != UTL_INVALID_HARDWARE_TYPE)
    UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, LTXC::PHX_PD3x::UTL_PHX_BOARD_NAME_PD3x);
  NumPDBoards = 0;
 
  for (UTL_DRIVER::UTL_BOARD_ENTRY_LIST::const_iterator bItr(BoardIDs.begin()), bEnd(BoardIDs.end()); bItr != bEnd; ++bItr) {
    UTL_DRIVER::UTL_BOARD_ENTRY const &board(*bItr);
    if (!boardNamePD.compare(board.brd_name))
        ++NumPDBoards;
  }
}

// ***************************************************************************** 

void PD_DIGITAL_DRIVER::ProcessEvent(UTL_DRIVER_EVENT event)
{
    // All process events are handled in the PD3x VI driver since PD3x is the VI instrument. The VI driver
    // is the primary driver to handle the process events to avoid duplicated code and test time overhead.
    // See file: /vobs/idrivers/vi/pd3x/pd3xDriver.cpp
}

