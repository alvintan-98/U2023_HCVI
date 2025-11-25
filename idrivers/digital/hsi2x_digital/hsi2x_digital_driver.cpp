///////////////////////////////////////////////////////
// Digital physical driver for HSI2x on Diamondx.
// This driver handles all hardware specific properties that apply to the
// HSI2x digital. The global properties are handled in the phx_digital driver
///////////////////////////////////////////////////////

// .h is intentionally a non self contained (see comment in .h)
// and requires prior necessary inclusions.
#include <UnisonDriver.h> // include this instead of UTLDriver.h for simplicity
#include "hsi2x_digital_driver.h"
#include "testerbus/manager/TesterBusIf.h"
#include "target_name.h"

#include "config/phx_hsi1x/HeliosGlobals.h"

using namespace LTXC::Helios;

namespace {
    char const DRIVER_NAME[] = "hsi2x_digital";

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
}

int HSI2X_DRIVER::hwType = UTL_INVALID_HARDWARE_TYPE;
HSI2X_DRIVER *HSI2X_DRIVER::driver = NULL;

// HSI2X_DRIVER class
// driver name is the unique driver directory name
HSI2X_DRIVER::HSI2X_DRIVER() :
    UTL_DRIVER(DRIVER_NAME, "digital", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
    // Register all supported hardware types:
    hwType = RegisterHardwareType(LTXC::Helios::UTL_HWTYPE_HSI2x_TX, LTXC::UTL_PHX_DIGITAL_TYPE_HSI);
    if (driver == NULL)
        driver = this;
}

void HSI2X_DRIVER::Initialize(UTL_DRIVER_MODE mode)
{
    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    int const maxResourcesPerBucket(translator.getMaxPhysicalSlotsPerCage());

    maxChannels = maxResourcesPerBucket * MAX_TX_DUTCHANNELS_PER_BOARD;
    // Do not register the digital resource here, that is done in the dmd_digital driver.

    // Register properties here.
    InitializeProperties();
}

utl_HWAttr &HSI2X_DRIVER::GetHSI2XHWAttrFilter()
{
    static utl_HWAttr DigitalFilter;
    if (DigitalFilter.GetNumHWTypes() == 0) {
        DigitalFilter.Add(hwType);
        DigitalFilter.DisableInvalidPins();
    }
    return DigitalFilter;
}

void HSI2X_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
    OkayToUnload = true;
    UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, LTXC::Helios::UTL_PHX_BOARD_NAME_HSI2x);
}

void HSI2X_DRIVER::ProcessEvent(UTL_DRIVER_EVENT event)
{
    //TO DO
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
/* Catrina TO DO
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
//  GetProperty(DIGITAL_PR_RLV)->InitializeCache(); //TODO unknow, should it be implemented?
    GetProperty(DIGITAL_PR_DRVSTATE)->InitializeCache(); */
    break;
    case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD: // handled by phx_system
        break;
    case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
    case UTL_DRIVER_EVENT_POWER_CYCLED: // N/A
    default:
        break;
    }
}


HSI2X_DRIVER *HSI2X_DRIVER::GetInstance()
{
    static HSI2X_DRIVER *instance = new HSI2X_DRIVER();
    return instance;
}

// function name must be get_<unique_driver_directory_name>_driver_instance
extern "C" UTL_DRIVER *get_hsi2x_digital_driver_instance()
{
    return HSI2X_DRIVER::GetInstance();
}
