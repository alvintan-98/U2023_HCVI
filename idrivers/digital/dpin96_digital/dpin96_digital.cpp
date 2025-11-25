///////////////////////////////////////////////////////
// This is the physical driver for the PDIN96 digital on Diamond.
// This driver handles all hardware specific properties that apply to the
// DPIN96 digital. The global properties are handled in the dmd_digital driver.
///////////////////////////////////////////////////////

// .h is intentionally a non self contained (see comment in .h)
// and requires prior necessary inclusions.
#include "UTLDMDHelpers.h" // including UnisonDriver.h
#include "dpin96_digital.h"
#include "target_name.h"
#include "testerbus/manager/TesterBusIf.h"

#include "SlotRsrcIter.h"
#include "testerbus/hwaccess/HWContext.h"
#include "XDB/DMD/derived/registers/DPIN96.h"
#include "DPIN96/CDPIN96RegDef.h"


namespace {
  UTL_PROPERTY_MANAGER *propMgr = NULL;
  csc::teInstrumentType const DMD_TYPE(csc::keInstrumentType_DPin96);
}

DPIN96_DRIVER * DPIN96_DRIVER::Instance = NULL;

int DPIN96_DRIVER::hwTypeDD1096_32 = 0;
int DPIN96_DRIVER::hwTypeDD1096_64 = 0;
CSCInstrumentType * DPIN96_DRIVER::m_instrument = 0;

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
    // FIX - no integrity check anymore
    //if (NI)
    //    ret |= UTL_PROPERTY_WITHOUT_INTEGRITY_CHECK;
    if (RND)
    	UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
						"The Round property method is no longer supported.",
						NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return UTL_PROPERTY_DESCRIPTION(ret);
}

class DPIN96_GDT_Instrument : public UTL_DIGITAL_GDT_Instrument
{
public:
    DPIN96_GDT_Instrument (int hw_type) : UTL_DIGITAL_GDT_Instrument (hw_type) { }
    ~DPIN96_GDT_Instrument () { }
    virtual void InitializeSpecific ();
};

void DPIN96_GDT_Instrument::InitializeSpecific ()
{
    int hwType = GetHardwareType();
    if (hwType == DPIN96_DRIVER::Get_DD1096_32_HWType())
	RegisterPanel ("dpin96_digital", DIGITAL_GDT_PANEL_MAIN, new UTL_GDT_PANEL ("GDT_DIGITAL_Link32", "DPIN96.xml", UTL_DMD_HWTYPE_DD1096_32, hwType));
    else if (hwType == DPIN96_DRIVER::Get_DD1096_64_HWType())
	RegisterPanel ("dpin96_digital", DIGITAL_GDT_PANEL_MAIN, new UTL_GDT_PANEL ("GDT_DIGITAL_Link64", "DPIN96.xml", UTL_DMD_HWTYPE_DD1096_64, hwType));

    LoadEnum (DIGITAL_GDT_PR_DRIVE_MODE,    0,  "DIGITAL_DRV_MODE_PATTERN",  DIGITAL_DRV_MODE_PATTERN);
    LoadEnum (DIGITAL_GDT_PR_DRIVE_MODE,    1,  "DIGITAL_DRV_MODE_LOW",      DIGITAL_DRV_MODE_LOW);
    LoadEnum (DIGITAL_GDT_PR_DRIVE_MODE,    2,  "DIGITAL_DRV_MODE_HIGH",     DIGITAL_DRV_MODE_HIGH);
    LoadEnum (DIGITAL_GDT_PR_DRIVE_MODE,    3,  "DIGITAL_DRV_MODE_OFF",      DIGITAL_DRV_MODE_OFF);
    LoadEnum (DIGITAL_GDT_PR_DRIVE_MODE,    4,  "DIGITAL_DRV_MODE_ON",       DIGITAL_DRV_MODE_ON);

    LoadEnum (DIGITAL_GDT_PR_DRIVE_STATE,   0,  "DIGITAL_DRV_STATE_OFF",     DIGITAL_DRV_STATE_OFF);
    LoadEnum (DIGITAL_GDT_PR_DRIVE_STATE,   1,  "DIGITAL_DRV_STATE_LOW",     DIGITAL_DRV_STATE_LOW);
    LoadEnum (DIGITAL_GDT_PR_DRIVE_STATE,   2,  "DIGITAL_DRV_STATE_HIGH",    DIGITAL_DRV_STATE_HIGH);

    LoadEnum (DIGITAL_GDT_PR_COMPARE_MODE,  0,  "DIGITAL_CMP_MODE_PATTERN",  DIGITAL_CMP_MODE_PATTERN);
    LoadEnum (DIGITAL_GDT_PR_COMPARE_MODE,  1,  "DIGITAL_CMP_MODE_MASK",      DIGITAL_CMP_MODE_MASK);

    LoadEnum (DIGITAL_GDT_PR_LOAD_MODE,     0,  "DIGITAL_LD_MODE_OFF",       DIGITAL_LD_MODE_OFF);
    LoadEnum (DIGITAL_GDT_PR_LOAD_MODE,     1,  "DIGITAL_LD_MODE_VTT",      DIGITAL_LD_MODE_VTT);
    LoadEnum (DIGITAL_GDT_PR_LOAD_MODE,     2,  "DIGITAL_LD_MODE_RLOAD",     DIGITAL_LD_MODE_RLOAD);

    LoadEnum (DIGITAL_GDT_PR_CONNECT_STATE,   0,  "CONNECT_ON",     CONNECT_ON);
    LoadEnum (DIGITAL_GDT_PR_CONNECT_STATE,   1,  "CONNECT_OFF",    CONNECT_OFF);
}

// DPIN96_DRIVER class
// driver name is the unique driver directory name
DPIN96_DRIVER::DPIN96_DRIVER() : TypeDriverInstance(NULL),
  UTL_DRIVER("dpin96_digital", "digital", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
  Instance = this;
  // Register all supported hardware types:
  hwTypeDD1096_32 = RegisterHardwareType(UTL_DMD_HWTYPE_DD1096_32, UTL_DMD_DIGITAL_TYPE_DD1096);
  hwTypeDD1096_64 = RegisterHardwareType(UTL_DMD_HWTYPE_DD1096_64, UTL_DMD_DIGITAL_TYPE_DD1096);
}

// DPIN96 common property
class DPIN96_MCL_EXEC : public UTL_PROPERTY_STRUCT_PINML 
{
    public:
        DPIN96_MCL_EXEC ():UTL_PROPERTY_STRUCT_PINML(
                        UTL::DIGITAL_PR_MCL_EXEC,
                        GetUsageFlags(false, true, false, false, false, false)
                        ) { }

        void Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value);
};

void
DPIN96_MCL_EXEC::Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value)
{
    UTLMCLCallbackDataStruct &mclStruct = (UTLMCLCallbackDataStruct &)value;
    
    try {
    	// The MCL exec code is in the global driver, which calls the
        // type driver, property DIGITAL_PR_DT_MCL_EXEC.
    }
     catch (CSCFatalException &e) {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.getMessage().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return ;
    }
    catch (CSCErrorException &e) {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.getMessage().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return ;
    }
    catch (CSCException &e) {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.getMessage().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return ;
    }
    catch (std::exception &e) {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.what(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        return ;
    }
}


void DPIN96_DRIVER::Initialize(UTL_DRIVER_MODE mode)
{
  // determine tester type
  // must be done only after board inventory in UTLDriverManager::bootTP()
  std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty() || (testerType.compare("PHX") && testerType.compare("DMD")))
    return; // no tester type found (when no user_config) or not PHX tester

  // maxChannels used in InitializeXxx()
  LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
  maxChannels = translator.getMaxPhysicalSlotsPerCage() * MAX_CHANNELS_PER_BOARD_DD1096_32;

  TypeDriverInstance = UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("type_d96_digital");

  // Do not register the digital resource here, that is done in the dmd_digital driver.
  // Register properties here.
  InitializeConnect();
  // InitializeFlags();  // Disabled in UOP rebase, 2011-07-27, B. White
  InitializePinModes();
  InitializePinStates();
  InitializeLevels();
  InitializeDefaults();
  RegisterProperty(new DPIN96_MCL_EXEC());
    //InitializeCapture();
  InitializeDiagS2S();
  InitializeDSP();

  RegisterGDTInstrument(new DPIN96_GDT_Instrument(hwTypeDD1096_32));
  RegisterGDTInstrument(new DPIN96_GDT_Instrument(hwTypeDD1096_64));
}

void DPIN96_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  OkayToUnload = true;
  // determine tester type
  // must be done only after board inventory in UTLDriverManager::bootTP()
  std::string testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty())
    return; // no tester type found (when no user_config)

  std::string const boardNamePrefix(testerType + '_');
  std::string const boardName32(boardNamePrefix + UTL_DMD_HWTYPE_DD1096_32);
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, boardName32.c_str());
  std::string const boardName64(boardNamePrefix + UTL_DMD_HWTYPE_DD1096_64);
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, boardName64.c_str());

  if (!testerType.compare("PHX")) {// PHX tester
    std::string const boardName32old(boardNamePrefix + "DD1096"); // backward compatibility
    UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, boardName32old.c_str());
  }
}

CSCInstrumentType *DPIN96_DRIVER::GetInstrumentPtr()
{
    if ( !m_instrument ) {
        m_instrument = UTL_DMDGetInstrumentType(DMD_TYPE);
    }
    return m_instrument;
}

extern UTL_PROPERTY_ENUM_PM1D<DIGITAL_LOAD_MODE> * PRLoadMode;
extern UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> * PRConnectState;

void DPIN96_DRIVER::ProcessEvent(UTL_DRIVER_EVENT event)
{
  // Get DMD DPIN96 Instrument for all pins (or pin independent)
  // Note that we are not using m_instrument here, because after the
  // UTL_DRIVER_EVENT_PROGRAM_PINMAP event the instrument pointers will change
  // and that will cause a crash if we save and use a pointer to invalid space.
  CSCInstrumentType * instrument = UTL_DMDGetInstrumentType(DMD_TYPE);

  if (!instrument)
    return; // resources not used (not created): nothing to do

  switch(event) {
  case UTL_DRIVER_EVENT_PROGRAM_PINMAP:
    /* During AdapterBoard Resolve, LoadDiamondResource() is called which puts hw in DutSafeMode.
       Need to sync Cache to reflect hw status */
    PRLoadMode->InitializeAllCache(DIGITAL_LD_MODE_VTT);
    PRConnectState->InitializeAllCache(CONNECT_ON);
    m_instrument = NULL;
	break;
  case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
      {

          using namespace LTXC;
          using namespace Cosmos;
          using namespace DMD_DPIN96;
          using namespace DMD;
          
          bool enablePFonTP1 = UTLTestProgSupport::hasUserControlEnabled("DPin96 Enable PF on TP1");
          // get register object from current hardware context for this CPU thread.
          Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
          Core::Register &reg(hwc.getRegister());
          
          Core::Resource all_res("DD1096");
          for (Core::SlotRsrcIter rItr(all_res); !rItr.atEnd(); ++rItr) {
              const Core::Resource rsrc = rItr->getFirstResourceItem();
              reg.setResource(rsrc);
              reg.write(DPIN96_IC::IC_SCOP_TP1, (enablePFonTP1) ? dpin96::IC_SCOP_TP1_PF : dpin96::IC_SCOP_TP1_BOC_0);
          }
      }

    break;
  case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
    break;
  case UTL_DRIVER_EVENT_PROGRAM_START: // = SOT
    GetProperty(DIGITAL_PR_DCL_PATH)->InitializeCache();
    GetProperty(DIGITAL_PR_DRVMODE)->InitializeCache();
    GetProperty(DIGITAL_PR_CMPMODE)->InitializeCache();
    GetProperty(DIGITAL_PR_LOADMODE)->InitializeCache();
    GetProperty(DIGITAL_PR_VIH)->InitializeCache();
    GetProperty(DIGITAL_PR_VIL)->InitializeCache();
    GetProperty(DIGITAL_PR_VOH)->InitializeCache();
    GetProperty(DIGITAL_PR_VOL)->InitializeCache();
    GetProperty(DIGITAL_PR_VCH)->InitializeCache();
    GetProperty(DIGITAL_PR_VCL)->InitializeCache();
    GetProperty(DIGITAL_PR_VREF)->InitializeCache();
    GetProperty(DIGITAL_PR_RLV)->InitializeCache();
    GetProperty(DIGITAL_PR_DRVSTATE)->InitializeCache();
    // initialize property cache to match the hardware
    //GetProperty(<fill_in>)->InitializeCache();
    break;
  case UTL_DRIVER_EVENT_END_OF_TEST: // = EOT
    /* During EOT event, SYSTEM_PHX_DRIVER calls UTL_DMDHelpers::endOfTest() which puts hw in DutSafeMode.
       Need to sync Cache to reflect hw status */
    PRConnectState->InitializeAllCache(CONNECT_ON);
    GetProperty(DIGITAL_PR_DRVMODE)->InitializeCache();
    GetProperty(DIGITAL_PR_CMPMODE)->InitializeCache();
    PRLoadMode->InitializeAllCache(DIGITAL_LD_MODE_VTT);
    GetProperty(DIGITAL_PR_VIH)->InitializeCache();
    GetProperty(DIGITAL_PR_VIL)->InitializeCache();
    GetProperty(DIGITAL_PR_VOH)->InitializeCache();
    GetProperty(DIGITAL_PR_VOL)->InitializeCache();
    GetProperty(DIGITAL_PR_VCH)->InitializeCache();
    GetProperty(DIGITAL_PR_VCL)->InitializeCache();
    GetProperty(DIGITAL_PR_VREF)->InitializeCache();
    GetProperty(DIGITAL_PR_RLV)->InitializeCache();
    GetProperty(DIGITAL_PR_DRVSTATE)->InitializeCache();
    // initialize property cache to match the hardware
    //GetProperty(<fill_in>)->InitializeCache();
    break;
  case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD: // handled by dmd_system
	break;
  case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
  default:
    break;
  }
}

// function name must be get_<unique_driver_directory_name>_driver_instance
extern "C" UTL_DRIVER *get_dpin96_digital_driver_instance()
{
  if (DPIN96_DRIVER::GetInstance() == NULL) {
    new DPIN96_DRIVER();
    propMgr = DPIN96_DRIVER::GetInstance()->GetPropertyManager();
  }
  return DPIN96_DRIVER::GetInstance();
}
