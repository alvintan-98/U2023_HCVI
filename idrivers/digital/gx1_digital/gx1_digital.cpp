///////////////////////////////////////////////////////
// Digital physical driver for GX1 on Diamondx.
// This driver handles all hardware specific properties that apply to the
// GX1 digital. The global properties are handled in the phx_digital driver
///////////////////////////////////////////////////////

// .h is intentionally a non self contained (see comment in .h)
// and requires prior necessary inclusions.
#include <UnisonDriver.h> // include this instead of UTLDriver.h for simplicity
#include "gx1_digital.h"
#include "testerbus/manager/TesterBusIf.h"
#include "target_name.h"
#include <cal_support/GXModesCache.h>

using namespace LTXC::PHX_GX1;

namespace {
  char const DRIVER_NAME[] = "gx1_digital";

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

  // Class used to create the GX1 GDT panels and enumerations.
  class GX1_GDT_Instrument: public UTL_DIGITAL_GDT_Instrument
  {
  public:
    GX1_GDT_Instrument(int hwType) : UTL_DIGITAL_GDT_Instrument(hwType) {}

    void InitializeSpecific();
  };
}

int GX1_DRIVER::hwTypeGX1 = UTL_INVALID_HARDWARE_TYPE;
int GX1_DRIVER::hwTypeGX1_256 = UTL_INVALID_HARDWARE_TYPE;
int GX1_DRIVER::hwTypeGX1_SPEARLET = UTL_INVALID_HARDWARE_TYPE;


// GX1_DRIVER class
// driver name is the unique driver directory name
GX1_DRIVER::GX1_DRIVER() :
  UTL_DRIVER(DRIVER_NAME, "digital", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
  // Register all supported hardware types:
  hwTypeGX1 = RegisterHardwareType(LTXC::UTL_PHX_HWTYPE_GX1, LTXC::UTL_PHX_DIGITAL_TYPE_GX1);
  hwTypeGX1_256 = RegisterHardwareType(LTXC::UTL_PHX_HWTYPE_GX1_256, LTXC::UTL_PHX_DIGITAL_TYPE_GX1);
  hwTypeGX1_SPEARLET = RegisterHardwareType(LTXC::UTL_PHX_HWTYPE_GX1_SPEARLET, LTXC::UTL_PHX_DIGITAL_TYPE_GX1);
}

void GX1_DRIVER::Initialize(UTL_DRIVER_MODE mode)
{
  LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
  int const maxResourcesPerBucket(translator.getMaxPhysicalSlotsPerCage());

  maxChannels = maxResourcesPerBucket * MAX_CHANNELS_PER_BOARD;
  // Do not register the digital resource here, that is done in the dmd_digital driver.

  // Register properties here.
 InitializeConnect();
 InitializeLevels();
 InitializeDiags();
 InitializePinModes();
 InitializePinStates();
 InitializeDefaults();
 InitializeDSP();
 InitializeModesCache();
 InitializeFixtureCal();
 // DeviceSetup intialization should be done after all other properties are registed.
 InitializeDeviceSetup();
  // register the GDT instrument for the hardware type
  RegisterGDTInstrument(new GX1_GDT_Instrument(hwTypeGX1));
  RegisterGDTInstrument(new GX1_GDT_Instrument(hwTypeGX1_256));
  RegisterGDTInstrument(new GX1_GDT_Instrument(hwTypeGX1_SPEARLET));

}

void GX1_DRIVER::InitializeModesCache(void)
{
  LTXC::GXModesCache::instance();
}

void GX1_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  OkayToUnload = true;
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, LTXC::UTL_PHX_BOARD_NAME_GX1);
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, LTXC::UTL_PHX_BOARD_NAME_GX1_256);
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, LTXC::UTL_PHX_BOARD_NAME_GX1_SPEARLET);
}

void GX1_DRIVER::ProcessEvent(UTL_DRIVER_EVENT event)
{
  switch(event) {
  case UTL_DRIVER_EVENT_PROGRAM_PINMAP:
    break;
  case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
    break;
  case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
    break;
  case UTL_DRIVER_EVENT_PROGRAM_START: // = SOT
    break;
  case UTL_DRIVER_EVENT_END_OF_TEST: // = EOT
      // initialize property cache to match the hardware
      //GetProperty(<fill_in>)->InitializeCache();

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
//    GetProperty(DIGITAL_PR_RLV)->InitializeCache(); //TODO unknow, should it be implemented?
    GetProperty(DIGITAL_PR_DRVSTATE)->InitializeCache();
    break;
  case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD: // handled by phx_system
    break;
  case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
  case UTL_DRIVER_EVENT_POWER_CYCLED: // N/A
  default:
    break;
  }
}

namespace {
    //  gx1_digital is a plugin idriver.  It is loaded by our instrument ConfigDriver.
    //  This eliminates the "extern C get_<>_driver_instance() method.
    class Factory: public UTL_DRIVER_MANAGER::PluginFactory<GX1_DRIVER>
    {
    public:
        Factory():
            UTL_DRIVER_MANAGER::PluginFactory<GX1_DRIVER>(DRIVER_NAME) {
        }
        ~Factory() {
        }
    };
    Factory myFac;  // Our load-time instantiator.  Replaces the extern C get_driver interface.
}

GX1_DRIVER *GX1_DRIVER::GetInstance()
{
    return static_cast<GX1_DRIVER*>(myFac.getDriver());
}

void GX1_GDT_Instrument::InitializeSpecific()
{
  char const xmlFile[] = "gx1.xml";

  int hwType = GetHardwareType();
  if( hwType == GX1_DRIVER::GetHWTypeGX1() )
	RegisterPanel( DRIVER_NAME, DIGITAL_GDT_PANEL_MAIN, 
		new UTL_GDT_PANEL( "GDT_DIGITAL_Link1", xmlFile, LTXC::UTL_PHX_HWTYPE_GX1, hwType ) );
  else if( hwType == GX1_DRIVER::GetHWTypeGX1_256() )
	RegisterPanel( DRIVER_NAME, DIGITAL_GDT_PANEL_MAIN, 
		new UTL_GDT_PANEL( "GDT_DIGITAL_Link1", xmlFile, LTXC::UTL_PHX_HWTYPE_GX1_256, hwType ) );
  else if ( hwType == GX1_DRIVER::GetHWTypeGX1_SPEARLET() )
	RegisterPanel( DRIVER_NAME, DIGITAL_GDT_PANEL_MAIN, 
		new UTL_GDT_PANEL( "GDT_DIGITAL_Link1", xmlFile, LTXC::UTL_PHX_HWTYPE_GX1_SPEARLET, hwType ) );

  // Load the valid DIGITAL enumerations for drive mode.
  LoadEnum(DIGITAL_GDT_PR_DRIVE_MODE, 0, "DIGITAL_DRV_MODE_PATTERN", DIGITAL_DRV_MODE_PATTERN);
  LoadEnum(DIGITAL_GDT_PR_DRIVE_MODE, 1, "DIGITAL_DRV_MODE_HIGH",    DIGITAL_DRV_MODE_HIGH);
  LoadEnum(DIGITAL_GDT_PR_DRIVE_MODE, 2, "DIGITAL_DRV_MODE_LOW",     DIGITAL_DRV_MODE_LOW);
  LoadEnum(DIGITAL_GDT_PR_DRIVE_MODE, 3, "DIGITAL_DRV_MODE_OFF",     DIGITAL_DRV_MODE_OFF);
  LoadEnum (DIGITAL_GDT_PR_DRIVE_MODE,4, "DIGITAL_DRV_MODE_ON",       DIGITAL_DRV_MODE_ON);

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
  LoadEnum(DIGITAL_GDT_PR_LOAD_MODE, 2, "DIGITAL_LD_MODE_RLOAD", DIGITAL_LD_MODE_RLOAD);

  // Load the valid DIGITAL enumerations for connect state.
  LoadEnum(DIGITAL_GDT_PR_CONNECT_STATE, 0, "CONNECT_ON",  CONNECT_ON);
  LoadEnum(DIGITAL_GDT_PR_CONNECT_STATE, 1, "CONNECT_OFF", CONNECT_OFF);
}
