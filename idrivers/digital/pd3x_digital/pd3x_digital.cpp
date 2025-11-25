///////////////////////////////////////////////////////
// Digital physical driver for PD3X on Diamondx.
// This driver handles all hardware specific properties that apply to the
// PD3X digital. The global properties are handled in the phx_digital driver
///////////////////////////////////////////////////////

// .h is intentionally a non self contained (see comment in .h)
// and requires prior necessary inclusions.
#include <UnisonDriver.h> // include this instead of UTLDriver.h for simplicity
#include "testerbus/manager/TesterBusIf.h"
#include "target_name.h"
#include "config/phx_pd3x/PD3xGlobals.h"
#include "support_lib/pd3x/runtime_manager/runtimeManager.h"
#include "pd3x_digital.h"

using namespace LTXC;
using namespace LTXC::PHX_PD3x;
using namespace LTXC::PD3x; // for RuntimeManager

namespace {
    char const DRIVER_NAME[] = "pd3x_digital";

    // PD3x is a plugin idriver. It is loaded by our instrument ConfigDriver.
    // This eliminates the "extern C get_<>_driver_instance() method.
    UTL_DRIVER_MANAGER::PluginFactory<PD3x_DRIVER> myFac(DRIVER_NAME);  // Our load-time instantiator.

} // namespace

// *****************************************************************************
// PD3X_GDT_Instrument - Class used to create the PD3X GDT panels and enumerations.
// *****************************************************************************
class PD3X_GDT_Instrument: public UTL_DIGITAL_GDT_Instrument
{
public:
    PD3X_GDT_Instrument(int hwType) : UTL_DIGITAL_GDT_Instrument(hwType) {}

    void InitializeSpecific();
};

void PD3X_GDT_Instrument::InitializeSpecific()
{
    char const xmlFile[] = "pd3x.xml";

    int hwType = GetHardwareType();

    // register the GDT panels for the hardware types
    if( hwType == PD3x_DRIVER::GetHWTypePD3x() )
        RegisterPanel( DRIVER_NAME, DIGITAL_GDT_PANEL_MAIN, new UTL_GDT_PANEL( "GDT_DIGITAL_Link1", xmlFile, UTL_PHX_HWTYPE_PD3x, hwType ) );

    // Load the valid DIGITAL enumerations for drive mode.
    LoadEnum(DIGITAL_GDT_PR_DRIVE_MODE, 0, "DIGITAL_DRV_MODE_OFF",     DIGITAL_DRV_MODE_OFF);

    // Load the valid DIGITAL enumerations for drive state.
    LoadEnum(DIGITAL_GDT_PR_DRIVE_STATE, 0, "DIGITAL_DRV_STATE_OFF",  DIGITAL_DRV_STATE_OFF);
    LoadEnum(DIGITAL_GDT_PR_DRIVE_STATE, 1, "DIGITAL_DRV_STATE_LOW",  DIGITAL_DRV_STATE_LOW);
    LoadEnum(DIGITAL_GDT_PR_DRIVE_STATE, 2, "DIGITAL_DRV_STATE_HIGH", DIGITAL_DRV_STATE_HIGH);

    // Load the valid DIGITAL enumerations for compare mode.
    LoadEnum(DIGITAL_GDT_PR_COMPARE_MODE, 0, "DIGITAL_CMP_MODE_PATTERN", DIGITAL_CMP_MODE_PATTERN);
    LoadEnum(DIGITAL_GDT_PR_COMPARE_MODE, 1, "DIGITAL_CMP_MODE_MASK",    DIGITAL_CMP_MODE_MASK);

    // Load the valid DIGITAL enumerations for load mode.
    LoadEnum(DIGITAL_GDT_PR_LOAD_MODE, 0, "DIGITAL_LD_MODE_OFF",   DIGITAL_LD_MODE_OFF);
    LoadEnum(DIGITAL_GDT_PR_LOAD_MODE, 1, "DIGITAL_LD_MODE_ACTIVE_LOAD",   DIGITAL_LD_MODE_ACTIVE_LOAD);
    LoadEnum(DIGITAL_GDT_PR_LOAD_MODE, 2, "DIGITAL_LD_MODE_RLOAD", DIGITAL_LD_MODE_RLOAD);

    // Load the valid DIGITAL enumerations for connect state.
    LoadEnum(DIGITAL_GDT_PR_CONNECT_STATE, 0, "CONNECT_ON",  CONNECT_ON);
    LoadEnum(DIGITAL_GDT_PR_CONNECT_STATE, 1, "CONNECT_OFF", CONNECT_OFF);

    LoadEnum(DIGITAL_GDT_PR_DCL_STATE, 0, "PASSIVE", UTL_PASSIVE);
    LoadEnum(DIGITAL_GDT_PR_DCL_STATE, 1, "ACTIVE", UTL_ACTIVE);

    LoadEnum(DIGITAL_GDT_PR_PPMU_STATE, 0, "PASSIVE", UTL_PASSIVE);
    LoadEnum(DIGITAL_GDT_PR_PPMU_STATE, 1, "ACTIVE", UTL_ACTIVE);    

    LoadEnum(DIGITAL_GDT_PR_COMPARE_STATE, 0, "Low",     DIGITAL_CMP_STATE_LOW);
    LoadEnum(DIGITAL_GDT_PR_COMPARE_STATE, 1, "High",    DIGITAL_CMP_STATE_HIGH);
    LoadEnum(DIGITAL_GDT_PR_COMPARE_STATE, 2, "Float",   DIGITAL_CMP_STATE_FLOAT);
    LoadEnum(DIGITAL_GDT_PR_COMPARE_STATE, 3, "Reverse", DIGITAL_CMP_STATE_REVERSE);
    LoadEnum(DIGITAL_GDT_PR_COMPARE_STATE, 4, "Unknown", DIGITAL_CMP_STATE_UNKNOWN);

    LoadEnum(DIGITAL_GDT_PR_LOW_CMP_STATE,  0, "Off",       UTL_LOW_HIGH_CMP_STATE_OFF);
    LoadEnum(DIGITAL_GDT_PR_LOW_CMP_STATE,  1, "On",        UTL_LOW_HIGH_CMP_STATE_ON);
    LoadEnum(DIGITAL_GDT_PR_LOW_CMP_STATE,  2, "Unknown",   UTL_LOW_HIGH_CMP_STATE_UNKNOWN);

    LoadEnum(DIGITAL_GDT_PR_HIGH_CMP_STATE,  0, "Off",       UTL_LOW_HIGH_CMP_STATE_OFF);
    LoadEnum(DIGITAL_GDT_PR_HIGH_CMP_STATE,  1, "On",        UTL_LOW_HIGH_CMP_STATE_ON);
    LoadEnum(DIGITAL_GDT_PR_HIGH_CMP_STATE,  2, "Unknown",   UTL_LOW_HIGH_CMP_STATE_UNKNOWN);
} 

int PD3x_DRIVER::_hwTypePD3x = UTL_INVALID_HARDWARE_TYPE;

// PD3x_DRIVER class
// driver name is the unique driver directory name
PD3x_DRIVER::PD3x_DRIVER() :
UTL_DRIVER(DRIVER_NAME, "digital", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
    // Register all supported hardware types:
    Core::Resource pd3xRsrc(UTL_PHX_HWTYPE_PD3x);
    if (pd3xRsrc.any()) // 320 channel board
        _hwTypePD3x = RegisterHardwareType(UTL_PHX_HWTYPE_PD3x, UTL_PHX_DIGITAL_TYPE_PD);
}

utl_HWAttr &PD3x_DRIVER::GetPD3xHWAttrFilter()
{
    static utl_HWAttr DigitalFilter;
    if (DigitalFilter.GetNumHWTypes() == 0) {
        if (_hwTypePD3x != UTL_INVALID_HARDWARE_TYPE)
            DigitalFilter.Add(_hwTypePD3x);
        DigitalFilter.DisableInvalidPins();
    }
    return DigitalFilter;
}

void PD3x_DRIVER::Initialize(UTL_DRIVER_MODE mode)
{
    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    int const maxResourcesPerBucket(translator.getMaxPhysicalSlotsPerCage());

    _maxChannels = maxResourcesPerBucket * MAX_CHANNELS_PER_BOARD;

    // Register properties here.
    InitializeConnect();
    InitializeLevels();
    InitializePinModes();
    InitializePinStates();
    InitializeDefaults();
    InitializeDeviceSetup();

    // register the GDT instrument for the hardware types
    static PD3X_GDT_Instrument *gdt1=0;
    if (_hwTypePD3x != UTL_INVALID_HARDWARE_TYPE) {
        RegisterGDTInstrument(gdt1 = new PD3X_GDT_Instrument(_hwTypePD3x));
    }
}

void PD3x_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
    OkayToUnload = true;
    if (_hwTypePD3x != UTL_INVALID_HARDWARE_TYPE)
        UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, LTXC::PHX_PD3x::UTL_PHX_BOARD_NAME_PD3x);
}

void PD3x_DRIVER::ProcessEvent(UTL_DRIVER_EVENT event)
{
    // All process events are handled in the PD3x VI driver since PD3x is the VI instrument. The VI driver
    // is the primary driver to handle the process events to avoid duplicated code and test time overhead.
    // See file: /vobs/idrivers/vi/pd3x/pd3xDriver.cpp
}

