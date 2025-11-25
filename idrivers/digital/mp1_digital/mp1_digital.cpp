///////////////////////////////////////////////////////
// Digital physical driver for MP1 on Diamondx.
// This driver handles all hardware specific properties that apply to the
// MP1 digital. The global properties are handled in the phx_digital driver
///////////////////////////////////////////////////////

// .h is intentionally a non self contained (see comment in .h)
// and requires prior necessary inclusions.
#include <UnisonDriver.h> // include this instead of UTLDriver.h for simplicity
#include "mp1_digital.h"
#include <UTLDigitalSupport.h>
#include "config/phx_mp1/MP1Globals.h"
#include "testerbus/manager/TesterBusIf.h"
#include "target_name.h"
#include "registers/PHX_MP1.h"


using namespace LTXC;
using namespace LTXC::PHX_MP1::SEG1::PAT;

#define MAX_DIGITAL_CHANNELS_PER_CARD 96

namespace {
  UTL_PROPERTY_MANAGER *propMgr = NULL;

  char const DRIVER_NAME[] = "mp1_digital";

  // properties
  // These are the properties to be used in the setup_structures.
  // If its a enumeration type then AddConstraint will be used instead of
  // getconstraints (UTL_PROPERTY_ENUM_PM1D).

  // If the property constraints are not a function of the setup (e.g. range)
  // the UTL_PROPERTY_CONSTANT_CONSTRAINTS bit should be used in the property
  // description and the new type of GetConstraints method should be
  // implemented. In this scenario the base class Validate functions for
  // HW types and pins will pick up the constraints and don't need to be
  // implemented in this class.
  // UTL_PROPERTY_CONSTANT_CONSTRAINTS is default now you specify when there are not constant constraints

  // Class used to create the MP1 GDT panels and enumerations.
  class MP1_GDT_Instrument: public UTL_DIGITAL_GDT_Instrument
  {
  public:
    MP1_GDT_Instrument(int hwType) : UTL_DIGITAL_GDT_Instrument(hwType) {}

    void InitializeSpecific();
  };
}

int MP1_DRIVER::hwType = UTL_INVALID_HARDWARE_TYPE;
MP1_DRIVER *MP1_DRIVER::Instance = NULL;

// MP1_DRIVER class
// driver name is the unique driver directory name
MP1_DRIVER::MP1_DRIVER() :
  UTL_DRIVER(DRIVER_NAME, "digital", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
  Instance = this;
  // Register all supported hardware types:
  hwType = RegisterHardwareType(UTL_PHX_HWTYPE_MP1, UTL_PHX_DIGITAL_TYPE_MP1);
}

void MP1_DRIVER::Initialize(UTL_DRIVER_MODE mode)
{
  LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
  int const maxResourcesPerBucket(translator.getMaxPhysicalSlotsPerCage());

  maxChannels = maxResourcesPerBucket * MAX_DIGITAL_CHANNELS_PER_CARD;
  // Do not register the digital resource here, that is done in the dmd_digital driver.

  // Register properties here.
  InitializeConnect();
  InitializeLevels();
  InitializeDiags();
  InitializePinModes();
  InitializePinStates();
  InitializeDefaults();
  InitializeDSP();
  // register the GDT instrument for the hardware type
  RegisterGDTInstrument(new MP1_GDT_Instrument(hwType));
}

void MP1_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  OkayToUnload = true;
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, UTL_PHX_BOARD_NAME_MP1);
}

void MP1_DRIVER::ProcessEvent(UTL_DRIVER_EVENT event)
{
  switch(event) {
  case UTL_DRIVER_EVENT_PROGRAM_PINMAP:
    break;
  case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
    {
      // disconnect PMU and DCL, set DUT_SAFE
      Core::Resource mp1Rsrc("PHX_MP1"); 
      Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
      for(Core::SegmentRsrcIter segItr(mp1Rsrc); !segItr.atEnd(); ++segItr) {
        // Push resource into the context for access.
        Core::HWContext::ResourcePusher pushit(hwc, *segItr);
        Core::Register &reg(hwc.getRegister());
        reg.setResource(*segItr); // Select all active pins/adcs and set mode / sample size.
        reg.write( PE_DRV_CTL,
          PE_DRV_CTL_DIG_CON_WE |                      // disconnect DCL
          PE_DRV_CTL_VI_CON_WE  |                      // disconnect PMU
          PE_DRV_CTL_SAFE_EN_WE | PE_DRV_CTL_SAFE_EN); // go to DUTSafe mode
      }
    }
    break;
  case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
    break;
  case UTL_DRIVER_EVENT_PROGRAM_START: // = SOT
    break;
  case UTL_DRIVER_EVENT_END_OF_TEST: // = EOT
/*    GetProperty(DIGITAL_PR_DCL_PATH)->InitializeCache();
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
*/    // initialize property cache to match the hardware
    //GetProperty(<fill_in>)->InitializeCache();
    //break;
  case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD: // handled by phx_system

    // initialize all property cache to match the hardware
    for (int idx = GetPropertiesNum(); --idx >= 0;)
      if (GetProperty(idx))
        GetProperty(idx)->InitializeCache();
    break;
  case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
  case UTL_DRIVER_EVENT_POWER_CYCLED: // N/A
  default:
    break;
  }
}

// function name must be get_<unique_driver_directory_name>_driver_instance
extern "C" UTL_DRIVER *get_mp1_digital_driver_instance()
{
  if (MP1_DRIVER::GetInstance() == NULL) {
    new MP1_DRIVER();
    propMgr = MP1_DRIVER::GetInstance()->GetPropertyManager();
  }
  return MP1_DRIVER::GetInstance();
}

void MP1_GDT_Instrument::InitializeSpecific()
{
  char const xmlFile[] = "mp1.xml";

  // Register the GDT panel for the DIGMW
  RegisterPanel(DRIVER_NAME, DIGITAL_GDT_PANEL_MAIN, new UTL_GDT_PANEL("GDT_DIGITAL_Link1", xmlFile, UTL_PHX_HWTYPE_MP1, GetHardwareType()));

  // Load the valid DIGITAL enumerations for drive mode.
  LoadEnum(DIGITAL_GDT_PR_DRIVE_MODE, 0, "DIGITAL_DRV_MODE_PATTERN", DIGITAL_DRV_MODE_PATTERN);
  LoadEnum(DIGITAL_GDT_PR_DRIVE_MODE, 1, "DIGITAL_DRV_MODE_HIGH",    DIGITAL_DRV_MODE_HIGH);
  LoadEnum(DIGITAL_GDT_PR_DRIVE_MODE, 2, "DIGITAL_DRV_MODE_LOW",     DIGITAL_DRV_MODE_LOW);
  LoadEnum(DIGITAL_GDT_PR_DRIVE_MODE, 3, "DIGITAL_DRV_MODE_OFF",     DIGITAL_DRV_MODE_OFF);
  LoadEnum(DIGITAL_GDT_PR_DRIVE_MODE, 4, "DIGITAL_DRV_MODE_ON",      DIGITAL_DRV_MODE_ON);

  // Load the valid DIGITAL enumerations for drive state.
  LoadEnum(DIGITAL_GDT_PR_DRIVE_STATE, 0, "DIGITAL_DRV_STATE_OFF",  DIGITAL_DRV_STATE_OFF);
  LoadEnum(DIGITAL_GDT_PR_DRIVE_STATE, 1, "DIGITAL_DRV_STATE_LOW",  DIGITAL_DRV_STATE_LOW);
  LoadEnum(DIGITAL_GDT_PR_DRIVE_STATE, 2, "DIGITAL_DRV_STATE_HIGH", DIGITAL_DRV_STATE_HIGH);

  // Load the valid DIGITAL enumerations for compare mode.
  LoadEnum(DIGITAL_GDT_PR_COMPARE_MODE, 0, "DIGITAL_CMP_MODE_PATTERN", DIGITAL_CMP_MODE_PATTERN);
  LoadEnum(DIGITAL_GDT_PR_COMPARE_MODE, 1, "DIGITAL_CMP_MODE_MASK",    DIGITAL_CMP_MODE_MASK);

  // Load the valid DIGITAL enumerations for load mode.
  LoadEnum(DIGITAL_GDT_PR_LOAD_MODE, 0, "DIGITAL_LD_MODE_OFF",   DIGITAL_LD_MODE_OFF);
  LoadEnum(DIGITAL_GDT_PR_LOAD_MODE, 1, "DIGITAL_LD_MODE_VTT",   DIGITAL_LD_MODE_VTT);
  //LoadEnum(DIGITAL_GDT_PR_LOAD_MODE, 2, "DIGITAL_LD_MODE_RLOAD", DIGITAL_LD_MODE_RLOAD);

  // Load the valid DIGITAL enumerations for connect state.
  LoadEnum(DIGITAL_GDT_PR_CONNECT_STATE, 0, "CONNECT_ON",  CONNECT_ON);
  LoadEnum(DIGITAL_GDT_PR_CONNECT_STATE, 1, "CONNECT_OFF", CONNECT_OFF);
}
