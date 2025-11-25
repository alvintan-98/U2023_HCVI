/*************************************************************************\
* (c) Copyright 2015-2021, Cohu, Inc.                                     *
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
  unsigned const MAX_RESOURCES_PER_BOARD_PSM7 = 1;
  char const *const UTL_TAILOR_HWTYPE_PSM7 = "PSM7";
  char const DRIVER_NAME[] = "psm7_tailor"; // PSM7 = Pixel System Module (Tophat)

  // boardInfo.HardwareType is filled in TAILOR_DRIVER::Initialize
  Tailor::UTL_RESOURCE_BOARD_INFO_LIST psm7BoardInfos{UTL_RESOURCE_BOARD_INFO("PHX_PSM7", "969-2015")};
}

namespace {
  UTL_RESOURCE_DESCRIPTOR *getRsrc() {
    static UTL_RESOURCE_DESCRIPTOR *rsrc(new UTL_RESOURCE_DESCRIPTOR(UTL_TAILOR_HWTYPE_PSM7, MAX_RESOURCES_PER_BOARD_PSM7, 1, 1, EVc_AnalogPin, PINTYPE_RESOURCE_PIN));
    return rsrc;
  }

  class PSM7_DRIVER : public Tailor::TAILOR_DRIVER {
  public:
    PSM7_DRIVER(): Tailor::TAILOR_DRIVER(DRIVER_NAME, UTL_TAILOR_HWTYPE_PSM7, psm7BoardInfos, getRsrc()) {}
  };

  // PSM7 is a plugin idriver. It is loaded by our instrument ConfigDriver.
  // This eliminates the "extern C get_<>_driver_instance() method.
  class PSM7Factory : public UTL_DRIVER_MANAGER::PluginFactory<PSM7_DRIVER> {
  public:
    PSM7Factory() : UTL_DRIVER_MANAGER::UTL_DRIVER_MANAGER::PluginFactory<PSM7_DRIVER>(DRIVER_NAME) {
    }
    ~PSM7Factory() {}
  };
  PSM7Factory psm7Fac;  // Our load-time instantiator. Replaces the extern C get_driver interface.
}
