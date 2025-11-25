#include "tailor/support/TailorDriver.h"

using namespace LTXC;

namespace {
    unsigned const MAX_RESOURCES_PER_BOARD_EXAMPLE = 4;
    char const *const UTL_TAILOR_HWTYPE_EXAMPLE = "TEXAMPLE";
    char const DRIVER_NAME[] = "example_tailor";

    Tailor::TAILOR_DRIVER *driverInstance = NULL;

    // boardInfo.HardwareType is filled in TAILOR_DRIVER::Initialize
    Tailor::UTL_RESOURCE_BOARD_INFO_LIST boardInfos {
        UTL_RESOURCE_BOARD_INFO("PHX_TEXAMPLE", "123-4567") };  // Name and part# must match
}

// function name must be get_<unique_driver_directory_name>_driver_instance
extern "C" UTL_DRIVER *get_example_tailor_driver_instance()
{
    if (!driverInstance) {
        UTL_RESOURCE_DESCRIPTOR *rsrc(new UTL_RESOURCE_DESCRIPTOR(UTL_TAILOR_HWTYPE_EXAMPLE, MAX_RESOURCES_PER_BOARD_EXAMPLE, 
                                                                  1, 1, EVc_AnalogPin, PINTYPE_RESOURCE_PIN));

        // driver name is the unique driver directory name
        driverInstance = new Tailor::TAILOR_DRIVER(DRIVER_NAME, UTL_TAILOR_HWTYPE_EXAMPLE, boardInfos, rsrc);
    }
    return driverInstance;
}
