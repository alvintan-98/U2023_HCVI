#pragma  once

namespace LTXC {
  int const MAX_CHANNELS_PER_RD_BRICK(16);
  int const MAX_RD_BRICK_PER_BUCKET(1); // Ch1 and Ch2
  int const MAX_RESOURCES_PER_BOARD_RD(MAX_CHANNELS_PER_RD_BRICK * MAX_RD_BRICK_PER_BUCKET);

  // Lower case to match IU names in OpTool/Help/AboutThisTester
  char const IU_NAME_RD[] = "red_dragon";

  char const *const UTL_HWTYPE_RD  = "RED_DRAGON";    // original hw type
  char const *const UTL_HWTYPE_RD6 = "RED_DRAGON_6G"; // 6GHz limited, license restricted
}

