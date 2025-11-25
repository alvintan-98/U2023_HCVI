/*************************************************************************\
* (c) Copyright 2022-2022, LTX-Credence Corporation                       *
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
  unsigned const MAX_RESOURCES_PER_BOARD_PSM8 = 1;
  char const *const UTL_TAILOR_HWTYPE_PSM8 = "PSM8";
  char const DRIVER_NAME[] = "psm8_tailor"; // PSM8 = Pixel System Module (Tophat)

  // boardInfo.HardwareType is filled in TAILOR_DRIVER::Initialize
  Tailor::UTL_RESOURCE_BOARD_INFO_LIST psm8BoardInfos{UTL_RESOURCE_BOARD_INFO("PHX_PSM8", "969-2016")};
}

namespace {
  UTL_RESOURCE_DESCRIPTOR *getRsrc() {
    static UTL_RESOURCE_DESCRIPTOR *rsrc(new UTL_RESOURCE_DESCRIPTOR(UTL_TAILOR_HWTYPE_PSM8, MAX_RESOURCES_PER_BOARD_PSM8, 1, 1, EVc_AnalogPin, PINTYPE_RESOURCE_PIN));
    return rsrc;
  }

  class PSM8_DRIVER : public Tailor::TAILOR_DRIVER {
  public:
    PSM8_DRIVER(): Tailor::TAILOR_DRIVER(DRIVER_NAME, UTL_TAILOR_HWTYPE_PSM8, psm8BoardInfos, getRsrc()) {}
  };

  // PSM8 is a plugin idriver. It is loaded by our instrument ConfigDriver.
  // This eliminates the "extern C get_<>_driver_instance() method.
  class PSM8Factory : public UTL_DRIVER_MANAGER::PluginFactory<PSM8_DRIVER> {
  public:
    PSM8Factory() : UTL_DRIVER_MANAGER::UTL_DRIVER_MANAGER::PluginFactory<PSM8_DRIVER>(DRIVER_NAME) {
    }
    ~PSM8Factory() {}
  };
  PSM8Factory psm8Fac;  // Our load-time instantiator. Replaces the extern C get_driver interface.
}
