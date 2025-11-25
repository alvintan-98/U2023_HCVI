#pragma once
namespace LTXC {
  int const MAX_CHANNELS_PER_RF32_BRICK(16);
  int const MAX_RF32_BRICK_PER_BUCKET(2); // Ch1 and Ch2
  int const MAX_RESOURCES_PER_BOARD_RF32(MAX_CHANNELS_PER_RF32_BRICK * MAX_RF32_BRICK_PER_BUCKET);

  // Lower case to match IU names in OpTool/Help/AboutThisTester
  char const IU_NAME_RF32[] = "rf32";

  char const *const UTL_HWTYPE_RF32 = "RF32"; // original hw type
}
