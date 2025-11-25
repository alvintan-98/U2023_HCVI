/*************************************************************************\
* (c) Copyright 2013-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "mp_digital.h"
#include "target_name.h"
#include "support_lib/mp_digital/burst_support/MP_BurstLoader.h"
#include "support_lib/mp_digital/diag/patternLoader/MP1DiagPatternLoader.h"
#include "support_lib/mp_digital/pattern_support/MP_Pattern.h"
#include "support_lib/mp_digital/waveform_compiler_support/MP_WFCompiler.h"
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"
#include "burst_section_data.h"

static MP_DIGITAL_DRIVER *mp_digital_driver = NULL;
static UTL_PROPERTY_MANAGER *prop_manager = NULL;
int MP_DIGITAL_DRIVER::MP1_HWType = UTL_INVALID_HARDWARE_TYPE;
MP_DIGITAL_DRIVER *MP_DIGITAL_DRIVER::driver = NULL;
using namespace LTXC;
using namespace LTXC::PHX_MP1::SEG1::PAT;

namespace {
  // CalData revision id. Attached to calFile, along with the SW release ID used for calibration.
  const double _Port2Port_RANGE(5.0e-9);
  const double _Port2Port_LSB (_Port2Port_RANGE/(TX_PORT2PORT_DESKEW_VAL+1)); // each LSB is approximately 1.220703125pS (5.0e-9/4096)
 
  // Fixture cal limits.
  const double _Port2Port_Delta_Max(1.0e-9); // maximum Port2Port trace differences within a board
  const double _Pin2Pin_Delta_Max(200.0e-12);// maximum Pin2Pin trace differences within a Port
  const double _TraceLength_Max(3.0e-9);// maximum trace length
  const double _Pin2Pin_HWVal_Max(900.0e-12);// maximum value that can be programmed on the Pin2Pin delay registers(Tx, Rx, Ena).

}


// *****************************************************************************
// Pattern Task property;

class MP_PATTERN_TASK : public UTL_PROPERTY_STRUCT
{
public:
    MP_PATTERN_TASK () : UTL_PROPERTY_STRUCT(DIGITAL_PR_DT_PATTERN_TASK, 
          (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE |
   UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS) ) { }
    void Write(const UTL_GENERIC_STRUCT& value);
};

void MP_PATTERN_TASK::Write(const UTL_GENERIC_STRUCT& value)
{
    UTL_PATTERN_TASK_STRUCT& st = (UTL_PATTERN_TASK_STRUCT &) value;
    st.Result = false;

    MP_Pattern* pat = MP_PatternManager::Instance()->GetPattern(st.Id);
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

    switch (st.Task) {
    case UTL_LoadPattern:
        st.Result = pat->Load(true,  MP_DIGITAL_DRIVER::Get_MP_HWType());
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
        st.Result = pat->VerifyPattern(MP_DIGITAL_DRIVER::Get_MP_HWType());
        break;

    case UTL_DestructPattern:
        MP_PatternManager::Instance()->DeletePattern(st.Id);
        st.Result = true;
        break;

    case UTL_DestructPatternLV:
        MP_PatternLVManager::Instance()->DeletePatternLV(st.Id);
        st.Result = true;
        break;

    case UTL_CheckVecLicense:
	{
	    MP_MTDPatternAllocator *PA = MP_MTDPatternAllocator::Instance();
	    st.Result = PA->CheckLicenseUsage();
	}
	break;

    default:
        st.Result = false;
        break;
    }
}

// ---------------------------------------------------------------------------
// DIGITAL_PR_DT_MCL_EXEC property handler class
// ---------------------------------------------------------------------------

class MP_MCL_EXEC : public UTL_PROPERTY_STRUCT_PINML
{
public:
    MP_MCL_EXEC() : UTL_PROPERTY_STRUCT_PINML(UTL::DIGITAL_PR_DT_MCL_EXEC, 
        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_GLOBAL_SS))
    {}
    virtual ~MP_MCL_EXEC ()
    {}
    void Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value);
};

void MP_MCL_EXEC::Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value)
{
    UTLMCLCallbackDataStruct &mclStruct = (UTLMCLCallbackDataStruct &)value;
    if (mclStruct.Value.Valid())
        MP::RsrcAllocManager::ExecMPTiming(mclStruct.Id, pins, mclStruct.Value);
}

// ---------------------------------------------------------------------------
// DIGITAL_PR_DT_SS_TASK property handler class
// ---------------------------------------------------------------------------

class MP_SS_TASK : public UTL_PROPERTY_STRUCT
{
public:
    MP_SS_TASK () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_SS_TASK,
                        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE | 
						    UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS))
    { }
    virtual ~MP_SS_TASK ()
    { }
    void Write(const UTL_GENERIC_STRUCT& value);
};

void MP_SS_TASK::Write(const UTL_GENERIC_STRUCT& value)
{
    UTL_SS_TASK_STRUCT_DT &st = (UTL_SS_TASK_STRUCT_DT &)value;
    int task = st.GetTask();
    unsigned int ssid = st.GetStoredStateId();
    bool res = MP::RsrcAllocManager::ProcessSSEvent(task, ssid);
    UTL_BOOL_RESULTS_STRUCT &dt_res = st.GetResultStruct(MP_DIGITAL_DRIVER::GetDriver());
    dt_res.SetResult(res);
}

// ---------------------------------------------------------------------------
// DIGITAL_PR_DT_MASTER_CLOCK property handler class
// ---------------------------------------------------------------------------

class MP_MASTER_CLOCK : public UTL_PROPERTY_FLOAT_S
{
public:
    MP_MASTER_CLOCK() : UTL_PROPERTY_FLOAT_S(DIGITAL_PR_DT_MASTER_CLOCK,
        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
        1.0)
    {}
    virtual ~MP_MASTER_CLOCK ()
    {}
    void Write (const FloatS &ratio);
};

void MP_MASTER_CLOCK::Write(const FloatS &ratio)
{
    long double long_ratio = UTLTestProgSupport::GetActivePeriodRatio();
    MP::RsrcAllocManager::UpdateMasterClock(long_ratio);
}

// ---------------------------------------------------------------------------
// DIGITAL_PR_DT_MOON_ALIGN_EVENT property handler class
// ---------------------------------------------------------------------------
class MP_MOON_ALIGN : public UTL_PROPERTY_STRUCT
{
public:
    MP_MOON_ALIGN () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_MOON_ALIGN_EVENT, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE | 
                                                                                   UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS))
    {
    }

    void Read(UTL_GENERIC_STRUCT & value);
};

void MP_MOON_ALIGN::Read(UTL_GENERIC_STRUCT & value)
{
    UTL_DTMoonAlignStruct &DTinfo = (UTL_DTMoonAlignStruct &)value;
    std::map<UTL_DRIVER*, int> &dtmap = DTinfo.GetResultStructMap();
    int &res = dtmap[MP_DIGITAL_DRIVER::GetDriver()];
    res = LTXC::MP::RsrcAllocManager::DoAlignment(DTinfo.Phase, DTinfo.MoonPeriod);
}

// ---------------------------------------------------------------------------
// MP_WFCOMPILER_TASK property handler class
// ---------------------------------------------------------------------------
class MP_WFCOMPILER_TASK : public UTL_PROPERTY_STRUCT
{
public:
    MP_WFCOMPILER_TASK  () : UTL_PROPERTY_STRUCT (DIGITAL_PR_WFCOMPILER_TASK, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ | 
													  UTL_PROPERTY_WITHOUT_VALIDATE | 
													  UTL_PROPERTY_WITHOUT_CACHE | 
													  UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS)) { }
    void Write (const UTL_GENERIC_STRUCT& value);
};

// ---------------------------------------------------------------------------
// MP_WFCOMPILER_TASK::Write
// ---------------------------------------------------------------------------
void MP_WFCOMPILER_TASK::
Write (const UTL_GENERIC_STRUCT& value)
{
    UTLWaveformCompileEventStruct &wfc_struct = (UTLWaveformCompileEventStruct &)value;
//    if ((wfc_struct.Event == UTL_WFC_RESOLVE_EVENT) && (wfc_struct.Data1 == 1))
//        GlobalPhxDigital::instance() -> ReportSetupPins(wfc_struct.PatSetupId);
    LTXC::MP::WFCompilerManager::Instance () -> ProcessEvent (wfc_struct.PatSetupId, (UTL_WFC_EXEC_EVENTS) wfc_struct.Event, wfc_struct.Data1, wfc_struct.Data2);
    if ((UTL_WFC_EXEC_EVENTS(wfc_struct.Event)) == UTL_WFC_EXECUTE_EVENT)
        MP_BSD::BURST_SECTION_DATA::GetInstance()->init();
}


// MP_CAL_FIXTURE property handler class
// has moved to mp_fixture_cal.cpp

// ---------------------------------------------------------------------------
// MP_CAL_TIMING property handler class
// ---------------------------------------------------------------------------
class MP_CAL_TIMING : public UTL_PROPERTY_STRUCT_PINML
{
public:
    MP_CAL_TIMING () :
	UTL_PROPERTY_STRUCT_PINML (DIGITAL_PR_CAL_TIMING, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
											  UTL_PROPERTY_WITHOUT_VALIDATE | 
											  UTL_PROPERTY_WITHOUT_CACHE))
    {}

    void Write (const utl_IPinML &pins, const UTL_GENERIC_STRUCT& value);
};

void MP_CAL_TIMING::Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value)
{

    UTL_CalibrateTimingStruct &CalStruct = (UTL_CalibrateTimingStruct &)value;

    for (utl_IPinMLIter p1 = pins.Begin(); !p1.End(); ++p1)
    {
    }
}

// *****************************************************************************

static UTL_PROPERTY_DESCRIPTION GetUsageFlags()
{
    int ret = UTL_PROPERTY_WITHOUT_GLOBAL_SS;
        ret |= UTL_PROPERTY_WITHOUT_WRITE;
        ret |= UTL_PROPERTY_WITHOUT_VALIDATE;
        ret |= UTL_PROPERTY_WITHOUT_CACHE;
        ret |= UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS;
    return UTL_PROPERTY_DESCRIPTION(ret);
}

// *****************************************************************************

class MP_CALFILE_STATUS : public UTL_PROPERTY_STRUCT_PINML
{
public:
    MP_CALFILE_STATUS() : UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_CALFILE_STATUS, GetUsageFlags())
    { /* Intentionally left blank */ }
    virtual ~MP_CALFILE_STATUS() { /* Intentionally left blank */ }
    void Read(utl_IPinML const &pins, UTL_GENERIC_STRUCT &value);
};

void MP_CALFILE_STATUS::Read(const utl_IPinML &pins, UTL_GENERIC_STRUCT &value)
{
    UTL_CalFileStatusStruct &CS = (UTL_CalFileStatusStruct &)value;

    struct stat stbuf;
    if (stat(CS.FileName, &stbuf) == -1) { // file not found
        CS.Result = false;
        return;
    }

    //Check related file time stamps here
    if (CS.FixtureCal) {
        //Check files related to fixture cal
    }
    else {
        //Check files related to timing cal
    }

    CS.Result = true;
}

// ---------------------------------------------------------------------------
// MP_SYNCREF_MAP_TASK property handler class
// ---------------------------------------------------------------------------
class MP_SYNCREF_MAP_TASK : public UTL_PROPERTY_STRUCT
{
public:

    MP_SYNCREF_MAP_TASK () : UTL_PROPERTY_STRUCT( DIGITAL_PR_DT_SR_MAPPING_TASK, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ |
                                                                                                             UTL_PROPERTY_WITHOUT_VALIDATE |
                                                                                                             UTL_PROPERTY_WITHOUT_CACHE |
                                                                                                             UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS)) { }

    void Write(const UTL_GENERIC_STRUCT& value);
};

void MP_SYNCREF_MAP_TASK::Write(const UTL_GENERIC_STRUCT& value)
{
    UTL_PAT_SYNCREF_MAP_TASK_STRUCT& st = (UTL_PAT_SYNCREF_MAP_TASK_STRUCT &) value;

    MP_Pattern* pat = MP_PatternManager::Instance()->GetPattern(st.PatId);
    if (pat != NULL) pat->NotifySyncRefMapping(st.SyncRefId, st.Triggers);
}

// ---------------------------------------------------------------------------
// MP_BLOAD_TASK property handler class
// ---------------------------------------------------------------------------
class MP_BLOAD_EVENT: public UTL_PROPERTY_STRUCT
{
public:
        MP_BLOAD_EVENT();
        virtual ~MP_BLOAD_EVENT();
        void Write(const UTL_GENERIC_STRUCT &value);
};

MP_BLOAD_EVENT::MP_BLOAD_EVENT() : UTL_PROPERTY_STRUCT(UTL::DIGITAL_PR_DT_BL_TASK,
        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ|UTL_PROPERTY_WITHOUT_GLOBAL_SS))
{
}

MP_BLOAD_EVENT::~MP_BLOAD_EVENT()
{
}

void
MP_BLOAD_EVENT::Write(const UTL_GENERIC_STRUCT &value)
{
    UTL_DT_BURST_LOADER_EVENT_STRUCT &dt_struct = (UTL_DT_BURST_LOADER_EVENT_STRUCT &)value;
    UTL_DT_BURST_LOADER_RESULT_STRUCT& dt_result = dt_struct.GetResultStruct(MP_DIGITAL_DRIVER::GetDriver());
    if (dt_struct.GetEvent() == UTL_BL_QUERY_CONTIG) {
        dt_result.Result = false;
        return;
    }
    else if ((dt_struct.GetEvent() == UTL_BL_DEBUG_DUMP) && (dt_struct.GetData() == -1) && (dt_struct.GetBurst() == 0)) {
        MP_MTDPatternAllocator::Instance()->DebugDump(stdout, 0);
        dt_result.Result = false;
        return;
    }
    MP_BurstLoader Ldr(dt_struct.GetBurst());
    Ldr.ExecuteEvent(dt_struct.GetEvent(), dt_struct.GetData());
}

utl_HWAttr &MP_DIGITAL_DRIVER::GetHwAttrFilter()
{
    static utl_HWAttr DigitalFilter;
    if (DigitalFilter.GetNumHWTypes() == 0) {
        DigitalFilter.Add(MP1_HWType);
    }
    return DigitalFilter;
}

// ---------------------------------------------------------------------------
// MP_DIGITAL_DRIVER::MP_DIGITAL_DRIVER Constructor
// ---------------------------------------------------------------------------
MP_DIGITAL_DRIVER::
MP_DIGITAL_DRIVER () :
    UTL_DRIVER (MP_TYPE_NAME, MP_GENERIC_NAME, BUILD_ID, UTL_DRIVER_TYPE_GLOBAL_PHYSICAL)
{   
    MP1_HWType = RegisterHardwareType (UTL_PHX_HWTYPE_MP1, UTL_PHX_DIGITAL_TYPE_MP1);
    if (driver == NULL)
       driver = this;
}


// ---------------------------------------------------------------------------
// MP_DIGITAL_DRIVER::~MP_DIGITAL_DRIVER Destructor
// ---------------------------------------------------------------------------
MP_DIGITAL_DRIVER::
~MP_DIGITAL_DRIVER ()
{
}

// ***************************************************************************** 

void MP_DIGITAL_DRIVER::PreInitialize()
{
    // Register the digital type name, initially it is uninstalled.
    UTLPatternSupport::RegisterDigitalTypeName(UTL_PHX_DIGITAL_TYPE_MP1, false);
    std::vector<int> hwtypes;
    hwtypes.push_back(MP1_HWType);

    MP::WFCompilerManager::Instance() -> ReportInstrumentModes(hwtypes);    
}

// ---------------------------------------------------------------------------
// MP_DIGITAL_DRIVER::Initialize
// ---------------------------------------------------------------------------
void MP_DIGITAL_DRIVER::
Initialize (UTL_DRIVER_MODE driver_mode)
{

    if (driver_mode != UTL_DRIVER_MODE_RUNTIME) {
        return;
    }

    // Register the digital type name, it is now installed.
    UTLPatternSupport::RegisterDigitalTypeName(UTL_PHX_DIGITAL_TYPE_MP1, true);

    LTXC::MP::WFCompilerManager::Instance () -> Config (MP1_HWType); 
    // MP-HELP - the following is copied from the XS-Digital driver. This code needs to be updated for the MP1 clock design
    // The following identifies the relationship between the driver and the variable master clock
    UTLTestProgSupport::SetPeriodResolution (
	MP1_HWType, 		// just need to make sure it doesn't collide with another instrument
	512, 			// 192 steps
	512, 			// no extended period addr resolution
	192, 			// 7.5ns is the SequencePeriod for 1066MHz
	250e-11);

    // Register properties here.
    RegisterProperty (new MP_PATTERN_TASK ());
    RegisterProperty (new MP_WFCOMPILER_TASK ());
    RegisterProperty (new MP_BLOAD_EVENT ());
    RegisterProperty (new MP_CAL_TIMING);
    RegisterProperty (new MP_CALFILE_STATUS ());
    RegisterProperty (new MP_SYNCREF_MAP_TASK ());
    RegisterProperty (new MP_MCL_EXEC ());
    RegisterProperty (new MP_SS_TASK ());
    RegisterProperty (new MP_MASTER_CLOCK ());
    RegisterProperty (new MP_MOON_ALIGN ());
    InitializeBurst();
    InitializeFailLog();
    InitializeFlags();
    InitializeMisc();
    InitializeSync();
    InitializeUtilities();
    InitializeCapture();
    InitializeDSPCapt();
    InitializeDiags();
    InitializeFixtureCal();
}

void MP_DIGITAL_DRIVER::SetDUTSafeMode(bool value) {
    UTL::Adapterboard ab = UTL::TestProg.GetActiveAdapterboard();
    const UTL::PinML &allPins = ab.GetPinList();
    if (allPins.Valid()) {
	LTXC::Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
	LTXC::Core::Register &reg(hwc.getRegister());
	SitesContext site_cxt(LOADED_SITES_TYPE); // will cause LoadedSites to be enforced for the duration of this scope
	utl_IPinML iPins = UTL_GetInternalPinML(allPins);
	iPins.SetFilter(MP_DIGITAL_DRIVER::GetHwAttrFilter());
	const LTXC::Core::Resource& allRsrcs = iPins.GetFilteredTesterBusResource();
	unsigned int data = LTXC::PHX_MP1::SEG1::PAT::PE_DRV_CTL_SAFE_EN_WE;
	if(value) {
	    data |= LTXC::PHX_MP1::SEG1::PAT::PE_DRV_CTL_SAFE_EN;
	}
	for (LTXC::Core::SegmentRsrcIter segItr(allRsrcs); !segItr.atEnd(); ++segItr) {
	    reg.setResource(*segItr);
	    reg.write(LTXC::PHX_MP1::SEG1::PAT::PE_DRV_CTL, data);
	}
    }
}

void StopSequencer()
{
    Core::Resource mpRsrcs(Core::Resource(LTXC::UTL_PHX_HWTYPE_MP1));
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    SitesContext site_cxt(LOADED_SITES_TYPE);
    for (Core::SegmentRsrcIter segItr(mpRsrcs); !segItr.atEnd(); ++segItr) {
        reg.setResource(*segItr);
        reg.write(VGEN_CSR, VGEN_CSR_CPU_HALT); // initiate sequencer stop
    }
}

void EnableDisableDigitalAlignmentFix()
{
    // Get the configuration setting for Section: user_controls, Key: revert_digital_alignment_fix from options configuration setup
    const StringS SectionName("user_controls");
    const StringS ConfigVar("revert_digital_alignment_fix");
    bool revert_digital_alignment_fix(false), bValue(false);
    if (UTL::TestProg.GetConfigVariableValue(SectionName, ConfigVar, bValue)) {
        revert_digital_alignment_fix = bValue;
    }
    Core::Resource mpRsrcs(Core::Resource(LTXC::UTL_PHX_HWTYPE_MP1));
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    for (Core::SegmentRsrcIter segItr(mpRsrcs); !segItr.atEnd(); ++segItr) {
        reg.setResource(*segItr);
        using namespace LTXC::PHX_MP1::SEG1;
        reg.write(CPIN::EVTRG_DLY, (CPIN::EVTRG_DLY_ENEVA_WE | ((revert_digital_alignment_fix ? 0 : 1) << CPIN::EVTRG_DLY_ENEVA_OFFSET)));  // enable/disable source event delay feature
    }
}

// ---------------------------------------------------------------------------
// MP_DIGITAL_DRIVER::ProcessEvent
// ---------------------------------------------------------------------------
void MP_DIGITAL_DRIVER::
ProcessEvent (UTL_DRIVER_EVENT driver_event)
{
    switch (driver_event) {
        case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:
            //TODO: MP_MTDPatternAllocator::Instance() -> Config(MP_DIGITAL_DRIVER::Get_MP1_HWType());
	    break;
        case UTL_DRIVER_EVENT_PROGRAM_PINMAP:
            //ProcessPinMapEventDspCapt();
	    break;
        case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
            MP::RsrcAllocManager::ProgramOperationMode();
	    EnableDisableDigitalAlignmentFix();
            break;
        case UTL_DRIVER_EVENT_PROGRAM_START:
            MP::RsrcAllocManager::ProgramOperationMode();
	    SetDUTSafeMode(false);
	    break;
        case UTL_DRIVER_EVENT_END_OF_TEST:
        SetDUTSafeMode(true);
        StopSequencer();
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
}

void MP_DIGITAL_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  OkayToUnload = true;
  std::string const boardNameMP(LTXC::UTL_PHX_BOARD_NAME_MP1);
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, boardNameMP.c_str());
  OkayToUnload = true;
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, LTXC::UTL_PHX_BOARD_NAME_MP1);
}

// function name must be get_<unique_driver_directory_name>_driver_instance
extern "C" UTL_DRIVER *get_type_mp_digital_driver_instance ()
{
    if (mp_digital_driver == NULL) {
	mp_digital_driver = new MP_DIGITAL_DRIVER ();
	prop_manager = mp_digital_driver -> GetPropertyManager ();
    }
    return mp_digital_driver;
}
