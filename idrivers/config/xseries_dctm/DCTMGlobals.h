#ifndef _DCTM_GLOBALS_H
#define _DCTM_GLOBALS_H
namespace LTXC {
  int const MAX_BOARDS_X(48); // Total of 48 DCTM boards allowed in maximum sized XSeries system
  int const MAX_CHANNELS_PER_BOARD_DCTM(4); // Four physical channels per DCTM board
  int const MAX_RESOURCES_PER_CHANNEL_DCTM(4); // HF, LF, MH, ML
  int const MAX_RESOURCES_PER_BOARD_DCTM(MAX_CHANNELS_PER_BOARD_DCTM * MAX_RESOURCES_PER_CHANNEL_DCTM);

  // Lower case to match IU names in OpTool/Help/AboutThisTester
  char const IU_NAME_DCTM[] = "dctm";
  char const IU_NAME_DCTM_BL2[] = "dctm_bl2";

  char const *const UTL_HWTYPE_DCTM = "DCTM"; // original hw type
  char const *const UTL_HWTYPE_DCTMAC_MTX = "DCTMAC_MTX"; // original hw type
  char const *const UTL_HWTYPE_DCTMDC_MTX = "DCTMDC_MTX"; // original hw type
  char const *const UTL_HWTYPE_DCTM_BL2 = "DCTM_BASELINE_2"; // baseline 2
}
#endif
