/*************************************************************************\
* (c) Copyright 2015-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "tailor/support/TailorDriver.h"

using namespace LTXC;

namespace {
  unsigned const MAX_RESOURCES_PER_BOARD_UCST = 1;
  char const *const UTL_TAILOR_HWTYPE_UCST = "UCST";
  char const DRIVER_NAME[] = "ucst_tailor"; // ucst = Microchip Strip-test Tophat

  Tailor::TAILOR_DRIVER *driverInstance = NULL;
  // boardInfo.HardwareType is filled in TAILOR_DRIVER::Initialize
  Tailor::UTL_RESOURCE_BOARD_INFO_LIST boardInfos{UTL_RESOURCE_BOARD_INFO("PHX_UCST", "969-1642"),
                                                  UTL_RESOURCE_BOARD_INFO("PHX_UCST", "979-1642")};
}

// function name must be get_<unique_driver_directory_name>_driver_instance
extern "C" UTL_DRIVER *get_ucst_tailor_driver_instance()
{
  if (!driverInstance) {
    UTL_RESOURCE_DESCRIPTOR *rsrc(new UTL_RESOURCE_DESCRIPTOR(UTL_TAILOR_HWTYPE_UCST, MAX_RESOURCES_PER_BOARD_UCST, 1, 1, EVc_AnalogPin, PINTYPE_RESOURCE_PIN));

    // driver name is the unique driver directory name
    driverInstance = new Tailor::TAILOR_DRIVER(DRIVER_NAME, UTL_TAILOR_HWTYPE_UCST, boardInfos, rsrc);
  }
  return driverInstance;
}
