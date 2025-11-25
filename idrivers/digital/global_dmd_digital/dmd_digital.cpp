///////////////////////////////////////////////////////
// Global Digital physical driver on Diamond.
// It handles all global digital properties.
///////////////////////////////////////////////////////

// .h is intentionally a non self contained (see comment in .h)
// and requires prior necessary inclusions.
#include "UTLDMDHelpers.h" // including UnisonDriver.h
#include "dmd_digital.h"
#include "dev/UTLDigitalSupport.h"
#include "dev/UTL_ModelSupport.h"
#include "vector"
#include "map"
#include "DMD_WaveShapes.h"
#include "DMD_WFCSupport.h"
#include "set"
#include "DMD_ModelSupport.h"
#include "CInstrumentManager.h"
#include "target_name.h"
#include "testerbus/manager/TesterBusIf.h"

int DIGITAL_DMD_DRIVER::hwTypeDD1096_32 = 0;
int DIGITAL_DMD_DRIVER::hwTypeDD1096_64 = 0;
CSCInstrumentType *DIGITAL_DMD_DRIVER::m_instrument = 0;
int DIGITAL_DMD_DRIVER::Num32MBoards = 0;
int DIGITAL_DMD_DRIVER::Num64MBoards = 0;

CSCInstrumentType *DIGITAL_DMD_DRIVER::GetInstrumentPtr()
{
  if (!m_instrument)
    m_instrument = UTL_DMDGetInstrumentType(csc::keInstrumentType_DPin96);
  return m_instrument;
}

static UTL_PROPERTY_DESCRIPTION GetUsageFlags(bool RD, bool WR, bool VL, bool DC, bool NI, bool RND)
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
    if (RND)
    	UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
						"The Round property method is no longer supported.",
						NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return UTL_PROPERTY_DESCRIPTION(ret);
}

namespace {
  UTL_DRIVER *driverInstance = NULL;
  UTL_PROPERTY_MANAGER *propMgr = NULL;

  char const BOARD_NAME_32_DMD[] = "DMD_DD1096_32";
  char const BOARD_NAME_64_DMD[] = "DMD_DD1096_64";
  csc::teInstrumentType const DMD_TYPE(csc::keInstrumentType_DPin96);
  // NOTE: even though Diamond DP only allows 864 channels, X Series allows up
  //       to 1024; Since we want the number of DP channels in the Resource
  //       Manager Pin Finder to be the same whether we are using a Diamond
  //       tester or a X tester then we register 1024 here as well (SPR 133123)
  //int const MAX_CHANNELS_DMD(MAX_SLOTS_DMD * MAX_CHANNELS_PER_BOARD_DD1096_32); // per ima
  int const MAX_CHANNELS_DMD(1024);
}

class BLOAD_EVENT: public UTL_PROPERTY_STRUCT
{
public:
        BLOAD_EVENT();
        virtual ~BLOAD_EVENT();
        void Write(const UTL_GENERIC_STRUCT &value);
};

BLOAD_EVENT::BLOAD_EVENT() : UTL_PROPERTY_STRUCT(UTL::DIGITAL_PR_BL_TASK,
        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_GLOBAL_SS))
{
}

BLOAD_EVENT::~BLOAD_EVENT()
{
}

void
BLOAD_EVENT::Write(const UTL_GENERIC_STRUCT &value)
{
    UTLBurstLoadEventStruct &bl_struct = (UTLBurstLoadEventStruct &) value;
    // Create DT struct to be passed down using global struct
    UTL_DT_BURST_LOADER_EVENT_STRUCT dt_struct(bl_struct);
    // Step 1: Create template based struct for digital type driver
    propMgr->WriteProperty(DIGITAL_PR_DT_BL_TASK, dt_struct);

    // Step 2: Merge the per digital type driver values
    std::map<UTL_DRIVER*, UTL_DT_BURST_LOADER_RESULT_STRUCT>& resmap = dt_struct.GetResultStructMap();
    std::map<UTL_DRIVER*, UTL_DT_BURST_LOADER_RESULT_STRUCT>::iterator miter = resmap.begin();

    bool result(false);
    if (resmap.size() == 0) {
        // None of the DT contributed, mark the result as false
    }
    else if (resmap.size() == 1) {
        // If only one DT contributed, it dictates the return result
        result = miter->second.Result;
    }
    else { // (resmap.size() > 1)
        // Multiple DT contributed, merge the result per DT driver for active site
        // Take the return value from first DT driver as starting value
        result = miter->second.Result;
        ++miter; // Skip the first DT result
        // For DT >=2 merge the result, update return result per site
        for (; miter != resmap.end(); ++miter) {
            // merge the status from each digital type iterator
            result |= miter->second.Result;
        } // for (; miter != resmap.end(); ...)
    } // (resmap.size() > 1)
    // Update the composite result in return struct
    bl_struct.Result = result;
}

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
        if ((RD != false) || (WR != false))
        {
            std::cout << "error!! with RD = " << RD << ", WR = " << WR << ", CO = " << CO << std::endl;
        }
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

// *****************************************************************************

// NOTE: DMD_CAL_FIXTURE_NO_OP is "No Operation" property registration to avoid missing property error for DIGITAL_PR_CAL_FIXTURE.
class DMD_CAL_FIXTURE_NO_OP : public UTL_PROPERTY_STRUCT_PINML
{
public:
    DMD_CAL_FIXTURE_NO_OP() : UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_CAL_FIXTURE, GetUsageFlags(true, true, false, true, false, true, false))
    { /* Intentionally left blank */ }
    virtual ~DMD_CAL_FIXTURE_NO_OP() { /* Intentionally left blank */ }
    void Write(utl_IPinML const & /* pins */, UTL_GENERIC_STRUCT const & /* value */) { /* Intentionally left blank */ }
    void Read(utl_IPinML const & /* pins */, UTL_GENERIC_STRUCT & /* value */) { /* Intentionally left blank */ }
};

// *****************************************************************************

// NOTE: DMD_CAL_TIMING_NO_OP is "No Operation" property registration to avoid missing property error for DIGITAL_PR_CAL_TIMING.
class DMD_CAL_TIMING_NO_OP : public UTL_PROPERTY_STRUCT_PINML
{
public:
    DMD_CAL_TIMING_NO_OP(): UTL_PROPERTY_STRUCT_PINML(UTL::DIGITAL_PR_CAL_TIMING, GetUsageFlags(false, true, false, true, false, true, false))
    { /* Intentionally left blank */ }
    virtual ~DMD_CAL_TIMING_NO_OP() { /* Intentionally left blank */ }
    void Write(const utl_IPinML & /* pins */, const UTL_GENERIC_STRUCT & /* value */) { /* Intentionally left blank */ }
};

// *****************************************************************************

// NOTE: DMD_CALFILE_STATUS_NO_OP is "No Operation" property registration to avoid missing property error for DIGITAL_PR_CALFILE_STATUS.
class DMD_CALFILE_STATUS_NO_OP : public UTL_PROPERTY_STRUCT_PINML
{
public:
    DMD_CALFILE_STATUS_NO_OP() : UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_CALFILE_STATUS, GetUsageFlags(true, true, false, true, false, true, false))
    { /* Intentionally left blank */ }
    virtual ~DMD_CALFILE_STATUS_NO_OP() { /* Intentionally left blank */ }
    void Read(utl_IPinML const & /* pins */, UTL_GENERIC_STRUCT & /* value */) { /* Intentionally left blank */ }
};

// *****************************************************************************
// PatternBurst Task property; multiple tasks can be performed using this property.
//                            The task performed is controlled by the property
//                            struct 'Task' enumerated value.

class DMD_BURST_TASK : public UTL_PROPERTY_STRUCT
{
public:
    DMD_BURST_TASK () : UTL_PROPERTY_STRUCT(DIGITAL_PR_BURST_TASK, GetUsageFlags(false, true, false, true, false, true, false))
    {
    }
    void Write(const UTL_GENERIC_STRUCT& value);
};

void DMD_BURST_TASK::Write(const UTL_GENERIC_STRUCT& value)
{
        propMgr->WriteProperty(DIGITAL_PR_DT_BURST_TASK, value);
}

// *****************************************************************************
// StoredState Task property; multiple tasks can be performed using this property.  The task performed
// is controlled by the property struct 'Task' enumerated value.

class DMD_SS_TASK : public UTL_PROPERTY_STRUCT
{
public:
    DMD_SS_TASK () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_SS_TASK,
                        GetUsageFlags(false, true, false, true, false, true, false)
                        )
    { /*intentionally left blank*/ }
    void Write(const UTL_GENERIC_STRUCT& value);
};

void DMD_SS_TASK::Write(const UTL_GENERIC_STRUCT& value)
{
    UTL_SS_TASK_STRUCT& st = (UTL_SS_TASK_STRUCT&) value;

    // Step 1: Create template based struct which separates const data
    //         v/s non-const data which varies per digital type driver
    UTL_SS_TASK_STRUCT_DT dt_struct(st);
    propMgr->WriteProperty(DIGITAL_PR_DT_SS_TASK, dt_struct);

    // Step 2: Merge the per digital type driver values
    bool CompositeResult = true;    // Defaults to true for current property
    std::map<UTL_DRIVER*, UTL_BOOL_RESULTS_STRUCT>& resmap = dt_struct.GetResultStructMap();
    for (std::map<UTL_DRIVER*, UTL_BOOL_RESULTS_STRUCT>::iterator miter = resmap.begin(); miter != resmap.end(); ++miter)
    {
        CompositeResult &= miter->second.GetResult();
    }
    // Update the composite result in return structure
    st.SetResult(CompositeResult);
}

// *****************************************************************************
// Pattern Task property;

class DMD_PATTERN_TASK : public UTL_PROPERTY_STRUCT
{
public:
    DMD_PATTERN_TASK () : UTL_PROPERTY_STRUCT(DIGITAL_PR_PATTERN_TASK, GetUsageFlags(false, true, false, true, false, true, false)) {}
    void Write(const UTL_GENERIC_STRUCT& value);
};

void DMD_PATTERN_TASK::Write(const UTL_GENERIC_STRUCT& value)
{
    propMgr->WriteProperty(UTL::DIGITAL_PR_DT_PATTERN_TASK, value);
}

// *****************************************************************************

class DMD_SYNCREF_MAPPING_TASK : public UTL_PROPERTY_STRUCT
{
public:
    DMD_SYNCREF_MAPPING_TASK () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_MAP_SYNCREFS_TASK,
                        GetUsageFlags(false, true, false, true, false, true, false)
                        )
    {
    }
    void Write(const UTL_GENERIC_STRUCT& value);
};

void DMD_SYNCREF_MAPPING_TASK::Write(const UTL_GENERIC_STRUCT& value)
{
    propMgr->WriteProperty(UTL::DIGITAL_PR_DT_SR_MAPPING_TASK, value);
}



// DIGITAL_DMD_DRIVER class
// driver name is the unique driver directory name
DIGITAL_DMD_DRIVER::DIGITAL_DMD_DRIVER() :
  UTL_DRIVER("global_dmd_digital", "digital", BUILD_ID, UTL_DRIVER_TYPE_GLOBAL_PHYSICAL)
{
  // Register all supported hardware types:
  hwTypeDD1096_32 = RegisterHardwareType(UTL_DMD_HWTYPE_DD1096_32, UTL_DMD_DIGITAL_TYPE_DD1096);
  hwTypeDD1096_64 = RegisterHardwareType(UTL_DMD_HWTYPE_DD1096_64, UTL_DMD_DIGITAL_TYPE_DD1096);
}

class DMD_MCL_EXEC : public UTL_PROPERTY_STRUCT_PINML
{
    public:
        DMD_MCL_EXEC ():UTL_PROPERTY_STRUCT_PINML(
                        UTL::DIGITAL_PR_MCL_EXEC,
                        GetUsageFlags(false, true, false, false, false, false)
                        ) { }

        void Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value);
};

void DMD_MCL_EXEC::Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value)
{
  UTLMCLCallbackDataStruct &mclStruct = (UTLMCLCallbackDataStruct &)value;
  if (mclStruct.Value == UTL_VOID)
    return;

  // Skip this code when running in simulation and doing timing:
  if (mclStruct.Id >= DIG_TIMING_START && mclStruct.Id <= DIG_TIMING_END &&
  	  UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
    return;

  if (DIGITAL_DMD_DRIVER::GetInstrumentPtr() == NULL) {
      return; // resources not used (not created): nothing to do
  }

  // WHY is there a return here?
    return;

  try {
    DMD_Param_mcl_exec::Instance()->execute(DIGITAL_DMD_DRIVER::GetInstrumentPtr(),
                                            (UTL::PARAMS_ENUM)mclStruct.Id,
                                            pins,
                                            mclStruct.Value,
                                            mclStruct.Modifier,
                                            DIGITAL_DMD_DRIVER::Get_DD1096_32_HWType());
  }
  UTL_DMD_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
}

class DMD_INVALID_FLOAT : public UTL_PROPERTY_FLOAT_S
{
    public:
    DMD_INVALID_FLOAT() : UTL_PROPERTY_FLOAT_S(
                               DIGITAL_PR_INVALID_FLOAT,
                               GetUsageFlags(false, false, false , false, true, false, false),
                               8589934592.0) //default value 2**33 per syntax document
    {}
};

class DMD_INVALID_INT : public UTL_PROPERTY_INT_S
{
    public:
    DMD_INVALID_INT() : UTL_PROPERTY_INT_S(
                               DIGITAL_PR_INVALID_INT,
                               GetUsageFlags(false, false, false , false, true, false, false),
                               2147483630) //default value
    {}
};

void DIGITAL_DMD_DRIVER::Initialize(UTL_DRIVER_MODE mode)
{
  // determine tester type
  // must be done only after board inventory in UTLDriverManager::bootTP()
  std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty() || testerType.compare("DMD"))
    return; // no tester type found (when no user_config) or not DMD tester

  if (UTL_DRIVER_MODE_RUNTIME == mode) {
    // Register the resource descriptor:
    UTL_RESOURCE_DESCRIPTOR *rsrc = new UTL_RESOURCE_DIGITAL_DESCRIPTOR("DPIN96", MAX_CHANNELS_PER_BOARD_DD1096_32, 1, 0, EVc_LogicPin);

    std::vector<std::string> dpPrefixes; // there is one prefix, there are no suffixes
    dpPrefixes.push_back("DP");
    rsrc->SetPrefixes(dpPrefixes);

    UTL_RESOURCE_BOARD_INFO boardInfo;
    boardInfo.HardwareType = hwTypeDD1096_32;
    boardInfo.BoardName    = "DMD_DD1096_32";
    boardInfo.PartNumber   = "671-7419";
    boardInfo.Revision     = "";
    boardInfo.MinVariation =  0;
    boardInfo.MaxVariation = 49;
    rsrc->AddHardwareType(hwTypeDD1096_32, boardInfo);

    boardInfo.HardwareType = hwTypeDD1096_64;
    boardInfo.BoardName    = "DMD_DD1096_64";
    boardInfo.PartNumber   = "671-7419";
    boardInfo.Revision     = "";
    boardInfo.MinVariation =  50;
    boardInfo.MaxVariation = 255;
    rsrc->AddHardwareType(hwTypeDD1096_64, boardInfo);

    RegisterResource(rsrc);
  }

  // The following identifies the relationship between the driver and the master clock
  // The definition is needed on the Diamond to teach the period resolution to the
  // model interface.
  UTLTestProgSupport::SetPeriodResolution(
    hwTypeDD1096_32, // just need to make sure it doesn't collide with another instrument
    1024,            // 8 clocks between master clock (20ns) and base period (2.5ns) and 128 period adder ticks (7 bits)
    262144,          // 8 bits of extended period addr resolution
    512,             // 10nS is the fastest period, that is 512 of the step LSBs
    250e-12);        // Go with EPA of 250ps

  // Register properties here.
  RegisterProperty (new BLOAD_EVENT ());
  RegisterProperty (new DMD_PATTERN_TASK());
  RegisterProperty (new DMD_MCL_EXEC());
  RegisterProperty (new DMD_SS_TASK ());
  RegisterProperty (new DMD_SYNCREF_MAPPING_TASK());
  RegisterProperty (new DMD_CAL_FIXTURE_NO_OP ());
  RegisterProperty (new DMD_CAL_TIMING_NO_OP ());
  RegisterProperty (new DMD_CALFILE_STATUS_NO_OP ());
  RegisterProperty (new DMD_INVALID_FLOAT());
  RegisterProperty (new DMD_INVALID_INT());
  RegisterProperty (new DMD_BURST_TASK ());
  InitializeBurst();
  InitializeFailLog();
  InitializeFlags();
  InitializeSync();
  InitializeCapture();
  InitializeDSPSend();
  InitializeDSPCapt();
  InitializeMisc();
}

void DIGITAL_DMD_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  OkayToUnload = true;
  // determine tester type
  // must be done only after board inventory in UTLDriverManager::bootTP()
  std::string testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty())
    return; // no tester type found (when no user_config)

  if (!testerType.compare("DMD")) { // DMD tester
    const std::string boardName32(testerType + "_" + UTL_DMD_HWTYPE_DD1096_32);
    const std::string boardName64(testerType + "_" + UTL_DMD_HWTYPE_DD1096_64);
    UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, boardName32.c_str());
    UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, boardName64.c_str());

    Num32MBoards = Num64MBoards = 0;
    for (UTL_DRIVER::UTL_BOARD_ENTRY_LIST::const_iterator bItr(BoardIDs.begin()), bEnd(BoardIDs.end()); bItr != bEnd; ++bItr) {
      UTL_DRIVER::UTL_BOARD_ENTRY const &board(*bItr);
      DMD_Simulator::UTL_DMD_SIM_TYPES dmdBoardSubType;
      if (!strcmp(board.brd_name, BOARD_NAME_32_DMD)) {
        Num32MBoards++;
        dmdBoardSubType = DMD_Simulator::UTL_DMD_SIM_DPIN96_32;
        AddInstalledHWType(hwTypeDD1096_32);
      }
      else if (!strcmp(board.brd_name, BOARD_NAME_64_DMD)) {
        Num64MBoards++;
        dmdBoardSubType = DMD_Simulator::UTL_DMD_SIM_DPIN96_64;
        AddInstalledHWType(hwTypeDD1096_64);
      }
      else
        continue; // skip board info collection for non Dpin96 boards

      // Create board info instance
      DMD_Simulator::BoardInfo boardInfo(board.crate, board.slot, DMD_Simulator::UTL_DMD_SIM_DPIN96, dmdBoardSubType);
      // Add board info for future simulation
      DMD_Simulator::addBoardInfo(boardInfo);
    }
  }
}

void DIGITAL_DMD_DRIVER::ProcessEvent(UTL_DRIVER_EVENT event)
{
    switch (event) {
  case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
    break;
  case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
    break;
  case UTL_DRIVER_EVENT_PROGRAM_START: // = SOT
      GetProperty(DIGITAL_PR_TIMEOUT)->InitializeCache();
      UTL_DIGITAL_SEND_WAVEFORM_MANAGER::InitializeCacheForAllInstances();
      UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER::InitializeCacheForAllInstances();
    break;
  case UTL_DRIVER_EVENT_END_OF_TEST: // = EOT
    break;
  case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
    break;
  case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD: // handled by dmd_system
    break;
  case UTL_DRIVER_EVENT_PROGRAM_PINMAP:
	break;
  default:
    break;
  }
}


// function name must be get_<unique_driver_directory_name>_driver_instance
extern "C" UTL_DRIVER *get_global_dmd_digital_driver_instance()
{
  if (!driverInstance) {
    driverInstance = new DIGITAL_DMD_DRIVER();
    propMgr = driverInstance->GetPropertyManager();
  }
  return driverInstance;
}
