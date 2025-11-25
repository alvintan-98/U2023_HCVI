#pragma once
namespace LTXC {
  int const MAX_CHANNELS_PER_BOARD_VS1K(8);

  int const MAX_RESOURCES_PER_BOARD_VS1K(MAX_CHANNELS_PER_BOARD_VS1K);

  // Lower case to match IU names in OpTool/Help/AboutThisTester
  char const IU_NAME_VS1K[] = "vs1k";

  char const *const UTL_HWTYPE_VS1K = "VS1K"; // original hw type
}
