#pragma once

namespace LTXC {
  int const MAX_RESOURCES_PER_BOARD_DMM(1);

  char const *const UTL_DMM_PIN_NAME_PREFIX  = "DMM";
  char const *const UTL_DMM_HWTYPE_DMM34401A = "DMM34401A";
  char const *const UTL_DMM_HWTYPE_DMM3458A  = "DMM3458A";
  char const *const UTL_DMM_HWTYPE_DMM34461A = "DMM34461A";

  char const *const UTL_DMM_IUNAME_DMM34401A = "hp34401a";
  char const *const UTL_DMM_IUNAME_DMM3458A  = "hp3458a";
  char const *const UTL_DMM_IUNAME_DMM34461A = "hp34461a";

  char const *const BOARD_NAME_DMM34401A = "HP34401A";
  char const *const BOARD_NAME_DMM3458A  = "HP3458A";
  char const *const BOARD_NAME_DMM34461A = "HP34461A";

  // Resource name for the system calibration meter, regardless of meter model number.
  char const *const SYSTEM_METER_NAME = "SYSTEM_DMM";
}
