/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Inc                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in *
*   writing by Cohu, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "tailor/support/TailorDriver.h"

using namespace LTXC;

namespace {
  unsigned const MAX_RESOURCES_PER_BOARD_PSM5 = 1;
  char const *const UTL_TAILOR_HWTYPE_PSM5 = "PSM5";
  char const DRIVER_NAME[] = "psm5_tailor"; // PSM5 = Pixel System Module (Tophat)

  // boardInfo.HardwareType is filled in TAILOR_DRIVER::Initialize
  Tailor::UTL_RESOURCE_BOARD_INFO_LIST psm5BoardInfos{UTL_RESOURCE_BOARD_INFO("PHX_PSM5", "974-1799")};
}


namespace {
  UTL_RESOURCE_DESCRIPTOR *getRsrc() {
    static UTL_RESOURCE_DESCRIPTOR *rsrc(new UTL_RESOURCE_DESCRIPTOR(UTL_TAILOR_HWTYPE_PSM5, MAX_RESOURCES_PER_BOARD_PSM5, 1, 1, EVc_AnalogPin, PINTYPE_RESOURCE_PIN));
    return rsrc;
  }

  class PSM5_DRIVER : public Tailor::TAILOR_DRIVER {
  public:
    PSM5_DRIVER(): Tailor::TAILOR_DRIVER(DRIVER_NAME, UTL_TAILOR_HWTYPE_PSM5, psm5BoardInfos, getRsrc()) {}
  };

  // PSM5 is a plugin idriver. It is loaded by our instrument ConfigDriver.
  // This eliminates the "extern C get_<>_driver_instance() method.
  class PSM5Factory : public UTL_DRIVER_MANAGER::PluginFactory<PSM5_DRIVER> {
  public:
    PSM5Factory() : UTL_DRIVER_MANAGER::UTL_DRIVER_MANAGER::PluginFactory<PSM5_DRIVER>(DRIVER_NAME) {
    }
    ~PSM5Factory() {}
  };
  PSM5Factory psm5Fac;  // Our load-time instantiator. Replaces the extern C get_driver interface.
}
